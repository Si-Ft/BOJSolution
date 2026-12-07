#include <stdio.h>
#define rep(i,a,b) for(int i=a;i<b;i++)

int dp[10][2] = {0};
int graph[6][5] = {0};
int MOD = 1234567;

int dy[4] = {1,0,-1,0};
int dx[4] = {0,1,0,-1};

void PS(int TCnum);

int main() {
    int T;
    scanf("%d", &T);
    rep(i,1,T+1) PS(i);
    
    return 0;
}

void PS(int TCnum) {
    int N;
    scanf("%d", &N);
    rep(i,0,6) rep(j,0,5) graph[i][j] = -1;
    rep(i,0,10) {
        dp[i][0] = 1;
        graph[(i/3)+1][(i%3)+1] = i%10;
    }
    rep(i,1,N) {
        rep(j,0,10) dp[j][i%2] = 0;
        rep(j,0,10) {
            int y = (j/3)+1;
            int x = j%3+1;
            rep(k,0,4) {
                int ny = y+dy[k];
                int nx = x+dx[k];
                if(graph[ny][nx] != -1) dp[j][i%2] = (dp[j][i%2] + dp[graph[ny][nx]][(i-1)%2]) % MOD;
            }
        }
    }

    int ans = 0;
    rep(i,0,10) ans = (ans + dp[i][(N-1)%2]) % MOD;
    printf("%d\n", ans);
}