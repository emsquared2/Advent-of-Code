#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <functional>

struct State
{
    std::string node;
    bool dac;
    bool fft;

    bool operator==(const State &other) const
    {
        return node == other.node && dac == other.dac && fft == other.fft;
    }
};

struct StateHash
{
    size_t operator()(const State &s) const
    {
        return std::hash<std::string>()(s.node) ^ (s.dac << 1) ^ (s.fft << 2);
    }
};

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <file_path>\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file)
    {
        std::cerr << "Error: Could not open file.\n";
        return 1;
    }

    std::unordered_map<std::string, std::vector<std::string>> graph;
    std::string line;

    while (std::getline(file, line))
    {
        auto pos = line.find(':');
        if (pos == std::string::npos)
            continue;

        std::string source = line.substr(0, pos);
        std::istringstream iss(line.substr(pos + 1));

        std::string dest;
        while (iss >> dest)
            graph[source].push_back(dest);
    }

    std::unordered_set<std::string> visited;
    std::unordered_map<State, long long, StateHash> memo;

    std::function<long long(const std::string &, bool, bool)> dfs =
        [&](const std::string &node, bool dac, bool fft) -> long long
    {
        if (node == "dac")
            dac = true;
        if (node == "fft")
            fft = true;

        if (node == "out")
            return (dac && fft) ? 1LL : 0LL;

        State state{node, dac, fft};
        if (memo.count(state))
            return memo[state];

        if (visited.count(node))
            return 0; // avoid cycles

        visited.insert(node);

        long long total = 0;
        auto it = graph.find(node);
        if (it != graph.end())
        {
            for (const auto &neighbor : it->second)
                total += dfs(neighbor, dac, fft);
        }

        visited.erase(node);
        memo[state] = total;
        return total;
    };

    std::cout << dfs("svr", false, false) << '\n';
    return 0;
}
