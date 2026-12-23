// src/f4staging/f4blk_142660000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x142664bc0
namespace f4m_142664bc0 {
extern void* (*DAT_1465a34b8)(size_t);   // bnet allocation hook (called by vector _Reallocate)
extern void (*DAT_1465a34c0)(void*);     // bnet free hook

namespace bnet { namespace _impl {
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}

    pointer allocate(size_type uiCount) { return (pointer)DAT_1465a34b8(uiCount * sizeof(T)); }
    void deallocate(pointer p, size_type) { DAT_1465a34c0(p); }
};
}}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > FixedStringBuffer;

struct FixedString40;
void FUN_1425ab850(FixedString40* pString, const char* pText, uint64_t uiLength);   // FixedString40 append

// bnet fixed string with 40 inline characters; its append routine has no symbol.
struct FixedString40
{
    FixedStringBuffer kBuffer;   // heap storage once the text outgrows aStorage
    uint64_t uiSize;
    char aStorage[40];           // real inline text buffer (append caps at 39 characters)

    FixedString40(const FixedString40& kOther) { *this = kOther; }
    FixedString40& operator=(const FixedString40& kOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kBuffer.clear();
        FUN_1425ab850(this, kOther.c_str(), kOther.uiSize);
        return *this;
    }
    const char* c_str() const { return kBuffer.capacity() != 0 ? kBuffer.data() : aStorage; }
};


// bnet fixed string with 64 inline characters (name from the symbol map).
struct DynFixedString_142665bb0
{
    FixedStringBuffer kBuffer;   // heap storage once the text outgrows aStorage
    uint64_t uiSize;
    char aStorage[64];           // real inline text buffer (append caps at 63 characters)

    DynFixedString_142665bb0(const DynFixedString_142665bb0& kOther) { *this = kOther; }
    DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& kOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kBuffer.clear();
        Append(kOther.c_str(), kOther.uiSize);
        return *this;
    }
    const char* c_str() const { return kBuffer.capacity() != 0 ? kBuffer.data() : aStorage; }
    void Append(const char* pText, uint64_t uiLength);
};

// Two bnet strings copied as one record (field meaning unknown).
struct StringPair
{
    FixedString40 kFirst;
    DynFixedString_142665bb0 kSecond;
};

void FUN_142665780(StringPair* pThis, const StringPair& kOther);   // StringPair assignment

// src: reasoned (swaps two string records through a temporary copy)
void FUN_142664bc0(StringPair& kLeft, StringPair& kRight)
{
    StringPair kTemp(kLeft);
    FUN_142665780(&kLeft, kRight);
    kRight.kFirst = kTemp.kFirst;
    kRight.kSecond = kTemp.kSecond;
}
}   // namespace f4m_142664bc0
