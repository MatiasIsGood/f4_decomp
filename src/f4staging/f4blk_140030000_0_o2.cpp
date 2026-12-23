// src/f4staging/f4blk_140030000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400301a0
namespace f4m_1400301a0 {
extern void* DAT_1458ced70;
void FUN_140034ec0(void*);
void FUN_140034fd0(void*);

void FUN_1400301a0(char* self)
{
    FUN_140034ec0(self + 0x38);
    FUN_140034fd0(self + 0x10);
    DAT_1458ced70 = nullptr;
}
}   // namespace f4m_1400301a0

// @f4 0x140030320
namespace f4m_140030320 {
// src: PC_PDB_2019 0x140030320 (BGSAnimationSubGraphDataSingleton::RemoveSubGraphData,
// Shared/Animation/BGSAnimationSubGraphDataSingleton.cpp)
// In the animation memory context and under the data lock, finds the race's sub-graph data and removes the given
// sub-graph data that the adding race contributed.

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed) throw();
}

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned int, unsigned int>)
struct RaceIndexMapEntry
{
    unsigned int key;           // 00
    unsigned int value;         // 04
    RaceIndexMapEntry* next;    // 08
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable>, reduced)
struct RaceIndexMap
{
    bool GetAt(unsigned int auiKey, unsigned int& arValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, auiKey, 0);
        RaceIndexMapEntry* found = 0;
        if (pEntries)
        {
            RaceIndexMapEntry* entry = &pEntries[hash & (uiCapacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == auiKey)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != pSentinel);
            }
        }
        bool result = found != 0;
        if (result)
            arValue = found->value;
        return result;
    }

    unsigned __int64 uiPad00;       // 00
    unsigned int uiPad08;           // 08
    unsigned int uiCapacity;        // 0C
    unsigned int uiFree;            // 10
    unsigned int uiGood;            // 14
    RaceIndexMapEntry* pSentinel;   // 18
    unsigned __int64 uiAllocPad;    // 20
    RaceIndexMapEntry* pEntries;    // 28
};

struct SubGraphData;

// src: PC_PDB_2019 (RaceSubGraphData, reduced)
class RaceSubGraphData
{
public:
    void RemoveData(unsigned int aAddingRaceFormID, const SubGraphData& arSubGraphData) throw();

    char unk000[0x200];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
};

// src: PC_PDB_2019
class BGSAnimationSubGraphDataSingleton
{
public:
    void RemoveSubGraphData(unsigned int aRaceFormID, unsigned int aAddingRaceFormIDC, const SubGraphData& arSubGraphData);

    void* pSingletonPad;                                            // 00
    RaceIndexMap RaceToSubGraphDataIndexMap;                        // 08
    BSTArray<RaceSubGraphData, BSTArrayHeapAllocator> RaceSubGraphDataA;   // 38
    BSReadWriteLock DataLock;                                       // 50
};

void BGSAnimationSubGraphDataSingleton::RemoveSubGraphData(unsigned int aRaceFormID, unsigned int aAddingRaceFormIDC,
    const SubGraphData& arSubGraphData)
{
    MemoryContextScope scope(0x73);
    BSAutoWriteLock locker(&DataLock);
    unsigned int uiIndex;
    if (RaceToSubGraphDataIndexMap.GetAt(aRaceFormID, uiIndex) && uiIndex < RaceSubGraphDataA.size)
        RaceSubGraphDataA[uiIndex].RemoveData(aAddingRaceFormIDC, arSubGraphData);
}
}   // namespace f4m_140030320

// @f4 0x140030760
namespace f4m_140030760 {
void FUN_140031d60(void* item);

struct BlockContainer_140030760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t* blocks;     
    uint32_t blockCount; 
    uint32_t unk44;      
    uint32_t count;      
};

void FUN_140030760(BlockContainer_140030760* container)
{
    uint8_t* end = 0;
    uint8_t* begin = end;
    if (container->count != 0)
    {
        begin = container->blocks;
        end = begin + ((uint64_t)container->count << 9);
    }
    for (uint8_t* block = begin; block != end; block += 0x200)
        FUN_140031d60(block);
}
}   // namespace f4m_140030760

// @f4 0x1400308d0
namespace f4m_1400308d0 {
// addr: 0x1400308d0
// src: public symbol PC_PDB_2019 0x1400308d0
// BGSAnimationSubGraphDataSingleton::HasSubgraphData(auiRaceFormID, areRole, arRefr, arTargetA, abFirst)

class IKeywordFormBase_1400308d0;
class BSReadWriteLock_1400308d0;
class RaceSubGraphData_1400308d0;

template <class T>
class BSScrapArray_1400308d0;

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC, RaceSubGraphData::HasSubGraphData
extern void FUN_141b10930(BSReadWriteLock_1400308d0* self) throw();
extern void FUN_141b10bf0(BSReadWriteLock_1400308d0* self) throw();
extern void FUN_141b107a0(uint32_t& result, uint32_t value, uint32_t seed) throw();
extern bool FUN_140032230(const RaceSubGraphData_1400308d0* self, const uint32_t& areRole,
    const IKeywordFormBase_1400308d0& arRefr,
    const BSScrapArray_1400308d0<const IKeywordFormBase_1400308d0*>& arTargetA, bool abFirst) throw();

class BSReadWriteLock_1400308d0 {
public:
    void LockForRead() { FUN_141b10930(this); }
    void UnlockRead() { FUN_141b10bf0(this); }

    uint32_t m_writerThreadId;
    uint32_t m_lock;
};

class RaceSubGraphData_1400308d0 {
public:
    bool HasSubGraphData(const uint32_t& areRole, const IKeywordFormBase_1400308d0& arRefr,
        const BSScrapArray_1400308d0<const IKeywordFormBase_1400308d0*>& arTargetA, bool abFirst) const
    {
        return FUN_140032230(this, areRole, arRefr, arTargetA, abFirst);
    }

    char m_data[0x200];
};

struct BSTScatterTableEntry_1400308d0 {
    uint32_t key;
    uint32_t value;
    BSTScatterTableEntry_1400308d0* next;
};

struct BSTHashMap_1400308d0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t unk10;
    uint32_t unk14;
    BSTScatterTableEntry_1400308d0* sentinel;
    uint32_t unk20;
    uint32_t unk24;
    BSTScatterTableEntry_1400308d0* entries;

    BSTScatterTableEntry_1400308d0* Find(const uint32_t& key) const {
        uint32_t crc;
        FUN_141b107a0(crc, key, 0);
        BSTScatterTableEntry_1400308d0* table = entries;
        BSTScatterTableEntry_1400308d0* result = nullptr;
        if (table) {
            BSTScatterTableEntry_1400308d0* entry = &table[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    bool GetAt(const uint32_t& key, uint32_t& out) const {
        BSTScatterTableEntry_1400308d0* entry = Find(key);
        bool found = entry != nullptr;
        if (found) {
            out = entry->value;
        }
        return found;
    }
};

template <class T>
struct BSTArray_1400308d0 {
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t count;
    uint32_t pad14;
};

class BSAutoReadLock_1400308d0 {
public:
    BSAutoReadLock_1400308d0(BSReadWriteLock_1400308d0* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock_1400308d0() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock_1400308d0* lock;
};

class BGSAnimationSubGraphDataSingleton_1400308d0 {
public:
    bool FUN_1400308d0(uint32_t auiRaceFormID, const uint32_t& areRole, const IKeywordFormBase_1400308d0& arRefr,
        const BSScrapArray_1400308d0<const IKeywordFormBase_1400308d0*>& arTargetA, bool abFirst);

private:
    void* m_vtbl;
    BSTHashMap_1400308d0 RaceToSubGraphDataIndexMap;
    BSTArray_1400308d0<RaceSubGraphData_1400308d0> RaceSubGraphDataA;
    BSReadWriteLock_1400308d0 DataLock;
};

bool BGSAnimationSubGraphDataSingleton_1400308d0::FUN_1400308d0(uint32_t auiRaceFormID, const uint32_t& areRole,
    const IKeywordFormBase_1400308d0& arRefr,
    const BSScrapArray_1400308d0<const IKeywordFormBase_1400308d0*>& arTargetA, bool abFirst)
{
    bool result = false;
    BSAutoReadLock_1400308d0 guard(&DataLock);
    uint32_t index;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, index)) {
        if (index < RaceSubGraphDataA.count) {
            result = RaceSubGraphDataA.data[index].HasSubGraphData(areRole, arRefr, arTargetA, abFirst);
        }
    }
    return result;
}
}   // namespace f4m_1400308d0

// @f4 0x140030ab0
namespace f4m_140030ab0 {
struct Registration;
struct LookupContext;
struct ReferenceQueue;

struct SharedReference
{
    Registration* registration;
};

struct ReadLock
{
    uint32_t writerThread;
    uint32_t state;
};

struct RegistrationTable
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    ReadLock lock;
};

struct ReferenceList
{
    uint32_t capacityFlags;
    uint32_t reserved04;
    Registration** storage;
    uint32_t count;
    uint32_t reserved14;
};

struct RegistrationEntry
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    ReferenceList references;
    uint64_t reserved50;
    SharedReference value;
};

void FUN_141b10930(ReadLock* lock);
void FUN_141b10bf0(ReadLock* lock);
RegistrationEntry* FUN_140031240(RegistrationTable* table, uint32_t id, const LookupContext* context);
SharedReference& FUN_141b41ed0(SharedReference* destination, const SharedReference& source);
void FUN_1400330c0(const ReferenceList* references, ReferenceQueue* output);

struct ReadGuard
{
    ReadLock* lock;

    void Enter(ReadLock& readLock)
    {
        lock = &readLock;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
        {
            FUN_141b10bf0(lock);
        }
    }
};

bool FUN_140030ab0(RegistrationTable* table, uint32_t id, const LookupContext* context,
                  SharedReference* output, ReferenceQueue* references)
{
    bool found = false;
    ReadGuard guard;
    guard.Enter(table->lock);
    RegistrationEntry* entry = FUN_140031240(table, id, context);
    if (entry)
    {
        found = true;
        FUN_141b41ed0(output, entry->value);
        FUN_1400330c0(&entry->references, references);
    }
    guard.Leave();
    return found;
}
}   // namespace f4m_140030ab0
