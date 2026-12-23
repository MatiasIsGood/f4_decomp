// src/f4staging/f4blk_142710000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <functional>

// @f4 0x14271c590
namespace f4m_14271c590 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct Child_14271c590
{
    char pad00[0x10];
};

struct Header_14271c590
{
    char pad00[0x30];
    uint32_t count;     // 0x30
};

uint32_t FUN_1426f0cc0(Child_14271c590* child, void* a, void* b, uint32_t depth);

struct BSAutoLock_14271c590
{
    explicit BSAutoLock_14271c590(BSSpinLock* l) throw() : lock(l) { FUN_1400244d0(l, 0); }
    ~BSAutoLock_14271c590() throw() { if (lock) lock->Unlock(); }

    BSSpinLock* lock;
};

class Node_14271c590
{
public:
    uint32_t FUN_14271c590(void* a, void* b, uint32_t depth);

    uint32_t pad00;
    BSSpinLock lock;                // 0x04
    char pad0c[0x10 - 0xc];
    Header_14271c590* header;       // 0x10
    char pad18[0x20 - 0x18];
    Child_14271c590 children[1];    // 0x20
};

uint32_t Node_14271c590::FUN_14271c590(void* a, void* b, uint32_t depth)
{
    uint32_t total = 0;
    if (depth != 0)
    {
        BSAutoLock_14271c590 guard(&lock);
        uint32_t n = header->count;
        for (uint32_t i = 0; i < n; ++i)
            total += FUN_1426f0cc0(&children[i], a, b, depth - 1);
    }
    return total;
}
}   // namespace f4m_14271c590

// @f4 0x14271c950
namespace f4m_14271c950 {
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142dfbf18[];

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

template <class Char, unsigned int Capacity, class Policy>
class BSStringT
{
public:
    BSStringT() : pString(nullptr), length(0), capacity(0) {}
    ~BSStringT() { pString = nullptr; }

    int SPrintF(const Char* format, ...);
    const Char* QString() const { return pString ? pString : DAT_142c4bb83; }

private:
    Char storage[Capacity];
    const Char* pString;
    unsigned short length;
    unsigned short capacity;
};

namespace BSScript
{
    class StructTypeInfo
    {
    public:
        bool GetNameForVariable(BSFixedString& name, unsigned int index) const;
    };

    struct Struct
    {
        char header[0x10];
        const StructTypeInfo* typeInfo;
    };
}

struct lambda_7f4e4e03826a9abe37163875e4a1e5f3
{
    const BSScript::Struct* instance;
    const unsigned int& varIndex;
    const std::function<void(BSFixedString&)>& getNamePrefix;

    void operator()(BSFixedString& arName) const;
};

// src: PC_PDB_2019 0x14271c950
void lambda_7f4e4e03826a9abe37163875e4a1e5f3::operator()(BSFixedString& arName) const
{
    BSFixedString namePrefix;
    getNamePrefix(namePrefix);

    BSFixedString varName;
    instance->typeInfo->GetNameForVariable(varName, varIndex);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    const char* name = varName.QString();
    const char* prefix = namePrefix.QString();
    buffer.SPrintF(DAT_142dfbf18, prefix, name);
    arName = buffer.QString();
}
}   // namespace f4m_14271c950
