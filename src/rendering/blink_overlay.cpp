#include "blink_overlay.h"

#include "raylib.h"

void DrawBlinkOverlay(float closure) {
  constexpr float fullyOpen = 0.0f;
  constexpr float fullyClosed = 1.0f;

  constexpr int screenLeft = 0;
  constexpr int screenTop = 0;
  constexpr int percentScale = 100;
  constexpr int lidMeetingHeightPercent = 60;

  constexpr float horizontalCenterRatio = 0.5f;
  constexpr float curveRadiusToWidthRatio = 0.65f;
  constexpr float curveRadiusToHeightRatio = 0.18f;

  if (closure <= fullyOpen) {
    return;
  }

  const int screenWidth = GetScreenWidth();
  const int screenHeight = GetScreenHeight();

  if (closure >= fullyClosed) {
    DrawRectangle(screenLeft, screenTop, screenWidth, screenHeight, BLACK);
    return;
  }
  const int meetingY = screenHeight * lidMeetingHeightPercent / percentScale;
  const int centerX = static_cast<int>(screenWidth * horizontalCenterRatio);

  const int upperLidHeight = static_cast<int>(meetingY * closure);
  const int lowerLidHeight =
      static_cast<int>((screenHeight - meetingY) * closure);
  const int lowerLidTopY = screenHeight - lowerLidHeight;

  // The curve peaks at half closure and flattens at both ends.
  const float openness = fullyClosed - closure;
  const float curveStrength = closure * openness;
  const float curveRadiusX = screenWidth * curveRadiusToWidthRatio;
  const float curveRadiusY =
      screenHeight * curveRadiusToHeightRatio * curveStrength;

  DrawRectangle(screenLeft, screenTop, screenWidth, upperLidHeight, BLACK);
  DrawRectangle(screenLeft, lowerLidTopY, screenWidth, lowerLidHeight, BLACK);

  DrawEllipse(centerX, upperLidHeight, curveRadiusX, curveRadiusY, BLACK);
  DrawEllipse(centerX, lowerLidTopY, curveRadiusX, curveRadiusY, BLACK);
}