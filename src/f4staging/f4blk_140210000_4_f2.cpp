// src/f4staging/f4blk_140210000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140214ea0
namespace f4m_140214ea0 {
// addr: 0x140214ea0
// src: reasoned

class Base140214ea0
{
};

class ActorValue : public Base140214ea0
{
public:
    char pad[0x400];
    void* unk400;
};

template <class T>
class BSTSingletonImplicit : public Base140214ea0
{
public:
    static T& QInstance();
};

class SubObj140214ea0
{
public:
    const void* const* vtable;
};

class TESObjectREFR : public Base140214ea0
{
public:
    const void* const* vtable;
    char pad[0x48];
    SubObj140214ea0 a50;
    SubObj140214ea0 b58;
};

class Owner140214ea0
{
public:
    TESObjectREFR** unk00;
};

typedef void* (*GetFn)(TESObjectREFR*);
typedef float (*FloatFn)(SubObj140214ea0*, void*);
typedef bool (*CheckFn)(SubObj140214ea0*, void*, int);

extern void* DAT_1458df8e0;
namespace Workshop { bool CheckSplineConnectionDistance(const TESObjectREFR& a, const TESObjectREFR& b); }
void FUN_1401fc6f0(void* data);

int FUN_140214ea0(Owner140214ea0* owner, TESObjectREFR* target)
{
    if (!target)
        return 1;
    ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
    if (((FloatFn)target->b58.vtable[1])(&target->b58, av.unk400) == 0.0f)
    {
        if (!((CheckFn)target->a50.vtable[1])(&target->a50, DAT_1458df8e0, 0))
            return 1;
    }
    if (!((GetFn)target->vtable[0x460 / 8])(target))
        return 1;
    TESObjectREFR* cur = *owner->unk00;
    if (cur == target)
        return 1;
    if (cur && !Workshop::CheckSplineConnectionDistance(*cur, *target))
        return 1;
    FUN_1401fc6f0(((GetFn)target->vtable[0x460 / 8])(target));
    return 1;
}
}   // namespace f4m_140214ea0
