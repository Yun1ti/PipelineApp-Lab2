#include "InputReader.h"

InputReader::InputReader(std::istream& inputStream, bool echo)
    : input(inputStream), echoInput(echo)
{
}

bool InputReader::StartLogging(const std::string& logFileName)
{
    log.open(logFileName, std::ios::trunc);
    return log.is_open();
}

std::string InputReader::ReadLine()
{
    std::string line;
    if (!ReadLineFromStream(input, line))
        throw InputClosedError();
    if (echoInput)
        std::cout << line << "\n";
    if (log.is_open())
        log << line << std::endl;
    return line;
}

std::string InputReader::ReadNonEmptyLine(const std::string& prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::string line = ReadLine();
        if (!ContainsOnlySpaces(line))
            return line;
        std::cout << "Error: value cannot be empty.\n";
    }
}

bool InputReader::ReadYesNo(const std::string& prompt)
{
    return ReadNumber(prompt + " (1 - yes, 0 - no): ", 0, 1) == 1;
}

std::vector<int> InputReader::ReadIntList(const std::string& prompt)
{
    while (true)
    {
        std::cout << prompt;
        std::istringstream stream(ReadLine());
        std::vector<int> numbers;
        std::string token;
        while (stream >> token)
        {
            int id;
            if (!TryParseNumber(token, id) || id <= 0)
            {
                numbers.clear();
                break;
            }
            numbers.push_back(id);
        }
        if (!numbers.empty())
            return numbers;
        std::cout << "Error: enter one or more integers separated by spaces.\n";
    }
}
