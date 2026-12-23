#define ll long long
#include <stdio.h>
#include <vector>
#include <queue>
#define rep(i,a,b) for(int i=a;i<b;i++)
using namespace std;

int N, M;
vector<vector<pair<int, ll>>> g;
priority_queue<
    pair<ll, int>, 
    vector<pair<ll, int>>, 
    greater<pair<ll, int>>
> pq;   // 거리, 정점 번호
vector<ll> diststart, distend;   // 시작점부터 현재 정점까지 거리, 도착점부터 현재 정점까지 거리

// 시작과 끝 정점
int st, en;

// 중간 정점들
int P;
int mids[100000];

// 모든 정점에 대해 다익스트라 알고리즘
void dijkst(int start) {
    diststart[start] = 0;
    pq.push({0, start});
    while(!pq.empty()) {
        ll d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if(d > diststart[u]) continue;
        for(auto &edge : g[u]) {
            int v = edge.first;
            ll w = edge.second;
            if(diststart[v] > d + w) {
                diststart[v] = d + w;
                pq.push({diststart[v], v});
            }
        }
    }
}

void disten(int start) {
    distend[start] = 0;
    pq.push({0, start});
    while(!pq.empty()) {
        ll d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if(d > distend[u]) continue;
        for(auto &edge : g[u]) {
            int v = edge.first;
            ll w = edge.second;
            if(distend[v] > d + w) {
                distend[v] = d + w;
                pq.push({distend[v], v});
            }
        }
    }
}

int main() {
    scanf("%d %d", &N, &M);
    g.resize(N + 1);
    diststart.resize(N + 1, 1LL<<60);
    distend.resize(N + 1, 1LL<<60);

    // 양방향 그래프 초기화
    rep(i,0,M) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    scanf("%d %d", &st, &en);
    scanf("%d", &P);
    rep(i,0,P) scanf("%d", &mids[i]);

    dijkst(st);
    disten(en);

    // mids 리스트에 있는 정점 기준으로 시작점+도착점 합의 최소값. 
    ll ans = 1LL<<60;
    rep(i,0,P) {
        int mid = mids[i];
        if(diststart[mid] < (1LL<<60) && distend[mid] < (1LL<<60)) {
            ans = min(ans, diststart[mid] + distend[mid]);
        }
    }
    printf("%lld\n", ans==(1LL<<60) ? -1 : ans);

    return 0;
}