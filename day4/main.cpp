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

void Transform(std::vector<std::vector<int>> &input, int rolls) {
  using namespace std;
  vector<vector<int>> orig_input(input);

  for (int i = 0; i < input.size(); i++) {
    for (int j = 0; j < input[0].size(); j++) {
      int new_val = 0;
      if (orig_input[i][j]) {
        if (j > 0) {
          // left
          new_val += orig_input[i][j - 1];
        }
        if (j < orig_input[0].size() - 1) {
          // right
          new_val += orig_input[i][j + 1];
        }

        if (j > 0 && i > 0) {
          // topleft
          new_val += orig_input[i - 1][j - 1];
        }
        if (j < orig_input[0].size() - 1 && i > 0) {
          // topright
          new_val += orig_input[i - 1][j + 1];
        }
        if (j > 0 && i < orig_input.size() - 1) {
          // bottomleft
          new_val += orig_input[i + 1][j - 1];
        }
        if (j < orig_input[0].size() - 1 && i < input.size() - 1) {
          // bottomright
          new_val += orig_input[i + 1][j + 1];
        }

        if (i > 0) {
          // top
          new_val += orig_input[i - 1][j];
        }
        if (i < orig_input.size() - 1) {
          // bottom
          new_val += orig_input[i + 1][j];
        }
        if (new_val < rolls) {
          input[i][j] = 1;
        } else {
          input[i][j] = 0;
        }
      }
    }
  }
}

int TransformB(std::vector<std::vector<int>> &input, int rolls) {
  using namespace std;
  int removed = 0;
  vector<vector<int>> orig_input(input);

  for (int i = 0; i < input.size(); i++) {
    for (int j = 0; j < input[0].size(); j++) {
      int new_val = 0;
      if (orig_input[i][j]) {
        if (j > 0) {
          // left
          new_val += orig_input[i][j - 1];
        }
        if (j < orig_input[0].size() - 1) {
          // right
          new_val += orig_input[i][j + 1];
        }

        if (j > 0 && i > 0) {
          // topleft
          new_val += orig_input[i - 1][j - 1];
        }
        if (j < orig_input[0].size() - 1 && i > 0) {
          // topright
          new_val += orig_input[i - 1][j + 1];
        }
        if (j > 0 && i < orig_input.size() - 1) {
          // bottomleft
          new_val += orig_input[i + 1][j - 1];
        }
        if (j < orig_input[0].size() - 1 && i < input.size() - 1) {
          // bottomright
          new_val += orig_input[i + 1][j + 1];
        }

        if (i > 0) {
          // top
          new_val += orig_input[i - 1][j];
        }
        if (i < orig_input.size() - 1) {
          // bottom
          new_val += orig_input[i + 1][j];
        }
        if (new_val < rolls) {
          input[i][j] = 0;
          removed++;
        } 
      }
    }
  }
  return removed;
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
      line_vec.push_back(chr == '@' ? 1 : 0);
    }
    input_data.push_back(line_vec);
  }

  int sum = 0;
  while (1) {
    int removed = TransformB(input_data, 4);
    sum += removed;
    
    std::cout << "Can reach " << removed << "rolls\n";
    if (removed == 0) {
        std::cout << "reached stopping condition, total removed: " << sum<<  std::endl;
        break;
    }
  }
}
