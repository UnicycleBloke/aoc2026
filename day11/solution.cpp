#include "utils.h"


constexpr auto kNegInf = -1000000;
constexpr auto kPosInf =  1000000;
//constexpr auto kNegInf = numeric_limits<long>::min();
//constexpr auto kPosInf = numeric_limits<long>::max();

// Run the program over ranges of numbers
using Range = pair<long, long>;

struct Rule 
{
    enum Type { Add, Sub, AddIf, SubIf };
    Type type{};
    long value1{};
    long value2{};;
    char test{};
};


long exec(const Rule& rule, long acc)
{
    auto [op, v1, v2, t] = rule;    

    bool test;
    switch (t)
    {
        case '>': test = (acc > v2); break;
        case '<': test = (acc < v2); break;
    }

    switch (op)
    {
        case Rule::Add:   
            if (acc == kNegInf) return kNegInf;
            if (acc == kPosInf) return kPosInf;
            acc = acc + v1; 
            break;

        case Rule::AddIf: 
            if (test) 
            {
                if (acc == kNegInf) return kNegInf;
                if (acc == kPosInf) return kPosInf;
                acc = acc + v1; 
            }
            break;

        case Rule::Sub:   
            if (acc == kNegInf) return kPosInf;
            if (acc == kPosInf) return kNegInf;
            acc = v1 - acc; 
            break;

        case Rule::SubIf: 
            if (test) 
            {
                if (acc == kNegInf) return kPosInf;
                if (acc == kPosInf) return kNegInf;
                acc = v1 - acc; 
            }
            break;
    } 

    return acc;
};


bool test_rule(const Rule& rule, const char* name, long acc)
{
    long res = exec(rule, acc);
    bool del = res != acc;
    if (del)
        cout << "Test " << name << ": "<< acc << " -> " << exec(rule, acc) << " DIFFER by " << (res - acc) << " or " << (res + acc) << "\n";
    else
        cout << "Test " << name << ": "<< acc << " -> " << exec(rule, acc) << "\n";
    return false;
}


bool test_add(const Rule& rule, const Range& in, const Range& out1, const Range& out2, long p)
{
    auto [op, v1, v2, t] = rule;    
    auto [b, e]   = in;
    auto [b1, e1] = out1;
    auto [b2, e2] = out2;

    bool result = true;
    if (exec(rule, b) != b1)  { result = false; cout << "unexpected: b != b1  \n"; }
    if (b != kNegInf)
    {
        if (exec(rule, b+1) != (b1+1)) { result = false; cout << "unexpected: b+1 != b1+1 " << exec(rule, b+1) << " != "<< (b1+1) << "\n"; }
        if (exec(rule, b+2) != (b1+2)) { result = false; cout << "unexpected: b+2 != b1+2 " << exec(rule, b+2) << " != "<< (b1+2) << "\n"; }
    } 
    if (exec(rule, e) != e1)  { result = false; cout << "unexpected: e != e1  \n"; }
    if (e != kPosInf)
    {
        if (exec(rule, e-1) != (e1-1)) { result = false; cout << "unexpected: e-1 != e1-1 " << exec(rule, e-1) << " != "<< (e1-1) << "\n"; }
        if (exec(rule, e-2) != (e1-2)) { result = false; cout << "unexpected: e-2 != e1-2 " << exec(rule, e-2) << " != "<< (e1-2) << "\n"; }
    } 

    return result;
}


bool test_sub(const Rule& rule, const Range& in, const Range& out1, const Range& out2, long p)
{
    auto [op, v1, v2, t] = rule;    
    auto [b, e]   = in;
    auto [b1, e1] = out1;
    auto [b2, e2] = out2;

    bool result = true;
    if (exec(rule, b) != e1)  { result = false; cout << "unexpected: b != e1 " << exec(rule, b) << " != "<< e1 << "\n"; }
    if (b != kNegInf)
    {
        if (exec(rule, b+1) != (e1-1)) { result = false; cout << "unexpected: b+1 != e1-1 " << exec(rule, b+1) << " != "<< (e1-1) << "\n"; }
        if (exec(rule, b+2) != (e1-2)) { result = false; cout << "unexpected: b+2 != e1-2 " << exec(rule, b+2) << " != "<< (e1-2) << "\n"; }
    } 
    if (exec(rule, e) != e1)  { result = false; cout << "unexpected: e != e1  \n"; }
    if (e != kPosInf)
    {
        if (exec(rule, e-1) != (b1+1)) { result = false; cout << "unexpected: e-1 != b1+1 " << exec(rule, e-1) << " != "<< (b1+1) << "\n"; }
        if (exec(rule, e-2) != (b1+2)) { result = false; cout << "unexpected: e-2 != b1+2 " << exec(rule, e-2) << " != "<< (b1+2) << "\n"; }
    } 

    return result;
}


bool test_addif(const Rule& rule, const Range& in, const Range& out1, const Range& out2, long p)
{
    // auto [op, v1, v2, t] = rule;    

    // auto [b, e]   = in;
    // auto [b1, e1] = out1;
    // auto [b2, e2] = out2;

    // if (b != kNegInf) 
    // {
    //     test_rule(rule, "b   ", b);
    //     test_rule(rule, "b+1 ", b+1);
    //     test_rule(rule, "b+2 ", b+2);
    // }

    // if (e  != kPosInf) 
    // {
    //     test_rule(rule, "e   ", e);
    //     test_rule(rule, "e-1 ", e-1);
    //     test_rule(rule, "e-2 ", e-2);
    // }

    // if ((p != kPosInf) && (p >= b) && (p <= e))
    // {
    //     test_rule(rule, "p-2 ", p-2);
    //     test_rule(rule, "p-1 ", p-1);
    //     test_rule(rule, "p   ", p);
    //     test_rule(rule, "p+1 ", p+1);
    //     test_rule(rule, "p+2 ", p+2);

    //     if (b1 != kNegInf) 
    //     {
    //         test_rule(rule, "b1  ", b1);
    //         test_rule(rule, "b1+1", b1+1);
    //         test_rule(rule, "b1+2", b1+2);
    //     }

    //     if (e2 != kPosInf) 
    //     {
    //         test_rule(rule, "e2  ", e2);
    //         test_rule(rule, "e2-1", e2-1);
    //         test_rule(rule, "e2-2", e2-2);
    //     }
    // }

    return false;       

}


bool test_subif(const Rule& rule, const Range& in, const Range& out1, const Range& out2, long p)
{
    return false;
}


bool test_rule(const Rule& rule, const Range& in, const Range& out1, const Range& out2, long p)
{
    switch (rule.type)
    {
        case Rule::Add:   return test_add(rule, in, out1, out2, p); break;
        case Rule::Sub:   return test_sub(rule, in, out1, out2, p); break;
        case Rule::AddIf: return test_addif(rule, in, out1, out2, p); break;
        case Rule::SubIf: return test_subif(rule, in, out1, out2, p); break;
    }
    return false;
}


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
    //ranges[{kNegInf, kPosInf}] = 1;

    ranges[{412, 412}] = 1;
    // ranges[{415, 416}] = 1; 
    // ranges[{421, 424}] = 1; 
    // ranges[{429, 430}] = 1; 
    // ranges[{433, 433}] = 1; 
    // ranges[{438, 438}] = 1; 
    // ranges[{441, 442}] = 1; 
    // ranges[{447, 447}] = 1;
    // ranges[{448, 450}] = 1; 
    // ranges[{455, 456}] = 1; 
    // ranges[{459, 460}] = 1; 
    // ranges[{463, 464}] = 1; 
    // ranges[{469, 472}] = 1; 
    // ranges[{477, 478}] = 1; 
    // ranges[{481, 481}] = 1; 
    // ranges[{486, 486}] = 1; 
    // ranges[{489, 490}] = 1; 
    // ranges[{495, 498}] = 1; 
    // ranges[{503, 504}] = 1; 
    // ranges[{507, 507}] = 1;

    for (const auto& rule: rules)
    {
        cout << "\n=================================================================\n";
        cout << "=================================================================\n\n";
        auto [op, v1, v2, t] = rule;

        map<Range, size_t> ranges2;

        auto insert_range = [&](long beg, long end, size_t count)
        {
            cout << "Insert:\n";
            cout << "    range [" << beg << ", " << end << "] count " << count;
            if (beg <= kNegInf) cout << "  --------------------------------------- -INF";
            else if (end >= kPosInf) cout << "  --------------------------------------- +INF";
            cout << "\n";

            //if (beg < end)
            // Closed ranges
            //if (beg <= end)
            {
                Range range{beg, end};
                ranges2[range] = ranges2[range] + count;
            }
            // else
            // {
            //     cout << "    empty range\n";
            // }
        };

        auto split_range = [&](long beg, long end, long pivot, char condition)
        {
            // +1 because acc > v2 is equivalent to acc < v2 + 1            
            long pivot2 = pivot - (condition == '<');
            
            array<Range, 2> result;
            result[0] = { min(beg, pivot2), min(end, pivot2) }; 
            //result[1] = { max(beg, pivot2), max(end, pivot2) };
            // Open ranges
            result[1] = { max(beg, pivot2+1), max(end, pivot2+1) };

            cout << "Split: " << (result[0].second - result[0].first) + (result[1].second - result[1].first) - (end - beg) << "\n";
            cout << "    in    [" << beg << ", " << end << "] if " << condition << " " << pivot << "\n";
            cout << "    out1  [" << result[0].first << ", " << result[0].second << "]\n";
            cout << "    out2  [" << result[1].first << ", " << result[1].second << "]\n";

            //test_rule(rule, {beg, end}, result[0], result[1], pivot);
            return result; 
        };

        // auto mirror_range = [](long beg, long end)
        // {
        //     // This range has 9 elements with values 3 to 11 inclusive. 12 is one past the end. 
        //     //    2   3   4   5   6   7   8   9   10  11  12  13  
        //     //  |   [beg|   |   |   |   |   |   |   |   |end]   |
        //     // Mirror this range about 0: it should have the values -11 to -3 inclusive.
        //     //   -12 -11 -10 -9  -8  -7  -6  -5  -4  -3  -2  
        //     //  |   [beg|   |   |   |   |   |   |   |   |end]   |
        //     auto beg2 = 1 - end; // 1 - 12 => -11                    
        //     auto end2 = 1 - beg; // 1 - 3  => -2
        //     if (beg == kNegInf) end2 = kPosInf;
        //     if (end == kPosInf) beg2 = kNegInf;
        //     cout << "Mirror: ";
        //     cout << "beg: " << beg2 << " = 1 - " << end << "  ";  
        //     cout << "end: " << end2 << " = 1 - " << beg << "\n";  
        //     return Range{beg2, end2};
        // };

        auto mirror_range = [](long beg, long end)
        {
            // Closed range
            // This range has 9 elements with values 3 to 11 inclusive. 12 is one past the end. 
            //    2   3   4   5   6   7   8   9   10  11  12  13  
            //  |   [beg|   |   |   |   |   |   |   |end|   |
            // Mirror this range about 0: it should have the values -11 to -3 inclusive.
            //   -12 -11 -10 -9  -8  -7  -6  -5  -4  -3  -2  
            //  |   [beg|   |   |   |   |   |   |   |end|   |
            auto beg2 = -end;
            auto end2 = -beg;
            if (beg == kNegInf) end2 = kPosInf;
            if (end == kPosInf) beg2 = kNegInf;
            cout << "Mirror:\n";
            cout << "    in    [" << beg << ", " << end << "]\n";
            cout << "    out   [" << beg2 << ", " << end2 << "]\n";
            return Range{beg2, end2};
        };

        auto shift_range = [](long beg, long end, long shift)
        {
            auto beg2 = beg + shift;                    
            auto end2 = end + shift;                    
            if (beg == kNegInf) beg2 = kNegInf;
            if (end == kPosInf) end2 = kPosInf;
            cout << "Shift:\n";
            cout << "    in    [" << beg << ", " << end << "] by " << shift << "\n";
            cout << "    out   [" << beg2 << ", " << end2 << "]\n";
           return Range{beg2, end2};
        };

        for (auto [range, count]: ranges)
        {
            auto [beg, end] = range;

            cout << "    input [" << beg << ", " << end << "]\n";

            switch (op)
            {
                case Rule::Add:
                {                    
                    cout << "Rules acc = acc + " << v1 << "\n";
                    auto [beg2, end2] = shift_range(beg, end, v1);
                    insert_range(beg2, end2, count);
                    break;
                }

                case Rule::Sub:   
                {
                    cout << "Rules acc = " << v1 << " - acc\n";
                    auto [beg1, end1] = mirror_range(beg, end);
                    auto [beg2, end2] = shift_range(beg1, end1, v1);
                    insert_range(beg2, end2, count);
                    break;
                }

                case Rule::AddIf:     
                {                       
                    cout << "Rules acc = acc + " << v1 << " if acc " << t << " " << v2 << "\n";

                    // Split the range into two parts. One part may have zero length.
                    //                    v2     
                    // -----------------------------------------
                    //   beg [------] end |
                    //                 [--|----] 
                    //                    |          [----]                
                    if (t == '<')
                    {
                        // acc = acc + v1 if acc < v2;
                        auto split = split_range(beg, end, v2, t);
                        {
                            auto [beg1, end1] = split[0];
                            auto [beg2, end2] = shift_range(beg1, end1, v1);
                            insert_range(beg2, end2, count);
                        }
                        {
                            auto [beg1, end1] = split[1];                        
                            insert_range(beg1, end1, count);
                        }
                    }
                    else // >
                    {
                        // acc = acc + v1 if acc > v2;
                        // +1 because acc > v2 is equivalent to acc < v2 + 1
                        auto split = split_range(beg, end, v2, t);
                        {
                            auto [beg1, end1] = split[0];                        
                            insert_range(beg1, end1, count);
                        }
                        {
                            auto [beg1, end1] = split[1];
                            auto [beg2, end2] = shift_range(beg1, end1, v1);
                            insert_range(beg2, end2, count);
                        }
                    }
                    break;    
                }
    
                case Rule::SubIf: 
                {
                    cout << "Rules acc = " << v1 << " - acc if acc " << t << " " << v2 << "\n";
                    if (t == '<')
                    {
                        // acc = v1 - acc if acc < v2;
                        auto split = split_range(beg, end, v2, t);
                        {
                            auto [beg1, end1] = split[0];
                            auto [beg2, end2] = mirror_range(beg1, end1);
                            auto [beg3, end3] = shift_range(beg2, end2, v1);
                            insert_range(beg3, end3, count);
                        }
                        {
                            auto [beg1, end1] = split[1];
                            insert_range(beg1, end1, count);
                        }
                    }
                    else // >
                    {
                        // acc = v1 - acc if acc > v2;
                        // +1 because acc > v2 is equivalent to acc < v2 + 1
                        auto split = split_range(beg, end, v2, t);
                        {
                            auto [beg1, end1] = split[0];
                            insert_range(beg1, end1, count);
                        }
                        {
                            auto [beg1, end1] = split[1];
                            auto [beg2, end2] = mirror_range(beg1, end1);
                            auto [beg3, end3] = shift_range(beg2, end2, v1);
                            insert_range(beg3, end3, count);
                        }
                    }
                    break;
                }
            } 

            //cout << acc << "\n";
        }
    
        ranges = ranges2;

        cout << "\n";
        cout << "final:\n";
        for (auto [range, count]: ranges)
        {
            auto [beg, end] = range;
            cout << "    range [" << beg << ", " << end << "] count " << count << "\n";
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
