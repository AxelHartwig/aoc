#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

    
using namespace std;

int main() {
    std::ifstream File("input.txt");
    std::vector<int> counts(1000, 0); 
    std::string line;
    
    int maxValue = 0;
    while(std::getline(File, line)) {
        int nbr = std::stoi(line);
        counts[nbr]++;

        if(nbr > maxValue) {
            maxValue = nbr;
        }
    }

    int largest = 0, secondLargest = 0, thirdLargest = 0;


    int least = 0, secondLeast = 0, thirdLeast = 0;

    for(int i = 0; i<=maxValue; i++) {
        if(counts[i] > counts[largest]) {
            thirdLargest = secondLargest;
            secondLargest = largest;
            largest = i;
        } else if(counts[i] > counts[secondLargest]) {
            thirdLargest = secondLargest;
            secondLargest = i;
        } else if(counts[i] > counts[thirdLargest]) {
            thirdLargest = i;
        }
    }

    counts[0] = 100000000;
    for(int i = 0; i<=maxValue; i++) {
        if(counts[i] == 0) continue;
        if(counts[i] < counts[least]) {
            thirdLeast = secondLeast;
            secondLeast = least;
            least = i;
        } else if(counts[i] < counts[secondLeast]) {
            thirdLeast = secondLeast;
            secondLeast = i;
        } else if(counts[i] < counts[thirdLeast]) {
            thirdLeast = i;
        }
    }

    cout << largest << endl;
    cout << secondLargest << endl;
    cout << thirdLargest << endl;
    cout << least << endl;
    cout << secondLeast << endl;
    cout << thirdLeast << endl;

    int total = largest*secondLargest*thirdLargest;
    int total2 = least*secondLeast*thirdLeast;

    cout << total << endl;
    cout << total2 << endl;


    return 0;
}