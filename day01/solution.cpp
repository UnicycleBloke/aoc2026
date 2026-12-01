#include "utils.h"


template <typename T>
auto part1(const T& input)
{
    aoc::timer timer;

    // This method seems a little clunky. 
    // Probably something much neater with ranges/views.

    // Use a map to count the number of each ID.
    map<int, int> counts;
    for (auto [id]: input)
        counts[id] = counts[id] + 1;

        
    // Create a vector of ID+count pairs.
    struct Item
    {
        int id;
        int count;
    };
    vector<Item> items;
    for (auto [id, count]: counts)
        items.push_back({id, count});

    // Sort the vector with highest counts at the front.
    sort(items.begin(), items.end(), [](Item& a, Item& b) { return a.count > b.count; });

    // Use the front three items. 
    size_t result = items[0].id * items[1].id * items[2].id;
    return result;
}


template <typename T>
auto part2(T& input)
{
    aoc::timer timer;

    // Identical to P1 except the that the vector is sorted the other way.

    map<int, int> counts;
    for (auto [id]: input)
        counts[id] = counts[id] + 1;

    struct Item
    {
        int id;
        int count;
    };
    vector<Item> items;
    for (auto [id, count]: counts)
        items.push_back({id, count});

    sort(items.begin(), items.end(), [](Item& a, Item& b) { return a.count < b.count; });

    size_t result = items[0].id * items[1].id * items[2].id;
    return result;
}


void run(const char* filename)
{
    auto lines = aoc::read_lines<int>(filename, R"((\d+))");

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
