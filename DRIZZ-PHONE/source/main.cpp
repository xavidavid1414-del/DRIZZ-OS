#include <3ds.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    gfxInitDefault();

    PrintConsole topScreen;
    PrintConsole bottomScreen;
    consoleInit(GFX_TOP, &topScreen);
    consoleInit(GFX_BOTTOM, &bottomScreen);

    int selected = 0;
    const char* apps[] = {"DRIZZ CHAT", "DRIZZ TIKTOK", "DRIZZ SOCIAL", "SETTINGS"};
    const int appCount = 4;

    while (aptMainLoop()) {
        hidScanInput();
        const u32 down = hidKeysDown();
        if (down & KEY_START) break;
        if (down & KEY_UP) selected = (selected + appCount - 1) % appCount;
        if (down & KEY_DOWN) selected = (selected + 1) % appCount;

        consoleSelect(&topScreen);
        consoleClear();
        printf("DRIZZ PHONE\n");
        printf("New Nintendo 2DS XL | Wi-Fi device\n\n");
        printf("Your console. Your apps.\n\n");
        for (int i = 0; i < appCount; ++i) {
            printf("%s %s\n", i == selected ? ">" : " ", apps[i]);
        }
        printf("\nSTATUS: native shell prototype\n");
        printf("Online services are not connected yet.\n");

        consoleSelect(&bottomScreen);
        consoleClear();
        printf("DRIZZ PHONE CONTROLS\n\n");
        printf("UP / DOWN  Select app\n");
        printf("A          Open (not implemented)\n");
        printf("START      Exit\n\n");
        printf("REAL SERVICE ACCESS\n");
        printf("Each platform needs a supported\n");
        printf("connection method and console test.\n");

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
