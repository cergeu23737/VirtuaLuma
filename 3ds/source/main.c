#include <3ds.h>
#include <stdbool.h>
#include <stdio.h>

#include "virtualuma_host.h"
#include "virtualuma/protocol.h"

typedef enum {
    PAGE_HOME = 0,
    PAGE_DIAGNOSTICS,
    PAGE_ABOUT,
} Page;

static PrintConsole top_screen;
static PrintConsole bottom_screen;
static bool host_connected = false;
static u32 host_protocol = 0;
static u32 host_capabilities = 0;
static u32 plugin_loader_flags = 0;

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
        if (host_connected) {
            printf("  AzaharPlus bridge: CONNECTED\n");
            printf("  Protocol: %u.%u.%u\n",
                   (unsigned int)((host_protocol >> 16) & 0xFF),
                   (unsigned int)((host_protocol >> 8) & 0xFF),
                   (unsigned int)(host_protocol & 0xFF));
            printf("  Capabilities: 0x%08lX\n", (unsigned long)host_capabilities);
            printf("  LayeredFS: %s\n",
                   (host_capabilities & VIRTUALUMA_CAP_LAYEREDFS) ? "available" : "unavailable");
            printf("  Cheat engine: %s\n",
                   (host_capabilities & VIRTUALUMA_CAP_CHEAT_ENGINE) ? "available" : "unavailable");
            if ((host_capabilities & VIRTUALUMA_CAP_PLUGIN_LOADER_STATUS) != 0) {
                printf("  PLG_LDR: %s\n",
                       (plugin_loader_flags & VIRTUALUMA_PLUGIN_LOADER_AVAILABLE) ? "available" : "unavailable");
                printf("  Plugin loader: %s\n",
                       (plugin_loader_flags & VIRTUALUMA_PLUGIN_LOADER_ENABLED) ? "enabled" : "disabled");
                printf("  Game changes: %s\n",
                       (plugin_loader_flags & VIRTUALUMA_PLUGIN_LOADER_GAME_CHANGE_ALLOWED) ? "allowed" : "blocked");
                printf("  Plugin loaded: %s\n",
                       (plugin_loader_flags & VIRTUALUMA_PLUGIN_LOADED) ? "yes" : "no");
            } else {
                printf("  PLG_LDR status: not exposed\n");
            }
        } else {
            printf("  AzaharPlus bridge: NOT DETECTED\n");
            printf("  Host integration is not installed.\n");
        }
        printf("\n  Read-only diagnostics only.\n\n");
        printf("  [B] Back\n");
        break;
    case PAGE_ABOUT:
        printf("  VirtuaLuma is an independent homebrew\n");
        printf("  project inspired by selected ideas from\n");
        printf("  the 3DS homebrew ecosystem.\n\n");
        printf("  The optional vlu:U bridge requires a\n");
        printf("  compatible AzaharPlus build.\n\n");
        printf("  [B] Back\n");
        break;
    }
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    host_connected = R_SUCCEEDED(
        virtualuma_host_probe(&host_protocol, &host_capabilities, &plugin_loader_flags));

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
