#include <iostream>
#include <fstream>
#include <vector>

int main () {
    std::ifstream inputFile("input.txt");

    std::vector<std::vector<char>> inputData;
    int part1 = 0;
    int part2 = 0;
    std::string in;

    while(std::getline(inputFile, in)) {
        inputData.push_back(std::vector<char>(in.begin(), in.end()));
    }

    for(int i = 0; i<inputData.size(); i++) {
        for(int j = 0; j<inputData[i].size(); j++) {
            if(inputData[i][j] == '#') {
                for(int k = 1; k+i<inputData.size() && k+j<inputData[i].size(); k++) {
                    if(inputData[i][j+k] == '#' && inputData[i+k][j] == '#' && inputData[i+k][j+k] == '#') {
                        part1++;
                    }
                }
            }
        }
    }



    for(int i = 0; i<inputData.size(); i++) {
        for(int j = 0; j<inputData[i].size(); j++) {
            if(inputData[i][j] == '#') {
                for(int r = 0; r<inputData.size(); r++) {
                    for(int c = 0; c<inputData[i].size(); c++) {
                        if(inputData[r][c] != '#') {
                            continue;
                        }

                        if(r == i && c == j) {
                            continue;
                        }

                        int dy = r - i;
                        int dx = c - j;


                        int r3 = i - dx, c3 = j + dy;
                        int r4 = r - dx, c4 = c + dy;

                        if (r3 >= 0 && r3 < inputData.size() && c3 >= 0 && c3 < inputData[i].size() && r4 >= 0 && r4 < inputData.size() && c4 >= 0 && c4 < inputData[i].size()) {
                            if (inputData[r3][c3] == '#' && inputData[r4][c4] == '#') {
                                    part2++;
                            }
                }
                    }
                }
            }
        }
    }

    part2 /= 4;;

    std::cout << part1 << std::endl;
    std::cout << part2 << std::endl;
}