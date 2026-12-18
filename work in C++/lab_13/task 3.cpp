
#include <iostream>
#include <Windows.h>

class Graph {
private:
    static const int N = 5;   // число вершин
    int matrix[N][N];         // матрица смежности

public:
    // Конструктор: пустой граф
    Graph() {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                matrix[i][j] = 0;
            }
        }
    }

    // Добавление ребра
    void addEdge(int u, int v) {
        if (u < 0 || u >= N || v < 0 || v >= N || u == v) return;
        matrix[u][v] = 1;
        matrix[v][u] = 1; // неориентированный граф
    }

    // Удаление ребра
    void removeEdge(int u, int v) {
        if (u < 0 || u >= N || v < 0 || v >= N) return;
        matrix[u][v] = 0;
        matrix[v][u] = 0;
    }

    // Вывод матрицы смежности
    void print() {
        std::cout << "Матрица смежности:" << std::endl;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                std::cout << matrix[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }

    // Поиск в глубину
    void dfs(int start) {
        bool visited[N];
        for (int i = 0; i < N; i++) visited[i] = false;

        std::cout << "DFS: ";
        dfsRec(start, visited);
        std::cout << std::endl;
    }

    // Вспомогательный рекурсивный метод
    void dfsRec(int v, bool visited[]) {
        visited[v] = true;
        std::cout << v << " ";

        for (int to = 0; to < N; to++) {
            if (matrix[v][to] != 0 && !visited[to]) {
                dfsRec(to, visited);
            }
        }
    }

    // Поиск в ширину 
    void bfs(int start) {
        bool visited[N];
        int queueArr[N];
        int head = 0, tail = 0;

        for (int i = 0; i < N; i++) visited[i] = false;

        visited[start] = true;
        queueArr[tail++] = start;

        std::cout << "BFS: ";

        while (head < tail) {
            int v = queueArr[head++];
            std::cout << v << " ";

            for (int to = 0; to < N; to++) {
                if (matrix[v][to] != 0 && !visited[to]) {
                    visited[to] = true;
                    queueArr[tail++] = to;
                }
            }
        }

        std::cout << std::endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Graph g;

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);

    g.print();

    g.dfs(0);
    g.bfs(0);

    g.removeEdge(0, 2);
    std::cout << "После удаления ребра (0, 2):" << std::endl;
    g.print();

    g.dfs(0);
    g.bfs(0);

    return 0;
}
