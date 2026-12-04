#include <print>
#include <string_view>
#include <cassert>
#include <queue>
#include <fstream>

using namespace std::literals;

constexpr std::array examples{"rgbrgbrgbr"sv, "?rv"sv,      "o??v???y"sv,
                              "??bg?v??"sv,   "??b?????"sv, "???"sv};

struct bar_code {
  std::string_view m_barcode;

  constexpr bool matches_at(std::size_t idx,
                            std::string_view seq) const noexcept {
    assert(idx < m_barcode.length());

    std::size_t i = idx;
    while (i < m_barcode.length() && (i - idx) < seq.length() &&
           (m_barcode[i] == seq[i - idx] || m_barcode[i] == '?'))
      ++i;

    return (i-idx) == seq.length() || i == m_barcode.length();
  }

  constexpr bool matches_whole(std::string_view seq) const noexcept {
    std::size_t i{};
    while (i < m_barcode.length() && matches_at(i, seq))
      i += seq.length();

    return i >= m_barcode.length();
  }    
};

static_assert(bar_code{"??ab?def?"}.matches_at(0, "zza"));
static_assert(bar_code{"??ab?def?"}.matches_at(0, "zzabk"));
static_assert(bar_code{"??ab?def?"}.matches_at(3, "bzd"));
static_assert(bar_code{"??ab?def?"}.matches_at(6, "efall"));
static_assert(bar_code{"rgbrgbrgb"}.matches_whole("rgb"));
static_assert(bar_code{"o??v???y"}.matches_whole("ovyvo"));

std::size_t solve_part1_impl(std::string_view barcode) {
  static constexpr std::string_view colors{"roygbv"};

  const auto bar = bar_code{barcode};

  std::queue<std::tuple<char, std::string, std::size_t>> st;
  if (barcode[0] == '?') {
    for (const auto col : colors)
      st.emplace(col, "", 0);
  } else {
    st.emplace(barcode[0], "", 0);
  }

  while (!st.empty()) {
    auto [top, seq, level] = st.front();
    st.pop();

    const auto matches = bar.matches_whole(seq + top);
    if (matches) {
      return seq.length() + 1;
    }

    if (bar.matches_at(0, seq + top) && (level + 1) <= barcode.length()) {
      if (barcode[level + 1] != '?')
        st.emplace(barcode[level + 1], seq + top, level + 1);
      else {
        for (const auto col : colors)
          st.emplace(col, seq + top, level + 1);
      }
    }
  }

  return 0;
}

std::size_t solve_part1(std::span<const std::string_view> barcodes) {
  std::size_t total{};
  for (const auto bc : barcodes) {
    total += solve_part1_impl(bc);
  }

  return total;
}  

int main() {
  std::ifstream f{"input.txt"};
  std::string input{std::istreambuf_iterator<char>{f},
                    std::istreambuf_iterator<char>{}};
  f.close();

  auto lines =
      std::ranges::views::split(input, '\n') |
      std::ranges::views::transform(
          [](auto &&rng) { return std::string_view(rng.begin(), rng.end()); }) |
      std::ranges::views::filter([](auto sv) { return not sv.empty(); }) |
      std::ranges::to<std::vector>();


  const auto part1 = solve_part1(lines);
  std::println("Part 1 result: {}", part1);

  //  std::println("{}", solve_part1("rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r"));  


  /*
  std::println("{}", solve_part1(examples[0]));
  std::println("{}", solve_part1(examples[1]));
  std::println("{}", solve_part1(examples[2]));
  std::println("{}", solve_part1(examples[3]));
  std::println("{}", solve_part1(examples[4]));
  std::println("{}", solve_part1(examples[5]));
  */
}               
