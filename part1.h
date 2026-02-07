#include <iostream>
#include <vector>
#include <random>
#include <string>
#include <cstdint>

class RandomStreamGen {
 private:
  std::vector<std::string> stream;

 public:
  RandomStreamGen(int n, int seed) {
    std::mt19937 gen(seed);
    std::string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";

    std::uniform_int_distribution<int> len_dist(1, 30);
    std::uniform_int_distribution<int> char_dist(0, chars.size() - 1);

    for (int i = 0; i < n; ++i) {
      int len = len_dist(gen);
      std::string s;
      for (int j = 0; j < len; ++j) {
        s += chars[char_dist(gen)];
      }
      stream.push_back(s);
    }
  }

  std::vector<std::string> get(double t) {
    int k = static_cast<int>(t * stream.size());
    return std::vector<std::string>(stream.begin(), stream.begin() + k);
  }
};

class HashFuncGen {
 private:
  uint32_t p = 16777619;

 public:
  uint32_t hash(const std::string& s) {
    uint32_t h = 0;
    for (char c : s) {
      h = h * p + static_cast<uint32_t>(c);
    }
    return h;
  }
};
