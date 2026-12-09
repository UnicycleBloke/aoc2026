#include "utils.h"


constexpr uint16_t Up          = 0x01;
constexpr uint16_t Down        = 0x02;
constexpr uint16_t Left        = 0x04;
constexpr uint16_t Right       = 0x08;
constexpr uint16_t Damaged     = 0x00; 
constexpr uint16_t Obstruction = 0x10;

constexpr uint16_t UpDown      = Up | Down;
constexpr uint16_t UpLeft      = Up | Left;
constexpr uint16_t UpRight     = Up | Right;
constexpr uint16_t DownLeft    = Down | Left;
constexpr uint16_t DownRight   = Down | Right;
constexpr uint16_t LeftRight   = Left | Right;
constexpr uint16_t AllDirs     = Left | Right | Up | Down;

constexpr size_t UpDownTime    = 2;  // |
constexpr size_t LeftRightTime = 3;  // -
constexpr size_t DownRightTime = 5;  // F
constexpr size_t DownLeftTime  = 7;  // 7
constexpr size_t UpRightTime   = 11; // L
constexpr size_t UpLeftTime    = 13; // J


void print(uint16_t cell)
{
    switch (cell)
    {
        case Obstruction: cout << '#'; break;
        case Damaged:     cout << '.'; break;
        case UpDown:      cout << '|'; break;
        case LeftRight:   cout << '-'; break;
        case DownRight:   cout << 'F'; break;
        case DownLeft:    cout << '7'; break;
        case UpRight:     cout << 'L'; break;
        case UpLeft:      cout << 'J'; break;                
    }
}


void print2(uint16_t cell)
{
    cout << cell;
}


void print(const vector<vector<uint16_t>>& grid, size_t r, size_t c)
{
    cout << r << ' ' << c << '\n';

    cout << ' ';
    print(grid[r-1][c]);
    cout << '\n';

    print(grid[r][c-1]);
    print(grid[r][c]);
    print(grid[r][c+1]);
    cout << '\n';

    cout << ' ';
    print(grid[r+1][c]);
    cout << '\n';
}


void print(const vector<vector<uint16_t>>& grid)
{
    size_t Rows = grid.size();
    size_t Cols = grid[0].size();

    for (auto r: aoc::range(Rows))
    {
        for (auto c: aoc::range(Cols))
        {
            print(grid[r][c]);
        }
        cout << '\n';
    }
    cout << '\n';
}


void solve(const vector<string>& input)
{
    size_t Rows = input.size();
    size_t Cols = input[0].size();
    
    vector<uint16_t>         row(Cols + 2, Obstruction);
    vector<vector<uint16_t>> grid(Rows + 2, row);
    for (auto r: aoc::range(Rows))
    {
        for (auto c: aoc::range(Cols))
        {
            switch (input[r][c])
            {
                case '#': grid[r+1][c+1] = Obstruction; break;
                case '.': grid[r+1][c+1] = Damaged;     break;
                case '|': grid[r+1][c+1] = UpDown;      break;
                case '-': grid[r+1][c+1] = LeftRight;   break;
                case 'F': grid[r+1][c+1] = DownRight;   break;
                case '7': grid[r+1][c+1] = DownLeft;    break;
                case 'L': grid[r+1][c+1] = UpRight;     break;
                case 'J': grid[r+1][c+1] = UpLeft;      break;
            }
        }
    }
    print(grid);

    while (true) 
    {
        int count = 0;
        for (auto r: aoc::range(Rows))
        {
            for (auto c: aoc::range(Cols))
            {
                if (grid[r+1][c+1] != Damaged) continue;

                uint16_t dirs = AllDirs;
                if (grid[r+0][c+1] == Obstruction) dirs &= ~Up;
                if (grid[r+2][c+1] == Obstruction) dirs &= ~Down;
                if (grid[r+1][c+0] == Obstruction) dirs &= ~Left;
                if (grid[r+1][c+2] == Obstruction) dirs &= ~Right;

                uint16_t dirs2 = 0;
                if ((grid[r+0][c+1] & Down)  == Down)  dirs2 |= Up;
                if ((grid[r+2][c+1] & Up)    == Up)    dirs2 |= Down;
                if ((grid[r+1][c+0] & Right) == Right) dirs2 |= Left;
                if ((grid[r+1][c+2] & Left)  == Left)  dirs2 |= Right;

                cout << "r " << r << " c " << c << "\n";
                cout << "d1 " << dirs << " " << (dirs & AllDirs) << "\n";
                cout << "d2 " << dirs2 << "\n\n";

                switch (dirs & AllDirs)
                {
                    case UpDown:    grid[r+1][c+1] = UpDown;    ++count; break;
                    case UpLeft:    grid[r+1][c+1] = UpLeft;    ++count; break;
                    case UpRight:   grid[r+1][c+1] = UpRight;   ++count; break;
                    case DownLeft:  grid[r+1][c+1] = DownLeft;  ++count; break;
                    case DownRight: grid[r+1][c+1] = DownRight; ++count; break;
                    case LeftRight: grid[r+1][c+1] = LeftRight; ++count; break;
                }
                switch (dirs2 & AllDirs)
                {
                    case UpDown:    grid[r+1][c+1] = UpDown;    ++count; break;
                    case UpLeft:    grid[r+1][c+1] = UpLeft;    ++count; break;
                    case UpRight:   grid[r+1][c+1] = UpRight;   ++count; break;
                    case DownLeft:  grid[r+1][c+1] = DownLeft;  ++count; break;
                    case DownRight: grid[r+1][c+1] = DownRight; ++count; break;
                    case LeftRight: grid[r+1][c+1] = LeftRight; ++count; break;
                }

                //print(grid);
            }
            print(grid);
        }

        cout << count << '\n';
        if (count == 0) break;
    }


    size_t total_time = 0;
    auto update_time = [&](size_t r, size_t c, uint16_t dirs)
    {
        size_t factor = 1 + (r-1) + 1000 * (c-1); 
        switch (dirs & AllDirs)
        {
            case UpDown:    
                grid[r][c] = UpDown;
                total_time += factor * UpDownTime;
                break;
            case UpLeft:    
                grid[r][c] = UpLeft;
                total_time += factor * UpLeftTime;    
                break;
            case UpRight:   
                grid[r][c] = UpRight;
                total_time += factor * UpRightTime;   
                break;
            case DownLeft:  
                grid[r][c] = DownLeft;
                total_time += factor * DownLeftTime;  
                break;
            case DownRight: 
                grid[r][c] = DownRight;
                total_time += factor * DownRightTime; 
                break;
            case LeftRight: 
                grid[r][c] = LeftRight;
                total_time += factor * LeftRightTime; 
                break;
        }
    };
    for (auto r: aoc::range(Rows))
    {
        for (auto c: aoc::range(Cols))
        {
            update_time(r+1, c+1, grid[r+1][c+1]);
        }
    }
    cout << "time " << total_time << '\n';
}


template <typename T>
auto part1(const T& input)
{
    aoc::timer timer;
    solve(input);
    return 0;
}


template <typename T>
auto part2(T& input)
{
    aoc::timer timer;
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
