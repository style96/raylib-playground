#include "Cactus.h"

Cactus::Cactus() {}
Cactus::~Cactus() {}
void Cactus::render() { Obstacle::render(); }
void Cactus::update(float dt) { Obstacle::update(dt); }