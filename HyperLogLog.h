#include <cstdint>
#include <vector>
#include <cmath>

int rho(uint32_t x, int max_bits) {
  int r = 1;
  for (int i = 0; i < max_bits; ++i) {
    if ((x >> (31 - i)) & 1) {
      break;
    }
    r++;
  }
  return r;
}

class HyperLogLog {
 private:
  int B;
  int k;
  std::vector<int> K;

 public:
  HyperLogLog(int B_) : B(B_), k(1 << B_), K(k, 0) {
  }

  void add(uint32_t h) {
    uint32_t idx = h >> (32 - B);
    uint32_t w = h << B;
    int r = rho(w, 32 - B);
    if (r > K[idx])
      K[idx] = r;
  }

  double estimate() const {
    double Z = 0.0;
    for (int i = 0; i < k; ++i) {
      Z += std::pow(2.0, -K[i]);
    }

    double al;
    if (k == 16)
      al = 0.673;
    else if (k == 32)
      al = 0.697;
    else if (k == 64)
      al = 0.709;
    else
      al = 0.7213 / (1.0 + 1.079 / k);

    return al * k * k / Z;
  }
};
