#include "utils.h"


int next(char& pos, char dst)
{
    int moves = 0;
    do
    {
        switch (pos)
        {
            case 'r': pos = 'o'; break;
            case 'o': pos = 'y'; break;
            case 'y': pos = 'g'; break;
            case 'g': pos = 'b'; break;
            case 'b': pos = 'v'; break;
            case 'v': pos = 'r'; break;
        }
        ++moves;
    }
    while (pos != dst);
    return moves;
}


template <typename T>
auto part1(const T& input)
{
    aoc::timer timer;

    for (const auto& line: input)
    {
        int moves = 0;
        char pos  = 'r';
        for (auto dst: line)
        {
            moves += next(pos, dst);   
        }
        cout << moves << "\n";
    }

    return 0;
}


template <typename T>
auto part2(T& input)
{
    aoc::timer timer;

    for (auto line: input)
    {
        // The ordering is r -> o -> y -> g -> b -> v -> r -> o -> y -> ...
        // The most distant from r is r, then v, then b, ...
        // The most distant from o is o, then r, then v, then b ...
        
        // Bit clunky but change the letters to digits so a simple sort will work.
        // We want r first (we start on r), then v, b, g, y, o. Colours in reverse order.
        // Easier than coming up with a predicate? Maybe.
        line = aoc::replace(line, "r", "0");
        line = aoc::replace(line, "v", "1");
        line = aoc::replace(line, "b", "2");
        line = aoc::replace(line, "g", "3");
        line = aoc::replace(line, "y", "4");
        line = aoc::replace(line, "o", "5");

        // Sort into furthest, next furthest, and so on.
        sort(line.begin(), line.end());

        // Even more clunky so we can reuse the next() function. Could easily have 
        // written next2() to use the digits.
        line = aoc::replace(line, "0", "r");
        line = aoc::replace(line, "1", "v");
        line = aoc::replace(line, "2", "b");
        line = aoc::replace(line, "3", "g");
        line = aoc::replace(line, "4", "y");
        line = aoc::replace(line, "5", "o");

        int moves = 0;
        char pos  = 'r';
        for (auto dst: line)
        {
            moves += next(pos, dst);   
        }
        cout << moves << "\n";
    }

    return 0;
}


void run(const char* filename)
{
    auto lines = aoc::read_lines(filename);

    auto p1 = part1(lines);
    cout << "Part1: " << p1 << '\n';

    auto p2 = part2(lines);
    cout << "Part2: " << p2 << '\n';
}


int main(int argc, char** argv)
{
    aoc::timer timer;
    try
    {
        auto exec  = fs::absolute(argv[0]).parent_path();
        auto day   = exec.filename().string();
        auto build = exec.parent_path();            
        auto input = build.parent_path();
        input.append(day);

        if (argc == 1)
        {
            input.append("input.txt");
            if (!fs::is_regular_file(input))
            {
                cout << "Path '" << input.string() << "' does not exist or is not a file\n";
                cout << "Provide valid input file name.\n";
                return -1;
            }
        }
        else 
        {
            input.append(argv[1]);
            if (!fs::is_regular_file(input))
            {
                cout << "Path '" << input.string() << "' does not exist or is not a file\n";
                cout << "Provide valid input file name.\n";
                return -1;
            }
        }

        cout << "Parsing: " << input << "\n";
        run(input.string().c_str());
    }
    catch (std::exception& e)
    {
        cout << e.what();
    }
}
