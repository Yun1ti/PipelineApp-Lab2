#include "Pipe.h"

#include <algorithm>
#include <array>
#include <climits>
#include <cmath>
#include <iomanip>
#include <limits>

const double MIN_LENGTH_KM = 0.001;
const double MAX_LENGTH_KM = 10000.0;
constexpr std::array<int, 4> diameters = {500, 700, 1000, 1400};

static bool IsValidDiameter(int diameter)
{
    return std::find(diameters.begin(), diameters.end(), diameter) != diameters.end();
}

Pipe::Pipe(int pipeId) : id(pipeId)
{
}

int Pipe::GetId() const
{
    return id;
}

const std::string& Pipe::GetKilometerMark() const
{
    return kilometerMark;
}

bool Pipe::IsUnderRepair() const
{
    return underRepair;
}

void Pipe::SetUnderRepair(bool isUnderRepair)
{
    underRepair = isUnderRepair;
}

int Pipe::GetDiameter() const
{
    return diameterMm;
}

long long Pipe::Capacity() const
{
    if (underRepair)
        return 0;
    const double diameterM = diameterMm / 1000.0;
    const double lengthM = lengthKm * 1000.0;
    const double scale = 100000.0;
    return std::llround(scale * std::sqrt(std::pow(diameterM, 5) / lengthM));
}

double Pipe::Weight() const
{
    return underRepair ? std::numeric_limits<double>::infinity() : lengthKm;
}

int Pipe::ReadDiameter(InputReader& reader)
{
    while (true)
    {
        int diameter = reader.ReadNumber("Diameter, mm (500, 700, 1000, 1400): ",
                                         diameters.front(), diameters.back());
        if (IsValidDiameter(diameter))
            return diameter;
        std::cout << "Invalid diameter.\n";
    }
}

void Pipe::ReadFromConsole(InputReader& reader, int diameter)
{
    kilometerMark = reader.ReadNonEmptyLine("Kilometer mark (name): ");
    lengthKm = reader.ReadNumber("Length, km: ", MIN_LENGTH_KM, MAX_LENGTH_KM);
    diameterMm = diameter == 0 ? ReadDiameter(reader) : diameter;
    underRepair = reader.ReadYesNo("Is the pipe under repair?");
}

void Pipe::SaveTo(std::ostream& stream) const
{
    stream << std::setprecision(std::numeric_limits<double>::max_digits10)
           << id << "\n"
           << kilometerMark << "\n"
           << lengthKm << "\n"
           << diameterMm << "\n"
           << underRepair << "\n";
}

bool Pipe::LoadFrom(std::istream& stream, Pipe& pipe)
{
    Pipe loadedPipe;
    int repairFlag = 0;
    if (!ReadNumberFromStream(stream, loadedPipe.id, 1, INT_MAX)
        || !ReadNonEmptyLineFromStream(stream, loadedPipe.kilometerMark)
        || !ReadNumberFromStream(stream, loadedPipe.lengthKm, MIN_LENGTH_KM, MAX_LENGTH_KM)
        || !ReadNumberFromStream(stream, loadedPipe.diameterMm, diameters.front(), diameters.back())
        || !IsValidDiameter(loadedPipe.diameterMm)
        || !ReadNumberFromStream(stream, repairFlag, 0, 1))
        return false;
    loadedPipe.underRepair = repairFlag == 1;
    pipe = loadedPipe;
    return true;
}

std::ostream& operator<<(std::ostream& stream, const Pipe& pipe)
{
    return stream << "Pipe #" << pipe.id
                  << " | mark: " << pipe.kilometerMark
                  << " | length: " << pipe.lengthKm << " km"
                  << " | diameter: " << pipe.diameterMm << " mm"
                  << " | " << (pipe.underRepair ? "under repair" : "in operation");
}
