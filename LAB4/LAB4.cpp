#include <iostream>
#include <fstream>
#include <locale.h>
using namespace std;

const int MAX_N = 20;      // С запасом для 15 вершин
const int MAX_E = 150;     // С запасом для 105 рёбер
const int INF = 1000000;

int n, m;
int edgesU[MAX_E], edgesV[MAX_E], edgesW[MAX_E];
char names[MAX_N];
int parent[MAX_N], rankArr[MAX_N];

// --- Вспомогательные функции ---
void initGraph(int vertices) {
    n = vertices; m = 0;
    for (int i = 0; i < n; i++) names[i] = 'a' + i;
}

void addEdge(int u, int v, int w) {
    edgesU[m] = u; edgesV[m] = v; edgesW[m] = w; m++;
}

// --- DSU для Крускала ---
int dsuFind(int x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
}

bool dsuUnite(int a, int b) {
    a = dsuFind(a); b = dsuFind(b);
    if (a == b) return false;
    if (rankArr[a] < rankArr[b]) { int t = a; a = b; b = t; }
    parent[b] = a;
    if (rankArr[a] == rankArr[b]) rankArr[a]++;
    return true;
}

// --- Сортировка пузырьком ---
void sortEdges(int order[MAX_E]) {
    for (int i = 0; i < m; i++) order[i] = i;
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - i - 1; j++)
            if (edgesW[order[j]] > edgesW[order[j + 1]]) {
                int t = order[j]; order[j] = order[j + 1]; order[j + 1] = t;
            }
}

// --- Алгоритм Крускала ---
int kruskal(ofstream& out) {
    int order[MAX_E];
    sortEdges(order);
    for (int i = 0; i < n; i++) { parent[i] = i; rankArr[i] = 0; }

    int totalWeight = 0, mstSize = 0;
    out << "  Крускал: ";
    for (int i = 0; i < m; i++) {
        int idx = order[i];
        if (dsuUnite(edgesU[idx], edgesV[idx])) {
            out << "(" << names[edgesU[idx]] << "-" << names[edgesV[idx]] << ":" << edgesW[idx] << ") ";
            totalWeight += edgesW[idx];
            mstSize++;
            if (mstSize == n - 1) break;
        }
    }
    out << "\n  Вес: " << totalWeight << "\n";
    return totalWeight;
}

// --- Алгоритм Прима ---
int prim(ofstream& out) {
    bool inMST[MAX_N] = { false };
    int key[MAX_N], parentEdge[MAX_N];
    for (int i = 0; i < n; i++) { key[i] = INF; parentEdge[i] = -1; }
    key[0] = 0;
    int totalWeight = 0, mstSize = 0;

    out << "  Прим:    ";
    for (int step = 0; step < n; step++) {
        int u = -1, minK = INF;
        for (int i = 0; i < n; i++) if (!inMST[i] && key[i] < minK) { minK = key[i]; u = i; }
        if (u == -1) break;
        inMST[u] = true;

        if (parentEdge[u] != -1) {
            out << "(" << names[parentEdge[u]] << "-" << names[u] << ":" << key[u] << ") ";
            totalWeight += key[u];
            mstSize++;
        }
        for (int i = 0; i < m; i++) {
            int a = edgesU[i], b = edgesV[i], w = edgesW[i];
            int v = (a == u) ? b : ((b == u) ? a : -1);
            if (v != -1 && !inMST[v] && w < key[v]) { key[v] = w; parentEdge[v] = u; }
        }
    }
    out << "\n  Вес: " << totalWeight << "\n";
    return totalWeight;
}

// --- Запуск одного теста ---
void runTest(int testNum, ofstream& out) {
    out << "\n========================================\n";
    out << " ТЕСТ " << testNum << "\n";
    out << "========================================\n";

    if (testNum == 1) {
        // Тест 1: Базовый (Вариант 6)
        initGraph(7);
        addEdge(0, 1, 5); addEdge(0, 2, 4); addEdge(0, 3, 6); addEdge(1, 3, 3);
        addEdge(2, 3, 3); addEdge(2, 5, 5); addEdge(2, 6, 9); addEdge(3, 4, 5);
        addEdge(3, 5, 4); addEdge(4, 6, 3); addEdge(5, 6, 6);
    }
    else if (testNum == 2) {
        // Тест 2: Минимум
        initGraph(2);
        addEdge(0, 1, 10);
    }
    else if (testNum == 3) {
        // ТЕСТ 3: Цепочка из 15 вершин 
        initGraph(15);
        for (int i = 0; i < 14; i++) addEdge(i, i + 1, 1);
    }
    else if (testNum == 4) {
        // ТЕСТ 4: Звезда из 15 вершин 
        initGraph(15);
        for (int i = 1; i < 15; i++) addEdge(0, i, 2);
    }
    else if (testNum == 5) {
        // ТЕСТ 5: граф из 15 вершин (105 рёбер!)
        initGraph(15);
        for (int i = 0; i < 15; i++)
            for (int j = i + 1; j < 15; j++)
                addEdge(i, j, (i + j) % 10 + 1); // Случайные веса от 1 до 10
    }

    out << "  Вершин: " << n << ", Рёбер: " << m << "\n";

    int w1 = kruskal(out);
    int w2 = prim(out);

    if (w1 != w2) out << "  >>> ВНИМАНИЕ: Веса не совпали! <<<\n";
    else out << "  Итог: Веса совпадают.\n";
}

// --- Главная функция ---
int main() {
    setlocale(LC_ALL, "Russian");
    ofstream out("result.txt");

    for (int i = 1; i <= 5; i++) {
        runTest(i, out);
    }

    out.close();
    cout << "Готово! Все 5 тестов записаны в result.txt" << endl;
    return 0;
}
