#pragma once

#include "types.h"

struct InterruptDescriptor32;
struct idt_ptr;
void idt_set_gate(uint32_t handler, uint8_t n);
void idt_init(void);