#include <stdio.h>
#include <algorithm>
#define rep(i,a,b) for(int i=a;i<b;i++)

bool arr[100001];

int main() {
    int N, K, B;
    scanf("%d %d %d", &N, &K, &B);
    rep(i,0,B) {
        int x;
        scanf("%d", &x);
        arr[x-1] = true;
    }

    // 초기 K개 구간에 고장난 신호등이 몇 개인지 체크
    int cnt = 0;
    int ans = 100001;
    rep(i,0,K) if(arr[i]) cnt++;
    ans = cnt;

    // 슬라이딩 윈도우로 나머지 구간 체크
    rep(i,K,N) {
        if(arr[i]) cnt++;           // 새로 추가된 구간
        if(arr[i-K]) cnt--;         // 제외되는 구간
        ans = std::min(ans, cnt);   // 구간 내 고장난 신호등 최소 수 갱신
    }

    printf("%d\n", ans);
    return 0;
}