#include "application.h"
#include <cstdlib>
#include <cstdio>
#include <string_view>
#include "../../input/mock_blink_source.h"

#ifdef PLAYGROUND_HAS_SMARTSPECTRA
#include "../../input/smartspectra_source.h"
#endif


int main(int argc, char **argv) {
    if (argc > 1 && std::string_view(argv[1]) == "--esp32") {
#ifdef PLAYGROUND_HAS_ESP32_LINK
        if (argc != 3 || argv[2][0] == '\0') {
            std::fputs("Usage: raylib_playground --esp32 PORT\n", stderr);
            return EXIT_FAILURE;
        }
        MockBlinkSource source;
        Application app{source};
        return app.Run(nullptr, argv[2]) ? EXIT_SUCCESS : EXIT_FAILURE;
#else
        std::fputs("Build with PLAYGROUND_ENABLE_ESP32_LINK=ON to use --esp32.\n", stderr);
        return EXIT_FAILURE;
#endif
    }
#ifdef PLAYGROUND_HAS_SMARTSPECTRA
    SmartSpectraSource source;
    if (!source.Start()) {
        return EXIT_FAILURE;
    }

    Application app{ source };
    return app.Run(&source) ? EXIT_SUCCESS : EXIT_FAILURE;
#else
    MockBlinkSource source;
    Application app{ source };
    return app.Run() ? EXIT_SUCCESS : EXIT_FAILURE;
#endif
}