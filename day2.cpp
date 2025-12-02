#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Range {
  long long start;
  long long end;
};

std::vector<Range> parseInput(const std::string& input) {
  std::vector<Range> ranges;
  std::ifstream file(input);
  std::string line;

  while (std::getline(file, line)) {
    size_t currentPos = 0;
    while (currentPos < line.length()) {
      size_t commaPos = line.find(',', currentPos);
      std::string rangeStr;
      if (commaPos == std::string::npos) {
        rangeStr = line.substr(currentPos);
      } else {
        rangeStr = line.substr(currentPos, commaPos - currentPos);
      }
      if (!rangeStr.empty()) {
        size_t dashPos = rangeStr.find('-');
        long long start = std::stoll(rangeStr.substr(0, dashPos));
        long long end = std::stoll(rangeStr.substr(dashPos + 1));
        ranges.push_back({start, end});
        std::cout << "Parsed range: " << start << "-" << end << std::endl;
      }
      if (commaPos == std::string::npos) {
        break;
      }
      currentPos = commaPos + 1;
    }
  }

  file.close();
  return ranges;
}

bool isRepeatedSequence(long long num) {
  std::string s = std::to_string(num);
  size_t len = s.length();

  //   if (len % 2 != 0) return false; part 1

  for (size_t patternLen = 1; patternLen <= len / 2; ++patternLen) {
    if (len % patternLen != 0) continue;
    if (len / patternLen < 2)
      continue;  // need at least two repetitions - part 2

    std::string pattern = s.substr(0, patternLen);
    bool isRepeated = true;

    for (size_t i = patternLen; i < len; i += patternLen) {
      if (s.substr(i, patternLen) != pattern) {
        isRepeated = false;
        break;
      }
    }

    if (isRepeated) {
      return true;
    }
  }
  return false;
}

// part 1 - sum all numbers that have a sequence of numbers repeated twice
// (e.g. 11 or 2323 or 546546)
long long solve(const std::string& input) {
  auto ranges = parseInput(input);
  long long sum = 0;
  for (const auto& range : ranges) {
    for (long long num = range.start; num <= range.end; ++num) {
      if (isRepeatedSequence(num)) {
        std::cout << "Found repeated sequence number: " << num << std::endl;
        sum += num;
      }
    }
  }
  return sum;
}

int main() {
  long long out = solve("day2.txt");
  std::cout << out << std::endl;
  return 0;
}