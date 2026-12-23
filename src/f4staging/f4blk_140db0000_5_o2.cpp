// src/f4staging/f4blk_140db0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140db5e40
namespace f4m_140db5e40 {
struct Arg1;

struct Memberd0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
	char padc0[0x8];
	float fc8;
	char padcc[0x4];
	Memberd0_Arg1 kd0;
};

unsigned __int64 FUN_14040f290(Arg1*);
void FUN_140d77c50(unsigned __int64, void*, float, float, unsigned __int64, unsigned __int64, unsigned char, unsigned char, unsigned char);
void FUN_140d7ffa0(unsigned __int64);

void FUN_140db5e40(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->ub8;
	unsigned __int64 r0 = FUN_14040f290(apArg1);
	FUN_140d77c50(auiArg0, &apArg1->kd0, apArg1->fc8, 0.0f, v0, r0, 1, 0, 0);
	FUN_140d7ffa0(auiArg0);
}
}   // namespace f4m_140db5e40

// @f4 0x140db5ec0
namespace f4m_140db5ec0 {
// addr: 0x140db5ec0
// src: reasoned; PC_PDB_2019 0x140db5ec0 (Actor::PlaceMountAtClosestMountMarker, local plocmarker)

struct BSHandleRefObject_140db5ec0 {
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140db5ec0 {
    char pad00[0x20];
    BSHandleRefObject_140db5ec0 handleRefObject;
    void ReleaseRef() throw() {
        BSHandleRefObject_140db5ec0* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct BSLocation_140db5ec0 {
    char pad00[0x7c];
    uint32_t hRef;
};

struct NiPointer_140db5ec0 {
    TESObjectREFR_140db5ec0* m_pObject;
    NiPointer_140db5ec0() throw() : m_pObject(0) {}
    ~NiPointer_140db5ec0() throw() { if (m_pObject) m_pObject->ReleaseRef(); }
};

struct Actor_140db5ec0 {
    bool FUN_140db5ec0(void* apMount);
};

BSLocation_140db5ec0* FUN_14040eff0(void* self) throw();
bool FUN_14000ac90(const uint32_t* h, TESObjectREFR_140db5ec0** out) throw();
void FUN_140db5e40(void* mount, TESObjectREFR_140db5ec0* marker) throw();

bool Actor_140db5ec0::FUN_140db5ec0(void* apMount) {
    bool result = false;
    if (apMount) {
        BSLocation_140db5ec0* loc = FUN_14040eff0(this);
        if (loc) {
            uint32_t h = loc->hRef;
            TESObjectREFR_140db5ec0* plocmarker = 0;
            FUN_14000ac90(&h, &plocmarker);
            NiPointer_140db5ec0 ref;
            ref.m_pObject = plocmarker;
            if (ref.m_pObject) {
                FUN_140db5e40(apMount, ref.m_pObject);
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140db5ec0

// @f4 0x140db5f60
namespace f4m_140db5f60 {
// Finds the reference's extra data of type 0x98 (ExtraDataList at +0x100, looked up under its lock by
// FUN_140080680) and, when present, passes the flag on to it (FUN_1400c16d0). Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock140db5f60
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void FUN_141b10930(BSReadWriteLock140db5f60* lock) throw();   // BSReadWriteLock::LockForWrite
void FUN_141b10bf0(BSReadWriteLock140db5f60* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock140db5f60
{
    BSAutoWriteLock140db5f60(BSReadWriteLock140db5f60* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoWriteLock140db5f60()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    BSReadWriteLock140db5f60* lock;
};

struct BSExtraData140db5f60
{
    void FUN_1400c16d0(bool flag);
};

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList140db5f60
{
    BSExtraData140db5f60* FUN_140080680(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList140db5f60
{
    BSExtraData140db5f60* GetByType(uint8_t type)
    {
        BSAutoWriteLock140db5f60 locker(&lock);
        return list.FUN_140080680(type);
    }

    void* vtable;                        // 00
    BaseExtraList140db5f60 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock140db5f60 lock;       // 20
};

struct Reference140db5f60
{
    void FUN_140db5f60(bool flag);

    char unk000[0x100];
    ExtraDataList140db5f60* extraList;   // 100
};

void Reference140db5f60::FUN_140db5f60(bool flag)
{
    BSExtraData140db5f60* extra = extraList->GetByType(0x98);
    if (extra)
        extra->FUN_1400c16d0(flag);
}
}   // namespace f4m_140db5f60
