#include <numoneta/hrr/foundation.hpp>
#include <numoneta/hrr/entitlement_accounting.hpp>
#include <limits>
using namespace numoneta::hrr;
constexpr Amount r = kReserve; // agreed design; not active consensus
static_assert(!kProductionClaimsEnabled);
static_assert(kCap == 555000000LL * kCoin);
static_assert(kOrdinaryCap == 300000000LL * kCoin);
static_assert(kReserve == 255000000LL * kCoin);
static_assert(!ValidAccounting({r-1, 0, 0}));
static_assert(!ValidAccounting({r+1, 0, 0}));
static_assert(MatchesBoundary(kGenesis, kBoundaryHeight, kBoundaryHash));
static_assert(!MatchesBoundary(kGenesis, kBoundaryHeight + 1, kBoundaryHash));
static_assert(!MatchesBoundary("wrong", kBoundaryHeight, kBoundaryHash));
static_assert(!MatchesBoundary(kGenesis, kBoundaryHeight, "wrong"));
static_assert(ValidAccounting({r, kCap-r, r}));
static_assert(!ValidAccounting({r, kCap-r+1, 0}));
static_assert(!ValidAccounting({r, 0, r+1}));
static_assert(!ValidAccounting({-1, 0, 0}));
static_assert(!ValidAccounting({kCap+1, 0, 0}));
static_assert(!ValidAccounting({r, -1, 0}));
static_assert(!ValidAccounting({r, 0, -1}));
static_assert(FitsRestitutionAllowance({r, kCap-r, r-1}, 1));
static_assert(!FitsRestitutionAllowance({r, kCap-r, r-1}, 2));
static_assert(!FitsRestitutionAllowance({r, 0, r}, 1));
static_assert(!FitsRestitutionAllowance({0, 0, 0}, 1));
static_assert(!FitsRestitutionAllowance({r, 0, 0}, 0));
static_assert(!FitsRestitutionAllowance({r, 0, 0}, -1));
static_assert(!FitsRestitutionAllowance({r, 0, 0}, std::numeric_limits<Amount>::max()));
static_assert(FitsOrdinaryAllowance({r, kCap-r-1, 0}, 1));
static_assert(!FitsOrdinaryAllowance({r, kCap-r, 0}, 1));
static_assert(!FitsOrdinaryAllowance({r, kCap-r, r}, 1));
static_assert(!FitsOrdinaryAllowance({r, 0, 0}, std::numeric_limits<Amount>::min()));
int main()
{
    EntitlementId a{}, b{}, c{};
    a[0]=1; b[0]=2; c[0]=3;
    const AccountingState start{{kReserve, 14500000017516700LL, 0}, {}};
    const auto first=PreviewAccounting(start, {{a,Category::historical,10}});
    if (!first || first->totals.restitution_issued!=10 ||
        first->totals.ordinary_issued!=start.totals.ordinary_issued ||
        !start.accounted.empty()) return 1;
    if (PreviewAccounting(*first, {{a,Category::migration,10}})) return 2;
    if (PreviewAccounting(start, {{a,Category::historical,10},{a,Category::migration,10}})) return 3;
    const auto second=PreviewAccounting(*first, {{b,Category::migration,kReserve-10}});
    if (!second || second->totals.restitution_issued!=kReserve) return 4;
    if (PreviewAccounting(*second, {{c,Category::historical,1}})) return 5;
    if (PreviewAccounting(*first, {{b,Category::historical,kReserve-9}})) return 6;
    if (PreviewAccounting(start, {{a,Category::historical,0}}) ||
        PreviewAccounting(start, {{a,Category::historical,-1}}) ||
        PreviewAccounting(start, {{EntitlementId{},Category::migration,1}}) ||
        PreviewAccounting(start, {{a,static_cast<Category>(99),1}})) return 7;
    auto corrupt=*first;
    corrupt.totals.restitution_issued=11;
    if (PreviewAccounting(corrupt, {{b,Category::historical,1}})) return 8;
    if (PreviewAccounting(start, {})) return 9;
    const auto reversed=PreviewAccounting(start, {{b,Category::migration,20},{a,Category::historical,10}});
    const auto ordered=PreviewAccounting(start, {{a,Category::historical,10},{b,Category::migration,20}});
    if (!reversed || !ordered || reversed->accounted!=ordered->accounted ||
        reversed->totals.restitution_issued!=ordered->totals.restitution_issued) return 10;
    // Reuse immutable previous state to model rollback; persistence not implemented.
    if (!PreviewAccounting(start, {{a,Category::migration,10}}) ||
        first->totals.restitution_issued!=10 || start.totals.restitution_issued!=0) return 11;
    return 0;
}
