#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

map<int, vector<int> > graph; 

int n;
vector<int> corners;

vector<int> path;

void make_path(int s, int t, map<int, int>& parent) {
    path = vector<int>();

    int u = t;
    while (u != s) {
        path.push_back(u);
        u = parent[u];
    }
    path.push_back(s);
    reverse(path.begin(), path.end());
}

void find_path(int s, int t)
{
    queue<int> q;
    map<int, int> parent;

    q.push(s);
    parent[s] = -1;

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        if (u == t) {
            make_path(s, t, parent);
            return;
        }

        for (int i = 0; i < (int)graph[u].size(); i++) {
            int v = graph[u][i];

            if (!parent.count(v)) {
                parent[v] = u;
                q.push(v);
            }
        }
    }
}

void printvec(vector<int> vec) {
    for (int i = 0; i < (int)vec.size(); i++) {
        cout << vec[i] << " ";
    }
    cout << endl;
}

pair<int, int> get_coords(int id)
{
    find_path(id, corners[0]);
    vector<int> p0(path);
    find_path(id, corners[1]);
    vector<int> p1(path);
    find_path(id, corners[2]);
    vector<int> p2(path);

    int l0 = p0.size();
    int l1 = p1.size();
    int l2 = p2.size();

    int d01 = (l1 + l0 - n) / 2;
    int d02 = (l2 + l0 - n) / 2;

    return make_pair(d01, d02);
}

int main()
{
    ifstream fin("d6.txt");
    

    string line;
    while (fin >> line) {        
        int dash = line.find('-');
        string fst = line.substr(0, dash);
        line = line.substr(dash + 1, line.size() - dash - 1);

        string other;
        stringstream ss(line);

        if (graph.count(stoi(fst)) == 0) graph[stoi(fst)] = vector<int>();
        while (getline(ss, other, ',')) {
            graph[stoi(fst)].push_back(stoi(other));            
            graph[stoi(other)].push_back(stoi(fst));
        }
    }
    
    for (pair<int, vector<int> > key : graph) {
        if (key.second.size() == 2) {corners.push_back(key.first);}
    }

    cout << "corners: ";
    printvec(corners);

    find_path(corners[0], corners[1]);
    vector<int> edge01(path);

    find_path(corners[0], corners[2]);
    vector<int> edge02(path);
    
    find_path(corners[0], corners[3]);
    vector<int> edge03(path);

    if (edge01.size() == edge03.size()) {
        swap(edge02, edge03);
        swap(corners[2], corners[3]);
    } else if (edge02.size() == edge03.size()) {
        swap(edge03, edge01);
        swap(corners[3], corners[1]);
    }

    find_path(corners[2], corners[3]);
    vector<int> edge23(path);

    n = edge23.size();
    int s = edge01[n / 2], t = edge23[n / 2];
    
    find_path(s, t);
    vector<int> middle_edge(path);
    cout << "middle edge: ";
    printvec(middle_edge);

    cout << "our guy" << endl;
    cout << middle_edge[n / 2] << endl;

    pair<int, int> coords1 = get_coords(1);
    pair<int, int> coords2 = get_coords(2);
    pair<int, int> coords3 = get_coords(3);
    pair<int, int> coords2026 = get_coords(2026);
    cout << coords1.first << " " << coords1.second << endl;
    cout << coords2.first << " " << coords2.second << endl;
    cout << coords3.first << " " << coords3.second << endl;
    cout << coords2026.first << " " << coords2026.second << endl;

    return 0;
}
