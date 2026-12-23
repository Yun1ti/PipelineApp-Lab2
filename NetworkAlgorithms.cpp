#include "PipelineNetwork.h"

#include <limits>
#include <queue>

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
