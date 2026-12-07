#include <stdio.h>
#include <deque>
#include <utility>
#include <assert.h>
using namespace std;
#define rep(i,a,b) for(int i=a;i<b;i++)

int arr[1000001];

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    rep(i,0,N) scanf("%d", &arr[i]);

    assert(N >= 2*(M-1)+1);

    // deque을 이용하여 한 구간의 최댓값 구하기
    // 초기 0 ~ 2*M 범위의 값을 deque에 넣고 시작함
    int st = 0, en = 2*(M-1);
    deque<pair<int,int>> dq;   // index, value
    rep(i,0,2*(M-1)+1) {
        // 덱의 뒤쪽에 집어넣으면서 본인보다 작은 값은 쳐냄 (front에 최댓값부터 뒤로 갈 수록 내림차순으로 남김)
        // 그래야 front가 idx초과로 pop될 때도 구간의 최대값이 유지됨.
        while(!dq.empty() && dq.back().second <= arr[i]) dq.pop_back();
        dq.push_back({i, arr[i]});
    }

    while(true) {
        printf("%d ", dq.front().second);
        st++;
        en++;
        if(en >= N) break;
        if(!dq.empty() && dq.front().first < st) dq.pop_front();    // 인덱스 범위 초과
        while(!dq.empty() && dq.back().second <= arr[en]) dq.pop_back();
        dq.push_back({en, arr[en]});
    }
    
    return 0;
}