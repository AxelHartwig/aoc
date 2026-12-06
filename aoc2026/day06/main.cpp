#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <regex>
#include <unordered_map>
#include <queue>

using namespace std;

struct node {
    int id;
    vector<int> neighbours;


    void add_neighbour(int neighbour_id) {
        for(int i : neighbours) {
            if(i == neighbour_id) return;
        }

        neighbours.push_back(neighbour_id);
    }
};


int main() {
    std::ifstream File("input.txt");

    unordered_map<int, node> g;

    auto add_edge = [&](int u, int v) {
        g[u].id = u;
        g[v].id = v;
        g[u].add_neighbour(v);
        g[v].add_neighbour(u);
    };


    string line;
    static const std::regex splitLine(R"(^(\d+)-(\d+(?:,\d+)*)$)");
    std::smatch matches;

    while(File >> line) {
        std::regex_match(line, matches, splitLine);
        int source_id = std::stoi(matches[1].str());
        std::string list_str = matches[2].str();

        std::vector<int> neighbours;
        std::stringstream ss(list_str);
        std::string token;

        while (std::getline(ss, token, ',')) {
            neighbours.push_back(std::stoi(token));
        }

        for(int i : neighbours) {
            add_edge(source_id, i);
        }
    }
    
    //grid?

    int N = static_cast<int>(sqrt(g.size()));
    queue<int> q;
    int start_id;
    for (const auto& [id, node] : g) {
        if (node.neighbours.size() == 2) {
            start_id = id;
            break;
        }
    }

    q.push(start_id);
    unordered_map<int, int> dist_a;
    dist_a[start_id] = 0;

    int corner_a = start_id;
    while(!q.empty()) {
        int curr = q.front();
        q.pop();

        int next_dist = dist_a[curr] + 1;
        
        node curr_node = g[curr];

        for(int i : curr_node.neighbours) {
            if(dist_a.emplace(i, next_dist).second) {
                q.push(i);
            }
        }
    }

     for (const auto& [id, node] : g) {
        if (node.neighbours.size() == 2 && dist_a[id] == N-1 ) {
            start_id = id;
            break;
        }
    }


    q.push(start_id);
    unordered_map<int, int> dist_b;
    dist_b[start_id] = 0;
    int corner_b = start_id;
    while(!q.empty()) {
        int curr = q.front();
        q.pop();

        int next_dist = dist_b[curr] + 1;
        
        node curr_node = g[curr];

        for(int i : curr_node.neighbours) {
            if(dist_b.emplace(i, next_dist).second) {
                q.push(i);
            }
        }
    }



    for (const auto& [id, node] : g) {
        if(dist_a[id] == N-1 && dist_b[id] == N-1){
            cout << "Part 1: " << id << endl;
        }
    }



    int r1, r2, r3, r2026, c1, c2, c3, c2026;

    r1 = (dist_a[1] + dist_b[1] - (N-1))/2;
    r2 = (dist_a[2] + dist_b[2] - (N-1))/2;
    r3 = (dist_a[3] + dist_b[3] - (N-1))/2;
    r2026 = (dist_a[2026] + dist_b[2026] - (N-1))/2;

    c1 = (dist_a[1] - dist_b[1]+(N-1))/2;
    c2 = (dist_a[2] - dist_b[2]+(N-1))/2;
    c3 = (dist_a[3] - dist_b[3]+(N-1))/2;
    c2026 = (dist_a[2026] - dist_b[2026]+(N-1))/2;

    int newX1 = 47;
    int newX2 = 29;
    int newX3 = 56;
    int newY1 = 30;
    int newY2 = 59;
    int newY3 = 35;


    int a[8] = {1,  0, -1,  0,  1,  0, -1, 0};
    int b[8] = {0,  1,  0, -1,  0, -1,  0, 1};
    int c[8] = {0, -1,  0,  1,  0, -1,  0, 1};
    int d[8] = {1,  0, -1,  0, -1,  0,  1, 0};

    for(int i = 0; i<8; i++) {
        int dx = newX1 - (a[i]*r1 + b[i]*c1);
        int dy = newY1 - (c[i]*r1 + d[i]*c1);

        int x2 = dx + a[i]*r2 + b[i]*c2;
        int y2 = dy + c[i]*r2 + d[i]*c2;
        int x3 = dx + a[i]*r3 + b[i]*c3;
        int y3 = dy + c[i]*r3 + d[i]*c3;


        if(x2 == newX2 && y2 == newY2 && x3 == newX3 && y3 == newY3) {
            int x2026 = dx + a[i]*r2026 + b[i]*c2026;
            int y2026 = dy + c[i]*r2026 + d[i]*c2026;
            cout << x2026 << ',' << y2026 << endl;
        }
    }





    

    


    return 0;
}