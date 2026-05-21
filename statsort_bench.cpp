// Copyright (c) Peter Taraba 2025
// Distributed under the Boost Software License, Version 1.0.

#include <boost/algorithm/statsort.hpp>
#include <boost/sort/sort.hpp>

#include <algorithm>
#include <random>
#include <vector>

int main()
{
    constexpr size_t n = 500000000; // 500M
    std::vector<double> v(n);
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> d(0,1e6);
    std::generate(v.begin(),v.end(),[&]{return d(rng);});

    // std::sort(v.begin(), v.end());
    // boost::algorithm::statsort(v.begin(), v.end());
    // boost::sort::spreadsort::spreadsort(v.begin(), v.end());
    // boost::sort::block_indirect_sort(v.begin(), v.end());
    return 0;
}
