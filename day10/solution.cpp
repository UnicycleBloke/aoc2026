#include "utils.h"


// struct Cell 
// { 
//     size_t row; 
//     size_t col;
// };
using Cell = pair<size_t, size_t>;


vector<Cell> find_robots(const vector<string>& region)
{
    size_t Rows = region.size();
    size_t Cols = region[0].size(); 

    vector<Cell> robots;
    for (auto r: aoc::range(Rows))
    {
        for (auto c: aoc::range(Cols))
        {
            if (region[r][c] == '@')
                robots.push_back(Cell{r, c});            
        }
    }

    return robots;
}


size_t find_shortest_time(const vector<string>& region, const Cell& start)
{
    size_t Rows = region.size();
    size_t Cols = region[0].size(); 

    vector<size_t> item(Cols, 1000000);
    vector<vector<size_t>> times(Rows, item);

    set<Cell> visited;
    set<Cell> front;
    front.insert(start);
    auto [srow, scol] = start;
    times[srow][scol] = 0;

    // ###################
    // #@#...#@....#@....#
    // #.#.#.#.###.#.#####
    // #...#.#.#.#.#.#...#
    // #.#####.#.#.#.#.#.#
    // #....S#...#S#...#S#
    // ###################

    while (front.size() > 0)
    {
        //cout << "front size" << front.size() << "\n";

        set<Cell> front2;
        for (auto [row, col]: front)
        {
            visited.insert(Cell{row, col});
            
            times[row][col] = min(times[row][col], times[row + 1][col] + 1);
            times[row][col] = min(times[row][col], times[row - 1][col] + 1);
            times[row][col] = min(times[row][col], times[row][col + 1] + 1);
            times[row][col] = min(times[row][col], times[row][col - 1] + 1);
            //cout << "visit " << row << " " << col << " time " << times[row][col] << "\n";

            if (region[row][col] == 'S') return times[row][col];

            Cell up   {row - 1, col};
            Cell down {row + 1, col};
            Cell left {row, col - 1};
            Cell right{row, col + 1};
            if (region[row - 1][col] != '#')
                if (visited.find(up)    == visited.end()) front2.insert(up);
            if (region[row + 1][col] != '#')
                if (visited.find(down)  == visited.end()) front2.insert(down);
            if (region[row][col - 1] != '#')
                if (visited.find(left)  == visited.end()) front2.insert(left);
            if (region[row][col + 1] != '#')
                if (visited.find(right) == visited.end()) front2.insert(right);
        }
        front = front2; 
    } 

    return 0;
}


size_t find_shortest_time(const vector<string>& region)
{
    size_t result = 0;

    auto robots = find_robots(region);
    for (const auto& robot: robots)
    {
       size_t time = find_shortest_time(region, robot);
       result += time;
       //cout << "bot " << time << "\n";
    }

    return result;
}


template <typename T>
auto part1(const T& regions)
{
    aoc::timer timer;

    size_t result = 1;
    for (auto region: regions)
    {
       size_t time = find_shortest_time(region);
       result *= time;
       //cout << "reg " << time << "\n";
    }

    return result;
}


template <typename T>
auto part2(T& input)
{
    aoc::timer timer;
    return 0;
}


void run(const char* filename)
{
    auto lines = aoc::read_lines(filename, aoc::Blanks::Allow);
    
    vector<vector<string>> regions;
    vector<string> region;
    for (auto line: lines)
    {
        if (line.size() == 0)
        {
            regions.push_back(region);
            region.clear();
        }
        else
        {
            region.push_back(line);
        }
    }

    // for (auto r: regions)
    // {
    //     for (auto l: r)
    //         cout << l << "\n";
    //     cout << "\n";
    // }

    auto p1 = part1(regions);
    cout << "Part1: " << p1 << '\n';

    auto p2 = part2(regions);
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
