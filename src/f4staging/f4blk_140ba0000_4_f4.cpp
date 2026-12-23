// src/f4staging/f4blk_140ba0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ba4040
namespace f4m_140ba4040 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class TESContainer;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESBoundObject
{
public:
    enum
    {
        FORM_TYPE_ARMO = 0x1d,
    };

    char cTESForm[0x1a];
    unsigned char eFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    BGSInventoryItem(BGSInventoryItem& arItem);
    ~BGSInventoryItem();
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    void AddTemporaryInventoryItem(BGSInventoryItem& arItem);

    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

extern TESObjectREFR* DAT_145aa4388;   // the player

TESContainer* FUN_1404011f0(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer
void FUN_1403fc730(TESObjectREFR* apRef);              // TESObjectREFR::RemoveTemporaryInventoryItems

// Gives the player a temporary copy of each armor piece in the inventory.
struct AddTemporaryArmorFunctor
{
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        if (arItem.pObject->eFormType == TESBoundObject::FORM_TYPE_ARMO)
        {
            BGSInventoryItem kItem(arItem);
            DAT_145aa4388->AddTemporaryInventoryItem(kItem);
        }
        return BSContainer::Continue;
    }
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    AddTemporaryArmorFunctor& rFunctor;
};

void FUN_140ba6870(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (PowerArmorModMenu, 2128 bytes: the power armor reference at 0x2f8)
class PowerArmorModMenu
{
protected:
    void AddTemporaryItemsToPlayer();

public:
    char cExamineMenu[0x2f8];
    TESObjectREFR* pPowerArmorRef;
};

// Replaces the player's temporary items with the power armor's armor pieces.
// src: PC_PDB_2019 0x140ba4040
void PowerArmorModMenu::AddTemporaryItemsToPlayer()
{
    FUN_1403fc730(DAT_145aa4388);
    TESObjectREFR* pRef = pPowerArmorRef;
    if (pRef)
    {
        AddTemporaryArmorFunctor kAddArmor = {};
        BGSInventoryList* pList = pRef->pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            {
                if (kAddArmor(*it) != BSContainer::Continue)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = FUN_1404011f0(pRef);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), kAddArmor };
                FUN_140ba6870(pContainer, kVisitor);
            }
        }
    }
}
}   // namespace f4m_140ba4040

// @f4 0x140ba4af0
namespace f4m_140ba4af0 {
struct NiExtraData {
    uint64_t pad0[5];
    uint32_t id;
};

struct NiAVObject2 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
    uint8_t pad8[0x100];
    uint8_t flags;
};

struct LookupForm_1403546d0 {
    uint64_t dummy;
};

struct ModArray {
    uint64_t pad0;
    LookupForm_1403546d0** data;
    uint64_t pad10;
    uint32_t size;
};

struct LambdaCtx {
    ModArray* arr;
};

struct VatsEffectTarget {
    volatile long refCount;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern int64_t DAT_146542bd8;

void* FUN_141b97a10(void*, void*);
LookupForm_1403546d0* FUN_14003ca20(uint32_t);
extern "C" void* FUN_1400030d0(int);
VatsEffectTarget* FUN_1401e7d70(VatsEffectTarget*, void*);
void FUN_1401e83e0(void*);
void* FUN_1401e8220(int, int);
void FUN_1401e7e60(VatsEffectTarget*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

struct SmartPtr {
    VatsEffectTarget* ptr;
    SmartPtr(VatsEffectTarget* p) {
        ptr = p;
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr() {
        VatsEffectTarget* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_1401e7e60(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, 0);
        }
    }
};

int FUN_140ba4af0(LambdaCtx* ctx, NiAVObject2* obj) {
    if (obj && obj->vf8()) {
        if ((obj->flags & 1) == 0) {
            NiExtraData* extra = (NiExtraData*)FUN_141b97a10(obj, &DAT_146542bd8);
            if (extra) {
                uint32_t id = extra->id;
                if (id != 0) {
                    LookupForm_1403546d0* mod = FUN_14003ca20(id);
                    ModArray* arr = ctx->arr;
                    uint32_t idx = (uint32_t)-1;
                    for (uint32_t i = 0; i < arr->size; i++) {
                        if (idx != (uint32_t)-1) {
                            break;
                        }
                        if (arr->data[i] == mod) {
                            idx = i;
                        }
                    }
                    if (idx < (uint32_t)-1) {
                        void* mem = FUN_1400030d0(0xa8);
                        VatsEffectTarget* target = mem ? FUN_1401e7d70((VatsEffectTarget*)mem, obj) : 0;
                        SmartPtr sptarget(target);
                        FUN_1401e83e0(&sptarget);
                        FUN_1401e8220(0, 0);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ba4af0
