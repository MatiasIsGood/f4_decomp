// src/f4staging/f4blk_140810000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x140812280
namespace f4m_140812280 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned int auiLength, unsigned int auiSize, unsigned int auiVersion);
    void SaveData(const unsigned int* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned int uiValue = *apValues;
            unsigned int uiEnd = iBufferPosition + 4;
            if (uiEnd > iBufferSize)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned int*>(pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 4, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);

    unsigned char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSynchronizedAnimationInstance {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

class BGSSynchronizedAnimationManager {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned long long uiUnknown00; // meaning unknown
    unsigned long long uiUnknown08; // meaning unknown
    unsigned long long uiUnknown10; // meaning unknown
    BSTSmartPointer<BGSSynchronizedAnimationInstance>* pData; // CurrentSynchAnimA data
    unsigned int uiCapacity; // CurrentSynchAnimA capacity
    unsigned int uiUnknown24; // meaning unknown
    unsigned int uiSize; // CurrentSynchAnimA size
    unsigned int uiUnknown2C; // meaning unknown
    mutable BSReadWriteLock SynchAnimALock;

    typedef BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance> > iterator;
    iterator begin() const { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }
};

// src: PC_PDB_2019 0x140812280
void BGSSynchronizedAnimationManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(SynchAnimALock);
    unsigned int uisceneSize = uiSize;
    apSaveGameBuffer->SaveData(&uisceneSize, 1, 0);

    iterator kCur = begin();
    iterator kEnd = end();
    for (; kCur != kEnd; ++kCur)
        (*kCur).pPtr->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140812280

// @f4 0x140812460
namespace f4m_140812460 {
template<class A, class B> struct BSTTuple;
template<unsigned Alignment> struct BSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pScrapHeap;
};
template<class T, class Allocator, unsigned Count>
class BSTObjectArena : public Allocator {
public:
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    bool operator==(const SubgraphIdentifier& rhs) const { return ulIdentifier == rhs.ulIdentifier; }
};
class BGSSynchronizedAnimationManager {
public:
    struct SceneEventData;
    typedef BSTObjectArena<BSTTuple<BSFixedString, SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneEvents;

    unsigned AddSyncAnimData(const SubgraphIdentifier& arGraphIdentifier, const SceneEvents& arEventToSceneDataM,
                             unsigned aSceneDataCRC);
private:
    void* eventSinksAndSingleton[3];
    unsigned char CurrentSynchAnimA[24];
    BSReadWriteLock SynchAnimALock;
    int AtomicSyncLock;
    BSSpinLock InternalsLock;
};
typedef BGSSynchronizedAnimationManager::SceneEvents SceneEvents;

class SyncData {
public:
    void* EventToSceneDataM[7];
    void* EventToSceneDataLookup[6];
    unsigned EventToSceneCRC;
    explicit SyncData(const SceneEvents& events);
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};

struct EventWords {
    unsigned*& pdata;
    int& count;
};
namespace BSContainer { enum ForEachResult : int; }
// The arena visitor receives references to the word buffer and its cursor.
extern BSContainer::ForEachResult FUN_140815380(const SceneEvents* self, const EventWords& aFunctor);

namespace BSCRC32 {
void GenerateCRC(unsigned& aiCRC, const void* __restrict apData, unsigned aiByteCount, unsigned aInitialValue);
void GenerateCRC(unsigned& aiCRC, unsigned auiData, unsigned aInitialValue);
void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
// Each table call passes the kernel and its entries directly. The two key types use different specializations.
extern bool FUN_14081a6d0(void *self, struct SubgraphIdentifier const & aKey);
extern bool FUN_140815c50(void* self, void* apTable, unsigned auiHashValue,
                         unsigned int const & aKey, SyncData* const& aValue, void* arPreviousValueHandler);
extern void FUN_14081aac0(void *self);
extern bool FUN_140815dc0(void* self, void* apTable, unsigned auiHashValue,
                         struct SubgraphIdentifier const & aKey, SyncData* const& aValue, void* arPreviousValueHandler);
extern void FUN_14081abd0(void *self);

template<class Key>
struct SyncTable {
    struct Entry {
        Key key;
        SyncData* value;
        Entry* next;
    };
    struct NoOpPreviousValueFunctor {};
    unsigned policy, capacity, freeCount, good;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    static unsigned hash(unsigned key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }
    static unsigned hash(const SubgraphIdentifier& key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
    __forceinline Entry* Find(const Key& key) const {
        unsigned code = hash(key);
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[(capacity - 1) & code];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline void SetAt(const unsigned& key, SyncData* const& value) {
        NoOpPreviousValueFunctor handler;
        unsigned code = hash(key);
        while (!FUN_140815c50(this, entries, code, key, value, &handler))
            FUN_14081aac0(this);
    }
    __forceinline void SetAt(const SubgraphIdentifier& key, SyncData* const& value) {
        NoOpPreviousValueFunctor handler;
        unsigned code = hash(key);
        while (!FUN_140815dc0(this, entries, code, key, value, &handler))
            FUN_14081abd0(this);
    }
};
extern SyncTable<SubgraphIdentifier> DAT_14374bb78;
extern SyncTable<unsigned> DAT_14374bba8;

static inline SyncTable<SubgraphIdentifier>* GetSyncDataTable() { return &DAT_14374bb78; }

// src: PC_PDB_2019 0x140812460
unsigned BGSSynchronizedAnimationManager::AddSyncAnimData(const SubgraphIdentifier& arGraphIdentifier,
    const SceneEvents& arEventToSceneDataM, unsigned aSceneDataCRC)
{
    BSAutoLock<BSSpinLock> lock(InternalsLock);
    if (!aSceneDataCRC) {
        const int words = arEventToSceneDataM.Size << 1;
        MemoryManager::AutoScrapBuffer buffer(words * sizeof(unsigned), 8);
        unsigned* pdata = static_cast<unsigned*>(buffer.pPtr);
        int count = 0;
        EventWords visitor = { pdata, count };
        FUN_140815380(&arEventToSceneDataM, visitor);
        BSCRC32::GenerateCRC(aSceneDataCRC, pdata, words * 4, 0);
    }

    SyncData* existing = 0;
    SyncData* psyncData = existing;
    if (auto entry = DAT_14374bba8.Find(aSceneDataCRC))
        psyncData = existing = entry->value;

    if (FUN_14081a6d0(&DAT_14374bb78, arGraphIdentifier)) {
        // An existing graph triggers a second lookup whose result is discarded.
        DAT_14374bb78.Find(arGraphIdentifier);
    }

    if (!existing) {
        psyncData = new SyncData(arEventToSceneDataM);
        psyncData->EventToSceneCRC = aSceneDataCRC;
        DAT_14374bba8.SetAt(aSceneDataCRC, psyncData);
    }

    SyncTable<SubgraphIdentifier>* table = GetSyncDataTable();
    if (table)
        table->SetAt(arGraphIdentifier, psyncData);
    return aSceneDataCRC;
}
}   // namespace f4m_140812460

// @f4 0x140812a50
namespace f4m_140812a50 {
extern uint32_t DAT_1438cce04; // the invalid pointer handle value

extern const __m128 DAT_145c08db0; // identity rotation, first row
extern const __m128 DAT_145c08dc0; // identity rotation, second row
extern const __m128 DAT_145c08dd0; // identity rotation, third row
extern const __m128 DAT_145c08de0; // zero translation with unit scale

struct NiMatrix3
{
    __m128 entry[3];

    NiMatrix3()
    {
        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), _mm_load_ps(reinterpret_cast<const float*>(&DAT_145c08db0)));
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), _mm_load_ps(reinterpret_cast<const float*>(&DAT_145c08dc0)));
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), _mm_load_ps(reinterpret_cast<const float*>(&DAT_145c08dd0)));
    }
};

struct NiTransform
{
    NiMatrix3 m_Rotate; // 00
    union
    {
        struct
        {
            NiPoint3 m_Translate; // 30
            float m_fScale;       // 3c
        };
        __m128 m_TranslateScale;
    };

    NiTransform()
    {
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_TranslateScale), _mm_load_ps(reinterpret_cast<const float*>(&DAT_145c08de0)));
    }
};

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

struct BSUntypedPointerHandle
{
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}

    uint32_t uiHandle;
};

extern BSFixedString DAT_1458d4170; // shared empty string
extern uint32_t DAT_1458d4178;      // initialization guard of the shared empty string
void FUN_142b57d10();               // releases the shared empty string at exit
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* apArray);              // BSTArrayBase::BSTArrayBase

inline const BSFixedString& EmptyString()
{
    const uint32_t initialized = 1;
    if (!(DAT_1458d4178 & initialized))
    {
        DAT_1458d4178 |= initialized;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

class BSTransformDeltaEvent;
template <class Event>
class BSTEventSource;

// A heap-allocated array: the allocator's block followed by the element count.
template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

class CharacterData
{
public:
    CharacterData();

    NiTransform InitialMarkMS;                    // 000
    NiTransform CurrentOffsetMS;                  // 040
    NiTransform CurrentTransWS;                   // 080
    NiTransform UpdateDelta;                      // 0c0
    BSFixedString sEventName;                     // 100
    BSUntypedPointerHandle hRefr;                 // 108
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*> DeltaTransformSourceA; // 110
    BSFixedString AnimationName;                  // 128
    float LastFrameZTranslation;                  // 130
    float LastFrameZDelta;                        // 134
    uint32_t uiStoredCollisionGroup;              // 138
    uint32_t CharacterStateType;                  // 13c
    bool bMarkComputed;                           // 140
    bool bLead;                                   // 141
    bool bAddedToScene;                           // 142
    bool bRemovedEarly;                           // 143
    bool bFlaggedForEarlyRemoval;                 // 144
    bool bForcedTo3rdPerson;                      // 145
};

// src: PC_PDB_2019 0x140812a50
CharacterData::CharacterData()
    : sEventName(EmptyString()),
      AnimationName(EmptyString()),
      LastFrameZTranslation(0.0f),
      LastFrameZDelta(0.0f),
      uiStoredCollisionGroup(0),
      CharacterStateType(0),
      bMarkComputed(false),
      bLead(false),
      bAddedToScene(false),
      bRemovedEarly(false),
      bFlaggedForEarlyRemoval(false),
      bForcedTo3rdPerson(false)
{
}
}   // namespace f4m_140812a50
