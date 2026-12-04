#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int N, M, K;
int sea[21][21]; // 산호초만
int occ[21][21]; // 0: 빈칸, 1: 살아있는 거북, 2: 화석
int heat_map[21][21];
int dist_map[21][21]; // 안식처까지 거리

struct Turtle { int r, c; int state; int arrive; }; // state 0:살이있음 1:도착 2:화석
struct Volcano { int r, c, p, press; bool erupted; };
vector<Turtle> turtle;
vector<Volcano> volcano;

int dx[4] = {0, 1, 0, -1};
int dy[4] = {1, 0, -1, 0};

bool InRange(int x, int y) {
    return 0 <= x && x < N && 0 <= y && y < N;
}

void mark_turtles_volcanos() {
    for (auto& t : turtle) {
        sea[t.r][t.c] = 2;
    }
    for (auto& v : volcano) {
        sea[v.r][v.c] = 3;
    }
}

void bfs_from_home() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            dist_map[i][j] = -1;
        }
    }

    queue<pair<int, int>> q;
    q.push({N - 1, N - 1});
    dist_map[N - 1][N - 1] = 0;

    while (!q.empty()) {
        int x = q.front().first;
        int y = q.front().second;
        q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            if (!InRange(nx, ny)) continue;
            if (dist_map[nx][ny] != -1) continue;
            if (sea[nx][ny] == 1 || occ[nx][ny]) continue;
            dist_map[nx][ny] = dist_map[x][y] + 1;
            q.push({nx, ny});
        }
    }
}

void move_turtle(int num, int turn) {
    Turtle& t = turtle[num];
    if (t.state != 0) return; // 도착했거나 화석이면 건너뜀

    occ[t.r][t.c] = 0; // 자기 자리 비워두고 탐색
    bfs_from_home();

    int best = -1, br = t.r, bc = t.c;
    for (int dir = 0; dir < 4; dir++) {
        int nx = t.r + dx[dir];
        int ny = t.c + dy[dir];
        if (!InRange(nx, ny)) continue;
        if (dist_map[nx][ny] == -1) continue;
        if (best == -1 || dist_map[nx][ny] < best) {
            best = dist_map[nx][ny];
            br = nx; bc = ny;
        }
    }
    t.r = br; t.c = bc; // 거북이 좌표 갱신 (경로 없으면 제자리)

    if (t.r == N - 1 && t.c == N - 1) { // 안식처 도착 -> 지도에서 빼고 도착 턴 기록
        t.state = 1; // 원래는 break 뒤에 있어서 실행이 안됐음
        t.arrive = turn;
        return;
    }
    occ[t.r][t.c] = 1;
}

void volcano_raise_press() {
    for (auto& v : volcano) {
        v.press += 10;
    }
}

void spread_heat(const Volcano& v) {
    heat_map[v.r][v.c] += v.p;
    for (int dir = 0; dir < 4; dir++) {
        int x = v.r, y = v.c, h = v.p;
        while (true) {
            x += dx[dir]; y += dy[dir]; h /= 2;
            if (!InRange(x, y) || sea[x][y] == 1 || h == 0) break;
            heat_map[x][y] += h;
        }
    }
}

void volcano_eruption() {
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto& v : volcano) {
            if (v.erupted) continue;
            if (v.press + heat_map[v.r][v.c] >= v.p) {
                v.erupted = true;
                spread_heat(v);
                changed = true;
            }
        }
    }

    for (auto& t : turtle) {
        if (t.state != 0) continue;
        if (heat_map[t.r][t.c] >= 20) {
            t.state = 2;
            occ[t.r][t.c] = 2;
        }
    }
}

void reset() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            heat_map[i][j] = 0;
        }
    }
    for (auto& v : volcano) {
        if (v.erupted) v.press = 0; // 분출한 화산 입력 초기화
        v.erupted = false;
    }
}

int main() {

    cin >> N >> M >> K;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> sea[i][j];
        }
    }
    turtle.assign(M, {});
    for (auto& t : turtle) {
        cin >> t.r >> t.c;
        t.state = 0; t.arrive = -1; // 도착 못 하면 -1 출력
        occ[t.r][t.c] = 1;
    }
    volcano.assign(K, {});
    for (auto& v : volcano) {
        cin >> v.r >> v.c >> v.p;
        v.press = 0; v.erupted = false;
    }

    // ------------- 입력 --------------- //

    for (int turn = 1; turn <= 100; turn++) {
        // 1. 이동 //
        for (int i = 0; i < M; i++) {
            move_turtle(i, turn);
        }
        // 2. 압력 증가 //
        volcano_raise_press();

        // 3. 분출,연쇄,화석화 //
        volcano_eruption();

        // 4. 초기화 //
        reset();

        bool alive = false;
        for (auto& t : turtle) {
            if (t.state == 0) {
                alive = true;
            }
        }
        if (!alive) break;
    }

    for (auto& t : turtle) cout << t.arrive << "\n";
    return 0;
}
