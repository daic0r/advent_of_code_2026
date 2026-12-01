#include <algorithm>
#include <numeric>
#include <utils.hpp>

int main() {
  const auto lines = aoc::read_file_by_lines("input.txt");
  const auto ids = lines | std::views::transform([](std::string_view line) {
               return std::atoi(line.data());
             });

  std::unordered_map<int, std::size_t> mCounts;

  for (const auto id : ids)
    ++mCounts[id];

  std::array<int, 3> arNumsMax, arNumsMin;
  for (const auto i : {0, 1, 2}) {
    const auto comp = [](const auto &kvp1, const auto &kvp2) {
      return kvp1.second < kvp2.second;
    };

    const auto [it, it2] = std::ranges::minmax_element(mCounts, comp);

    arNumsMax[i] = it2->first;
    arNumsMin[i] = it->first;
    mCounts.erase(it);
    mCounts.erase(it2);    
  }

  std::println("Part 1 result: {}", std::reduce(arNumsMax.cbegin(), arNumsMax.cend(), 1, std::multiplies{}));
  std::println("Part 2 result: {}", std::reduce(arNumsMin.cbegin(), arNumsMin.cend(), 1, std::multiplies{}));
}  
