// src/f4staging/f4blk_140200000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14020d7f0
namespace f4m_14020d7f0 {
struct BSHandleRefObject {
    void* vtable;
    volatile long m_uiRefCount;
};

struct TESCondition;
struct TESObjectREFR;
struct WorkshopMenuNode;

struct WorkshopMenuNode {
    char pad0[8];                        // +0x00
    WorkshopMenuNode* pParent;          // +0x08
    WorkshopMenuNode** ChildA_pBuffer;  // +0x10
    char pad18[8];                      // +0x18
    uint32_t ChildA_iSize;              // +0x20
    char pad24[4];                      // +0x24
    TESCondition* pRecipe;              // +0x28
};

struct BSPointerHandleSmartPointer {
    TESObjectREFR* m_pObject;
};

struct BSPointerHandleManagerInterface;

struct TESCondition {
    char pad0[0x58];
    void* Conditions;  // offset 0x58 from pRecipe
};

extern "C" WorkshopMenuNode DAT_1458e08a0;  // Workshop::WireNode
extern "C" __int64 DAT_1458dfdbc;            // Workshop::hCurrentWorkshop
extern "C" TESObjectREFR* DAT_145aa4388;     // pPlayer.m_pObject

WorkshopMenuNode* FUN_1401f8cd0(unsigned int auiRow, unsigned int* auiColumn);
unsigned int FUN_140206c80(WorkshopMenuNode* pNode, unsigned int* storedCount);
char FUN_14072af80(void* pConditions, void* pSubject, void* pTarget);
char FUN_140ea3ba0();
char FUN_1401f3c00();
void FUN_14000ab60(void* pHandle, BSPointerHandleSmartPointer* pSmartPtr);

bool Workshop_GetAvailableCount(unsigned int* auiTotalAvailable, unsigned int auiRow, unsigned int auiColumn)  // src: PC_PDB_2019 0x14020d7f0
{
    unsigned int uicolumn = auiColumn;
    WorkshopMenuNode* pSelected = FUN_1401f8cd0(auiRow, &uicolumn);
    if (pSelected == &DAT_1458e08a0) {
        *auiTotalAvailable = 999;
        return true;
    }
    if (pSelected == nullptr)
        return false;
    WorkshopMenuNode* pParent = pSelected->pParent;
    if (auiColumn >= pParent->ChildA_iSize)
        return false;
    WorkshopMenuNode* pChild = pParent->ChildA_pBuffer[auiColumn];
    if (pChild == nullptr || pChild->pRecipe == nullptr)
        return false;
    unsigned int storedCount = 0;
    unsigned int BuildCount = FUN_140206c80(pChild, &storedCount);
    *auiTotalAvailable = BuildCount;
    if (storedCount == 0) {
        void* pConditions = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(pChild->pRecipe) + 0x58);
        if (!FUN_14072af80(pConditions, DAT_145aa4388, DAT_145aa4388)) {
            *auiTotalAvailable = 0;
        }
    }
    BSPointerHandleSmartPointer spworkshop;
    spworkshop.m_pObject = nullptr;
    FUN_14000ab60(&DAT_1458dfdbc, &spworkshop);
    if (FUN_140ea3ba0() || FUN_1401f3c00()) {
        *auiTotalAvailable = 999;
    }
    if (spworkshop.m_pObject == nullptr)
        return true;
    BSHandleRefObject* pRefObj = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(spworkshop.m_pObject) + 0x20);
    long refCount = _InterlockedDecrement(&pRefObj->m_uiRefCount);
    if ((refCount & 0x3FF) != 0)
        return true;
    void** pVtable = reinterpret_cast<void**>(pRefObj->vtable);
    typedef void (__fastcall* DeleteThisFn)(void*);
    DeleteThisFn pDeleteThis = reinterpret_cast<DeleteThisFn>(pVtable[1]);
    pDeleteThis(pRefObj);
    return true;
}
}   // namespace f4m_14020d7f0

// @f4 0x14020d930
namespace f4m_14020d930 {
// addr: 0x14020d930
// src: reasoned structure

struct Owner;
struct List;

// A 32-bit handle value.
struct Handle_14020d930 {
    uint32_t value;
};

struct Source_14020d930 {
    char unknown000[0x100];
    List* list;
};

// Arguments and result for the visit.
struct Pack_14020d930 {
    Owner* owner;
    Handle_14020d930 id;
    bool result;
};

Handle_14020d930* FUN_140411410(Source_14020d930* source, Handle_14020d930* out);
void FUN_1402275d0(List* list, Pack_14020d930* pack);

// Visits the source's list with its handle; returns the visit result.
bool FUN_14020d930(Owner* owner, Source_14020d930* source)
{
    Handle_14020d930 handle;
    Handle_14020d930 h = *FUN_140411410(source, &handle);
    Pack_14020d930 pack = { owner, h, true };
    FUN_1402275d0(source->list, &pack);
    return pack.result;
}
}   // namespace f4m_14020d930

// @f4 0x14020d990
namespace f4m_14020d990 {
extern "C" bool FUN_14047c9a0(void* self);
extern "C" void FUN_14047c910(void* self);
extern "C" void* FUN_14040bc80(const void* self);
extern "C" void FUN_14047bec0(void* self, uint32_t index, void* a, uint8_t b, uint8_t c);
extern "C" void* DAT_145aa4388;

struct Cls_14020d990 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0xc5];
    void* unk_e0;
};

struct Sub_14020d990 {
    uint8_t unk00[0x198];
    uint32_t unk198;
};

extern "C" void FUN_14020d990(Cls_14020d990* self, uint8_t flag)
{
    if (!FUN_14047c9a0(self)) {
        return;
    }
    FUN_14047c910(self);
    uint32_t i = 0;
    void* resolved = (self->unk1a == 0x41) ? static_cast<void*>(self) : nullptr;
    Sub_14020d990* sub;
    if (resolved != nullptr) {
        sub = static_cast<Sub_14020d990*>(FUN_14040bc80(self));
    } else {
        sub = static_cast<Sub_14020d990*>(self->unk_e0);
    }
    if (sub->unk198 > 0) {
        do {
            void* r8 = DAT_145aa4388;
            FUN_14047bec0(self, i, r8, flag, 1);
            ++i;
        } while (i < sub->unk198);
    }
}
}   // namespace f4m_14020d990
