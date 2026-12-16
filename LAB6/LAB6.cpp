#include <iostream>
#include <fstream>
#include <locale.h>
#include <cstring>
#include <ctime>
using namespace std;

const int MAX_N = 200;
const int MAX_E = 200;

struct Tree {
    int n;
    char names[MAX_N];
    int left[MAX_N], right[MAX_N], parent[MAX_N];
    int root;
};

struct Edge {
    char u, v;
};

int findVertex(Tree& t, char name) {
    for (int i = 0; i < t.n; i++)
        if (t.names[i] == name) return i;
    return -1;
}

int addVertex(Tree& t, char name) {
    int idx = findVertex(t, name);
    if (idx != -1) return idx;
    idx = t.n;
    t.names[idx] = name;
    t.left[idx] = t.right[idx] = t.parent[idx] = -1;
    t.n++;
    return idx;
}

void readTree(const char* file, Tree& t, Edge edges[], int& edgeCount) {
    ifstream fin(file);
    if (!fin.is_open()) { cerr << "Нет файла " << file << endl; return; }
    t.n = 0; t.root = -1;
    edgeCount = 0;
    char p, c;
    while (fin >> p >> c) {
        int ip = addVertex(t, p);
        int ic = addVertex(t, c);
        if (t.left[ip] == -1) t.left[ip] = ic;
        else t.right[ip] = ic;
        t.parent[ic] = ip;
        edges[edgeCount].u = p;
        edges[edgeCount].v = c;
        edgeCount++;
    }
    for (int i = 0; i < t.n; i++)
        if (t.parent[i] == -1) { t.root = i; break; }
    fin.close();
}

void pre(Tree& t, int v, char r[], int& len) {
    int st[MAX_N], top = 0;
    st[top++] = v;
    while (top > 0) {
        int u = st[--top];
        if (u < 0 || u >= t.n) continue;
        r[len++] = t.names[u];
        if (t.right[u] != -1) st[top++] = t.right[u];
        if (t.left[u] != -1) st[top++] = t.left[u];
    }
}

void ino(Tree& t, int v, char r[], int& len) {
    int st[MAX_N], top = 0, cur = v;
    while (top > 0 || cur != -1) {
        while (cur != -1) {
            if (cur < 0 || cur >= t.n) break;
            st[top++] = cur;
            cur = t.left[cur];
        }
        if (top == 0) break;
        cur = st[--top];
        r[len++] = t.names[cur];
        cur = t.right[cur];
    }
}

void post(Tree& t, int v, char r[], int& len) {
    int s1[MAX_N], s2[MAX_N], t1 = 0, t2 = 0;
    s1[t1++] = v;
    while (t1 > 0) {
        int u = s1[--t1];
        if (u < 0 || u >= t.n) continue;
        s2[t2++] = u;
        if (t.left[u] != -1) s1[t1++] = t.left[u];
        if (t.right[u] != -1) s1[t1++] = t.right[u];
    }
    while (t2 > 0) r[len++] = t.names[s2[--t2]];
}

int height(Tree& t, int v) {
    if (v == -1) return 0;
    int st[MAX_N], dep[MAX_N], top = 0, maxD = 0;
    st[top] = v; dep[top] = 1; top++;
    while (top > 0) {
        int u = st[--top];
        int d = dep[top];
        if (u < 0 || u >= t.n) continue;
        if (d > maxD) maxD = d;
        if (t.left[u] != -1) { st[top] = t.left[u]; dep[top] = d + 1; top++; }
        if (t.right[u] != -1) { st[top] = t.right[u]; dep[top] = d + 1; top++; }
    }
    return maxD;
}

bool balanced(Tree& t, int v) {
    if (v == -1) return true;
    int st[MAX_N], top = 0;
    st[top++] = v;
    while (top > 0) {
        int u = st[--top];
        if (u < 0 || u >= t.n) continue;
        int lh = (t.left[u] != -1) ? height(t, t.left[u]) : 0;
        int rh = (t.right[u] != -1) ? height(t, t.right[u]) : 0;
        int d = lh - rh;
        if (d < 0) d = -d;
        if (d > 1) return false;
        if (t.left[u] != -1) st[top++] = t.left[u];
        if (t.right[u] != -1) st[top++] = t.right[u];
    }
    return true;
}

bool eq(char a[], int la, char b[], int lb) {
    if (la != lb) return false;
    for (int i = 0; i < la; i++) if (a[i] != b[i]) return false;
    return true;
}

void suggestChanges(Edge e1[], int n1, Edge e2[], int n2, ofstream& out) {
    out << "Удалить рёбра: ";
    bool anyDel = false;
    for (int i = 0; i < n1; i++) {
        bool found = false;
        for (int j = 0; j < n2; j++) {
            if ((e1[i].u == e2[j].u && e1[i].v == e2[j].v) ||
                (e1[i].u == e2[j].v && e1[i].v == e2[j].u)) {
                found = true;
                break;
            }
        }
        if (!found) {
            out << "(" << e1[i].u << "," << e1[i].v << ") ";
            anyDel = true;
        }
    }
    if (!anyDel) out << "нет";
    out << endl;

    out << "Добавить рёбра: ";
    bool anyAdd = false;
    for (int i = 0; i < n2; i++) {
        bool found = false;
        for (int j = 0; j < n1; j++) {
            if ((e2[i].u == e1[j].u && e2[i].v == e1[j].v) ||
                (e2[i].u == e1[j].v && e2[i].v == e1[j].u)) {
                found = true;
                break;
            }
        }
        if (!found) {
            out << "(" << e2[i].u << "," << e2[i].v << ") ";
            anyAdd = true;
        }
    }
    if (!anyAdd) out << "нет";
    out << endl;
}

void process(const char* f1, const char* f2, const char* label, ofstream& out) {
    Tree T1, T2;
    Edge e1[MAX_E], e2[MAX_E];
    int n1 = 0, n2 = 0;

    readTree(f1, T1, e1, n1);
    readTree(f2, T2, e2, n2);

    out << "\n" << label << ":" << endl;
    if (T1.root == -1 || T2.root == -1) {
        out << "Ошибка: дерево не содержит корня или пустое." << endl;
        return;
    }

    out << "T1: " << T1.n << " вершин, корень '" << T1.names[T1.root] << "'" << endl;
    out << "T2: " << T2.n << " вершин, корень '" << T2.names[T2.root] << "'" << endl;

    char p1[MAX_N], i1[MAX_N], o1[MAX_N], p2[MAX_N], i2[MAX_N], o2[MAX_N];
    int pl1 = 0, il1 = 0, ol1 = 0, pl2 = 0, il2 = 0, ol2 = 0;

    clock_t t0 = clock();

    pre(T1, T1.root, p1, pl1);
    ino(T1, T1.root, i1, il1);
    post(T1, T1.root, o1, ol1);
    pre(T2, T2.root, p2, pl2);
    ino(T2, T2.root, i2, il2);
    post(T2, T2.root, o2, ol2);

    int h1 = height(T1, T1.root);
    int h2 = height(T2, T2.root);
    bool b1 = balanced(T1, T1.root);
    bool b2 = balanced(T2, T2.root);

    double timeSec = (double)(clock() - t0) / CLOCKS_PER_SEC;

    out << "T1 - прямой:          ";
    for (int i = 0; i < pl1; i++) out << p1[i] << " ";
    out << endl;
    out << "T1 - симметричный:   ";
    for (int i = 0; i < il1; i++) out << i1[i] << " ";
    out << endl;
    out << "T1 - обратный:       ";
    for (int i = 0; i < ol1; i++) out << o1[i] << " ";
    out << endl;

    out << "T2 - прямой:          ";
    for (int i = 0; i < pl2; i++) out << p2[i] << " ";
    out << endl;
    out << "T2 - симметричный:   ";
    for (int i = 0; i < il2; i++) out << i2[i] << " ";
    out << endl;
    out << "T2 - обратный:       ";
    for (int i = 0; i < ol2; i++) out << o2[i] << " ";
    out << endl;

    out << "Высота T1: " << h1 << ", T2: " << h2 << endl;
    out << "T1 сбалансировано: " << (b1 ? "Да" : "Нет") << endl;
    out << "T2 сбалансировано: " << (b2 ? "Да" : "Нет") << endl;
    out << "Время выполнения (обходы + высота + баланс): " << timeSec << " с" << endl;

    bool sameSize = (T1.n == T2.n);
    bool sameH = (h1 == h2);
    bool samePost = eq(o1, ol1, o2, ol2);
    bool iso = sameSize && sameH && samePost;

    out << "ИЗОМОРФНЫ: " << (iso ? "ДА" : "НЕТ") << endl;

    if (!iso) suggestChanges(e1, n1, e2, n2, out);
    else out << "Изменения не требуются." << endl;

    cout << label << " | T1=" << T1.n << " T2=" << T2.n
        << " | h1=" << h1 << " h2=" << h2
        << " | Изоморфны: " << (iso ? "ДА" : "НЕТ")
        << " | Время: " << timeSec << " с" << endl;
}

void createFiles() {
    // Основной тест (как в отчёте)
    ofstream f1("tree1.txt"); f1 << "a b\na c\nb d\nb e\nf\nf g\nf h\nh l\n"; f1.close();
    ofstream f2("tree2.txt"); f2 << "a b\na c\nb d\nb e\nf\nf g\nf h\ng l\n"; f2.close();

    ofstream a1("testA1.txt"); a1 << "a b\na c\nb d\nb e\n"; a1.close();
    ofstream a2("testA2.txt"); a2 << "a b\na c\nb d\nb e\n"; a2.close();

    ofstream b1("testB1.txt"); b1 << "a b\nb c\nc d\nc d\nb e\n"; b1.close();
    ofstream b2("testB2.txt"); b2 << "a b\na c\nb d\nb e\n"; b2.close();

    // Тест на нагрузку 1: цепочка 25 вершин (уникальные буквы a..y)
    ofstream big1("big1.txt");
    for (int i = 0; i < 24; i++) {
        big1 << (char)('a' + i) << " " << (char)('a' + i + 1) << "\n";
    }
    big1.close();

    // Тест на нагрузку 2: полное дерево 31 вершина (идеально сбалансированное, буквы a..z + A..E)
    ofstream big2("big2.txt");
    for (int i = 2; i <= 31; i++) {
        int parent = i / 2;
        char p = (parent <= 26) ? ('a' + parent - 1) : ('A' + parent - 27);
        char ch = (i <= 26) ? ('a' + i - 1) : ('A' + i - 27);
        big2 << p << " " << ch << "\n";
    }
    big2.close();

    cout << "Все тестовые файлы созданы." << endl << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");
    createFiles();

    ofstream out("result.txt");
    if (!out.is_open()) { cerr << "Не могу открыть result.txt" << endl; return 1; }

    process("tree1.txt", "tree2.txt", "Основной тест", out);
    process("testA1.txt", "testA2.txt", "Тест A: два одинаковых дерева", out);
    process("testB1.txt", "testB2.txt", "Тест B: цепочка vs куст", out);
    process("big1.txt", "big1.txt", "Тест на нагрузку 1 (цепочка 25, T1=T2)", out);
    process("big2.txt", "big2.txt", "Тест на нагрузку 2 (полное дерево 31)", out);

    out.close();
    cout << "\nРезультат в result.txt" << endl;
    return 0;
}
