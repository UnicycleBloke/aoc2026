#include "utils.h"


// Greatly improved the performance from my first solution. 
// P2 runs in 129us on my i9, down from 38ms. 
size_t min_instructions(const string& barcode)
{
    size_t size  = barcode.size();
    size_t least = 1;

    while (least <= size)
    {
        bool valid = true;
        for (size_t beg: aoc::range(least))
        {
            size_t pos    = beg;
            char   colour = barcode[pos];
            while (pos < size)
            { 
                if ((barcode[pos] == '?') || (barcode[pos] == colour))
                {
                    pos += least;
                    continue;
                } 

                if (colour == '?') 
                {
                    colour = barcode[pos];
                }
                else
                {
                    valid = false;
                    break;
                }
            }

            if (!valid) break;
        }

        if (valid) return least;
        ++least;
    }

    return 0;
}


template <typename T>
auto part1(const T& input)
{
    aoc::timer timer;
    size_t result{};

    for (const auto& barcode: input)
    {
        result += min_instructions(barcode);
    }

    return result;
}


template <typename T>
auto part2(T& input)
{
    aoc::timer timer;

    // Simply concatenate the strings as told by the rather red-faced elves.
    ostringstream os;
    for (const auto& barcode: input)
    {
        os << barcode;
    }

    return min_instructions(os.str());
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
