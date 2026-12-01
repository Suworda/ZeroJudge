#include <bits/stdc++.h>
using namespace std;
#define ll long long

int n;
int d[10000005];

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin>>n;
    for(int i=0; i<n; i++){
        int l, r;
        cin>>l>>r;
        d[l]++;
        d[r]--;
    }

    for(int i=1; i<=10000000; i++){
        d[i] += d[i-1];
    }

    int ans = (d[0] > 0);
    for(int i=1; i<=10000000; i++){
        if(d[i]) ans++;
    }

    cout << ans << '\n';

}
