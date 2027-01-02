#include<stdint.h>

struct idtentry{
   uint16_t offset_low;      // offset bits 0..15
   uint16_t selector;        // a code segment selector in GDT or LDT
   uint8_t  ist;             // bits 0..2 holds Interrupt Stack Table offset, rest of bits zero.
   uint8_t  type_attributes; // gate type, dpl, and p fields
   uint16_t offset_mid;      // offset bits 16..31
   uint32_t offset_high;     // offset bits 32..63
   uint32_t zero;            // reserved
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit; /* size of IDT in bytes - 1 */
    uint64_t base;  /* base address of idt[] */
} __attribute__((packed));