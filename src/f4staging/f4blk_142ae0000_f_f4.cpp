// src/f4staging/f4blk_142ae0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142aef720
namespace f4m_142aef720 {
inline void* operator new(size_t, void* place) {
    return place;
}

inline void operator delete(void*, void*) {
}

namespace std {
struct __declspec(dllimport) locale {
    struct __declspec(dllimport) id {
        id(unsigned __int64);
    };
};
}

extern std::locale::id DAT_145a73890;
extern std::locale::id DAT_145a73898;

void FUN_142aef720() {
    new (&DAT_145a73890) std::locale::id(0);
}

void FUN_142aef730() {
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142aef720

// @f4 0x142aef730
namespace f4m_142aef730 {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code. Name unknown.
extern std::locale::id DAT_145a73898;

void FUN_142aef730()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142aef730
