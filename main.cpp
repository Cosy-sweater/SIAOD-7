
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <clocale>

using namespace std;

void __dfsStep(int v, vector<pair<int, int>>* graph,
               vector<bool>* visited, vector<int>* res) {
    visited->at(v) = true;
    res->push_back(v);

    for (auto [u, to] : *graph) {
        if (u == v && !visited->at(to)) {
            cout << "  Переход: " << v << " -> " << to << "\n";
            __dfsStep(to, graph, visited, res);
        }
    }
}

vector<int> dfs(vector<pair<int, int>>* graph, int n, int start = 1) {
    vector<int> res;
    vector<bool> visited(n + 1, false);

    if (start < 1 || start > n) return res;

    cout << "\nDFS:\n";
    __dfsStep(start, graph, &visited, &res);

    cout << "  Порядок посещения: ";
    for (size_t i = 0; i < res.size(); ++i) {
        cout << res[i];
        if (i + 1 < res.size()) cout << " -> ";
    }
    cout << "\n";

    return res;
}

bool weaklyConnected(vector<pair<int, int>>* graph, int n) {
    vector<pair<int, int>> temp;

    for (auto [u, v] : *graph) {
        temp.push_back({u, v});
        temp.push_back({v, u});
    }

    cout << "\nПроверка слабой связности:\n";
    return dfs(&temp, n).size() == n;
}

bool stronglyConnected(vector<pair<int, int>>* graph, int n) {
    cout << "\nПроверка сильной связности:\n";

    if (dfs(graph, n, 1).size() != n) return false;

    vector<pair<int, int>> reversed;

    for (auto [u, v] : *graph) {
        reversed.push_back({v, u});
    }

    return dfs(&reversed, n, 1).size() == n;
}

bool __dfsCyclic(int v, vector<pair<int, int>>* graph, vector<int>* color) {
    (*color)[v] = 1;
    cout << "  Просмотр вершины: " << v << "\n";

    for (auto edge : *graph) {
        if (edge.first != v) continue;

        int to = edge.second;

        if ((*color)[to] == 0) {
            cout << "  Переход: " << v << " -> " << to << "\n";

            if (__dfsCyclic(to, graph, color))
                return true;
        }
        else if ((*color)[to] == 1) {
            cout << "  Обнаружено обратное ребро: "
                 << v << " -> " << to << "\n";
            cout << "  Найдена цикличность\n";
            return true;
        }
    }

    (*color)[v] = 2;
    cout << "  Вершина обработана: " << v << "\n";

    return false;
}

bool cyclic(vector<pair<int, int>>* graph, int n) {
    vector<int> color(n + 1, 0);

    cout << "\nПроверка цикличности:\n";

    for (int i = 1; i <= n; ++i) {
        if (color[i] == 0 && __dfsCyclic(i, graph, &color)) {
            return true;
        }
    }

    return false;
}

void bfs(vector<pair<int, int>>* graph,
                  int n, int start, int finish) {
    if (start < 1 || start > n || finish < 1 || finish > n) {
        cout << "Неверный номер вершины\n";
        return;
    }

    vector<int> dist(n + 1, -1);
    vector<int> parent(n + 1, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (auto [u, to] : *graph) {
            if (u == v && dist[to] == -1) {
                dist[to] = dist[v] + 1;
                parent[to] = v;
                q.push(to);
            }
        }
    }

    if (dist[finish] == -1) {
        cout << "Путь не существует\n";
        return;
    }

    vector<int> path;

    for (int v = finish; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());

    cout << "Кратчайший путь: ";
    for (int v : path) cout << v << " ";

    cout << "\nРасстояние: " << dist[finish] << "\n";
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    vector<pair<int, int>> graph;

    int n, m, choice;

    cout << "1 - Ручной граф\n2 - Тестовый граф\n>> ";
    cin >> choice;

    if (choice == 2) {
        n = 6;
        graph = {
            {1, 3}, {1, 4}, {1, 5}, {1, 6},
            {2, 3}, {2, 4}, {2, 5}, {2, 6},
            {3, 4}, {4, 5}, {5, 6}
        };
    }
    else if (choice == 1) {
        cout << "Количество вершин: ";
        cin >> n;

        cout << "Количество рёбер: ";
        cin >> m;

        if (n <= 0 || m < 0) {
            cout << "Неверное значение параметра\n";
            return 1;
        }

        cout << "Введите рёбра (начало конец):\n";

        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;

            if (u < 1 || u > n || v < 1 || v > n) {
                cout << "Неверное значение вершины\n";
                return 1;
            }

            graph.push_back({u, v});
        }
    }
    else {
        cout << "Неверный выбор\n";
        return 1;
    }

    cout << "\nВершин: " << n
         << "\nРёбер: " << graph.size() << "\n";

    cout << "Рёбра:\n";
    for (auto [u, v] : graph) {
        cout << u << " -> " << v << "\n";
    }

    // cout << "\nОбходы:\n";
    // dfs(&graph, n);
    // bfs(&graph, n);

    if (stronglyConnected(&graph, n)) {
        cout << "\nГраф сильносвязный\n";
    } else if(weaklyConnected(&graph, n)) {
        cout << "\nГраф слабосвязный\n";
    } else {
        cout << "\nГраф несвязный\n";
    }

    if (cyclic(&graph, n)) {
        cout << "\nГраф цикличный\n";
    } else {
        cout << "\nГраф ацикличный\n";
    }

    int start, finish;
    cout << "\nПоиск расстояния между вершинами\nВведите координаты начала и конца:\n";
    cin >> start >> finish;

    bfs(&graph, n, start, finish);

    return 0;
}
