// src/f4staging/f4blk_141340000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141342030
namespace f4m_141342030 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141342030
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141340c20(HashMap_141342030* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141341c60(HashMap_141342030* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141342030(HashMap_141342030* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141340c20(map, map->entries, hash, key, value, &existed))
    {
        FUN_141341c60(map);
    }
}
}   // namespace f4m_141342030

// @f4 0x141342150
namespace f4m_141342150 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141341de0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141342150(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141341de0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_141342150

// @f4 0x1413422f0
namespace f4m_1413422f0 {
struct ProfileName
{
    const char* text;
    uint64_t token;
};

struct ProfileNameArray;
void FUN_141b41e60(ProfileName* name);
void FUN_141b111f0(ProfileNameArray* array);
void FUN_141b11250(ProfileNameArray* array);
void FUN_141b10fc0(uint32_t* count);

struct ProfileNameArray
{
    ProfileName* names;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void Destroy()
    {
        ProfileName* name = names;
        if (name)
        {
            if (count)
            {
                size_t remaining = count;
                do
                {
                    FUN_141b41e60(name);
                    ++name;
                } while (--remaining);
            }
            FUN_141b111f0(this);
            count = 0;
        }
        FUN_141b10fc0(&count);
        FUN_141b11250(this);
    }
};

struct ProfileTable
{
    void* dispatch;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const void* chainEnd;
    void* allocator;
    void* entries;
};

struct ProfileMap
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const void* chainEnd;
    void* allocator;
    void* entries;
};

struct ScriptProfiler
{
    const void* dispatch;
    void* profileOutput;
    void* recordingState;
    uint64_t sampleCount;
    ProfileTable scripts;
    ProfileTable functions;
    ProfileMap events;
    ProfileNameArray names;
};

extern const void* const DAT_142d90ce8[];
void FUN_1413423b0(ScriptProfiler* profiler);
void FUN_141346af0(ProfileMap* events);
void FUN_141346a20(ProfileTable* functions);
void FUN_141346960(ProfileTable* scripts);
void FUN_142701af0(ScriptProfiler* profiler);

void FUN_1413422f0(ScriptProfiler* profiler)
{
    profiler->dispatch = DAT_142d90ce8;
    FUN_1413423b0(profiler);
    profiler->names.Destroy();
    FUN_141346af0(&profiler->events);
    FUN_141346a20(&profiler->functions);
    FUN_141346960(&profiler->scripts);
    return FUN_142701af0(profiler);
}
}   // namespace f4m_1413422f0

// @f4 0x141342630
namespace f4m_141342630 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_1342630 {
    uint8_t unk00[8];
    BSSpinLock lock;
    void* log;
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* pState);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, uint32_t size, uint32_t a3, uint32_t a4);
extern "C" void* __fastcall FUN_141cf37f0(void* mem, const char* name, const char* path, uint32_t a4, uint32_t a5, uint32_t a6);
extern "C" void __fastcall FUN_141cf38f0(void* log);
extern "C" void __fastcall FUN_141b0f2e0(void* mgr, void* p, uint32_t a3);

void __fastcall target_141342630(Obj_1342630* self, uint8_t flag) {
    LockGuard guard(&self->lock);
    if (flag) {
        if (!self->log) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, 0);
            self->log = mem ? FUN_141cf37f0(mem, "Global", "Logs/Script/Profiling", 0, 4, 0x800) : 0;
        }
    } else {
        void* log = self->log;
        if (log) {
            FUN_141cf38f0(log);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, log, 0);
        }
        self->log = 0;
    }
}
}   // namespace f4m_141342630

// @f4 0x141342760
namespace f4m_141342760 {
void FUN_1400244d0(BSSpinLock* lock, const char* name); // lock

// Holds a spin lock until released.
struct Locker_141342760
{
    Locker_141342760(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, NULL); }
    void Release()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Owner_141342760
{
    bool FUN_141342760();

    uint64_t   unk00;
    BSSpinLock lock;  // 0x08
    void*      value; // 0x10
};

// Reports, under the lock, whether a value is set.
bool Owner_141342760::FUN_141342760()
{
    Locker_141342760 locker(&lock);
    bool result = value != NULL;
    locker.Release();
    return result;
}
}   // namespace f4m_141342760

// @f4 0x141342ad0
namespace f4m_141342ad0 {
// src: PC_PDB_2019 0x141342ad0
// GameScript::Profiler::UnregisterStackForProfile(unsigned int)

extern "C" {
    void FUN_141348a60(void* buffer, const char* format, uint64_t value, uint32_t id);
    void FUN_141b0f2e0(void* manager, void* block, bool release);
    void FUN_141b0f450(void* manager, unsigned int* fence);
    void FUN_141b107a0(uint32_t& crc, uint32_t id, uint32_t seed);
    long long FUN_141b1a1a0(const void* timer);
    void FUN_141cf38f0(void* log);
    bool FUN_141cf3d20(void* log, const char* category, bool flush);

    extern uint64_t DAT_145b5b6b0;
    extern char DAT_142c4bb83[];
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

struct BSLogEntry
{
    unsigned int id;
    void* log;
    BSLogEntry* next;
};

struct SBuffer
{
    char text[40];
    const char* name;
    int flag;
};

namespace GameScript
{

class Profiler
{
public:
    void UnregisterStackForProfile(unsigned int auiStackID);

private:
    void* vtable;
    BSSpinLock kDataLock;
    void* pGlobalProfilingLog;
    unsigned char pad0[0xc];
    unsigned int tableSize;
    unsigned int modificationCount;
    unsigned char pad1[4];
    void* pListEnd;
    unsigned char pad2[4];
    BSLogEntry* pTable;
    unsigned char pad3[0x78];
    long long lastTime;
};

void Profiler::UnregisterStackForProfile(unsigned int auiStackID)
{
    BSAutoLock<BSSpinLock> guard(kDataLock);

    uint32_t crc;
    FUN_141b107a0(crc, auiStackID, 0);

    BSLogEntry* found = 0;
    BSLogEntry* table = pTable;
    if (table)
    {
        size_t slot = (size_t)(tableSize - 1) & (size_t)crc;
        BSLogEntry* node = table + slot;
        if (node && node->next)
        {
            do
            {
                if (node->id == auiStackID)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != (BSLogEntry*)pListEnd);
        }
    }

    bool bFound = (found != 0);
    if (bFound && bFound)
    {
        void* log = found->log;
        if (log)
        {
            SBuffer buffer;
            buffer.name = 0;
            buffer.flag = 0;

            long long now = FUN_141b1a1a0(&lastTime);
            unsigned long long elapsed = (unsigned long long)(now - lastTime) * 1000000ULL / DAT_145b5b6b0;
            FUN_141348a60(&buffer, "%I64u^DONE^%u", elapsed, auiStackID);
            FUN_141cf3d20(log, buffer.name ? buffer.name : DAT_142c4bb83, false);
            FUN_141cf38f0(log);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, log, false);
        }

        uint32_t crc2;
        FUN_141b107a0(crc2, auiStackID, 0);
        BSLogEntry* table2 = pTable;
        if (table2)
        {
            size_t slot2 = (size_t)(tableSize - 1) & (size_t)crc2;
            BSLogEntry* node2 = table2 + slot2;
            if (node2->next)
            {
                BSLogEntry* prev = 0;
                do
                {
                    if (node2->id == auiStackID)
                    {
                        BSLogEntry* nextNode = node2->next;
                        if (nextNode == (BSLogEntry*)pListEnd)
                        {
                            if (prev)
                                prev->next = (BSLogEntry*)pListEnd;
                            node2->next = 0;
                        }
                        else
                        {
                            node2->next = 0;
                            memcpy_s(node2, 0x18, nextNode, 0x18);
                            nextNode->next = 0;
                        }
                        ++modificationCount;
                        break;
                    }
                    prev = node2;
                    node2 = node2->next;
                } while (node2 != (BSLogEntry*)pListEnd);
            }
        }
    }


}

} // namespace GameScript
}   // namespace f4m_141342ad0
