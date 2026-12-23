// src/f4staging/f4blk_141610000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x1416100f0
namespace f4m_1416100f0 {
// src: PC_PDB_2019 (BoundAnimationData, 0x38 bytes; used here through pointers only)
class BoundAnimationData;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSReadWriteLock::LockForWrite, UnlockWrite)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x00
    unsigned int uiLock;           // 0x04
};

// Holds a write lock for the life of the object.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

struct ScatterTable1416134a0;
struct ScatterTableEntry1416134a0;

// The conditional remove of this map's table (PC_PDB_2019: BSTScatterTableKernel<...>::ConditionalRemoveAt with the
// AlwaysMatchExtractValueFunctor), under the name the symbol map binds; the functor's first member points at the
// place for the removed value.
bool ScatterTable_Remove_1416134a0(ScatterTable1416134a0* apTable, ScatterTableEntry1416134a0* apEntries, unsigned int auiHash, const BSFixedString* apKey, unsigned __int64** apFunctor);

// One slot of a scatter table; a free slot has no next entry.
template <class TKey, class TValue>
struct BSTScatterTableEntry
{
    TKey Key;                      // 0x00
    TValue Value;                  // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

// Hash of a key: the CRC of the string pool entry's address.
template <class TKey>
struct BSTScatterKeyHash
{
    unsigned int operator()(const TKey& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }
};

template <class TKey, class TValue>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<TKey, TValue> entry_type;

    // Hands the removed entry's value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(TValue* apValue) : pValue(apValue) {}

        TValue* pValue;          // 0x00
        void* pUnknown08;        // 0x08: the game keeps 16 bytes for the functor; this half is not written here
    };

    // The entry of a key, or null; chains end at the table's sentinel.
    __forceinline entry_type* find(const TKey& arKey) const
    {
        unsigned int uiHash = BSTScatterKeyHash<TKey>()(arKey);
        entry_type* pTable = pEntries;
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEnd);
            }
        }
        return pFound;
    }

    // Copies the value of a key into arValue; false when the key is absent.
    __forceinline bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        entry_type* pEntry = find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    // Removes the key and hands back its value; false when it is not there.
    bool GetAndRemove(const TKey& arKey, TValue& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        return ScatterTable_Remove_1416134a0(reinterpret_cast<ScatterTable1416134a0*>(&uiPad08), reinterpret_cast<ScatterTableEntry1416134a0*>(pEntries), uiHash, &arKey, reinterpret_cast<unsigned __int64**>(&kFunctor));
    }

    unsigned __int64 pad00;        // 0x00
    unsigned int uiPad08;          // 0x08
    unsigned int uiSize;           // 0x0c
    unsigned int uiFree;           // 0x10
    unsigned int uiGood;           // 0x14
    const entry_type* pEnd;        // 0x18
    unsigned __int64 pad20;        // 0x20
    entry_type* pEntries;          // 0x28
};

// src: PC_PDB_2019 (AnimationClipDataSingleton, 0xb0 bytes)
class AnimationClipDataSingleton
{
private:
    void RemoveAnimationOffsetData(const BSFixedString& arAnimationFilepathC, const BoundAnimationData* apBoundDataC);

public:
    char unknown_0000[0x18];                                              // the two event sinks and the singleton base
    char mClipGeneratorData[0x30];                                        // 0x18: BSTHashMap<BSFixedString, const LoadedGraphData*>
    BSTHashMap<BSFixedString, BoundAnimationData*> mAnimationOffsetData;  // 0x48
    char mSubgraphData[0x30];                                             // 0x78: BSTHashMap<SubgraphIdentifier, SubgraphClipData*>
    BSReadWriteLock ClipDataSingletonLock;                                // 0xa8
};

// Forgets the offset data registered for an animation file, but only when the registered data is this very object.
// src: PC_PDB_2019 0x1416100f0
void AnimationClipDataSingleton::RemoveAnimationOffsetData(const BSFixedString& arAnimationFilepathC, const BoundAnimationData* apBoundDataC)
{
    BSAutoWriteLock kLocker(ClipDataSingletonLock);
    // Q14: a single pass. The game's frame (the matched data in the last home slot, both parameter home slots left
    // to the saved registers) only comes out when the lookup sits inside a loop; the loop itself leaves no code.
    for (unsigned int uiPass = 0; uiPass < 1; ++uiPass)
    {
        BoundAnimationData* pmatchedBoundData = 0;
        if (mAnimationOffsetData.GetAt(arAnimationFilepathC, pmatchedBoundData) && pmatchedBoundData == apBoundDataC)
            mAnimationOffsetData.GetAndRemove(arAnimationFilepathC, pmatchedBoundData);
    }
}
}   // namespace f4m_1416100f0

// @f4 0x1416101f0
namespace f4m_1416101f0 {
class MemoryManager {
protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

public:
  static __forceinline MemoryManager *GetSingleton();
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
__forceinline MemoryManager *MemoryManager::GetSingleton() {
  if (DAT_1438cce00 != 2)
    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return (MemoryManager *)DAT_1438cc980;
}

class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &aRhs);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &aRhs);
  const char *pData;
};

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
  BSTTuple() {}
  BSTTuple(const T1 &a1, const T2 &a2) : first(a1), second(a2) {}
  BSTTuple &operator=(const BSTTuple &aRhs) {
    if (&aRhs != this) {
      first = aRhs.first;
      second = aRhs.second;
    }
    return *this;
  }
};

template <class K, class V> class BSTScrapHashMap {
public:
  struct Entry {
    BSTTuple<K, V> value;
    Entry *pNext;
  };
  class const_iterator {
  public:
    const_iterator(Entry *apEntry, Entry *apEnd) : pEntry(apEntry), pEnd(apEnd) {}
    const BSTTuple<K, V> *operator->() const { return &pEntry->value; }
    const BSTTuple<K, V> &operator*() const { return pEntry->value; }
    bool operator!=(const const_iterator &aRhs) const { return pEntry != aRhs.pEntry; }
    const_iterator &operator++() {
      do
        ++pEntry;
      while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    Entry *pEntry;
    Entry *pEnd;
  };
  static bool IsEmpty(const Entry *apCur, const Entry *apEnd) { return apCur < apEnd && apCur->pNext == 0; }
  unsigned int size() const { return uiCapacity - uiFree; }
  const_iterator begin() const {
    Entry *pBegin = 0;
    Entry *pLast = 0;
    if (pEntries) {
      pBegin = pEntries;
      pLast = pEntries + uiCapacity;
      while (IsEmpty(pBegin, pLast))
        ++pBegin;
    }
    return const_iterator(pBegin, pLast);
  }
  const_iterator end() const {
    Entry *pLast = pEntries ? pEntries + uiCapacity : 0;
    return const_iterator(pLast, pLast);
  }
  char pad00[0xc];
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  void *pSentinel;
  void *pScrapHeap;
  Entry *pEntries;
};

struct ClipEvent {
  BSFixedString Name;
  float Time;
  bool Flag;
  ClipEvent(const BSFixedString &arName, const BSTTuple<float, bool> &arInfo)
      : Name(arName), Time(arInfo.first), Flag(arInfo.second) {}
};

class ClipGeneratorData {
public:
  BSFixedString BoundAnimationName;
  float Speed;
  float CropStartTime;
  unsigned char EventCount;
  bool Mirrored;
  bool Dynamic;
  ClipEvent *GetEvents() { return reinterpret_cast<ClipEvent *>(this + 1); }
  static ClipGeneratorData *
  Create(const BSFixedString &arBoundAnimationName,
         const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > &arEvents, float aSpeed,
         float aCropStart, bool aMirrored, bool aDynamic);
};

// src: PC_PDB_2019 0x1416101f0
ClipGeneratorData *ClipGeneratorData::Create(
    const BSFixedString &arBoundAnimationName,
    const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > &arEvents, float aSpeed,
    float aCropStart, bool aMirrored, bool aDynamic) {
  unsigned int uiCount = arEvents.size();
  unsigned int uiSize = sizeof(ClipGeneratorData) + uiCount * sizeof(ClipEvent);
  void *pMem = MemoryManager::GetSingleton()->Allocate(uiSize, 0, false);
  ClipGeneratorData *pResult = 0;
  if (pMem) {
    ClipGeneratorData *pData = static_cast<ClipGeneratorData *>(pMem);
    new (&pData->BoundAnimationName) BSFixedString();
    pData->Speed = aSpeed;
    pData->CropStartTime = aCropStart;
    pData->BoundAnimationName = arBoundAnimationName;
    pData->EventCount = static_cast<unsigned char>(uiCount);
    pData->Mirrored = aMirrored;
    pData->Dynamic = aDynamic;
    ClipEvent *pEvent = pData->GetEvents();
    BSFixedString eventName;
    BSTTuple<float, bool> eventInfo(3.402823466e+38f, false);
    for (BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >::const_iterator iter =
             arEvents.begin(), iterEnd = arEvents.end();
         iter != iterEnd; ++iter, ++pEvent) {
      if (&*iter) {
        eventName = iter->first;
        eventInfo = iter->second;
      }
      new (pEvent) ClipEvent(eventName, eventInfo);
    }
    pResult = pData;
  }
  return pResult;
}
}   // namespace f4m_1416101f0
