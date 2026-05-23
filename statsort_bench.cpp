// Copyright (c) Peter Taraba 2025
// Distributed under the Boost Software License, Version 1.0.

#include <boost/algorithm/statsort.hpp>
#include <boost/sort/sort.hpp>

#include <algorithm>
#include <random>
#include <vector>

template <std::size_t V = 16, typename U = std::size_t, typename S, typename T>
void statsort(T* data, const std::size_t n, const double min, const double max, T* scratch, S && sort)
{
    if (n <= V)
    {
        sort(data, data + n);
        return;
    }

    const double      range = max - min;
    const std::size_t m     = static_cast<std::size_t>(std::sqrt(static_cast<double>(n)));
    const double      scale = m / range;

    // Count the size of each bucket: O(n)

    std::vector<std::size_t> cnt(m, 0);
    for (std::size_t i = 0; i < n; ++i)
    {
        const std::size_t b = static_cast<std::size_t>((data[i] - min) * scale);
        ++cnt[std::min(b, m - 1)];
    }

    // Determine the offset of each bucket: O(m)

    std::vector<std::size_t> off(m + 1, 0);
    for (std::size_t i = 0; i < m; ++i)
    {
        off[i + 1] = off[i] + cnt[i];
    }

    // Copy the values into the scratch buffer, organised by bucket: O(n)

    {
        std::vector<std::size_t> pos = off;
        for (std::size_t i = 0; i < n; ++i)
        {
            const std::size_t b = static_cast<std::size_t>((data[i] - min) * scale);
            scratch[pos[std::min(b, m - 1)]++] = data[i];
        }
    }

    // Sort each bucket
    // Recurse on sufficiently populated ones

    for (std::size_t b = 0; b < m; ++b)
    {
        const std::size_t bsize  = cnt[b];
        if (!bsize)
        {
            continue;
        }
        const std::size_t bstart = off[b];
        if (bsize <= V)
        {
            sort(scratch + bstart, scratch + bstart + bsize);
        }
        else
        {
            if (bsize < n)
            {
                const double bmin = (b)     * range / m + min;
                const double bmax = (b + 1) * range / m + min;
                statsort(scratch + bstart, bsize, bmin, bmax, data + bstart, sort);
            }
            else
            {
                const auto minmax  = std::minmax_element(scratch, scratch + n);
                if (*minmax.first != *minmax.second)
                {
                    statsort(scratch, n, *minmax.first, *minmax.second, data, sort);
                }
                break;
            }
        }
    }

    std::copy(scratch, scratch + n, data);
}

// Questions
// Is statsort stable?  (seems so)  Discuss
// Handling of "spikes"
//
int main()
{
    constexpr size_t n = 500000000; // 500M
    std::vector<double> v(n);
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> d(0, 1.0);
    std::generate(v.begin(),v.end(),[&]{return d(rng);});
    std::fill(v.begin(), v.begin() + n/2 + n/4, 0.5);  // 75% of values are the same

    // std::sort(v.begin(), v.end());
    // boost::sort::spreadsort::spreadsort(v.begin(), v.end());
    // boost::sort::block_indirect_sort(v.begin(), v.end());

    std::vector<double> scratch(v.size());
    std::cout << v.front() << " .. " << v.back() << "\n";

#if 0
    auto sort = [](double* begin, double* end) { std::sort(begin, end); };
//    auto sort = [](double* begin, double* end) { std::stable_sort(begin, end); };
    statsort(v.data(), v.size(), 0.0, 1.0, scratch.data(), sort);
//    statsort(v.data(), v.size(), scratch.data(), sort);
#else
    // boost::algorithm::statsort(v.begin(), v.end());
#endif


std::cout << v.front() << " .. " << v.back() << "\n";

    return 0;
}
