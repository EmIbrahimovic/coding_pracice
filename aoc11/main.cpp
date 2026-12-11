#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

struct instr {
    long long num;
    bool neg;
    char comp;
    long long y;
};

struct intvl {
    long long start;
    long long end;
};

long long reverse_op(long long acc, long long num, bool neg)
{
    // curr = xyz - old -> old = xyz - curr
    // curr = xyz + old -> old = curr - xyz

    // if my output is an interval (start, end)
    // i have the original interval (start, end)
    // i have the modified interval (startmod, endmod)
    // then my input interval is either (start, y] of [y, end) or nothing
    // in parallel, it can be (startmod, y), (y, endmod)
    // finally, merge all intervals

    if (neg)
    {
        acc = num - acc;
    }
    else {
        acc -= num;
    }

    return acc;
}

long long do_op(long long acc, long long num, bool neg, char comp, long long y) {
    if (comp == '>' && acc > y) {
        if (neg) acc *= -1;
        acc += num;
    } else if (comp == '<' && acc < y) {
        if (neg) acc *= -1;
        acc += num;
    } else if (comp == 'x') {
        if (neg) acc *= -1;
        acc += num;
    }
    return acc;
}

long long run_it(long long acc, vector<instr>& instructions) {
    
    for (int i = 0; i < instructions.size(); i++)
    {
        const auto& stuff = instructions[i];
        acc = do_op(acc, stuff.num, stuff.neg, stuff.comp, stuff.y);
    }

    return acc;

}

int main()
{
    ifstream fin("d11.txt");
    istringstream ss;

    long long acc = 2026;

    vector<instr > instructions;

    string line;
    while (getline(fin, line)) {
        ss = istringstream(line);

        vector<string> stuff;
        string thing;
        while (ss >> thing) {
            stuff.push_back(thing);
        }

        instr instruction;
        string op = stuff[3];
        instruction.neg = 0;
        if (op == "+") {
            instruction.num = stoll(stuff[4]);
        } else {
            instruction.num = stoll(stuff[2]);
            instruction.neg = 1;
        }

        instruction.comp = 'x';
        instruction.y = 0;

        if (stuff.size() == 9) {
            instruction.comp = stuff[7][0];
            instruction.y = stoll(stuff[8]);
        }

        instructions.push_back(instruction);
    }

    vector<long long> possible;
    possible.push_back(acc);

    for (int i = instructions.size() - 1; i >= 0; i--)
    {
        vector<long long> new_possible;

        const auto& stuff = instructions[i];
        // cout << op << " " << num << " " << neg << " " << comp << " " << y << endl;

        for (long long acc : possible) {
            // cout << acc << endl;
            long long modd = acc;

            modd = reverse_op(acc, stuff.num, stuff.neg);
            // cout << modd << endl;

            if (stuff.comp == 'x') {
                new_possible.push_back(modd);
            } else {
                if (stuff.comp == '>') {
                    if (modd > stuff.y) new_possible.push_back(modd);
                    if (acc <= stuff.y) new_possible.push_back(acc);
                } else if (stuff.comp == '<') {
                    if (modd < stuff.y) new_possible.push_back(modd);
                    if (acc >= stuff.y) new_possible.push_back(acc);
                }
            } 

        }

        possible.swap(new_possible);
        sort(possible.begin(), possible.end());
        unique(possible.begin(), possible.end());
        cout << i << ": " << possible.size() << endl;
    }

    // cout << run_it(412, instructions) << endl;

    // for (int i = 0; i < possible.size(); i++) 
    cout << possible.size() << endl;

    return 0;
}
