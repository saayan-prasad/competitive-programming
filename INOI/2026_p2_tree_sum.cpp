// CodeChef INOI26P2 - Tree Sum (INOI 2026, problem 2)
// Closed-form counting over subtree sizes s[u] (mod 1e9+7). K = 1 sums
// s[u] * (N - s[u]) over edges; K = 2 sums squared Steiner-tree sizes by
// splitting edge pairs into nested (ancestor/descendant) and non-nested pairs
// and expanding C(x, 3) as a cubic polynomial in the subtree sizes.
// (Kept as submitted apart from this header: it was already tidy.)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007;

ll modpow(ll b, ll e, ll m){
    b%=m; if(b<0) b+=m;
    ll r=1;
    while(e>0){ if(e&1) r=r*b%m; b=b*b%m; e>>=1; }
    return r;
}
ll INV6, INV2;

ll nrm(ll x){ x%=MOD; if(x<0) x+=MOD; return x; }

// C(x,3) mod p, x may be any integer (handled via mod arithmetic)
ll C3(ll x){
    ll a=nrm(x), b=nrm(x-1), c=nrm(x-2);
    return a*b%MOD*c%MOD*INV6%MOD;
}

int N; ll K;

int main(){
    if(scanf("%d %lld",&N,&K)!=2) return 1;
    vector<vector<int>> adj(N+1);
    for(int i=0;i<N-1;i++){
        int u,v; scanf("%d %d",&u,&v);
        adj[u].push_back(v); adj[v].push_back(u);
    }

    INV6 = modpow(6, MOD-2, MOD);
    INV2 = modpow(2, MOD-2, MOD);

    int root=1;
    vector<int> parent(N+1,0), depth(N+1,0), order;
    vector<char> vis(N+1,0);
    order.reserve(N);
    {
        queue<int> q; q.push(root); vis[root]=1;
        while(!q.empty()){
            int u=q.front(); q.pop(); order.push_back(u);
            for(int v: adj[u]) if(!vis[v]){ vis[v]=1; parent[v]=u; depth[v]=depth[u]+1; q.push(v); }
        }
    }

    vector<ll> s(N+1,1);
    vector<ll> SumS1(N+1,0), SumS2(N+1,0), SumS3(N+1,0);

    for(int i=(int)order.size()-1;i>=0;i--){
        int u=order[i];
        if(u==root) continue;
        int p=parent[u];
        s[p]+=s[u];
        ll su=s[u]%MOD;
        ll su2=su*su%MOD;
        ll su3=su2*su%MOD;
        SumS1[p]=(SumS1[p]+su+SumS1[u])%MOD;
        SumS2[p]=(SumS2[p]+su2+SumS2[u])%MOD;
        SumS3[p]=(SumS3[p]+su3+SumS3[u])%MOD;
    }

    ll C3N = C3(N);

    if(K==1){
        ll Total=0;
        for(int u=1;u<=N;u++) if(u!=root){
            ll su=s[u]%MOD;
            ll other = nrm((ll)N - s[u]);
            Total=(Total + su*other)%MOD;
        }
        ll ans = 2LL * nrm(N-2) %MOD * Total %MOD;
        printf("%lld\n", ans);
        return 0;
    }

    // K == 2
    ll Ne = N-1;

    ll M1=0, P1=0, P2=0, P3=0;
    ll SumC3s_all=0, SumC3Ns_all=0, SumC3s_cnt=0, SumC3Ns_depth=0, SumC3Ns_cnt=0;
    ll T_s_u=0, T_v=0, T_s_u2=0, T_v2=0, T_s_u3=0, T_v3=0, T_s_u2_v=0, T_s_u_v2=0, T_s_u_v=0;

    for(int u=1;u<=N;u++) if(u!=root){
        ll su = s[u]%MOD;
        ll cntu = (ll)(s[u]-1); // s[u]-1 >= 0, and < MOD
        M1=(M1+cntu)%MOD;
        P1=(P1+su)%MOD;
        ll su2=su*su%MOD;
        P2=(P2+su2)%MOD;
        ll su3=su2*su%MOD;
        P3=(P3+su3)%MOD;

        ll c3s = C3((ll)s[u]);
        ll c3ns = C3((ll)N - s[u]);
        SumC3s_all=(SumC3s_all+c3s)%MOD;
        SumC3Ns_all=(SumC3Ns_all+c3ns)%MOD;
        SumC3s_cnt=(SumC3s_cnt + c3s*cntu)%MOD;
        SumC3Ns_cnt=(SumC3Ns_cnt + c3ns*cntu)%MOD;
        ll depthTerm = (ll)(depth[u]-1); // depth[u] >= 1 since u != root
        SumC3Ns_depth=(SumC3Ns_depth + c3ns*depthTerm)%MOD;

        ll a1u = su*cntu%MOD;
        ll a2u = su2*cntu%MOD;
        ll a3u = su3*cntu%MOD;
        T_s_u=(T_s_u+a1u)%MOD;
        T_s_u2=(T_s_u2+a2u)%MOD;
        T_s_u3=(T_s_u3+a3u)%MOD;
        T_v=(T_v+SumS1[u])%MOD;
        T_v2=(T_v2+SumS2[u])%MOD;
        T_v3=(T_v3+SumS3[u])%MOD;
        T_s_u2_v=(T_s_u2_v + su2*SumS1[u])%MOD;
        T_s_u_v2=(T_s_u_v2 + su*SumS2[u])%MOD;
        T_s_u_v=(T_s_u_v + su*SumS1[u])%MOD;
    }

    // NestedDiff = sum over nested pairs (u anc, v desc) of C(s_u - s_v, 3)
    ll NestedDiff = nrm( T_s_u3 - 3*T_s_u2_v%MOD + 3*T_s_u_v2%MOD - T_v3
                        - 3*T_s_u2%MOD + 6*T_s_u_v%MOD - 3*T_v2%MOD
                        + 2*T_s_u%MOD - 2*T_v%MOD );
    NestedDiff = NestedDiff * INV6 % MOD;

    // Part1Total: sum over nested pairs of term_A(u,v) = C3N - C3(s_u) - C3(N-s_v) + C3(s_u-s_v)
    ll Part1Total = nrm( C3N*M1%MOD - SumC3s_cnt - SumC3Ns_depth + NestedDiff );

    ll NumPairsAll = ( (ll)Ne*(Ne-1)/2 ) % MOD;

    // polynomial coefficients for C(N-m,3) as function of m: -m^3 + (3N-3)m^2 + (-3N^2+6N-2)m + (N^3-3N^2+2N), all /6
    ll Nll = N;
    ll N2 = Nll*Nll;       // fits in ll
    ll N3 = N2*Nll;        // fits in ll
    ll coefN2 = nrm(3*Nll - 3);
    ll coefN1 = nrm(-3*N2 + 6*Nll - 2);
    ll coefN0 = nrm(N3 - 3*N2 + 2*Nll);

    // ---- all pairs ----
    ll Sum_m1_all = nrm(Ne-1) * P1 % MOD;
    ll Sum_m2_all = nrm( nrm(Ne-2)*P2%MOD + P1*P1%MOD );
    ll Sum_m3_all = nrm( nrm(Ne-4)*P3%MOD + 3*P1%MOD*P2%MOD );

    ll H_all_C3Nm = nrm( -Sum_m3_all + coefN2*Sum_m2_all%MOD + coefN1*Sum_m1_all%MOD + coefN0*NumPairsAll%MOD );
    H_all_C3Nm = H_all_C3Nm * INV6 % MOD;

    ll H_all = nrm( C3N*NumPairsAll%MOD - nrm(Ne-1)*SumC3Ns_all%MOD + H_all_C3Nm );

    // ---- nested pairs (same H formula, evaluated only on nested pairs) ----
    ll Sum_m1_nested = nrm(T_s_u + T_v);
    ll Sum_m2_nested = nrm(T_s_u2 + 2*T_s_u_v%MOD + T_v2);
    ll Sum_m3_nested = nrm(T_s_u3 + 3*T_s_u2_v%MOD + 3*T_s_u_v2%MOD + T_v3);

    ll H_nested_C3Nm = nrm( -Sum_m3_nested + coefN2*Sum_m2_nested%MOD + coefN1*Sum_m1_nested%MOD + coefN0*M1%MOD );
    H_nested_C3Nm = H_nested_C3Nm * INV6 % MOD;

    ll H_nested = nrm( C3N*M1%MOD - nrm(SumC3Ns_cnt + SumC3Ns_depth) + H_nested_C3Nm );

    ll Part2Total = nrm(H_all - H_nested);

    ll Diagonal = nrm( C3N*Ne%MOD - SumC3s_all - SumC3Ns_all );

    ll SteinerSqSum = nrm( Diagonal + 2*nrm(Part1Total+Part2Total)%MOD );

    ll ans = 4*SteinerSqSum%MOD;
    printf("%lld\n", ans);
    return 0;
}
