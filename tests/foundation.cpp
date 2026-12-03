#include <numoneta/hrr/foundation.hpp>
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
int main() { return 0; }
