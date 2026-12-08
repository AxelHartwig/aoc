#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

int main() {

    string seed = "nhvfdcbj";
    long long start = 1241;
    long long length = 16;

    //string seed = "abcde";
    //int start = 60;
    //int length = 8;



    string password = seed;
    int n = 1;
    while(password.size() < start+length) {
        string toadd = password.substr(n-1, n);
        reverse(toadd.begin(), toadd.end());
        password += toadd;
        n++;
    }


    string part1 = password.substr(start-1, length);
    cout << "Part1: " << part1 << endl;

    password = "";
    start += 100000000000000;


    for(long long i = start; i<start+length; i++) {
        long long L = seed.length();
        long long N = 0;

        while(L < i) {
            N++;
            L +=N ;
        }

        long long pos = i;
        while(N >= 1) {
            long long prevL = L-N;

            if(pos > prevL) {
                long long offset = pos - (prevL+1);
                pos = (2 * N - 1) - offset;
            }

            L = prevL;
            N--;
        }

        password += seed[pos-1];
    }

    cout << "Part2: " << password << endl;

    
    return 0;
}