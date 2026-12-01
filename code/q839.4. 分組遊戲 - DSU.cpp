#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int dis[505][505];

struct DSU{
    int n, cnt;
    vector<int> fa, sz;

    DSU(int _n): n(_n), cnt(n), fa(n+1), sz(n+1, 1){
        iota(fa.begin(), fa.end(), 0);
        sz[0] = 0;
    }

    int find_p(int x){
        if(fa[x] == x) return x;
        return fa[x] = find_p(fa[x]);
    }

    bool merge(int a, int b){
        int pa = find_p(a);
        int pb = find_p(b);

        if(pa == pb) return false;

        if(sz[pb] > sz[pa]) swap(pa, pb);

        sz[pa] += sz[pb];
        cnt--;

        fa[pb] = pa;
        return true;
    }

    int size(int x){
        return sz[find_p(x)];
    }

    bool same(int a, int b){
        return find_p(a) == find_p(b);
    }
};

struct Edge{
    int u, v, w;

    bool operator> (const Edge &b) const{
        return w > b.w;
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    cin >> n >> k;

    DSU dsu(n);

    for(int i=1; i<=n; i++){
        for(int j=1; j<=n; j++){
            cin >> dis[i][j];
        }
    }

    priority_queue<Edge, vector<Edge>, greater<>> pq;
    for(int i=1; i<=n; i++){
        for(int j=i+1; j<=n; j++){
            pq.push({i, j, dis[i][j]});
        }
    }

    int ans = 0;

    while(pq.size() && dsu.cnt >= k){
        auto [a, b, w] = pq.top(); pq.pop();
        dsu.merge(a, b);
        ans = max(ans, w);
    }

    cout << ans << '\n';

}