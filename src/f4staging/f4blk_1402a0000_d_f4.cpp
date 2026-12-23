// src/f4staging/f4blk_1402a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <Windows.h>
#include <intrin.h>

// @f4 0x1402adc00
namespace f4m_1402adc00 {
class TESObjectREFR;
class Actor;

template <class T0, class T1>
class BSPointerHandle : public T1 {
public:
    BSPointerHandle(const BSPointerHandle& other) : T1(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->iBits == other.iBits; }
};

struct FinalizeDismembermentData {
    ~FinalizeDismembermentData();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

namespace {
    void FinalizeDismembermentForActor(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > actorHandle,
        FinalizeDismembermentData* data);
}

class BSNonReentrantSpinLock {
public:
    struct SpinWait {
        uint32_t count;
        SpinWait() : count(0) {}
        void Wait() {
            if (count < 10000) {
                ++count;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    };

    void Lock() {
        SpinWait wait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            wait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

class BGSDismembermentManager {
public:
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

    class DismemberState {
    public:
        char pad00[0x40];
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actorHandle;
    };

    struct DismemberStateRing {
        char pad00[0x7a00];
        DismemberState* states[256];
        char pad8200[0x40];
        volatile uint64_t headIndex;
        char pad82c8[0x38];
        uint64_t processIndex;
        char pad8308[0x38];
        volatile uint64_t tailIndex;
        char pad8348[0xb8];

        bool HasPending() const {
            uint64_t process = processIndex;
            return process != headIndex;
        }
        bool IsIdle() const { return tailIndex == headIndex; }
        DismemberState* GetProcessState() const { return states[processIndex % 256]; }
        DismemberState* GetState(uint64_t index) const { return states[index % 256]; }
    };

    struct FinalizeEntry {
        ObjectRefHandle key;
        uint32_t pad04;
        FinalizeDismembermentData* value;
        FinalizeEntry* next;
    };

    struct FinalizeMap {
        char pad00[0x0c];
        uint32_t size;
        uint32_t freeCount;
        uint32_t lastFree;
        char pad20[0x10];
        FinalizeEntry* entries;

        uint32_t GetCount() const { return size - freeCount; }
    };

    void ProcessQueuedDismemberments();

private:
    void ApplyDismemberment(DismemberState& state);

    char pad00[0x80];
    DismemberStateRing StateRing;
    BSNonReentrantSpinLock FinalizeDismembermentMapLock;
    FinalizeMap FinalizeDismembermentMap;
};

// src: PC_PDB_2019 0x1402adc00
void BGSDismembermentManager::ProcessQueuedDismemberments()
{
    if (StateRing.HasPending())
    {
        DismemberState* current = StateRing.GetProcessState();
        bool bActorInProgress = false;
        for (uint64_t i = StateRing.tailIndex; !bActorInProgress && i != StateRing.processIndex; ++i)
        {
            bActorInProgress = (StateRing.GetState(i)->actorHandle == current->actorHandle);
        }
        if (!bActorInProgress)
        {
            ApplyDismemberment(*current);
            ++StateRing.processIndex;
        }
        return;
    }

    if (StateRing.IsIdle() && FinalizeDismembermentMap.GetCount() != 0)
    {
        BSAutoLock<BSNonReentrantSpinLock> lock(FinalizeDismembermentMapLock);
        auto fn = [](ObjectRefHandle handle, FinalizeDismembermentData* data) {
            FinalizeDismembermentForActor(handle, data);
            delete data;
        };
        FinalizeEntry* entry = FinalizeDismembermentMap.entries;
        if (entry)
        {
            uint32_t remaining = FinalizeDismembermentMap.size;
            while (remaining-- != 0)
            {
                if (entry->next != 0)
                {
                    fn(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        }
        else
        {
            FinalizeDismembermentMap.size = 0;
        }
        FinalizeDismembermentMap.freeCount = FinalizeDismembermentMap.size;
        FinalizeDismembermentMap.lastFree = FinalizeDismembermentMap.size;
    }
}
}   // namespace f4m_1402adc00
