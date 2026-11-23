#include "app/application.h"
#include "input/mock_blink_source.h"
#include "input/smartspectra_source.h"

int main() {
  // MockBlinkSource mockBlink;
  SmartSpectraSource smartSpectraSource;
  Application app{smartSpectraSource};
  app.Run();
  return 0;
}