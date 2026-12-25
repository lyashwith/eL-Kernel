#include "terminal.h"
#include "flanterm/flanterm.h"
#include "flanterm/flanterm_backends/fb.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static struct flanterm_context *ft_ctx = NULL;

void terminal_init(struct limine_framebuffer *fb)
{
    if (fb == NULL) {
        return;
    }

    ft_ctx = flanterm_fb_init(
        NULL,
        NULL,
        (uint32_t *)fb->address,
        (size_t)fb->width,
        (size_t)fb->height,
        (size_t)fb->pitch,
        fb->red_mask_size,
        fb->red_mask_shift,
        fb->green_mask_size,
        fb->green_mask_shift,
        fb->blue_mask_size,
        fb->blue_mask_shift,
        NULL,
        NULL, NULL,
        NULL, NULL,
        NULL, NULL,
        NULL, 0, 0, 1,
        1, 1,
        0,
        FLANTERM_FB_ROTATE_0,
        true
    );
}

void terminal_clear(void)
{
    if (ft_ctx == NULL) {
        return;
    }

    flanterm_clear(ft_ctx, true);
}

void terminal_putchar(char c)
{
    if (ft_ctx == NULL) {
        return;
    }

    if (c == '\n') {
        flanterm_write(ft_ctx, "\r\n", 2);
        return;
    }

    if (c == '\b') {
        flanterm_write(ft_ctx, "\b \b", 3);
        return;
    }

    flanterm_write(ft_ctx, &c, 1);
}