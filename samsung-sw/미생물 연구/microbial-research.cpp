#include <iostream>
#include <queue>
#include <vector>
#include <cstring>
#include <algorithm>

using namespace std;

vector<vector<int>> box1;
vector<vector<int>> box2;

int r1, c1, r2, c2;
int N, Q;

int dx[4] = {1, 0, -1, 0};
int dy[4] = {0, 1, 0, -1};

int visited[16][16];
int area[51];
int group_cnt[51];

void insert_guys(int index) {
    for (int i = r1; i < r2; i++) {
        for (int j = c1; j < c2; j++) {
            box1[i][j] = index;
        }
    }
}

bool InRange(int x, int y) {
    return 0 <= x && x < N && 0 <= y && y < N;
}

void check_all() {
    memset(visited, 0, sizeof(visited));
    memset(area, 0, sizeof(area));
    memset(group_cnt, 0, sizeof(group_cnt));

    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            if (box1[x][y] == 0 || visited[x][y]) continue;

            int id = box1[x][y];
            queue<pair<int, int>> q;
            q.push({x, y});
            group_cnt[id]++;
            area[id]++;
            visited[x][y] = 1;

            while (!q.empty()) {
                int cx = q.front().first;
                int cy = q.front().second;
                q.pop();

                for (int d = 0; d < 4; d++) {
                    int nx = cx + dx[d];
                    int ny = cy + dy[d];

                    if (!InRange(nx, ny)) continue;
                    if (!visited[nx][ny] && box1[nx][ny] == id) {
                        area[id]++;
                        visited[nx][ny] = 1;
                        q.push({nx, ny});
                    }

                }

            }

        }
    }
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            int id = box1[x][y];
            if (group_cnt[id] >= 2) box1[x][y] = 0;
        }
    }

    for (int id = 1; id <= 50; id++) {
        if (group_cnt[id] >= 2) area[id] = 0;
    }
}

bool cmp(int a, int b) {
    if (area[a] != area[b]) return area[a] > area[b];
    return a < b;
}

void move_to_box2(int last) {
    box2.assign(N, vector<int>(N, 0));

    vector<int> order;
    for (int id = 1; id <= last; id++) {
        if (area[id] > 0) order.push_back(id);
    }

    sort(order.begin(), order.end(), cmp);

    for (int i = 0; i < order.size(); i++) {
        int id = order[i];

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

        for (int k = 0; k < cells.size(); k++) {
            cells[k].first -= mx;
            cells[k].second -= my;
        }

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

long long score() {
    bool adj[51][51] = {};
    long long res = 0;

    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            int a = box2[x][y];
            if (a == 0) continue;

            for (int d = 0; d < 2; d++) {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (!InRange(nx, ny)) continue;

                int b = box2[nx][ny];
                if (b == 0 || b == a) continue;

                int p = min(a, b), q = max(a, b);
                if (!adj[p][q]) {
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

        // box1에 미생물 주입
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
