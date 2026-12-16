#include <iostream>
#include <fstream>
#include <locale.h>
#include <iomanip>
#include <string>
using namespace std;

const int MAX_N = 110;
const long long INF = 1e18;

int n, m;
long long matrix[MAX_N][MAX_N];

// ===== ЧТЕНИЕ ГРАФА =====
void readGraph(const char* filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cerr << "Нет файла " << filename << endl; return; }
    fin >> n >> m;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            matrix[i][j] = (i == j) ? 0 : INF;

    for (int k = 0; k < m; k++) {
        int u, v, w;
        fin >> u >> v >> w;
        u--; v--;
        if (w < matrix[u][v]) {
            matrix[u][v] = w;
            matrix[v][u] = w;
        }
    }
    fin.close();
}

// ===== ДЕЙКСТРА =====
void dijkstra(ofstream& out) {
    long long dist[MAX_N];
    bool visited[MAX_N];
    int prev[MAX_N];

    for (int i = 0; i < n; i++) {
        dist[i] = INF; visited[i] = false; prev[i] = -1;
    }
    dist[0] = 0;

    for (int step = 0; step < n; step++) {
        int u = -1; long long minD = INF;
        for (int i = 0; i < n; i++)
            if (!visited[i] && dist[i] < minD) { minD = dist[i]; u = i; }
        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < n; v++)
            if (!visited[v] && matrix[u][v] != INF && dist[u] + matrix[u][v] < dist[v]) {
                dist[v] = dist[u] + matrix[u][v];
                prev[v] = u;
            }
    }

    out << "  Дейкстра (расстояния и пути от x1):\n";
    out << "  " << string(50, '-') << "\n";

    for (int i = 0; i < n; i++) {
        out << "  " << setw(5) << left << ("x" + to_string(i + 1)) << " | ";
        if (dist[i] == INF) {
            out << "недостижимо\n";
        }
        else {
            out << setw(6) << dist[i] << " | ";

            int path[MAX_N], len = 0, cur = i;
            while (cur != -1) { path[len++] = cur; cur = prev[cur]; }

            for (int j = len - 1; j >= 0; j--) {
                out << "x" << path[j] + 1;
                if (j > 0) out << "->";
            }
            out << "\n";
        }
    }
}

// ===== ФЛОЙД =====
void floyd(ofstream& out) {
    long long dist[MAX_N][MAX_N];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            dist[i][j] = matrix[i][j];

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    out << "\n  Флойд-Уоршелл (полная матрица):\n";
    out << "  " << string(50, '-') << "\n";

    out << "      ";
    for (int j = 0; j < n; j++) {
        out << setw(4) << j + 1;
    }
    out << "\n";

    for (int i = 0; i < n; i++) {
        out << "  " << setw(4) << i + 1;
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF) out << setw(4) << "INF";
            else out << setw(4) << dist[i][j];
        }
        out << "\n";
    }
}

// ===== ГЕНЕРАЦИЯ ТЕСТОВ =====
void createTestFiles() {
    ofstream("t01_var6.txt") << "7 11\n1 2 5\n1 3 4\n2 4 3\n2 5 6\n2 6 6\n2 7 8\n2 5 5\n3 6 7\n4 6 4\n5 6 4\n6 7 3\n";
    ofstream("t02.txt") << "2 1\n1 2 5\n";
    ofstream("t03.txt") << "3 1\n1 2 10\n";
    ofstream("t04.txt") << "3 3\n1 2 100\n1 3 10\n2 3 10\n";
    ofstream("t05.txt") << "2 2\n1 2 50\n1 2 10\n";
    ofstream("t06.txt") << "3 4\n1 1 5\n1 2 10\n2 3 10\n1 3 50\n";
    ofstream("t07.txt") << "4 4\n1 2 0\n2 3 0\n3 4 0\n1 4 10\n";
    ofstream("t08.txt") << "4 4\n1 2 1000000\n2 3 1000000\n3 4 1000000\n1 4 2000000\n";
    ofstream("t09.txt") << "5 4\n1 2 3\n1 3 4\n1 4 5\n1 5 6\n";
    ofstream("t10.txt") << "5 4\n1 2 1\n2 3 1\n3 4 1\n4 5 1\n";
    ofstream("t11.txt") << "4 4\n1 2 10\n1 3 10\n2 4 10\n3 4 10\n";

    ofstream f12("t12_full20.txt");
    int n12 = 20;
    f12 << n12 << " " << (n12 * (n12 - 1) / 2) << "\n";
    for (int i = 1; i <= n12; i++)
        for (int j = i + 1; j <= n12; j++)
            f12 << i << " " << j << " " << (i + j) % 10 + 1 << "\n";
    f12.close();

    ofstream f13("t13_full30.txt");
    int n13 = 30;
    f13 << n13 << " " << (n13 * (n13 - 1) / 2) << "\n";
    for (int i = 1; i <= n13; i++)
        for (int j = i + 1; j <= n13; j++)
            f13 << i << " " << j << " " << (i * j) % 20 + 1 << "\n";
    f13.close();

    ofstream f14("t14_chain30.txt");
    int n14 = 30;
    f14 << n14 << " " << (n14 - 1) << "\n";
    for (int i = 1; i < n14; i++)
        f14 << i << " " << i + 1 << " 10\n";
    f14.close();

    ofstream f15("t15_full100.txt");
    int n15 = 100;
    f15 << n15 << " " << (n15 * (n15 - 1) / 2) << "\n";
    for (int i = 1; i <= n15; i++)
        for (int j = i + 1; j <= n15; j++)
            f15 << i << " " << j << " " << (i * j) % 50 + 1 << "\n";
    f15.close();
}

// ===== ГЛАВНАЯ ФУНКЦИЯ =====
int main() {
    setlocale(LC_ALL, "Russian");
    createTestFiles();

    ofstream out("result.txt");
    if (!out.is_open()) { cerr << "Не могу открыть result.txt" << endl; return 1; }

    const char* files[15] = {
        "t01_var6.txt", "t02.txt", "t03.txt", "t04.txt", "t05.txt",
        "t06.txt", "t07.txt", "t08.txt", "t09.txt", "t10.txt",
        "t11.txt", "t12_full20.txt", "t13_full30.txt", "t14_chain30.txt", "t15_full100.txt"
    };

    const char* names[15] = {
        "Основной", "Второй",
        "Третий", "Четвёртый",
        "Пятый", "Шестой",
        "Седьмой", "Восьмой",
        "Девятый", "Десятый",
        "Одинадцатый", "Стресс: 20 вершин",
        "Стресс: 30 вершин", "Стресс: Цепочка 30 вершин",
        "СУПЕР-СТРЕСС: 100 вершин"
    };

    for (int i = 0; i < 15; i++) {
        readGraph(files[i]);

        out << "========================================================\n";
        out << " ТЕСТ " << i + 1 << ": " << names[i] << "\n";
        out << " Вершин: " << n << " | Рёбер: " << m << "\n";
        out << "========================================================\n";

        dijkstra(out);
        floyd(out);
        out << "\n\n";
    }

    out.close();
    cout << "Все результаты в файле result.txt" << endl;
    return 0;
}
