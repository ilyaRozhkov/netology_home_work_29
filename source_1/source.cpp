#include <iostream>
#include <clocale> 
#include <fstream>
#include <vector>

using namespace std;

void dfs(int v, const vector<vector<int>>& graph, vector<bool>& visited, vector<int>& order) {
    visited[v] = true;
    order.push_back(v + 1);
    for (int to = 0; to < graph.size(); ++to) {
        if (graph[v][to] == 1 && !visited[to]) {
            dfs(to, graph, visited, order);
        }
    }
}


int main() {

    std::setlocale(LC_ALL, "");

    ifstream in("input.txt");
    if (!in) {
        cerr << "Не удалось открыть файл input.txt" << endl;
        return 1;
    }

    int N;
    in >> N;
    vector<vector<int>> graph(N, vector<int>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            in >> graph[i][j];
        }
    }
    in.close();

    vector<bool> visited(N, false);
    vector<int> order;

    dfs(0, graph, visited, order);

    cout << "Порядок обхода вершин: ";
    for (size_t i = 0; i < order.size(); ++i) {
        if (i > 0) cout << " ";
        cout << order[i];
    }
    cout << endl;

    return 0;
}