#include "core.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

static void require(bool ok) { if (!ok) throw std::runtime_error("test failed"); }
template <typename F> static void must_throw(F f) {
  bool thrown = false;
  try { f(); } catch (const std::exception&) { thrown = true; }
  require(thrown);
}
int main() {
  using namespace lord_sumi;
  const std::vector<double> forecast = predict({2, 4, 6}, 2, 2);
  require(forecast.size() == 2);
  require(std::fabs(forecast[0] - 5.0) < 1e-10);
  require(std::fabs(forecast[1] - 5.5) < 1e-10);
  require(std::fabs(backtest_mae({2, 4, 6}, 2) - 3.0) < 1e-10);
  require(moving_average({0, 0, 0}, 3) == 0.0);
  must_throw([] { predict({1, -1}, 2, 1); });
  must_throw([] { predict({1}, 1, 366); });
  must_throw([] { moving_average({}, 1); });
  must_throw([] { predict({1}, 0, 1); });
  must_throw([] { predict({1}, 1, 0); });
  must_throw([] { predict({1}, 1, 366); });
  must_throw([] { moving_average({1, std::numeric_limits<double>::infinity()}, 2); });
  must_throw([] { moving_average({1, std::numeric_limits<double>::quiet_NaN()}, 2); });
  must_throw([] { moving_average({std::numeric_limits<double>::max(),
                                    std::numeric_limits<double>::max()}, 2); });
  must_throw([] { backtest_mae({1, 2}, 2); });
  must_throw([] { backtest_mae({1, -2, 3}, 1); });
}
