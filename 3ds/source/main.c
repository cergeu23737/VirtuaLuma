#include <3ds.h>
#include <stdio.h>

typedef enum {
    PAGE_HOME = 0,
    PAGE_DIAGNOSTICS,
    PAGE_ABOUT,
} Page;

static void draw_page(Page page) {
    consoleClear();
    printf("\x1b[1;1H");
    printf("\x1b[1;36mVirtuaLuma\x1b[0m  |  0.0.1-alpha\n");
    printf("----------------------------------------\n\n");

    switch (page) {
    case PAGE_HOME:
        printf("Virtual 3DS companion application\n\n");
        printf("  [A] Diagnostics\n");
        printf("  [X] About VirtuaLuma\n");
        printf("  [START] Exit\n\n");
        printf("This is an early homebrew prototype.\n");
        break;
    case PAGE_DIAGNOSTICS:
        printf("DIAGNOSTICS\n\n");
        printf("  Application: running\n");
        printf("  Input:       available\n");
        printf("  Graphics:    initialized\n");
        printf("  Runtime:     Nintendo 3DS homebrew\n\n");
        printf("These are app-level checks only.\n");
        printf("No privileged system access is claimed.\n\n");
        printf("  [B] Back\n");
        break;
    case PAGE_ABOUT:
        printf("ABOUT\n\n");
        printf("VirtuaLuma is an independent homebrew\n");
        printf("project inspired by selected ideas from\n");
        printf("the 3DS homebrew ecosystem.\n\n");
        printf("It is not Luma3DS and does not require\n");
        printf("Luma3DS files. Ordinary CIA permissions\n");
        printf("do not grant privileged firmware access.\n\n");
        printf("  [B] Back\n");
        break;
    }
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    Page page = PAGE_HOME;
    draw_page(page);

    while (aptMainLoop()) {
        hidScanInput();
        const u32 down = hidKeysDown();

        if (down & KEY_START) {
            break;
        }

        if (page == PAGE_HOME && (down & KEY_A)) {
            page = PAGE_DIAGNOSTICS;
            draw_page(page);
        } else if (page == PAGE_HOME && (down & KEY_X)) {
            page = PAGE_ABOUT;
            draw_page(page);
        } else if (page != PAGE_HOME && (down & KEY_B)) {
            page = PAGE_HOME;
            draw_page(page);
        }

        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
