#include "lottolosa_core.h"

#include <algorithm>
#include <array>
#include <cstdint>

namespace lottolosa {
namespace {

constexpr std::int64_t kPrizeThree = 10;
constexpr std::int64_t kPrizeThreePlusZz = 25;
constexpr std::int64_t kPrizeFour = 125;
constexpr std::int64_t kPrizeFourPlusZz = 1250;
constexpr std::int64_t kPrizeFive = 12500;
constexpr std::int64_t kPrizeFivePlusZz = 125000;
constexpr std::int64_t kPrizeSix = 2000000;
constexpr std::int64_t kPrizeSixPlusZz = 3000000;
constexpr std::int64_t kCostPerDrawEuro = 12;  // Mirrors v3.8's current display model.

std::uint32_t boundedRandom(RandomFn random, void* context, std::uint32_t upperExclusive) {
  // Rejection sampling avoids modulo bias.
  const std::uint32_t threshold = static_cast<std::uint32_t>(-upperExclusive) % upperExclusive;
  for (;;) {
    const std::uint32_t value = random(context);
    if (value >= threshold) return value % upperExclusive;
  }
}

std::uint8_t number(RandomFn random, void* context) {
  return static_cast<std::uint8_t>(boundedRandom(random, context, 49) + 1);
}

void makeDraw(std::array<std::uint8_t, 6>& main, std::uint8_t& zz,
              RandomFn random, void* context) {
  std::size_t count = 0;
  while (count < main.size()) {
    const std::uint8_t candidate = number(random, context);
    bool duplicate = false;
    for (std::size_t i = 0; i < count; ++i) {
      if (main[i] == candidate) { duplicate = true; break; }
    }
    if (!duplicate) main[count++] = candidate;
  }
  std::sort(main.begin(), main.end());
  do { zz = number(random, context); }
  while (std::find(main.begin(), main.end(), zz) != main.end());
}

void countPrize(Result& result, unsigned hits, bool hasZz) {
  if (hits == 3) {
    if (hasZz) { ++result.prizes.threePlusZz; result.totalWinEuro += kPrizeThreePlusZz; }
    else { ++result.prizes.three; result.totalWinEuro += kPrizeThree; }
  } else if (hits == 4) {
    if (hasZz) { ++result.prizes.fourPlusZz; result.totalWinEuro += kPrizeFourPlusZz; }
    else { ++result.prizes.four; result.totalWinEuro += kPrizeFour; }
  } else if (hits == 5) {
    if (hasZz) { ++result.prizes.fivePlusZz; result.totalWinEuro += kPrizeFivePlusZz; }
    else { ++result.prizes.five; result.totalWinEuro += kPrizeFive; }
  } else if (hits == 6) {
    if (hasZz) { ++result.prizes.sixPlusZz; result.totalWinEuro += kPrizeSixPlusZz; }
    else { ++result.prizes.six; result.totalWinEuro += kPrizeSix; }
  }
}

bool evaluateDraw(Result& result, const std::array<Tip, kTipCount>& tips,
                  const std::array<std::uint8_t, 6>& main, std::uint8_t zz) {
  for (const auto n : main) ++result.numberFrequency[n];
  ++result.zzFrequency[zz];

  bool sixFound = false;
  for (const auto& tip : tips) {
    unsigned hits = 0;
    bool hasZz = false;
    for (const auto n : tip) {
      if (std::find(main.begin(), main.end(), n) != main.end()) ++hits;
      if (n == zz) hasZz = true;
    }
    if (hits == 6) sixFound = true;
    countPrize(result, hits, hasZz);
  }
  ++result.draws;
  result.totalCostEuro += kCostPerDrawEuro;
  return sixFound;
}

}  // namespace

void generateTips(std::array<Tip, kTipCount>& tips, RandomFn random, void* context) {
  if (random == nullptr) return;
  for (auto& tip : tips) {
    std::size_t count = 0;
    while (count < tip.size()) {
      const std::uint8_t candidate = number(random, context);
      bool duplicate = false;
      for (std::size_t i = 0; i < count; ++i) {
        if (tip[i] == candidate) { duplicate = true; break; }
      }
      if (!duplicate) tip[count++] = candidate;
    }
    std::sort(tip.begin(), tip.end());
  }
}

Result simulate(const std::array<Tip, kTipCount>& tips, std::uint32_t draws,
                RandomFn random, void* context) {
  Result result;
  if (random == nullptr) return result;
  for (std::uint32_t i = 0; i < draws; ++i) {
    std::array<std::uint8_t, 6> main{};
    std::uint8_t zz = 0;
    makeDraw(main, zz, random, context);
    evaluateDraw(result, tips, main, zz);
  }
  return result;
}

Result simulateUntilSix(const std::array<Tip, kTipCount>& tips,
                        RandomFn random, void* context) {
  Result result;
  if (random == nullptr) return result;
  while (result.draws < kMaxUntilSixDraws) {
    std::array<std::uint8_t, 6> main{};
    std::uint8_t zz = 0;
    makeDraw(main, zz, random, context);
    if (evaluateDraw(result, tips, main, zz)) break;
  }
  return result;
}

}  // namespace lottolosa
