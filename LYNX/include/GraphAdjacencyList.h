#pragma once
#include <iostream>
#include "Queue.h"
#include "Stack.h"
#include "Heap.h"
using namespace std;

//  Graph<T> g(capacity, directed=false);
template <typename T>
class Graph {

private:

    struct Edge // arista
    {
        int   to;
        int   weight;
        Edge* next;
        Edge(int t, int w) : to(t), weight(w), next(nullptr) {}
    };

    struct Vertex // vertice
    {
        T     data;
        Edge* edges;
        bool  active;
        Vertex() : edges(nullptr), active(false) {}
    };

    struct DijkstraNode // dijkstra
    {
        int dist;
        int vertex;
    };

    Vertex* vertices_;
    int     size_;
    int     capacity_;
    bool    directed_;

    bool isValid(int v) const {
        return (v >= 0 && v < size_ && vertices_[v].active);
    }

    void addEdgeRaw(int from, int to, int weight) {
        Edge* e = new Edge(to, weight);
        e->next = vertices_[from].edges;
        vertices_[from].edges = e;
    }

    void clearEdges(int v) {
        Edge* curr = vertices_[v].edges;
        while (curr != nullptr) {
            Edge* next = curr->next;
            delete curr;
            curr = next;
        }
        vertices_[v].edges = nullptr;
    }

    void dfsHelper(int v, bool* visited) const {
        visited[v] = true;
        cout << vertices_[v].data;
        Edge* e = vertices_[v].edges;
        while (e != nullptr) {
            if (!visited[e->to]) { cout << " → "; dfsHelper(e->to, visited); }
            e = e->next;
        }
    }

public:

    Graph(int capacity, bool directed = false)
        : vertices_(new Vertex[capacity]), size_(0), capacity_(capacity), directed_(directed) {
    }

    ~Graph() {
        for (int i = 0; i < size_; i++) clearEdges(i);
        delete[] vertices_;
    }

    int addVertex(T value) {  //O(1)

        if (size_ >= capacity_) { 
            cout << "[Graph] addVertex() — lleno\n"; 
            return -1;
        }

        vertices_[size_].data = value;
        vertices_[size_].active = true;
        return size_++;
    }

    void addEdge(int from, int to, int weight = 1) { //O(1)
        if (!isValid(from) || !isValid(to)) { cout << "[Graph] addEdge() — vértice inválido\n"; return; }
        addEdgeRaw(from, to, weight);
        if (!directed_) addEdgeRaw(to, from, weight);
    }

    void removeEdge(int from, int to) { //O(E) 
        if (!isValid(from) || !isValid(to)) return;
        auto remove = [](Vertex* v, int target) {
            Edge* prev = nullptr;
            Edge* curr = v->edges;
            while (curr != nullptr) {
                if (curr->to == target) {
                    if (prev) prev->next = curr->next;
                    else      v->edges = curr->next;
                    delete curr; return;
                }
                prev = curr; curr = curr->next;
            }
            };
        remove(&vertices_[from], to);
        if (!directed_) remove(&vertices_[to], from);
    }

    bool hasEdge(int from, int to) const { //O(E) 
        if (!isValid(from) || !isValid(to)) return false;
        Edge* e = vertices_[from].edges;
        while (e != nullptr) { if (e->to == to) return true; e = e->next; }
        return false;
    }

    int degree(int v) const { //O(E) 
        if (!isValid(v)) return 0;
        int n = 0; Edge* e = vertices_[v].edges;
        while (e != nullptr) { n++; e = e->next; }
        return n;
    }

    void bfs(int start) const { //O(V+E) 
        if (!isValid(start)) { cout << "[Graph] bfs() — inválido\n"; return; }
        bool* visited = new bool[size_]();
        Queue<int> q;
        visited[start] = true;
        q.enqueue(start);
        cout << "BFS desde '" << vertices_[start].data << "': ";
        while (!q.isEmpty()) {
            int v = q.getFront(); q.dequeue();
            cout << vertices_[v].data << " ";
            Edge* e = vertices_[v].edges;
            while (e != nullptr) {
                if (!visited[e->to]) { visited[e->to] = true; q.enqueue(e->to); }
                e = e->next;
            }
        }
        cout << "\n";
        delete[] visited;
    }

    void dfs(int start) const { //O(V+E) 
        if (!isValid(start)) { cout << "[Graph] dfs() — inválido\n"; return; }
        bool* visited = new bool[size_]();
        Stack<int> s;
        s.push(start);
        cout << "DFS desde '" << vertices_[start].data << "': ";
        while (!s.isEmpty()) {
            int v = s.peek(); s.pop();
            if (!visited[v]) {
                visited[v] = true;
                cout << vertices_[v].data << " ";
                Edge* e = vertices_[v].edges;
                while (e != nullptr) { if (!visited[e->to]) s.push(e->to); e = e->next; }
            }
        }
        cout << "\n";
        delete[] visited;
    }

    void dfsRecursive(int start) const { //O(V+E) 
        if (!isValid(start)) { cout << "[Graph] dfsRecursive() — inválido\n"; return; }
        bool* visited = new bool[size_]();
        cout << "DFS recursivo desde '" << vertices_[start].data << "': ";
        dfsHelper(start, visited);
        cout << "\n";
        delete[] visited;
    }

    void dijkstra(int start) const { // O((V+E)logV)
        if (!isValid(start)) { cout << "[Graph] dijkstra() — inválido\n"; return; }
        const int INF = 2147483647;
        int* dist = new int[size_];
        int* prev = new int[size_];
        for (int i = 0; i < size_; i++) { dist[i] = INF; prev[i] = -1; }
        dist[start] = 0;

        auto minCmp = [](const DijkstraNode& a, const DijkstraNode& b) { return a.dist < b.dist; };
        Heap<DijkstraNode, decltype(minCmp)> heap(size_ * 2 + 1, minCmp);
        heap.push({ 0, start });

        while (!heap.isEmpty()) {
            DijkstraNode curr = heap.peek(); heap.pop();
            int v = curr.vertex;
            if (curr.dist > dist[v]) continue;
            Edge* e = vertices_[v].edges;
            while (e != nullptr) {
                int nd = dist[v] + e->weight;
                if (nd < dist[e->to]) {
                    dist[e->to] = nd;
                    prev[e->to] = v;
                    heap.push({ nd, e->to });
                }
                e = e->next;
            }
        }

        cout << "Dijkstra desde '" << vertices_[start].data << "':\n";
        for (int i = 0; i < size_; i++) {
            cout << "  → '" << vertices_[i].data << "': ";
            if (dist[i] == INF) { cout << "inalcanzable\n"; continue; }
            cout << dist[i] << "  (ruta: ";
            int* path = new int[size_]; int ps = 0, node = i;
            while (node != -1) { path[ps++] = node; node = prev[node]; }
            for (int j = ps - 1; j >= 0; j--) {
                cout << vertices_[path[j]].data;
                if (j > 0) cout << " → ";
            }
            cout << ")\n";
            delete[] path;
        }
        delete[] dist; delete[] prev;
    }

    int dijkstraDistance(int start, int target) const
    {
        if (!isValid(start) || !isValid(target))
            return -1;

        const int INF = 2147483647;

        int* dist = new int[size_];
        int* prev = new int[size_];

        for (int i = 0; i < size_; i++)
        {
            dist[i] = INF;
            prev[i] = -1;
        }

        dist[start] = 0;

        auto minCmp = [](const DijkstraNode& a, const DijkstraNode& b)
            {
                return a.dist < b.dist;
            };

        Heap<DijkstraNode, decltype(minCmp)> heap(size_ * 2 + 1, minCmp);

        heap.push({ 0,start });

        while (!heap.isEmpty())
        {
            DijkstraNode curr = heap.peek();
            heap.pop();

            int v = curr.vertex;

            if (curr.dist > dist[v])
                continue;

            Edge* e = vertices_[v].edges;

            while (e != nullptr)
            {
                int nd = dist[v] + e->weight;

                if (nd < dist[e->to])
                {
                    dist[e->to] = nd;
                    prev[e->to] = v;
                    heap.push({ nd,e->to });
                }

                e = e->next;
            }
        }

        int resultado;

        if (dist[target] == INF)
            resultado = -1;
        else
            resultado = dist[target];

        delete[] dist;
        delete[] prev;

        return resultado;
    }

    T    getData(int v)  const { return isValid(v) ? vertices_[v].data : T{}; }
    bool isEmpty()       const { return size_ == 0; }
    int  getSize()       const { return size_; }
    bool isDirected()    const { return directed_; } 

    void print() const { // O(V+E)
        cout << "Graph (" << (directed_ ? "dirigido" : "no dirigido")
            << ", " << size_ << " vértices):\n";
        for (int i = 0; i < size_; i++) {
            cout << "  [" << i << "] '" << vertices_[i].data << "' → ";
            Edge* e = vertices_[i].edges;
            if (!e) cout << "∅";
            while (e) {
                cout << "'" << vertices_[e->to].data << "'(w=" << e->weight << ")";
                if (e->next) cout << " → ";
                e = e->next;
            }
            cout << "\n";
        }
    }

    void clear() { // O(V+E)
        for (int i = 0; i < size_; i++) { clearEdges(i); vertices_[i].active = false; }
        size_ = 0;
    }

    int findVertex(T value) const
    {
        for (int i = 0; i < size_; i++) {
            if (vertices_[i].active && vertices_[i].data == value)
                return i;
        }
        return -1;
    }

};