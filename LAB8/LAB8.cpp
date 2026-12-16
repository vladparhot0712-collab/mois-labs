#include <iostream>
#include <fstream>
#include <locale.h>
#include <ctime>
using namespace std;

const int MAX = 150;

struct Point { int x, y; };

void printMaze(char maze[MAX][MAX], int n, int m, ofstream& out) {
    for (int i = 0; i < n; i++) {
        if (i < 10) { cout << "  " << i << " | "; out << "  " << i << " | "; }
        else { cout << " " << i << " | "; out << " " << i << " | "; }
        for (int j = 0; j < m; j++) {
            cout << maze[i][j];
            out << maze[i][j];
        }
        cout << " |\n";
        out << " |\n";
    }
    cout << "\n";
    out << "\n";
}

void findPath(char maze[MAX][MAX], int n, int m, Point start, Point finish, ofstream& out, const char* testName) {
    out << "========================================================\n";
    out << " ТЕСТ: " << testName << "\n";
    out << "========================================================\n\n";
    cout << "========================================================\n";
    cout << " ТЕСТ: " << testName << "\n";
    cout << "========================================================\n\n";

    out << "Исходный лабиринт:\n";
    cout << "Исходный лабиринт:\n";
    printMaze(maze, n, m, out);

    static Point q[MAX * MAX];
    int head = 0, tail = 0;
    static bool vis[MAX][MAX];
    static int px[MAX][MAX], py[MAX][MAX];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            vis[i][j] = false;
            px[i][j] = -1;
            py[i][j] = -1;
        }

    q[tail++] = start;
    vis[start.x][start.y] = true;

    int dx[] = { -1, 1, 0, 0 }, dy[] = { 0, 0, -1, 1 };
    bool found = false;
    clock_t t0 = clock();

    while (head < tail) {
        Point curr = q[head++];
        if (curr.x == finish.x && curr.y == finish.y) { found = true; break; }

        for (int i = 0; i < 4; i++) {
            int nx = curr.x + dx[i], ny = curr.y + dy[i];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && maze[nx][ny] != '#' && !vis[nx][ny]) {
                vis[nx][ny] = true;
                q[tail++] = { nx, ny };
                px[nx][ny] = curr.x;
                py[nx][ny] = curr.y;
            }
        }
    }

    double time_sec = (double)(clock() - t0) / CLOCKS_PER_SEC;

    if (!found) {
        cout << "  >>> ТУПИК! Путь не существует. <<<\n";
        out << "  >>> ТУПИК! Путь не существует. <<<\n";
    }
    else {
        int cx = finish.x, cy = finish.y, len = 0;
        while (cx != -1 && cy != -1) {
            if ((cx != start.x || cy != start.y) && (cx != finish.x || cy != finish.y)) {
                maze[cx][cy] = '+';
            }
            int tx = px[cx][cy], ty = py[cx][cy];
            cx = tx; cy = ty;
            len++;
        }

        cout << "  >>> УСПЕХ! Длина пути: " << len - 1 << " шагов <<<\n";
        out << "  >>> УСПЕХ! Длина пути: " << len - 1 << " шагов <<<\n";

        cout << "Результат (путь отмечен '+'):\n";
        out << "Результат (путь отмечен '+'):\n";
        printMaze(maze, n, m, out);
    }

    cout << "Время выполнения BFS: " << time_sec << " с\n\n";
    out << "Время выполнения BFS: " << time_sec << " с\n\n";
}

void generateTest(int testNum, char maze[MAX][MAX], int& n, int& m, Point& start, Point& finish) {
    n = 50; m = 50;
    start = { 0, 0 };
    finish = { 49, 49 };

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) maze[i][j] = '.';

    if (testNum == 1) {
        for (int i = 0; i < 50; i++) { maze[i][0] = '#'; maze[0][i] = '#'; }
    }
    else if (testNum == 2) {
        for (int i = 1; i < 49; i += 2) {
            for (int j = 1; j < 49; j++) maze[i][j] = '#';
            int gap = (i % 4 == 1) ? 49 : 1;
            maze[i][gap] = '.';
        }
    }
    else if (testNum == 3) {
        for (int i = 1; i < 50; i += 2) {
            for (int j = 0; j < 49; j++) {
                if (j % 2 == 0) maze[i][j] = '#';
            }
        }
    }
    else if (testNum == 4) {
        for (int i = 0; i < 50; i++)
            for (int j = 0; j < 50; j++)
                if (i == 0 || j == 49 || i == 49 || j == 0) maze[i][j] = '#';

        int top = 1, bottom = 48, left = 1, right = 48;
        while (top <= bottom && left <= right) {
            for (int j = left; j <= right; j++) maze[top][j] = '#';
            top += 2;
            for (int i = top - 2; i <= bottom; i++) maze[i][right] = '#';
            right -= 2;
            for (int j = left; j <= right + 2; j++) maze[bottom][j] = '#';
            bottom -= 2;
            for (int i = top; i <= bottom + 2; i++) maze[i][left] = '#';
            left += 2;
        }
        finish = { 25, 25 };
    }
    else if (testNum == 5) {
        for (int i = 0; i < 49; i++) maze[48][i] = '#';
        for (int i = 0; i < 49; i++) maze[i][48] = '#';
    }
    else if (testNum == 6) {
    }
    else if (testNum == 7) {
        for (int i = 10; i < 40; i++) maze[i][i] = '#';
    }
    else if (testNum == 8) {
        for (int i = 0; i < 50; i++)
            for (int j = 0; j < 50; j++)
                if (i != 25) maze[i][j] = '#';
    }

    maze[start.x][start.y] = 'S';
    if (maze[finish.x][finish.y] != '#') {
        maze[finish.x][finish.y] = 'F';
    }
}

// ===== ЗАМЕР ВРЕМЕНИ ОТ ПАРАМЕТРА N (С ПОВТОРАМИ) =====
void benchmark(ofstream& out) {
    int sizes[] = { 10, 25, 50, 75, 100, 125, 150 };
    int count = 7;
    const int REPEAT = 2000;

    out << "========================================================\n";
    out << " ТАБЛИЦА ЗАВИСИМОСТИ ВРЕМЕНИ ОТ РАЗМЕРА ПОЛЯ N\n";
    out << " (усреднено по " << REPEAT << " повторам)\n";
    out << "========================================================\n";
    out << "  N  | Клеток | Время (мкс) | Длина пути\n";
    out << "--------------------------------------------\n";
    cout << "  N  | Клеток | Время (мкс) | Длина пути\n";
    cout << "--------------------------------------------\n";

    ofstream csv("benchmark.csv");
    csv << "N;Time\n";

    for (int s = 0; s < count; s++) {
        int N = sizes[s];
        static char maze[MAX][MAX];

        double totalTime = 0;
        int pathLen = -1;

        for (int r = 0; r < REPEAT; r++) {
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++) maze[i][j] = '.';

            for (int i = 0; i < N; i++) {
                int j = N / 2;
                if (i != N - 1) maze[i][j] = '#';
            }

            Point start = { 0, 0 };
            Point finish = { N - 1, N - 1 };
            maze[start.x][start.y] = 'S';
            maze[finish.x][finish.y] = 'F';

            static Point q[MAX * MAX];
            int head = 0, tail = 0;
            static bool vis[MAX][MAX];
            static int px[MAX][MAX], py[MAX][MAX];

            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++) {
                    vis[i][j] = false;
                    px[i][j] = -1;
                    py[i][j] = -1;
                }

            q[tail++] = start;
            vis[start.x][start.y] = true;

            int dx[] = { -1, 1, 0, 0 }, dy[] = { 0, 0, -1, 1 };
            bool found = false;

            clock_t t0 = clock();
            while (head < tail) {
                Point curr = q[head++];
                if (curr.x == finish.x && curr.y == finish.y) { found = true; break; }
                for (int i = 0; i < 4; i++) {
                    int nx = curr.x + dx[i], ny = curr.y + dy[i];
                    if (nx >= 0 && nx < N && ny >= 0 && ny < N && maze[nx][ny] != '#' && !vis[nx][ny]) {
                        vis[nx][ny] = true;
                        q[tail++] = { nx, ny };
                        px[nx][ny] = curr.x;
                        py[nx][ny] = curr.y;
                    }
                }
            }
            totalTime += (double)(clock() - t0) / CLOCKS_PER_SEC;

            if (r == 0 && found) {
                int cx = finish.x, cy = finish.y, len = 0;
                while (cx != -1 && cy != -1) {
                    int tx = px[cx][cy], ty = py[cx][cy];
                    cx = tx; cy = ty;
                    len++;
                }
                pathLen = len - 1;
            }
        }

        double time_sec = totalTime / REPEAT;
        long long time_mcs = (long long)(time_sec * 1000000);

        cout << " " << N << " | " << N * N << " | " << time_mcs << " | " << pathLen << "\n";
        out << " " << N << " | " << N * N << " | " << time_mcs << " | " << pathLen << "\n";
        csv << N << ";" << time_mcs << "\n";
    }

    csv.close();
    cout << "\nДанные для графика сохранены в benchmark.csv (время в микросекундах)\n";
    out << "\nДанные для графика сохранены в benchmark.csv (время в микросекундах)\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    char maze[MAX][MAX];
    int n, m;
    Point start, finish;

    ofstream out("result.txt");
    if (!out.is_open()) { cerr << "Ошибка!" << endl; return 1; }

    const char* testNames[] = {
        "Тест 1: Открытое поле (прямой путь)",
        "Тест 2: Змейка (длинный извилистый путь)",
        "Тест 3: Гребенка (лабиринт с частыми препятствиями)",
        "Тест 4: Спираль (путь в центр)",
        "Тест 5: КРИТИЧЕСКИЙ (Финиш заблокирован наглухо)",
        "Тест 6: Пустое поле (нет препятствий)",
        "Тест 7: Диагональная стена",
        "Тест 8: Коридор (ширина 1)"
    };

    for (int i = 1; i <= 8; i++) {
        generateTest(i, maze, n, m, start, finish);
        findPath(maze, n, m, start, finish, out, testNames[i - 1]);
    }

    benchmark(out);

    out.close();
    cout << "Все тесты успешно выполнены! Смотри result.txt\n";
    return 0;
}
