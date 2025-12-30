#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

/*
 * Recursively extrapolates the next value of a sequence
 * using finite differences.
 *
 * Example:
 *   0 3 6 9
 *   differences -> 3 3 3
 *   differences -> 0 0
 *
 * Base case: all differences are zero → return 0
 */

int extrapolatePrevious(const std::vector<int> &sequence)
{
    // If the sequence is too small, nothing to extrapolate
    if (sequence.size() <= 1)
        return 0;

    std::vector<int> diffs;
    diffs.reserve(sequence.size() - 1);

    bool allZero = true;

    // Compute finite differences and check if all are zero
    for (size_t i = 1; i < sequence.size(); ++i)
    {
        int diff = sequence[i] - sequence[i - 1];
        diffs.push_back(diff);
        if (diff != 0)
            allZero = false;
    }

    // Base case: constant differences → previous diff is 0
    if (allZero)
        return sequence.front();

    // Recursive step: previous value = first value - previous difference
    return sequence.front() - extrapolatePrevious(diffs);
}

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

    long long totalSum = 0;
    std::string line;

    // Process file line by line
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::vector<int> numbers;
        int value;

        // Parse integers from the line
        while (iss >> value)
            numbers.push_back(value);

        // Extrapolate and accumulate
        totalSum += extrapolatePrevious(numbers);
    }

    std::cout << totalSum << '\n';
    return 0;
}