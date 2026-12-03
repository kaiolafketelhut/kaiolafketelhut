#include <stdio.h>
int main(int argc, char **argv) {
    printf("Hello, World!\n");
    if (argc > 1) {
        FILE *f = fopen(argv[1], "r");
        if (f) { char l[512]; while (fgets(l, sizeof l, f)) fputs(l, stdout); fclose(f); }
    }
    printf("\nPress Enter to exit...");
    getchar();
    return 0;
}
