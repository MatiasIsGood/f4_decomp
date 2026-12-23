// src/f4staging/f4blk_140750000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14075b1b0
namespace f4m_14075b1b0 {
// src: PC_PDB_2019 0x14075b1b0

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class ObstacleTaskData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (idx != 0xffffffffu) {
            T* slot = &static_cast<T*>(Allocator::data)[idx];
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }
    void RemoveItem(const T& item) {
        uint32_t found = 0xffffffffu;
        uint32_t count = BSTArrayBase::size;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xffffffffu) {
                break;
            }
            if (static_cast<T*>(Allocator::data)[i] == item) {
                found = i;
            }
        }
        if (found != 0xffffffffu) {
            Remove(found, 1);
        }
    }
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    void Remove(uint32_t idx, uint32_t count);
};

class BSTaskJobber {
public:
    class Task;
    bool AttachTask(Task* task);
    uint8_t m_unk00[0x88];
};

class ObstacleJobber_14075b1b0 {
public:
    bool QueueTask(ObstacleTaskData* task);

    uint8_t m_unk00[0x1e8];
    BSTaskJobber m_jobber;
    BSTArray<ObstacleTaskData*, BSTArrayHeapAllocator> m_tasks;
    uint8_t m_unk288[0x2a0 - 0x288];
    BSSpinLock m_lock;
};

bool ObstacleJobber_14075b1b0::QueueTask(ObstacleTaskData* task) {
    m_lock.Lock();
    m_tasks.Add(task);
    m_lock.Unlock();

    uint32_t tries = 0;
    while (!m_jobber.AttachTask((BSTaskJobber::Task*)task)) {
        if (++tries >= 100) {
            m_lock.Lock();
            m_tasks.RemoveItem(task);
            m_lock.Unlock();
            return false;
        }
        Sleep(0);
    }
    return true;
}
}   // namespace f4m_14075b1b0

// @f4 0x14075bca0
namespace f4m_14075bca0 {
extern void* DAT_1458d0af8;
void FUN_14075bcd0(void*, void*);

int FUN_14075bca0(void* apArg1)
{
    FUN_14075bcd0(DAT_1458d0af8, apArg1);
    return 1;
}
}   // namespace f4m_14075bca0

// @f4 0x14075bcd0
namespace f4m_14075bcd0 {
extern unsigned DAT_1467347b4;                              // _tls_index
extern "C" __declspec(thread) unsigned char DAT_146a8d539;  // per-thread physics world lock state

extern "C" void* FUN_141d7f860(void* apCollisionObject);                        // bhkNPCollisionObject::GetWorld
extern "C" void FUN_141d6d890(void* apWorld);                                   // hknpBSWorld::markForWrite
extern "C" void FUN_141d6d8b0(void* apWorld);                                   // hknpBSWorld::unmarkForWrite
extern "C" void FUN_141d6d8f0(void* apWorld);                                   // hknpBSWorld::unmarkForRead
extern "C" void* FUN_141d83d90(void* apPhysicsSystem);                           // bhkPhysicsSystem::accessWorld
extern "C" unsigned int* FUN_141d7f7c0(void* apCollisionObject, unsigned int* auiBodyId);
extern "C" void* FUN_1414c1bb0(void* apPhysicsWorld, unsigned int aeEventType, unsigned int auiBodyId);
extern "C" unsigned int FUN_141b10830(unsigned int* auiHash, const void* apData, unsigned int auiStart);
extern "C" __declspec(dllimport) int memcpy_s(void* apDestination, size_t auiDestinationSize,
                                              const void* apSource, size_t auiCount);

struct bhkNPCollisionObject  // src: PDB 1.10.155
{
    unsigned char pad00[0x20];
    void* spSystem;                                            // +0x20, physics system
};

struct hknpBSWorld
{
    unsigned char pad00[0x01];
};

struct hknpWorld
{
    unsigned char pad00[0x01];
};

struct ScatterEntry  // one node of the manager's pointer set  // src: PDB 1.10.155
{
    const bhkNPCollisionObject* pKey;                          // +0x00
    ScatterEntry* pNext;                                       // +0x08
};

struct ScatterSet  // src: PDB 1.10.155
{
    unsigned char pad00[0x04];
    unsigned int m_uiSize;                                     // +0x04, entry count
    unsigned int m_uiFree;                                     // +0x08, freed entries
    unsigned char pad0C[0x04];
    ScatterEntry* m_pTerminator;                               // +0x10
    unsigned char pad18[0x08];
    ScatterEntry* m_pTable;                                    // +0x20
};

struct NavMeshObstacleManager  // src: PDB 1.10.155
{
    unsigned char pad00[0xe8];
    ScatterSet RemoveSignalSet;                                // +0xe8
};

// A member-function pointer of the listener: the entry point and its this-adjustor.  // src: PDB 1.10.155
struct EventHandler
{
    void* pfn;                                                 // +0x00
    unsigned int adjustor;                                     // +0x08
};

extern "C" void FUN_14075be70(const void* apInput, const void* apEvent);  // onBodyDeactivatedEvent
extern "C" void FUN_1407617c0(void* apSignal, unsigned char* apbRemoved, NavMeshObstacleManager* apListener,
                              EventHandler aMethod);          // hkSignal2::unsubscribe

// NavMeshObstacleManager::RemoveActivationListener: stops listening for the body's activation signal and
// drops the collision object from the pending-removal set.  // src: PDB 1.10.155
void FUN_14075bcd0(NavMeshObstacleManager* apManager, bhkNPCollisionObject* apCollisionObject)
{
    hknpBSWorld* pWorld = (hknpBSWorld*)FUN_141d7f860(apCollisionObject);
    int unlockMode = 1;
    if (DAT_146a8d539 == 0)
    {
        if (pWorld != nullptr)
            FUN_141d6d890(pWorld);
    }
    else
    {
        pWorld = nullptr;
        unlockMode = 2;
    }

    hknpWorld* pPhysicsWorld = (hknpWorld*)FUN_141d83d90(apCollisionObject->spSystem);
    if (pPhysicsWorld != nullptr)
    {
        unsigned int uiBodyId;
        unsigned int* pBodyId = FUN_141d7f7c0(apCollisionObject, &uiBodyId);
        void* pSignal = FUN_1414c1bb0(pPhysicsWorld, 11u, *pBodyId);

        unsigned int uiRemoved;
        EventHandler method;
        method.adjustor = 0;
        method.pfn = (void*)FUN_14075be70;
        FUN_1407617c0(pSignal, (unsigned char*)&uiRemoved, apManager, method);
        FUN_141b10830(&uiRemoved, apCollisionObject, 0);

        ScatterSet* pSet = &apManager->RemoveSignalSet;
        ScatterEntry* pTable = pSet->m_pTable;
        if (pTable != nullptr)
        {
            ScatterEntry* pEntry = &pTable[uiRemoved & (pSet->m_uiSize - 1)];
            if (pEntry->pNext != nullptr)
            {
                ScatterEntry* pPrev = nullptr;
            checkEntry:
                if (pEntry->pKey == apCollisionObject)
                    goto foundEntry;
                pPrev = pEntry;
                pEntry = pEntry->pNext;
                if (pEntry != pSet->m_pTerminator)
                    goto checkEntry;
                goto unlock;

            foundEntry:
                ScatterEntry* pNext = pEntry->pNext;
                if (pNext == pSet->m_pTerminator)
                {
                    if (pPrev != nullptr)
                        pPrev->pNext = pSet->m_pTerminator;
                    pEntry->pNext = nullptr;
                }
                else
                {
                    pEntry->pNext = nullptr;
                    memcpy_s(pEntry, sizeof(ScatterEntry), pNext, sizeof(ScatterEntry));
                    pNext->pNext = nullptr;
                }
                ++pSet->m_uiFree;
            }
        }
    }

unlock:
    if (pWorld != nullptr)
    {
        if (unlockMode == 0)
        {
            FUN_141d6d8f0(pWorld);
            return;
        }
        FUN_141d6d8b0(pWorld);
    }
}
}   // namespace f4m_14075bcd0

// @f4 0x14075be70
namespace f4m_14075be70 {
extern "C" void* FUN_141d7f280(void* self, void* key);
extern "C" void FUN_140758d10(void* self, void* ptr);
extern "C" void FUN_140758df0(void* self, void* ptr);

extern "C" void FUN_14075be70(void* self, void* a, uint8_t* b)
{
    void* result = FUN_141d7f280(*static_cast<void**>(a), b + 8);
    if (result != nullptr) {
        if (b[0xc] != 0) {
            FUN_140758d10(self, result);
        } else {
            FUN_140758df0(self, result);
        }
    }
}
}   // namespace f4m_14075be70

// @f4 0x14075bed0
namespace f4m_14075bed0 {
// src: PC_PDB_2019 0x14075bed0
class hknpWorld;
class hknpBSWorld;
struct hknpBodyId { unsigned int m_serialAndIndex; };

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 aData, unsigned int auiSeed);
}

struct Entry_14075bed0
{
    const bhkNPCollisionObject* key;
    Entry_14075bed0* pNext;
};

struct Set_14075bed0
{
    unsigned int pad00;
    unsigned int uiCapacity;        // +0x04
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry_14075bed0* pSentinel;     // +0x10
    void* pad18;
    Entry_14075bed0* pTable;        // +0x20

    __forceinline bool Contains(const bhkNPCollisionObject* apKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)apKey, 0);
        if (!pTable)
            return false;
        Entry_14075bed0* pEntry = &pTable[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return false;
        do
        {
            if (pEntry->key == apKey)
                return true;
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return false;
    }
};

class NavMeshObstacleManager
{
public:
    void onBodyRemovedSignal(hknpWorld* world, hknpBodyId bodyId);
private:
    void OnLostCollisionObject(const bhkNPCollisionObject* apObject);
public:
    char pad00[0xe8];
    Set_14075bed0 kCollisionObjects; // +0xe8
};

extern NavMeshObstacleManager* DAT_1458d0af8; // NavMeshObstacleManager::pinstanceS

void NavMeshObstacleManager::onBodyRemovedSignal(hknpWorld* world, hknpBodyId bodyId)
{
    bhkNPCollisionObject* pObject = bhkNPCollisionObject::Getbhk((const hknpBSWorld*)world, bodyId);
    if (pObject && kCollisionObjects.Contains(pObject))
        DAT_1458d0af8->OnLostCollisionObject(pObject);
}
}   // namespace f4m_14075bed0
