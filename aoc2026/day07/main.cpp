#include <iostream>
#include <fstream>
#include <tuple>
#include <unordered_map>
#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <cmath>
#include <stack>

using namespace std;

struct instruction {
    int action; //0 = A+dx, B+dy, 1=A+B/2
    vector<string> ids; //related ids
    int dx;
    int dy; //for a+dx
};


tuple<int,int> getPosition(string curr_id, unordered_map<string, tuple<int,int>> &known_positions, unordered_map<string, instruction> &unkown_positions) {
    if(known_positions.count(curr_id) > 0) {
        return known_positions[curr_id];
    }

    if(unkown_positions.count(curr_id) > 0) {
        instruction instr = unkown_positions[curr_id];

        if(instr.action == 0) {
            int x, y;
            std::tie(x,y) = getPosition(instr.ids[0], known_positions, unkown_positions);
            
            tuple<int, int> newcoords = {x+instr.dx, y+instr.dy};
            known_positions[curr_id] = newcoords;
            return newcoords;
        } else if(instr.action == 1) {
            int x1, y1, x2, y2;
            std::tie(x1,y1) = getPosition(instr.ids[0], known_positions, unkown_positions);
            std::tie(x2,y2) = getPosition(instr.ids[1], known_positions, unkown_positions);

            tuple<int,int> newcoords = {(x1+x2)/2, (y1+y2)/2};
            known_positions[curr_id] = newcoords;
            return newcoords;
        }
        
    }

    
}

int main() {
    std::ifstream File("input.txt");

    unordered_map<string, tuple<int,int>> known_positions;
    unordered_map<string, instruction> unkown_positions;

    vector<vector<string>> all_lines;
    
    string line;
    while(getline(File, line)) {
        std::istringstream iss(line);
        std::vector<std::string> split_line;
        std::string word;
 

        while (iss >> word) {
            split_line.push_back(word);
        }
        
        all_lines.push_back(split_line);

        string id = split_line[0];

        if(split_line[2] == "at") {
            string s = split_line[3];
            size_t pos = s.find(',');
            int a = std::stoi(s.substr(0, pos));
            int b = std::stoi(s.substr(pos + 1));
            tuple<int,int> coord = {a,b};

            known_positions[id] = coord;
        } else if(split_line[3] == "from") {
            string other = split_line[4];
            string s = split_line[2];
            size_t pos = s.find(',');
            int a = std::stoi(s.substr(0, pos));
            int b = std::stoi(s.substr(pos + 1));

            vector<string> ids = {other};
            instruction instr = {0,ids,a,b};
            unkown_positions[id] = instr;
        } else if(split_line[2] == "between") {
            vector<string> ids = {split_line[3], split_line[5]};
            instruction instr = {1, ids, 0, 0};
            unkown_positions[id] = instr;
        }
    }

    int x,y;
    std::tie(x,y) = getPosition("SHOVEL", known_positions, unkown_positions);

    cout << "SHOVEL is at: " << x << "," << y << endl; 


    unordered_map<string, int> id_to_col;
    vector<string> col_to_id;

    for (int i = 0; i < all_lines.size(); i++) {
        vector<string> split_line = all_lines[i];
        string lhs = split_line[0];
        if (id_to_col.count(lhs) == 0) {
            id_to_col[lhs] = col_to_id.size();
            col_to_id.push_back(lhs);
        }

        if (split_line[3] == "from") {
            string other = split_line[4];
            if (id_to_col.count(other) == 0) {
                id_to_col[other] = col_to_id.size();
                col_to_id.push_back(other);
            }
        } else if (split_line[2] == "between") {
            string a = split_line[3];
            string b = split_line[5];
            if (id_to_col.count(a) == 0) {
                id_to_col[a] = col_to_id.size();
                col_to_id.push_back(a);
            }
            if (id_to_col.count(b) == 0) {
                id_to_col[b] = col_to_id.size();
                col_to_id.push_back(b);
            }
        }
    }

    int N = col_to_id.size();
    vector<vector<double>> mat;

    for (int i = 0; i < all_lines.size(); i++) {
        vector<string> split_line = all_lines[i];
        vector<double> row(N + 2, 0.0);
        int lhs = id_to_col[split_line[0]];

        if (split_line[2] == "at") {
            string s = split_line[3];
            size_t pos = s.find(',');
            row[lhs] = 1.0;
            row[N] = std::stod(s.substr(0, pos));
            row[N + 1] = std::stod(s.substr(pos + 1));
        } else if (split_line[3] == "from") {
            string s = split_line[2];
            size_t pos = s.find(',');
            int other = id_to_col[split_line[4]];
            row[lhs] = 1.0;
            row[other] = -1.0;
            row[N] = std::stod(s.substr(0, pos));
            row[N + 1] = std::stod(s.substr(pos + 1));
        } else if (split_line[2] == "between") {
            int a = id_to_col[split_line[3]];
            int b = id_to_col[split_line[5]];
            row[lhs] = 2.0;
            row[a] = -1.0;
            row[b] = -1.0;
        }

        mat.push_back(row);
    }

    int M = mat.size();
    int r = 0;
    for (int c = 0; c < N && r < M; c++) {
        int pivot = r;
        for (int i = r + 1; i < M; i++) {
            if (std::abs(mat[i][c]) > std::abs(mat[pivot][c])) {
                pivot = i;
            }
        }
        if (std::abs(mat[pivot][c]) < 1e-9) {
            continue;
        }
        std::swap(mat[r], mat[pivot]);

        double div = mat[r][c];
        for (int j = c; j < N + 2; j++) {
            mat[r][j] /= div;
        }

        for (int i = 0; i < M; i++) {
            if (i != r && std::abs(mat[i][c]) > 1e-9) {
                double factor = mat[i][c];
                for (int j = c; j < N + 2; j++) {
                    mat[i][j] -= factor * mat[r][j];
                }
            }
        }
        r++;
    }

    int x_col = id_to_col["X"];
    for (int i = 0; i < M; i++) {
        if (std::abs(mat[i][x_col] - 1.0) < 1e-9) {
            long long ans_x = std::llround(mat[i][N]);
            long long ans_y = std::llround(mat[i][N + 1]);
            cout << "X is at: " << ans_x << "," << ans_y << endl;
            break;
        }
    }

    return 0;
}


