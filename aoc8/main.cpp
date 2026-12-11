#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

int sl;
string seed;

map<long long, char> lmapping;

char find_letter(long long idx) {
    if (lmapping.count(idx)) return lmapping[idx];

    if (idx < seed.length()) {
        return seed[idx];
    }

    long long lo = 0, hi = 1e10;
    unsigned long long mid;
    while (lo < hi) {
        mid = lo + (hi - lo + 1) / 2;

        if (mid * (mid + 1) / 2 <= idx - sl) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }

    // cout << "idx " <<  idx << endl;
    // cout << "lo " << lo << endl;
    unsigned long long i = lo;
    long long k = idx - sl - i * (i + 1) / 2;

    lmapping[idx] = find_letter(2 * i - k);
    return lmapping[idx];
}

int main()
{
    ifstream fin("d8.txt");

    string trash;
    long long start, length;

    fin >> trash >> seed;
    fin >> trash >> trash >> start;
    fin >> trash >> trash >> length;

    start += 100000000000000; //1e14;

    string text = seed;
    sl = seed.length();

    string password = "";
    for (long long idx = start - 1; idx < start + length - 1; idx++) {
        password += find_letter(idx);
    }
    cout << password << endl;

    return 0;
}
