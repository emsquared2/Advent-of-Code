#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <file_path>" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file)
    {
        std::cerr << "Error: Could not open file.\n";
        return 1;
    }

    std::string line;
    std::unordered_map<std::string, std::vector<std::string>> graph;
    while (std::getline(file, line))
    {
        auto pos = line.find(':');
        std::string source = line.substr(0, pos);

        std::istringstream iss(line.substr(pos + 1));
        std::string dest;
        while (iss >> dest)
            graph[source].push_back(dest);
    }

    int paths = 0;

    std::function<void(const std::string &)> dfs = [&](const std::string &node)
    {
        if (node == "out")
        {
            paths++;
            return;
        }
        for (const auto &neighbor : graph[node])
        {
            dfs(neighbor);
        }
    };

    dfs("you");

    std::cout << paths << std::endl;

    return 0;
}