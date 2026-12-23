#pragma once

#include "CompressorStation.h"
#include "ObjectRegistry.h"
#include "Pipe.h"

#include <map>
#include <string>
#include <vector>

struct Connection
{
    int from;
    int to;
};

struct Route
{
    std::vector<int> stations;
    double lengthKm = 0;
};

enum class LoadResult
{
    SUCCESS,
    CANNOT_OPEN,
    CORRUPTED
};

class PipelineNetwork
{
public:
    ObjectRegistry<Pipe>& Pipes();
    const ObjectRegistry<Pipe>& Pipes() const;
    ObjectRegistry<CompressorStation>& Stations();
    const ObjectRegistry<CompressorStation>& Stations() const;
    bool IsEmpty() const;

    const std::map<int, Connection>& GetConnections() const;
    int FindFreePipe(int diameter) const;
    bool Connect(int pipeId, Connection ends);
    bool Disconnect(int pipeId);
    void RemovePipe(int id);
    void RemoveStation(int id);
    std::vector<int> TopologicalSort() const;
    long long MaxFlow(int source, int sink) const;
    Route ShortestPath(int source, int target) const;

    bool SaveToFile(const std::string& fileName) const;
    LoadResult LoadFromFile(const std::string& fileName);

private:
    ObjectRegistry<Pipe> pipes;
    ObjectRegistry<CompressorStation> stations;
    std::map<int, Connection> connections;
};
