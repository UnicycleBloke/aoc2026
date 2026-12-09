 #include "utils.h"


constexpr uint16_t Up          = 0x01;
constexpr uint16_t Down        = 0x02;
constexpr uint16_t Left        = 0x04;
constexpr uint16_t Right       = 0x08;

constexpr uint16_t NoUp        = 0x10;
constexpr uint16_t NoDown      = 0x20;
constexpr uint16_t NoLeft      = 0x40;
constexpr uint16_t NoRight     = 0x80;

constexpr uint16_t Damaged     = 0x00;
constexpr uint16_t Obstruction = NoLeft | NoRight | NoUp | NoDown;

constexpr uint16_t UpDown      = NoLeft | NoRight |   Up |   Down;
constexpr uint16_t UpLeft      =   Left | NoRight |   Up | NoDown;
constexpr uint16_t UpRight     = NoLeft |   Right |   Up | NoDown;
constexpr uint16_t DownLeft    =   Left | NoRight | NoUp |   Down;
constexpr uint16_t DownRight   = NoLeft |   Right | NoUp |   Down;
constexpr uint16_t LeftRight   =   Left |   Right | NoUp | NoDown;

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


size_t count_cells(const vector<vector<uint16_t>>& grid)
{
    size_t Rows = grid.size() - 2;
    size_t Cols = grid[0].size() - 2;

    size_t num_cells = 0;
    for (auto r: aoc::range(Rows))
    {
        for (auto c: aoc::range(Cols))
        {
            if (grid[r+1][c+1] != Obstruction) ++num_cells;
        }
    }
    return num_cells;
}


void evaluate(const vector<vector<uint16_t>>& grid, size_t num_cells)
{
    size_t Rows = grid.size() - 2;
    size_t Cols = grid[0].size() - 2;

    size_t total_time = 0;
    for (auto r: aoc::range(Rows))
    {
        for (auto c: aoc::range(Cols))
        {
            size_t factor = 1 + r + 1000 * c;
            switch (grid[r+1][c+1])
            {
                case UpDown:    total_time += factor * UpDownTime;    break;
                case UpLeft:    total_time += factor * UpLeftTime;    break;
                case UpRight:   total_time += factor * UpRightTime;   break;
                case DownLeft:  total_time += factor * DownLeftTime;  break;
                case DownRight: total_time += factor * DownRightTime; break;
                case LeftRight: total_time += factor * LeftRightTime; break;
            }
        }
    }

    cout << "Total time " << total_time << " " << num_cells << '\n';
}


struct State
{
    size_t                    num_cells{};

    size_t                    row{};
    size_t                    col{};
    uint16_t                  from{};

    vector<vector<uint16_t>>  grid{};
    set<pair<size_t, size_t>> visited{};
};


bool complete(State state)
{
    uint16_t dirs = state.grid[state.row][state.col];

    if (dirs == Obstruction) return false;

    pair<size_t, size_t> cell{state.row, state.col};
    if (state.visited.find(cell) != state.visited.end())
    {
        bool finished = (state.visited.size() == state.num_cells);
        if (finished)
        {
            cout << "Finished!\n";
            print(state.grid);
            evaluate(state.grid, state.num_cells);
        }
        return finished;
    }
    state.visited.insert(cell);

    // Confirm this cell could be reached from the previous cell.
    if ((state.from == Left)  && ((state.grid[state.row][state.col-1] & NoRight) == NoRight)) return false;
    if ((state.from == Right) && ((state.grid[state.row][state.col+1] & NoLeft)  == NoLeft))  return false;
    if ((state.from == Up)    && ((state.grid[state.row-1][state.col] & NoDown)  == NoDown))  return false;
    if ((state.from == Down)  && ((state.grid[state.row+1][state.col] & NoUp)    == NoUp))    return false;

    // Test going left.
    if (state.from != Left)
    {
        auto state2 = state;
        state2.from = Right;
        --state2.col;
        if (dirs == Damaged)
        {
            switch (state.from)
            {
                case Right: state2.grid[state.row][state.col] = LeftRight; break;
                case Down:  state2.grid[state.row][state.col] = DownLeft;  break;
                case Up:    state2.grid[state.row][state.col] = UpLeft;    break;
            }
        }
        if (complete(state2)) return true;
    }

    // Test going right.
    if (state.from != Right)
    {
        auto state2 = state;
        state2.from = Left;
        ++state2.col;
        if (dirs == Damaged)
        {
            switch (state.from)
            {
                case Left:  state2.grid[state.row][state.col] = LeftRight; break;
                case Down:  state2.grid[state.row][state.col] = DownRight;  break;
                case Up:    state2.grid[state.row][state.col] = UpRight;  break;
            }
        }
        if (complete(state2)) return true;
    }

    // Test going up.
    if (state.from != Up)
    {
        auto state2 = state;
        state2.from = Down;
        --state2.row;
        if (dirs == Damaged)
        {
            switch (state.from)
            {
                case Left:  state2.grid[state.row][state.col] = UpLeft; break;
                case Right: state2.grid[state.row][state.col] = UpRight; break;
                case Down:  state2.grid[state.row][state.col] = UpDown;  break;
            }
        }
        if (complete(state2)) return true;
    }

    // Test going down.
    if (state.from != Down)
    {
        auto state2 = state;
        state2.from = Up;
        ++state2.row;
        if (dirs == Damaged)
        {
            switch (state.from)
            {
                case Left:  state2.grid[state.row][state.col] = DownLeft; break;
                case Right: state2.grid[state.row][state.col] = DownRight; break;
                case Up:    state2.grid[state.row][state.col] = UpDown;  break;
            }
        }
        if (complete(state2)) return true;
    }

    return false;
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
    //print(grid);

    while (true)
    {
        int count = 0;
        for (auto r: aoc::range(Rows))
        {
            for (auto c: aoc::range(Cols))
            {
                if (grid[r+1][c+1] != Damaged) continue;

                uint16_t dirs = 0;
                if ((grid[r+0][c+1] & NoDown)  == NoDown)  dirs |= NoUp;
                if ((grid[r+2][c+1] & NoUp)    == NoUp)    dirs |= NoDown;
                if ((grid[r+1][c+0] & NoRight) == NoRight) dirs |= NoLeft;
                if ((grid[r+1][c+2] & NoLeft)  == NoLeft)  dirs |= NoRight;

                uint16_t dirs2 = 0;
                if ((grid[r+0][c+1] & Down)  == Down)  dirs2 |= Up;
                if ((grid[r+2][c+1] & Up)    == Up)    dirs2 |= Down;
                if ((grid[r+1][c+0] & Right) == Right) dirs2 |= Left;
                if ((grid[r+1][c+2] & Left)  == Left)  dirs2 |= Right;

                switch (dirs)
                {
                    case NoUp   | NoDown:  grid[r+1][c+1] = LeftRight; ++count; break;
                    case NoUp   | NoLeft:  grid[r+1][c+1] = DownRight; ++count; break;
                    case NoUp   | NoRight: grid[r+1][c+1] = DownLeft;  ++count; break;
                    case NoDown | NoLeft:  grid[r+1][c+1] = UpRight;   ++count; break;
                    case NoDown | NoRight: grid[r+1][c+1] = UpLeft;    ++count; break;
                    case NoLeft | NoRight: grid[r+1][c+1] = UpDown;    ++count; break;
                }

                switch (dirs2)
                {
                    case Up   | Down:  grid[r+1][c+1] = UpDown;    ++count; break;
                    case Up   | Left:  grid[r+1][c+1] = UpLeft;    ++count; break;
                    case Up   | Right: grid[r+1][c+1] = UpRight;   ++count; break;
                    case Down | Left:  grid[r+1][c+1] = DownLeft;  ++count; break;
                    case Down | Right: grid[r+1][c+1] = DownRight; ++count; break;
                    case Left | Right: grid[r+1][c+1] = LeftRight; ++count; break;
                }

                //print(grid);
            }
            //print(grid);
        }

        if (count == 0) break;
    }
  
    print(grid);

    auto num_cells = count_cells(grid);
    evaluate(grid, num_cells);

    State state;
    state.row       = 1;
    state.col       = 1;
    state.from      = Down;
    state.grid      = grid;
    state.num_cells = num_cells;
    complete(state);
}


void run(const char* filename)
{
    auto lines = aoc::read_lines(filename);
    solve(lines);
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
