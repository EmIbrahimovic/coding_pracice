#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

int main() {
    
    ifstream fin("d4.txt");
    ofstream fout("out.txt");
    
    string code;
    vector<char> pattern;

    int sum = 0;
    string actual_code = "";
    while (fin >> code) {
        actual_code += code;

        int n = code.size();
        int l;
        for (l = 1; l < n; l++) {
            pattern.assign(l, '?');

            bool nowork = false;
            for (int i = 0; i < n; i++) {
                if (pattern[i % l] == '?')
                    pattern[i % l] = code[i];
                else if (pattern[i % l] != '?' && code[i] != '?' && code[i] != pattern[i % l]) {
                    nowork = true;
                    break;
                }
            }

            if (!nowork) {
                break;
            }
        }

        fout << l << endl;
        sum += l;
    }
    cout << sum << endl;

    // ---

    int n = actual_code.size();
    int l;
    for (l = 1; l < n; l++) {
        pattern.assign(l, '?');

        bool nowork = false;
        for (int i = 0; i < n; i++) {
            if (pattern[i % l] == '?')
                pattern[i % l] = actual_code[i];
            else if (pattern[i % l] != '?' && actual_code[i] != '?' && actual_code[i] != pattern[i % l]) {
                nowork = true;
                break;
            }
        }

        if (!nowork) {
            break;
        }
    }

    cout << l << endl;
    cout << n << endl;

    return 0;
}
