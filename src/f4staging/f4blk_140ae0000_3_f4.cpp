// src/f4staging/f4blk_140ae0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <memory>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ae3120
namespace f4m_140ae3120 {
// src: PC_PDB_2019 0x140ae3120

struct TlsScopeGuard {
    uint32_t saved;
    TlsScopeGuard(uint32_t val) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = val; }
    ~TlsScopeGuard() { DAT_146a8c9c0 = saved; }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apMemoryManager, unsigned int* apInitState);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    static MemoryManager* GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    const char* data;
};

namespace InterfaceStrings {
    const BSFixedString& QHUDMenu();
}

enum UI_MESSAGE_TYPE {
    kUIMessage_0 = 0
};

class HUDData {
public:
    HUDData();
    virtual ~HUDData();

    uint64_t f08;
    uint64_t f10;
    BSFixedString Type;        // +0x18
    uint64_t f20[3];           // +0x20..+0x37
    uint32_t f38;              // +0x38
    bool bFlag;                // +0x3c
    unsigned int uiValue;      // +0x40
    unsigned int uiValue2;     // +0x44
    float fValue;              // +0x48
    uint32_t pad4C;            // +0x4c
};

class UIMessageQueue {
public:
    template <typename T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;

namespace {

// src: PC_PDB_2019 0x140ae3120
void GenerateHUDMessage(
    const BSFixedString& arType,
    bool abFlag,
    unsigned int auiValue,
    unsigned int auiValue2)
{
    TlsScopeGuard guard(0x42);
    if (DAT_1458d0ac8) {
        void* pMem = MemoryManager::GetSingleton()->Allocate(sizeof(HUDData), 0, false);
        HUDData* pRaw = pMem ? new (pMem) HUDData() : 0;
        std::unique_ptr<HUDData> phudData(pRaw);
        pRaw->Type = arType;
        pRaw->bFlag = abFlag;
        pRaw->uiValue = auiValue;
        pRaw->uiValue2 = auiValue2;
        UIMessageQueue* pQueue = DAT_1458d0ac8;
        pQueue->AddMessage(InterfaceStrings::QHUDMenu(), kUIMessage_0, phudData);
    }
}

} // namespace
}   // namespace f4m_140ae3120

// @f4 0x140ae3520
namespace f4m_140ae3520 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spin);
void FUN_142050280(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void FUN_140ae3520(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    FUN_142050280(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace f4m_140ae3520
