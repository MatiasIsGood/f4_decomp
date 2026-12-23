// src/f4staging/f4blk_1405e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1405e3070
namespace f4m_1405e3070 {
void FUN_1405d7d30(void*);
void FUN_1405d7db0(void*);

void FUN_1405e3070(void* object)
{
    if (object != 0) {
        FUN_1405d7d30(object);
        FUN_1405d7db0(object);
    }
}
}   // namespace f4m_1405e3070

// @f4 0x1405e30a0
namespace f4m_1405e30a0 {
struct Array { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern Array DAT_1459db068;
void FUN_1405e7280(Array*, void**);
void FUN_1405e30a0()
{
    void* input;
    FUN_1405e7280(&DAT_1459db068, &input);
    if (DAT_1459db068.allocator.data) {
        DAT_1459db068.allocator.Deallocate();
        DAT_1459db068.base.size = 0;
    }
}
}   // namespace f4m_1405e30a0

// @f4 0x1405e30e0
namespace f4m_1405e30e0 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7();
	char pad08[0x14];
	unsigned int u1c;
};

void FUN_14056bc80(Arg1*, unsigned __int64);
void FUN_1405f8580(Arg1*);

unsigned int FUN_1405e30e0(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	if (((unsigned char)(apArg1->u1c >> 0x14) & 1))
	{
	unsigned __int64 r0 = apArg1->V7();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_14056bc80(apArg1, v0);
	}
	}
	FUN_1405f8580(apArg1);
	}
	return 1;
}
}   // namespace f4m_1405e30e0

// @f4 0x1405e3130
namespace f4m_1405e3130 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual unsigned __int64 V7();
	char pad08[0x14];
	unsigned int u1c;
};

void FUN_14056bc80(Object*, unsigned __int64);
void FUN_1405f8580(Object*);

unsigned int FUN_1405e3130(Object* apThis)
{
	if (apThis)
	{
	if (((unsigned char)(apThis->u1c >> 0x14) & 1))
	{
	unsigned __int64 r0 = apThis->V7();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_14056bc80(apThis, v0);
	}
	}
	FUN_1405f8580(apThis);
	}
	return 1;
}
}   // namespace f4m_1405e3130

// @f4 0x1405e3190
namespace f4m_1405e3190 {
// Resolves the object referenced by a3.  src: reasoned name
extern "C" void FUN_14000ab60(void* source, void** out);
// Applies the queued id to the object.  src: reasoned name
extern "C" void FUN_1403b6850(void* owner, uint32_t* id);
// Runs the flush/notify work.  src: reasoned name
extern "C" void FUN_140481020(void* object, int a, int b);
// Finishes the operation on a3.  src: reasoned name
extern "C" void FUN_1405f3550(void* source);

// Reference-counted header at object + 0x20.  src: reasoned name
struct RefHeader {
    void** vtbl;        // +0
    volatile long refs; // +8
};

// Resolved object.  src: reasoned name
struct Obj {
    char pad000[0x10];
    uint32_t flags;     // +0x10
    char pad014[0xa4];
    void* fieldb8;      // +0xb8
};

// Flushes the queued reference and releases it.  src: reasoned name
int FUN_1405e3190(void* a1, void* a2, void* a3)
{
    void* object = 0;
    FUN_14000ab60(a3, &object);
    if (!object)
        return 1;

    Obj* obj = (Obj*)object;
    uint8_t bit = (uint8_t)(obj->flags >> 14) & 1;
    if (bit != 0) {
        if (obj->fieldb8) {
            uint32_t id = *(uint32_t*)a3;
            FUN_1403b6850(obj->fieldb8, &id);
        }
        FUN_140481020(obj, 0, 0);
        FUN_1405f3550(a3);
    }

    RefHeader* header = (RefHeader*)((char*)obj + 0x20);
    if ((_InterlockedDecrement(&header->refs) & 0x3ff) == 0) {
        void** vtbl = header->vtbl;
        ((void (*)(RefHeader*))vtbl[1])(header);
    }
    return 1;
}
}   // namespace f4m_1405e3190

// @f4 0x1405e3230
namespace f4m_1405e3230 {
extern "C" {
    void FUN_1405e3190(void* param_rcx, uint32_t param_rdx, void* param_r8);
}

void FUN_1405e3230(uint32_t param_rcx, uint32_t* param_rdx)
{
    uint32_t param_eax = *param_rdx;
    uint32_t param_ecx_zero = 0;
    uint32_t param_r8_val = param_eax;

    FUN_1405e3190((void*)(uintptr_t)param_ecx_zero, param_rcx, &param_r8_val);
}
}   // namespace f4m_1405e3230

// @f4 0x1405e32d0
namespace f4m_1405e32d0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct ReserveEntry {
    unsigned int uiKey;
    unsigned int uiValue;
    ReserveEntry* pNext;
};

struct NoOpPreviousValueFunctor {
};

class ReserveTable {
public:
    __declspec(noalias) bool FUN_1400345a0(ReserveEntry* apEntries, unsigned int auiHash, const unsigned int& auiKey, const unsigned int& auiValue, NoOpPreviousValueFunctor& arFunctor);
    void FUN_1400363d0();

    static unsigned int CalcHash(unsigned int auiKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return uiHash;
    }

    ReserveEntry* Find(unsigned int auiKey)
    {
        unsigned int uiHash = CalcHash(auiKey);
        ReserveEntry* pResult = 0;
        if (pEntries) {
            ReserveEntry* pProbe = &pEntries[uiHash & (uiSize - 1)];
            if (pProbe && pProbe->pNext) {
                do {
                    if (pProbe->uiKey == auiKey) {
                        pResult = pProbe;
                        break;
                    }
                    pProbe = pProbe->pNext;
                } while (pProbe && pProbe != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int auiKey, unsigned int& auiValue)
    {
        ReserveEntry* pEntry = Find(auiKey);
        if (pEntry) {
            auiValue = pEntry->uiValue;
            return true;
        }
        return false;
    }

    __forceinline void SetAt(const unsigned int& auiKey, const unsigned int& auiValue)
    {
        NoOpPreviousValueFunctor kFunctor;
        unsigned int uiHash = CalcHash(auiKey);
        while (!FUN_1400345a0(pEntries, uiHash, auiKey, auiValue, kFunctor))
            FUN_1400363d0();
    }

    __forceinline void Remove(unsigned int auiKey)
    {
        unsigned int uiHash = CalcHash(auiKey);
        if (!pEntries)
            return;
        ReserveEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        ReserveEntry* pPrev = 0;
        do {
            if (pEntry->uiKey == auiKey) {
                ReserveEntry* pNext = pEntry->pNext;
                if (pNext == pSentinel) {
                    if (pPrev)
                        pPrev->pNext = pSentinel;
                    pEntry->pNext = 0;
                } else {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(ReserveEntry), pNext, sizeof(ReserveEntry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int unk0c;
    ReserveEntry* pSentinel;
    void* unk18;
    ReserveEntry* pEntries;
};

extern ReserveTable DAT_143715a28;

struct ReserveLambda {
    bool* pbAdd;
    void FUN_1405e32d0(unsigned int auiReserveID);
};

// src: PC_PDB_2019 0x1405e32d0
void ReserveLambda::FUN_1405e32d0(unsigned int auiReserveID)
{
    if (auiReserveID) {
        if (*pbAdd) {
            unsigned int uireservecount = 0;
            DAT_143715a28.GetAt(auiReserveID, uireservecount);
            ++uireservecount;
            DAT_143715a28.SetAt(auiReserveID, uireservecount);
        } else {
            unsigned int uireservecount;
            if (DAT_143715a28.GetAt(auiReserveID, uireservecount) && uireservecount && --uireservecount)
                DAT_143715a28.SetAt(auiReserveID, uireservecount);
            else
                DAT_143715a28.Remove(auiReserveID);
        }
    }
}
}   // namespace f4m_1405e32d0

// @f4 0x1405e35c0
namespace f4m_1405e35c0 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void FUN_1405e32d0(void* self, uint32_t id);

struct Cls_1405e35c0 {
    void* unk00;
};

struct RefCountBase_1405e35c0 {
    void* vtable;
    volatile long refCount;
};

extern "C" int FUN_1405e35c0(Cls_1405e35c0* self, void* a)
{
    void* result = nullptr;
    FUN_14000ab60(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x14);
        FUN_1405e32d0(self->unk00, id);
        RefCountBase_1405e35c0* rc = reinterpret_cast<RefCountBase_1405e35c0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = reinterpret_cast<void**>(rc->vtable);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_1405e35c0

// @f4 0x1405e36d0
namespace f4m_1405e36d0 {
struct Object_1405e36d0
{
    void* unk00;                 
};

extern Object_1405e36d0** DAT_1459db068;
extern uint32_t DAT_1459db078;

extern bool FUN_14072acd0(void* object, void* value);

Object_1405e36d0* FUN_1405e36d0(void* object)
{
    Object_1405e36d0* result = 0;
    if (object != 0) {
        uint32_t count = DAT_1459db078;
        for (uint32_t index = 0; index < count; ++index) {
            if (result != 0)
                break;
            if (!FUN_14072acd0(object, DAT_1459db068[index]->unk00))
                result = DAT_1459db068[index];
        }
    }
    return result;
}
}   // namespace f4m_1405e36d0

// @f4 0x1405e3890
namespace f4m_1405e3890 {
// src: PC_PDB_2019 0x1405e3890
// `anonymous namespace'::MaxInitialHelper (Shared/TESForms/Character/TESQuest.cpp): how many references a
// ref-collection alias takes when the quest starts (its max initial fill, or every valid one), with room made
// for them in the output array.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
    bool operator!=(const BSFixedString& arRHS) const { return pData != arRHS.pData; }

    const char* pData;
};

// src: PC_PDB_2019 (BGSBaseAlias, reduced)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(void* apFile);
    virtual void InitItem(void* apOwner);
    virtual const BSFixedString& QType() const;
};

// src: PC_PDB_2019 (BGSRefAlias, reduced)
class BGSRefAlias : public BGSBaseAlias
{
public:
    char unk08[0x48 - 0x08];
};

// src: PC_PDB_2019 (BGSRefCollectionAlias, reduced)
class BGSRefCollectionAlias : public BGSRefAlias
{
public:
    unsigned char ucMaxInitialFillCount;
};

// BGSRefCollectionAlias type name
extern const BSFixedString DAT_1458e29a8;

class TESObjectREFR;

// src: PC_PDB_2019 (BSTSmallArray<ObjectRefHandle, 1>)
class ObjectRefHandleSmallArray;

// AllocateSufficient<ObjectRefHandle, BSTSmallArrayHeapAllocator<4> >
void FUN_1405e5790(ObjectRefHandleSmallArray& arArray, unsigned int auiCount);

namespace
{
    unsigned int MaxInitialHelper(BGSRefAlias* apAlias, unsigned int auiValidCount, ObjectRefHandleSmallArray* apOutRefA)
    {
        unsigned int uiMaxInitial = 1;
        if (auiValidCount && apAlias)
        {
            const BSFixedString& kType = apAlias->QType();
            if (kType == DAT_1458e29a8 && apOutRefA)
            {
                uiMaxInitial = static_cast<BGSRefCollectionAlias*>(apAlias)->ucMaxInitialFillCount;
                if (!uiMaxInitial)
                    uiMaxInitial = auiValidCount;
                FUN_1405e5790(*apOutRefA, uiMaxInitial < auiValidCount ? uiMaxInitial : auiValidCount);
            }
        }
        return uiMaxInitial;
    }
}
}   // namespace f4m_1405e3890

// @f4 0x1405e3930
namespace f4m_1405e3930 {
struct HandleArray : BSScrapArrayAllocator, BSTArrayBase {
    void push_back(const uint32_t& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (static_cast<uint32_t*>(data) + index) uint32_t(item);
    }
};

struct RefPointer {
    TESObjectREFR* object;
};

bool FUN_14000ab60(const uint32_t& handle, RefPointer& out);

struct FilterContext {
    TESObjectREFR* ref;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint8_t unk64;

    FilterContext* FUN_14072a720();
    void FUN_14072a820(TESForm* form);
};

struct FilterList {
    void* first;

    bool FUN_14072afe0(FilterContext& context);
};

struct FilterOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    FilterList* filters;
};

struct CollectHandlesFunctor {
    FilterOwner** owner;
    TESForm* form;
    HandleArray* handles;

    int FUN_1405e3930(const uint32_t& handle);
};

int CollectHandlesFunctor::FUN_1405e3930(const uint32_t& handle)
{
    bool add = true;
    FilterList* filters = (*owner)->filters;
    if (filters && filters->first) {
        FilterContext context;
        context.FUN_14072a720();
        RefPointer ref = { 0 };
        FUN_14000ab60(handle, ref);
        context.ref = ref.object;
        RefPointer held = ref;
        context.FUN_14072a820(form);
        if (!(*owner)->filters->FUN_14072afe0(context))
            add = false;
        if (held.object)
            held.object->DecRefCount();
    }
    if (add)
        handles->push_back(handle);
    return 1;
}
}   // namespace f4m_1405e3930

// @f4 0x1405e3ee0
namespace f4m_1405e3ee0 {
uint64_t FUN_140d09a20(uint64_t, uint32_t, uint32_t);
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint32_t FUN_1405e3ee0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value201);
    FUN_140d09a20(value231, value151, 0);
    const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg3);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value391);
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(value421 + 0x14);
    const uint32_t value511 = *reinterpret_cast<const uint32_t*>(value421 + 0x10);
    if (!((value451 + 4) <= value511)) {
        FUN_140d0a110(value421, (value451 + 4));
    }
    const uint32_t value661 = *reinterpret_cast<const uint32_t*>(value421 + 0x14);
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value421 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value661) + value691) = value371;
    *reinterpret_cast<uint32_t*>(value421 + 0x14) = (value451 + 4);
    return 1;
}
}   // namespace f4m_1405e3ee0
