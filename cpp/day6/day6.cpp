#include <cassert>
#include <cmath>
#include <print>
#include <unordered_set>
#include <unordered_map>
#include <fstream>
#include <string>
#include <ranges>
#include <regex>
#include <algorithm>
#include <queue>
#include <set>

using graph_t =
    std::unordered_map<std::size_t, std::unordered_set<std::size_t>>;

std::set<std::size_t> bfs(const graph_t &graph, std::size_t node, std::size_t target_depth) {
  struct sState {
    std::size_t origin{};
    std::size_t dest{};
    std::size_t steps{};
  };
  
  auto it = graph.find(node);

  std::queue<sState> q;
  std::unordered_set<std::size_t> visited;

  std::set<std::size_t> ret;  

  visited.insert(it->first);
  visited.insert(*it->second.begin());
  visited.insert(*(++it->second.begin()));

  q.emplace(it->first, *it->second.begin(), 1);
  q.emplace(it->first, *(++it->second.begin()), 1);
  
  while (!q.empty()) {
    auto cur = q.front();
    q.pop();

    const auto next_it = graph.find(cur.dest);

    if (cur.steps == target_depth) {
      ret.insert(cur.dest);
      continue;
    }

    for (const auto adjacent : next_it->second) {
      if (!visited.contains(adjacent)) {
	visited.insert(adjacent);
	q.emplace(cur.dest, adjacent, cur.steps + 1);
      }        
    }
  }

  return ret;
}  

std::size_t solve_part1(const graph_t &graph) {

  std::size_t side_length = std::sqrt(graph.size());
  std::println("{} side length", side_length);

  auto vec = graph | std::views::filter([](const auto &kvp) {
               return kvp.second.size() == 2;
             }) |
             std::views::transform([side_length, &graph](const auto &kvp) {
               return bfs(graph, kvp.first, side_length - 1);
             }) |
             std::ranges::to<std::vector>();

  std::size_t ret{};
  for (const auto node : vec[0]) {
    if (vec[1].contains(node) && vec[2].contains(node) &&
        vec[3].contains(node)) {
      ret = node;
      break;
    }
  }

  return ret;
}  

int main() {
  std::ifstream f{"input.txt"};
  std::string contents{std::istreambuf_iterator<char>{f},
                       std::istreambuf_iterator<char>{}};
  f.close();

  auto tmp =
      contents | std::views::split('\n') |
      std::views::transform(
          [](auto &&rng) { return std::string_view{rng.begin(), rng.end()}; }) |
      std::views::filter([](std::string_view sv) { return not sv.empty(); }) |
      std::views::transform(
			    [](std::string_view sv) { return std::views::split(sv, '-'); });


  graph_t connections;
  for (auto subrngs : tmp) {
    auto it = subrngs.begin();
    const auto from = std::string{(*it).begin(), (*it).end()};
    ++it;
    const auto to = std::string_view{(*it).begin(), (*it).end()};

    std::smatch match;
    if (!std::regex_match(from, match, std::regex{R"(\d+)"}))
      throw std::runtime_error("whoa");
    const std::size_t nFrom = std::stoul(match[0].str());

    auto& node = connections[nFrom];

    for (const auto connected : to | std::views::split(',')) {
      std::string tmp{connected.begin(), connected.end()};
      std::regex_match(tmp, match, std::regex{R"(\d+)"});
      const std::size_t nTo = std::stoul(match[0].str());

      node.insert(nTo);
      connections[nTo].insert(nFrom);
    }
  }

  const auto part1 = solve_part1(connections);
  std::println("Part 1 result: {}", part1);

}  
