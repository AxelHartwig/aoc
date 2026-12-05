#include <iostream>
#include <fstream>
#include <set>
#include <vector>
#include <regex>
#include <string>
#include <sstream>
#include <algorithm>
#include <queue>

using namespace std;



int main() {
    std::ifstream File("input.txt");
    std::set<int> reachable_numbers;
    reachable_numbers.insert(0);

    std::string in;
    std::vector<std::string> instructions;
    while(File >> in) {
        instructions.push_back(in);
    }

    vector<vector<string>> instruction_permutations;

    for(int i = 0; i<instructions.size(); i++) {
        for(int j = 0; j<instructions.size(); j++) {
            for(int k = 0; k<instructions.size(); k++) {
                vector<string> temp;
                temp.push_back(instructions[i]);
                temp.push_back(instructions[j]);
                temp.push_back(instructions[k]);

                instruction_permutations.push_back(temp);
            }
        }
    }

    static const std::regex appendA(R"(\[(\d)\])");
    static const std::regex multiplyA(R"(\[\*(\d)\])");
    static const std::regex divideA(R"(\[/(\d)\])");
    static const std::regex replaceA(R"(\[(\d)->(\d)\])");
    std::smatch match;
    
    for(int i = 0; i<instruction_permutations.size(); i++) {
        int current_num = 0;
        for(int j = 0; j<instruction_permutations[i].size(); j++) {
            string instruction = instruction_permutations[i][j];
            if(regex_match(instruction, match, appendA)) {
                int a = std::stoi(match[1].str());
                if(current_num == 0) {
                    current_num = a;
                } else {
                    current_num = current_num * 10 + a;
                }
            } else if(regex_match(instruction, match, multiplyA)) {
                int a = std::stoi(match[1].str());
                current_num *= a;
            } else if(regex_match(instruction, match, divideA)) {
                int a = std::stoi(match[1].str());
                current_num /= a;
            } else if(regex_match(instruction, match, replaceA)) {
                char a = match[1].str()[0];
                char b = match[2].str()[0];

                std::string s = std::to_string(current_num);
                std::replace(s.begin(), s.end(), a, b);
                current_num = std::stoi(s);
            } else if(instruction == "[oct]") {
                int result = 0;
                int place = 1;

                while (current_num > 0) {
                    result += (current_num % 8) * place;
                    place *= 10;
                    current_num /= 8;
                }

                current_num = result;
            } else if(instruction == "[bksp]") {
                current_num /= 10;
            }
            reachable_numbers.insert(current_num);
        }
        reachable_numbers.insert(current_num);
    }

    int part1 = 0;
    for(int i : reachable_numbers) {
        part1 += i;
    }

    cout << "Part 1: " << part1 << endl;


    long part2 = 0;
    reachable_numbers.clear();
    reachable_numbers.insert(0);
    queue<int> q;
    q.push(0);

    while(!q.empty()) {
        int current_num = q.front();
        q.pop();

        for(string instruction : instructions) {
            int next_num = current_num;
            if(regex_match(instruction, match, appendA)) {
                int a = std::stoi(match[1].str());
                if(next_num == 0) {
                    next_num = a;
                } else {
                    next_num = next_num * 10 + a;
                }
            } else if(regex_match(instruction, match, multiplyA)) {
                int a = std::stoi(match[1].str());
                next_num *= a;
            } else if(regex_match(instruction, match, divideA)) {
                int a = std::stoi(match[1].str());
                next_num /= a;
            } else if(regex_match(instruction, match, replaceA)) {
                char a = match[1].str()[0];
                char b = match[2].str()[0];

                std::string s = std::to_string(next_num);
                std::replace(s.begin(), s.end(), a, b);
                next_num = std::stoi(s);
            } else if(instruction == "[oct]") {
                int result = 0;
                int place = 1;

                while (next_num > 0) {
                    result += (next_num % 8) * place;
                    place *= 10;
                    next_num /= 8;
                }

                next_num = result;
            } else if(instruction == "[bksp]") {
                next_num /= 10;
            }


        
            if(next_num > 9999) {
                continue;
            }

            if(reachable_numbers.insert(next_num).second) {
                q.push(next_num);
            }
        }
        
    }

    for (int val : reachable_numbers) {
        part2 += val;
    }

    cout << "Part 2: " << part2 << endl;

}