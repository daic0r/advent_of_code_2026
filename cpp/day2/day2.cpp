#include <utils.hpp>
#include <string>

static constexpr auto pattern = std::string_view{ "roygbv" };

constexpr std::size_t solve_part1(std::string_view program) {
  std::size_t steps{};
  std::size_t cur_pos = 0;
  for (const auto wp : program) {
    const auto next_pos = pattern.find(wp);
    if (next_pos > cur_pos)
      steps += next_pos - cur_pos;
    else
      steps += (pattern.length() - cur_pos) + next_pos;

    cur_pos = next_pos;
  }

  return steps;
}

constexpr std::size_t solve_part2(std::string program) {
  std::size_t steps{};
  std::size_t cur_pos{};

  for (const auto wp : program) {
    auto it = std::string::npos;
    std::size_t add = pattern.length();
    
    do {
      it = program.find(pattern[cur_pos]);
      if (it == std::string::npos) {
        if (cur_pos == 0)
          cur_pos = pattern.length() - 1;
        else
          --cur_pos;
	--add;
      }
    } while (it == std::string::npos);
    
    steps += add;
    program.erase(it, 1);
  }

  return steps;
}  

int main() {

  const auto lines = aoc::read_file_by_lines("input.txt");

  const auto part1 = solve_part1(lines.front());
  const auto part2 = solve_part2(lines.front());  

  std::println("Part 1 result: {}", part1);
  std::println("Part 2 result: {}", part2);    
}
