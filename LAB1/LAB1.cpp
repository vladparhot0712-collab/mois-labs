#include <iostream>
#include <fstream>
#include <iomanip>
#include <locale.h>
#include <string>
#include <ctime>
using namespace std;

// СОЗДАНИЕ И УДАЛЕНИЕ МАТРИЦЫ СМЕЖНОСТИ
int** createAdjMatrix(int n) {
    int** matrix = new int* [n];
    for (int i = 0; i < n; i++) {
        matrix[i] = new int[n];
        for (int j = 0; j < n; j++) {
            matrix[i][j] = 0;
        }
    }
    return matrix;
}

void deleteAdjMatrix(int** matrix, int n) {
    for (int i = 0; i < n; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

// ПОСТРОЕНИЕ МАТРИЦЫ ИНЦИДЕНТНОСТИ
void buildIncidenceMatrix(int** incMatrix, int n, int m, int* edgesU, int* edgesV) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            incMatrix[i][j] = 0;
        }
    }
    for (int j = 0; j < m; j++) {
        incMatrix[edgesU[j]][j] = 1;
        incMatrix[edgesV[j]][j] = 1;
    }
}

// ПОИСК В ГЛУБИНУ (DFS)
void dfs(int start, bool visited[], int** graph, int n) {
    int* stack = new int[n];
    int top = 0;

    visited[start] = true;
    stack[top] = start;
    top++;

    while (top > 0) {
        top--;
        int v = stack[top];

        for (int u = 0; u < n; u++) {
            if (graph[v][u] == 1 && !visited[u]) {
                visited[u] = true;
                stack[top] = u;
                top++;
            }
        }
    }
    delete[] stack;
}

// ПОИСК В ШИРИНУ (BFS)
void bfs(int start, bool visited[], int** graph, int n) {
    int* queue = new int[n];
    int head = 0;
    int tail = 0;

    visited[start] = true;
    queue[tail] = start;
    tail++;

    while (head < tail) {
        int v = queue[head];
        head++;

        for (int u = 0; u < n; u++) {
            if (graph[v][u] == 1 && !visited[u]) {
                visited[u] = true;
                queue[tail] = u;
                tail++;
            }
        }
    }
    delete[] queue;
}

// ПОДСЧЁТ КОМПОНЕНТ СВЯЗНОСТИ
int countComponentsDFS(int** graph, int n) {
    bool* visited = new bool[n];
    for (int i = 0; i < n; i++) visited[i] = false;

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            count++;
            dfs(i, visited, graph, n);
        }
    }
    delete[] visited;
    return count;
}

int countComponentsBFS(int** graph, int n) {
    bool* visited = new bool[n];
    for (int i = 0; i < n; i++) visited[i] = false;

    int count = 0;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            count++;
            bfs(i, visited, graph, n);
        }
    }
    delete[] visited;
    return count;
}

// ЗАПУСК ОДНОГО ТЕСТА
void runTestFromFile(const char* filename, ofstream& fout) {
    ifstream input(filename);
    if (!input.is_open()) {
        cerr << "Не удалось открыть файл: " << filename << endl;
        return;
    }

    int n, m;
    input >> n >> m;

    int** graph = createAdjMatrix(n);
    int* edgesU = new int[m];
    int* edgesV = new int[m];

    for (int i = 0; i < m; i++) {
        int a, b;
        input >> a >> b;
        graph[a - 1][b - 1] = 1;
        graph[b - 1][a - 1] = 1;
        edgesU[i] = a - 1;
        edgesV[i] = b - 1;
    }
    input.close();

    clock_t t0 = clock();
    int compDFS = countComponentsDFS(graph, n);
    double timeDFS = (double)(clock() - t0) / CLOCKS_PER_SEC;

    t0 = clock();
    int compBFS = countComponentsBFS(graph, n);
    double timeBFS = (double)(clock() - t0) / CLOCKS_PER_SEC;

    // В КОНСОЛЬ
    cout << "Тест: " << filename
        << " | Вершин: " << n
        << ", Рёбер: " << m
        << " | Компонент (DFS): " << compDFS
        << ", (BFS): " << compBFS
        << " | Время (DFS): " << timeDFS << " с"
        << ", (BFS): " << timeBFS << " с" << endl;

    // В ФАЙЛ
    fout << "==================" << endl;
    fout << "Тест из файла: " << filename << endl;
    fout << "Вершин: " << n << ", Рёбер: " << m << endl;
    fout << "Компонент связности (DFS): " << compDFS << endl;
    fout << "Компонент связности (BFS): " << compBFS << endl;
    fout << "Время выполнения (DFS): " << timeDFS << " с" << endl;
    fout << "Время выполнения (BFS): " << timeBFS << " с" << endl;

    // Матрица смежности
    fout << "\nМатрица смежности:" << endl;
    fout << setw(5) << " ";
    for (int j = 0; j < n; j++) {
        fout << setw(4) << j + 1;
    }
    fout << endl;

    for (int i = 0; i < n; i++) {
        fout << setw(4) << i + 1 << " ";
        for (int j = 0; j < n; j++) {
            fout << setw(4) << graph[i][j];
        }
        fout << endl;
    }

    // Матрица инцидентности
    if (m > 0) {
        int** incMatrix = new int* [n];
        for (int i = 0; i < n; i++) {
            incMatrix[i] = new int[m];
        }
        buildIncidenceMatrix(incMatrix, n, m, edgesU, edgesV);

        fout << "\nМатрица инцидентности:" << endl;
        fout << setw(5) << " ";
        for (int j = 0; j < m; j++) {
            string label = "e" + to_string(j + 1);
            fout << setw(4) << label;
        }
        fout << endl;

        for (int i = 0; i < n; i++) {
            fout << setw(4) << i + 1 << " ";
            for (int j = 0; j < m; j++) {
                fout << setw(4) << incMatrix[i][j];
            }
            fout << endl;
        }

        for (int i = 0; i < n; i++) {
            delete[] incMatrix[i];
        }
        delete[] incMatrix;
    }
    else {
        fout << "\nМатрица инцидентности: пуста (нет рёбер)." << endl;
    }

    fout << "========================" << endl;
    fout << endl;

    delete[] edgesU;
    delete[] edgesV;
    deleteAdjMatrix(graph, n);
}

// СОЗДАНИЕ ТЕСТОВЫХ ФАЙЛОВ
void createTestFiles() {
    // Тест 1: Граф из Варианта 6 (9 вершин, 9 рёбер)
    ofstream test1("test1.txt");
    test1 << "9 9" << endl;
    test1 << "1 2" << endl << "1 3" << endl << "1 4" << endl;
    test1 << "2 3" << endl << "2 4" << endl << "3 4" << endl;
    test1 << "5 6" << endl << "6 7" << endl << "8 9" << endl;
    test1.close();

    // Тест 2: Полный граф
    ofstream test2("test2.txt");
    test2 << "4 6" << endl;
    test2 << "1 2" << endl << "1 3" << endl << "1 4" << endl;
    test2 << "2 3" << endl << "2 4" << endl << "3 4" << endl;
    test2.close();

    // Тест 3: Пустой граф (5 вершин, 0 рёбер)
    ofstream test3("test3.txt");
    test3 << "5 0" << endl;
    test3.close();

    // Тест 4: Цепочка из 5 вершин
    ofstream test4("test4.txt");
    test4 << "5 4" << endl;
    test4 << "1 2" << endl << "2 3" << endl << "3 4" << endl << "4 5" << endl;
    test4.close();

    // Тест 5: Два отдельных треугольника
    ofstream test5("test5.txt");
    test5 << "6 6" << endl;
    test5 << "1 2" << endl << "2 3" << endl << "1 3" << endl;
    test5 << "4 5" << endl << "5 6" << endl << "4 6" << endl;
    test5.close();

    // Тест 6: 30 вершин, 15 рёбер (15 изолированных пар)
    ofstream test6("test6.txt");
    test6 << "30 15" << endl;
    for (int i = 1; i <= 29; i += 2) {
        test6 << i << " " << (i + 1) << endl;
    }
    test6.close();

    // Тест 7: 30 вершин, 30 рёбер (3 компоненты по 10 вершин)
    ofstream test7("test7.txt");
    test7 << "30 30" << endl;
    for (int comp = 0; comp < 3; comp++) {
        int base = comp * 10;
        for (int i = 1; i <= 9; i++) {
            test7 << (base + i) << " " << (base + i + 1) << endl;
        }
        test7 << (base + 1) << " " << (base + 10) << endl;
    }
    test7.close();

    // Тест 8: 100 вершин (цепочка)
    ofstream test8("test8.txt");
    test8 << "100 99" << endl;
    for (int i = 1; i <= 99; i++) {
        test8 << i << " " << (i + 1) << endl;
    }
    test8.close();

    // Тест 9: 200 вершин (20 компонент по 10 вершин)
    ofstream test9("test9.txt");
    test9 << "200 200" << endl;
    for (int comp = 0; comp < 20; comp++) {
        int base = comp * 10;
        for (int i = 1; i <= 9; i++) {
            test9 << (base + i) << " " << (base + i + 1) << endl;
        }
        test9 << (base + 1) << " " << (base + 10) << endl;
    }
    test9.close();

    // Тест 10: 300 вершин (звезда + изолированные)
    ofstream test10("test10.txt");
    test10 << "300 299" << endl;
    for (int i = 2; i <= 300; i++) {
        test10 << "1 " << i << endl;
    }
    test10.close();

    cout << "Все тестовые файлы успешно созданы." << endl << endl;
}

// ГЛАВНАЯ ФУНКЦИЯ
int main() {
    setlocale(LC_ALL, "Russian");

    createTestFiles();

    ofstream fout("result.txt");
    if (!fout.is_open()) {
        cerr << "Не могу открыть result.txt" << endl;
        return 1;
    }

    cout << "===== КРАТКАЯ СВОДКА =====" << endl << endl;

    runTestFromFile("test1.txt", fout);
    runTestFromFile("test2.txt", fout);
    runTestFromFile("test3.txt", fout);
    runTestFromFile("test4.txt", fout);
    runTestFromFile("test5.txt", fout);
    runTestFromFile("test6.txt", fout);
    runTestFromFile("test7.txt", fout);
    runTestFromFile("test8.txt", fout);
    runTestFromFile("test9.txt", fout);
    runTestFromFile("test10.txt", fout);

    fout.close();

    cout << "\nПолные результаты записаны в result.txt" << endl;
    return 0;
}
