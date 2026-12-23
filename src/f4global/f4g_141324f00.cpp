#include "f4_common.h"
#include <new>

class BSFixedString_FUN_141b41d70
{
public:
    BSFixedString_FUN_141b41d70(const BSFixedString_FUN_141b41d70& other) throw();
    const char* pData;
};

struct ScatterEntry_141324f00;

namespace BSScript {

class Variable
{
public:
    Variable() throw()
    {
        type.first = 0;
        type.low = 0;
        uiValue = 0;
    }
    friend struct ::ScatterEntry_141324f00;
private:
    void Assign(const Variable& other) throw();
public:

    union
    {
        uint64_t first;
        uint32_t low;
    } type;                 // 0x00
    uint64_t uiValue;       // 0x08
};

}

struct ScatterEntry_141324f00
{
    BSFixedString_FUN_141b41d70 key;    // 0x00
    BSScript::Variable value;           // 0x08
    ScatterEntry_141324f00* pNext;      // 0x18

    ScatterEntry_141324f00(const BSFixedString_FUN_141b41d70& k, const BSScript::Variable& v, ScatterEntry_141324f00* next) throw()
        : key(k)
    {
        value.Assign(v);
        pNext = next;
    }
};

void FUN_141324f00(ScatterEntry_141324f00* entry, ScatterEntry_141324f00* next, const BSFixedString_FUN_141b41d70& key, const BSScript::Variable& value)
{
    new (entry) ScatterEntry_141324f00(key, value, next);
}
