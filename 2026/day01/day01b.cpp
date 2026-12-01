#include <cstddef>
#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <file_path>\n";
    return 1;
  }

  std::ifstream file(argv[1]);
  if (!file) {
    std::cerr << "Error: Could not open the file.\n";
    return 1;
  }

  std::unordered_map<long, long> counts;
  for (long id; file >> id;) {
    ++counts[id];
  }

  using Entry = std::pair<long, long>; // {count, id}
  std::priority_queue<Entry, std::vector<Entry>> max_heap;

  for (const auto &[id, count] : counts) {
    const Entry entry{count, id};
    if (max_heap.size() < 3) {
      max_heap.push(entry);
    } else if (entry.first < max_heap.top().first) {
      max_heap.pop();
      max_heap.push(entry);
    }
  }

  long product = 1;
  while (!max_heap.empty()) {
    product *= max_heap.top().second;
    max_heap.pop();
  }

  std::cout << "The product of the 3 least common ids is " << product << '\n';
}