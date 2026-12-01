#include <iostream>
#include <vector>
using namespace std;

struct Box {
    int k, r, c, h, w; // r: 바닥 행, c: 왼쪽 열 (0-indexed)
    bool alive;
};

int N, M;
vector<vector<int>> space;
vector<Box> boxes;

void paint(const Box& b, int val) {
    for (int row = b.r - b.h + 1; row <= b.r; row++) {
        for (int col = b.c; col < b.c + b.w; col++) {
            space[row][col] = val;
        }
    }
}

// 박스 바닥 바로 아랫줄에서 박스 가로 범위가 다 비어있으면 true. 맨 바닥이면 false.
bool can_down(const Box& b) {
    if (b.r + 1 >= N) return false; // 이미 맨 바닥이면 못 내려감
    for (int col = b.c; col < b.c + b.w; col++) {
        if (space[b.r + 1][col] != 0) { // 아래에 다른 박스가 있으면 못내림
            return false;
        }
    }
    return true;
}

void gravity() {
    bool moved = true;
    while (moved) {
        moved = false;
        for (auto& b : boxes) {
            if (!b.alive) continue; // 이미 하차한 박스는 건너뜀
            while (can_down(b)) { // 내려갈 수 있는 동안 계속
                paint(b, 0); // 1) 현재 위치에서 지우고
                b.r++; // 2) 바닥 행을 한 칸 아래로
                paint(b, b.k); // 3) 새 위치에 다시 그림
                moved = true;
            }
        }
    }
}

// 박스가 차지하는 모든 행에서, 왼쪽(또는 오른쪽) 끝까지 다 비어있으면 true.
// 한 줄이라도 막히면 false.
bool can_out(const Box& b, int dir) {
    for (int row = b.r - b.h + 1; row <= b.r; row++) {
        if (dir == -1) {
            for (int col = 0; col < b.c; col++) {
                if (space[row][col] != 0) return false;
            }
        }
        else {
            for (int col = b.c + b.w; col < N; col++) {
                if (space[row][col] != 0) return false;
            }
        }

    }
    return true;
}

void unload(int dir) {
    int best = -1; // 고른 박스의 boxes 인덱스
    for (int i = 0; i < (int)boxes.size(); i++) {
        if (!boxes[i].alive || !can_out(boxes[i], dir)) continue;
        if (best == -1 || boxes[i].k < boxes[best].k) best = i;
    }
    cout << boxes[best].k << "\n";
    paint(boxes[best], 0); // 격자에서 제거
    boxes[best].alive = false; // 하차 처리
}

int main() {

    cin >> N >> M;
    space.assign(N, vector<int>(N, 0));

    for (int i = 0; i < M; i++) {
        int k, h, w, c;
        cin >> k >> h >> w >> c;

        // 택배 쌓기
        int current_row = 0;
        for (int row = 0; row < N; row++) { // 위에서 아래로
            int cnt_col = 0;
            for (int col = c - 1; col < c - 1 + w; col++) { // 박스 밑부분
                if (space[row][col] == 0) { // 비어있으면
                    cnt_col++;
                }
                else { // 비어있지 않으면
                    break;
                }
            }
            if (cnt_col == w) { // 박스 밑부분이 들어갈 자리가 있을 때
                current_row = row;
            }
            else {
                break;
            }
        }

        Box b = {k, current_row, c - 1, h, w, true};
        paint(b, k); // 격자에 그리기
        boxes.push_back(b);
    }

    // 하차: 좌 우 번갈아 //
    int cnt = 0; // 하차 개수
    while (true) {
        unload(-1); // 좌측 하차
        gravity();
        if (++cnt == M) break; // 다 뺐으면 종료

        unload(1); // 우측 하차
        gravity();
        if (++cnt == M) break;
    }

    return 0;
}
