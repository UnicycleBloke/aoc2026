#include "utils.h"


// The solution entails Gaussian elimination to solve a system of equations. 


struct Point
{
    int x{};
    int y{};
};


// Represents a single row in the augmented matrix. 
// Each row is initially created from a line of the input.
struct Row
{
    Row(size_t size)
    : cols(size, 0)
    , point{}
    {
    }
    
    void print() const
    {
        for (auto col: cols)
            std::cout << col << ", ";

        std::cout << "| (" << point.x << "," << point.y << ")\n";
    }
    
    std::vector<int> cols;
    Point point;
};


// Probably overkill, but a little operator overloading simplifies the code 
// for the matrix operations.
Row operator+(const Row& r1, const Row& r2)
{
    auto size = r1.cols.size();
    Row r(size);
    for (int c = 0; c < size; ++c)
        r.cols[c] = r1.cols[c] + r2.cols[c];
    r.point = Point{r1.point.x + r2.point.x, r1.point.y + r2.point.y};
    return r;
}


Row operator-(const Row& r1, const Row& r2)
{
    auto size = r1.cols.size();
    Row r(size);
    for (int c = 0; c < size; ++c)
        r.cols[c] = r1.cols[c] - r2.cols[c];
    r.point = Point{r1.point.x - r2.point.x, r1.point.y - r2.point.y};
    return r;
}


Row operator*(const Row& r1, int scale)
{
    auto size = r1.cols.size();
    Row r(size);
    for (int c = 0; c < size; ++c)
        r.cols[c] = r1.cols[c] * scale;
    r.point = Point{r1.point.x * scale, r1.point.y * scale};
    return r;
}


Row operator/(const Row& r1, int scale)
{
    auto size = r1.cols.size();
    Row r(size);
    for (int c = 0; c < size; ++c)
        r.cols[c] = r1.cols[c] / scale;
    r.point = Point{r1.point.x / scale, r1.point.y / scale};
    return r;
}


void solve(vector<Row>& rows, map<size_t, string>& names)
{
    // The goal is a transform the matrix so the lower triangle is all 
    // zeroes.
    // The pivot is the current column. The 
    size_t pivot = 0;
    vector<size_t> pivots;

    for (size_t r1 = 0; r1 < rows.size(); ++r1)
    {
        auto& row1 = rows[r1];
        if (row1.cols[pivot] == 0)
        {
            while (true)
            {
                // Look for a row below to swap so we have a non-zer0 pivot.
                for (size_t r2 = r1 + 1; r2 < rows.size(); ++r2)
                {
                    auto& row2 = rows[r2];
                    if (row2.cols[pivot] != 0)
                    {
                        auto row = row1;
                        row1 = row2;
                        row2 = row;
                        break;
                    }
                }
                if (row1.cols[pivot] != 0)
                {
                    break;
                }
                else
                {
                    // Didn't find a row below. Try next column.
                    //cout << "++pivot\n";
                    ++pivot;
                }
            }
        }
        
        pivots.push_back(pivot);

        for (int r2 = r1 + 1; r2 < rows.size(); ++r2)
        {
            auto& row2 = rows[r2];

            int scale1 = row1.cols[pivot];
            int scale2 = row2.cols[pivot];
            if (scale2 != 0)
            {
                int gcd = aoc::gcd(scale1, scale2);    
                row1 = row1 * (scale2 / gcd);
                row2 = row2 * (scale1 / gcd);
                row2 = row2 - row1;
            }
        }

        ++pivot;
    }

    for (int r1 = 0; r1 < rows.size(); ++r1)
    {
        auto& row1 = rows[rows.size() - r1 - 1];
        pivot = pivots[rows.size() - r1 - 1];

        for (int r2 = r1 + 1; r2 < rows.size(); ++r2)
        {
            auto& row2 = rows[rows.size() - r2 - 1];

            int scale1 = row1.cols[pivot];
            int scale2 = row2.cols[pivot];
            if ((scale1 != 0) && (scale2 != 0))
            {
                int gcd = aoc::gcd(scale1, scale2);    
                row1 = row1 * (scale2 / gcd);
                row2 = row2 * (scale1 / gcd);
                row2 = row2 - row1;
            }
       }
    }

    map<string, Point> result;
    for (size_t r1 = 0; r1 < rows.size(); ++r1)
    {
        auto& row1 = rows[r1];
        pivot = pivots[r1];
        int scale = row1.cols[pivot];
        row1 = row1 / scale;
        result[names[pivot]] = row1.point;
    }

    auto s = result["SHOVEL"];
    cout << "SHOVEL " << s.x << "," << s.y << "\n"; 
    auto x = result["X"];
    cout << "X " << x.x << "," << x.y << "\n"; 
}


template <typename T>
auto part1(T& rules)
{
    aoc::timer timer;
    return 0;
}


template <typename T>
auto part2(T& rules)
{
    aoc::timer timer;
    return 0;
}


void run(const char* filename)
{
    auto rules1 = aoc::read_lines<string,int,int>(filename, R"((\w+) is at ([+-]?\d+),([+-]?\d+))");
    auto rules2 = aoc::read_lines<string,int,int,string>(filename, R"((\w+) is ([+-]?\d+),([+-]?\d+) from (\w+))");
    auto rules3 = aoc::read_lines<string,string,string>(filename, R"((\w+) is between (\w+) and (\w+))");

    size_t count = 0;
    set<string> targets;
    for (auto [t, x, y]: rules1)
    {
        ++count;
        targets.insert(t);
    }
    for (auto [t, x, y, s1]: rules2)
    {
        ++count;
        targets.insert(t);
        targets.insert(s1);
    }
    for (auto [t, s1, s2]: rules3)
    {
        ++count;
        targets.insert(t);
        targets.insert(s1);
        targets.insert(s2);
    }

    cout << "targets: " << targets.size() << "\n";
    cout << "rules:   " << count << "\n";

    count = 0;
    map<size_t, string> names;
    map<string, size_t> indices;
    for (auto t: targets)
    {
        names[count] = t;
        indices[t] = count;
        ++count;
    } 

    vector<Row> rows;  
    for (auto [t, x, y]: rules1)
    {
        Row row{targets.size()};
        row.cols[indices[t]] = 1;
        row.point            = Point{x, y};
        rows.push_back(row);
    }
    for (auto [t, x, y, s1]: rules2)
    {
        Row row{targets.size()};
        row.cols[indices[t]]  =  1;
        row.cols[indices[s1]] = -1;
        row.point             = Point{x, y};
        rows.push_back(row);
    }
    for (auto [t, s1, s2]: rules3)
    {
        Row row{targets.size()};
        row.cols[indices[t]]  =  2;
        row.cols[indices[s1]] = -1;
        row.cols[indices[s2]] = -1;
        rows.push_back(row);
    }

    solve(rows, names);
 
    size_t index = 0;
    for (const auto& row: rows)
    {
        cout << (index++) << ": ";
        row.print();
    }


    //auto p1 = part1(rules);
    // cout << "Part1: " << p1 << '\n';

    // auto p2 = part2(rules);
    // cout << "Part2: " << p2 << '\n';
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
