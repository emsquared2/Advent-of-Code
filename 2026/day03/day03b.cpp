#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cerr << "Usage " << argv[0] << " file_path\n";
    return 1;
  }

  std::ifstream file(argv[1]);
  if (!file) {
    std::cerr << "Error: Could not open the file.\n";
    return 1;
  }

  std::string line{};
  std::vector<std::string> grid;
  while (std::getline(file, line)) {
    grid.push_back(line);
  }

  int squares{0};
  int rows = grid.size();
  int cols = grid[0].length();

  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      if (grid[r][c] != '#')
        continue;

      // a <= c keeps corner 4 inside the left edge
      for (int a = 0; a <= c && r + a < rows; ++a) {
        for (int b = 1; r + a + b < rows && c + b < cols; ++b) {
          if (grid[r + a][c + b] == '#' && grid[r + a + b][c + b - a] == '#' &&
              grid[r + b][c - a] == '#')
            ++squares;
        }
      }
    }
  }

  std::cout << "The map contains " << squares << " squares\n";
  return 0;
}