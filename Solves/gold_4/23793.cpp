#include <stdio.h>
#include <vector>
#include <queue>
#define rep(i,a,b) for(int i=a;i<b;i++)
using namespace std;

// 가중치 포함 단방향 그래프
int N, M;   // 정점의 개수, 간선의 개수
vector<vector<pair<int, int>>> g;  // 그래프 인접 리스트
priority_queue<
    pair<int, int>, 
    vector<pair<int, int>>, 
    greater<pair<int, int>>
> pq;  // 최소 힙

// ban 번호가 있다면 해당 정점은 방문하지 않음
int dijk(int start, int end, int ban) {
    vector<int> dist(N + 1, 1<<30);
    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;  // 더 할 필요 없는 경로

        for (auto [v, w] : g[u]) {
            // 방문하지 않을 정점이라면 스킵
            if (v == ban) continue;
            // 거리 갱신 가능하면 갱신 후 추가 탐색
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    // 길이 있다면 해당 값 반환, 없다면 -1
    return dist[end] == (1<<30) ? -1 : dist[end];
}

int main() {
    scanf("%d %d", &N, &M);
    g.resize(N + 1);
    rep(i,0,M) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        g[u].push_back({v, w});
    }
    int st, mid, en;
    scanf("%d %d %d", &st, &mid, &en);
    int ans1 = dijk(st, mid, -1);
    int ans2 = dijk(mid, en, -1);
    int ans3 = dijk(st, en, mid);
    
    if (ans1 != -1 && ans2 != -1) ans1 += ans2;
    else ans1 = -1;
    printf("%d %d", ans1, ans3);

    return 0;
}