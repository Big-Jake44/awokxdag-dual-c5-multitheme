#pragma once
// Shared touch-calibration solver and mapper for Dual C5 Touch.
// Used by firmware and by the host simulation.

#include <stdint.h>

struct TouchCalSolution {
  int xMin;
  int xMax;
  int yMin;
  int yMax;
  bool swapAxes;
  bool valid;
};

inline int touchCalAbs(int v) { return v < 0 ? -v : v; }

inline int touchCalRoundDiv(int numerator, int denominator) {
  if (denominator < 0) {
    numerator = -numerator;
    denominator = -denominator;
  }
  if (denominator == 0) return 0;
  if (numerator >= 0) return (numerator + denominator / 2) / denominator;
  return -((-numerator + denominator / 2) / denominator);
}

inline bool touchCalRawOk(int v) {
  return v >= 0 && v <= 4095;
}

// Extrapolated edge endpoints may fall outside the 12-bit ADC range when the
// panel's raw span is wide. Keep the unclamped linear endpoints so mapping
// stays accurate; screen coordinates are clamped later.
inline bool touchCalSpanOk(int a, int b) {
  const int span = touchCalAbs(a - b);
  return a >= -800 && a <= 4895 && b >= -800 && b <= 4895 && span >= 800;
}

// Corner order: 0 TL, 1 TR, 2 BL, 3 BR.
// Axes are swapped when left-to-right motion changes raw Y more than raw X.
inline bool touchCalDetectSwap(const int* rawX, const int* rawY) {
  const int horizX = touchCalAbs(rawX[1] - rawX[0]) + touchCalAbs(rawX[3] - rawX[2]);
  const int horizY = touchCalAbs(rawY[1] - rawY[0]) + touchCalAbs(rawY[3] - rawY[2]);
  return horizY > horizX;
}

inline bool touchCalCornersConsistent(const int* rawX, const int* rawY, bool swapAxes) {
  int ax[4];
  int ay[4];
  for (int i = 0; i < 4; ++i) {
    ax[i] = swapAxes ? rawY[i] : rawX[i];
    ay[i] = swapAxes ? rawX[i] : rawY[i];
  }
  const int leftX = (ax[0] + ax[2]) / 2;
  const int rightX = (ax[1] + ax[3]) / 2;
  const int topY = (ay[0] + ay[1]) / 2;
  const int botY = (ay[2] + ay[3]) / 2;
  const int dx = touchCalAbs(rightX - leftX);
  const int dy = touchCalAbs(botY - topY);
  if (dx < 800 || dy < 800) return false;
  // The two left corners must share raw X, the two right corners must share
  // raw X, and each horizontal pair must share raw Y. A press carried over
  // from the previous target breaks this and is rejected.
  if (touchCalAbs(ax[0] - ax[2]) > dx / 3) return false;
  if (touchCalAbs(ax[1] - ax[3]) > dx / 3) return false;
  if (touchCalAbs(ay[0] - ay[1]) > dy / 3) return false;
  if (touchCalAbs(ay[2] - ay[3]) > dy / 3) return false;
  return true;
}

inline TouchCalSolution touchCalSolve(const int* rawX, const int* rawY) {
  TouchCalSolution out = {0, 0, 0, 0, false, false};
  for (int i = 0; i < 4; ++i) {
    if (!touchCalRawOk(rawX[i]) || !touchCalRawOk(rawY[i])) return out;
  }
  out.swapAxes = touchCalDetectSwap(rawX, rawY);
  if (!touchCalCornersConsistent(rawX, rawY, out.swapAxes)) return out;

  int ax[4];
  int ay[4];
  for (int i = 0; i < 4; ++i) {
    ax[i] = out.swapAxes ? rawY[i] : rawX[i];
    ay[i] = out.swapAxes ? rawX[i] : rawY[i];
  }
  const int leftX = (ax[0] + ax[2]) / 2;
  const int rightX = (ax[1] + ax[3]) / 2;
  const int topY = (ay[0] + ay[1]) / 2;
  const int botY = (ay[2] + ay[3]) / 2;
  const int dx = rightX - leftX;
  const int dy = botY - topY;
  // Targets are inset 20 px. Left/right targets are 199 px apart, top/bottom
  // targets are 279 px apart. Extrapolate from those insets to the panel edges.
  out.xMin = leftX - touchCalRoundDiv(20 * dx, 199);
  out.xMax = rightX + touchCalRoundDiv(20 * dx, 199);
  out.yMin = topY - touchCalRoundDiv(20 * dy, 279);
  out.yMax = botY + touchCalRoundDiv(20 * dy, 279);
  out.valid = touchCalSpanOk(out.xMin, out.xMax) && touchCalSpanOk(out.yMin, out.yMax);
  return out;
}

inline int touchCalMapAxis(int value, int inMin, int inMax, int outMin, int outMax) {
  if (inMax == inMin) return outMin;
  return static_cast<int>((static_cast<int32_t>(value - inMin) * (outMax - outMin)) /
                              (inMax - inMin) +
                          outMin);
}

inline int touchCalClamp(int value, int lo, int hi) {
  if (value < lo) return lo;
  if (value > hi) return hi;
  return value;
}

inline void touchCalMapPoint(int rawX, int rawY, int xMin, int xMax, int yMin, int yMax,
                             bool swapAxes, int width, int height, int& screenX, int& screenY) {
  const int axisX = swapAxes ? rawY : rawX;
  const int axisY = swapAxes ? rawX : rawY;
  screenX = touchCalClamp(touchCalMapAxis(axisX, xMin, xMax, 0, width - 1), 0, width - 1);
  screenY = touchCalClamp(touchCalMapAxis(axisY, yMin, yMax, 0, height - 1), 0, height - 1);
}
