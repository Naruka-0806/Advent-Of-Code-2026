#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll press(ll x, string& b)
{
    if(b == "bksp") return x / 10;
    if(b == "oct")
    {
        string s = "";
        while(x > 0) {s = char('0' + x % 8) + s; x /= 8;}
        return s == "" ? 0 : stoll(s);
    }
    if(b[0] == '*') return x * stoll(b.substr(1));
    if(b[0] == '/') return x / stoll(b.substr(1));

    int p = b.find("->");
    if(p != -1)
    {
        string s = to_string(x);
        for(auto& c : s) if(c == b[0]) c = b[p + 2];
        return stoll(s);
    }

    return stoll(to_string(x) + b);
}

ll solve(vector<string>& a, ll steps, bool cap)
{
    set<ll> all = {0}, cur = {0};
    while(steps-- && !cur.empty())
    {
        set<ll> nxt;
        for(auto x : cur) for(auto& b : a)
        {
            ll y = press(x, b);
            if(cap && y > 9999) y = x;
            if(!all.count(y)) nxt.insert(y);
        }
        for(auto x : nxt) all.insert(x);
        cur = nxt;
    }

    ll sum = 0;
    for(auto x : all) sum += x;
    return sum;
}

int main()
{
    vector<string> a;
    string temp;
    while(cin>>temp) a.push_back(temp.substr(1, temp.size() - 2));

    ll ans1 = solve(a, 3, false);
    ll ans2 = solve(a, 1e9, true);

    cout << ans1 << " " << ans2 << endl;
}
