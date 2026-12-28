// Erdős #18 finite claim verifier (Aleznox).
// For practical m, h(m) = max over 1<=s<=m of min number of distinct
// divisors of m summing to s.  U(k) = max practical m with h(m)<=k.
// Claim: m = 1470268800 = 2^7*3^3*5^2*7*11*13*17 (tau=1536) has h(m)=7,
// hence U(7) >= 1470268800.
// Method: exact bitset DP, layer j = sums of exactly j distinct divisors
// (0/1 knapsack over the divisor list, capped at m).  Reports uncovered
// targets with <=6 and <=7 divisors.  Controls: h(180)=4, h(1801800)=6.
#include <bits/stdc++.h>
using namespace std;
struct Result{ long long uncovered_km1; long long uncovered_k; long long tau; double secs; };
Result check(long long m,int K){
    size_t W=(m+64)/64;
    vector<vector<unsigned long long>> layer(K+1, vector<unsigned long long>(W,0));
    layer[0][0]=1;
    vector<long long> divs;
    for(long long d=1;d*d<=m;d++) if(m%d==0){divs.push_back(d); if(d*d!=m)divs.push_back(m/d);}
    sort(divs.begin(),divs.end(),greater<long long>());
    auto t0=chrono::steady_clock::now();
    for(long long d: divs){
        size_t ws=d/64; int bs=d%64;
        for(int j=K;j>=1;j--){
            auto &src=layer[j-1]; auto &dst=layer[j];
            #pragma omp parallel for schedule(static)
            for(long long i=(long long)W-1;i>=(long long)ws;--i){
                unsigned long long v=src[i-ws]<<bs;
                if(bs && i-ws>0) v|=src[i-ws-1]>>(64-bs);
                dst[i]|=v;
            }
        }
    }
    long long unc_km1=0, unc_k=0;
    #pragma omp parallel for reduction(+:unc_km1,unc_k) schedule(static)
    for(size_t i=0;i<W;i++){
        unsigned long long cov_km1=0,cov_k=0;
        for(int j=1;j<K;j++) cov_km1|=layer[j][i];
        cov_k=cov_km1|layer[K][i];
        unsigned long long mask=~0ULL;
        if(i==0) mask=~1ULL;
        if(i==W-1){ int excess=(int)(W*64-(m+1)); if(excess>0) mask&=(~0ULL>>excess); }
        unc_km1+=__builtin_popcountll(~cov_km1&mask);
        unc_k+=__builtin_popcountll(~cov_k&mask);
    }
    double secs=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
    return {unc_km1,unc_k,(long long)divs.size(),secs};
}
int main(){
    // controls (known exact values, also serve as negative/positive controls)
    auto c1=check(180,4);
    printf("control m=180 K=4 tau=%lld uncovered<=3=%lld uncovered<=4=%lld (%.2fs)\n",c1.tau,c1.uncovered_km1,c1.uncovered_k,c1.secs);
    auto c2=check(1801800,6);
    printf("control m=1801800 K=6 tau=%lld uncovered<=5=%lld uncovered<=6=%lld (%.2fs)\n",c2.tau,c2.uncovered_km1,c2.uncovered_k,c2.secs);
    if(!(c1.uncovered_km1>0 && c1.uncovered_k==0 && c2.uncovered_km1>0 && c2.uncovered_k==0)){
        printf("FAIL controls\n"); return 1;
    }
    const long long m=1470268800LL;
    auto r=check(m,7);
    printf("claim m=%lld K=7 tau=%lld uncovered<=6=%lld uncovered<=7=%lld (%.1fs)\n",m,r.tau,r.uncovered_km1,r.uncovered_k,r.secs);
    if(r.uncovered_k==0 && r.uncovered_km1>0){ printf("PASS h(m)=7, U(7) >= %lld\n",m); return 0; }
    printf("FAIL claim\n"); return 1;
}
