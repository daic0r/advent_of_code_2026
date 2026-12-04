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

  constexpr bool matches_at_replace_wildcards(std::size_t idx,
                                              std::string &seq) const noexcept {
    assert(idx < m_barcode.length());
    
    std::size_t i = idx;
    while (i < m_barcode.length() && (i - idx) < seq.length() &&
           (m_barcode[i] == seq[i - idx] || m_barcode[i] == '?' || seq[i - idx] == '?')) {
      if (m_barcode[i] != '?' && seq[i - idx] == '?')
	seq[i - idx] = m_barcode[i];
      ++i;
      }
    
    return (i-idx) == seq.length() || i == m_barcode.length();    
  }    

  constexpr bool matches_whole(std::string_view seq) const noexcept {
    std::size_t i{};
    while (i < m_barcode.length() && matches_at(i, seq))
      i += seq.length();

    return i >= m_barcode.length();
  }

  constexpr bool matches_whole_replace_wildcards(std::string seq) const noexcept {
    std::size_t i{};
    while (i < m_barcode.length() && matches_at_replace_wildcards(i, seq)) {
      i += seq.length();
    }      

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

constexpr std::size_t solve_part2(std::string_view bc) {

  bar_code barcode { bc };
  for (std::size_t seq_len = 1; seq_len < bc.length(); ++seq_len) {
    std::string mask = std::string{ bc.substr(0, seq_len) };

    if (barcode.matches_whole_replace_wildcards(std::move(mask)))
      return seq_len;
  }

  return bc.length();
}

static_assert(solve_part2(examples[0]) == 3);
static_assert(solve_part2(examples[1]) == 2);
static_assert(solve_part2(examples[2]) == 5);
static_assert(solve_part2(examples[3]) == 4);
static_assert(solve_part2(examples[4]) == 1);
static_assert(solve_part2(examples[5]) == 1);

int main() {
  std::ifstream f{"input.txt"};
  std::string input{std::istreambuf_iterator<char>{f},
                    std::istreambuf_iterator<char>{}};
  f.close();

  {
    auto lines =
        std::ranges::views::split(input, '\n') |
        std::ranges::views::transform([](auto &&rng) {
          return std::string_view(rng.begin(), rng.end());
        }) |
        std::ranges::views::filter([](auto sv) { return not sv.empty(); }) |
        std::ranges::to<std::vector>();

    const auto part1 = solve_part1(lines);
    std::println("Part 1 result: {}", part1);
  }

  std::erase(input, '\n');

  const auto part2 = solve_part2(input);
  std::println("Part 2 result: {}", part2);
}               
