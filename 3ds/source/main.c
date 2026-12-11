#include <3ds.h>
#include <stdio.h>

typedef enum {
    PAGE_HOME = 0,
    PAGE_DIAGNOSTICS,
    PAGE_ABOUT,
} Page;

static PrintConsole top_screen;
static PrintConsole bottom_screen;

static void draw_page(Page page) {
    consoleSelect(&top_screen);
    consoleClear();
    printf("\x1b[1;36mV I R T U A L U M A\x1b[0m\n");
    printf("----------------------------------------\n\n");
    printf("        VIRTUAL 3DS COMPANION\n\n");
    printf("        Application status: READY\n");
    printf("        Build: 0.0.1-alpha\n\n");
    printf("        Independent homebrew project\n");
    printf("\n\n");
    printf("        This is an early prototype.");

    consoleSelect(&bottom_screen);
    consoleClear();
    printf("\x1b[1;36m");
    switch (page) {
    case PAGE_HOME:
        printf("MAIN MENU\n");
        break;
    case PAGE_DIAGNOSTICS:
        printf("DIAGNOSTICS\n");
        break;
    case PAGE_ABOUT:
        printf("ABOUT VIRTUALUMA\n");
        break;
    }
    printf("\x1b[0m");
    printf("----------------------------------------\n\n");

    switch (page) {
    case PAGE_HOME:
        printf("  [A] Diagnostics\n\n");
        printf("  [X] About VirtuaLuma\n\n");
        printf("  [START] Exit\n\n");
        printf("Select a page with the buttons.\n");
        break;
    case PAGE_DIAGNOSTICS:
        printf("  Application: running\n");
        printf("  Input:       available\n");
        printf("  Graphics:    initialized\n");
        printf("  Runtime:     3DS homebrew\n\n");
        printf("  These are app-level checks only.\n");
        printf("  No privileged system access is claimed.\n\n");
        printf("  [B] Back\n");
        break;
    case PAGE_ABOUT:
        printf("  VirtuaLuma is an independent homebrew\n");
        printf("  project inspired by selected ideas from\n");
        printf("  the 3DS homebrew ecosystem.\n\n");
        printf("  It is not Luma3DS and does not require\n");
        printf("  Luma3DS files.\n\n");
        printf("  [B] Back\n");
        break;
    }
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    gfxInitDefault();
    consoleInit(GFX_TOP, &top_screen);
    consoleInit(GFX_BOTTOM, &bottom_screen);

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
