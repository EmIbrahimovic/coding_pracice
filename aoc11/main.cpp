#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

long long reverse_op(long long acc, long long num, bool neg)
{
    // curr = xyz - old -> old = xyz - curr
    // curr = xyz + old -> old = curr - xyz
    if (neg)
    {
        acc = num - acc;
    }
    else {
        acc -= num;
    }

    return acc;
}

long long do_op(long long acc, long long num, bool neg, string comp, long long y) {
    if (comp == ">" && acc > y) {
        if (neg) acc *= -1;
        acc += num;
    } else if (comp == "<" && acc < y) {
        if (neg) acc *= -1;
        acc += num;
    } else if (comp == "x") {
        if (neg) acc *= -1;
        acc += num;
    }
    return acc;
}

int run_it(long long acc, vector<vector<string> > instructions) {
    
    for (int i = 0; i < instructions.size(); i++)
    {
        vector<string> stuff = instructions[i];
        string op = stuff[3];
        long long num;
        bool neg = 0;
        if (op == "+") {
            num = stoll(stuff[4]);
        } else {
            num = stoll(stuff[2]);
            neg = 1;
        }


        string comp = "x";
        long long y;

        if (stuff.size() == 9) {
            comp = stuff[7];
            y = stoll(stuff[8]);
        }

        
        acc = do_op(acc, num, neg, comp, y);
    }

    return acc;

}

int main()
{
    ifstream fin("d11.txt");
    istringstream ss;

    long long acc = 2026;

    vector<vector<string> > instructions;

    string line;
    while (getline(fin, line)) {
        ss = istringstream(line);

        vector<string> stuff;
        string thing;
        while (ss >> thing) {
            stuff.push_back(thing);
        }

        instructions.push_back(stuff);
    }

    set<long long> possible;
    possible.insert(acc);

    for (int i = instructions.size() - 1; i >= 0; i--)
    {
        set<long long> new_possible;

        vector<string> stuff = instructions[i];
        string op = stuff[3];
        long long num;
        bool neg = 0;
        if (op == "+") {
            num = stoll(stuff[4]);
        } else {
            num = stoll(stuff[2]);
            neg = 1;
        }


        string comp = "x";
        long long y;

        if (stuff.size() == 9) {
            comp = stuff[7];
            y = stoll(stuff[8]);
        }
        // cout << op << " " << num << " " << neg << " " << comp << " " << y << endl;

        for (long long acc : possible) {
            // cout << acc << endl;
            long long modd = acc;

            modd = reverse_op(acc, num, neg);
            // cout << modd << endl;

            if (comp == "x") {
                new_possible.insert(modd);
            } else {
                if (comp == ">") {
                    if (modd > y) new_possible.insert(modd);
                    if (acc <= y) new_possible.insert(acc);
                } else if (comp == "<") {
                    if (modd < y) new_possible.insert(modd);
                    if (acc >= y) new_possible.insert(acc);
                }
            } 

        }

        possible = new_possible;
        cout << i << ": " << possible.size() << endl;
    }

    // cout << run_it(412, instructions) << endl;

    // for (int i = 0; i < possible.size(); i++) 
    cout << possible.size() << endl;

    return 0;
}
