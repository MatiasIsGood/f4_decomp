#include <algorithm>

extern int FUN_14259b780(const char* left, const char* right);

struct NamedEntry {
    const char* name;
    const char* value;



    bool operator<(const NamedEntry& other) const
    {
        return FUN_14259b780(name, other.name) < 0;
    }
};

extern void FUN_1425a86b0(NamedEntry* first, NamedEntry* middle, NamedEntry* last);

namespace std {
    template <>
    inline void _Median(NamedEntry* first, NamedEntry* middle, NamedEntry* last)
    {
        FUN_1425a86b0(first, middle, last);
    }
}

// src: Standard library partition of entries ordered by name.
template std::pair<NamedEntry*, NamedEntry*> std::_Unguarded_partition(NamedEntry*, NamedEntry*);
