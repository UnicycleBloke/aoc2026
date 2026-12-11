#include "utils.h"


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
       cout << "bot " << time << "\n";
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
       cout << "reg " << time << "\n";
    }

    return result;
}


size_t find_shortest_time2(const vector<string>& region, const Cell& start)
{
    struct Path
    {
        string route;
        size_t row;
        size_t col;
        bool   shelter;

        void print() const
        {
            cout << route << " " << row << " " << col << " " << shelter << "\n";
        }
    };

    map<size_t, vector<Path>> path_map;

    auto [row, col] = start;
    path_map[0].push_back(Path{"", row, col, false});

    for (auto i: aoc::range(10))
    {
        vector<Path> paths;
        for (const auto& path: path_map[i])
        {
            auto [route, row, col, shelter] = path;
            if (region[row - 1][col] != '#')
            {
                Path path2{route, row - 1, col};
                path2.route  += 'U';
                path2.shelter = (region[row - 1][col] == 'S');
                paths.push_back(path2);
            }
            if (region[row + 1][col] != '#')
            {
                Path path2{route, row + 1, col};
                path2.route  += 'D';
                path2.shelter = (region[row + 1][col] == 'S');
                paths.push_back(path2);
            }
            if (region[row][col - 1] != '#')
            {
                Path path2{route, row, col - 1};
                path2.route  += 'L';
                path2.shelter = (region[row][col - 1] == 'S');
                paths.push_back(path2);
            }
            if (region[row][col + 1] != '#')
            {
                Path path2{route, row, col + 1};
                path2.route  += 'R';
                path2.shelter = (region[row][col + 1] == 'S');
                paths.push_back(path2);
            }
        } 
        path_map[i + 1] = paths;
    }

    for (auto [index, paths]: path_map)
        for (auto path: paths)
            path.print();

    return 0;
}


bool execute_path(const vector<string>& region, const string& path, size_t row, size_t col)
{
    for (auto c: path)
    {
        switch (c)
        {
            case 'U': if (region[row - 1][col] != '#') --row;
            case 'D': if (region[row + 1][col] != '#') ++row;
            case 'L': if (region[row][col - 1] != '#') --col;
            case 'R': if (region[row][col + 1] != '#') ++col;
        }
    }
    return region[row][col] == 'S';
}


struct State
{
    char         direction; // UDLR
    vector<Cell> robots;    // Positions

    void print(size_t depth) const 
    {
        cout << depth << ": "<< direction;
        for (auto [row, col]: robots)
            cout << " (" << row << ',' << col << ")"; 
        cout << '\n';
    }
};


bool operator<(const State& p, const State& q)
{
    if (p.direction < q.direction) return true;
    if (p.direction > q.direction) return false;

    for (auto i = 0; i < p.robots.size(); ++i)
    {
        const auto& pr = p.robots[i]; 
        const auto& qr = q.robots[i]; 
        if (pr > qr) return false;
        if (pr < qr) return true;
    }
    return false;
}


bool find_shortest_time2a(const vector<string>& region, const State& state, size_t depth, size_t max_depth, map<State, size_t>& visited)
{
    // Check for path too long
    if (depth >= max_depth) 
        return false;

    // Check for repetition    
    auto previous = visited.find(state);
    if (previous != visited.end())
    {
        if (previous->second < depth) 
            return false;
        cout << "reducing visitor depth " << depth << '\n';
    }
    visited[state] = depth;

    //state.print(depth);

    // Check for termination
    bool   finished = true;
    //size_t count    = 0;
    for (auto [row, col]: state.robots)
    {
        finished &= (region[row][col] == 'S');
        //count    += (region[row][col] == 'S');
    }
    //if (count > 0)
    //{
    //    cout << count << "robots in shelter at depth " << depth << '\n';
    //}
    if (finished) 
    {
        cout << "finished at depth " << depth << '\n';
        return true;
    }

    // Recursive left
    {
        State state2 = state; 
        state2.direction = 'L';
        for (auto& [row, col]: state2.robots)
            if (region[row][col-1] != '#') --col;
        if (find_shortest_time2a(region, state2, depth + 1, max_depth, visited))
            return true;        
    }

    // Recursive right
    {
        State state2 = state; 
        state2.direction = 'R';
        for (auto& [row, col]: state2.robots)
            if (region[row][col+1] != '#') ++col;
        if (find_shortest_time2a(region, state2, depth + 1, max_depth, visited))
            return true;        
    }

    // Recursive up
    {
        State state2 = state; 
        state2.direction = 'U';
        for (auto& [row, col]: state2.robots)
            if (region[row-1][col] != '#') --row;
        if (find_shortest_time2a(region, state2, depth + 1, max_depth, visited))
            return true;        
    }

    // Recursive down
    {
        State state2 = state; 
        state2.direction = 'D';
        for (auto& [row, col]: state2.robots)
            if (region[row+1][col] != '#') ++row;
        if (find_shortest_time2a(region, state2, depth + 1, max_depth, visited))
            return true;        
    }

    return false;
}


size_t find_shortest_time2(const vector<string>& region)
{
    size_t result = 0;

    State state;
    state.robots    = find_robots(region);
    state.direction = '@';

    map<State, size_t> visited;
    find_shortest_time2a(region, state, 0, 28, visited);
    cout << "num visited " << visited.size() << '\n';

    return result;
}


template <typename T>
auto part2(const T& regions)
{
    aoc::timer timer;

    // Idea: find all paths for each robot up to the number 
    // of instructions for its region which place it in the shelter.

    size_t result = 1;
    for (auto region: regions)
    {
       size_t time = find_shortest_time2(region);
       result *= time;
       //cout << "reg " << time << "\n";
    }

    return result;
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

    // auto p1 = part1(regions);
    // cout << "Part1: " << p1 << '\n';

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
