#include "utils.h"


// Using the numeric limites causes overflows with naive range adjustments.
// I spent an age trying to make intelligent adjusments to account for infinity.
// They seemed to work but I just couldn't get the overall calculation to work.
// In the end, I used smaller values and hope Eric was being kind.
constexpr long kPosInf = 0xFFFF'FFFF'FFFF;
constexpr long kNegInf = -kPosInf;
//constexpr auto kNegInf = numeric_limits<long>::min();
//constexpr auto kPosInf = numeric_limits<long>::max();


// Run the program over ranges of numbers
using Range = pair<long, long>;


// Probably overkill on parsing the input.
struct Rule 
{
    // e.g. acc = acc + offset if threshold > acc
    enum Type { Add, Sub, AddIf, SubIf };
    Type type{};
    long offset{};
    long threshold{};
    char condition{};
};


// Part1.
template <typename T>
auto run_program(const T& rules, long init)
{
    long acc = init;
    for (auto [op, v1, v2, t]: rules)
    {
        bool test;
        switch (t)
        {
            case '>': test = (acc > v2); break;
            case '<': test = (acc < v2); break;
        }
        
        switch (op)
        {
            case Rule::Add:   
                acc = acc + v1; 
                break;

            case Rule::AddIf: 
                if (test) 
                    acc = acc + v1; 
                break;

            case Rule::Sub:   
                acc = v1 - acc; 
                break;

            case Rule::SubIf: 
                if (test) 
                    acc = v1 - acc; 
                break;
        } 

        //cout << acc << "\n";
    }

    return acc;
}


template <typename T>
auto run_program4(const T& rules)
{
    // Count the ways each subrange is reached. 
    // We care about the subrange [2026, 2026]
    map<Range, size_t> ranges;    
    // Initialise with the entire number line.
    ranges[{kNegInf, kPosInf}] = 1;

    for (const auto& rule: rules)
    {
        // Left and right ranges to deal with splitting.
        map<Range, size_t> remain;    
        map<Range, size_t> modify;    
        switch (rule.type)
        {
            case Rule::Add:
            case Rule::Sub:
                // No ranges are split. All are modified by the rule.
                modify = ranges;
                break;

            case Rule::AddIf:
            case Rule::SubIf:
                // Each may split into two parts. Only one is modified by the rule.
                for (auto [range, count]: ranges)
                {
                    // I struggled for ages to get the correct logic for splitting 
                    // and reflecting the ranges. In the end I caved and looked at 
                    // another solution to get a hint. I was so close it's ridiculous.
                    // https://github.com/rrutkows/aoc_py/tree/main
                    auto [beg, end] = range;

                    if (rule.condition == '<')
                    {
                        if (beg >= rule.threshold)
                            remain[{beg, end}] += count; 
                        else if (end < rule.threshold)
                            modify[{beg, end}] += count; 
                        else
                        {
                            modify[{beg, rule.threshold - 1}] += count; 
                            remain[{rule.threshold, end}]     += count; 
                        }
                    }
                    else // (rule.condition == '<')
                    {
                        if (end <= rule.threshold)
                            remain[{beg, end}] += count; 
                        else if (beg > rule.threshold)
                            modify[{beg, end}] += count; 
                        else
                        {
                            modify[{rule.threshold + 1, end}] += count; 
                            remain[{beg, rule.threshold}]     += count; 
                        }    
                    }                
                }
                break;
        }

        map<Range, size_t> ranges2;    
        switch (rule.type)
        {
            case Rule::Add:
            case Rule::AddIf:
                for (auto [range, count]: modify)
                {
                    auto [beg, end] = range;
                    ranges2[{beg + rule.offset, end + rule.offset}] += count; 
                }
                break;

            case Rule::Sub:
            case Rule::SubIf:
                for (auto [range, count]: modify)
                {
                    auto [beg, end] = range;
                    ranges2[{rule.offset - end, rule.offset - beg}] += count; 
                }
                break;
        }
        for (auto [range, count]: remain)
        {
            ranges2[range] += count;
        }
    
        ranges = ranges2;
    }

    size_t total = 0;
    for (auto [range, count]: ranges)
    {
        auto [beg, end] = range;
        if ((beg <= 2026) && (end >= 2026)) total += count;
    }

    return total;
}


template <typename T>
auto part1(const T& rules)
{
    aoc::timer timer;
    return run_program(rules, 2026);
}


template <typename T>
auto part2(T& rules)
{
    aoc::timer timer;
    return run_program4(rules);
}


void run(const char* filename)
{
    auto lines = aoc::read_lines(filename);

    vector<Rule> rules;
    for (const auto& line: lines)
    {
        {
            bool matched = false;
            auto rule = aoc::parse_line<long>( R"(acc = acc \+ ([+-]?\d+))", line, matched);
            if (matched)
            {
                auto [v1] = rule;
                rules.push_back(Rule{Rule::Add, v1, 0, ' '});
            }
        }
        {
            bool matched = false;
            auto rule = aoc::parse_line<long>(R"(acc = ([+-]?\d+) - acc)", line, matched);
            if (matched)
            {
                auto [v1] = rule;
                rules.push_back(Rule{Rule::Sub, v1, 0, ' '});
            }
        }
        {
            bool matched = false;
            auto rule = aoc::parse_line<long,char,long>(R"(acc = acc \+ ([+-]?\d+) if acc ([<>]) ([+-]?\d+))", line, matched);
            if (matched)
            {
                auto [v1, t, v2] = rule;
                rules.push_back(Rule{Rule::AddIf, v1, v2, t});
            }
        }
        {
            bool matched = false;
            auto rule = aoc::parse_line<long,char,long>(R"(acc = ([+-]?\d+) - acc if acc ([<>]) ([+-]?\d+))", line, matched);
            if (matched)
            {
                auto [v1, t, v2] = rule;
                rules.push_back(Rule{Rule::SubIf, v1, v2, t});
            }
        }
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
