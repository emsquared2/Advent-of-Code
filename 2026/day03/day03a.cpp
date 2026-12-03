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

      // d is the distance between corners
      for (int d = 1; r + d < rows && c + d < cols; ++d) {
        if (grid[r][c + d] == '#' && grid[r + d][c] == '#' &&
            grid[r + d][c + d] == '#')
          ++squares;
      }
    }
  }

  std::cout << "The map contains " << squares << " squares\n";
  return 0;
}