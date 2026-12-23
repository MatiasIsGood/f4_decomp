#include "f4_common.h"

extern const void* const DAT_142cee638[];
extern const void* const DAT_142cee6a8[];
extern const void* const DAT_142cee718[];
extern const void* const DAT_142cee788[];

struct Part_1406ab0b0
{
    uint64_t initialized;
};

struct Object_1406ab0b0
{
    const void* const* primary;
    const void* const* secondary;
    Part_1406ab0b0 part;
    uint32_t state;
};

extern "C" void FUN_141b41ca0(void* part);

// src: PC_PDB_2019 0x1406ab0b0
// BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR>, kPackageDataRefTypeName, 0>
// constructor (Shared/AI/BGSPackageData.cpp)
template <class TTarget, class TRefHandle, class TName, int N>
struct BGSPackageDataBasicTemplate
{
    BGSPackageDataBasicTemplate();
};

template <class TTarget, class TRefHandle, class TName, int N>
BGSPackageDataBasicTemplate<TTarget, TRefHandle, TName, N>::BGSPackageDataBasicTemplate()
{
    Object_1406ab0b0* object = (Object_1406ab0b0*)this;
    const void* const* first = DAT_142cee638;
    uintptr_t baseAddr = (uintptr_t)object + 0x10;
    Part_1406ab0b0* base = (Part_1406ab0b0*)baseAddr;
    ((Object_1406ab0b0*)((uintptr_t)base - 0x10))->primary = first;
    base->initialized = 1;
    ((Object_1406ab0b0*)((uintptr_t)base - 0x10))->secondary = DAT_142cee6a8;
    void* pv = (void*)((char*)object + 0x10);
    if (pv)
        FUN_141b41ca0((Part_1406ab0b0*)pv);
    object->primary = DAT_142cee718;
    (&object->secondary)[0] = DAT_142cee788;
    object->state = 0;
}

template struct BGSPackageDataBasicTemplate<void, void, void, 0>;
