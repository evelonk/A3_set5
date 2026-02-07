#include <unordered_set>
#include <string>
#include <vector>
#include <fstream>
#include <map>
#include <cmath>
#include "part1.h"
// #include "HyperLogLog.h"
#include "HyperLogLogProMax.h"

int realData(const std::vector<std::string>& stream) {
  std::unordered_set<std::string> s;
  for (const auto& x : stream) {
    s.insert(x);
  }
  return s.size();
}

void write_stats(const std::map<double, std::vector<double>>& values_by_t) {
  // std::ofstream st("stats.csv");
  std::ofstream st("stats_promax.csv");
  st << "t,mean_N,std_N\n";

  for (const auto& it : values_by_t) {
    double t = it.first;
    const std::vector<double>& v = it.second;

    double sum = 0.0;
    for (double x : v)
      sum += x;
    double mean = sum / v.size();

    double var = 0.0;
    for (double x : v) {
      double d = x - mean;
      var += d * d;
    }
    var /= v.size();
    double stdev = std::sqrt(var);

    st << t << "," << mean << "," << stdev << "\n";
  }

  st.close();
}

void run_experiment(int stream_id, const std::vector<std::string>& stream, HashFuncGen& hash, int B, std::ofstream& out,
                    std::map<double, std::vector<double>>& values_by_t) {
  int n = stream.size();
  // HyperLogLog hll(B);
  HyperLogLogProMax hll(B);

  int step = n / 20;
  if (step == 0)
    step = 1;

  for (int i = 1; i <= n; ++i) {
    uint32_t h = hash.hash(stream[i - 1]);
    hll.add(h);

    if (i % step == 0) {
      double t = double(i) / n;
      std::vector<std::string> prefix(stream.begin(), stream.begin() + i);

      int F0 = realData(prefix);
      double N = hll.estimate();

      out << stream_id << "," << t << "," << F0 << "," << N << "\n";

      values_by_t[t].push_back(N);
    }
  }
}

int main() {
  RandomStreamGen gen1(10000, 20);
  RandomStreamGen gen2(10000, 44);
  RandomStreamGen gen3(10000, 71);
  RandomStreamGen gen4(10000, 98);

  HashFuncGen hash(16777619);
  int B = 10;

  // std::ofstream out("results.csv");
  std::ofstream out("results_promax.csv");
  out << "stream_id,t,F0_exact,N_est\n";

  std::map<double, std::vector<double>> values_by_t;

  run_experiment(1, gen1.get(1.0), hash, B, out, values_by_t);
  run_experiment(2, gen2.get(1.0), hash, B, out, values_by_t);
  run_experiment(3, gen3.get(1.0), hash, B, out, values_by_t);
  run_experiment(4, gen4.get(1.0), hash, B, out, values_by_t);

  out.close();

  write_stats(values_by_t);

  return 0;
}
