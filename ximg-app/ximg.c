#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PC(c) (((c) >= 32 && (c) < 127) ? (c) : '.')

static void make(const char *name, long kb) {
    unsigned long sectors, i;
    unsigned char s[512];
    FILE *f;
    if (kb < 1) { printf("Size must be at least 1 KB.\n"); return; }
    sectors = (unsigned long)kb * 2UL;
    f = fopen(name, "wb");
    if (!f) { printf("Cannot create %s\n", name); return; }
    memset(s, 0, 512);
    memcpy(s, "Midi", 4);
    s[4] = sectors & 255; s[5] = (sectors >> 8) & 255;
    s[6] = (sectors >> 16) & 255; s[7] = (sectors >> 24) & 255;
    memcpy(s + 8, "XIMG1.0 ", 8);
    s[510] = 0x55; s[511] = 0xAA;
    fwrite(s, 1, 512, f);
    memset(s, 0, 512);
    s[0] = 'R'; s[1] = 'T';
    fwrite(s, 1, 512, f);
    memset(s, 0, 512);
    for (i = 2; i < sectors; i++) fwrite(s, 1, 512, f);
    fclose(f);
    printf("Created %s (%ld KB, %lu sectors)\n", name, kb, sectors);
}

static void info(const char *name) {
    unsigned char b[1024];
    size_t n;
    FILE *f = fopen(name, "rb");
    if (!f) { printf("Cannot open %s\n", name); return; }
    n = fread(b, 1, 1024, f);
    fclose(f);
    printf("File: %s\n", name);
    if (n < 1024) { printf("File too small (%u bytes).\n", (unsigned)n); return; }
    printf("Boot Sig [510-511]: %02X%02X -> %s\n", b[510], b[511],
           (b[510] == 0x55 && b[511] == 0xAA) ? "OK" : "BAD");
    printf("Mac Type [0-3]: %02X%02X%02X%02X = '%c%c%c%c'\n",
           b[0], b[1], b[2], b[3], PC(b[0]), PC(b[1]), PC(b[2]), PC(b[3]));
    if (b[512] == 'R' && b[513] == 'T')
        printf("TIER ID 0x5254 ('RT'): FOUND at offset 512\n");
    else {
        printf("TIER ID 0x5254 ('RT'): NOT FOUND at offset 512\n");
        printf("0x0200 %02X %02X <-- DIFF\n", b[512], b[513]);
    }
}

int main(int argc, char **argv) {
    char name[260], path[600], buf[64];
    long kb = 1440;
    const char *home;
    if (argc > 1) {
        info(argv[1]);
        printf("\nPress Enter to exit...");
        getchar();
        return 0;
    }
    printf("XIMG image maker (Midi)\nFile name [disk.ximg]: ");
    if (!fgets(name, sizeof name, stdin)) return 0;
    name[strcspn(name, "\r\n")] = 0;
    if (!name[0]) strcpy(name, "disk.ximg");
    printf("Size in KB [1440]: ");
    if (fgets(buf, sizeof buf, stdin)) { long v = atol(buf); if (v > 0) kb = v; }
    home = getenv("USERPROFILE");
    if (home && !strchr(name, '\\') && !strchr(name, '/') && !strchr(name, ':'))
        snprintf(path, sizeof path, "%s\\Documents\\%s", home, name);
    else
        snprintf(path, sizeof path, "%s", name);
    make(path, kb);
    printf("\nPress Enter to exit...");
    getchar();
    return 0;
}
