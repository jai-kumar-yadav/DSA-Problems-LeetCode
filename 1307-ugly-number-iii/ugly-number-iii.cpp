#include <numeric>
#include <algorithm>

class Solution {
private:
    static constexpr long long MAX_VAL = 2000000000LL;

    long long safeLcm(long long x, long long y) {
        if (x == 0 || y == 0) return MAX_VAL + 5;
        long long g = std::gcd(x, y);
        long long q = x / g;
        if (q > (MAX_VAL + 5) / y) {
            return MAX_VAL + 5;
        }
        return q * y;
    }

    long long countUgly(long long x, long long a, long long b, long long c,
                        long long lcm_ab, long long lcm_bc, long long lcm_ac, long long lcm_abc) {
        return (x / a) + (x / b) + (x / c)
             - (x / lcm_ab) - (x / lcm_bc) - (x / lcm_ac)
             + (x / lcm_abc);
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long lcm_ab = safeLcm(la, lb);
        long long lcm_bc = safeLcm(lb, lc);
        long long lcm_ac = safeLcm(la, lc);
        long long lcm_abc = safeLcm(lcm_ab, lc);

        long long low = 1;
        long long high = MAX_VAL;
        long long ans = high;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (countUgly(mid, la, lb, lc, lcm_ab, lcm_bc, lcm_ac, lcm_abc) >= n) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(ans);
    }
};