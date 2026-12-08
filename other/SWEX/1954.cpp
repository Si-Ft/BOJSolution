#include <stdio.h>
#define rep(i,a,b) for(int i=a;i<b;i++)

void PS(int TCnum);

int main() {
    int T;
    scanf("%d", &T);
    rep(i,1,T+1) PS(i);
    
    return 0;
}

// 우하좌상
int dy[4] = {0,1,0,-1};
int dx[4] = {1,0,-1,0};

void PS(int TCnum) {
    int N;
    scanf("%d", &N);
    int grid[10][10] = {0};
    int y=0, x=0, d=0, num=1;
    while(true) {     // 모든 칸이 찰 때까지 반복
        grid[y][x] = num++;
        if (num > N*N) break;
        int ny = y + dy[d];
        int nx = x + dx[d];
        if(ny<0||ny>=N||nx<0||nx>=N||grid[ny][nx]) d=(d+1)%4;
        y += dy[d];
        x += dx[d];
    }
    
    printf("#%d\n", TCnum);
    rep(i,0,N) { 
        rep(j,0,N) printf("%d ", grid[i][j]);
        printf("\n"); 
    }
}