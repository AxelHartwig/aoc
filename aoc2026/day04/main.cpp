#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::ifstream File("input.txt");
    int count = 0;
    std::string barcode;
    std::string part2_barcode;

    while (File >> barcode) {
        part2_barcode += barcode;

        for (int length = 1; length <= barcode.size(); length++) {
            bool match = true;
            for (int i = 0; i < barcode.size(); i++) {
                if (!match) {
                    break;
                }
                for (int j = 0; j < barcode.size(); j++) {
                    if (i == j) {
                        continue;
                    }

                    if (i % length == j % length) {
                        if (barcode[i] != barcode[j] && barcode[i] != '?' && barcode[j] != '?') {
                            match = false;
                            break;
                        }
                    }
                }
            }

            if (match) {
                count += length;
                break;
            }
        }
    }

    for (int length = 1; length <= part2_barcode.size(); length++) {
        bool match = true;
        for (int i = 0; i < part2_barcode.size(); i++) {
            if (!match) {
                break;
            }
            for (int j = 0; j < part2_barcode.size(); j++) {
                if (i == j) {
                    continue;
                }

                if (i % length == j % length) {
                    if (part2_barcode[i] != part2_barcode[j] && part2_barcode[i] != '?' && part2_barcode[j] != '?') {
                        match = false;
                        break;
                    }
                }
            }
        }

        if (match) {
            std::cout << "Part 2: " << length << std::endl;
            break;
        }
    }

    std::cout << "Part 1: " << count << std::endl;
}