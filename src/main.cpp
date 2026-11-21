#include "app/app_config.h"
#include "app/application.h"
#include "input/mock_blink_source.h"
#include "raylib.h"

int main() {
  MockBlinkSource mockBlink;
  Application app{mockBlink};
  app.Run();
  return 0;
}