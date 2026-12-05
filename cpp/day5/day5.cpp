#include <numeric>
#include <print>
#include <string>
#include <regex>
#include <ranges>
#include <vector>
#include <functional>
#include <cassert>
#include <cstdlib>
#include <unordered_set>
#include <algorithm>

using namespace std::literals;
using display_t = long;

const auto example = "[9] [*9] [/2] [1->9] [oct] [bksp]"sv;
const auto input = "[6] [bksp] [*8] [9] [1->9] [0->4] [/3] [*9] [oct]"sv;

class buttons {
  using button_t = std::function<display_t(display_t)>;

  std::vector<button_t> m_buttons;

  static button_t parse_button(std::string_view button) {
    std::regex btn_rex{R"(\[(.+)\])"};

    std::smatch match;
    std::string strbut{ button };
    assert(std::regex_match(strbut, match, btn_rex));
    const auto contents = match[1].str();
    const auto match_regex = [&contents, &match](std::string_view rex) {
      return std::regex_match(contents, match, std::regex{rex.data()});
    };
    
    if (match_regex(R"((\d+))")) {
      return [num = std::atoi(match[1].str().c_str())](display_t disp) {
        return (disp * 10) + num; };
    } else if (match_regex(R"(\*(\d+))")) {
      return [num=std::atoi(match[1].str().c_str())](display_t disp) { return disp * num; };        
    } else if (match_regex(R"(/(\d+))")) {
      return [num=std::atoi(match[1].str().c_str())](display_t disp) { return disp / num; };
    } else if (match_regex(R"((\d+)->(\d+))")) {
      return [num1=match[1].str(), num2=match[2].str()](display_t disp) -> display_t {
        std::string s{std::to_string(disp)};
        s = std::regex_replace(s, std::regex{num1}, num2);
        return std::atol(s.c_str());
      };
    } else if (match_regex(R"(oct)")) {
      return [](display_t disp) {
	return std::atol(std::format("{:o}", disp).c_str());
        };
    } else if (match_regex(R"(bksp)")) {
      return [](display_t disp) { return disp / 10; };
    }

    std::string err = std::format("Unrecognized button format: '{}'", button);
    throw std::runtime_error(err);
  }
  
public:
  buttons(std::string_view bts) {
    auto tmp = bts | std::views::split(' ') |
               std::views::transform([](auto &&rng) {
                 return std::string_view{rng.begin(), rng.end()};
               });
    for (const auto button : tmp) {
      m_buttons.push_back(parse_button(button));
    }
  }    

  std::size_t num_buttons() const noexcept { return m_buttons.size(); }
  const button_t& button_at(std::size_t i) const noexcept { return m_buttons[i]; }
};  

class microwave {
public:
  display_t m_display{};
  buttons *m_buttons{};

public:
  microwave(buttons *b) : m_buttons{ b } {}
  microwave(const microwave &) = default;
  microwave &operator=(const microwave &) = default;
  microwave(microwave &&) = default;
  microwave &operator=(microwave &&) = default;
  ~microwave() = default;

  display_t display() const noexcept { return m_display; }
  void push(std::size_t idx) noexcept {
    m_display = m_buttons->button_at(idx)(m_display);
  }    
  std::size_t num_buttons() const noexcept { return m_buttons->num_buttons(); }
};

void solve_part1_impl(const microwave& m, std::unordered_set<std::size_t>& nums, int level = 0) {
  if (level == 3)
    return;

  for (std::size_t i{}; i < m.num_buttons(); ++i) {
    auto tmp = m;    
    tmp.push(i);
    nums.insert(tmp.display());
    solve_part1_impl(tmp, nums, level + 1);
  }
}

std::size_t solve_part1(const microwave &m) {
  std::unordered_set<std::size_t> nums;
  solve_part1_impl(m, nums, 0);
  return std::accumulate(nums.begin(), nums.end(), 0);
}

void solve_part2_impl(microwave m)
{}

std::size_t solve_part2(const microwave &m) {}

int main(){
  buttons btns{input};
  microwave mic{&btns};
  const auto part1 = solve_part1(mic);
  std::println("{}", part1);
}
