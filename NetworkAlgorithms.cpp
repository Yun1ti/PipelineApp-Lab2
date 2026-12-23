#include "PipelineNetwork.h"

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
