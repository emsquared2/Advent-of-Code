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

  long distance = 0;
  Color prev = Red;
  for (char c; file >> c;) {
    Color curr = color_from_char(c);
    distance += (curr - prev + ColorCount - 1) % ColorCount + 1;
    prev = curr;
  }

  std::cout << "The total distance is " << distance << std::endl;
  return 0;
}