#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <algorithm>
#include <map>
#include <tuple>

using namespace std;

int ngrids;
vector<vector<string> > grids;

vector<int> d1;
vector<int> d2;

vector<map<pair<int, int>, int > > dists;

bool is_valid(int grid_i, pair<int, int> u)
{
    int n = grids[grid_i].size();
    int m = grids[grid_i][0].size();

    bool valididx = 0 <= u.first && u.first < n;
    valididx &= 0 <= u.second && u.second < m;

    return grids[grid_i][u.first][u.second] != '#';
}

void num_steps(int grid_i, vector<pair<int, int> > sources)
{
    queue<pair<int, int> > q;
    for (pair<int, int> source : sources) {
        q.push(source);
        dists[grid_i][source] = 0;
    }

    while (!q.empty()) {
        pair<int, int> u = q.front();
        q.pop();

        cout << dists[grid_i][u] << endl;

        for (int i = 0; i < 4; i++) {
            pair<int, int> v = make_pair(u.first + d1[i], u.second + d2[i]);

            if (is_valid(grid_i, v) && dists[grid_i].count(v) == 0) {
                dists[grid_i][v] = dists[grid_i][u] + 1;
                q.push(v);
            }
        }
    }
}

bool win_condition(vector<pair<int, int> > sources, vector<pair<int, int> > targets) {
    for (int i = 0; i < sources.size(); i++) if (sources[i] != targets[i]) return 0;
    return 1;
}

vector<pair<int, int> > step(int grid_i, vector<pair<int, int> > state, int i) {
    vector<pair<int, int> > newstate;
    for (pair<int, int> loc : state) {
        pair<int, int> newloc = make_pair(loc.first + d1[i], loc.second + d2[i]);

        if (is_valid(grid_i, newloc)) {
            newstate.push_back(newloc);
        } else {
            newstate.push_back(loc);
        }
    }

    return newstate;
}

int num_nd_steps(int gridi, vector<pair<int, int> > &sources, vector<pair<int, int> > &targets) 
{
    queue<vector<pair<int, int> > > q;
    q.push(sources);
    map<vector<pair<int, int> >, int> dist;
    dist[sources] = 0;


    while (!q.empty()) {
        vector<pair<int, int> > u = q.front();
        q.pop();

        // cout << dist[u] << endl;

        for (int i = 0; i < 4; i++) {

            vector<pair<int, int> > v = step(gridi, u, i);

            if (dist.count(v) == 0) {
                dist[v] = dist[u] + 1;

                if (win_condition(v, targets)) return dist[v];
                q.push(v);
            }
        }
    }
    // for (pair<int, int> source : sources) {
    //     q.push(source);
    //     dists[grid_i][source] = 0;
    // }
    return -1;
}

int main()
{
    ifstream fin("d10-1.txt");

    vector<vector<pair<int, int>> > sources;
    vector<vector<pair<int, int>> > targets;

    d1 = { 0,  0, 1, -1 };
    d2 = { -1, 1, 0,  0 };

    int i = 0;
    ngrids = 1;
    grids.push_back(vector<string>()); 
    sources.push_back(vector<pair<int, int> >()); 
    targets.push_back(vector<pair<int, int> >()); 
    dists.push_back(map<pair<int, int>, int > ());

    string line;
    while (getline(fin, line))
    {
        if (line.length() == 0) { 
            i++; ngrids++;
            grids.push_back(vector<string>()); 
            sources.push_back(vector<pair<int, int> >()); 
            targets.push_back(vector<pair<int, int> >()); 
            dists.push_back(map<pair<int, int>, int > ());
            continue;
        }
        
        grids[i].push_back(line);

        for (int c = 0; c < line.size(); c++) {
            if (line[c] == '@') {
                sources[i].push_back(make_pair(grids[i].size() - 1, c));
            }
            if (line[c] == 'S') targets[i].push_back(make_pair(grids[i].size() - 1, c));

        }
    }

    long long product = 1;
    for (int gridi = 0; gridi < ngrids; gridi++) {
        // num_steps(gridi, sources[gridi]);

        int d = num_nd_steps(gridi, sources[gridi], targets[gridi]);
        if (d == 0) d = 1;

        // int d = 0;
        // for (int j = 0; j < targets[gridi].size(); j++) {
        //     d += dists[gridi][targets[gridi][j]];
        // }
        // if (d == 0) d = 1;
        product *= d;
        cout << d << endl;
    }

    cout << product << endl;

    return 0;
}
