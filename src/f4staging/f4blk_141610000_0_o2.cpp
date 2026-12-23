// src/f4staging/f4blk_141610000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>
#include <intrin.h>
#include <new>
#include <windows.h>
#include <string.h>

// @f4 0x141610030
namespace f4m_141610030 {
// src: PC_PDB_2019 0x141610030
// BSAnimation/AnimationClipDataSingleton.cpp

class BoundAnimationData;
class LoadedGraphData;
class SubgraphClipData;
class AnimationDataSetupEvent;
class AnimationDataCleanupEvent;
struct SubgraphIdentifier;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the lock's member functions, which the shared header does not declare yet
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSWriteLocker
{
public:
    explicit BSWriteLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    void Release()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    struct NoOpPreviousValueFunctor
    {
    };

    using BSTScatterTableBase<Traits>::Rehash;

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
               const typename Traits::value_type& arValue, PreviousValueFunctor& arPrevious);
};

struct BSTDefaultScatterTable;

typedef BSTScatterTableTraits<BSFixedString, BoundAnimationData*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BoundAnimationData*, BSTScatterTableDefaultKVStorage> >,
                              8> OffsetDataTraits;
typedef BSTScatterTableKernel<OffsetDataTraits> OffsetDataKernel;

// the table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                 BSTScatterTableDefaultHashPolicy<Key>,
                                                 BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                 8> > mTable;
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    T* pInstance;
};

struct BSTSingletonSDMOpStaticBuffer;

class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>,
                                    public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
private:
    void AddAnimationOffsetData(const BSFixedString& arAnimationFilepathC, BoundAnimationData* arBoundData);

    BSTHashMap<BSFixedString, const LoadedGraphData*, BSTDefaultScatterTable> mClipGeneratorData;   // 0x18
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;        // 0x48
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;          // 0x78
    BSReadWriteLock ClipDataSingletonLock;                                                           // 0xa8
};

void AnimationClipDataSingleton::AddAnimationOffsetData(const BSFixedString& arAnimationFilepathC,
                                                        BoundAnimationData* arBoundData)
{
    BSWriteLocker locker(&ClipDataSingletonLock);
    OffsetDataKernel* pTable = &mAnimationOffsetData.mTable;
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64&)arAnimationFilepathC, 0);
    const unsigned int uiHash = uiCRC;
    OffsetDataKernel::NoOpPreviousValueFunctor previous;
    while (!pTable->SetAt(pTable->pEntries, uiHash, arAnimationFilepathC, arBoundData, previous))
        pTable->Rehash();
    locker.Release();
}
}   // namespace f4m_141610030

// @f4 0x1416103b0
namespace f4m_1416103b0 {
// An interned string; the event names are compared by pool pointer.
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    const char* m_pString;   // +0x00

    bool operator==(const BSFixedString& aRhs) const { return m_pString == aRhs.m_pString; }
};

// One animation event.  src: reasoned layout (16-byte stride)
struct ClipEvent {
    BSFixedString m_name;    // +0x00
    float m_fTime;           // +0x08
    bool m_bFlag;            // +0x0c
    uint8_t m_pad00d[3];
};

// src: PC_PDB_2019 0x1416103b0 (ClipGeneratorData)
class ClipGeneratorData {
public:
    bool GetClipGeneratorEvent(const BSFixedString& arEventNameC, float aDurationC,
                               float& arOutTime) const;

    BSFixedString BoundAnimationName;   // +0x00
    float Speed;                        // +0x08
    float CropStartTime;                // +0x0c
    unsigned char EventCount;           // +0x10
    bool Mirrored;                      // +0x11
    bool Dynamic;                       // +0x12
    uint8_t m_pad013[5];
    ClipEvent m_events[1];              // +0x18
};

// Looks up the first event with the given name; writes its time (or the time
// remaining before it, when the flag is set) to arOutTime.
bool ClipGeneratorData::GetClipGeneratorEvent(const BSFixedString& arEventNameC,
                                              float aDurationC, float& arOutTime) const
{
    bool found = false;

    const ClipEvent* pEvent = m_events;
    const ClipEvent* pEnd = pEvent + EventCount;

    while (pEvent != pEnd)
    {
        if (found)
            break;

        if (pEvent->m_name == arEventNameC)
        {
            arOutTime = pEvent->m_bFlag ? aDurationC - pEvent->m_fTime : pEvent->m_fTime;
            found = true;
        }

        ++pEvent;
    }

    return found;
}
}   // namespace f4m_1416103b0

// @f4 0x141610550
namespace f4m_141610550 {
// The object being destroyed.
struct Self
{
    unsigned char pad08[8];
    void* field08;            // 0x08
    unsigned char pad10[8];
    void* field18;            // 0x18
    unsigned char pad20[8];
    void* field28;            // 0x28
    unsigned char pad30[5];
    uint8_t field35;          // 0x35
};

extern "C" void* DAT_1458d0770;
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void FUN_1416100f0(void* global, void* string, void* self);
extern "C" void FUN_141b0f450(void* manager, uint32_t* state);
extern "C" void FUN_141b41e60(void* string);

// Releases the object's strings and tagged allocations.
extern "C" void FUN_141610550(Self* self)
{
    if (DAT_1458d0770 != 0 && self->field35 != 0)
        FUN_1416100f0(DAT_1458d0770, &self->field28, self);

    FUN_141b41e60(&self->field28);

    void* first = (void*)((uintptr_t)self->field18 & ~(uintptr_t)1);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(first, false);

    void* second = (void*)((uintptr_t)self->field08 & ~(uintptr_t)1);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(second, false);
}
}   // namespace f4m_141610550

// @f4 0x141610600
namespace f4m_141610600 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
__int64 FUN_141612f60(__int64, __int64, __int64, __int64);

static __forceinline void Help_1(unsigned int& v1001, __int64& a0, __int64& v1002, unsigned int& v1003, unsigned int& v1004)
{
    v1001 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 8));
    v1002 = (__int64)((__int64)(a0) + (__int64)8);
    v1003 = (unsigned char)(~(unsigned char)(v1001));
    v1004 = (unsigned int)(v1003 & (unsigned int)1);
}

void FUN_141610600(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1001;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;

    {
        Help_1(v1001, a0, v1002, v1003, v1004);
        if ((unsigned int)*(int*)((char*)(v1002) + 8) > v1004) {
            {
                __int64 v_lh0;
                v1005 = (__int64)((__int64)&v_lh0);
            }
            FUN_141612f60((__int64)(v1002), (__int64)((__int64)(a1)), (__int64)((__int64)(a2)), (__int64)(v1005));
            return;
        }
    }
    *(float*)((char*)((__int64)(a2))) = DAT_145c08da0;
    *(float*)((char*)((__int64)(a2)) + 4) = DAT_145c08da4;
    *(float*)((char*)((__int64)(a2)) + 8) = DAT_145c08da8;
}
}   // namespace f4m_141610600

// @f4 0x141610650
namespace f4m_141610650 {
extern unsigned char DAT_143848c00[];
extern unsigned char DAT_143848c04[];
extern unsigned char DAT_143848c08[];
extern unsigned char DAT_143848c0c[];
__int64 FUN_1416131d0(__int64, __int64, __int64, __int64);

static __forceinline void Help_1(unsigned int& v1001, __int64& a0, __int64& v1002, unsigned int& v1003, unsigned int& v1004)
{
    v1001 = (unsigned int)(*(unsigned char*)((char*)((__int64)(a0)) + 24));
    v1002 = (__int64)((__int64)(a0) + (__int64)24);
    v1003 = (unsigned char)(~(unsigned char)(v1001));
    v1004 = (unsigned int)(v1003 & (unsigned int)1);
}

int FUN_141610650(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1001;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    
    {
      __int64 t6;
      Help_1(v1001, a0, v1002, v1003, v1004);
      if ((unsigned int)*(int*)((char*)(v1002) + 8) > v1004) {
          {
            __int64 v_lh0;
            v1005 = (__int64)((__int64)&v_lh0);
          }
          t6 = (__int64)FUN_1416131d0((__int64)(v1002), (__int64)((__int64)(a1)), (__int64)((__int64)(a2)), (__int64)(v1005));
          return (int)(t6);
      }
    }
    v1006 = (unsigned int)((int)(*(int*)DAT_143848c00));
    *(int*)((char*)((__int64)(a2))) = (int)(v1006);
    v1007 = (unsigned int)((int)(*(int*)DAT_143848c04));
    *(int*)((char*)((__int64)(a2)) + 4) = (int)(v1007);
    v1008 = (unsigned int)((int)(*(int*)DAT_143848c08));
    *(int*)((char*)((__int64)(a2)) + 8) = (int)(v1008);
    v1009 = (unsigned int)((int)(*(int*)DAT_143848c0c));
    *(int*)((char*)((__int64)(a2)) + 12) = (int)(v1009);
    return (int)((int)(v1009));
}
}   // namespace f4m_141610650

// @f4 0x1416106a0
namespace f4m_1416106a0 {
// Finds the first entry whose key matches and copies its value out.
// src: PDB 1.10.155

struct Entry_1416106a0
{
    unsigned long long key; // +0x00
    unsigned int value;     // +0x08
    unsigned int pad0c;     // +0x0c
};

struct Object_1416106a0
{
    unsigned char pad00[0x34]; // +0x00..+0x33
    unsigned char count;       // +0x34
    unsigned char pad35[3];    // +0x35..+0x37
    Entry_1416106a0 entries[1]; // +0x38
};

bool FUN_1416106a0(Object_1416106a0* self, const unsigned long long* key, unsigned int* out)
{
    bool found = false;
    Entry_1416106a0* p = self->entries;
    Entry_1416106a0* end = p + self->count;

    while (p != end && !found)
    {
        if (p->key == *key)
        {
            *out = p->value;
            found = true;
        }
        ++p;
    }

    return found;
}
}   // namespace f4m_1416106a0

// @f4 0x1416106f0
namespace f4m_1416106f0 {
uint64_t FUN_141610030(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d0770;

void FUN_1416106f0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x35);
    if (value1 != 0) {
        return;
    }
    const uint64_t value2 = DAT_1458d0770;
    if (value2 == 0) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x35) = 1;
        return;
    }
    FUN_141610030(value2, arg1 + 0x28, arg1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x35) = 1;
    return;
}
}   // namespace f4m_1416106f0

// @f4 0x141610730
namespace f4m_141610730 {
extern char DAT_145c08da0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141610730() const;
};

const void* BGSProcedureRangeExecState::FUN_141610730() const
{
    return &DAT_145c08da0;
}
}   // namespace f4m_141610730

// @f4 0x141610740
namespace f4m_141610740 {
extern char DAT_143848c00;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141610740() const;
};

const void* BGSProcedureRangeExecState::FUN_141610740() const
{
    return &DAT_143848c00;
}
}   // namespace f4m_141610740

// @f4 0x141610750
namespace f4m_141610750 {
uint64_t FUN_1416129c0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_141612ae0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_141b41d70(uint64_t, uint64_t);
uint64_t FUN_141610030(uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1458d0770;

uint64_t FUN_141610750(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4, uint64_t arg5, uint8_t arg6, uint8_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    FUN_1416129c0((arg1 + 8), arg4, 1);
    FUN_141612ae0(arg1 + 0x18, arg5, 1);
    FUN_141b41d70(arg1 + 0x28, arg2);
    *reinterpret_cast<float*>(arg1 + 0x30) = arg3;
    *reinterpret_cast<uint8_t*>(arg1 + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(arg6));
    *reinterpret_cast<uint8_t*>(arg1 + 0x35) = static_cast<uint8_t>(static_cast<uint32_t>(arg7));
    const uint64_t value8 = DAT_1458d0770;
    if (value8 == 0) {
        return arg1;
    }
    if (static_cast<uint8_t>(static_cast<uint32_t>(arg7)) == 0) {
        return arg1;
    }
    FUN_141610030(value8, arg2, arg1);
    return arg1;
}
}   // namespace f4m_141610750

// @f4 0x1416107f0
namespace f4m_1416107f0 {
// src: PC_PDB_2019 0x1416107f0 (BSAnimation/AnimationClipDataSingleton.cpp)

class BSFixedString;
class ClipGeneratorDataHash;

class BSResourceNiBinaryStream
{
public:
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned int GetLine(char* apBuffer, unsigned int auiMaxBytes, int aiDelimiter);
};

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

struct ScatterTable_141619780;
bool ScatterTableContains_141619780(ScatterTable_141619780* apTable, const unsigned __int64& arKey);

struct LoadedGraphDataHash
{
    void* pUnused;
    ScatterTable_141619780* Table() const { return (ScatterTable_141619780*)&table; }
    char table[1];
};

void FUN_1416ebde0(BSResourceNiBinaryStream& arStream, BSFixedString& arString);   // SaveLoadBinaryHelpers::LoadString
void FUN_141610df0(unsigned int auiVersion, BSResourceNiBinaryStream& arStream, ClipGeneratorDataHash& arData);   // ReadClipGeneratorDataIntoHashBinary
void FUN_141611330(unsigned int auiVersion, BSResourceNiBinaryStream& arStream, ClipGeneratorDataHash& arData);   // ReadClipGeneratorDataIntoHashPlainText

namespace
{
bool ReadClipGeneratorDataIntoHash(BSResourceNiBinaryStream& arGeneratorDataFile, BSFixedString& arBehaviorName, ClipGeneratorDataHash& arClipGeneratorData, const LoadedGraphDataHash* apDataToCheck)
{
    bool bResult = false;
    if (arGeneratorDataFile)
    {
    char readData[1024];
    arGeneratorDataFile.GetLine(readData, 1024, '\n');
    BSStringUtilities::Rstrip(readData);
    unsigned int uiVersion = atoi(readData + 1);
    if (uiVersion >= 4)
        FUN_1416ebde0(arGeneratorDataFile, arBehaviorName);
        if (!apDataToCheck || !ScatterTableContains_141619780(apDataToCheck->Table(), (const unsigned __int64&)arBehaviorName))
        {
            if (uiVersion >= 3)
                FUN_141610df0(uiVersion, arGeneratorDataFile, arClipGeneratorData);
            else
                FUN_141611330(uiVersion, arGeneratorDataFile, arClipGeneratorData);
            bResult = true;
        }
    }
    return bResult;
}
}
}   // namespace f4m_1416107f0

// @f4 0x1416108d0
namespace f4m_1416108d0 {
// src: PDB 1.10.155 - only the vtable slots this function calls are modelled.
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream() {}
    virtual operator bool();
};

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimDataPlainText
extern "C" void FUN_141611fc0(unsigned int aVersion, BSResourceNiBinaryStream* arAnimDataFile, void* arBoundAnimationDataA);

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimDataBinary
extern "C" void FUN_141611860(unsigned int aVersion, BSResourceNiBinaryStream* arAnimDataFile, void* arBoundAnimationDataA);

// src: PDB 1.10.155 - BSTArray<AnimBoundDataTemp,BSScrapArrayAllocator>::ForEach<lambda>
extern "C" int FUN_141613930(void* arBoundAnimationDataA, void* pPredicate);

// src: PDB 1.10.155 - `anonymous namespace'::ReadBoundAnimationDataIntoArray
char FUN_1416108d0(BSResourceNiBinaryStream* arAnimDataFile, unsigned int aVersion, void* arBoundAnimationDataA)
{
    if (arAnimDataFile->operator bool()) {
        if (aVersion >= 3)
            FUN_141611860(aVersion, arAnimDataFile, arBoundAnimationDataA);
        else
            FUN_141611fc0(aVersion, arAnimDataFile, arBoundAnimationDataA);
        if (aVersion <= 3) {
            auto predicate = [](void*) {};
            FUN_141613930(arBoundAnimationDataA, &predicate);
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_1416108d0

// @f4 0x141610970
namespace f4m_141610970 {
// src: reasoned names for the stream's state and close operation
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual unsigned int DoOpen();
    virtual void DoClose();

    unsigned int fileSize;
    long flags;
};
}

// src: PC_PDB_2019 0x141b93840
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pointer;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> ResourceStreamPtr;

// src: reasoned names for binary stream members
class NiBinaryStream;
struct BinaryStreamOperations
{
    void (*destroy)(NiBinaryStream*);
    bool (*isValid)(const NiBinaryStream*);
};

class NiBinaryStream
{
public:
    const BinaryStreamOperations* operations;

    void* readFunction;
    void* writeFunction;
};

// src: PC_PDB_2019 0x141b93840
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    unsigned int GetLine(char* line, unsigned int capacity, int delimiter);

    ResourceStreamPtr resource;
    void* buffer;
    uint64_t position;
    uint64_t bufferPosition;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    const char* data;
};

// src: PC_PDB_2019 0x141616dd0
struct LoadedGraphData;

// src: reasoned names for the bucket chain and table storage
struct GraphEntry
{
    const char* key;
    const LoadedGraphData* value;
    GraphEntry* next;
};

extern GraphEntry DAT_14382b078;

struct GraphTableKernel
{
    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    GraphEntry* endOfChain;
    void* allocator;
    GraphEntry* entries;

    GraphTableKernel() : capacity(0), freeCount(0), freeIndex(0), endOfChain(&DAT_14382b078), entries(0)
    {
    }
};

struct GraphTable
{
    uint64_t allocatorState;
    GraphTableKernel kernel;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager*, unsigned int*);

static inline MemoryManager& GetGameHeap()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct LoadedGraphData
{
    GraphTable clips;

    ~LoadedGraphData();

    static void* operator new(size_t size)
    {
        return GetGameHeap().Allocate(size, 0, false);
    }

    static void operator delete(void* graph)
    {
        GetGameHeap().Deallocate(graph, false);
    }
};

// src: reasoned names for the captured graph data and timestamp
struct LoadedGraphDataHash
{
    const char* path;
    uint64_t timestamp;
    uint64_t loadState;
    GraphTable graphs;
};

class ReadClipGeneratorData
{
public:
    int operator()(const FILETIME& arFileID, const ResourceStreamPtr& arspStream) const;

    const FILETIME& cachedFileID;
    LoadedGraphDataHash& loadedGraphs;
};

void FUN_141b93840(BSResourceNiBinaryStream&, const ResourceStreamPtr&, bool, bool);
void FUN_141b93a00(BSResourceNiBinaryStream&);
void FUN_141b41ca0(BSFixedString&);
void FUN_141b41e60(BSFixedString&);
void FUN_1416ebde0(BSResourceNiBinaryStream&, BSFixedString&);
void FUN_141610df0(unsigned int, BSResourceNiBinaryStream&, LoadedGraphData&);
void FUN_141611330(unsigned int, BSResourceNiBinaryStream&, LoadedGraphData&);

// src: PC_PDB_2019 0x141614740
struct NoOpPreviousValueFunctor {};
bool FUN_141614740(GraphTableKernel*, GraphEntry*, unsigned int, const BSFixedString&,
                   const LoadedGraphData* const&, NoOpPreviousValueFunctor&);
void FUN_141619cb0(GraphTableKernel*);

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
void GenerateCRC(unsigned int& result, uint64_t value, unsigned int seed);
}

// src: PC_PDB_2019 0x141b13c20
namespace BSStringUtilities
{
char* Rstrip(char* text);
}

// src: PC_PDB_2019 0x141610970 (<lambda_725dab737ecdd42544bc25696dabb612>::operator(); closure type modeled as ReadClipGeneratorData)
int ReadClipGeneratorData::operator()(const FILETIME& arFileID, const ResourceStreamPtr& arspStream) const
{
    // Q14: Read the two halves of the incoming identifier before combining them.
    const unsigned long incomingLow = arFileID.dwLowDateTime;
    const unsigned long incomingHigh = arFileID.dwHighDateTime;
    const FILETIME& cached = cachedFileID;
    const unsigned long cachedHigh = cached.dwHighDateTime;
    const uint64_t fileID = (static_cast<uint64_t>(incomingHigh) << 32) | incomingLow;
    const uint64_t cachedID = (static_cast<uint64_t>(cachedHigh) << 32) | cached.dwLowDateTime;
    if (fileID != cachedID)
    {
        BSResourceNiBinaryStream stream;
        FUN_141b93840(stream, arspStream, true, true);
        BSFixedString generatorDataFile;
        FUN_141b41ca0(generatorDataFile);
        LoadedGraphData* graph = new LoadedGraphData;
        if (graph)
        {
            const LoadedGraphData* ploadGraphTemp = graph;
            GraphTable* table = &loadedGraphs.graphs;
            NiBinaryStream& input = stream;
            bool inserted = false;

            if (input.operations->isValid(&input))
            {
                char line[1024];
                stream.GetLine(line, sizeof(line), '\n');
                BSStringUtilities::Rstrip(line);
                const unsigned int version = static_cast<unsigned int>(atoi(line + 1));
                if (version >= 4)
                    FUN_1416ebde0(stream, generatorDataFile);

                unsigned int insertCRC;
                GraphEntry* found = 0;
                if (table)
                {
                    unsigned int hash;
                    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(generatorDataFile.data), 0);
                    GraphEntry* entries = table->kernel.entries;
                    if (entries)
                    {
                        GraphEntry* entry = &entries[(table->kernel.capacity - 1) & hash];
                        if (entry && entry->next)
                        {
                            do
                            {
                                if (entry->key == generatorDataFile.data)
                                {
                                    found = entry;
                                    break;
                                }
                                entry = entry->next;
                            } while (entry && entry != table->kernel.endOfChain);
                        }
                    }
                }

                if (!found)
                {
                    if (version >= 3)
                        FUN_141610df0(version, stream, *graph);
                    else
                        FUN_141611330(version, stream, *graph);

                    GraphTableKernel& kernel = loadedGraphs.graphs.kernel;
                    BSCRC32::GenerateCRC(insertCRC, reinterpret_cast<uint64_t>(generatorDataFile.data), 0);
                    const unsigned int hash = insertCRC;
                    NoOpPreviousValueFunctor previousValue;
                    while (!FUN_141614740(&kernel, kernel.entries, hash, generatorDataFile, ploadGraphTemp, previousValue))
                        FUN_141619cb0(&kernel);
                    inserted = true;
                }
            }

            if (!inserted)
            {
                graph->~LoadedGraphData();
                GetGameHeap().Deallocate(graph, false);
            }
        }
        FUN_141b41e60(generatorDataFile);
        FUN_141b93a00(stream);
    }

    BSResource::Stream* resource = arspStream.pointer;
    long flags;
    do
    {
        flags = resource->flags;
    } while (_InterlockedCompareExchange(&resource->flags, flags & ~0xE, flags) != flags);
    resource->DoClose();
    return 1;
}
}   // namespace f4m_141610970

// @f4 0x141610c70
namespace f4m_141610c70 {
// (anonymous namespace)::SetupInfoInHash (0x141610c70): builds a clip generator's data and files it under the
// generator's name, freeing any data filed there before.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

template <class T1, class T2>
struct BSTTuple;

// A name owned by clip generator data; released through the engine's BSFixedString destructor.
class OwnedName : public BSFixedString
{
public:
    ~OwnedName() { FUN_141b41e60(); }

    void FUN_141b41e60();   // BSFixedString::~BSFixedString()
};

class ClipGeneratorData
{
public:
    static ClipGeneratorData* Create(const BSFixedString& arBoundAnimationName, const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEventsMap,
                                     float afSpeedMult, float afStartCropTime, bool abMirrored, bool abDynamic);

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    OwnedName kBoundAnimationName;  // 00
};

// src: PC_PDB_2019 0x141610c70
void SetupInfoInHash(const BSFixedString& arGeneratorNameC, const BSFixedString& arBoundAnimationNameC,
                     const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEventsMapC, float aSpeedMultC, float aStartCropTimeC,
                     bool aMirrored, bool aDynamic, BSTHashMap<BSFixedString, const ClipGeneratorData*>& arClipGeneratorData)
{
    const BSFixedString* const& rpName = &arGeneratorNameC;
    const ClipGeneratorData* pclipGeneratorData = ClipGeneratorData::Create(arBoundAnimationNameC, arEventsMapC, aSpeedMultC, aStartCropTimeC, aMirrored, aDynamic);
    const ClipGeneratorData* pOld;
    if (arClipGeneratorData.GetValue(*rpName, pOld) && pOld)
        delete pOld;
    arClipGeneratorData.SetAt(*rpName, pclipGeneratorData);
}
}   // namespace f4m_141610c70
