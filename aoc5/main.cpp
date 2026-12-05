#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <sstream>

using namespace std;

vector<string> buttons;
vector<string> but_seq;

unsigned long long sum;

set<int> all_nums;
set<int> prev_nums;

int transform(int num, string button) {

    int len = button.size();

    if (button[1] == '*') {
        int a = stoi(button.substr(2, len - 3));
        return a * num;
    }

    if (button[1] == '/') {
        int a = stoi(button.substr(2, len - 3));
        return num / a;
    }

    int arr = 0;
    for (arr = 0; arr < len; arr++) {
        if (button[arr] == '-') break;
    }

    if (button[arr] == '-') { // ->
        string numstr = to_string(num);
        string a = button.substr(1, arr - 1);
        string b = button.substr(arr+2, len - 2 - 2 - a.size());

        int i = 0;
        string newnum = "";
        while (i + a.size() <= numstr.size()) {
            if (numstr.substr(i, (int)a.size()) == a) {
                newnum += b;
                i += a.size();
            } else {
                newnum += numstr[i];
                i++;
            }
        }
        newnum += numstr.substr(numstr.size() - a.size(), a.size() - 1);

        return stoi(newnum);
    }

    if (len >= 5 && button.substr(1, 3) == "oct") {
        stringstream ss;
        ss << oct << num;
        ss >> dec >> num;
        return num;
    }

    if (len >= 6 && button.substr(1, 4) == "bksp") {
        return num / 10;
    }

    if (num == 0) return stoi(button.substr(1, len - 2));
    return stoi(to_string(num) + button.substr(1, len - 2));
}

void getnums(int currnum, int n)
{
    if (n == 3) {
        if (all_nums.count(currnum)) return;
        sum += currnum;
        all_nums.insert(currnum);
        // cout << currnum << ": ";
        // for (int i = 0; i < n; i++) cout << but_seq[i] << " ";
        // cout << endl;
        return;
    }

    for (int i = 0; i < (int)buttons.size(); i++) {
        but_seq.push_back(buttons[i]);
        getnums(transform(currnum, buttons[i]), n + 1);
        but_seq.pop_back();
    }
}

int ct = 0;
void evolve()
{
    cout << "clocktick " << ct++ << endl;
    set<int> new_nums;

    for (int num : prev_nums) {
        for (int i = 0; i < buttons.size(); i++) {
            int newnum = transform(num, buttons[i]);

            if (newnum >= 10000) continue;

            if (all_nums.count(newnum) == 0) {
                new_nums.insert(newnum);
                all_nums.insert(newnum);
                sum += newnum;
                // cout << newnum << endl;
            }
        }
    }

    // if (ct == 2) return;
    if (new_nums.size() == 0) return;

    prev_nums = new_nums;
    evolve();
}

int main()
{
    ifstream fin("d5.txt");
    
    string button;

    while (fin >> button) {
        buttons.push_back(button);
    }

    // getnums(0, 0);

    all_nums.insert(0);
    prev_nums.insert(0);

    evolve();

    cout << sum << endl;

    return 0;
}
