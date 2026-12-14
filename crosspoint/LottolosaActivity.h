#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include "activities/Activity.h"
#include "lottolosa_core.h"

class LottolosaActivity final : public Activity {
  std::array<lottolosa::Tip, lottolosa::kTipCount> tips{};
  lottolosa::Result result{};
  const std::array<std::uint32_t, 4> drawPresets{{52, 520, 1040, 2600}};
  std::size_t presetIndex = 1;
  bool hasResult = false;

  static std::uint32_t randomValue(void* context);

 public:
  explicit LottolosaActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : Activity("Lottolosa", renderer, mappedInput) {}

  void onEnter() override;
  void loop() override;
  void render(RenderLock&&) override;
};
