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


template <typename T>
auto run_program2(const T& rules)
{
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
            bool test;
            switch (t)
            {   
                // AddIf 
                // Fwd: if (a1 >   v2 )       { a2 = a1 + v1 } else { a2 = a1 }               
                // Rev: if (a2 <= (v2 + v1) ) { a1 = a2 }      else { a1 = a2 - v1 }               

                // Fwd: if (a1 <   v2 )       { a2 = a1 + v1 } else { a2 = a1 }               
                // Rev: if (a2 >= (v2 + v1) ) { a1 = a2 }      else { a1 = a2 - v1 }               

                // SubIf 
                // Fwd: if (a1 >   v2 )         { a2 = a1 - v1 } else { a2 = a1 }               
                // Rev: if (a2 <= (v2 + v1) ) { a1 = a2 }      else { a1 = a2 - v1 }               
                case '>': test = (acc > v2); break;
                case '<': test = (acc < v2); break;
            }

            switch (op)
            {                
                case Rule::Add:   
                    //acc => acc + v1;
                    //acc - v1 <= acc;
                    accs2.insert(acc - v1);
                    break;
    
                case Rule::AddIf: 
                    //if (test) 
                    //    acc = acc + v1; 
                    accs2.insert(acc);
                    accs2.insert(acc - v1);
                    break;
    
                case Rule::Sub:   
                    //acc => v1 - acc; 
                    //acc => v1 - acc; 
                    accs2.insert(v1 - acc);
                    break;
    
                case Rule::SubIf: 
                    //if (test) 
                    //    acc = v1 - acc; 
                    accs2.insert(acc);
                    accs2.insert(v1 - acc);
                    break;
            }
        }

        accs = accs2;
    }

    cout << accs.size() << "\n";

    long result = 0;
    for (long acc: accs)
    {
        long id = run_program(rules, acc);
        //cout << acc << " -> " << id << "\n";
        if (id == 2026) ++result;

    }

    return result;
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
    return run_program2(rules);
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
