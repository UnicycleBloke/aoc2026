#include "utils.h"


template <typename T>
auto part1(const T& input)
{
    aoc::timer timer;
    size_t result{};  

    auto rows = input.size();
    auto cols = input[0].size();

    // Ugly code, but does the job. 
    // (r1, c1) is the top-left corner.
    for (size_t c1 = 0; c1 < cols; ++c1)
    {
        for (size_t r1 = 0; r1 < rows; ++r1)
        {
            // (r1, c1) is the botton-right corner.
            for (size_t c2 = c1 + 1; c2 < cols; ++c2)
            {
                for (size_t r2 = r1 + 1; r2 < rows; ++r2)
                {
                    if (input[r1][c1] != '#')   continue;
                    if (input[r1][c2] != '#')   continue;
                    if (input[r2][c1] != '#')   continue;
                    if (input[r2][c2] != '#')   continue;
                    if ((r2 - r1) != (c2 - c1)) continue;
                    ++result;
                }    
            }
        }    
    }

    return result;
}


template <typename T>
auto part2(T& input)
{
    aoc::timer timer;
    int result{};

    int rows = input.size();
    int cols = input[0].size();

    // Choose a starting corner: (r1, c1).
    for (int c1 = 0; c1 < cols; ++c1)
    {
        for (int r1 = 0; r1 < rows; ++r1)
        {            
            // Minor optimisation. 15X speed up!
            if (input[r1][c1] != '#')   continue;

            // Choose a second corner: (r2, c2). 
            // This is made to fall to right (higher col) and on the same or higher row
            // as the first point. Omiting the +1 for the col leads to double counting. 
            for (int c2 = c1 + 1; c2 < cols; ++c2)
            {
                for (int r2 = r1; r2 < rows; ++r2)
                {
                    // Use the deltas to compute the third and fourth corners.
                    // Ensure that the new corners fall within the forest boundary.
                    int dc = c2 - c1;
                    int dr = r2 - r1;
                    if ((dc == 0U) && (dr == 0U)) continue;

                    int c3 = c2 - dr;
                    int r3 = r2 + dc;
                    if ((c3 < 0) || (c3 >= cols)) continue;
                    if ((r3 < 0) || (r3 >= rows)) continue;

                    int c4 = c1 - dr;
                    int r4 = r1 + dc;
                    if ((c4 < 0) || (c4 >= cols)) continue;
                    if ((r4 < 0) || (r4 >= rows)) continue;

                    //if (input[r1][c1] != '#')   continue;
                    if (input[r2][c2] != '#')   continue;
                    if (input[r3][c3] != '#')   continue;
                    if (input[r4][c4] != '#')   continue;

                    ++result;
                }    
            }
        }    
    }

    return result;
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
