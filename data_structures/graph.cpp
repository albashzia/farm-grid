
#include <iostream>
#include <limits>
#include <string>
using namespace std;

class Graph {

private:

    static const int MAX = 20;
    static const long long INF = numeric_limits<long long>::max();

    int adj[MAX][MAX];

    string locations[MAX];

    int vertexCount;

    bool visited[MAX];

    void DFSUtil(int current) {

        visited[current] = true;

        cout << locations[current] << " ";

        for (int i = 0; i < vertexCount; i++) {

            if (adj[current][i] > 0 && !visited[i]) {

                DFSUtil(i);
            }
        }
    }

public:
    int locationCount() const {
        return vertexCount;
    }

    int connectionCount() const {
        int count = 0;
        for (int i = 0; i < vertexCount; i++) {
            for (int j = i + 1; j < vertexCount; j++) {
                if (adj[i][j] > 0) {
                    count++;
                }
            }
        }
        return count;
    }

    Graph() {

        vertexCount = 0;

        for (int i = 0; i < MAX; i++) {

            for (int j = 0; j < MAX; j++) {
                adj[i][j] = 0;
            }

            visited[i] = false;
        }
    }

    void addLocation(string name) {

        if (vertexCount >= MAX) {
            cout << "Maximum location limit reached.\n";
            return;
        }

        if (getLocationIndex(name) != -1) {
            cout << "Location already exists.\n";
            return;
        }

        locations[vertexCount] = name;

        vertexCount++;

        cout << "Location added successfully.\n";
    }

    int getLocationIndex(string name) {

        for (int i = 0; i < vertexCount; i++) {

            if (locations[i] == name) {
                return i;
            }
        }

        return -1;
    }

    void addConnection(string source, string destination, int distance) {

        int u = getLocationIndex(source);
        int v = getLocationIndex(destination);

        if (u == -1 || v == -1) {
            cout << "Location not found.\n";
            return;
        }

        if (u == v || distance <= 0) {
            cout << "Invalid connection or distance.\n";
            return;
        }

        adj[u][v] = distance;
        adj[v][u] = distance;

        cout << "Connection added successfully.\n";
    }

    void removeConnection(string source, string destination) {

        int u = getLocationIndex(source);
        int v = getLocationIndex(destination);

        if (u == -1 || v == -1) {
            cout << "Location not found.\n";
            return;
        }

        if (adj[u][v] == 0) {
            cout << "Connection not found.\n";
            return;
        }

        adj[u][v] = 0;
        adj[v][u] = 0;

        cout << "Connection removed successfully.\n";
    }

    void displayGraph() {

        if (vertexCount == 0) {
            cout << "No locations available.\n";
            return;
        }

        cout << "\n--- Farm Infrastructure Graph ---\n";

        for (int i = 0; i < vertexCount; i++) {

            cout << locations[i] << " -> ";

            for (int j = 0; j < vertexCount; j++) {

                if (adj[i][j] > 0) {

                    cout << locations[j]
                         << " (" << adj[i][j] << " feet), ";
                }
            }

            cout << endl;
        }
    }

    void BFS(string startLocation) {

        int start = getLocationIndex(startLocation);

        if (start == -1) {
            cout << "Starting location not found.\n";
            return;
        }

        bool visitedBFS[MAX] = {false};

        int queue[MAX];

        int front = 0;
        int rear = 0;

        queue[rear++] = start;

        visitedBFS[start] = true;

        cout << "\nBFS Traversal:\n";

        while (front < rear) {

            int current = queue[front++];

            cout << locations[current] << " ";

            for (int i = 0; i < vertexCount; i++) {

                if (adj[current][i] > 0 &&
                    !visitedBFS[i]) {

                    visitedBFS[i] = true;

                    queue[rear++] = i;
                }
            }
        }

        cout << endl;
    }

    void DFS(string startLocation) {

        int start = getLocationIndex(startLocation);

        if (start == -1) {
            cout << "Starting location not found.\n";
            return;
        }

        for (int i = 0; i < MAX; i++) {
            visited[i] = false;
        }

        cout << "\nDFS Traversal:\n";

        DFSUtil(start);

        cout << endl;
    }

    void dijkstra(string startLocation) {

        int start = getLocationIndex(startLocation);

        if (start == -1) {
            cout << "Starting location not found.\n";
            return;
        }

        long long distance[MAX];

        bool processed[MAX] = {false};

        int previous[MAX];

        for (int i = 0; i < vertexCount; i++) {

            distance[i] = INF;
            previous[i] = -1;
        }

        distance[start] = 0;

        for (int count = 0; count < vertexCount; count++) {

            long long minDistance = INF;
            int u = -1;

            for (int i = 0; i < vertexCount; i++) {

                if (!processed[i] &&
                    distance[i] < minDistance) {

                    minDistance = distance[i];
                    u = i;
                }
            }

            if (u == -1) {
                break;
            }

            processed[u] = true;

            for (int v = 0; v < vertexCount; v++) {

                if (!processed[v] &&
                    adj[u][v] > 0 &&
                    distance[u] != INF &&
                    distance[u] + adj[u][v] < distance[v]) {

                    distance[v] = distance[u] + adj[u][v];

                    previous[v] = u;
                }
            }
        }

        cout << "\nShortest Distances from "
             << startLocation << ":\n";

        for (int i = 0; i < vertexCount; i++) {

            cout << locations[i] << ": ";

            if (distance[i] == INF) {
                cout << "Unreachable\n";
            }
            else {
                cout << distance[i] << " feet\n";
            }
        }

        cout << "\nShortest Paths:\n";

        for (int i = 0; i < vertexCount; i++) {

            if (distance[i] == INF) {
                continue;
            }

            int path[MAX];

            int pathSize = 0;

            int current = i;

            while (current != -1) {

                path[pathSize++] = current;

                current = previous[current];
            }

            cout << locations[i] << ": ";

            for (int j = pathSize - 1; j >= 0; j--) {

                cout << locations[path[j]];

                if (j > 0) {
                    cout << " -> ";
                }
            }

            cout << " (" << distance[i] << " feet)\n";
        }
    }
};
