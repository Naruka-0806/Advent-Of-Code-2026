#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main()
{
    vector<ll> a;
    ll x;
    while(cin>>x) a.push_back(x);

    map<ll,ll> freq;
    ll n = a.size();
    for(int i=0; i<n; i++) freq[a[i]]++;

    vector<pair<ll,ll>> fv;
    for(auto it = freq.begin(); it != freq.end(); it++) fv.push_back({it->second, it->first});

    sort(fv.rbegin(), fv.rend());
    ll ans1 = fv[0].second * fv[1].second * fv[2].second;
    reverse(fv.begin(), fv.end());
    ll ans2 = fv[0].second * fv[1].second * fv[2].second;

    cout << ans1 << " " << ans2 << endl;
}
