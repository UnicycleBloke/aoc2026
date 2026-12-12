#include "utils.h"


struct Rule 
{
    enum Type { Add, Sub, AddIf, SubIf };
    Type type{};
    long value1{};
    long value2{};;
    char test{};
};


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


constexpr auto kNegInf = -1000000; //numeric_limits<long>::min();
constexpr auto kPosInf =  1000000; //numeric_limits<long>::max();


// Run the program over ranges of numbers
using Range = pair<long, long>;
// struct Range
// {
//     long beg = kNegInf;
//     long end = kPosInf;
// };


template <typename T>
auto run_program4(const T& rules)
{
    set<Range> ranges;
    // Initialise with the entire number line.
    ranges.insert(Range{kNegInf, kPosInf});

    for (auto [op, v1, v2, t]: rules)
    {
        set<Range> ranges2;

        auto insert_range = [&](long beg, long end)
        {
            cout << "  range [" << beg << "," << end << ") " << (end - beg) << "\n";
            if (beg <= kNegInf) cout << "--------------------------------------- -INF\n";
            if (end >= kPosInf) cout << "--------------------------------------- +INF\n";
            //if (beg <= end)
            if (beg < end)
            {
                ranges2.insert({beg, end});
            }
        };

        for (auto [beg, end]: ranges)
        {
            cout << "\n";
            cout << "  input [" << beg << "," << end << ") " << (end - beg) << "\n";

            switch (op)
            {
                case Rule::Add:
                {
                    cout << "Rules acc = acc + " << v1 << "\n";
                    // acc = acc + v1; 
                    auto beg2 = (beg == kNegInf) ? kNegInf : beg + v1;                    
                    auto end2 = (end == kPosInf) ? kPosInf : end + v1;                    
                    insert_range(beg2, end2);
                    break;
                }

                case Rule::Sub:   
                {
                    cout << "Rules acc = " << v1 << " - acc\n";
                    // acc = v1 - acc; 
                    auto beg2 = (end == kPosInf) ? kNegInf : v1 - end + 1;                    
                    auto end2 = (beg == kNegInf) ? kPosInf : v1 - beg + 1;                    
                    insert_range(beg2, end2);
                    break;
                }

                case Rule::AddIf:     
                {                       
                    // Split the range into two parts. One part may have zero length.
                    //                    v2     
                    // -----------------------------------------
                    //   beg [------] end |
                    //                 [--|----] 
                    //                    |          [----]
                    cout << "Rules acc = acc + " << v1 << " if acc " << t << " " << v2 << "\n";
                    if (t == '<')
                    {
                        auto beg1 = min(beg, v2);
                        auto end1 = min(end, v2);
                        auto beg2 = max(beg, v2);
                        auto end2 = max(end, v2 + 1);

                        // if (acc < v2) acc = acc + v1; 
                        beg1 = (beg1 == kNegInf) ? kNegInf : beg1 + v1;                    
                        end1 = (end1 == kPosInf) ? kPosInf : end1 + v1;                    
                        insert_range(beg1, end1);
                        insert_range(beg2, end2);
                    }
                    else // >
                    {
                        auto beg1 = min(beg, v2);
                        auto end1 = min(end, v2 + 1);
                        auto beg2 = max(beg, v2 + 1);
                        auto end2 = max(end, v2 + 1);

                        // if (acc > v2) acc = acc + v1; 
                        beg2 = (beg2 == kNegInf) ? kNegInf : beg2 + v1;                    
                        end2 = (end2 == kPosInf) ? kPosInf : end2 + v1;                    
                        insert_range(beg1, end1);
                        insert_range(beg2, end2);
                    }
                    break;    
                }
    
                case Rule::SubIf: 
                {
                    cout << "Rules acc = " << v1 << " - acc if acc " << t << " " << v2 << "\n";
                    if (t == '<')
                    {
                        auto beg1 = min(beg, v2);
                        auto end1 = min(end, v2);
                        auto beg2 = max(beg, v2);
                        auto end2 = max(end, v2 + 1);

                        // if (acc < v2) acc = v1 - acc; 
                        auto beg1a = (end1 == kPosInf) ? kNegInf : v1 - end1 + 1;                    
                        auto end1a = (beg1 == kNegInf) ? kPosInf : v1 - beg1 + 1;                    
                        insert_range(beg1a, end1a);
                        insert_range(beg2, end2);
                    }
                    else // >
                    {
                        auto beg1 = min(beg, v2);
                        auto end1 = min(end, v2 + 1);
                        auto beg2 = max(beg, v2 + 1);
                        auto end2 = max(end, v2 + 1);

                        // if (acc > v2) acc = v1 - acc; 
                        auto beg2a = (end2 == kPosInf) ? kNegInf : v1 - end2 + 1;                    
                        auto end2a = (beg2 == kNegInf) ? kPosInf : v1 - beg2 + 1;                    
                        insert_range(beg1, end1);
                        insert_range(beg2a, end2a);
                    }
                    break;
                }
            } 

            //cout << acc << "\n";
        }
    
        ranges = ranges2;

        size_t total = 0;
        for (auto [beg, end]: ranges)
        {
            total += (end > beg) ? (end - beg) : 0;            
            cout << "final " << beg << " to " << end << " " << (end - beg) << " total " << total << "\n";
        }
        cout << "\n";
    }

    return 0;
}



template <typename T>
auto run_program2(const T& rules)
{
    // Uses a BFS approach to calculate all possible value in the previous 
    // instruction which results in the current value. This works on the test data
    // leads to a combinatorial explosion with more conditional instructions. 
    // Could combination the non-conditional expressions to save time.

    // Run the program in reverse.
    //reverse(rules.begin(), rules.end());

    // Backtrack the branches.
    set<long> accs;
    accs.insert(2026);

    size_t count = rules.size();
    for (size_t i: aoc::range(count))
    // for (auto [op, v1, v2, t]: rules)
    {
        auto [op, v1, v2, t] = rules[count - 1 - i];

        set<long> accs2;
        for (long acc: accs)
        {
            switch (op)
            {                
                case Rule::Add:   
                    // Instruction
                    // Forward: acc' = acc  + v1
                    // Reverse: acc  = acc' - v1
                    accs2.insert(acc - v1);
                    break;
    
                case Rule::Sub:   
                    // Instruction
                    // Forward: acc' = v1 - acc
                    // Reverse: acc  = v1 - acc'
                    accs2.insert(v1 - acc);
                    break;

                case Rule::AddIf: 
                    if (t == '<')
                    {
                        // Instruction
                        // Forward: if ( acc        < v2) acc' = acc  + v1
                        // Reverse: if ((acc' - v1) < v2) acc  = acc' - v1
                        if ((acc - v1) < v2) accs2.insert(acc - v1);
                        
                        // Implied
                        // Forward: if (acc  >= v2) acc' = acc
                        // Reverse: if (acc' >= v2) acc  = acc'
                        if (acc >= v2) accs2.insert(acc);
                    }
                    else
                    {
                        // Instruction
                        // Forward: if ( acc        > v2) acc' = acc  + v1
                        // Reverse: if ((acc' - v1) > v2) acc  = acc' - v1
                        if ((acc - v1) > v2) accs2.insert(acc - v1);
                        
                        // Implied
                        // Forward: if (acc  <= v2) acc' = acc
                        // Reverse: if (acc' <= v2) acc  = acc'
                        if (acc <= v2) accs2.insert(acc);
                    }
                    break;
    
                case Rule::SubIf: 
                    if (t == '<')
                    {
                        // Instruction
                        // Forward: if ( acc        <  v2) acc' = v1 - acc
                        // Reverse: if ((v1 - acc') <  v2) acc  = v1 - acc'
                        if ((v1 - acc) < v2) accs2.insert(v1 - acc);
                        
                        // Implied
                        // Forward: if (acc  >= v2) acc' = acc
                        // Reverse: if (acc' >= v2) acc  = acc'
                        if (acc >= v2) accs2.insert(acc);
                    }
                    else
                    {
                        // Instruction
                        // Forward: if ( acc        > v2) acc' = v1 - acc
                        // Reverse: if ((v1 - acc') > v2) acc  = v1 - acc'
                        if ((v1 - acc) > v2) accs2.insert(v1 - acc);
                        
                        // Implied
                        // Forward: if (acc  <= v2) acc' = acc
                        // Reverse: if (acc' <= v2) acc  = acc'
                        if (acc <= v2) accs2.insert(acc);
                    }
                    break;
            }
        }

        accs = accs2;
        cout << i << " " << accs.size() << "\n";
    }

    cout << accs.size() << "\n";

    long result = 0;
    for (long acc: accs)
    {
        long id = run_program(rules, acc);
        cout << acc << " -> " << id << "\n";
        if (id == 2026) ++result;

    }

    return result;
}


// This is a DFS type approach. Still need a way to cull the search space. I thought the cache would deal 
// with repeated items, but apparently not. I've done something wrong or the tree does not have duplicate nodes. 
// Or something.
template <typename T>
size_t run_program3(const T& rules, long acc, size_t index, map<pair<size_t, long>, size_t>& cache)
{
    //cout << acc << " " << index << " " << cache.size() << "\n";

    size_t count = rules.size();
    if (index == count) return 1;

    auto item = pair<size_t, long>{index, acc};
    if (cache.find(item) != cache.end()) return cache[item];

    size_t total = 0;
    auto [op, v1, v2, t] = rules[count - index - 1];
    switch (op)
    {                
        case Rule::Add:   
            total += run_program3(rules, acc - v1, index + 1, cache);
            break;

        case Rule::Sub:   
            total += run_program3(rules, v1 - acc, index + 1, cache);
            break;

        case Rule::AddIf: 
            if (t == '<')
            {
                if ((acc - v1) < v2) total += run_program3(rules, acc - v1, index + 1, cache);
                if (acc >= v2) total += run_program3(rules, acc, index + 1, cache);
            }
            else
            {
                if ((acc - v1) > v2) total += run_program3(rules, acc - v1, index + 1, cache);
                if (acc <= v2) total += run_program3(rules, acc, index + 1, cache);
            }
            break;

        case Rule::SubIf: 
            if (t == '<')
            {
                if ((v1 - acc) < v2) total += run_program3(rules, v1 - acc, index + 1, cache);
                if (acc >= v2) total += run_program3(rules, acc, index + 1, cache);
            }
            else
            {
                if ((v1 - acc) > v2) total += run_program3(rules, v1 - acc, index + 1, cache);
                if (acc <= v2) total += run_program3(rules, acc, index + 1, cache);
            }
            break;
    }

    cache[item] = total;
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
    //return run_program2(rules);
    
    // map<pair<size_t, long>, size_t> cache;
    // return run_program3(rules, 2026, 0, cache);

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
