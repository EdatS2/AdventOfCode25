#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>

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

int partA(std::vector<int> vec) {
  auto max = std::max_element(vec.begin(), vec.end() - 1);
  auto max2 = std::max_element(max + 1, vec.end());
  std::cout << "Max: " << *max << " Max2: " << *max2 << std::endl;
  int num = (*max) * 10 + *max2;

  return num;
}

long int partB(std::vector<int> vec, int num_length) {
  long int num = 0;
  num_length--;
  for (auto max_iter = std::max_element(vec.begin(), vec.end() - num_length);
       num_length >= 0;
       max_iter = std::max_element(max_iter + 1, vec.end() - num_length)) {
    num += *max_iter * pow(10, num_length);
    num_length--;
  }
  std::cout << "Num: " << num << std::endl;
  return num;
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
  std::fstream filein(input, std::ios::in);
  if (filein.fail()) {
    std::cout << "couldn't open file" << std::endl;
    return -1;
  }

  std::vector<std::vector<int>> input_data;
  // input splitter
  std::string line;
  while (getline(filein, line)) {
    std::vector<int> line_vec;
    for (auto chr : line) {
      line_vec.push_back(chr - '0');
    }
    input_data.push_back(line_vec);
  }
  long int sum = 0;
  int line_iter = 0;
  for (auto line_data : input_data) {
    std::cout << line_iter << ":\t";
    line_iter++;
    sum += partB(line_data, 12);
  }
  std::cout << "Total joltage: " << sum << std::endl;
}
