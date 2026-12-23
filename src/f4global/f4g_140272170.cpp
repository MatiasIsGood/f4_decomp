#include "f4_common.h"
#include <algorithm>

namespace NVFlex {
struct compCharStar {
    bool operator()(const char* left, const char* right) const {
        return strcmp(left, right) < 0;
    }
};
}

// src: PC_PDB_2019 0x140272170
template<> void std::_Sort_heap(const char** first, const char** last, NVFlex::compCharStar pred) {
    for (; last - first > 1; --last)
        std::_Pop_heap(first, last, pred);
}
