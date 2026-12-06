#include <stdio.h>
#define rep(i,a,b) for(int i=a;i<b;i++)

int main() {
    char S[4001];
    scanf("%s", S);

    bool PKHT[4][13] = {false};
    int ptr = 0;
    while(S[ptr]!='\0') {
        // 카드 모양 파싱
        int cidx = 0;
        switch(S[ptr]) {
            case 'P': cidx = 0; break;
            case 'K': cidx = 1; break;
            case 'H': cidx = 2; break;
            case 'T': cidx = 3; break;
        }

        // 두 자리 숫자 파싱
        int n = (S[ptr+1]-'0')*10 + (S[ptr+2]-'0');
        if (PKHT[cidx][n-1]) {
            printf("GRESKA\n");
            return 0;
        }
        PKHT[cidx][n-1] = true;
        ptr += 3;
    }

    rep(i,0,4) {
        int cnt = 0;
        rep(j,0,13) if(!PKHT[i][j]) cnt++;
        printf("%d ", cnt);
    }

    return 0;
}