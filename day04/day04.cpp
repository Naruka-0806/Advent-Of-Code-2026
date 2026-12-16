#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll calc(string& s)
{
    for(int len = 1; len <= s.size(); len++)
    {
        string temp = "";
        ll idk = len;
        while(idk--) temp += '?';

        bool blah = true;
        for(int i=0; i<s.size(); i++)
        {
            ll j = i % len;
            if(temp[j] == '?') temp[j] = s[i];
            if(s[i] == '?') continue;
            if(temp[j] != '?' && temp[j] != s[i]) {blah = false;break;}
        }

        if(blah == true) return len;
    }

    return (ll)s.size();
}

int main()
{
    vector<string> a;
    string temp;
    while(cin>>temp) a.push_back(temp);

    ll ans1 = 0, ans2 = 0;
    temp = "";
    for(auto s : a) 
    {
        ans1 += calc(s);
        temp += s;
    }
    ans2 = calc(temp);

    cout << ans1 << " " << ans2 << endl;
}
