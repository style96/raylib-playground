#include "blink_overlay.h"

#include "raylib.h"

void DrawBlinkOverlay(float closure, int logicalWidth, int logicalHeight) {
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

  if (closure >= fullyClosed) {
    DrawRectangle(screenLeft, screenTop, logicalWidth, logicalHeight, BLACK);
    return;
  }
  const int meetingY = logicalHeight * lidMeetingHeightPercent / percentScale;
  const int centerX = static_cast<int>(logicalWidth * horizontalCenterRatio);

  const int upperLidHeight = static_cast<int>(meetingY * closure);
  const int lowerLidHeight =
      static_cast<int>((logicalHeight - meetingY) * closure);
  const int lowerLidTopY = logicalHeight - lowerLidHeight;

  // The curve peaks at half closure and flattens at both ends.
  const float openness = fullyClosed - closure;
  const float curveStrength = closure * openness;
  const float curveRadiusX = logicalWidth * curveRadiusToWidthRatio;
  const float curveRadiusY =
      logicalHeight * curveRadiusToHeightRatio * curveStrength;

  DrawRectangle(screenLeft, screenTop, logicalWidth, upperLidHeight, BLACK);
  DrawRectangle(screenLeft, lowerLidTopY, logicalWidth, lowerLidHeight, BLACK);

  DrawEllipse(centerX, upperLidHeight, curveRadiusX, curveRadiusY, BLACK);
  DrawEllipse(centerX, lowerLidTopY, curveRadiusX, curveRadiusY, BLACK);
}
