#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

vector<vector<ll>> adj, d;
ll m, k;

vector<ll> bfs(ll s)
{
    vector<ll> dist(adj.size(), -1);
    queue<ll> q;
    dist[s] = 0;
    q.push(s);
    while(!q.empty())
    {
        ll u = q.front();
        q.pop();
        for(auto v : adj[u])
        {
            if(dist[v] == -1)
            {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

void getpos(ll u, ll flip, double& r, double& c)
{
    r = (d[0][u] + d[k][u] - m) / 2;
    c = (d[0][u] - d[k][u] + m) / 2;
    if(flip) c = -c;
}

int main()
{
    string temp;
    vector<pair<ll,ll>> e;
    ll n = 0;
    while(cin>>temp)
    {
        vector<ll> nums;
        ll x = 0;
        for(auto c : temp)
        {
            if(isdigit(c)) x = x * 10 + (c - '0');
            else
            {
                nums.push_back(x);
                x = 0;
            }
        }
        nums.push_back(x);

        for(int i = 1; i < nums.size(); i++)
        {
            e.push_back({nums[0], nums[i]});
            n = max({n, nums[0], nums[i]});
        }
    }

    adj.resize(n + 1);
    for(auto [u, v] : e)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for(auto& x : adj)
    {
        sort(x.begin(), x.end());
        x.erase(unique(x.begin(), x.end()), x.end());
    }

    vector<ll> cor;
    for(ll u = 0; u <= n; u++)
    {
        if(adj[u].size() == 2)
        {
            cor.push_back(u);
            d.push_back(bfs(u));
        }
    }

    ll ans1 = 0;
    for(ll u = 0; u <= n; u++)
        if(d[0][u] != -1 && d[0][u] == d[1][u] && d[1][u] == d[2][u] && d[2][u] == d[3][u]) ans1 = u;

    m = min({d[0][cor[1]], d[0][cor[2]], d[0][cor[3]]});
    k = 1;
    while(d[0][cor[k]] != m) k++;

    string ans2 = "";
    for(ll f = 0; f < 2; f++)
    {
        double r1, c1, r2, c2, r3, c3, r, c;
        getpos(1, f, r1, c1);
        getpos(2, f, r2, c2);
        getpos(3, f, r3, c3);
        getpos(2026, f, r, c);

        double px = r2 - r1, py = c2 - c1;
        double qx = 29 - 47, qy = 59 - 30;
        double ax = (qx * px + qy * py) / (px * px + py * py);
        double ay = (qy * px - qx * py) / (px * px + py * py);

        double x3 = ax * (r3 - r1) - ay * (c3 - c1) + 47;
        double y3 = ax * (c3 - c1) + ay * (r3 - r1) + 30;
        if(fabs(x3 - 56) > 1e-6 || fabs(y3 - 35) > 1e-6) continue;

        double x = ax * (r - r1) - ay * (c - c1) + 47;
        double y = ax * (c - c1) + ay * (r - r1) + 30;
        ans2 = to_string(llround(x)) + "," + to_string(llround(y));
    }

    cout << ans1 << " " << ans2 << endl;
}
