// src/f4staging/f4blk_140410000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140411730
namespace f4m_140411730 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

void FUN_141b41ca0(BSFixedString_FUN_141b41e60* self) throw();

struct Registry_140411730;
uint8_t FUN_140412770(void* self, void* id, uint8_t flag, BSFixedString_FUN_141b41e60* name) throw();
void FUN_140085e90(Registry_140411730* reg, void* id, BSFixedString_FUN_141b41e60* name) throw();
void FUN_140085f70(Registry_140411730* reg, void* id) throw();

class Owner_140411730
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void Notify(uint32_t flags);      // 0x68

    char pad[0x100 - 8];
    Registry_140411730* registry;             // 0x100

    uint8_t FUN_140411730(void* id, uint8_t flag);
};

uint8_t Owner_140411730::FUN_140411730(void* id, uint8_t flag)
{
    BSFixedString_FUN_141b41e60 name;
    FUN_141b41ca0(&name);
    uint8_t result = FUN_140412770(this, id, flag, &name);
    if (result)
    {
        if (flag)
        {
            FUN_140085e90(registry, id, &name);
            Notify(0x80000000);
        }
        else
            FUN_140085f70(registry, id);
    }
    return result;
}
}   // namespace f4m_140411730
