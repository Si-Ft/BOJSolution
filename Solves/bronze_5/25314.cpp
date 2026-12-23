#include <stdio.h>
#define rep(i,a,b) for(int i=a;i<b;i++)

int main() {
    int N;
    scanf("%d", &N);
    N /= 4;
    rep(i,0,N) printf("long ");
    printf("int");
    return 0;
}