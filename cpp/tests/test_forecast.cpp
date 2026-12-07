#include "demand_forecast.hpp"
#include <cassert>
#include <cmath>
#include <stdexcept>
int main(){
 using namespace demand;
 const auto f=forecast({2,4,6},2,3);
 assert(f.size()==3 && std::fabs(f[0]-5.0)<1e-9 && std::fabs(f[1]-5.5)<1e-9 && std::fabs(f[2]-5.25)<1e-9);
 assert(std::fabs(mae({2,4},{3,3})-1.0)<1e-9);
 bool bad=false; try{forecast({1,-1},1,2);}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{forecast({1,2},0,2);}catch(const std::invalid_argument&){bad=true;} assert(bad);
 bad=false; try{forecast({1,2},1,366);}catch(const std::invalid_argument&){bad=true;} assert(bad);
 return 0;
}