#include <cstdint>
#include <vector>
#include <cmath>

int rho(uint32_t x, int max_bits) {
  int r = 1;
  for (int i = 0; i < max_bits; ++i) {
    if ((x >> (31 - i)) & 1)
      break;
    r++;
  }
  return r;
}

class HyperLogLogProMax {
 private:
  int B;
  int k;
  std::vector<int> K;

  double alpha() const {
    if (k == 16) {
      return 0.673;
    }
    if (k == 32) {
      return 0.697;
    }
    if (k == 64) {
      return 0.709;
    }
    return 0.7213 / (1 + 1.079 / k);
  }

  double rawEst() const {
    double Z = 0;
    for (int i = 0; i < k; ++i) {
      Z += std::pow(2, -K[i]);
    }
    return alpha() * k * k / Z;
  }

  int count_zeros() const {
    int V = 0;
    for (int i = 0; i < k; ++i) {
      if (K[i] == 0)
        V++;
    }
    return V;
  }

 public:
  HyperLogLogProMax(int B_) : B(B_), k(1 << B_), K(k, 0) {
  }

  void add(uint32_t h) {
    uint32_t idx = h >> (32 - B);
    uint32_t w = h << B;
    int r = rho(w, 32 - B);
    if (r > K[idx])
      K[idx] = r;
  }

  double estimate() const {
    double E = rawEst();
    int V = count_zeros();
    if (E <= 2 * k && V > 0) {
      return k * std::log(static_cast<double>(k) / V);
    }

    return E;
  }
};
