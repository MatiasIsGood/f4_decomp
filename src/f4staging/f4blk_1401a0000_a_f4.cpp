// src/f4staging/f4blk_1401a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1401aa030
namespace f4m_1401aa030 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Arg1 {
    uint8_t key0;
    uint8_t flag1;
};

struct Arg2 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

extern bool FUN_140080710(void* sub, uint8_t key);

// src: PC_PDB_2019 0x1401aa030
uint32_t fn_1401aa030(Arg1* a1, Arg2* a2) {
    uint8_t k = a1->key0;
    bool ok;
    {
        ScopedReadLock guard(&a2->lock20);
        ok = FUN_140080710(a2->sub8, k);
    }
    if (ok) {
        a1->flag1 = 1;
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401aa030

// @f4 0x1401aa0b0
namespace f4m_1401aa0b0 {
class TESBoundObject : public TESForm
{
};

class BGSEquipSlot;
class TBO_InstanceData;
class ExtraDataList;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    volatile long m_refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = p;
        if (pObject && _InterlockedDecrement(&pObject->m_refCount) == 0)
            delete pObject;
    }

    T* operator->() const { return p; }

private:
    T* p;
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

    TESForm* pForm;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSEquipType
{
public:
    static uint32_t GetEquipSlotIndex(const BGSObjectInstance& arInstance, const BGSEquipSlot* apSlot);
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        volatile long m_refCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    class GetEquippedStackFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const Stack& arStack);

        const Stack* pFoundStack;
        uint16_t usFoundStackID;
        TESBoundObject* pObject;
        const BGSEquipSlot* pEquipSlot;
    };
};

// src: PC_PDB_2019 0x1401aa0b0
BSContainer::ForEachResult BGSInventoryItem::GetEquippedStackFunctor::operator()(const Stack& arStack)
{
    if (arStack.usFlags & 7)
    {
        uint32_t uiSlotIndex = pEquipSlot
            ? BGSEquipType::GetEquipSlotIndex(BGSObjectInstance(pObject, arStack.spExtra->GetInstanceData()), pEquipSlot)
            : 0;

        if (arStack.usFlags & (1 << uiSlotIndex))
            pFoundStack = &arStack;
        else
            ++usFoundStackID;
    }
    else
    {
        ++usFoundStackID;
    }

    return pFoundStack ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1401aa0b0
