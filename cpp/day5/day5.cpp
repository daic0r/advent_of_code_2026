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
#include <fstream>

using namespace std::literals;
using display_t = long;

const auto example = "[9] [*9] [/2] [1->9] [oct] [bksp]"sv;

class buttons {
  using button_t = std::function<display_t(display_t)>;

  std::vector<button_t> m_buttons;

  static button_t parse_button(std::string button) {
    std::smatch match;
    
    std::regex_match(button, match, std::regex{R"(\[(.+)\])"});
    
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
      return [num1=match[1].str(), num2=match[2].str()](display_t disp) {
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

    throw std::runtime_error(std::format("Unrecognized button format: '{}'", button));
  }
  
public:
  buttons(std::string_view bts) {
    auto tmp = bts | std::views::split(' ') |
               std::views::transform([](auto &&rng) {
                 return std::string_view{rng.begin(), rng.end()};
               });
    for (const auto button : tmp) {
      m_buttons.push_back(parse_button(std::string{button}));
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
  bool push_bounded(std::size_t idx) noexcept {
    const auto tmp = m_buttons->button_at(idx)(m_display);
    if (tmp < 10000) {
      m_display = tmp;
      return true;
    }
    return false;
  }    
  std::size_t num_buttons() const noexcept { return m_buttons->num_buttons(); }
};

void solve_part1_impl(const microwave& m, std::unordered_set<long>& nums, int level = 0) {
  if (level == 3)
    return;

  for (std::size_t i{}; i < m.num_buttons(); ++i) {
    auto tmp = m;    
    tmp.push(i);
    nums.insert(tmp.display());
    solve_part1_impl(tmp, nums, level + 1);
  }
}

long solve_part1(const microwave &m) {
  std::unordered_set<long> nums;
  solve_part1_impl(m, nums, 0);
  return std::accumulate(nums.begin(), nums.end(), 0L);
}

void solve_part2_impl(microwave m, std::unordered_set<long>& nums) {
  for (std::size_t i{}; i < m.num_buttons(); ++i) {
    auto tmp = m;    
    if (const auto succ = tmp.push_bounded(i); succ and not nums.contains(tmp.display())) {
      nums.insert(tmp.display());
      solve_part2_impl(tmp, nums);
    }
  }
  
}

long solve_part2(const microwave &m) {
  std::unordered_set<long> nums;
  solve_part2_impl(m, nums);
  return std::accumulate(nums.begin(), nums.end(), 0L);
}

int main() {
  std::ifstream f{"input.txt"};
  std::string input{std::istreambuf_iterator<char>{f},
                    std::istreambuf_iterator<char>{}};
  f.close();

  // Trim EOL  
  input = input.substr(0, input.length() - 1);

  buttons btns{input};
  microwave mic{&btns};
  
  const auto part1 = solve_part1(mic);
  const auto part2 = solve_part2(mic);
  
  std::println("Part 1 result: {}", part1);
  std::println("Part 2 result: {}", part2);  
}
