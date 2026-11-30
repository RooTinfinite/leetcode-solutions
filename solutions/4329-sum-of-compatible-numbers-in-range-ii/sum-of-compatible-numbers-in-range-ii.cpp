class Solution {
public:
    int sumOfGoodIntegers(long long n, long long k) {
        const long long MOD = 1'000'000'007LL;

        auto calc = [&](long long X) -> long long {
            if (X < 0) return 0;

            // tight: prefix equal to X
            // loose: prefix already smaller than X
            long long cntTight = 1, sumTight = 0;
            long long cntLoose = 0, sumLoose = 0;

            for (int b = 60; b >= 0; --b) {
                int nBit = (n >> b) & 1LL;
                int xLim = (X >> b) & 1LL;

                long long nCntTight = 0, nSumTight = 0;
                long long nCntLoose = 0, nSumLoose = 0;

                // Allowed bit of x: if n has bit 1, x must have bit 0.
                for (int xb = 0; xb <= 1; ++xb) {
                    if (nBit == 1 && xb == 1) continue;

                    long long add = xb * ((1LL << b) % MOD) % MOD;

                    // From tight state
                    if (xb < xLim) {
                        nCntLoose = (nCntLoose + cntTight) % MOD;
                        nSumLoose = (nSumLoose + sumTight + add * cntTight) % MOD;
                    } else if (xb == xLim) {
                        nCntTight = (nCntTight + cntTight) % MOD;
                        nSumTight = (nSumTight + sumTight + add * cntTight) % MOD;
                    }

                    // From loose state
                    nCntLoose = (nCntLoose + cntLoose) % MOD;
                    nSumLoose = (nSumLoose + sumLoose + add * cntLoose) % MOD;
                }

                cntTight = nCntTight;
                sumTight = nSumTight;
                cntLoose = nCntLoose;
                sumLoose = nSumLoose;
            }

            return (sumTight + sumLoose) % MOD;
        };

        long long L = max(1LL, n - k);
        long long R = n + k;

        long long ans = (calc(R) - calc(L - 1) + MOD) % MOD;
        return (int)ans;
    }
};