#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

#define INF 1e9 + 7

pair<int, int> DEAD = make_pair(INF, INF);

map<string, pair<int, int> > points;
map<string, vector<string> > instructions;
map<string, vector<string> > i_fromothers;
// map<string, map<string, vector<string> > > all_connections;

set<string> processing;

pair<int, int> extract_loc(string instr)
{
    string p;
    istringstream ss(instr);

    if (instr.find("at") != -1) {
        // Z is at xcoord,ycoord
        ss >> p; // Z
        ss >> p; // is
        ss >> p; // at
        ss >> p; // xcoord,ycoord
    }

    if (instr.find("from") != -1) {
        // Y is -2,+8 from X
        ss >> p; // Y
        ss >> p; // is
        ss >> p; // xcoord,ycoord
    }

    pair<int, int> point;
    int comma = p.find(",");
    point.first = stoi(p.substr(0, comma));
    point.second = stoi(p.substr(comma + 1, p.length() - comma - 1));

    return point;
}

vector<string> extract_points(string instr)
{
    vector<string> points;
    string p;
    istringstream ss(instr);

    if (instr.find("between") != -1) {
        // Z is between X and Y
        ss >> p; // Z
        ss >> p; // is
        ss >> p; // between
        ss >> p; // X
        points.push_back(p);
        ss >> p; // and
        ss >> p; // Y
        points.push_back(p);
    }

    if (instr.find("from") != -1) {
        // Y is -2,+8 from X
        ss >> p; // Y
        ss >> p; // is
        ss >> p; // loc
        ss >> p; // from
        ss >> p; // X
        points.push_back(p);
    }

    return points;
}

pair<int, int> find_midpoint(string p, string q) 
{
    pair<int, int> ploc = points[p], qloc = points[q];
    return make_pair((ploc.first + qloc.first) / 2, (ploc.second + qloc.second) / 2);
}

pair<int, int> find_third_in_midpoint(string o, string n) 
{
    pair<int, int> oloc = points[o], nloc = points[n];
    return make_pair(2*oloc.first - nloc.first, 2*oloc.second - nloc.second);
}

pair<int, int> find_point_from(string p, pair<int, int> delta)
{
    pair<int, int> ploc = points[p];
    return make_pair(ploc.first + delta.first, ploc.second + delta.second);
}

bool find_point(string point)
{
    if (processing.count(point)) return 0;

    processing.insert(point);
    istringstream ss;
    // cout << "finding " << point << endl;
    if (points.count(point))
        return true;

    bool found = false;
    for (string instr : instructions[point]) {
        // cout << "processing: " << instr << endl;
        if (instr.find("at") != -1) {
            //  X is at 123,456
            points[point] = extract_loc(instr);
            found = true;
            break;
        }

        vector<string> neighs = extract_points(instr);
        if (instr.find("between") != -1) {
            // Z is between X and Y
            if (find_point(neighs[0]) && find_point(neighs[1])) {
                points[point] = find_midpoint(neighs[0], neighs[1]);
                found = true;
                break;
            }
        }

        if (instr.find("from") != -1) {
            // Y is -2,+8 from X
            pair<int, int> delta = extract_loc(instr);
            if (find_point(neighs[0])) {
                points[point] = find_point_from(neighs[0], delta);
                found = true;
                break;
            }
        }
    }

    if (found) return true;

    for (string instr : i_fromothers[point]) { 
        // cout << "considering " << instr << " for point " << point << endl;
        ss = istringstream(instr);
        string origin;
        ss >> origin;

        vector<string> neighs = extract_points(instr);
        if (instr.find("from") != -1) {
            // Y is -2,+8 from X
            pair<int, int> delta = extract_loc(instr);
            if (find_point(origin)) {
                points[point] = find_point_from(origin, make_pair(-delta.first, -delta.second));
                found = true;
                break;
            }
        }

        if (instr.find("between") != -1) {
            // Z is between X and Y
            if (neighs[1] != point) swap(neighs[0], neighs[1]);

            if (find_point(origin) && find_point(neighs[0])) {
                points[point] = find_third_in_midpoint(origin, neighs[0]);
                found = true;
                break;
            }
        }
    }
    processing.erase(point);
    if (!found) return false;

    return true;
}

int main()
{
    ifstream fin("d7.txt");

    // string atstr = "SHOVEL is at 124", fromstr = "SHOVEL is from 124";
    // int atfind = atstr.find("at"), fromfind = fromstr.find("at");
    // cout << atfind << endl;
    // cout << fromfind<< endl;

    string instr;
    while (getline(fin, instr)) {
        istringstream ss(instr);
        string p;
        ss >> p;

        instructions[p];
        instructions[p].push_back(instr);

        vector<string> neighs;
        int atlocation = instr.find("at");
        if (atlocation == -1) {// at not found 
            neighs = extract_points(instr);
            // cout << "neighs of " << p << " are " << neighs.size() << endl;
        }
        else if (atlocation > -1)
            points[p] = extract_loc(instr);
        // cout << instr << " " << atlocation << endl;
        
        i_fromothers[p];
        for (string neigh : neighs) {
            i_fromothers[neigh];
            i_fromothers[neigh].push_back(instr);
        }
        // all_connections[p];
        // for (string neigh : neighs) {
        //     all_connections[p][neigh];

        //     all_connections[neigh];
        //     all_connections[neigh][p];

        //     all_connections[p][neigh].push_back(line);
        //     all_connections[neigh][p].push_back(line);
        // }
    }

    cout << "constructed" << endl;

    while (!find_point("X")) {
        cout << points["X"].first << " " << points["X"].second << endl;
        if (points["X"] == make_pair(0, 0)) points.erase("X");
    }
    cout << points["X"].first << " " << points["X"].second << endl;
    
    return 0;
}
