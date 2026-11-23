#include "app/application.h"
#include "input/mock_blink_source.h"

int main() {
  MockBlinkSource mockBlink;
  Application app{mockBlink};
  app.Run();
  return 0;
}