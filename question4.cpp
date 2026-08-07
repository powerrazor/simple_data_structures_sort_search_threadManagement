#include <iostream>
#include <vector>
#include <utility>
#include <map>
#include <queue>
#include <limits>
#include <functional>
#include <iomanip>

class Graph
{
private:
    std::map<char, std::vector<std::pair<char, int>>> edges; // eg. {{A, [(B, 2), (C, 8)]}, {B, [(A, 2)]}, ......}
    std::map<char, int> nodes;

public:
    Graph() {}

    void addNode(char id, int tollFee)
    {
        nodes[id] = tollFee;
    }

    void addEdge(char from, char to, int distance)
    {
        edges[from].push_back(std::pair(to, distance));
        edges[to].push_back(std::pair(from, distance));
    }

    void dijkstra(char start, char end)
    {
        std::map<char, int> dist;
        std::map<char, char> prev;

        for (const auto &pair : nodes)
        {
            dist[pair.first] = std::numeric_limits<int>::max();
            prev[pair.first] = '\0';
        }
        dist[start] = 0;

        using P = std::pair<int, char>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
        pq.push({0, start});

        while (!pq.empty())
        {
            int currDist = pq.top().first;
            char u = pq.top().second;
            pq.pop();

            if (u == end)
                break;

            for (const auto &neighbor : edges[u])
            {
                char v = neighbor.first;
                int weight = neighbor.second;
                int alt = currDist + weight;

                if (alt < dist[v])
                {
                    dist[v] = alt;
                    prev[v] = u;
                    pq.push({alt, v});
                }
            }
        }

        if (dist[end] == std::numeric_limits<int>::max())
        {
            std::cout << "No path from " << start << " to " << end << std::endl;
            return;
        }
        std::vector<char> path;
        for (char at = end; at != '\0'; at = prev[at])
        {
            path.push_back(at);
        }

        std::cout << "Shortest distance: " << dist[end];
        std::cout << ", path: ";
        for (auto it = path.rbegin(); it != path.rend(); ++it)
        {
            std::cout << *it;
            if (it + 1 != path.rend())
                std::cout << "=>";
        }
        int totalToll = 0;
        for (char node : path)
        {
            totalToll += nodes[node];
        }
        std::cout << ". Total toll fees: " << totalToll << std::endl;
    }

    void allRoutesWithTollFee(char start, char end)
    {
        using PathInfo = std::pair<std::vector<char>, int>; 
        std::vector<PathInfo> results;

        std::vector<char> currentPath;
        std::map<char, bool> visited;

        for (const auto &pair : nodes)
        {
            visited[pair.first] = false;
        }

        // DFS
        std::function<void(char, int)> dfs = [&](char current, int currentToll)
        {
            visited[current] = true;
            currentPath.push_back(current);
            currentToll += nodes[current];

            if (current == end)
            {
                results.push_back({currentPath, currentToll});
            }
            else
            {
                for (const auto &neighbor : edges[current])
                {
                    char nextNode = neighbor.first;
                    if (!visited[nextNode])
                    {
                        dfs(nextNode, currentToll);
                    }
                }
            }

            visited[current] = false;
            currentPath.pop_back();
        };

        dfs(start, 0);

        if (results.empty())
        {
            std::cout << "No route from " << start << " to " << end << std::endl;
            return;
        }

        for (size_t i = 0; i < results.size(); ++i)
        {
            const auto &[path, toll] = results[i];
            std::cout << "Route " << (i + 1) << ": ";
            for (char node : path)
            {
                std::cout << node;
                if (node != path.back())
                    std::cout << " => ";
            }
            std::cout << ", Toll: " << toll << std::endl;
        }
    }

    void leastTollFeePath(char start, char end)
    {
        std::map<char, int> tollCost;
        std::map<char, char> prev;

        // Initialize toll cost for each node
        for (const auto &pair : nodes)
        {
            tollCost[pair.first] = std::numeric_limits<int>::max();
            prev[pair.first] = '\0';
        }
        tollCost[start] = 0; 

        using P = std::pair<int, char>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
        pq.push({tollCost[start], start});

        while (!pq.empty())
        {
            int currToll = pq.top().first;
            char u = pq.top().second;
            pq.pop();

            if (u == end)
                break;

            for (const auto &neighbor : edges[u])
            {
                char v = neighbor.first;
                int tollFee = nodes[v];
                int alt = currToll + tollFee;

                if (alt < tollCost[v])
                {
                    tollCost[v] = alt;
                    prev[v] = u;
                    pq.push({alt, v});
                }
            }
        }

        if (tollCost[end] == std::numeric_limits<int>::max())
        {
            std::cout << "No path from " << start << " to " << end << std::endl;
            return;
        }

        // build path:
        std::vector<char> path;
        for (char at = end; at != '\0'; at = prev[at])
        {
            path.push_back(at);
        }

        // Calculate total distance along the path
        int totalDistance = 0;
        for (size_t i = path.size() - 1; i > 0; --i)
        {
            char from = path[i];
            char to = path[i - 1];
            // Find the distance between 'from' and 'to'
            for (const auto &neighbor : edges[from])
            {
                if (neighbor.first == to)
                {
                    totalDistance += neighbor.second;
                    break;
                }
            }
        }

        std::cout << "Least total toll fee: " << tollCost[end];
        std::cout << ". Path: ";
        for (auto it = path.rbegin(); it != path.rend(); ++it)
        {
            std::cout << *it;
            if (it + 1 != path.rend())
                std::cout << "=>";
        }
        std::cout << ". Total distance: " << totalDistance << std::endl;
    }
};

int main()
{
    Graph g;

    g.addNode('A', 0);
    g.addNode('B', 2);
    g.addNode('C', 3);
    g.addNode('D', 2);
    g.addNode('E', 5);

    g.addEdge('A', 'C', 8);
    g.addEdge('A', 'B', 4);
    g.addEdge('B', 'C', 2);
    g.addEdge('C', 'D', 3);
    g.addEdge('B', 'D', 5);
    g.addEdge('C', 'E', 6);
    g.addEdge('D', 'E', 2);
    g.allRoutesWithTollFee('A', 'E');
    g.dijkstra('A', 'E');
    g.leastTollFeePath('A', 'E');

    return 0;
}