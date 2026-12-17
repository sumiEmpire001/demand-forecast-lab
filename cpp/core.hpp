#pragma once
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace lord_sumi {
inline double checked_mean(const std::vector<double>& values,
                           std::size_t begin, std::size_t end) {
  if (begin >= end || end > values.size())
    throw std::invalid_argument("empty or invalid mean range");
  long double sum = 0.0L;
  for (std::size_t i = begin; i < end; ++i) {
    const double x = values[i];
    if (!std::isfinite(x) || x < 0.0)
      throw std::invalid_argument("demand must be finite and nonnegative");
    sum += static_cast<long double>(x);
    if (!std::isfinite(sum) ||
        sum > static_cast<long double>(std::numeric_limits<double>::max()))
      throw std::overflow_error("demand sum overflow");
  }
  const long double mean = sum / static_cast<long double>(end - begin);
  if (!std::isfinite(mean) ||
      mean > static_cast<long double>(std::numeric_limits<double>::max()))
    throw std::overflow_error("mean overflow");
  return static_cast<double>(mean);
}

inline double moving_average(const std::vector<double>& values,
                             std::size_t window) {
  if (window == 0 || values.size() < window)
    throw std::invalid_argument("insufficient history or invalid window");
  return checked_mean(values, values.size() - window, values.size());
}

inline std::vector<double> predict(std::vector<double> history,
                                   std::size_t window,
                                   std::size_t horizon) {
  if (horizon == 0 || horizon > 365 || window == 0 ||
      window > history.size())
    throw std::invalid_argument("invalid horizon or window");
  for (double x : history)
    if (!std::isfinite(x) || x < 0.0)
      throw std::invalid_argument("invalid history");
  std::vector<double> result;
  result.reserve(horizon);
  for (std::size_t i = 0; i < horizon; ++i) {
    const double estimate = moving_average(history, window);
    result.push_back(estimate);
    history.push_back(estimate);
  }
  return result;
}

inline double backtest_mae(const std::vector<double>& history,
                           std::size_t window) {
  if (window == 0 || history.size() <= window)
    throw std::invalid_argument("insufficient history");
  long double total = 0.0L;
  for (double x : history)
    if (!std::isfinite(x) || x < 0.0)
      throw std::invalid_argument("invalid history");
  for (std::size_t i = window; i < history.size(); ++i) {
    const double estimate = checked_mean(history, i - window, i);
    total += std::fabs(static_cast<long double>(history[i]) -
                       static_cast<long double>(estimate));
    if (!std::isfinite(total) ||
        total > static_cast<long double>(std::numeric_limits<double>::max()))
      throw std::overflow_error("MAE accumulation overflow");
  }
  const long double mae = total /
      static_cast<long double>(history.size() - window);
  if (!std::isfinite(mae) ||
      mae > static_cast<long double>(std::numeric_limits<double>::max()))
    throw std::overflow_error("MAE overflow");
  return static_cast<double>(mae);
}
}  // namespace lord_sumi
