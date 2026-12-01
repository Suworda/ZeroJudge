#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int dis[505][505];

struct Graph{
    int n;
    vector<vector<int>> nxt;

    Graph(int _n): n(_n), nxt(n+1){}

    void add_edge(int a, int b){
        nxt[a].push_back(b);
        nxt[b].push_back(a);
    }

    int get_connect_cnt(){
        vector<bool> vis(n+1);
        auto dfs = [&](auto &&dfs, int u) -> void {
            if(vis[u]) return;

            vis[u] = 1;

            for(int v: nxt[u]){
                dfs(dfs, v);
            }
        };

        int rst = 0;
        for(int i=1; i<=n; i++){
            if(!vis[i]){
                rst++;
                dfs(dfs, i);
            }
        }

        return rst;
    }
};

bool valid(int n, int mid, int k){
    Graph g(n);

    for(int i=1; i<=n; i++){
        for(int j=1; j<=n; j++){
            if(i == j) continue;
            if(dis[i][j] < mid) g.add_edge(i, j);
        }
    }

    int cnt = g.get_connect_cnt();
    return cnt >= k;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    cin >> n >> k;
    for(int i=1; i<=n; i++){
        for(int j=1; j<=n; j++){
            cin >> dis[i][j];
        }
    }

    int l = 0, r = 1e9, ans = -1;

    while(l <= r){
        int mid = (l+r)/2;
        if(valid(n, mid, k)){
            ans = mid;
            l = mid+1;
        }
        else{
            r = mid-1;
        }
    }

    cout << ans << '\n';

}