#include <cassert>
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
  std::string str{(*it).begin(), (*it).end()};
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
  
}  
