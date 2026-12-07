#include <stdio.h>
#include <algorithm>
#define rep(i,a,b) for(int i=a;i<b;i++)

void PS(int TCnum);

int main() {
    int T;
    scanf("%d", &T);
    rep(i,1,T+1) PS(i);
    
    return 0;
}

int sd[3] = {0, 1, -1};

void PS(int TCnum) {
    int N;
    scanf("%d", &N);

    int dist = 0;
    int spd = 0;
    rep(i,0,N) {
        int cmd, acc = 0;   // 커맨드 값과 가속도
        scanf("%d", &cmd);
        if(cmd) scanf("%d", &acc);
        spd = std::max(0, spd + sd[cmd]*acc);   // 가속, 감속 여부에 따라 속도 조정
        dist += spd;
    }
    printf("#%d %d\n", TCnum, dist);
}