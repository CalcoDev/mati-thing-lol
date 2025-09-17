// mydump_nolib.c
// Built for Linux x86_64, PIE, no libc, no SSE/AVX.

#define SYS_write 1

static long sys_write(int fd, const void *buf, unsigned long len) {
    long ret;
    __asm__ volatile(
        "syscall"
        : "=a"(ret)
        : "a"(SYS_write), "D"(fd), "S"(buf), "d"(len)
        : "rcx", "r11", "memory");
    return ret;
}

static void hex64(char *out, unsigned long v) {
    static const char H[] = "0123456789abcdef";
    out[0] = '0'; out[1] = 'x';
    for (int i = 0; i < 16; i++) {
        unsigned shift = (15 - i) * 4;
        out[2 + i] = H[(v >> shift) & 0xF];
    }
}

__attribute__((used))
void dump_regs(unsigned long addr,
               unsigned long rax, unsigned long rbx, unsigned long rcx, unsigned long rdx,
               unsigned long rsi, unsigned long rdi, unsigned long rsp, unsigned long rbp) {
    char buf[512];
    int off = 0;

    // helper to append literal
    #define APP(lit) do { \
        const char *p = lit; \
        for (unsigned i = 0; i < sizeof(lit) - 1; i++) buf[off++] = p[i]; \
    } while (0)

    // helper to append hex
    #define APPHEX(label, val) do { \
        APP(label); \
        char t[18]; hex64(t, (unsigned long)(val)); \
        for (int i = 0; i < 18; i++) buf[off++] = t[i]; \
        buf[off++] = ' '; \
    } while (0)

    APPHEX("addr=", addr);
    APPHEX("RAX=", rax);
    APPHEX("RBX=", rbx);
    APPHEX("RCX=", rcx);
    APPHEX("RDX=", rdx);
    APPHEX("RSI=", rsi);
    APPHEX("RDI=", rdi);
    APPHEX("RSP=", rsp);
    APPHEX("RBP=", rbp);
    buf[off - 1] = '\n'; // replace last space with newline

    sys_write(2, buf, (unsigned long)off);
}