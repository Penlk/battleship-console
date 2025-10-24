#include <sstream>
#include <iterator>
#include "Functions.h"

std::string PairToString(const std::pair<uint64_t, uint64_t>& pair) {
    return std::to_string(pair.first) + " " + std::to_string(pair.second);
}

std::vector<std::string> SplitString(const std::string& str) {
    std::istringstream iss(str);

    return {std::istream_iterator<std::string>(iss), std::istream_iterator<std::string>()};
}
