#pragma once
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>
namespace demand {
inline void validate(const std::vector<double>& v) {
  if (v.empty()) throw std::invalid_argument("history is empty");
  for (double x : v) if (!std::isfinite(x) || x < 0.0) throw std::invalid_argument("demand must be finite and nonnegative");
}
inline double mean(const std::vector<double>& v, std::size_t window) {
  validate(v);
  if (window == 0 || window > v.size()) throw std::invalid_argument("invalid window");
  double sum = 0.0;
  for (std::size_t i=v.size()-window; i<v.size(); ++i) sum += v[i];
  const double result=sum/static_cast<double>(window);
  if (!std::isfinite(result)) throw std::overflow_error("mean overflow");
  return result;
}
inline std::vector<double> forecast(const std::vector<double>& history, std::size_t window, std::size_t days) {
  validate(history);
  if (days == 0 || days > 365) throw std::invalid_argument("horizon must be 1..365");
  if (window == 0 || window > history.size()) throw std::invalid_argument("invalid window");
  std::vector<double> values=history, result;
  result.reserve(days);
  for (std::size_t i=0;i<days;++i) { const double next=mean(values,window); result.push_back(next); values.push_back(next); }
  return result;
}
inline double mae(const std::vector<double>& actual,const std::vector<double>& predicted) {
  if (actual.empty() || actual.size()!=predicted.size()) throw std::invalid_argument("MAE vectors must be nonempty and equal length");
  double total=0.0;
  for(std::size_t i=0;i<actual.size();++i) {
    if(!std::isfinite(actual[i]) || !std::isfinite(predicted[i]) || actual[i]<0.0 || predicted[i]<0.0) throw std::invalid_argument("invalid MAE value");
    total += std::fabs(actual[i]-predicted[i]);
  }
  const double result=total/static_cast<double>(actual.size());
  if(!std::isfinite(result)) throw std::overflow_error("MAE overflow");
  return result;
}
}