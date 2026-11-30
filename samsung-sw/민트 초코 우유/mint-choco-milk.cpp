#include <iostream>
#include <vector>
#include <queue>
#include <cstring>
#include <algorithm>
using namespace std;

int N, T;

vector<vector<int>> Fs; // 음식 비트마스크: 민트=4, 초코=2, 우유=1
vector<vector<int>> B;

int visited[51][51];
bool defended[51][51]; // 당일 방어 상태
vector<pair<int, int>> heads;

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int group_num;

void check_2() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << Fs[i][j] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

void check_1() {
    for (int i = 1; i <= group_num; i++) {
        cout << heads[i].first << "," << heads[i].second << " ";
    }
}

void raise_belive() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            B[i][j]++;
        }
    }
}

bool InRange(int x, int y) {
    return 0 <= x && x < N && 0 <= y && y < N;
}

void make_group() {
    memset(visited, 0, sizeof(visited));
    group_num = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            if (visited[i][j]) continue;

            group_num++;
            queue<pair<int, int>> q;
            q.push({i, j});
            visited[i][j] = group_num;

            while (!q.empty()) {
                int x = q.front().first;
                int y = q.front().second;
                q.pop();

                for (int i = 0; i < 4; i++) {
                    int nx = x + dx[i];
                    int ny = y + dy[i];

                    if (!InRange(nx, ny)) continue;
                    if (!visited[nx][ny] && Fs[x][y] == Fs[nx][ny]) {
                        q.push({nx, ny});
                        visited[nx][ny] = group_num;
                    }
                }
            }
        }
    }
}

void elect_head() {
    heads.assign(group_num + 1, pair<int, int>(0, 0));
    for (int n = 1; n <= group_num; n++) {
        int max_num = -1;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (visited[i][j] == n) {
                    if (B[i][j] > max_num) {
                        max_num = B[i][j];
                        heads[n] = {i, j};
                    }
                }
            }
        }
    }
}

void give_belive_to_head() {
    for (int n = 1; n <= group_num; n++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (visited[i][j] == n) { // 같은 그룹
                    if (heads[n].first == i && heads[n].second == j) continue;
                    B[heads[n].first][heads[n].second]++;
                    B[i][j]--;
                }
            }
        }
    }
}

int food_cnt(int f) {
    int cnt = 0;
    if (f & 4) cnt++; // 민트
    if (f & 2) cnt++; // 초코
    if (f & 1) cnt++; // 우유
    return cnt;
}

bool cmp(pair<int, int> a, pair<int, int> b) {
    int fa = food_cnt(Fs[a.first][a.second]);
    int fb = food_cnt(Fs[b.first][b.second]);
    if (fa != fb) return fa < fb; // 단일 -> 이중 -> 삼중

    int ba = B[a.first][a.second];
    int bb = B[b.first][b.second];
    if (ba != bb) return ba > bb; // 신앙심 높은 순

    return a < b; // 행 작은순, 열 작은순
}

void spread_believe() {
    memset(defended, 0, sizeof(defended));
    for (int n = 1; n <= group_num; n++) {
        int r = heads[n].first;
        int c = heads[n].second;
        if (defended[r][c]) continue; // 방어 상태면 전파 안 함

        int want = B[r][c] - 1; // 간절함
        int dir = B[r][c] % 4; // 1로 바꾸기 전에 방향 계산
        B[r][c] = 1;
        int food = Fs[r][c];

        int x = r, y = c;

        while (want > 0) { // 한 방향 직선 이동
            x += dx[dir];
            y += dy[dir];
            if (!InRange(x, y)) break;
            if (Fs[x][y] == food) continue; // 같은 음식은 그냥 통과

            int target = B[x][y];
            defended[x][y] = true;
            if (want > target) { // 강한 전파
                Fs[x][y] = food;
                want -= (target + 1);
                B[x][y] += 1;
            }
            else { // 약한 전파
                Fs[x][y] |= food;
                B[x][y] += want;
                want = 0;
            }
        }
    }
}

void print_sum() {
    int order[7] = {7, 6, 5, 3, 1, 2, 4};
    long long sum[8] = {0};
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sum[Fs[i][j]] += B[i][j];
        }
    }
    for (int k = 0; k < 7; k++) cout << sum[order[k]] << " ";
    cout << "\n";
}

int main() {

    cin >> N >> T;
    Fs.assign(N, vector<int>(N, 0));
    string f;
    for (int i = 0; i < N; i++) {
        cin >> f;
        for (int j = 0; j < N; j++) {
            if (f[j] == 'T') Fs[i][j] = 4;
            else if (f[j] == 'C') Fs[i][j] = 2;
            else Fs[i][j] = 1;
        }
    }
    B.assign(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> B[i][j];
        }
    }

    for (int day = 0; day < T; day++) {
        // 아침 //
        raise_belive(); // 모두의 신앙심이 1 증가

        // 점심 //
        make_group(); // 그룹 형성 O
        elect_head(); // 그룹 내 대표자 선정
        give_belive_to_head(); // 그룹의 대표자에게 신앙심 전가

        // 저녁 //
        sort(heads.begin() + 1, heads.end(), cmp); // heads[0]은 빈 칸이라 제외
        spread_believe(); // 그룹의 대표자들이 신앙을 전파

        print_sum();
    }

    return 0;
}
