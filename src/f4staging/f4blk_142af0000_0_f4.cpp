// src/f4staging/f4blk_142af0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142af0490
namespace f4m_142af0490 {
namespace std {
namespace locale {
class id {
public:
    __declspec(dllimport) explicit id(unsigned __int64 _Id);
};
} // namespace locale
} // namespace std

extern std::locale::id DAT_145a73890;

inline void* operator new(size_t, void* where)
{
    return where;
}

inline void operator delete(void*, void* where)
{
}

void FUN_142af0490()
{
    new ((void*)&DAT_145a73890) std::locale::id(0);
}
}   // namespace f4m_142af0490

// @f4 0x142af04a0
namespace f4m_142af04a0 {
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

void FUN_142af04a0()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142af04a0

// @f4 0x142af0d60
namespace f4m_142af0d60 {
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
extern std::locale::id DAT_145a73890;

void FUN_142af0d60()
{
    new (&DAT_145a73890) std::locale::id(0);
}
}   // namespace f4m_142af0d60

// @f4 0x142af0d70
namespace f4m_142af0d70 {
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

void FUN_142af0d70()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142af0d70
