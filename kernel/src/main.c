
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdnoreturn.h>
#include <limine.h>

#include "terminal.h"
#include "kprintf.h"
#include "keyboard.h"
#include "boot_art.h"
#include "buffer.h"
#include "arch/x86_64/idt.h"

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] =
    LIMINE_BASE_REVISION(6);

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0
};

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start_marker[] =
    LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end_marker[] =
    LIMINE_REQUESTS_END_MARKER;

static noreturn void hcf(void)
{
    for (;;) {
        asm volatile ("hlt" ::: "memory");
    }
}
void print_boot_art(void);
void kmain(void)
{
    if (LIMINE_BASE_REVISION_SUPPORTED(limine_base_revision) == false) {
        hcf();
    }

    if (framebuffer_request.response == NULL ||
        framebuffer_request.response->framebuffer_count < 1) {
        hcf();
    }

    struct limine_framebuffer *framebuffer =
        framebuffer_request.response->framebuffers[0];

    if (framebuffer->memory_model != LIMINE_FRAMEBUFFER_RGB ||
        framebuffer->bpp != 32) {
        hcf();
    }

    terminal_init(framebuffer);
    clear_screen();

    kprintf("eL-Kernel booted!\n");
    kprintf("------------------\n");
    kprintf("Framebuffer ready.\n");
    kprintf("Width: %u\n", (unsigned int)framebuffer->width);
    kprintf("Height: %u\n", (unsigned int)framebuffer->height);
    kprintf("Terminal ready!\n");
    kprintf("Testing\rDone!  \n");
    kprintf("ABCDE\b\bXY\n");
    kprintf("Hello eL");
    kprintf("\nSymbols: _ = + * , ; ( ) [ ] < > %% # ' \"\n");
    print_boot_art();
    kprintf("\nType something:\n");
    for(;;){
        kscanf(small_char_buffer,small_buffer_size);
        if (!lstrcomp(small_char_buffer,"clear")){
            clear_screen();
        }
        if (!lstrcomp(small_char_buffer,"break")){
            break;
        }
        kprintf("\n%s\n",small_char_buffer);

    }
    hcf();
}
