#include <cassert>
#include <cmath>
#include <print>
#include <vector>
#include <ranges>
#include <string>
#include <fstream>
#include <regex>

struct sInput {
  std::string seed;
  std::size_t start_idx;
  std::size_t length;
};

template <typename T> sInput parse_input(T inp) {
  sInput ret{};
  
  std::smatch match;
  auto it = inp.begin();
  bool b = std::regex_match((*it).begin(), (*it).end(), match,
                            std::regex{R"(Seed: (.+))"});
  assert(b);
  ret.seed = match[1];

  ++it;
  b = std::regex_match((*it).begin(), (*it).end(), match,
                       std::regex{R"(Password start: (\d+))"});
  assert(b);
  ret.start_idx = std::stoull(match[1]);
  ++it;

  b = std::regex_match((*it).begin(), (*it).end(), match,
                       std::regex{R"(Password length: (\d+))"});
  assert(b);
  ret.length = std::stoull(match[1]);
  
  return ret;
}

std::string solve_part1(const sInput &inp) {
  std::size_t n = 0;

  std::string ret{inp.seed};
  while (ret.length() < (inp.start_idx + inp.length - 1)) {
    std::string tmp{ret};
    const auto end_iter = ret.begin() + n + n + 1;
    assert(end_iter != ret.end());
    std::reverse_copy(ret.begin() + n, end_iter, std::back_inserter(tmp));
    ret = std::move(tmp);
    ++n;
  }

  return ret.substr(inp.start_idx - 1, inp.length);
}

std::string solve_part2(const sInput &inp) {
  // idx is 1-based, subtract 1
  const std::size_t origin_idx = inp.start_idx + 100'000'000'000'000 - 1;
  auto start_idx = origin_idx;

  // calculate:
  // sum from n=1 through k over n
  // --> (k(k + 1)) / 2
  // (k(k + 1)) / 2 > n
  // n = index of character
  const auto win_num_for_idx = [L=inp.seed.length()](std::size_t idx) {
    ++idx;
    return static_cast<std::size_t>(std::ceil((std::sqrt(1.0 + 8.0 * (static_cast<double>(idx) - static_cast<double>(L))) - 1.0) / 2.0));
  };

  const auto L = inp.seed.length();

  std::string ret{};

  for (std::size_t i{}; i < inp.length; ++i) {
    start_idx = origin_idx + i;

    while (start_idx >= L) {
      auto win = win_num_for_idx(start_idx);

      // we're getting data from here
      // std::println("Source rage: {}-{}", 2 * win - 2, 2 * win - win - 1);
      // std::println("Window range: {}-{}", (win * win + win) / 2,
      //              ((win * win + win) / 2) + win);


      // decrease win, because the current window starts at the end of
      // the previous window, so we add (win-1) windows to L, which puts
      // us at the beginning of the current window
      --win;
      // distance from start of window to the index
      const auto win_start_idx = start_idx - (L + (win * win + win) / 2);
      // source window index, in reverse order (since we're copying in reverse)
      // we subtract too because it's -1 and then we subtract one more so it's
      // 0-based
      //
      // sdfsdfhhasdfsadf
      //      ^     ^
      //     win   2*win      <--- win characters starting at win
      const auto src_idx = (2 * (win+1) - 2) - win_start_idx;
      assert(src_idx < start_idx);
      start_idx = src_idx;
    }

    ret += inp.seed[start_idx];
  }

  return ret;
}  

int main() {
    std::ifstream f{"input.txt"};
  const std::string contents{std::istreambuf_iterator<char>{f},
                       std::istreambuf_iterator<char>{}};
  f.close();

  auto tmp = contents | std::views::split('\n') |
    std::views::filter([](auto&& rng) { return !std::ranges::empty(rng); });


  const auto inp = parse_input(tmp);

  std::println("{}, {}, {}", inp.seed, inp.start_idx, inp.length);

  const auto part1 = solve_part1(inp);
  std::println("Part 1 result: {}", part1);

  const auto part2 = solve_part2(inp);  
  std::println("Part 2 result: {}", part2);
}  
