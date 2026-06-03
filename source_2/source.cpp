#include <iostream>
#include <clocale> 
#include <fstream>
#include <vector>
#include <queue>


using namespace std;

vector<int> bfs(const vector<vector<int>>& graph, int start) {
    int n = graph.size();
    vector<bool> visited(n, false);
    queue<int> q;
    vector<int> order;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        order.push_back(v + 1);

        for (int to = 0; to < n; ++to) {
            if (graph[v][to] == 1 && !visited[to]) {
                visited[to] = true;
                q.push(to);
            }
        }
    }
    return order;
}


int main() {

    std::setlocale(LC_ALL, "");

    ifstream in("input.txt");
    if (!in) {
        cerr << "Не удалось открыть файл input.txt" << endl;
        return 1;
    }

    int n;
    in >> n;
    vector<vector<int>> graph(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            in >> graph[i][j];
        }
    }
    in.close();

    int start;
    cout << "В графе " << n << " вершин. Введите номер вершины, с которой начнётся обход: ";
    while (true) {
        cin >> start;
        if (start >= 1 && start <= n) {
            break;
        }
        cout << "Неверный индекс. Введите число от 1 до " << n << ": ";
    }

    vector<int> order = bfs(graph, start - 1);

    cout << "Порядок обхода вершин: ";
    for (size_t i = 0; i < order.size(); ++i) {
        if (i > 0) cout << " ";
        cout << order[i];
    }
    cout << endl;

    return 0;
}