#include "IDT.h"
#include "inter_fun.h"



struct InterruptDescriptor32 {
   uint16_t offset_1;        // offset bits 0..15
   uint16_t selector;        // a code segment selector in GDT or LDT
   uint8_t  zero;            // unused, set to 0
   uint8_t  type_attributes; // gate type, dpl, and p fields
   uint16_t offset_2;        // offset bits 16..31
} __attribute__((packed));


struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

struct InterruptDescriptor32 idt[256];
struct idt_ptr  idtr;


void idt_set_gate(uint32_t handler, uint8_t n){
    idt[n].offset_1        = handler & 0xFFFF;          // أول 16 بت
    idt[n].selector        = 0x08;                      // Kernel Code Segment
    idt[n].zero            = 0;
    idt[n].type_attributes = 0x8E;                      // Interrupt Gate, Present, DPL=0
    idt[n].offset_2        = (handler >> 16) & 0xFFFF;  // آخر 16 بت

}


void idt_init(void){
    // ضبط قيم IDTR
    idtr.limit = sizeof(idt) - 1;          // 256 * 8 - 1 = 2047
    idtr.base  = (uint32_t)&idt;

    idt_set_gate((uint32_t)isr0, 0);
    idt_set_gate((uint32_t)isr1, 1);
    idt_set_gate((uint32_t)isr2, 2);
    idt_set_gate((uint32_t)isr3, 3);
    idt_set_gate((uint32_t)isr4, 4);
    idt_set_gate((uint32_t)isr5, 5);
    idt_set_gate((uint32_t)isr6, 6);
    idt_set_gate((uint32_t)isr7, 7);
    idt_set_gate((uint32_t)isr8, 8);
    idt_set_gate((uint32_t)isr9, 9);
    idt_set_gate((uint32_t)isr10, 10);
    idt_set_gate((uint32_t)isr11, 11);
    idt_set_gate((uint32_t)isr12, 12);
    idt_set_gate((uint32_t)isr13, 13);
    idt_set_gate((uint32_t)isr14, 14);
    idt_set_gate((uint32_t)isr15, 15);
    idt_set_gate((uint32_t)isr16, 16);
    idt_set_gate((uint32_t)isr17, 17);
    idt_set_gate((uint32_t)isr18, 18);
    idt_set_gate((uint32_t)isr19, 19);
    idt_set_gate((uint32_t)isr20, 20);
    idt_set_gate((uint32_t)isr21, 21);
    idt_set_gate((uint32_t)isr22, 22);
    idt_set_gate((uint32_t)isr23, 23);
    idt_set_gate((uint32_t)isr24, 24);
    idt_set_gate((uint32_t)isr25, 25);
    idt_set_gate((uint32_t)isr26, 26);
    idt_set_gate((uint32_t)isr27, 27);
    idt_set_gate((uint32_t)isr28, 28);
    idt_set_gate((uint32_t)isr29, 29);
    idt_set_gate((uint32_t)isr30, 30);
    idt_set_gate((uint32_t)isr31, 31);

    // تحميل الجدول في المعالج
   __asm__ volatile ("lidt %0" : : "m"(idtr));

}