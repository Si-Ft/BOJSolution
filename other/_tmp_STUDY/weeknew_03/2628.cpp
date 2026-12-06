#include <stdio.h>
#include <vector>
#include <algorithm>
#define rep(i,a,b) for(int i=a;i<b;i++)
using namespace std;

int main() {
    int R, C;
    scanf("%d %d", &R, &C);
    int Q;
    scanf("%d", &Q);

    vector<int> cuts[2];    // 0 : 가로 / 1 : 세로
    cuts[0].push_back(0);
    cuts[1].push_back(0);
    cuts[0].push_back(C);
    cuts[1].push_back(R);

    rep(i,0,Q) {
        int d, n;
        scanf("%d %d", &d, &n);
        cuts[d].push_back(n);
    }

    sort(cuts[0].begin(), cuts[0].end());
    sort(cuts[1].begin(), cuts[1].end());

    int maxG[2] = {0};
    rep(i, 1, cuts[0].size()) {
        maxG[0] = max(maxG[0], cuts[0][i]-cuts[0][i-1]);
    }
    rep(i, 1, cuts[1].size()) {
        maxG[1] = max(maxG[1], cuts[1][i]-cuts[1][i-1]);
    }

    printf("%d\n", maxG[0]*maxG[1]);
    return 0;
}