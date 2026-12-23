#include <stdio.h>
#include <algorithm>
#include <queue>
#define rep(i,a,b) for(int i=a;i<b;i++)
using namespace std;

int R, C;
char grid[1001][1001];
bool visited[1001][1001] = {false};

char seq[200002];       // 여행 기록
int sy, sx;             // 한별이 현재 위치

int dy[4] = {-1, 0, 1, 0};
int dx[4] = {0, 1, 0, -1};

// 와드 설치 시 해당 구역 전부 bfs로 밝힘
void bfs(int sy, int sx, char c) {
    if (visited[sy][sx]) return;

    queue<pair<int, int>> q;
    q.push({sy, sx});
    visited[sy][sx] = true;
    while(!q.empty()) {
        int cy = q.front().first;
        int cx = q.front().second;
        q.pop();
        rep(i,0,4) {
            int ny = cy + dy[i];
            int nx = cx + dx[i];
            if(ny < 0 || ny >= R || nx < 0 || nx >= C) continue;
            if(visited[ny][nx] || grid[ny][nx] != c) continue;
            visited[ny][nx] = true;
            q.push({ny, nx});
        }
    }
}

int main() {
    // 입력
    scanf("%d %d", &R, &C);
    rep(i,0,R) scanf("%s", grid[i]);
    scanf("%d %d", &sy, &sx);
    sy--; sx--;
    scanf("%s", seq);
    
    // 이동 시뮬레이션
    for (int i=0; seq[i] != '\0'; i++) {
        int dir = -1;
        switch(seq[i]) {
            case 'U': dir = 0; break;
            case 'R': dir = 1; break;
            case 'D': dir = 2; break;
            case 'L': dir = 3; break;
            case 'W': bfs(sy, sx, grid[sy][sx]); break;
            default: break;
        }
        if (dir != -1) {
            sy += dy[dir];
            sx += dx[dir];
        }
    }

    // 최종 위치 주변의 visited는 true로
    visited[sy][sx] = true;
    rep(i,0,4) {
        int ny = sy + dy[i];
        int nx = sx + dx[i];
        if(ny < 0 || ny >= R || nx < 0 || nx >= C) continue;
        visited[ny][nx] = true;
    }

    // 시야가 보이는 상태 출력
    rep(y,0,R) {
        rep(x,0,C) {
            if (visited[y][x]) printf(".");
            else printf("#");
        }
        printf("\n");
    }

    return 0;
}