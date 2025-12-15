#include <vector>
#include <unordered_map>

class Solution {
public:
    std::unordered_map<int, int> shortestPath(
        int n,
        std::vector<std::vector<int>>& edges,
        int src
    ) {
        std::vector<std::vector<std::pair<int, int>>> graph(n);

        for (int i = 0; i < edges.size(); i++) {
            graph[edges[i][0]].push_back({edges[i][1], edges[i][2]});
        }

        int INF = 100000;
        std::vector<int> dist(n, INF);
        std::vector<bool> visited(n, false);
        dist[src] = 0;

        for (int i = 0; i < n; i++) {
            int curr = -1;
            int minDist = INF;

            for (int j = 0; j < n; j++) {
                if (!visited[j] && dist[j] < minDist) {
                    minDist = dist[j];
                    curr = j;
                }
            }

            if (curr == -1) break;

            visited[curr] = true;

            for (int k = 0; k < graph[curr].size(); k++) {
                int next = graph[curr][k].first;
                int weight = graph[curr][k].second;

                if (dist[curr] + weight < dist[next]) {
                    dist[next] = dist[curr] + weight;
                }
            }
        }

        std::unordered_map<int, int> result;
        for (int i = 0; i < n; i++) {
            result[i] = (dist[i] == INF) ? -1 : dist[i];
        }

        return result;
    }
};
