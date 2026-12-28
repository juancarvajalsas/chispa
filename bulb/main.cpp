#include "../engine/engine.h"
#include <GLFW/glfw3.h>
const float BULB_SIZE = 0.15f;
const int IMAGE_PER_WIDTH = 4;
const int IMAGE_PER_HEIGHT = 2;
const int TOTAL_IMAGES = IMAGE_PER_WIDTH * IMAGE_PER_HEIGHT;

struct Game {
  float x, y;
};

struct SpriteSheet {
  int tex, columns, rows;
};

void drawFrameFromSprite(const SpriteSheet &spriteSheet, float x, float y,
                         float hw, float hh, int frame) {
  int col = frame % spriteSheet.columns;
  int row = frame / spriteSheet.columns;

  float frameWidth = 1.0f / static_cast<float>(spriteSheet.columns);
  float frameHeight = 1.0f / static_cast<float>(spriteSheet.rows);

  float uvX = static_cast<float>(col) * frameWidth;
  float uvW = frameWidth;
  float uvY = static_cast<float>(row) * frameHeight;
  float uvH = frameHeight;
  drawSprite(spriteSheet.tex, x, y, hw, hh, uvX, uvY, uvW, uvH);
}

int main() {
  engineInit(800, 800, "Bulb");
  int spriteTex = loadTexture("bulb/textures/bulb-test.png", Filter::Linear);

  Game g = {};
  int frame = 0;
  SpriteSheet spriteSheet = {spriteTex, IMAGE_PER_WIDTH, IMAGE_PER_HEIGHT};

  while (!engineShouldClose()) {
    enginePollEvents();
    if (isKeyDown(GLFW_KEY_ESCAPE))
      break;

    if (isKeyPressed(GLFW_KEY_UP))
      frame++;
    if (isKeyPressed(GLFW_KEY_DOWN))
      frame--;

    if (frame >= TOTAL_IMAGES)
      frame = 0;
    if (frame < 0)
      frame = TOTAL_IMAGES - 1;

    engineBeginFrame();
    drawFrameFromSprite(spriteSheet, g.x, g.y, BULB_SIZE, BULB_SIZE, frame);
    engineEndFrame();
  }

  engineShutdown();
  return 0;
}
