#include "framebuffer.h"
#include "interrupts.h"
#include "io.h"
#include "type.h"

#define LINE_MAX 128

static s32int str_eq(const char *a, const char *b) {
    u32int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

static void skip_spaces(char **ptr) {
    while (**ptr == ' ' || **ptr == '\t') {
        (*ptr)++;
    }
}

static char *split_arg(char *line) {
    char *p = line;
    skip_spaces(&p);
    if (*p == '\0') {
        return 0;
    }

    char *cmd = p;
    while (*p != '\0' && *p != ' ' && *p != '\t') {
        p++;
    }

    if (*p == '\0') {
        return cmd;
    }

    *p = '\0';
    p++;
    skip_spaces(&p);
    return cmd;
}

static char *get_arg_after_cmd(char *line) {
    char *p = line;
    skip_spaces(&p);
    while (*p != '\0' && *p != ' ' && *p != '\t') {
        p++;
    }
    if (*p == '\0') {
        return "";
    }
    *p = '\0';
    p++;
    skip_spaces(&p);
    return p;
}

static void execute_command(char *line) {
    char *cmd = split_arg(line);
    if (cmd == 0 || *cmd == '\0') {
        return;
    }

    char *arg = get_arg_after_cmd(line);

    if (str_eq(cmd, "help")) {
        fb_write("Available commands:\n");
        fb_write("  help     - Show this command list\n");
        fb_write("  echo     - Print text back to screen\n");
        fb_write("  clear    - Clear the screen\n");
        fb_write("  version  - Display OS version info\n");
        fb_write("  shutdown - Halt/power off the system\n");
    } else if (str_eq(cmd, "echo")) {
        fb_write(arg);
        fb_putc('\n');
    } else if (str_eq(cmd, "clear")) {
        fb_clear();
    } else if (str_eq(cmd, "version")) {
        fb_write("MyOS v0.2 (x86 Bare-Metal Interrupt Shell)\n");
    } else if (str_eq(cmd, "shutdown")) {
        fb_write("Shutting down...\n");
        /* QEMU / Bochs power-off port */
        outw(0x604, 0x2000);
        while (1) {
            __asm__ volatile ("cli; hlt");
        }
    } else {
        fb_write("Unknown command: ");
        fb_write(cmd);
        fb_putc('\n');
    }
}

void kmain(void) {
    fb_clear();
    fb_write("Booting MyOS...\n");
    interrupts_init();
    fb_write("Interrupts enabled. Type 'help' to begin.\n\n");

    char line[LINE_MAX];
    while (1) {
        fb_write("myos> ");
        readline(line, LINE_MAX);
        execute_command(line);
    }
}