#include <stdio.h>
#include <queue>
#define rep(i,a,b) for(int i=a;i<b;i++)
using namespace std;

int dist[100001] = {0};
queue<int> q;           // bfs용 큐
queue<int> q2;          // dist 경계선까지 리스트

int main() {
    int N, K;
    scanf("%d %d", &N, &K);
    q.push(N);
    q.push(-1);

    int cnt = 0;
    int cdist = 1;
    bool found = false;

    while(true) {
        int cur = q.front(); q.pop();
        // printf("%d ", cur);

        // 거리 증가 경계선으로 체크
        if (cur == -1) {
            if (found) break;   // 최단거리 모든 경우 찾으면 종료
            while(!q2.empty()) {    // 대기중인 리스트들 옮김
                int v = q2.front();
                dist[v] = cdist;
                q.push(v);
                q2.pop();
            }
            cdist++;
            q.push(-1);
            continue;
        }

        // 방문 여부 확인 전에 중복된 위치의 개수 체크
        if (cur == K) {
            found = true;
            cnt++;
        }

        // 갈 수 있는 곳의 리스트를 전부 방문 처리
        if (cur-1>=0 && !dist[cur-1]) q2.push(cur-1);
        if (cur+1<=100000 && !dist[cur+1]) q2.push(cur+1);
        if (cur*2<=100000 && !dist[cur*2]) q2.push(cur*2);
    }

    printf("%d\n%d", cdist-1, cnt);

    return 0;
}