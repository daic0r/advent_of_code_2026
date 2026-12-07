#include <print>
#include <stdexcept>
#include <vector>
#include <fstream>
#include <ranges>
#include <variant>
#include <unordered_map>
#include <regex>
#include <cassert>
#include <numeric>

template<class... Ts>
struct Overload : Ts... {
    using Ts::operator()...;
};

template<class... Ts>
Overload(Ts...) -> Overload<Ts...>;

namespace instructions {
struct sAbsolute {
  std::pair<int, int> pos{};
};

struct sRelative {
  std::pair<int, int> rel{};
  std::string ref{};
};

struct sBetween {
  std::string ref1{}, ref2{};
};
} // namespace instructions

using instruction_t =
    std::variant<instructions::sAbsolute, instructions::sRelative,
                 instructions::sBetween>;

std::pair<int, int> resolve_instruction(
    const std::string& node,
    const std::unordered_map<std::string, instruction_t> &map,
    const instruction_t &inst,
    std::unordered_map<std::string, std::pair<int, int>> &memo) {

  if (const auto it = memo.find(node); it != memo.end()) {
    return it->second;
  }
  const auto ret = std::visit(
      Overload{[](const instructions::sAbsolute &a) { return a.pos; },
               [&map, &inst, &memo](const instructions::sRelative &r) {
                 std::pair<int, int> ref_pos{};
                 if (const auto it = memo.find(r.ref); it != memo.end()) {
                   ref_pos = std::pair{it->second.first, it->second.second};
                 } else {
                   ref_pos = resolve_instruction(r.ref, map, map.at(r.ref), memo);
                 }
                 return std::pair{ref_pos.first + r.rel.first,
                                  ref_pos.second + r.rel.second};
               },
               [&memo, &map, &inst](const instructions::sBetween &b) {
                 std::pair<int, int> ref_pos1, ref_pos2;
                 if (const auto it = memo.find(b.ref1); it != memo.end()) {
                   ref_pos1 = std::pair{it->second.first, it->second.second};
                 } else {
                   ref_pos1 = resolve_instruction(b.ref1, map, map.at(b.ref1), memo);
                 }

                 if (const auto it = memo.find(b.ref2); it != memo.end()) {
                   ref_pos2 = std::pair{it->second.first, it->second.second};
                 } else {
                   ref_pos2 = resolve_instruction(b.ref2, map, map.at(b.ref2), memo);
                 }

                 return std::pair{(ref_pos1.first + ref_pos2.first) / 2,
                                  (ref_pos1.second + ref_pos2.second) / 2};
               }},
      inst);

  memo.emplace(node, ret);
  return ret;
}

std::pair<int, int> solve_part1(const std::unordered_map<std::string, instruction_t> &inst) {
  auto it = inst.find("SHOVEL");
  assert(it != inst.end());
  std::unordered_map<std::string, std::pair<int, int>> memo;
  return resolve_instruction(it->first, inst, it->second, memo);
}

namespace math {
class fraction {
  int num{}, denom{};

public:
  constexpr fraction(int n = 0, int d = 1) noexcept : num{n}, denom{d} { normalize(); }
  constexpr fraction &normalize() noexcept {
    if (denom < 0) {
      num = -num;
      denom = -denom;
    }
    const auto gcd = std::gcd(num, denom);
    if (gcd > 1) { 
      num /= gcd;
      denom /= gcd;
    }    
    return *this;
  }

  constexpr bool is_zero() const noexcept { return num == 0; }
  
  constexpr friend fraction operator*(fraction lhs, fraction rhs) noexcept {
    return {lhs.num * rhs.num, lhs.denom * rhs.denom};
  }
  constexpr friend fraction operator/(fraction lhs, fraction rhs) noexcept {
    return {lhs.num * rhs.denom, lhs.denom * rhs.num};
  }
  constexpr friend fraction operator+(fraction lhs, fraction rhs) noexcept {
    return {lhs.num * rhs.denom + rhs.num * lhs.denom, lhs.denom * rhs.denom};
  }    
  constexpr friend fraction operator-(fraction lhs, fraction rhs) noexcept {
    return {lhs.num * rhs.denom - rhs.num * lhs.denom, lhs.denom * rhs.denom};
  }

  constexpr int numerator() const noexcept { return num; }
  constexpr int denominator() const noexcept { return denom; }
};

struct var_mapper {
  std::unordered_map<std::string, std::size_t> ids;

  std::size_t operator()(const std::string &var) noexcept {
    const auto [it, _succ] = ids.try_emplace(var, ids.size());
    return it->second;
  }    
};

struct equation {
  //left side  
  std::unordered_map<std::size_t, fraction> coefs;
  // right side
  fraction x, y;

  equation() = default;

  equation &subtract_scaled(const equation &rhs, fraction factor) noexcept {
    for (const auto& [var, coef] : rhs.coefs) {
      if (auto it = coefs.find(var); it != coefs.end()) {
        it->second = it->second - (factor * coef);
        if (it->second.is_zero()) {
	  coefs.erase(it);
	}          
      } else {
	coefs[var] = -1 * (factor * coef);
      }
    }
    x = x - (factor * rhs.x);
    y = y - (factor * rhs.y);

    return *this;
  }

  equation &scale(fraction factor) noexcept {
    for (auto& [var, coef] : coefs) {
      coef = coef * factor;
    }
    x = x * factor;
    y = y * factor;

    return *this;
  }    

  bool solved() const noexcept { return coefs.size() == 1; }
  std::pair<std::size_t, std::pair<fraction, fraction>>
  solution() const noexcept {
    assert(solved());

    auto it = coefs.begin();
    return { it->first, std::make_pair(x, y) };
  }
};

class solver {
  std::unordered_map<std::size_t, equation> pivots;
  std::size_t contradictions_{};

public:
  void add(equation r) {
    std::unordered_map<std::size_t, fraction> found;

    // Find all the equations that are already responsible
    // for vars that this equation is dealing with
    for (const auto &[var, coef] : r.coefs) {
      if (pivots.contains(var)) {
	found.emplace(var, coef);
      }
    }

    // Eliminate those from this equation
    for (const auto &[var, coef] : found) {
      r.subtract_scaled(pivots[var], coef);
    }

    // If all coefficients are zero, there's nothing to do
    if (r.coefs.empty()) {
      if (!r.x.is_zero() || !r.y.is_zero()) ++contradictions_;
      return;
    }

    // Assign first var as pivot variable to this equation
    // and make its coefficient 1
    auto pivot_var = r.coefs.begin();
    r.scale(1 / pivot_var->second);

    // Replace in all existing pivot rows
    for (auto &[var, pivot_row] : pivots) {
      if (auto it = pivot_row.coefs.find(pivot_var->first); it != pivot_row.coefs.end()) {
        pivot_row.subtract_scaled(r, it->second);
      }                                
    }

    pivots.emplace(pivot_var->first, std::move(r));
  }

  std::optional<std::pair<fraction, fraction>> value(std::size_t var) const noexcept {
    auto it = pivots.find(var);
    if (it == pivots.end())
      return std::nullopt;

    if (!it->second.solved())
      return std::nullopt;

    return it->second.solution().second;
  }

  std::size_t contradictions() const noexcept { return contradictions_; }
};  
} // namespace math

math::var_mapper mapper{};

std::pair<math::fraction, math::fraction>
solve_part2(std::vector<math::equation> equations) {
  math::solver s{};

  for (auto &&eq : equations) {
    s.add(std::move(eq));
  }

  auto ret = s.value(mapper("X"));

  assert(ret.has_value());

  return ret.value();
}  

static const auto REGEX_AT = std::regex{R"((.+) is at (\d+),(\d+))"};
static const auto REGEX_FROM =
    std::regex{R"((.+) is ([+-]\d+),([+-]\d+) from (.+))"};
static const auto REGEX_BETWEEN =
    std::regex{R"((.+) is between (.+) and (.+))"};

math::equation parse_equation(const std::string &line) {
  using namespace math;

  std::smatch smatch;
  equation eq{};

  if (std::regex_match(line, smatch, REGEX_AT)) {
    eq.coefs[mapper(smatch[1])] = 1;
    eq.x = std::stoi(smatch[2]);
    eq.y = std::stoi(smatch[3]);
  } else if (std::regex_match(
                 line, smatch,
                 REGEX_FROM)) {
    eq.coefs[mapper(smatch[1])] = 1;
    eq.coefs[mapper(smatch[4])] = -1;
    eq.x = std::stoi(smatch[2]);
    eq.y = std::stoi(smatch[3]);
  } else if (std::regex_match(line, smatch, REGEX_BETWEEN)) {
    eq.coefs[mapper(smatch[1])] = 2;
    eq.coefs[mapper(smatch[2])] = -1;
    eq.coefs[mapper(smatch[3])] = -1;    
  }

  return eq;
}  

std::pair<std::string, instruction_t> parse_line(const std::string &line) {
  
  std::smatch smatch;
  if (std::regex_match(line, smatch, REGEX_AT)) {
    return { smatch[1].str(), instructions::sAbsolute{ { std::stoi(smatch[2].str()), std::stoi(smatch[3].str()) } } };
  } else if (std::regex_match(
                 line, smatch,
                 REGEX_FROM)) {
    return { smatch[1].str(), instructions::sRelative{ { std::stoi(smatch[2].str()), std::stoi(smatch[3].str()) }, smatch[4].str() } };
  } else if (std::regex_match(line, smatch,
                              REGEX_BETWEEN)) {
    return { smatch[1].str(), instructions::sBetween{ smatch[2].str(), smatch[3].str() } };
  }

  std::string err = std::format("Invalid instruction: '{}'", line);
  throw std::logic_error(err);
}  

int main() {
  std::ifstream f{"input.txt"};
  std::string contents{std::istreambuf_iterator<char>{f},
                       std::istreambuf_iterator<char>{}};
  f.close();

  auto tmp =
      contents | std::views::split('\n') |
      std::views::transform(
          [](auto &&rng) { return std::string{rng.begin(), rng.end()}; }) |
      std::views::filter([](std::string_view sv) { return not sv.empty(); });

  std::unordered_map<std::string, instruction_t> mInstructions;
  std::vector<math::equation> mEquations;

  for (auto&& line : tmp) {
    mInstructions.insert(parse_line(line));
    mEquations.push_back(parse_equation(line));
  }

  const auto part1 = solve_part1(mInstructions);
  std::println("Part 1 result: {},{}", part1.first, part1.second);

  const auto part2 = solve_part2(std::move(mEquations));
  std::println("Part 2 result: {},{}", part2.first.numerator(), part2.second.numerator());
}  
