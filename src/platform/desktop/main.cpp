#include "application.h"
#include <cstdlib>

#ifdef PLAYGROUND_HAS_SMARTSPECTRA
#include "../../input/smartspectra_source.h"
#else
#include "../../input/mock_blink_source.h"
#endif


int main() {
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