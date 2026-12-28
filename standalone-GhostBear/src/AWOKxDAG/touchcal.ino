// On-device 4-corner touch calibration for Dual C5 Touch.
// Stored separately from device settings so theme and preferences stay intact.

int touchCalXMin = AwokTouchCalibration::kXMin;
int touchCalXMax = AwokTouchCalibration::kXMax;
int touchCalYMin = AwokTouchCalibration::kYMin;
int touchCalYMax = AwokTouchCalibration::kYMax;
bool touchCalSwapAxes = false;

// True only while valid calibration values are stored in NVS "awok_tcal".
bool touchCalHasSaved = false;
// True when calibration was launched automatically on first boot (return to
// Home afterwards); false when launched manually from Settings > Diagnostics.
bool touchCalReturnHome = false;
// Ignore any contact that is already down when calibration starts, including
// the Settings button press that launched it, until it has been released.
bool touchCalAwaitRelease = false;
uint32_t touchCalReleaseSeenMs = 0;
constexpr uint32_t kTouchCalReleaseSettleMs = 350;
constexpr int kTouchCalReleaseSamples = 8;
constexpr int kTouchCalFormatVersion = 2;

enum TouchCalPhase : uint8_t {
  kTouchCalIdle = 0,
  kTouchCalWaitPress,
  kTouchCalCollect,
  kTouchCalWaitRelease,
  kTouchCalDebounce,
  kTouchCalResult
};

// Wait after the finger lands before sampling, so XPT2046 contact bounce
// is not stored. Then take the 5 median samples about 10 ms apart.
constexpr uint32_t kTouchCalPressSettleMs = 60;
constexpr uint32_t kTouchCalSampleIntervalMs = 10;

TouchCalPhase touchCalPhase = kTouchCalIdle;
int touchCalTarget = 0;
int touchCalSampleCount = 0;
int touchCalSamplesX[5] = {};
int touchCalSamplesY[5] = {};
int touchCalRawX[4] = {};
int touchCalRawY[4] = {};
int touchCalReleaseCount = 0;
uint32_t touchCalActivityMs = 0;
uint32_t touchCalPressMs = 0;
uint32_t touchCalLastSampleMs = 0;
uint32_t touchCalReleaseMs = 0;
uint32_t touchCalResultMs = 0;
String touchCalResultText;
String touchCalNotice;

static int touchCalMedian5(int* values) {
  int sorted[5];
  for (int i = 0; i < 5; ++i) sorted[i] = values[i];
  for (int i = 1; i < 5; ++i) {
    const int key = sorted[i];
    int j = i - 1;
    while (j >= 0 && sorted[j] > key) {
      sorted[j + 1] = sorted[j];
      --j;
    }
    sorted[j + 1] = key;
  }
  return sorted[2];
}

void loadTouchCalibration() {
  touchCalHasSaved = false;
  touchCalSwapAxes = false;
  touchCalXMin = AwokTouchCalibration::kXMin;
  touchCalXMax = AwokTouchCalibration::kXMax;
  touchCalYMin = AwokTouchCalibration::kYMin;
  touchCalYMax = AwokTouchCalibration::kYMax;
  Preferences preferences;
  if (!preferences.begin("awok_tcal", true)) return;
  const int ver = preferences.getInt("ver", 0);
  const bool haveX = preferences.isKey("xmin");
  if (ver != kTouchCalFormatVersion || !haveX) {
    preferences.end();
    if (ver != 0 || haveX) {
      Serial.println("[tcal] stored calibration is an older format; ignoring it");
    }
    return;
  }
  const int xmin = preferences.getInt("xmin", touchCalXMin);
  const int xmax = preferences.getInt("xmax", touchCalXMax);
  const int ymin = preferences.getInt("ymin", touchCalYMin);
  const int ymax = preferences.getInt("ymax", touchCalYMax);
  const int swap = preferences.getInt("swap", 0);
  preferences.end();
  if (!touchCalSpanOk(xmin, xmax) || !touchCalSpanOk(ymin, ymax)) {
    Serial.println("[tcal] stored calibration invalid; using stock endpoints");
    return;
  }
  touchCalXMin = xmin;
  touchCalXMax = xmax;
  touchCalYMin = ymin;
  touchCalYMax = ymax;
  touchCalSwapAxes = swap != 0;
  touchCalHasSaved = true;
  Serial.printf("[tcal] loaded x=%d..%d y=%d..%d swap=%d\n",
                touchCalXMin, touchCalXMax, touchCalYMin, touchCalYMax,
                touchCalSwapAxes ? 1 : 0);
}

void clearTouchCalibration() {
  touchCalHasSaved = false;
  touchCalSwapAxes = false;
  Preferences preferences;
  if (preferences.begin("awok_tcal", false)) {
    preferences.clear();
    preferences.end();
  }
  touchCalXMin = AwokTouchCalibration::kXMin;
  touchCalXMax = AwokTouchCalibration::kXMax;
  touchCalYMin = AwokTouchCalibration::kYMin;
  touchCalYMax = AwokTouchCalibration::kYMax;
}

static bool saveTouchCalibration(int xmin, int xmax, int ymin, int ymax, bool swapAxes) {
  Preferences preferences;
  if (!preferences.begin("awok_tcal", false)) return false;
  preferences.clear();
  const bool ok = preferences.putInt("ver", kTouchCalFormatVersion) &&
                  preferences.putInt("xmin", xmin) &&
                  preferences.putInt("xmax", xmax) &&
                  preferences.putInt("ymin", ymin) &&
                  preferences.putInt("ymax", ymax) &&
                  preferences.putInt("swap", swapAxes ? 1 : 0);
  preferences.end();
  if (!ok) return false;
  touchCalXMin = xmin;
  touchCalXMax = xmax;
  touchCalYMin = ymin;
  touchCalYMax = ymax;
  touchCalSwapAxes = swapAxes;
  touchCalHasSaved = true;
  return true;
}

static const char* touchCalCornerName(int target) {
  switch (target) {
    case 0: return "Tap TOP-LEFT target";
    case 1: return "Tap TOP-RIGHT target";
    case 2: return "Tap BOTTOM-LEFT target";
    default: return "Tap BOTTOM-RIGHT target";
  }
}

static void touchCalTargetPoint(int target, int& x, int& y) {
  x = (target == 0 || target == 2) ? 20 : 219;
  y = (target == 0 || target == 1) ? 20 : 299;
}

static void drawTouchCalibration() {
  display.fillScreen(kBackground);
  char title[40];
  snprintf(title, sizeof(title), "Touch Calibration %d/4", touchCalTarget + 1);
  display.setTextColor(kAccent, kBackground);
  display.setTextSize(2);
  display.setCursor(16, 128);
  display.print(title);
  display.setTextSize(1);
  display.setTextColor(kForeground, kBackground);
  display.setCursor(28, 158);
  display.print(touchCalCornerName(touchCalTarget));
  display.setTextColor(kMuted, kBackground);
  display.setCursor(16, 176);
  display.print("Lift your finger first.");
  display.setCursor(16, 190);
  display.print("Hold the target, then lift.");
  if (touchCalNotice.length()) {
    display.setTextColor(kWarn, kBackground);
    display.setCursor(16, 210);
    display.print(touchCalNotice);
  }

  int tx = 0, ty = 0;
  touchCalTargetPoint(touchCalTarget, tx, ty);
  display.drawCircle(tx, ty, 12, kAccent);
  display.drawCircle(tx, ty, 4, kGood);
  display.drawFastHLine(tx - 18, ty, 37, kAccent);
  display.drawFastVLine(tx, ty - 18, 37, kAccent);
}

static void drawTouchCalResult() {
  display.fillScreen(kBackground);
  display.setTextColor(kAccent, kBackground);
  display.setTextSize(2);
  display.setCursor(16, 120);
  display.print("Touch Calibration");
  display.setTextSize(1);
  display.setTextColor(kForeground, kBackground);
  display.setCursor(12, 156);
  display.print(touchCalResultText);
}

static void returnToTouchCalSettings() {
  touchCalPhase = kTouchCalIdle;
  touchCalAwaitRelease = false;
  if (touchCalReturnHome) {
    touchCalReturnHome = false;
    drawHome();
    return;
  }
  settingsGroup = 4;
  drawSettings();
}

static void restartTouchCalibration(const char* reason) {
  touchCalNotice = reason;
  touchCalTarget = 0;
  touchCalSampleCount = 0;
  touchCalReleaseCount = 0;
  touchCalAwaitRelease = true;
  touchCalReleaseSeenMs = millis();
  touchCalPhase = kTouchCalWaitPress;
  touchCalActivityMs = millis();
  drawTouchCalibration();
}

static void finishTouchCalibration() {
  TouchCalSolution solved = touchCalSolve(touchCalRawX, touchCalRawY);
  if (!solved.valid) {
    Serial.println("[tcal] rejected inconsistent corner readings");
    restartTouchCalibration("Bad corner reading. Start again.");
    return;
  }
  if (!saveTouchCalibration(solved.xMin, solved.xMax, solved.yMin, solved.yMax, solved.swapAxes)) {
    touchCalResultText = "Could not save calibration";
  } else {
    char buf[64];
    snprintf(buf, sizeof(buf), "Saved X %d..%d  Y %d..%d",
             touchCalXMin, touchCalXMax, touchCalYMin, touchCalYMax);
    touchCalResultText = buf;
    Serial.printf("[tcal] saved x=%d..%d y=%d..%d swap=%d\n",
                  touchCalXMin, touchCalXMax, touchCalYMin, touchCalYMax,
                  touchCalSwapAxes ? 1 : 0);
  }
  touchCalPhase = kTouchCalResult;
  touchCalResultMs = millis();
  drawTouchCalResult();
}

void startTouchCalibration() {
  // Always require a release first. Manual launch is a tap on the
  // Diagnostics button, and that same press must not become corner 1.
  touchCalAwaitRelease = true;
  touchCalReleaseSeenMs = millis();
  touchCalTarget = 0;
  touchCalSampleCount = 0;
  touchCalReleaseCount = 0;
  touchCalNotice = "";
  touchCalPhase = kTouchCalWaitPress;
  touchCalActivityMs = millis();
  currentView = View::kTouchCal;
  drawTouchCalibration();
}

static bool touchCalReleasedLongEnough(bool pressed, uint32_t now) {
  if (pressed) {
    touchCalReleaseCount = 0;
    touchCalReleaseSeenMs = now;
    return false;
  }
  if (touchCalReleaseCount < 1000) ++touchCalReleaseCount;
  return touchCalReleaseCount >= kTouchCalReleaseSamples &&
         now - touchCalReleaseSeenMs >= kTouchCalReleaseSettleMs;
}

void updateTouchCalibration() {
  if (currentView != View::kTouchCal || touchCalPhase == kTouchCalIdle) return;
  const uint32_t now = millis();

  if (touchCalPhase == kTouchCalResult) {
    if (now - touchCalResultMs >= 1800) returnToTouchCalSettings();
    return;
  }

  if (now - touchCalActivityMs >= 45000) {
    touchCalResultText = "Calibration timed out";
    returnToTouchCalSettings();
    return;
  }

#if defined(AWOK_MINI_DISPLAY) || defined(PANCAKE_CAP_TOUCH)
  return;
#else
  const bool down = touch.touched();
  TS_Point point = touch.getPoint();
  // Ignore rail readings (0 / 4095) from idle or SPI glitches; real presses
  // on this panel stay well inside 32..4063.
  const bool rail = point.x <= 32 || point.x >= 4063 ||
                    point.y <= 32 || point.y >= 4063;
  const bool pressed = down && point.z >= AwokTouchCalibration::kPressureMin && !rail;

  if (touchCalAwaitRelease) {
    if (!touchCalReleasedLongEnough(pressed, now)) return;
    touchCalAwaitRelease = false;
    touchCalReleaseCount = 0;
    touchCalActivityMs = now;
    return;
  }

  if (pressed) touchCalActivityMs = now;

  if (touchCalPhase == kTouchCalWaitPress) {
    if (!pressed) return;
    touchCalSampleCount = 0;
    touchCalPressMs = now;
    touchCalLastSampleMs = now;
    touchCalPhase = kTouchCalCollect;
  }

  if (touchCalPhase == kTouchCalCollect) {
    if (!pressed) {
      touchCalSampleCount = 0;
      touchCalPhase = kTouchCalWaitPress;
      return;
    }
    if (now - touchCalPressMs < kTouchCalPressSettleMs) return;
    if (touchCalSampleCount > 0 &&
        now - touchCalLastSampleMs < kTouchCalSampleIntervalMs) {
      return;
    }
    if (touchCalSampleCount < 5) {
      touchCalSamplesX[touchCalSampleCount] = point.x;
      touchCalSamplesY[touchCalSampleCount] = point.y;
      ++touchCalSampleCount;
      touchCalLastSampleMs = now;
    }
    if (touchCalSampleCount >= 5) {
      touchCalRawX[touchCalTarget] = touchCalMedian5(touchCalSamplesX);
      touchCalRawY[touchCalTarget] = touchCalMedian5(touchCalSamplesY);
      touchCalPhase = kTouchCalWaitRelease;
      touchCalReleaseCount = 0;
    }
    return;
  }

  if (touchCalPhase == kTouchCalWaitRelease) {
    if (pressed) return;
    touchCalReleaseMs = now;
    touchCalReleaseSeenMs = now;
    touchCalReleaseCount = 1;
    touchCalPhase = kTouchCalDebounce;
    return;
  }

  if (touchCalPhase == kTouchCalDebounce) {
    if (pressed) {
      touchCalPhase = kTouchCalWaitRelease;
      touchCalReleaseCount = 0;
      return;
    }
    if (touchCalReleaseCount < 1000) ++touchCalReleaseCount;
    if (touchCalReleaseCount < kTouchCalReleaseSamples ||
        now - touchCalReleaseMs < kTouchCalReleaseSettleMs) {
      return;
    }
    if (touchCalTarget < 3) {
      ++touchCalTarget;
      touchCalSampleCount = 0;
      touchCalPhase = kTouchCalWaitPress;
      touchCalActivityMs = now;
      touchCalNotice = "";
      drawTouchCalibration();
      return;
    }
    finishTouchCalibration();
  }
#endif
}
