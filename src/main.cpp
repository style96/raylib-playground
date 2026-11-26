#include "app/application.h"
#include "input/mock_blink_source.h"
#include "input/smartspectra_source.h"

int main() {
  SmartSpectraSource smartSpectraSource;
  if (!smartSpectraSource.Start()) {
    return 1;
  }
  Application app{smartSpectraSource};
  app.Run(&smartSpectraSource);
  return 0;
}
