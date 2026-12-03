#pragma once
#include <cstdint>
#include <string_view>

namespace numoneta::hrr {
using Amount = std::int64_t;
inline constexpr Amount kCoin = 100000000; // candidate precision; legacy audit required
inline constexpr Amount kCap = 555000000LL * kCoin;
inline constexpr Amount kReserve = 255000000LL * kCoin;
inline constexpr Amount kOrdinaryCap = kCap - kReserve;
inline constexpr std::uint32_t kBoundaryHeight = 175168;
inline constexpr std::string_view kGenesis = "00000000230d6b389555e80e4523a32343531448ddd15fbc29c0fdc11dbb1538";
inline constexpr std::string_view kBoundaryHash = "000000008be329b7f5186e61c86367ece62db781374cc7c4fee46ba296b40025";
inline constexpr bool kProductionClaimsEnabled = false;

// Identity comparison only; does not authenticate a block or chain.
constexpr bool MatchesBoundary(std::string_view genesis, std::uint32_t height,
                               std::string_view hash) noexcept {
    return genesis == kGenesis && height == kBoundaryHeight && hash == kBoundaryHash;
}

struct Accounting {
    Amount reserve;
    Amount ordinary_issued;
    Amount restitution_issued;
};

// Research arithmetic only; no claim approval, state transition or issuance.
constexpr bool ValidAccounting(Accounting a) noexcept {
    return a.reserve == kReserve &&
           a.ordinary_issued >= 0 && a.ordinary_issued <= kCap - a.reserve &&
           a.restitution_issued >= 0 && a.restitution_issued <= a.reserve;
}
constexpr bool FitsRestitutionAllowance(Accounting a, Amount candidate) noexcept {
    return ValidAccounting(a) && candidate > 0 &&
           candidate <= a.reserve - a.restitution_issued;
}
constexpr bool FitsOrdinaryAllowance(Accounting a, Amount candidate) noexcept {
    return ValidAccounting(a) && candidate > 0 &&
           candidate <= kCap - a.reserve - a.ordinary_issued;
}
} // namespace numoneta::hrr
