#include <stdio.h>
#include <algorithm>
#define rep(i,a,b) for(int i=a;i<b;i++)

int main() {
    long long N;
    scanf("%lld",&N);
    int dice[6];        // 0<->5 / 1<->4 / 2<->3
    rep(i,0,6) scanf("%d",&dice[i]);

    long long ans = 0;

    // 특수) N이 1일 때 바닥 제외 5면 전부 노출
    if(N==1) {
        int max = dice[0];
        rep(i,1,6) if(dice[i]>max) max = dice[i];
        rep(i,0,6) ans += dice[i];
        ans -= max;
        printf("%lld\n",ans);
        return 0;
    }

    // 실제로 쓰는 면은 "0<->5 / 1<->4 / 2<->3" 에서 최소값만 사용하고, 오름차순 정렬
    int use[3];
    use[0] = dice[0]<dice[5]?dice[0]:dice[5];
    use[1] = dice[1]<dice[4]?dice[1]:dice[4];
    use[2] = dice[2]<dice[3]?dice[2]:dice[3];

    std::sort(use,use+3);

    // 현재 N 개수에서 면이 1,2,3개가 노출된 주사위 개수
    long long umin = use[0]+use[1]+use[2];
    long long cnt;

    // 1. 면이 3개 노출된 주사위 : 4개(고정)
    cnt = 4;
    ans += umin*cnt;

    // 2. 면이 2개 노출된 주사위
    umin -= use[2];
    cnt = (N-2)*4;           // 상단 면
    cnt += (N-1)*4;          // 측면 면
    ans += umin*cnt;

    // 3. 면이 1개 노출된 주사위
    umin -= use[1];
    cnt = (N-2)*(N-2);       // 상단 면
    cnt += (N-2)*(N-1)*4;    // 측면 면
    ans += umin*cnt;

    printf("%lld", ans);

    return 0;
}