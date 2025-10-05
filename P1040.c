#include "stdio.h"

long long maxPoints(int, int, int[], int[][30]);
void print(int seq[][30], int start, int end) {
    if(start > end) return;
    if(start == end) {
        printf("%d ", start + 1);
        return;
    }
    int root = seq[start][end];
    printf("%d ", root + 1);
    print(seq, start, root - 1);
    print(seq, root + 1, end);
}

int main() {
    int point[30] = {0};
    int seq[30][30] = {0};
    int n;
    scanf("%d", &n);
    for(int i = 0; i < n; i++) {
        scanf("%d", &point[i]);
    }
    printf("%lld\n", maxPoints(0, n - 1, point, seq));
    print(seq, 0, n - 1);
    return 0;
}

long long maxPoints(int start, int end, int point[], int seq[][30]) {
    if(start > end) return 1;
    if(start == end) return point[start];
    long long res = 0;
    int largest = start;
    for(int i = start; i <= end; i++) {
        long long now = point[i] + maxPoints(start, i - 1, point, seq) * maxPoints(i + 1, end, point, seq);
        if(now > res) {
            res = now;
            largest = i;
        }
    }
    seq[start][end] = largest;
    return res;
}