#include "utils.h"


auto part1(const string& seed, size_t start, size_t length)
{
    aoc::timer timer;

    vector<char> buffer(start + length + 100, '.');
    for (auto i: aoc::range(seed.size()))
        buffer[i] = seed[i];

    size_t put    = seed.size();    
    size_t count  = 1;
    while (put < (start + length))
    {        
        size_t beg = count - 1;
        for (auto i: aoc::range(count))
        {
            // cout << count << " " << put << " " << get << " " << buffer[get+count-i-1] << "\n";
            // cout << count << " " << put << " " << get << " " << buffer[get+count-i-1] << "\n";
            buffer[put++] = buffer[beg+count-i-1];
        }
        ++count;
    }

    // string test = "abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc";

    // cout << "                                                           ^^^^^^^^    \n";
    // cout << test << "\n";
    // for (auto i: aoc::range(test.size()))
    // {
    //     cout << ((test[i] == buffer[i]) ? " " : "*");
    // }
    // cout << "\n";
    // for (auto c: buffer) 
    // {
    //     cout << c;
    //     if (c == '.') break;
    // }
    // cout << "\n";

    for (auto i: aoc::range(length))
    {
        cout << buffer[start + i - 1];
    }
    cout << "\n";

    return 0;
}


auto find_root(const string& seed, size_t index)
{
    size_t lower = 0;
    size_t upper = 0;
    size_t root  = 0;

    while (upper < index)
    {
        ++root;
        lower = seed.size() + root * (root - 1) / 2;
        upper = seed.size() + root * (root + 1) / 2;
        //cout << index << " r=" << root << " l=" << lower << " u=" << upper << "\n";
    }

    auto offset = upper - index;
    auto index2 = root + offset; 
    //cout << index << " -> " << index2 << "\n";
    return index2;

    //return root;
}

auto part2(const string& seed, size_t start, size_t length)
{
    aoc::timer timer;

    cout << sizeof(size_t) << "\n";

    start += 100'000'000'000'000;
    ostringstream os;

    for (auto pos: aoc::range(start, start + length))
    {
        aoc::timer timer;

        auto index = find_root(seed, pos);
        while (index > seed.size())
        {
            index = find_root(seed, index);
        }

        os << seed[index - 1];
        cout << pos << " -> " << seed[index - 1] << "\n";
    } 
    cout << "\n";
    cout << os.str() << "\n";

    return 0;
}


void run(const char* filename)
{
    auto lines1 = aoc::read_lines<string>(filename, R"(Seed: (\w+))");
    auto lines2 = aoc::read_lines<size_t>(filename, R"(Password start: (\d+))");
    auto lines3 = aoc::read_lines<size_t>(filename, R"(Password length: (\d+))");

    auto [seed]   = lines1[0];
    auto [start]  = lines2[0];
    auto [length] = lines3[0];

    //cout << seed << " " << start << " " << length << "\n";

    auto p1 = part1(seed, start, length);
    // cout << "Part1: " << p1 << '\n';

    auto p2 = part2(seed, start, length);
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
