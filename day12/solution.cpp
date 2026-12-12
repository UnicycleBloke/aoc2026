#include "utils.h"


using Cell = pair<size_t, size_t>;
using Grid = vector<string>;
struct Room
{
    char name;
    Grid recursive;
    Grid mundane;

    void print() const
    {
        cout << "Room \"" << name << "\":\n";
        cout << "\n";
        for (const auto& i: recursive) cout << i << "\n";
        cout << "\n";
        for (const auto& i: mundane) cout << i << "\n";
        cout << "\n\n";
    }
};


size_t find_shortest_time(const Grid& room0, size_t row0, size_t col0)
{
    auto room = aoc::make_grid_with_border(room0, 1, '#');
    ++row0;
    ++col0;    

    size_t Rows = room.size();
    size_t Cols = room[0].size(); 

    vector<size_t> item(Cols, 10000000);
    vector<vector<size_t>> times(Rows, item);

    set<Cell> visited;
    set<Cell> front;
    front.insert(Cell{row0, col0});
    times[row0][col0] = 0;

    // #########.#########
    // #.......#.#.#.#...#
    // #.#######.#.#.#.###
    // #...#...#...#.....#
    // #.###.#####.#.#####
    // #...#...#...#.#...#
    // #.#.#.###.###.#.#.#
    // #.#...#.#.......#.#
    // #.#####.#.#########
    // ....#.....#.#...#..
    // #.#######.#.#.###.#
    // #...#.#.....#.#...#
    // #.###.###.#.#.#.###
    // #.#.#.....#.....#.#
    // #.#.#####.#.#####.#
    // #.#.....#.#.#.....#
    // #.#.#.#.###.#.#####
    // #.#.#.#...#.......#
    // #########.#########

    while (front.size() > 0)
    {
        set<Cell> front2;
        for (auto [row, col]: front)
        {
            visited.insert(Cell{row, col});
            
            times[row][col] = min(times[row][col], times[row + 1][col] + 1);
            times[row][col] = min(times[row][col], times[row - 1][col] + 1);
            times[row][col] = min(times[row][col], times[row][col + 1] + 1);
            times[row][col] = min(times[row][col], times[row][col - 1] + 1);
            cout << "visit " << row << " " << col << " time " << times[row][col] << "\n";

            if (room[row][col] == 'S') return times[row][col];

            Cell up   {row - 1, col};
            Cell down {row + 1, col};
            Cell left {row, col - 1};
            Cell right{row, col + 1};

            if (room[row - 1][col] != '#')
                if (visited.find(up)    == visited.end()) front2.insert(up);
            if (room[row + 1][col] != '#')
                if (visited.find(down)  == visited.end()) front2.insert(down);
            if (room[row][col - 1] != '#')
                if (visited.find(left)  == visited.end()) front2.insert(left);
            if (room[row][col + 1] != '#')
                if (visited.find(right) == visited.end()) front2.insert(right);
        }
        front = front2; 
    } 

    cout << row0 << " " << col0 << "\n";
    // cout << "T" << times[0]     [Cols/2] << "\n";
    // cout << "B" << times[Rows-1][Cols/2] << "\n";
    // cout << "L" << times[Rows/2][0]      << "\n";
    // cout << "R" << times[Rows/2][Cols-1] << "\n";
    cout << "T " << times[1]   [Cols/2] << "\n";
    cout << "B " << times[Rows-2][Cols/2] << "\n";
    cout << "L " << times[Rows/2][1]    << "\n";
    cout << "R " << times[Rows/2][Cols-2] << "\n";

    for (auto t1: times)
    {
        for (auto t2: t1)
            cout << (t2 % 10) << "   ";
        cout << "\n";
    }
    cout << "\n";

    return 0;
}


template <typename T>
auto part1(T& rooms)
{
    aoc::timer timer;

    cout << rooms.size() << "\n";
    for (auto [name, room]: rooms)
    {
        auto Rows = room.mundane.size();
        auto Cols = room.mundane[0].size();
        // cout << room.name << " ";
        // cout << Cols << " " << room.mundane[0][Cols/2] << " " << room.mundane[Rows-1][Cols/2] << " ";
        // cout << Rows << " " << room.mundane[Rows/2][0] << " " << room.mundane[Rows/2][Cols-1] << "\n";

        find_shortest_time(room.mundane, 0,      Cols/2);
        find_shortest_time(room.mundane, Rows-1, Cols/2);
        find_shortest_time(room.mundane, Rows/2, 0);
        find_shortest_time(room.mundane, Rows/2, Cols-1);
    }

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
    map<char, Room> rooms;

    auto lines = aoc::read_lines(filename);
 
    enum State {Start, Name, Recursive, Mundane};
    State state = Start;

    Room room;
    for (const auto& line: lines)
    {
        
        if (line.starts_with("Room"))
        {
            if (room.recursive.size() > 0)
                rooms[room.name] = room;
            
            state = Recursive;
            room.name      = line[6];
            room.recursive = Grid{};
            room.mundane   = Grid{};
            continue;
        }
        else if (line[0] == '#')
        {
            state = Mundane;
        }

        switch (state)
        {
            case Name:
            case Start:
                break;

            case Recursive:
                room.recursive.push_back(line);
                break;

            case Mundane:
                room.mundane.push_back(line);
                break;
        }
    }
    rooms[room.name] = room;

    // for (auto [name, room]: rooms)
    //     room.print();   

    auto p1 = part1(rooms);
    cout << "Part1: " << p1 << '\n';

    auto p2 = part2(rooms);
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
