#include "../engine/engine.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <chrono>
const float BULB_SIZE = 0.15f;
const int IMAGE_PER_WIDTH = 4;
const int IMAGE_PER_HEIGHT = 2;

struct Game {
  float x, y;
  float time;
};

struct SpriteSheet {
  int tex, columns, rows;
};

struct Animation {
  int first, count;
  float fps;
  bool loop;
};

void drawFrameFromSprite(const SpriteSheet &spriteSheet, float x, float y,
                         float hw, float hh, int frame, bool flipX) {
  int col = frame % spriteSheet.columns;
  int row = frame / spriteSheet.columns;

  float frameWidth = 1.0f / static_cast<float>(spriteSheet.columns);
  float frameHeight = 1.0f / static_cast<float>(spriteSheet.rows);

  float uvX = static_cast<float>(col + (flipX ? 1 : 0)) * frameWidth;
  float uvW = frameWidth * (flipX ? -1.0f : 1.0f);
  float uvY = static_cast<float>(row) * frameHeight;
  float uvH = frameHeight;
  drawSprite(spriteSheet.tex, x, y, hw, hh, uvX, uvY, uvW, uvH);
}

int getFrameAnimationForTime(const float time, const Animation &animation) {
  int animTimeFrame = static_cast<int>(time * animation.fps);
  if (animation.loop)
    return animation.first + (animTimeFrame % animation.count);

  return std::min(animation.first + animation.count - 1,
                  animation.first + animTimeFrame);
}

int main() {
  engineInit(800, 800, "Bulb");
  int spriteTex = loadTexture("bulb/textures/bulb-test.png", Filter::Linear);

  Game g = {};
  SpriteSheet spriteSheet = {spriteTex, IMAGE_PER_WIDTH, IMAGE_PER_HEIGHT};
  Animation flap = {0, 4, 10.0f, true};
  Animation crack = {4, 4, 6.0f, false};
  bool isFlap{true};
  bool isFlipX{false};
  auto lastTime = std::chrono::high_resolution_clock::now();
  while (!engineShouldClose()) {
    enginePollEvents();
    if (isKeyDown(GLFW_KEY_ESCAPE))
      break;

    if (isKeyDown(GLFW_KEY_LEFT))
      isFlipX = true;
    else if (isKeyDown(GLFW_KEY_RIGHT))
      isFlipX = false;

    auto now = std::chrono::high_resolution_clock::now();
    float dt = std::chrono::duration<float>(now - lastTime).count();
    lastTime = now;
    dt = std::min(dt, 0.05f);

    if (isKeyPressed(GLFW_KEY_SPACE)) {
      isFlap = false;
      g.time = 0;
    }

    g.time += dt;
    const Animation current = isFlap ? flap : crack;
    int frame = getFrameAnimationForTime(g.time, current);

    engineBeginFrame();
    drawFrameFromSprite(spriteSheet, g.x, g.y, BULB_SIZE, BULB_SIZE, frame,
                        isFlipX);
    engineEndFrame();
  }

  engineShutdown();
  return 0;
}
