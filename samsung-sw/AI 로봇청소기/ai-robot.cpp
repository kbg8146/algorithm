#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;

int N, K, L;
int floor[51][51];
vector<pair<int, int>> robot;
int robot_stand[51][51];
int robot_dir[51];

bool InRange(int x, int y) {
    return 0 <= x && x < N && 0 <= y && y < N;
}

// 상, 좌, 우, 하
int dx[4] = {-1, 0, 0, 1};
int dy[4] = {0, -1, 1, 0};

void check1() {
    for (int i = 1; i <= K; i++) {
        cout << robot[i].first << "," << robot[i].second << "\n";
    }
    cout << "\n";
}

void check2() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << floor[i][j] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

void move_to_dust(int robot_num) {
    int sx = robot[robot_num].first;
    int sy = robot[robot_num].second;
    if (floor[sx][sy] > 0) return; // 내 칸에 먼지가 있으면 제자리

    queue<pair<int, int>> q;
    int visited[51][51] = {};
    q.push({sx, sy});
    visited[sx][sy] = 1;

    int best_d = 1e9, bx = -1, by = -1;

    while (!q.empty()) {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        if (visited[x][y] >= best_d) break; // 더 먼 거리는 볼 필요 없음

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            // 범위 벗어나면 skip
            if (!InRange(nx, ny)) continue;
            // 방문 skip
            if (visited[nx][ny]) continue;
            // 장애물이 있으면 skip
            if (floor[nx][ny] == -1) continue;
            // 청소기가 위치해있으면 skip
            if (robot_stand[nx][ny]) continue;

            visited[nx][ny] = visited[x][y] + 1; // 거리 기록

            // 빈 공간이면 큐에 넣는다.
            if (floor[nx][ny] == 0) {
                q.push({nx, ny});
            }
            // 먼지를 찾으면 후보로 등록
            else {
                int d = visited[nx][ny];
                if (d < best_d || // 더 가깝거나
                    (d == best_d && (nx < bx || // 거리 같고 행이 작거나
                            (nx == bx && ny < by)))) { // 행도 같고 열이 작으면
                                best_d = d;
                                bx = nx;
                                by = ny;
                            }
                // 먼지 칸은 큐에 넣지 않는다
                // (그 너머의 먼지는 이 먼지보다
                // 무조건 멀어서 후보가 될수 없다)
            }
        }
    }
    // 갈 수 있는 먼지가 하나도 없으면 제자리
    if (bx == -1) return;

    // 이동: 떠나는 칸은 지우고, 도착 칸에 표시
    robot_stand[sx][sy] = 0;
    robot_stand[bx][by] = robot_num;
    robot[robot_num].first = bx;
    robot[robot_num].second = by;
}

// 청소 방향 우선순위: 우, 하, 좌, 상
int dxx[4] = {0, 1, 0, -1};
int dyy[4] = {1, 0, -1, 0};

void clean(int robot_num) {
    int dir_dust_total[4] = {}; // 우, 하, 좌, 상

    int x = robot[robot_num].first;
    int y = robot[robot_num].second;
    for (int i = 0; i < 4; i++) {
        dir_dust_total[i] += min(floor[x][y], 20); // 본인 칸

        int dir = i + 4;
        for (int j = dir - 1; j <= dir + 1; j++) {
            int nx = x + dxx[j % 4];
            int ny = y + dyy[j % 4];
            if (!InRange(nx, ny)) continue;
            if (floor[nx][ny] == -1) continue;

            // 청소할 수 있는 양을 비교해야 하므로 칸마다 최대 20으로 자른다
            dir_dust_total[i] += min(floor[nx][ny], 20);
        }
    }

    int max_total = -1;
    int final_dir = -1;
    for (int i = 0; i < 4; i++) {
        if (dir_dust_total[i] > max_total) {
            max_total = dir_dust_total[i];
            final_dir = i;
        }
    }

    // 본인 칸 청소
    if (floor[x][y] > 20) floor[x][y] -= 20;
    else floor[x][y] = 0;

    // 왼쪽, 정면, 오른쪽 칸 청소
    for (int i = final_dir + 4 - 1; i <= final_dir + 4 + 1; i++) {
        int nx = x + dxx[i % 4];
        int ny = y + dyy[i % 4];

        if (!InRange(nx, ny)) continue;
        if (floor[nx][ny] == -1 || floor[nx][ny] == 0) continue;
        if (floor[nx][ny] > 20) floor[nx][ny] -= 20;
        else floor[nx][ny] = 0;
    }
}

void stack_dust() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (floor[i][j] == -1) continue;
            if (floor[i][j]) floor[i][j] += 5;
        }
    }
}

void diffusion_dust() {
    int add_dust[51][51] = {};
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int total_dust = 0;
            if (floor[i][j] == 0) {
                for (int dir = 0; dir < 4; dir++) {
                    int nx = i + dx[dir];
                    int ny = j + dy[dir];

                    if (!InRange(nx, ny)) continue;
                    if (floor[nx][ny] == -1) continue;
                    total_dust += floor[nx][ny];
                }
                add_dust[i][j] = total_dust / 10;
            }
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            floor[i][j] += add_dust[i][j];
        }
    }
}

int print() {
    int total = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (floor[i][j] == -1) continue;
            total += floor[i][j];
        }
    }
    return total;
}

int main() {
    cin >> N >> K >> L;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> floor[i][j];
        }
    }
    robot.assign(K + 1, pair<int, int>(0, 0));
    for (int i = 1; i <= K; i++) {
        int r, c;
        cin >> r >> c;
        robot[i].first = r - 1;
        robot[i].second = c - 1;

        // 초기 위치 표시
        robot_stand[r - 1][c - 1] = i;
    }
    // ------------- 입력 ---------------- //
    // L번 반복
    for (int i = 0; i < L; i++) {

        // 1. 청소기 이동

        // 청소기 번호 순서대로 이동거리가 가장 가까운 격자로 이동 O
        for (int j = 1; j <= K; j++) {
            move_to_dust(j);
        }

        // 2. 청소
        for (int j = 1; j <= K; j++) {
            clean(j);
        }

        // 3. 먼지 축적
        stack_dust();

        // 4. 먼지 확산
        diffusion_dust();

        // 5. 출력
        cout << print() << "\n";
        if (print() == 0) break;

    }

    return 0;
}
