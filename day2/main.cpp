#include <fstream>
#include <iostream>
#include <string>

using namespace std;

typedef struct {
  long lower;
  long upper;
} data_t;

int frontend(int argc, char **argv) {
  if (argc != 2) {
    std::cout << "Put test or run" << std::endl;
    return -1;
  }
  std::string testing = "test";
  std::string run = "run";
  int mode = -1;
  if (testing.compare(argv[1]) || run.compare(argv[1])) {
    if (!run.compare(argv[1])) {
      std::cout << "running full input" << std::endl;
      mode = 1;
      return mode;
    }
    if (!testing.compare(argv[1])) {
      std::cout << "testing mode" << std::endl;
      mode = 2;
      return mode;
    }
    std::cout << "invalid input, either testing or run" << std::endl;
  }
  return mode;
}
long partB(long input) {
    // std::cout << "New input: " << input << std::endl;
  std::string input_str = to_string(input);
  for (int split = 1; split <= input_str.size() / 2; split++) {
    if (input_str.size() % split) {
      // we can escape as this wont be anything usefull
      continue;
    }
    bool match = true;
    auto cmp_str = input_str.substr(0, split);
    for (int cmps = 1; cmps < (input_str.size() / split); cmps++) {
      auto cmp_against_str = input_str.substr(split * cmps, split);
      if (cmp_str.compare(cmp_against_str)) {
        // the strings don't match
        // std::cout << "No match" << std::endl;
        match = false;
        break;
      }
      // get here and the full string matches
    }
    if (match) {
      std::cout << "Match: " << input << std::endl;
      return input;
    }
  }
  return 0;
}

long findDouble(data_t input) {
  long return_val = 0;
  for (long lower = input.lower; lower <= input.upper; lower++) {
    std::string lower_str = to_string(lower);
    if (!(lower_str.size() % 2)) {
      auto first_str = lower_str.substr(0, lower_str.size() / 2);
      if (!first_str.compare(
              lower_str.substr(lower_str.size() / 2, lower_str.size()))) {
        return_val += lower;
      } else {
        return_val += partB(lower);
      }
    } else {
      return_val += partB(lower);
    }
  }
  return return_val;
}

int main(int argc, char **argv) {
  int mode = frontend(argc, argv);
  if (mode < 0) {
    return mode;
  }
  std::string input = "input";
  if (mode == 2) {
    input = "test";
  }
  fstream filein(input, ios::in);
  if (filein.fail()) {
    std::cout << "couldn't open file" << std::endl;
    return -1;
  }

  std::string line;
  getline(filein, line);
  std::cout << "line of size: " << line.size() << std::endl;
  size_t last_hit = 0;
  std::vector<data_t> Data;
  // input splitter
  for (auto position = line.find_first_of(','); position < line.size();
       position = line.find_first_of(',', position + 1)) {
    // std::cout << line.substr(last_hit, position - last_hit) << std::endl;
    auto first = stol(line.substr(last_hit, position - last_hit));
    auto pos = line.substr(last_hit, position - last_hit).find('-');
    // std::cout << pos << std::endl;
    auto second =
        stol(line.substr(last_hit + pos + 1, position - pos - last_hit));
    // std::cout << "found numbers: " << first << " " << second << std::endl;

    Data.push_back({first, second});
    // increment
    last_hit = position + 1;
  }
  // std::cout << line.substr(last_hit, line.size() - last_hit) << std::endl;
  auto first = stol(line.substr(last_hit, line.size() - last_hit));
  auto pos = line.substr(last_hit, line.size() - last_hit).find('-');
  // std::cout << pos << std::endl;
  auto second =
      stol(line.substr(last_hit + pos + 1, line.size() - pos - last_hit));
  // std::cout << "found numbers: " << first << " " << second << std::endl;

  Data.push_back({first, second});
  long doubles = 0;
  for (auto tuple : Data) {
    std::cout << "In range: " << tuple.lower << " to " << tuple.upper << std::endl;
    doubles += findDouble(tuple);
  }
  std::cout << "Total double sum: " << doubles << std::endl;
}
