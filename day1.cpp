#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Rotation {
  char direction;  // 'L' or 'R'
  int distance;
};

std::vector<Rotation> parseInput(const std::string& input) {
  std::vector<Rotation> rotations;
  std::ifstream file(input);
  std::string line;

  while (std::getline(file, line)) {
    char direction = line[0];
    int distance = std::stoi(line.substr(1));
    rotations.push_back({direction, distance});
  }

  file.close();
  return rotations;
}

// part 1 - when position is exactly 0

// int solve(const std::string& input) {
//   std::vector<Rotation> rotations = parseInput(input);

//   int dialPosition = 50;  // Starting at position 50
//   int pwCounter = 0;

//   for (const auto& rotation : rotations) {
//     if (rotation.direction == 'L') {
//       dialPosition -= rotation.distance;
//     } else {
//       dialPosition += rotation.distance;
//     }

//     dialPosition = (dialPosition + 100) % 100;  // Wrap around 0-99

//     if (dialPosition == 0) {
//       pwCounter++;
//     }
//   }
//   return pwCounter;
// }

// part 2 - when position passes 0 at any time

int solve(const std::string& input) {
  std::vector<Rotation> rotations = parseInput(input);
  int dialPosition = 50;
  int pwCounter = 0;

  for (const auto& rotation : rotations) {
    int step = (rotation.direction == 'L') ? -1 : 1;

    for (int i = 0; i < rotation.distance; ++i) {
      dialPosition += step;
      dialPosition = (dialPosition + 100) % 100;  // Wrap around 0-99

      if (dialPosition == 0) {
        pwCounter++;
      }
    }
  }
  return pwCounter;
}

int main() {
  int password = solve("day1.txt");
  std::cout << password << std::endl;
  return 0;
}