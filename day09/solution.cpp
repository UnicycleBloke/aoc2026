 #include "utils.h"


static constexpr uin16_t Left   = 0x0001; 
static constexpr uin16_t Right  = 0x0010; 
static constexpr uin16_t Top    = 0x0100; 
static constexpr uin16_t Bottom = 0x1000; 


void run(const char* filename)
{
    vector<string> input = read_grid_with_border(filename, 1, '#');

    size_t Rows = input.size() - 2;
    size_t Cols = input[0].size() - 2;

    // Each cell in the grid is a bitfield of the permitted directions.
    // Mask the bit field to see if a given direction is permitted. 
    // If only one direction is permitted, you have solved that cell.
    // Initially set to all zeroes to makes a blocked border.
    vector<uint16_t>         row(Cols + 2, 0);
    vector<vector<uint16_t>> grid(Rows + 2, row);

    // Fill the interior with all damaged cells.
    for (auto r: aoc::range(Rows))
    {
        auto row = r + 1;        
        for (auto c: aoc::range(Cols))
        {
            auto col = c + 1;         
            grid[row][col] = (Left | Right | Top | Bottom);
        }
    }

    // Go through removing the sides which are blocked.
    for (auto r: aoc::range(Rows))
    {
        auto row = r + 1;        
        for (auto c: aoc::range(Cols))
        {
            auto col = c + 1;         
            
            uint16_t sides = 0;
            switch (input[r][c])
            {
                case '#': sides = 0;                           break;
                case '.': sides = Top | Bottom | Left | Right; break;
                case '|': sides = Top | Bottom;                break;
                case '-': sides =                Left | Right; break;
                case 'F': sides =       Bottom |        Right; break;
                case '7': sides =       Bottom | Left;         break;
                case 'L': sides = Top |                 Right; break;
                case 'J': sides = Top |          Left;         break;
            }
 
            grid[row][col] = sides;

            // We can't go left, so the left-ward neighbour can't go right. And so on. 
            if ((sides & Left)   == 0) grid[row][col-1] &= ~Right;
            if ((sides & Right)  == 0) grid[row][col-1] &= ~Left;
            if ((sides & Top)    == 0) grid[row][col-1] &= ~Bottom;
            if ((sides & Bottom) == 0) grid[row][col-1] &= ~Top;
        }
    }

    for (auto r: aoc::range(Rows))
    {
        for (auto c: aoc::range(Cols))
        {
        }
    }    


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
