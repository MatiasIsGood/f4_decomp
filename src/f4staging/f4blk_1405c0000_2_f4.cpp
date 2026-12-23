// src/f4staging/f4blk_1405c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405c20b0
namespace f4m_1405c20b0 {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

struct Entry_1405c20b0
{
    void* vtable;
    BSFixedString name;     // 0x08
    char pad10[0x0c];
    uint32_t type;          // 0x1c
};

extern void* DAT_1458d0880;

Entry_1405c20b0* FUN_140606590(void* source);
float FUN_1405b4470(void* table, uint32_t type);
const char* FUN_1405b46f0(void* table, uint32_t id, float value);
int FUN_141b42170(const BSFixedString* name);
void FUN_140679160(void* manager, void* a, void* b, const BSFixedString* name, float value);

struct Functor_1405c20b0
{
    void** source;
    void* table;
    void** first;
    void** second;

    int FUN_1405c20b0(uint32_t id, float value);
};

int Functor_1405c20b0::FUN_1405c20b0(uint32_t id, float value)
{
    Entry_1405c20b0* entry = FUN_140606590(*source);
    if (entry) {
        float v = FUN_1405b4470(table, entry->type);
        FUN_140679160(DAT_1458d0880, *first, *second, &entry->name, v);
    } else {
        BSFixedString name(FUN_1405b46f0(table, id, value));
        if (FUN_141b42170(&name))
            FUN_140679160(DAT_1458d0880, *first, *second, &name, value < 0.0f ? -value : value);
    }
    return 1;
}
}   // namespace f4m_1405c20b0
