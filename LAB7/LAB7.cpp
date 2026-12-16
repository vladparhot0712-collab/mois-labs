#include <iostream>
#include <fstream>
#include <locale.h>
#include <ctime>
using namespace std;

void checkPermutation(int* sigma, int n, ofstream& out, bool detailed) {
    bool visited[500] = { false };
    int numCycles = 0;
    int cycleLens[500];

    out << "  Циклы:" << endl;
    bool firstCycle = true;
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            int cycle[500];
            int len = 0;
            int x = i;

            if (detailed && firstCycle) out << "    начинаем с " << i << ": ";
            while (x >= 1 && x <= n && !visited[x]) {
                visited[x] = true;
                cycle[len++] = x;
                if (detailed && firstCycle) out << x << " -> ";
                x = sigma[x];
            }
            if (detailed && firstCycle) {
                out << "(" << cycle[0] << ") замыкание, длина " << len << endl;
                firstCycle = false;
            }

            if (len > 1) {
                cycleLens[numCycles++] = len;
                if (detailed && numCycles == 1) {
                    out << "    цикл: (";
                    for (int j = 0; j < len; j++) {
                        out << cycle[j];
                        if (j < len - 1) out << " ";
                    }
                    out << ")" << endl;
                }
            }
        }
    }
    out << "  Всего циклов длины > 1: " << numCycles << endl;

    int order = 1;
    if (detailed) {
        out << "  Порядок (НОК длин): ";
        for (int i = 0; i < numCycles; i++) {
            int a = order, b = cycleLens[i];
            while (b != 0) {
                int t = b;
                b = a % b;
                a = t;
            }
            order = (order * cycleLens[i]) / a;
            out << "после длины " << cycleLens[i] << " -> " << order << " ";
        }
        out << endl;
    }
    else {
        for (int i = 0; i < numCycles; i++) {
            int a = order, b = cycleLens[i];
            while (b != 0) {
                int t = b;
                b = a % b;
                a = t;
            }
            order = (order * cycleLens[i]) / a;
        }
    }
    out << "  Порядок = " << order << endl;

    int transpositions = 0;
    for (int i = 0; i < numCycles; i++) {
        transpositions += (cycleLens[i] - 1);
        if (detailed && i < 1) {
            out << "    цикл длины " << cycleLens[i] << " даёт " << (cycleLens[i] - 1)
                << " транспозиций, сумма = " << transpositions << endl;
        }
    }
    out << "  Транспозиции: " << transpositions << " -> "
        << (transpositions % 2 == 0 ? "ЧЁТНАЯ" : "НЕЧЁТНАЯ") << endl;

    int inversions = 0;
    if (detailed) {
        out << "  Инверсии (пример):" << endl;
        int shown = 0;
        for (int i = 1; i <= n; i++) {
            int cnt = 0;
            for (int j = i + 1; j <= n; j++) {
                if (sigma[i] > sigma[j]) cnt++;
            }
            if (cnt > 0 && shown < 3) {
                out << "    sigma[" << i << "]=" << sigma[i] << " больше " << cnt << " справа" << endl;
                shown++;
            }
            inversions += cnt;
        }
    }
    else {
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (sigma[i] > sigma[j]) inversions++;
            }
        }
    }
    out << "  Инверсии: " << inversions << " -> "
        << (inversions % 2 == 0 ? "ЧЁТНАЯ" : "НЕЧЁТНАЯ") << endl;
}

void test1(ofstream& out) {
    out << "=== ТЕСТ 1: 30 элементов (сдвиг на 1) ===" << endl;
    int n = 30;
    int sigma[31];
    for (int i = 1; i <= n; i++) sigma[i] = (i % n) + 1;
    clock_t t0 = clock();
    checkPermutation(sigma, n, out, true);
    out << "Время: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;
}

void test2(ofstream& out) {
    out << "=== ТЕСТ 2: 50 элементов (пары) ===" << endl;
    int n = 50;
    int sigma[51];
    for (int i = 1; i <= n; i++) {
        if (i % 2 == 1) sigma[i] = i + 1;
        else sigma[i] = i - 1;
    }
    clock_t t0 = clock();
    checkPermutation(sigma, n, out, false);
    out << "Время: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;
}

void test3(ofstream& out) {
    out << "=== ТЕСТ 3: 100 элементов (обратная) ===" << endl;
    int n = 100;
    int sigma[101];
    for (int i = 1; i <= n; i++) sigma[i] = n - i + 1;
    clock_t t0 = clock();
    checkPermutation(sigma, n, out, false);
    out << "Время: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;
}

void test4(ofstream& out) {
    out << "=== ТЕСТ 4: 100 элементов (тождественная) ===" << endl;
    int n = 100;
    int sigma[101];
    for (int i = 1; i <= n; i++) sigma[i] = i;
    clock_t t0 = clock();
    checkPermutation(sigma, n, out, false);
    out << "Время: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;
}

void test5(ofstream& out) {
    out << "=== ТЕСТ 5: 150 элементов (сдвиг на 2) ===" << endl;
    int n = 150;
    int sigma[151];
    for (int i = 1; i <= n; i++) sigma[i] = ((i + 1) % n) + 1;
    clock_t t0 = clock();
    checkPermutation(sigma, n, out, false);
    out << "Время: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;
}

void test6(ofstream& out) {
    out << "=== ТЕСТ 6: 200 элементов (тройки) ===" << endl;
    int n = 200;
    int sigma[201];
    for (int i = 1; i <= n; i++) {
        int r = i % 3;
        if (r == 1) sigma[i] = i + 1;
        else if (r == 2) sigma[i] = i + 1;
        else sigma[i] = i - 2;
    }
    clock_t t0 = clock();
    checkPermutation(sigma, n, out, true);
    out << "Время: " << (double)(clock() - t0) / CLOCKS_PER_SEC << " с" << endl << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");
    ofstream out("result.txt");

    test1(out);
    test2(out);
    test3(out);
    test4(out);
    test5(out);
    test6(out);

    int sigma[7] = { 0, 6, 3, 2, 5, 1, 4 };
    int n = 6;

    out << "=== АНАЛИЗ ПОДСТАНОВКИ [6 3 2 5 1 4] ===" << endl;
    out << "  i:     ";
    for (int i = 1; i <= n; i++) out << i << " ";
    out << endl << "  sigma: ";
    for (int i = 1; i <= n; i++) out << sigma[i] << " ";
    out << endl << endl;

    bool visited[7] = { false };
    out << "1. РАЗЛОЖЕНИЕ НА ЦИКЛЫ" << endl;

    int numCycles = 0;
    int cycleLens[7];

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            int cycle[7];
            int len = 0;
            int x = i;

            out << "  Берём " << i << ": ";
            while (!visited[x]) {
                visited[x] = true;
                cycle[len++] = x;
                out << x << " -> ";
                x = sigma[x];
            }
            out << "(" << cycle[0] << "), длина " << len << endl;

            if (len > 1) {
                cycleLens[numCycles++] = len;
                out << "  Получился цикл: (";
                for (int j = 0; j < len; j++) {
                    out << cycle[j];
                    if (j < len - 1) out << " ";
                }
                out << ")" << endl;
            }
        }
    }
    out << "  Итого циклов длины > 1: " << numCycles << endl << endl;

    out << "2. СТЕПЕНЬ ПОДСТАНОВКИ (НОК длин циклов)" << endl;
    int order = 1;
    for (int i = 0; i < numCycles; i++) {
        int a = order, b = cycleLens[i];
        while (b != 0) {
            int t = b;
            b = a % b;
            a = t;
        }
        order = (order * cycleLens[i]) / a;
        out << "  После длины " << cycleLens[i] << " НОК = " << order << endl;
    }
    out << "  Степень = " << order << endl << endl;

    out << "3. ЧЁТНОСТЬ" << endl;
    out << "  а) через транспозиции:" << endl;
    int transpositions = 0;
    for (int i = 0; i < numCycles; i++) {
        transpositions += (cycleLens[i] - 1);
        out << "    цикл длины " << cycleLens[i] << " -> " << (cycleLens[i] - 1)
            << " транспозиций, всего " << transpositions << endl;
    }
    out << "    Итого: " << transpositions << " -> "
        << (transpositions % 2 == 0 ? "ЧЁТНАЯ" : "НЕЧЁТНАЯ") << endl;

    out << "  б) через инверсии:" << endl;
    int inversions = 0;
    for (int i = 1; i <= n; i++) {
        int cnt = 0;
        for (int j = i + 1; j <= n; j++) {
            if (sigma[i] > sigma[j]) cnt++;
        }
        out << "    sigma[" << i << "]=" << sigma[i] << " больше " << cnt << " справа" << endl;
        inversions += cnt;
    }
    out << "    Итого: " << inversions << " -> "
        << (inversions % 2 == 0 ? "ЧЁТНАЯ" : "НЕЧЁТНАЯ") << endl;

    out.close();
    cout << "Готово! Результат в result.txt" << endl;
    return 0;
}
