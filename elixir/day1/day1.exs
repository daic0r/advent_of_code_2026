defmodule Day1 do
  def solve do
    ids = File.read("input.txt")
    |> elem(1)
    |> String.split("\n")
    |> Enum.filter(&String.length(&1) > 0)
    |> Enum.map(&String.to_integer/1)
    |> Enum.frequencies
    |> Enum.sort_by(fn {_, count} -> count end, :desc)
    
    max_three = ids 
    |> Enum.take(3)
    |> Enum.reduce(1, fn ({key, _}, acc) -> key * acc end)

    min_three = ids 
    |> Enum.drop(length(ids) - 3)
    |> Enum.reduce(1, fn ({key, _}, acc) -> key * acc end)

    {max_three, min_three}
  end

end

{part1, part2} = Day1.solve()
IO.puts("Part 1: #{part1}")
IO.puts("Part 2: #{part2}")
