defmodule Day2 do
  def pattern, do: ["r", "o", "y", "g", "b", "v" ]

  def find_distance(idx1, idx2) do
    if idx2 > idx1 do
      idx2 - idx1
    else
      length(pattern()) - idx1 + idx2
    end
  end
  
  def solve_part1(program) do
    program
    |> String.graphemes()
    |> Enum.reduce({0, 0}, fn wp, {steps, cur_pos} ->
      idx = Enum.find_index(pattern(), &(&1 == wp))
      {steps + find_distance(cur_pos, idx), idx}
    end)
    |> elem(0)
  end

  def find_farthest_wp(cur_pos, program) do
    # Try to find the same waypoint first (farthest) away
    # Then keep going backwards until a waypoint is found in the program
    pattern()
    |> Enum.reduce_while({cur_pos, length(pattern())}, fn _wp, {pos, add} ->
      idx = Enum.find_index(program, &(&1 == Enum.at(pattern(), pos)))
      if idx == nil do
	{:cont, {(if pos == 0, do: length(pattern()) - 1, else: pos - 1), add - 1}}
      else
	{:halt, {pos, add, idx}}
      end
    end)
  end

  def solve_part2(program) do
    graphemes = program |> String.graphemes
    graphemes
    |> Enum.reduce({0, 0, graphemes}, fn _wp, {steps, cur_pos, cur_program} ->
      {pos, add, idx} = find_farthest_wp(cur_pos, cur_program)
      {steps + add, pos, List.delete_at(cur_program, idx)}
    end)
    |> elem(0)
  end
end

program = File.read!("input.txt") |> String.trim_trailing("\n")

part1 = Day2.solve_part1(program)
part2 = Day2.solve_part2(program)

IO.puts("Part 1 result: #{part1}")
IO.puts("Part 2 result: #{part2}")
