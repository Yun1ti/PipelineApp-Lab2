#include "PipelineNetwork.h"

#include <climits>
#include <fstream>

namespace
{
    const std::string PIPE_TAG = "PIPE";
    const std::string STATION_TAG = "STATION";
    const std::string CONNECTION_TAG = "CONNECTION";

    template <typename T>
    void SaveRegistry(std::ostream& stream, const ObjectRegistry<T>& registry, const std::string& tag)
    {
        for (const auto& [id, object] : registry.GetAll())
        {
            stream << tag << "\n";
            object.SaveTo(stream);
        }
    }

    template <typename T>
    bool LoadObject(std::istream& stream, ObjectRegistry<T>& registry)
    {
        T object;
        return T::LoadFrom(stream, object) && registry.Insert(object);
    }
}

ObjectRegistry<Pipe>& PipelineNetwork::Pipes()
{
    return pipes;
}

const ObjectRegistry<Pipe>& PipelineNetwork::Pipes() const
{
    return pipes;
}

ObjectRegistry<CompressorStation>& PipelineNetwork::Stations()
{
    return stations;
}

const ObjectRegistry<CompressorStation>& PipelineNetwork::Stations() const
{
    return stations;
}

bool PipelineNetwork::IsEmpty() const
{
    return pipes.IsEmpty() && stations.IsEmpty();
}

const std::map<int, Connection>& PipelineNetwork::GetConnections() const
{
    return connections;
}

int PipelineNetwork::FindFreePipe(int diameter) const
{
    for (const auto& [id, pipe] : pipes.GetAll())
        if (pipe.GetDiameter() == diameter && !connections.count(id))
            return id;
    return 0;
}

bool PipelineNetwork::Connect(int pipeId, Connection ends)
{
    if (!pipes.Contains(pipeId) || ends.from == ends.to
        || !stations.Contains(ends.from) || !stations.Contains(ends.to))
        return false;
    return connections.emplace(pipeId, ends).second;
}

bool PipelineNetwork::Disconnect(int pipeId)
{
    return connections.erase(pipeId) != 0;
}

void PipelineNetwork::RemovePipe(int id)
{
    Disconnect(id);
    pipes.Remove(id);
}

void PipelineNetwork::RemoveStation(int id)
{
    for (auto it = connections.begin(); it != connections.end(); )
    {
        if (it->second.from == id || it->second.to == id)
            it = connections.erase(it);
        else
            ++it;
    }
    stations.Remove(id);
}

bool PipelineNetwork::SaveToFile(const std::string& fileName) const
{
    std::ofstream file(fileName);
    if (!file)
        return false;
    SaveRegistry(file, pipes, PIPE_TAG);
    SaveRegistry(file, stations, STATION_TAG);
    for (const auto& [id, ends] : connections)
        file << CONNECTION_TAG << '\n' << id << '\n' << ends.from << '\n' << ends.to << '\n';
    file.close();
    return static_cast<bool>(file);
}

LoadResult PipelineNetwork::LoadFromFile(const std::string& fileName)
{
    std::ifstream file(fileName);
    if (!file)
        return LoadResult::CANNOT_OPEN;

    PipelineNetwork loadedNetwork;
    std::string tag;
    while (ReadLineFromStream(file, tag))
    {
        if (ContainsOnlySpaces(tag))
            continue;
        bool isLoaded = false;
        if (tag == PIPE_TAG)
            isLoaded = LoadObject(file, loadedNetwork.pipes);
        else if (tag == STATION_TAG)
            isLoaded = LoadObject(file, loadedNetwork.stations);
        else if (tag == CONNECTION_TAG)
        {
            int pipeId;
            Connection ends;
            isLoaded = ReadNumberFromStream(file, pipeId, 1, INT_MAX)
                       && ReadNumberFromStream(file, ends.from, 1, INT_MAX)
                       && ReadNumberFromStream(file, ends.to, 1, INT_MAX)
                       && loadedNetwork.Connect(pipeId, ends);
        }
        if (!isLoaded)
            return LoadResult::CORRUPTED;
    }
    if (file.bad() || loadedNetwork.IsEmpty())
        return LoadResult::CORRUPTED;
    *this = std::move(loadedNetwork);
    return LoadResult::SUCCESS;
}
