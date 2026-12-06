#include "utils.h"


pair<int, int> find_cell(int id, const vector<vector<int>>& grid)
{
    auto size = grid.size();
    for (auto r: aoc::range(size))
    {
        for (auto c: aoc::range(size))
        {
            if (grid[r][c] == id)
            {
                return pair<int, int>{r, c};
            } 
        }
    }

    return {};
}


void flip(vector<vector<int>>& grid)
{
    auto size = grid.size();

    auto grid2 = grid;
    for (auto r: aoc::range(size))
    {
        for (auto c: aoc::range(size))
        {
            grid2[r][c] = grid[r][size - c - 1];
        }
    }

    grid = grid2;
}


void rotate(vector<vector<int>>& grid)
{
    auto size = grid.size();

    auto grid2 = grid;
    for (auto r: aoc::range(size))
    {
        for (auto c: aoc::range(size))
        {
            grid2[r][c] = grid[c][size - r - 1];
        }
    }

    grid = grid2;
}


void check(const vector<vector<int>>& grid)
{
    // Cell is the pair of indices in the grid (row, column). 
    auto cell1 = find_cell(1, grid);
    auto cell2 = find_cell(2, grid);
    auto cell3 = find_cell(3, grid);
    auto cell4 = find_cell(2026, grid);

    auto [r1, c1] = cell1;
    auto [r2, c2] = cell2;
    auto [r3, c3] = cell3;
    auto [r4, c4] = cell4;

    // Assume ground coordinates are scaled and offset cell coordinates.
    // Solve simultaneous equations using cells of lights 1 and 2 to find 
    // scale and offset in each dimension.
    auto rscale  = (47 - 29) / (r1 - r2);
    auto roffset = 47 - r1 * rscale; 
    auto cscale  = (30 - 59) / (c1 - c2);
    auto coffset = 30 - c1 * cscale; 

    // Test the validity of the grid by mapping the cell for light 3.
    // if (rscale < 1) return;
    // if (cscale < 1) return;
    if ((r3 * rscale + roffset) != 56) return; 
    if ((c3 * cscale + coffset) != 35) return; 

    // If we got here light 26 should be in the right place.
    cout << "Part2: " << (r4 * rscale + roffset) << "," << (c4 * cscale + coffset) << "\n"; 
}


void part2(vector<vector<int>>& grid)
{    
    aoc::timer timer;

    check(grid);
    rotate(grid);
    check(grid);

    // This all turns out to be redundant. Because algebra. 
    // It seems to work fine if we ignore scaling. I guess a negative scale
    // would indicate that the grid needs to be flipped, but the relative 
    // location still works out. Rotation matters because that swaps the X and Y 
    // coordinates and we get an invalid position for light 3.

    // rotate(grid);
    // check(grid);
    // rotate(grid);
    // check(grid);
    // rotate(grid);

    // flip(grid);

    // check(grid);
    // rotate(grid);
    // check(grid);
    // rotate(grid);
    // check(grid);
    // rotate(grid);
    // check(grid);
    // rotate(grid);
}


template <typename T>
void part1(T& lights)
{
    aoc::timer timer;

    // Complete the map.
    for (auto [id, next]: lights)
    {
        for (auto id2: next)
        {
            lights[id2].insert(id);
        }
    }

    auto size = sqrt(lights.size());
    vector<int> row(size, 0);
    vector<vector<int>> grid(size, row);
    // Keep track of the lights already placed in the grid.
    // Using a vector shaved about 40ms off the 117ms run time. 
    //set<int> used;
    vector<int> used(lights.size() + 1, 0);

    // Find a corner light. Any will do.
    int corner_id{};
    for (auto [id, next]: lights)
    {
        if (next.size() == 2)
        {
            corner_id = id;
            break;
        }
    }
    grid[0][0] = corner_id;
    used[corner_id] = true;

    // Track the grid location.
    enum Dir {Right, Down, Left, Up};
    Dir dir     = Right;
    int rpos    = 0;
    int cpos    = 1;
    
    // Traverse the edges and corners by finding the next 
    // adjacent edge/corner until we go all the way around.
    int prev_id = corner_id;
    while (true)
    {
        int edge_id{};
        for (auto [id, next]: lights)
        {
            if (used[id]) continue;

            if ((next.size() < 4) && (next.find(prev_id) != next.end()))
            {
                prev_id = id;
                edge_id = id;
                break;
            }
        }
        used[edge_id] = true;

        // Terminate loop when come round to the original corner.
        if (grid[rpos][cpos] != 0) break;
        grid[rpos][cpos] = edge_id;

        // Change direction at corners. 
        if (lights[edge_id].size() == 2)
        {
            switch (dir)
            {
                case Right: dir = Down;  break;
                case Down:  dir = Left;  break;
                case Left:  dir = Up;    break;
                case Up:    dir = Right; break;
            }
        }

        // Update position for the next corner/edge.
        switch (dir)
        {
            case Right: ++cpos; break;
            case Down:  ++rpos; break;
            case Left:  --cpos; break;
            case Up:    --rpos; break;
        }
    }

    // Populate the remainder of the grid. Search for the id with two 
    // known neighbours in a simple scan. We already have the edges.
    for (int rpos = 1; rpos < size - 1; ++rpos)
    {
        for (int cpos = 1; cpos < size - 1; ++cpos)
        {
            int id1 = grid[rpos-1][cpos];
            int id2 = grid[rpos][cpos-1];
            for (auto [id, next]: lights)
            {
                if (used[id])  continue;
                if (next.find(id1) == next.end()) continue;
                if (next.find(id2) == next.end()) continue;
                grid[rpos][cpos] = id;
                used[id] = true;
                break;
            }  
        }
    }

    cout << "Part1: " << grid[size/2][size/2] << "\n";

    part2(grid);
}


void run(const char* filename)
{
    auto lines = aoc::read_lines(filename);

    // Map of ID to neighbours
    map<int, set<int>> lights;
    for (const auto line: lines)
    {
        auto s1 = aoc::split(line, "-");
        int id = stoi(s1[0]);

        auto s2 = aoc::split(s1[1], ",");
        set<int> next;
        for (const auto s3: s2)
            next.insert(stoi(s3));
        
        lights[id] = next;
    }

    part1(lights);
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
