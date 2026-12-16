#include <iostream>
#include <fstream>
#include <locale.h>
#include <ctime>
using namespace std;

const int MAX_N = 30;

int n1, n2;
char names1[MAX_N], names2[MAX_N];
int adj1[MAX_N][MAX_N], adj2[MAX_N][MAX_N];

// ===== ЧТЕНИЕ ГРАФА ИЗ ФАЙЛА =====
void readGraph(const char* filename, int& n, char names[MAX_N], int adj[MAX_N][MAX_N]) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Не могу открыть " << filename << endl;
        return;
    }
    fin >> n;
    for (int i = 0; i < n; i++) fin >> names[i];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fin >> adj[i][j];
    fin.close();
}

// ===== ПРОВЕРКА ЭЙЛЕРОВА ЦИКЛА =====
bool hasEulerCycle(int n, int adj[MAX_N][MAX_N]) {
    for (int i = 0; i < n; i++) {
        int deg = 0;
        for (int j = 0; j < n; j++) deg += adj[i][j];
        if (deg % 2 != 0) return false;
    }

    bool visited[MAX_N] = { false };
    int stack[MAX_N], top = 0;
    visited[0] = true;
    stack[top++] = 0;

    while (top > 0) {
        int v = stack[--top];
        for (int u = 0; u < n; u++) {
            if (adj[v][u] && !visited[u]) {
                visited[u] = true;
                stack[top++] = u;
            }
        }
    }
    for (int i = 0; i < n; i++)
        if (!visited[i]) return false;
    return true;
}

// ===== ПОИСК ЭЙЛЕРОВА ЦИКЛА =====
void findEulerCycle(int n, char names[MAX_N], int adj[MAX_N][MAX_N]) {
    int temp[MAX_N][MAX_N];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            temp[i][j] = adj[i][j];

    int cycle[MAX_N * MAX_N], cycleLen = 0;
    int stack[MAX_N * MAX_N], top = 0;
    stack[top++] = 0;

    while (top > 0) {
        int v = stack[top - 1];
        bool found = false;

        for (int u = 0; u < n; u++) {
            if (temp[v][u]) {
                temp[v][u] = 0;
                temp[u][v] = 0;
                stack[top++] = u;
                found = true;
                break;
            }
        }

        if (!found) {
            cycle[cycleLen++] = v;
            top--;
        }
    }

    cout << "Эйлеров цикл: ";
    for (int i = cycleLen - 1; i >= 0; i--) {
        cout << names[cycle[i]];
        if (i > 0) cout << " -> ";
    }
    cout << endl;
}

// ===== ПРОВЕРКА УСЛОВИЯ ДИРАКА =====
bool checkDirac(int n, int adj[MAX_N][MAX_N]) {
    if (n < 3) return false;
    for (int i = 0; i < n; i++) {
        int deg = 0;
        for (int j = 0; j < n; j++) deg += adj[i][j];
        if (deg < n / 2.0) return false;
    }
    return true;
}

// ===== ПОИСК ГАМИЛЬТОНОВА ЦИКЛА =====
void findHamiltonCycle(int n, char names[MAX_N], int adj[MAX_N][MAX_N]) {
    cout << "Проверка условия Дирака: ";
    if (checkDirac(n, adj))
        cout << "выполняется - граф гамильтонов" << endl;
    else
        cout << "не выполняется" << endl;

    int path[MAX_N];
    bool used[MAX_N];
    for (int i = 0; i < n; i++) {
        path[i] = -1;
        used[i] = false;
    }

    path[0] = 0;
    used[0] = true;
    int pos = 1;

    long long steps = 0;
    const long long LIMIT = 1000000;

    while (pos > 0) {
        steps++;
        if (steps > LIMIT) {
            cout << "Гамильтонов цикл не существует (превышен лимит шагов)." << endl;
            return;
        }

        if (pos == n) {
            if (adj[path[pos - 1]][path[0]]) {
                cout << "Гамильтонов цикл: ";
                for (int i = 0; i < n; i++) {
                    cout << names[path[i]] << " -> ";
                }
                cout << names[path[0]] << endl;
                return;
            }
            used[path[pos - 1]] = false;
            path[pos - 1] = -1;
            pos--;
            continue;
        }

        int prev = path[pos - 1];
        int start = (path[pos] == -1) ? 0 : path[pos] + 1;
        bool found = false;

        for (int v = start; v < n; v++) {
            if (!used[v] && adj[prev][v]) {
                path[pos] = v;
                used[v] = true;
                pos++;
                found = true;
                break;
            }
        }

        if (!found) {
            used[path[pos - 1]] = false;
            path[pos - 1] = -1;
            pos--;
        }
    }
    cout << "Гамильтонов цикл не существует." << endl;
}

// ===== СОЗДАНИЕ ТЕСТОВЫХ ФАЙЛОВ =====
void createTestFiles() {
    // G1 (вариант 6) - эйлеров цикл
    ofstream g1("g1.txt");
    g1 << "5" << endl;
    g1 << "a b c d e" << endl;
    g1 << "0 0 1 1 0" << endl;
    g1 << "0 0 1 1 0" << endl;
    g1 << "1 1 0 1 1" << endl;
    g1 << "1 1 1 0 1" << endl;
    g1 << "0 0 1 1 0" << endl;
    g1.close();

    // G2 (вариант 6) - гамильтонов цикл
    ofstream g2("g2.txt");
    g2 << "7" << endl;
    g2 << "a b c d e f g" << endl;
    g2 << "0 1 1 0 1 0 0" << endl;
    g2 << "1 0 0 1 1 0 0" << endl;
    g2 << "1 0 0 0 1 1 0" << endl;
    g2 << "0 1 0 0 0 0 0" << endl;
    g2 << "1 1 1 0 0 1 0" << endl;
    g2 << "0 0 1 0 1 0 1" << endl;
    g2 << "0 0 0 0 0 1 0" << endl;
    g2.close();

    // Тест 3: Полный граф K5 (гамильтонов и эйлеров, т.к. степень 4)
    ofstream g3("g3.txt");
    g3 << "5" << endl;
    g3 << "a b c d e" << endl;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            g3 << (i == j ? 0 : 1) << " ";
        }
        g3 << endl;
    }
    g3.close();

    // Тест 4: Цикл из 10 вершин (эйлеров и гамильтонов)
    ofstream g4("g4.txt");
    g4 << "10" << endl;
    g4 << "a b c d e f g h i j" << endl;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            int val = 0;
            if (j == (i + 1) % 10 || j == (i + 9) % 10) val = 1;
            g4 << val << " ";
        }
        g4 << endl;
    }
    g4.close();

    // Тест 5: Граф без гамильтонова цикла (две клики по 5, соединенные мостом)
    ofstream g5("g5.txt");
    g5 << "10" << endl;
    g5 << "a b c d e f g h i j" << endl;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            int val = 0;
            if (i < 5 && j < 5 && i != j) val = 1;
            if (i >= 5 && j >= 5 && i != j) val = 1;
            if ((i == 4 && j == 5) || (i == 5 && j == 4)) val = 1;
            g5 << val << " ";
        }
        g5 << endl;
    }
    g5.close();

    cout << "Тестовые файлы созданы (g1..g5)." << endl << endl;
}

// ===== ГЛАВНАЯ ФУНКЦИЯ =====
int main() {
    setlocale(LC_ALL, "Russian");
    createTestFiles();

    ofstream out("result.txt");
    if (!out.is_open()) { cerr << "Ошибка result.txt" << endl; return 1; }

    // G1
    cout << "=== ГРАФ G1 (вариант 6) ===" << endl;
    out << "=== ГРАФ G1 (вариант 6) ===" << endl;
    readGraph("g1.txt", n1, names1, adj1);
    clock_t t0 = clock();
    if (hasEulerCycle(n1, adj1)) {
        cout << "Эйлеров цикл существует." << endl;
        out << "Эйлеров цикл существует." << endl;
        findEulerCycle(n1, names1, adj1);
    }
    else {
        cout << "Эйлеров цикл не существует." << endl;
        out << "Эйлеров цикл не существует." << endl;
    }
    out << "Время: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;

    // G2
    cout << "=== ГРАФ G2 (вариант 6) ===" << endl;
    out << "=== ГРАФ G2 (вариант 6) ===" << endl;
    readGraph("g2.txt", n2, names2, adj2);
    t0 = clock();
    findHamiltonCycle(n2, names2, adj2);
    out << "Время: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;

    // G3, G4, G5
    const char* files[] = { "g3.txt", "g4.txt", "g5.txt" };
    const char* desc[] = { "Полный граф K5", "Цикл из 10 вершин", "Две клики по 5 с мостом" };

    for (int k = 0; k < 3; k++) {
        int n;
        char names[MAX_N];
        int adj[MAX_N][MAX_N];
        readGraph(files[k], n, names, adj);

        cout << "=== " << desc[k] << " (" << files[k] << ") ===" << endl;
        out << "=== " << desc[k] << " (" << files[k] << ") ===" << endl;

        t0 = clock();
        if (hasEulerCycle(n, adj)) {
            cout << "Эйлеров цикл существует." << endl;
            out << "Эйлеров цикл существует." << endl;
        }
        else {
            cout << "Эйлеров цикл не существует." << endl;
            out << "Эйлеров цикл не существует." << endl;
        }
        cout << "Время Эйлера: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl;
        out << "Время Эйлера: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl;

        t0 = clock();
        findHamiltonCycle(n, names, adj);
        cout << "Время Гамильтона: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl;
        out << "Время Гамильтона: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;
    }

    out.close();
    cout << "\nГотово! Результаты в result.txt" << endl;
    return 0;
}
