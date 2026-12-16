#include <iostream>
#include <fstream>
#include <locale.h>
#include <ctime>
using namespace std;

const int MAX_N = 100;

int n, m;
char names[MAX_N];

// ГЛОБАЛЬНЫЕ ДЛЯ ЗАДАНИЯ 1 (ОРГРАФ)
bool adj[MAX_N][MAX_N];
bool adjT[MAX_N][MAX_N];

// ГЛОБАЛЬНЫЕ ДЛЯ ЗАДАНИЯ 2 (НЕОРГРАФ)
bool adj2[MAX_N][MAX_N];
int timer, tin[MAX_N], low[MAX_N];
bool used2[MAX_N];
bool isArticulation[MAX_N];
bool isBridge[MAX_N][MAX_N];

// ===== ЧТЕНИЕ ОРГРАФА =====
void readDigraph(const char* filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cerr << "Нет файла " << filename << endl; return; }
    fin >> n >> m;
    for (int i = 0; i < n; i++) fin >> names[i];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            adj[i][j] = false;
            adjT[i][j] = false;
        }

    for (int i = 0; i < m; i++) {
        char u, v;
        fin >> u >> v;
        int iu = -1, iv = -1;
        for (int k = 0; k < n; k++) {
            if (names[k] == u) iu = k;
            if (names[k] == v) iv = k;
        }
        adj[iu][iv] = true;
        adjT[iv][iu] = true;
    }
    fin.close();
}

// ===== DFS ДЛЯ ПОРЯДКА ОБХОДА (ЗАДАНИЕ 1) =====
void dfsOrder(int start, bool visited[], int order[], int& orderLen) {
    int stack[MAX_N * MAX_N];
    bool pushed[MAX_N] = { false };
    int top = 0;
    stack[top++] = start;

    while (top > 0) {
        int v = stack[top - 1];
        if (!visited[v]) visited[v] = true;

        bool found = false;
        for (int u = 0; u < n; u++) {
            if (adj[v][u] && !visited[u]) {
                stack[top++] = u;
                found = true;
                break;
            }
        }
        if (!found) {
            if (!pushed[v]) { order[orderLen++] = v; pushed[v] = true; }
            top--;
        }
    }
}

// ===== DFS НА ТРАНСПОНИРОВАННОМ ГРАФЕ =====
void dfsReverse(int start, bool visited[], int comp[], int& compLen) {
    int stack[MAX_N];
    int top = 0;
    stack[top++] = start;
    visited[start] = true;

    while (top > 0) {
        int v = stack[--top];
        comp[compLen++] = v;
        for (int u = 0; u < n; u++) {
            if (adjT[v][u] && !visited[u]) {
                visited[u] = true;
                stack[top++] = u;
            }
        }
    }
}

// ===== РЕШЕНИЕ ЗАДАНИЯ 1 (КОМПОНЕНТЫ СИЛЬНОЙ СВЯЗНОСТИ) =====
void solveDigraph(const char* filename, ofstream& fout, bool printDetails) {
    readDigraph(filename);
    cout << "==================" << endl;
    cout << "Файл: " << filename << endl;
    cout << "Вершин: " << n << ", дуг: " << m << endl;
    fout << "==================" << endl;
    fout << "Файл: " << filename << endl;
    fout << "Вершин: " << n << ", дуг: " << m << endl;

    clock_t t0 = clock();

    bool visited[MAX_N] = { false };
    int order[MAX_N];
    int orderLen = 0;

    for (int i = 0; i < n; i++)
        if (!visited[i]) dfsOrder(i, visited, order, orderLen);

    for (int i = 0; i < n; i++) visited[i] = false;

    int components[MAX_N][MAX_N];
    int compSizes[MAX_N];
    int numComp = 0;

    for (int i = orderLen - 1; i >= 0; i--) {
        int v = order[i];
        if (!visited[v]) {
            compSizes[numComp] = 0;
            dfsReverse(v, visited, components[numComp], compSizes[numComp]);
            numComp++;
        }
    }

    double timeSec = (double)(clock() - t0) / CLOCKS_PER_SEC;

    cout << "Количество компонент сильной связности: " << numComp
        << " | Время: " << timeSec << " с" << endl;
    fout << "Количество компонент сильной связности: " << numComp
        << " | Время: " << timeSec << " с" << endl;

    if (printDetails) {
        for (int i = 0; i < numComp; i++) {
            for (int a = 0; a < compSizes[i] - 1; a++)
                for (int b = 0; b < compSizes[i] - a - 1; b++)
                    if (components[i][b] > components[i][b + 1]) {
                        int t = components[i][b];
                        components[i][b] = components[i][b + 1];
                        components[i][b + 1] = t;
                    }
            cout << "Компонента " << i + 1 << " (" << compSizes[i] << "): ";
            fout << "Компонента " << i + 1 << " (" << compSizes[i] << "): ";
            for (int j = 0; j < compSizes[i]; j++) {
                cout << names[components[i][j]] << " ";
                fout << names[components[i][j]] << " ";
            }
            cout << endl; fout << endl;
        }
        cout << endl; fout << endl;
    }
}

// ===== ЧТЕНИЕ НЕОРГРАФА (ЗАДАНИЕ 2) =====
void readGraph(const char* filename) {
    ifstream fin(filename);
    if (!fin.is_open()) { cerr << "Нет файла " << filename << endl; return; }

    fin >> n >> m;
    for (int i = 0; i < n; i++) fin >> names[i];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) adj2[i][j] = false;

    for (int i = 0; i < m; i++) {
        char u, v;
        fin >> u >> v;
        int iu = -1, iv = -1;
        for (int k = 0; k < n; k++) {
            if (names[k] == u) iu = k;
            if (names[k] == v) iv = k;
        }
        adj2[iu][iv] = true;
        adj2[iv][iu] = true;
    }
    fin.close();
}

// ===== АЛГОРИТМ ТАРЬЯНА (ТОЧКИ СОЧЛЕНЕНИЯ И МОСТЫ) =====
void dfsArticulation(int start) {
    int stackV[MAX_N * MAX_N];
    int stackParent[MAX_N * MAX_N];
    int stackChildIdx[MAX_N * MAX_N];
    int top = 0;

    stackV[top] = start;
    stackParent[top] = -1;
    stackChildIdx[top] = 0;
    top++;

    used2[start] = true;
    tin[start] = low[start] = timer++;
    int rootChildren = 0;

    while (top > 0) {
        int v = stackV[top - 1];
        int parent = stackParent[top - 1];

        bool found = false;
        for (int u = stackChildIdx[top - 1]; u < n; u++) {
            if (adj2[v][u]) {
                stackChildIdx[top - 1] = u + 1;
                if (u == parent) continue;

                if (used2[u]) {
                    if (tin[u] < low[v]) low[v] = tin[u];
                }
                else {
                    if (v == start) rootChildren++;
                    stackV[top] = u;
                    stackParent[top] = v;
                    stackChildIdx[top] = 0;
                    top++;
                    used2[u] = true;
                    tin[u] = low[u] = timer++;
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            top--;
            if (top > 0) {
                int p = stackV[top - 1];
                if (low[v] < low[p]) low[p] = low[v];
                if (low[v] > tin[p]) isBridge[p][v] = isBridge[v][p] = true;
                if (stackParent[top - 1] != -1 && low[v] >= tin[p])
                    isArticulation[p] = true;
            }
        }
    }
    if (rootChildren > 1) isArticulation[start] = true;
}

// ===== РЕШЕНИЕ ЗАДАНИЯ 2 =====
void solveGraph(const char* filename, ofstream& fout, bool printDetails) {
    readGraph(filename);

    cout << "==================" << endl;
    cout << "Файл: " << filename << endl;
    cout << "Вершин: " << n << ", рёбер: " << m << endl;
    fout << "==================" << endl;
    fout << "Файл: " << filename << endl;
    fout << "Вершин: " << n << ", рёбер: " << m << endl;

    clock_t t0 = clock();

    timer = 0;
    for (int i = 0; i < n; i++) {
        used2[i] = false;
        tin[i] = -1;
        low[i] = -1;
        isArticulation[i] = false;
        for (int j = 0; j < n; j++) isBridge[i][j] = false;
    }

    for (int i = 0; i < n; i++)
        if (!used2[i]) dfsArticulation(i);

    double timeSec = (double)(clock() - t0) / CLOCKS_PER_SEC;

    if (printDetails) {
        cout << "Точки сочленения: ";
        fout << "Точки сочленения: ";
        bool hasArt = false;
        for (int i = 0; i < n; i++)
            if (isArticulation[i]) {
                cout << names[i] << " ";
                fout << names[i] << " ";
                hasArt = true;
            }
        if (!hasArt) { cout << "нет"; fout << "нет"; }
        cout << endl; fout << endl;

        cout << "Мосты: ";
        fout << "Мосты: ";
        bool hasBridge = false;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (isBridge[i][j]) {
                    cout << names[i] << "-" << names[j] << " ";
                    fout << names[i] << "-" << names[j] << " ";
                    hasBridge = true;
                }
        if (!hasBridge) { cout << "нет"; fout << "нет"; }
        cout << endl << endl; fout << endl << endl;
    }

    cout << "Время выполнения: " << timeSec << " с" << endl;
    fout << "Время выполнения: " << timeSec << " с" << endl << endl;
}

// ===== СОЗДАНИЕ ТЕСТОВЫХ ФАЙЛОВ =====
void createTestFiles() {
    // Орграф (Задание 1)
    ofstream d0("dg1.txt");
    d0 << "8 11" << endl;
    d0 << "a b c d e f g h" << endl;
    d0 << "a d" << endl << "b a" << endl << "c b" << endl << "c e" << endl;
    d0 << "d c" << endl << "d f" << endl << "e h" << endl << "f e" << endl;
    d0 << "f h" << endl << "g e" << endl << "h g" << endl;
    d0.close();

    ofstream d1("dg_test1.txt");
    d1 << "1 0" << endl << "a" << endl;
    d1.close();

    ofstream d2("dg_test2.txt");
    d2 << "3 6" << endl << "a b c" << endl;
    d2 << "a b" << endl << "b a" << endl;
    d2 << "a c" << endl << "c a" << endl;
    d2 << "b c" << endl << "c b" << endl;
    d2.close();

    ofstream d3("dg_test3.txt");
    d3 << "4 3" << endl << "a b c d" << endl;
    d3 << "a b" << endl << "b c" << endl << "c d" << endl;
    d3.close();

    // Неорграф (Задание 2)
    ofstream u0("ug1.txt");
    u0 << "7 8" << endl;
    u0 << "a b c d e f g" << endl;
    u0 << "a b" << endl << "a d" << endl << "b d" << endl;
    u0 << "c d" << endl << "d e" << endl << "e f" << endl;
    u0 << "e g" << endl << "f g" << endl;
    u0.close();

    ofstream u1("ug_test1.txt");
    u1 << "1 0" << endl << "a" << endl;
    u1.close();

    ofstream u2("ug_test2.txt");
    u2 << "5 4" << endl << "a b c d e" << endl;
    u2 << "a b" << endl << "b c" << endl << "c d" << endl << "d e" << endl;
    u2.close();

    ofstream u3("ug_test3.txt");
    u3 << "4 6" << endl << "a b c d" << endl;
    u3 << "a b" << endl << "a c" << endl << "a d" << endl;
    u3 << "b c" << endl << "b d" << endl << "c d" << endl;
    u3.close();

    // Тест на нагрузку: 50 вершин, плотный орграф
    ofstream big1("dg_big1.txt");
    big1 << "50 200" << endl;
    for (int i = 0; i < 50; i++) big1 << (char)('a' + i) << " ";
    big1 << endl;
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 4; j++) {
            int v = (i * 7 + j * 13) % 50;
            if (v != i) big1 << (char)('a' + i) << " " << (char)('a' + v) << endl;
        }
    }
    big1.close();

    // Тест на нагрузку: 100 вершин, цепочка (много мостов)
    ofstream big2("ug_big2.txt");
    big2 << "100 99" << endl;
    for (int i = 0; i < 100; i++) big2 << (char)('a' + (i % 26)) << (char)('a' + ((i / 26) % 26)) << " ";
    big2 << endl;
    for (int i = 1; i < 100; i++) {
        big2 << (char)('a' + ((i - 1) % 26)) << (char)('a' + ((i - 1) / 26) % 26)
            << " "
            << (char)('a' + (i % 26)) << (char)('a' + (i / 26) % 26) << endl;
    }
    big2.close();

    cout << "Все тестовые файлы созданы." << endl << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");
    createTestFiles();

    ofstream fout("result.txt");
    if (!fout.is_open()) { cerr << "Не могу открыть result.txt" << endl; return 1; }

    cout << "==================" << endl;
    cout << "ЗАДАНИЕ 1: Компоненты сильной связности" << endl;
    cout << "==================" << endl;
    fout << "==================" << endl;
    fout << "ЗАДАНИЕ 1: Компоненты сильной связности" << endl;
    fout << "==================" << endl;

    solveDigraph("dg1.txt", fout, true);
    solveDigraph("dg_test1.txt", fout, true);
    solveDigraph("dg_test2.txt", fout, true);
    solveDigraph("dg_test3.txt", fout, true);
    solveDigraph("dg_big1.txt", fout, false); // тест на нагрузку

    cout << "==================" << endl;
    cout << "ЗАДАНИЕ 2: Компоненты двусвязности" << endl;
    cout << "==================" << endl;
    fout << "==================" << endl;
    fout << "ЗАДАНИЕ 2: Компоненты двусвязности" << endl;
    fout << "==================" << endl;

    solveGraph("ug1.txt", fout, true);
    solveGraph("ug_test1.txt", fout, true);
    solveGraph("ug_test2.txt", fout, true);
    solveGraph("ug_test3.txt", fout, true);
    solveGraph("ug_big2.txt", fout, false); // тест на нагрузку

    fout.close();
    cout << "\nРезультат в result.txt" << endl;
    return 0;
}
