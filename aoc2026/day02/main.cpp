#include <iostream>
#include <fstream>


//roygbv

int main() {
    std::ifstream File("input.txt");
    std::string roygbv = "roygbv";

    
    char curr = 'r';
    char in;
    int distance = 0;
    while(File.get(in)) {
        int in_index = roygbv.find(in);
        int curr_index = roygbv.find(curr);
        if(in_index <= curr_index) {
            distance += in_index + (6 - curr_index);
        } else {
            distance += in_index - curr_index;
        }
        curr = in;
    }
    
    std::cout << "Distance: " << distance << std::endl;
}