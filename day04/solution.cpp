#include "utils.h"


size_t min_instructions(const string& barcode)
{
    // Could convert to a binary chop to optimise?
    size_t least = 1;
    while (least <= barcode.size())
    {     
        // Reconstruct the barcode for the current value of `least`.
        // by looking at values at multiples of `least` further along.
        // I wasted a lot of time on a more complicated solution which 
        // avoided copying the string but only almost worked. It worked 
        // on the example input and most of the real input. Bah!
        auto sample = barcode;
        for (auto i: aoc::range(barcode.size()))
        {
            char c = barcode[i]; 
            if (c != '?')
            {
                size_t offset = i % least;
                for (size_t j = offset; j < sample.size(); j += least)
                {
                    sample[j] = c; 
                }
            }
        }

        // Compare the reconstructed barcode with the original.
        // Increment `least` if there is a discrepancy.
        bool valid = true;
        for (auto i: aoc::range(barcode.size()))
        {
            char c1 = barcode[i]; 
            char c2 = sample[i]; 
            if ((c1 != '?') && (c1 != c2))
            {
                valid = false;
            }
        }

        if (valid) break;
        ++least;
    }

    return least;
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
