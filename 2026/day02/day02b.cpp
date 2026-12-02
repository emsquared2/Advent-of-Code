#include <array>
#include <fstream>
#include <iostream>

enum Color { Red, Orange, Yellow, Green, Blue, Violet, ColorCount };

Color color_from_char(const char symbol) {
  switch (symbol) {
  case 'r':
    return Red;
  case 'o':
    return Orange;
  case 'y':
    return Yellow;
  case 'g':
    return Green;
  case 'b':
    return Blue;
  case 'v':
    return Violet;
  default:
    return ColorCount;
  }
}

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

  std::array<int, ColorCount> remaining{};
  int instructions_left = 0;

  for (char c; file >> c;) {
    const Color color = color_from_char(c);

    ++remaining[color];
    ++instructions_left;
  }

  long distance = 0;
  int current_color = Red;
  while (instructions_left > 0) {
    // Try the longest move first: 6 steps (same color), then 5, down to 1.
    for (int steps = ColorCount; steps >= 1; --steps) {
      const int next_color = (current_color + steps) % ColorCount;
      if (remaining[next_color] > 0) {
        --remaining[next_color];
        --instructions_left;
        distance += steps;
        current_color = next_color;
        break;
      }
    }
  }

  std::cout << "The total distance is " << distance << std::endl;
  return 0;
}