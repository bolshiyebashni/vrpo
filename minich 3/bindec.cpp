#include "bindec.h"
#include <algorithm>
long long binToDec(std::string bin) {
    long long dec = 0;
    for (char c : bin) {
        dec = dec * 2 + (c - '0');
    }
    return dec;
}
std::string decToBin(long long dec) {
    if (dec == 0)
        return "0";
    std::string bin = "";
    while (dec > 0) {
        bin += std::to_string(dec % 2);
        dec /= 2;
    }
    std::reverse(bin.begin(), bin.end());
    return bin;
}