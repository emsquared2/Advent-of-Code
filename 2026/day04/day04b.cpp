#include <fstream>
#include <iostream>
#include <string>

std::size_t shortetst_pattern(const std::string &s) {
  for (std::size_t p = 1; p < s.length(); ++p) {
    std::string pattern(p, '?');
    bool ok = true;
    for (std::size_t i = 0; i < s.length() && ok; ++i) {
      if (s[i] == '?')
        continue;
      char &c = pattern[i % p];
      if (c == '?')
        c = s[i];
      else if (c != s[i])
        ok = false;
    }
    if (ok)
      return p;
  }
  return s.length();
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

  std::string barcode{};
  std::string line{};

  while (std::getline(file, line)) {
    barcode += line;
  }

  std::cout << "The total number of required instructions is "
            << shortetst_pattern(barcode) << std::endl;
  return 0;
}