#include "LottolosaActivity.h"

#include <GfxRenderer.h>
#include <HalDisplay.h>
#include <esp_system.h>

#include <cstdio>

#include "fontIds.h"

std::uint32_t LottolosaActivity::randomValue(void*) { return esp_random(); }

void LottolosaActivity::onEnter() {
  Activity::onEnter();
  lottolosa::generateTips(tips, randomValue, nullptr);
  requestUpdate();
}

void LottolosaActivity::loop() {
  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    finish();
    return;
  }

  if (mappedInput.wasReleased(MappedInputManager::Button::Up)) {
    lottolosa::generateTips(tips, randomValue, nullptr);
    hasResult = false;
    requestUpdate();
    return;
  }

  if (mappedInput.wasReleased(MappedInputManager::Button::Down)) {
    presetIndex = (presetIndex + 1) % drawPresets.size();
    hasResult = false;
    requestUpdate();
    return;
  }

  if (mappedInput.wasReleased(MappedInputManager::Button::Confirm)) {
    result = lottolosa::simulate(tips, drawPresets[presetIndex], randomValue, nullptr);
    hasResult = true;
    requestUpdate();
  }
}

void LottolosaActivity::render(RenderLock&&) {
  renderer.clearScreen();
  renderer.drawCenteredText(UI_12_FONT_ID, 28, "Lottolosa", true);
  char line[96];
  std::snprintf(line, sizeof(line), "Ziehungen: %lu  |  %lu Jahre",
                static_cast<unsigned long>(drawPresets[presetIndex]),
                static_cast<unsigned long>(drawPresets[presetIndex] / 52));
  renderer.drawCenteredText(UI_10_FONT_ID, 68, line, true);

  renderer.drawText(UI_10_FONT_ID, 18, 112, "Quicktipp-Zahlen (12 Tipps)", true);
  for (std::size_t row = 0; row < 6; ++row) {
    char left[40];
    char right[40];
    const auto& a = tips[row];
    const auto& b = tips[row + 6];
    std::snprintf(left, sizeof(left), "%02u: %02u %02u %02u %02u %02u %02u",
                  static_cast<unsigned>(row + 1), a[0], a[1], a[2], a[3], a[4], a[5]);
    std::snprintf(right, sizeof(right), "%02u: %02u %02u %02u %02u %02u %02u",
                  static_cast<unsigned>(row + 7), b[0], b[1], b[2], b[3], b[4], b[5]);
    const int y = 154 + static_cast<int>(row) * 38;
    renderer.drawText(SMALL_FONT_ID, 18, y, left, true);
    renderer.drawText(SMALL_FONT_ID, 250, y, right, true);
  }

  renderer.drawLine(18, 404, renderer.getScreenWidth() - 18, 404, true);
  if (hasResult) {
    std::snprintf(line, sizeof(line), "Ausgewertete Ziehungen: %lu",
                  static_cast<unsigned long>(result.draws));
    renderer.drawText(UI_10_FONT_ID, 18, 430, line, true);
    std::snprintf(line, sizeof(line), "3er: %lu  4er: %lu  5er: %lu  6er: %lu",
                  static_cast<unsigned long>(result.prizes.three + result.prizes.threePlusZz),
                  static_cast<unsigned long>(result.prizes.four + result.prizes.fourPlusZz),
                  static_cast<unsigned long>(result.prizes.five + result.prizes.fivePlusZz),
                  static_cast<unsigned long>(result.prizes.six + result.prizes.sixPlusZz));
    renderer.drawText(SMALL_FONT_ID, 18, 466, line, true);
    std::snprintf(line, sizeof(line), "Gewinn: %lld EUR",
                  static_cast<long long>(result.totalWinEuro));
    renderer.drawText(UI_10_FONT_ID, 18, 504, line, true);
    std::snprintf(line, sizeof(line), "Kosten: %lld EUR",
                  static_cast<long long>(result.totalCostEuro));
    renderer.drawText(UI_10_FONT_ID, 18, 540, line, true);
    std::snprintf(line, sizeof(line), "Bilanz: %lld EUR",
                  static_cast<long long>(result.balanceEuro()));
    renderer.drawText(UI_12_FONT_ID, 18, 582, line, true);
    std::snprintf(line, sizeof(line), "6+ZZ: %lu",
                  static_cast<unsigned long>(result.prizes.sixPlusZz));
    renderer.drawText(UI_10_FONT_ID, 18, 620, line, true);
  } else {
    renderer.drawCenteredText(UI_10_FONT_ID, 458, "Noch keine Auswertung - Mitte druecken", true);
  }

  renderer.drawCenteredText(SMALL_FONT_ID, renderer.getScreenHeight() - 70,
                            "Hoch: Quicktipp   Runter: Ziehungen   Mitte: Start", true);
  renderer.drawCenteredText(SMALL_FONT_ID, renderer.getScreenHeight() - 38,
                            "Zurueck: CrossPoint-Menue", true);
  renderer.displayBuffer(HalDisplay::FAST_REFRESH);
}
