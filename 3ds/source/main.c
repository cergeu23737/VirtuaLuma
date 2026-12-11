#include <3ds.h>
#include <stdio.h>

int main(int argc, char **argv) {
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    printf("\x1b[1;1H");
    printf("VirtuaLuma\n");
    printf("3DS homebrew prototype\n");
    printf("------------------------------\n\n");
    printf("Welcome to VirtuaLuma.\n\n");
    printf("This is the first CIA application shell.\n");
    printf("Diagnostics and compatibility checks\n");
    printf("will be added in later builds.\n\n");
    printf("Press START to exit.\n");

    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) {
            break;
        }
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
