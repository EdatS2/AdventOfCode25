#include <fstream>
#include <iostream>
#include <string>

using namespace std;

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
  int num = 50;
  int count = 0;
  while (getline(filein, line)) {
    char RL = line[0];
    int offset = stoi(&line.c_str()[1]);
    int extra_count = 0;
    if (RL == 'R') {
      if (offset > 100) {
        extra_count += offset / 100;
        offset = offset % 100;
      }
      num += offset;
      if (num > 100) {
        extra_count += 1;
      }
      num = num % 100;
      count += extra_count;
    }
    if (RL == 'L') {
      if (offset > 100) {
        extra_count += offset / 100;
        offset = offset % 100;
      }
      num -= offset;
      // std::cout << "L " << offset << "new num: " << num << std::endl;
      if (num < 0) {
        if (num + offset != 0) {
            // std::cout << "extra counting" << std::endl;
            extra_count++;
        }
        num += 100;
      }
      count += extra_count;
    }
    // std::cout << num << std::endl;
    if (num == 0) {
      // std::cout << "Point at 0 ";
      count++;
      // std::cout << "new count : " << count << std::endl;
    }
  }
  std::cout << "Final count = " << count << std::endl;
}
