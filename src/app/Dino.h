#include <raylib.h>

class Dino {
private:
  Rectangle player{0, 0, 0, 0};
  Color color = BLACK;

public:
  Dino() = default;
  ~Dino() = default;
  void render();
  void update(float dt);
  Vector2 getPosition();
  Vector2 getSize();
};
