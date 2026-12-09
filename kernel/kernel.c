
#include "../cpu/IDT.h"

#define VGA_ADDRESS 0xB8000
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

typedef struct {
    volatile char* vga;
    int width;
    int height;
    int col;
    int row;
} KernelScreen;

// متغير واحد عام، هو الشاشة
KernelScreen screen;

void screen_init() {
    screen.vga = (volatile char*)VGA_ADDRESS;
    screen.width = SCREEN_WIDTH;
    screen.height = SCREEN_HEIGHT;
    screen.col = 0;
    screen.row = 0;
}

void screen_clear() {
    screen_init();
    for (int i = 0; i < screen.width * screen.height; i++) {
        screen.vga[i * 2]     = ' ';
        screen.vga[i * 2 + 1] = 0x07;
    }
    screen.col = 0;
    screen.row = 0;
}

void screen_scroll() {
    // انقل كل سطر للأعلى
    for (int r = 0; r < screen.height - 1; r++) {
        for (int c = 0; c < screen.width; c++) {
            int src = ((r + 1) * screen.width + c) * 2;
            int dst = (r * screen.width + c) * 2;
            screen.vga[dst] = screen.vga[src];
            screen.vga[dst + 1] = screen.vga[src + 1];
        }
    }
    // امسح آخر سطر
    for (int c = 0; c < screen.width; c++) {
        int offset = ((screen.height - 1) * screen.width + c) * 2;
        screen.vga[offset] = ' ';
        screen.vga[offset + 1] = 0x07;
    }
    screen.row = screen.height - 1;
    screen.col = 0;
}

void screen_put_char(char c, char color) {
    if (screen.vga == 0) screen_init();

    if (c == '\n') {
        screen.col = 0;
        screen.row++;
    } else if (c == '\b') {
        if (screen.col > 0) {
            screen.col--;
        } else if (screen.row > 0) {
            screen.row--;
            screen.col = screen.width - 1;
        }
        int offset = (screen.row * screen.width + screen.col) * 2;
        screen.vga[offset] = ' ';
        screen.vga[offset + 1] = 0x07;
    } else {
        int offset = (screen.row * screen.width + screen.col) * 2;
        screen.vga[offset] = c;
        screen.vga[offset + 1] = color;
        screen.col++;
        if (screen.col >= screen.width) {
            screen.col = 0;
            screen.row++;
        }
    }

    if (screen.row >= screen.height) {
        screen_scroll();
    }
}

void screen_print(const char* text, char color) {
    for (int i = 0; text[i] != '\0'; i++) {
        screen_put_char(text[i], color);
    }
}

const char keyboard_map[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t',
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,
    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,
    '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',
    0,
    '*',
    0,
    ' ',
};

unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ volatile("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

char get_char(void) {
    while ((inb(0x64) & 1) == 0);
    unsigned char code = inb(0x60);
    if (code < 128) {
        return keyboard_map[code];
    }
    return 0;
}

int strcmp(const char* a, const char* b) {
    while (*a && *a == *b) { a++; b++; }
    return *(unsigned char*)a - *(unsigned char*)b;
}

void kmain(void) {

    screen_clear();
    idt_init();
    screen_print("Before IDT\n", 0x0A);

    screen_print("=========================================\n", 0x0B);
    screen_print("        Welcome to My 32-bit OS!         \n", 0x0A);
    screen_print("=========================================\n\n", 0x0B);
    screen_print("MyOS in C - Type 'help' and press Enter:\n> ", 0x0E);

    char cmd_buffer[256];
    int cmd_len = 0;

    while (1) {
        char c = get_char();
        if (c == 0) continue;

        if (c == '\n') {
            screen_put_char('\n', 0x0F);
            cmd_buffer[cmd_len] = '\0';

            if (cmd_len == 0) {
// لا شيء
            } else if (strcmp(cmd_buffer, "help") == 0) {
                screen_print("Commands: help, clear, hello, about\n", 0x0F);
            } else if (strcmp(cmd_buffer, "clear") == 0) {
                screen_clear();
            } else if (strcmp(cmd_buffer, "hello") == 0) {
                screen_print("Hello from MyOS in C!\n", 0x0A);
            } else if (strcmp(cmd_buffer, "about") == 0) {
                screen_print("MyOS v0.1 - 32-bit C Kernel by BunnyBuzz\n", 0x0B);
            } else {
                screen_print("Unknown command: ", 0x0C);
                screen_print(cmd_buffer, 0x0C);
                screen_print("\n", 0x0F);
            }

            cmd_len = 0;
            screen_print("> ", 0x0E);

        } else if (c == '\b') {
            if (cmd_len > 0) {
                cmd_len--;
                screen_put_char('\b', 0x0F);
            }
        } else {
            if (cmd_len < 255) {
                cmd_buffer[cmd_len++] = c;
                screen_put_char(c, 0x0A);
            }
        }
    }
}