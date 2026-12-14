#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace lottolosa {

constexpr std::size_t kTipCount = 12;
constexpr std::size_t kNumbersPerTip = 6;
constexpr std::size_t kNumberCount = 49;
constexpr std::uint32_t kMaxUntilSixDraws = 1000000;

using Tip = std::array<std::uint8_t, kNumbersPerTip>;

struct PrizeCounts {
  std::uint32_t three = 0;
  std::uint32_t threePlusZz = 0;
  std::uint32_t four = 0;
  std::uint32_t fourPlusZz = 0;
  std::uint32_t five = 0;
  std::uint32_t fivePlusZz = 0;
  std::uint32_t six = 0;
  std::uint32_t sixPlusZz = 0;
};

struct Result {
  PrizeCounts prizes{};
  std::array<std::uint32_t, kNumberCount + 1> numberFrequency{};
  std::array<std::uint32_t, kNumberCount + 1> zzFrequency{};
  std::uint32_t draws = 0;
  std::int64_t totalWinEuro = 0;
  std::int64_t totalCostEuro = 0;

  std::int64_t balanceEuro() const { return totalWinEuro - totalCostEuro; }
};

using RandomFn = std::uint32_t (*)(void* context);

// Generates twelve unique-number tips. The supplied random source must return
// uniformly distributed 32-bit values; context is passed through unchanged.
void generateTips(std::array<Tip, kTipCount>& tips, RandomFn random, void* context);

// Simulates the rules and fixed example payouts used by the existing Lottolosa
// v3.8 web app. This deliberately preserves that app's 1..49 additional-ZZ
// model; it does not claim to implement the official Lotto 6aus49 rules.
Result simulate(const std::array<Tip, kTipCount>& tips, std::uint32_t draws,
                RandomFn random, void* context);

// Runs until any tip reaches six main-number hits, or the safety limit is hit.
Result simulateUntilSix(const std::array<Tip, kTipCount>& tips,
                        RandomFn random, void* context);

}  // namespace lottolosa
