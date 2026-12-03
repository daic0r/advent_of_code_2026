#include <functional>
#include <utils.hpp>
#include <span>

using namespace std::literals;

namespace part1 {
// 1
constexpr std::array example1{
    "#...#"sv,
    "....."sv,
    "....."sv,
    "....."sv,
    "#...#"sv,
};

// 1
constexpr std::array example2{
    ".#..#"sv,
    "....."sv,
    "....."sv,
    ".#..#"sv,
    "....."sv,
};

// 1
constexpr std::array example3{
    "....."sv,
    "....."sv,
    ".##.."sv,
    ".##.."sv,
    "....."sv,
};

// 1
constexpr std::array example4{
    "#.###"sv,
    ".##.#"sv,
    "##.##"sv,
    ".#.#."sv,
    ".##.#"sv,
};

// 2
constexpr std::array example5{
    "#..#"sv,
    ".##."sv,
    ".##."sv,
    "#..#"sv,
};

// 2
constexpr std::array example6{
    "#...#"sv,
    "....."sv,
    "..#.#"sv,
    "....."sv,
    "#.#.#"sv,
};

// 2
constexpr std::array example7{
    "#...#.."sv,
    "......."sv,
    "..#...#"sv,
    "......."sv,
    "#...#.."sv,
    "......."sv,
    "..#...#"sv,
};

// 2
constexpr std::array example8{
    ".##.."sv,
    ".##.#"sv,
    "....."sv,
    "#.##."sv,
    "..##."sv,
};

// 5
constexpr std::array example9{
    "#.#.#"sv,
    "....."sv,
    "#.#.#"sv,
    "....."sv,
    "#.#.#"sv,
};

// 30
constexpr std::array example10{
    "#####"sv,
    "#####"sv,
    "#####"sv,
    "#####"sv,
    "#####"sv,
};
} // namespace part1

constexpr std::size_t
find_squares_with_origin_at_ortho(std::span<const std::string_view> map, int x,
                            int y) {
  if (map[y][x] != '#')
    return 0;

  std::size_t ret{};
  int d = 1;

  while (y + d < map.size() && x + d < map.front().length()) {
    if (map[y][x + d] == '#' && map[y + d][x] == '#' &&
        map[y + d][x + d] == '#')
      ++ret;
    ++d;
  }

  return ret;  
}

template<typename Func>
constexpr std::size_t solve(std::span<const std::string_view> map, Func f) {
  std::size_t ret{};

  for (int y = 0; y < map.size() - 1; ++y) {
    for (int x = 0; x < map.front().length() - 1; ++x) {
      ret += f(map, x, y);
    }
  }

  return ret;
}

constexpr auto solve_part1 = std::bind(solve<decltype(&find_squares_with_origin_at_ortho)>, std::placeholders::_1, &find_squares_with_origin_at_ortho);

static_assert(solve_part1(part1::example1) == 1);
static_assert(solve_part1(part1::example2) == 1);
static_assert(solve_part1(part1::example3) == 1);
static_assert(solve_part1(part1::example4) == 1);
static_assert(solve_part1(part1::example5) == 2);
static_assert(solve_part1(part1::example6) == 2);
static_assert(solve_part1(part1::example7) == 2);
static_assert(solve_part1(part1::example8) == 2);
static_assert(solve_part1(part1::example9) == 5);
static_assert(solve_part1(part1::example10) == 30);

namespace part2 {
// 1
constexpr std::array example1{
    "#...#"sv,
    "....."sv,
    "....."sv,
    "....."sv,
    "#...#"sv,
};

// 1
constexpr std::array example2{
    ".#..."sv,
    "....#"sv,
    "....."sv,
    "#...."sv,
    "...#."sv,
};

// 1
constexpr std::array example3{
    "..#.."sv,
    "....."sv,
    "#...#"sv,
    "....."sv,
    "..#.."sv,
};

// 1
constexpr std::array example4{
    "....#.."sv,
    "......."sv,
    "#......"sv,
    "......."sv,
    "......#"sv,
    "......."sv,
    "..#...."sv,
};

// 6
constexpr std::array example5{
    "#..#..#"sv,
    "......."sv,
    "......."sv,
    "#..#..#"sv,
    "......."sv,
    "......."sv,
    "#..#..#"sv,
};

// 6
constexpr std::array example6{
    "..#...."sv,
    "....#.."sv,
    ".#....#"sv,
    "...#..."sv,
    "#....#."sv,
    "..#...."sv,
    "....#.."sv,
};

// 5
constexpr std::array example7{
    "#.###"sv,
    ".##.#"sv,
    "##.##"sv,
    ".#.#."sv,
    ".##.#"sv,
};

// 196
constexpr std::array example8{
    "#######"sv,
    "#######"sv,
    "#######"sv,
    "#######"sv,
    "#######"sv,
    "#######"sv,
    "#######"sv,
};
}

constexpr std::size_t
find_squares_with_origin_at(std::span<const std::string_view> map, int x,
                            int y) {
  if (map[y][x] != '#')
    return 0;

  std::size_t ret{};
  int d = 1;

  const auto rows = map.size();
  const auto cols = map.front().length();
  while ((y + d < map.size()) || (x + d < map.front().length())) {
    for (int y_part = 0; y_part < d; ++y_part) {
      const int x_part = d - y_part;

      const auto y2 = y + y_part;
      const auto x2 = x + x_part;
      const auto y3 = y + x_part;
      const auto x3 = x - y_part;
      const auto y4 = y + y_part + x_part;
      const auto x4 = x + x_part - y_part;

      if (y2 > rows - 1)
        continue;
      if (x2 > cols - 1)
        continue;
      if (y3 > rows - 1)
	continue;
      if (x3 < 0)
        continue;
      if (y4 > rows - 1)
        continue;
      if (x4 < 0 || x4 > cols - 1)
	continue;
      
      if (map[y2][x2] == '#' &&
          map[y3][x3] == '#' &&
          map[y4][x4] == '#')
        ++ret;
    }      
    ++d;
  }

  return ret;
}

constexpr auto solve_part2 = std::bind(solve<decltype(&find_squares_with_origin_at)>, std::placeholders::_1, &find_squares_with_origin_at);

static_assert(solve_part2(part2::example1) == 1);
static_assert(solve_part2(part2::example2) == 1);
static_assert(solve_part2(part2::example3) == 1);
static_assert(solve_part2(part2::example4) == 1);
static_assert(solve_part2(part2::example5) == 6);
static_assert(solve_part2(part2::example6) == 6);
static_assert(solve_part2(part2::example7) == 5);
static_assert(solve_part2(part2::example8) == 196);

int main() {
  std::ifstream f{"input.txt"};
  std::string input{std::istreambuf_iterator<char>{f},
                    std::istreambuf_iterator<char>{}};
  f.close();

  auto lines = std::ranges::views::split(input, '\n') |
         std::ranges::views::transform(
             [](auto &&rng) { return std::string_view(rng.begin(), rng.end()); }) |
         std::ranges::views::filter([](auto sv) { return not sv.empty(); }) |
    std::ranges::to<std::vector>();

  const auto part1 = solve_part1(lines);
  const auto part2 = solve_part2(lines);

  std::println("Part 1 result: {}", part1);
  std::println("Part 2 result: {}", part2);  
}  
