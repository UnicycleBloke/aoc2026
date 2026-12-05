#include "utils.h"


enum class Opcode { None, Mul, Div, Replace, Octal, RTrim};


struct Button
{
    long   digit1{};
    long   digit2{};
    Opcode opcode{Opcode::None};
};


struct Display
{
    void apply(const Button& button)
    {
        long old_value = value;
        switch (button.opcode)
        {
            case Opcode::None:
                value = value * 10 + button.digit1; 
                break;
            
            case Opcode::Mul:
                value = value * button.digit1;
                break;

            case Opcode::Div:
                value = value / button.digit1;
                break;
                
            case Opcode::Replace:
            {
                // Cheaper to loop over value % 9, value % 99, value % 999, ... ?
                auto value_str = aoc::replace(to_string(value), 
                    to_string(button.digit1), to_string(button.digit2));
                value = stol(value_str);
                break;
            }
                
            case Opcode::Octal:
                value = to_octal(value);
                break;

            case Opcode::RTrim:
                value = value / 10;
                break;
        }

        if (value > 9999)
            value = old_value; 
    }

    long to_octal(long value)
    {
        // A bit expensive probably.
        string str;
        while (value > 0)
        {
            str.push_back('0' + (value % 8));
            value /= 8;
        }
        reverse(str.begin(), str.end());
        return (str.size()) ? stol(str) : 0;
    }

    long value{};
};


void press_some_buttons(long count, Display display, const vector<Button>& buttons, set<long>& values)
{
    if (count == 0) return;

    for (auto i: aoc::range(buttons.size()))
    {
        Display display2{display};
        display2.apply(buttons[i]);  
        values.insert(display2.value);
        press_some_buttons(count - 1, display2, buttons, values);
    }            
}


void press_many_buttons(Display display, const vector<Button>& buttons, set<long>& values)
{
    for (auto i: aoc::range(buttons.size()))
    {
        Display display2{display};
        display2.apply(buttons[i]);  
        if (values.find(display2.value) == values.end())
        {
            values.insert(display2.value);
            press_many_buttons(display2, buttons, values);
        }
    }            
}


template <typename T>
auto part1(const T& buttons)
{
    aoc::timer timer;
    set<long> values;
    press_some_buttons(3, Display{}, buttons, values);
    return accumulate(values.begin(), values.end(), 0);
}


template <typename T>
auto part2(const T& buttons)
{
    aoc::timer timer;
    set<long> values;
    press_many_buttons(Display{}, buttons, values);
    return accumulate(values.begin(), values.end(), 0);
}


void run(const char* filename)
{
    auto lines = aoc::read_lines(filename);
    auto items = aoc::split(lines[0], " ");

    vector<Button> buttons;
    for (const string& item: items)
    {
        Button button{};

        for (char c: item) 
        {
            switch (c)
            {
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    if (button.opcode == Opcode::Replace)
                        button.digit2 = c - '0'; 
                    else
                        button.digit1 = c - '0'; 
                    break;

                case '*': button.opcode = Opcode::Mul;     break;
                case '/': button.opcode = Opcode::Div;     break;
                case '>': button.opcode = Opcode::Replace; break;
                case 'o': button.opcode = Opcode::Octal;   break;
                case 'b': button.opcode = Opcode::RTrim;   break;

                default: break;
            }
        }

        buttons.push_back(button);
    }

    auto p1 = part1(buttons);
    cout << "Part1: " << p1 << '\n';

    auto p2 = part2(buttons);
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
