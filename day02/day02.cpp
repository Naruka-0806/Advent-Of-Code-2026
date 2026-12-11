#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
map<char,ll> val = {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}};
map<ll,char> val2 = {{1, 'r'}, {2, 'o'}, {3, 'y'}, {4, 'g'}, {5, 'b'}, {6, 'v'}};

ll calc(string& s)
{
    ll ans = 0;
    for(int i=1; i<s.size(); i++)
    {
        ll temp = (val[s[i]] - val[s[i-1]] + 6) % 6;
        if(temp == 0) temp = 6;
        ans += temp;
    }
    return ans;
}

int main()
{
    string s;cin>>s;
    s = 'r' + s;

    ll ans1 = calc(s);
    
    vector<ll> freq(6,0);
    ll p = 1;
    for(int i=1; i<s.size(); i++) freq[val[s[i]] - 1]++;
    while(freq[0]--) s[p++] = val2[1];
    for(int i=5; i>=1; i--) while(freq[i]--) s[p++] = val2[i+1];

    ll ans2 = calc(s);

    cout << ans1 << " " << ans2 << endl;
}
