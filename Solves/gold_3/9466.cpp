#include <stdio.h>
#include <queue>
#define rep(i,a,b) for(int i=a;i<b;i++)
using namespace std;

void PS(int TCnum);

int main() {
    int T;
    scanf("%d", &T);
    rep(i,1,T+1) PS(i);
    
    return 0;
}

int ans;
int choice[100001] = {0};
bool visited[100001];
queue<int> q;

// 사이클 찾는 dfs
int dfs(int cur) {
    if (visited[cur]) return cur;
    q.push(cur);
    visited[cur] = true;
    return dfs(choice[cur]);
}

void PS(int TCnum) {
    int N;
    scanf("%d", &N);
    rep(i,1,N+1) {
        scanf("%d", &choice[i]);
        visited[i] = false;
    }
    ans = 0;

    rep(i,1,N+1) {
        if (visited[i]) continue;
        int cstart = dfs(i);

        // 사이클이 아닌 부분
        while(!q.empty() && q.front() != cstart) {
            q.pop();
            ans++;
        }

        // 사이클 부분 제거
        while(!q.empty()) q.pop();
    }

    printf("%d\n", ans);
}