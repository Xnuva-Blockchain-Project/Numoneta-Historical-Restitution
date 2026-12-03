// SPDX-License-Identifier: MIT
#pragma once
#include <numoneta/hrr/foundation.hpp>
#include <array>
#include <map>
#include <optional>
#include <vector>

namespace numoneta::hrr {
// Laboratory data only. The canonical identifier must ultimately be derived
// from authenticated reconciled underlying entitlement, NOT from category,
// claimant address, recipient, signature, or submitted claim identifier.
using EntitlementId = std::array<std::uint8_t, 32>;
enum class Category { historical, migration };

// A reconciled entitlement is an INPUT to this arithmetic experiment, not
// an assertion that evidence, ownership or compensation checks have passed.
// No production code may construct one from an unverified claim.
struct CandidateEntitlement {
    EntitlementId underlying_id;
    Category category;
    Amount exact_amount;
};
struct AccountingState {
    Accounting totals{kReserve, 0, 0};
    std::map<EntitlementId, Amount> accounted;
};
inline bool ValidCandidateState(const AccountingState& state) noexcept
{
    if (!ValidAccounting(state.totals)) return false;
    Amount sum = 0;
    for (const auto& entry : state.accounted) {
        if (entry.first == EntitlementId{} || entry.second <= 0 ||
            entry.second > state.totals.reserve - sum) return false;
        sum += entry.second;
    }
    return sum == state.totals.restitution_issued;
}

// Pure all-or-nothing candidate. Original state is unchanged on success or
// failure. A single underlying entitlement is fully accounted once, across
// BOTH categories. The external reconciliation layer must identify overlap
// and resolve split/merged rights before this stage. There is deliberately
// no first-come-first-served production rule or claim admission API.
// Allocation failure propagates as a local resource failure.
inline std::optional<AccountingState> PreviewAccounting(
    const AccountingState& before, const std::vector<CandidateEntitlement>& batch)
{
    if (!ValidCandidateState(before) || batch.empty()) return std::nullopt;
    AccountingState after = before;
    for (const auto& entry : batch) {
        if (entry.underlying_id == EntitlementId{} ||
            (entry.category != Category::historical && entry.category != Category::migration) ||
            !FitsRestitutionAllowance(after.totals, entry.exact_amount))
            return std::nullopt;
        if (!after.accounted.emplace(entry.underlying_id, entry.exact_amount).second)
            return std::nullopt;
        after.totals.restitution_issued += entry.exact_amount;
    }
    if (!ValidCandidateState(after)) return std::nullopt;
    return after;
}
static_assert(!kProductionClaimsEnabled, "candidate must not activate issuance");
} // namespace numoneta::hrr
