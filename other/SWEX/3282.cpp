#include <stdio.h>
#include <algorithm>
#define rep(i,a,b) for(int i=a;i<b;i++)
#define rrep(i,a,b) for(int i=a;i>b;i--)
using namespace std;

void PS(int TCnum);

int main() {
    int T;
    scanf("%d", &T);
    rep(i,1,T+1) PS(i);
    
    return 0;
}

// idx : 부피 | value : 최대 가치
int dp[1001] = {0};

void PS(int TCnum) {
    int N, K;
    scanf("%d %d", &N, &K);
    rep(i,0,K+1) dp[i] = 0;
    rep(i,0,N) {
        int v, c;
        scanf("%d %d", &v, &c);
        rrep(j,K,v-1) dp[j] = max(dp[j], dp[j-v] + c);
    }

    printf("#%d %d\n", TCnum, dp[K]);
}