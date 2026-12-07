#include <print>
#include <stdexcept>
#include <vector>
#include <fstream>
#include <ranges>
#include <variant>
#include <unordered_map>
#include <regex>
#include <cassert>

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

  std::println("{} is at {},{}", node, ret.first, ret.second);

  memo.emplace(node, ret);
  return ret;
}

std::pair<int, int> solve_part1(const std::unordered_map<std::string, instruction_t> &inst) {
  auto it = inst.find("SHOVEL");
  assert(it != inst.end());
  std::unordered_map<std::string, std::pair<int, int>> memo;
  return resolve_instruction(it->first, inst, it->second, memo);
}  

std::pair<int, int> solve_part2(const std::unordered_map<std::string, instruction_t> &inst) {
  auto it = inst.find("X");
  assert(it != inst.end());
  std::unordered_map<std::string, std::pair<int, int>> memo;
  return resolve_instruction(it->first, inst, it->second, memo);
}  

std::pair<std::string, instruction_t> parse_line(const std::string& line) {
  std::smatch smatch;
  if (std::regex_match(line, smatch, std::regex{R"((.+) is at (\d+),(\d+))"})) {
    return { smatch[1].str(), instructions::sAbsolute{ { std::stoi(smatch[2].str()), std::stoi(smatch[3].str()) } } };
  } else if (std::regex_match(
                 line, smatch,
                 std::regex{R"((.+) is ([+-]\d+),([+-]\d+) from (.+))"})) {
    return { smatch[1].str(), instructions::sRelative{ { std::stoi(smatch[2].str()), std::stoi(smatch[3].str()) }, smatch[4].str() } };
  } else if (std::regex_match(line, smatch,
                              std::regex{R"((.+) is between (.+) and (.+))"})) {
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

  for (auto&& line : tmp) {
    mInstructions.insert(parse_line(line));
  }

  const auto part1 = solve_part1(mInstructions);
  std::println("Part 1 result: {},{}", part1.first, part1.second);
  const auto part2 = solve_part2(mInstructions);
  std::println("Part 2 result: {},{}", part2.first, part2.second);
}  
