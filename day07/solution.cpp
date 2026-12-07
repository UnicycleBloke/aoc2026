#include "utils.h"


enum class Type {At, From, Between};
struct Rule
{
    
    Type   type;
    int    xvalue;
    int    yvalue;
    string target;
    string source1;
    string source2;
};

using Point = pair<int, int>;


template <typename T>
Point find_coords(const string target, T& rules)
{
    const Rule& rule = rules[target];

    Point result;
    switch (rule.type)
    {
        case Type::At:
            result = Point{rule.xvalue, rule.yvalue};
            break;

        case Type::From:
        {
            auto [x1, y1] = find_coords(rule.source1, rules);
            result = Point{x1 + rule.xvalue, y1 + rule.yvalue};
            break;
        }

        case Type::Between:
        {
            auto [x1, y1] = find_coords(rule.source1, rules);
            auto [x2, y2] = find_coords(rule.source2, rules);
            // Tried three different calculations here, with three different results.
            // The result for Part1 was not affected.
            result = Point{x1 + (x2 - x1)/2, y1 + (y2 - y1)/2};
            break;
        }
    }

    return result;
}


template <typename T>
auto part1(T& rules)
{
    aoc::timer timer;

    auto [x, y] = find_coords("SHOVEL", rules);
    cout << x << "," << y << "\n";

    return 0;
}


template <typename T>
auto part2(T& rules)
{
    aoc::timer timer;

    // X does not mark the spot. I got: 54,-18; 54,-19; 54,-20 with different between calculations.
    // auto [x, y] = find_coords("X", rules);
    // cout << x << "," << y << "\n";

    // // Tried drawing the image but got a crash - it would be enormous.
    // // Tried removing blank rows and columns but the result looked like nothing. Did it wrong?
    // // Tried finding a point with neighbours at +N/-N x/y offsets
    // // Not 0,0 (has four neighbours at equal offsets) -> 71,18
    // // Not 10257,12789 (xoffset looks wrong) -> 0,45


    set<Point>    points;
    // set<int>      xvalues;
    // set<int>      yvalues;
    for (const auto& [target, rule]: rules)
    {
        Point p = find_coords(target, rules);
        points.insert(p);
        // xvalues.insert(rule.xvalue);
        // yvalues.insert(rule.yvalue); 
    }

    // // // cout << xvalues.size() << "\n";
    // // // cout << yvalues.size() << "\n";

    // // // int xi = 0;
    // // // map<int, int> xmap;
    // // // for (auto v: xvalues)
    // // //     xmap[v] = xi++;

    // // // int yi = 0;
    // // // map<int, int> ymap;
    // // // for (auto v: yvalues)
    // // //     ymap[v] = yi++;

    // // // set<Point> points2;
    // // // for (auto [x, y]: points)
    // // //     points2.insert(Point{xmap[x], ymap[y]});

    // // // // for (auto [x, y]: points2)
    // // // //     cout << x << "," << y << "\n";


    // // // vector<char> row(xmap.size(), '.');
    // // // vector<vector<char>> grid(ymap.size(), row);
    // // // for (auto [x, y]: points2)
    // // //     grid[x][y] = 'X';

    // // // for (auto r: grid)
    // // // {
    // // //     for (auto c: r)
    // // //         cout << c;
    // // //     cout << "\n";
    // // // }

    for (auto [x1, y1]: points)
    {
        for (auto [x2, y2]: points)
        {
            if (x2 < x1) continue;
            if (y2 < y1) continue;

            auto dx = x2 - x1;
            auto dy = y2 - y1;
            if ((dx == 0) && (dy == 0)) continue;
            
            // if (points.find(Point{x1 - dx, y1 - dy}) == points.end()) continue;
            // if (points.find(Point{x1 + dx, y1 - dy}) == points.end()) continue;
            // if (points.find(Point{x1 - dx, y1 + dy}) == points.end()) continue;

            if (points.find(Point{x1 - dx, y1 - dy}) == points.end()) continue;
            if (points.find(Point{x1 + dy, y1 - dx}) == points.end()) continue;
            if (points.find(Point{x1 - dy, y1 + dx}) == points.end()) continue;

            cout << x1 << "," << y1 << " -> " << dx << "," << dy << "\n";
        }
    }


    // // // for (auto [x, y]: points)
    // // // {
    // // //     // for (int d = 1; d < 50; ++d)
    // // //     // {
    // // //     //     if (points.find(Point{x - d, y - d}) == points.end()) continue;
    // // //     //     if (points.find(Point{x + d, y - d}) == points.end()) continue;
    // // //     //     if (points.find(Point{x - d, y + d}) == points.end()) continue;
    // // //     //     if (points.find(Point{x + d, y + d}) == points.end()) continue;
    // // //     //     cout << d << ":" << x << "," << y << "\n";
    // // //     // }
    // // //     cout << x << "," << y << "\n";
    // // // }

    return 0;
}




// A is at 10606,13707
// B is +17,-161 from A
// SHOVEL is between F and C

void run(const char* filename)
{
    auto rules1 = aoc::read_lines<string,int,int>(filename, R"((\w+) is at ([+-]?\d+),([+-]?\d+))");
    auto rules2 = aoc::read_lines<string,int,int,string>(filename, R"((\w+) is ([+-]?\d+),([+-]?\d+) from (\w+))");
    auto rules3 = aoc::read_lines<string,string,string>(filename, R"((\w+) is between (\w+) and (\w+))");

    map<string, Rule> rules;
    for (auto [t, x, y]: rules1)
    {
        //cout << a << " is at " << b << "," << c << "\n";
        Rule rule;
        rule.type   = Type::At;
        rule.target = t;
        rule.xvalue = x;
        rule.yvalue = y;
        rules[t]    = rule; 
    }
    for (auto [t, x, y, s1]: rules2)
    {
        //cout << a << " is " << b << "," << c << " from " << d << "\n";
        Rule rule;
        rule.type    = Type::From;
        rule.target  = t;
        rule.xvalue  = x;
        rule.yvalue  = y;
        rule.source1 = s1;
        rules[t]     = rule; 
    }
    for (auto [t, s1, s2]: rules3)
    {
        //cout << a << " is between " << b << " and " << c << "\n";
        Rule rule;
        rule.type    = Type::Between;
        rule.target  = t;
        rule.source1 = s1;
        rule.source2 = s2;
        rules[t]     = rule; 
    }

    auto p1 = part1(rules);
    cout << "Part1: " << p1 << '\n';

    auto p2 = part2(rules);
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
