#include <iostream>
#include <queue>
#include <vector>
#include <cstring>
#include <algorithm>

using namespace std;

vector<vector<int>> box1;
vector<vector<int>> box2;

int r1, r2, c1, c2;
int N, Q;

int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, 1, 0, -1};

int visited[16][16];
int area[51]; // 각 무리의 넓이
int comp[51]; // 각 무리의 덩어리 개수

bool InRange(int x, int y) {
    return 0 <= x && x < N && 0 <= y && y < N;
}

void insert_guys(int index) {
    for (int i = r1; i < r2; i++) {
        for (int j = c1; j < c2; j++) {
            box1[i][j] = index;
        }
    }
}

// 격자 한 번 훑어서 모든 무리의 덩어리 수 + 넓이 계산, 쪼개진 무리 제거
void check_all() {
    memset(visited, 0, sizeof(visited));
    memset(comp, 0, sizeof(comp));
    memset(area, 0, sizeof(area));

    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            if (box1[x][y] == 0 || visited[x][y]) continue;

            int id = box1[x][y]; // 이 칸의 무리 번호로 BFS
            comp[id]++; // id 무리의 새 덩어리 발견
            queue<pair<int, int>> q;
            q.push({x, y});
            visited[x][y] = 1;
            area[id]++;

            while (!q.empty()) {
                int cx = q.front().first;
                int cy = q.front().second;
                q.pop();

                for (int d = 0; d < 4; d++) {
                    int nx = cx + dx[d];
                    int ny = cy + dy[d];
                    if (!InRange(nx, ny)) continue;
                    if (!visited[nx][ny] && box1[nx][ny] == id) {
                        visited[nx][ny] = 1;
                        area[id]++;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }

    // 쪼개진 무리 칸 지우기
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            if (comp[box1[x][y]] >= 2) box1[x][y] = 0;
        }
    }

    // 쪼개진 무리 넓이 0으로
    for (int id = 1; id <= 50; id++) {
        if (comp[id] >= 2) area[id] = 0;
    }
}

bool cmp(int a, int b) {
    if (area[a] != area[b]) return area[a] > area[b];
    return a < b;
}

void move_to_box2(int last) {
    box2.assign(N, vector<int>(N, 0));

    // 살아 있는 무리: 넓이 내림차순, 같으면 먼저 투입된 순
    vector<int> order;
    for (int id = 1; id <= last; id++) {
        if (area[id] > 0) order.push_back(id);
    }

    sort(order.begin(), order.end(), cmp);

    for (int id : order) {
        vector<pair<int, int>> cells;
        int mx = N, my = N;
        for (int x = 0; x < N; x++) {
            for (int y = 0; y < N; y++) {
                if (box1[x][y] == id) {
                    cells.push_back({x, y});
                    mx = min(mx, x);
                    my = min(my, y);
                }
            }
        }

        // 모양만 남기기 (가장 작은 x, y를 0으로 맞춤)
        for (int k = 0; k < cells.size(); k++) {
            cells[k].first -= mx;
            cells[k].second -= my;
        }

        // x 작은 순 -> y 작은 순으로 놓을 수 있는 첫 위치 찾기
        bool placed = false;
        for (int ox = 0; ox < N && !placed; ox++) {
            for (int oy = 0; oy < N && !placed; oy++) {
                bool ok = true;
                for (int k = 0; k < cells.size(); k++) {
                    int nx = ox + cells[k].first;
                    int ny = oy + cells[k].second;
                    if (!InRange(nx, ny) || box2[nx][ny] != 0) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    for (int k = 0; k < cells.size(); k++) {
                        box2[ox + cells[k].first][oy + cells[k].second] = id;
                    }
                    placed = true;
                }
            }
        }
    }
}

// box2에서 인접한 무리 쌍의 넓이 곱 합
long long score() {
    bool adj[51][51] = {};
    long long res = 0;

    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            int a = box2[x][y];
            if (a == 0) continue;

            for (int d = 0; d < 2; d++) { // +x, +y 방향만
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (!InRange(nx, ny)) continue;

                int b = box2[nx][ny];
                if (b == 0 || b == a) continue;

                int p = min(a, b), q = max(a, b);
                if (!adj[p][q]) { // 같은 쌍은 한 번만
                    adj[p][q] = true;
                    res += (long long)area[p] * area[q];
                }
            }
        }
    }
    return res;
}

int main() {

    cin >> N >> Q;

    box1.assign(N, vector<int>(N, 0));
    box2.assign(N, vector<int>(N, 0));

    for (int i = 1; i <= Q; i++) {
        cin >> r1 >> c1 >> r2 >> c2;

        // box1에 새 미생물 주입
        insert_guys(i);
        // 쪼개진 무리 제거 + 넓이 측정
        check_all();
        // box2로 배양 용기 이동
        move_to_box2(i);
        // box2에 인접한 미생물 크기 곱들 더해서 출력
        cout << score() << "\n";
        // box1에 box2 복사
        box1 = box2;
    }

    return 0;
}
