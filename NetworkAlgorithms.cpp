#include "PipelineNetwork.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <utility>

std::vector<int> PipelineNetwork::TopologicalSort() const
{
    std::map<int, std::vector<int>> outgoing;
    std::map<int, int> inDegree;
    for (const auto& [id, station] : stations.GetAll())
        inDegree[id] = 0;

    for (const auto& [pipeId, ends] : connections)
    {
        outgoing[ends.from].push_back(ends.to);
        ++inDegree[ends.to];
    }

    std::queue<int> ready;
    for (const auto& [id, degree] : inDegree)
        if (degree == 0)
            ready.push(id);

    std::vector<int> order;
    while (!ready.empty())
    {
        int from = ready.front();
        ready.pop();
        order.push_back(from);
        for (int to : outgoing[from])
            if (--inDegree[to] == 0)
                ready.push(to);
    }
    if (order.size() != inDegree.size())
        return {};
    return order;
}

using Capacities = std::map<int, std::map<int, long long>>;

static bool FindPath(const Capacities& residual, int source, int sink, std::map<int, int>& parent)
{
    std::queue<int> queue;
    queue.push(source);
    parent.clear();
    parent[source] = source;
    while (!queue.empty())
    {
        int from = queue.front();
        queue.pop();
        auto edges = residual.find(from);
        if (edges == residual.end())
            continue;
        for (const auto& [to, capacity] : edges->second)
        {
            if (capacity <= 0 || parent.count(to))
                continue;
            parent[to] = from;
            if (to == sink)
                return true;
            queue.push(to);
        }
    }
    return false;
}

long long PipelineNetwork::MaxFlow(int source, int sink) const
{
    if (source == sink)
        return 0;

    Capacities residual;
    for (const auto& [id, ends] : connections)
        residual[ends.from][ends.to] += pipes.GetAll().at(id).Capacity();

    long long flow = 0;
    std::map<int, int> parent;
    while (FindPath(residual, source, sink, parent))
    {
        long long extra = std::numeric_limits<long long>::max();
        for (int v = sink; v != source; v = parent[v])
            extra = std::min(extra, residual[parent[v]][v]);

        for (int v = sink; v != source; v = parent[v])
        {
            int u = parent[v];
            residual[u][v] -= extra;
            residual[v][u] += extra;
        }
        flow += extra;
    }
    return flow;
}

Route PipelineNetwork::ShortestPath(int source, int target) const
{
    if (!stations.Contains(source) || !stations.Contains(target))
        return {};

    std::map<int, std::vector<std::pair<int, double>>> outgoing;
    for (const auto& [id, ends] : connections)
        outgoing[ends.from].emplace_back(ends.to, pipes.GetAll().at(id).Weight());

    std::map<int, double> distance;
    std::map<int, int> previous;
    for (const auto& [id, station] : stations.GetAll())
        distance[id] = std::numeric_limits<double>::infinity();

    using Step = std::pair<double, int>;
    std::priority_queue<Step, std::vector<Step>, std::greater<Step>> queue;
    distance[source] = 0;
    queue.emplace(0, source);
    while (!queue.empty())
    {
        auto [length, from] = queue.top();
        queue.pop();
        if (length > distance[from])
            continue;
        if (from == target)
            break;

        for (const auto& [to, weight] : outgoing[from])
        {
            double candidate = length + weight;
            if (candidate < distance[to])
            {
                distance[to] = candidate;
                previous[to] = from;
                queue.emplace(candidate, to);
            }
        }
    }

    if (distance[target] == std::numeric_limits<double>::infinity())
        return {};

    Route route;
    route.lengthKm = distance[target];
    for (int v = target; v != source; v = previous.at(v))
        route.stations.push_back(v);
    route.stations.push_back(source);
    std::reverse(route.stations.begin(), route.stations.end());
    return route;
}
