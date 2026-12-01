#include <algorithm>
#include <utils.hpp>

int main() {
  auto lines = aoc::read_file_by_lines("input.txt");
  auto ids = lines | std::views::transform([](std::string_view line) {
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
   
    const auto it = std::ranges::max_element(mCounts, comp);
    const auto it2 = std::ranges::min_element(mCounts, comp);

    arNumsMax[i] = it->first;
    arNumsMin[i] = it2->first;
    mCounts.erase(it);
    mCounts.erase(it2);    
  }

  std::println("Part 1 result: {}", arNumsMax[0] * arNumsMax[1] * arNumsMax[2]);
  std::println("Part 2 result: {}", arNumsMin[0] * arNumsMin[1] * arNumsMin[2]);
}  
