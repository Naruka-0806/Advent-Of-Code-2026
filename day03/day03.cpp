#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

bool check1(vector<string>& a, pair<ll,ll> p1, pair<ll,ll> p2)
{
    if(p1.first != p2.first) return false;
    ll size = p2.second - p1.second;
    if(p1.first + size >= a.size()) return false;
    if(a[p1.first + size][p1.second] == '#' && a[p1.first + size][p2.second] == '#') return true;
    return false;
}

bool check2(vector<string>& a, pair<ll,ll> p1, pair<ll,ll> p2)
{
    ll x = p1.second - p2.second, y = p2.first - p1.first;
    if(p1.first == 0 && p1.second == 1 && p2.first == 1 && p2.second == 4) cout << x << " " << y << endl;
    if(p1.first + x < 0 || p1.first + x >= a.size() || p2.first + x < 0 || p2.first + x >= a.size()) return false;
    if(p1.second + y < 0 || p1.second + y >= a.size() || p2.second + y < 0 || p2.second + y >= a.size()) return false;
    if(a[p1.first + x][p1.second + y] == '#' && a[p2.first + x][p2.second + y] == '#') return true;
    return false;
}

int main()
{
    ll n;
    vector<string> a;
    string s;
    while(cin>>s) a.push_back(s);
    n = a.size();

    ll ans1 = 0, ans2 = 0;
    vector<pair<ll,ll>> ind;
    for(int i=0; i<n; i++) for(int j=0; j<n; j++) if(a[i][j] == '#') ind.push_back({i,j});

    for(int i=0; i<ind.size(); i++)
    {
        for(int j=0; j<ind.size(); j++)
        {
            if(i == j) continue;
            if(check1(a,ind[i],ind[j])) ans1++;
            if(check2(a,ind[i],ind[j])) ans2++;
        }
    }
    ans1 /= 2, ans2 /= 4;

    cout << ans1 << " " << ans2 << endl;
}
