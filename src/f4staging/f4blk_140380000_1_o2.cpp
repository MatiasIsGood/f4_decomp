// src/f4staging/f4blk_140380000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140381030
namespace f4m_140381030 {
// src: PC_PDB_2019 0x140381030
// Shared/TESForms/World/BGSLocation.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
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

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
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

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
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

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& kOther) : uiHandle(kOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& kOther) const { return uiHandle == kOther.uiHandle; }

    unsigned int uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <>
struct BSTScatterTableDefaultHashPolicy<ObjectRefHandle>
{
    unsigned int operator()(const ObjectRefHandle& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey.uiHandle, 0);
        return uiHash;
    }
};

class BGSLocation
{
public:
    static unsigned int GetPluginLocData(ObjectRefHandle ahRef);
};

// plugin location data, by reference handle
extern BSTHashMap<ObjectRefHandle, unsigned int, BSTDefaultScatterTable> DAT_1436e8c80;

unsigned int BGSLocation::GetPluginLocData(ObjectRefHandle ahRef)
{
    unsigned int uiData = 0;
    DAT_1436e8c80.GetValue(ahRef, uiData);
    return uiData;
}
}   // namespace f4m_140381030

// @f4 0x140381330
namespace f4m_140381330 {
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  unsigned size() const { return base.size; }
  T &operator[](unsigned i) { return static_cast<T *>(alloc.data)[i]; }
};
typedef BSTArray<BSTTuple<unsigned, unsigned> > LinkArray;
extern void FUN_14038b790(LinkArray *self, unsigned aiIndex,
                          unsigned aiHowMany);
extern void *FUN_140388be0(LinkArray *self, unsigned arg0);

template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
extern BSTHashMap<unsigned, LinkArray *> DAT_1436e8ce0;

class BGSKeyword : public TESForm {};
class BGSLocation : public TESForm {
public:
  static void RemoveLocationLink(const BGSLocation &arLoc1,
                                 const BGSLocation &arLoc2,
                                 const BGSKeyword &arKey);
};

namespace LocationLinked {
struct Event {
  const BGSLocation *pLoc1;
  const BGSLocation *pLoc2;
  const BGSKeyword *pKey;
  bool bAdded;
};
}
struct LocationLinkedSource;
extern LocationLinkedSource *FUN_1403826f0();
extern void FUN_14038a9f0(LocationLinkedSource *self,
                          const LocationLinked::Event &arEvent);

// src: PC_PDB_2019 0x140381330
void BGSLocation::RemoveLocationLink(const BGSLocation &arLoc1,
                                     const BGSLocation &arLoc2,
                                     const BGSKeyword &arKey) {
  typedef BSTHashMap<unsigned, LinkArray *>::Entry Entry;
  unsigned uiFirst, uiSecond;
  if (arLoc1.iFormID > arLoc2.iFormID) {
    uiFirst = arLoc1.iFormID;
    uiSecond = arLoc2.iFormID;
  } else {
    uiFirst = arLoc2.iFormID;
    uiSecond = arLoc1.iFormID;
  }
  unsigned uiKey = arKey.iFormID;
  unsigned hash;
  FUN_141b107a0(hash, uiKey, 0);
  Entry *found = 0;
  if (DAT_1436e8ce0.entries) {
    Entry *cursor =
        DAT_1436e8ce0.entries + ((DAT_1436e8ce0.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == uiKey) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != DAT_1436e8ce0.sentinel);
    }
  }
  bool hit = found != 0;
  LinkArray *pArray;
  if (hit)
    pArray = found->value;
  if (hit && pArray) {
    unsigned uiIndex = (unsigned)-1;
    for (unsigned i = 0; i < pArray->size() && uiIndex == (unsigned)-1; ++i) {
      if ((*pArray)[i].first == uiFirst && (*pArray)[i].second == uiSecond)
        uiIndex = i;
    }
    if (uiIndex != (unsigned)-1) {
      FUN_14038b790(pArray, uiIndex, 1);
      if (pArray->size() == 0) {
        unsigned uiEraseKey = arKey.iFormID;
        unsigned eraseHash;
        FUN_141b107a0(eraseHash, uiEraseKey, 0);
        if (DAT_1436e8ce0.entries) {
          Entry *entry = DAT_1436e8ce0.entries +
                         ((DAT_1436e8ce0.capacity - 1) & size_t(eraseHash));
          if (entry->next) {
            Entry *previous = 0;
            do {
              if (entry->key == uiEraseKey) {
                Entry *next = entry->next;
                if (next == DAT_1436e8ce0.sentinel) {
                  if (previous)
                    previous->next = DAT_1436e8ce0.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                  next->next = 0;
                }
                ++DAT_1436e8ce0.freeCount;
                break;
              }
              previous = entry;
              entry = entry->next;
            } while (entry != DAT_1436e8ce0.sentinel);
          }
        }
        FUN_140388be0(pArray, 1);
      }
      LocationLinked::Event kEvent = {&arLoc1, &arLoc2, &arKey, false};
      FUN_14038a9f0(FUN_1403826f0(), kEvent);
    }
  }
}
}   // namespace f4m_140381330

// @f4 0x140381530
namespace f4m_140381530 {
// TESForm  // src: PDB 1.10.155
struct TESForm {
    void* vftable;                  // +0x00
    void* pSourceFiles;             // +0x08
    uint32_t iFormFlags;            // +0x10
    uint32_t iFormID;               // +0x14
};

// BGSLocation  // src: PDB 1.10.155
struct BGSLocation : TESForm {
};

// BGSKeyword  // src: PDB 1.10.155
struct BGSKeyword : TESForm {
};

// BSTTuple<unsigned int, unsigned int>  // src: PDB 1.10.155
struct LocPair {
    uint32_t first;                 // +0x00
    uint32_t second;                // +0x04
};

// BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct LocationLinkArray {
    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

// BSTScatterTableEntry<unsigned int, LocationLinkArray *>  // src: PDB 1.10.155
struct LocLinkEntry {
    uint32_t Key;                   // +0x00
    uint32_t pad04;                 // +0x04
    LocationLinkArray* Value;       // +0x08
    LocLinkEntry* pNext;            // +0x10
};

extern unsigned DAT_1436e8cec;          // LocLinkMap.uiSize
extern LocLinkEntry* DAT_1436e8cf8;     // LocLinkMap.pTerminator
extern LocLinkEntry* DAT_1436e8d08;     // LocLinkMap.pTable

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b107a0(uint32_t* outCRC, uint32_t value, uint32_t initialCRC);

// The location link map is a scatter table keyed by keyword form id.  // src: PDB 1.10.155
struct Table_140381530 {
    static bool Find(uint32_t hash, uint32_t key, LocLinkEntry*& outEntry)
    {
        LocLinkEntry* result = 0;
        LocLinkEntry* entries = DAT_1436e8d08;
        if (entries) {
            LocLinkEntry* entry = &entries[hash & (DAT_1436e8cec - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != DAT_1436e8cf8);
            }
        }
        outEntry = result;
        return result != 0;
    }
};

// BGSLocation::AreLocationsLinked  // src: PDB 1.10.155
bool FUN_140381530(const BGSLocation* arLoc1, const BGSLocation* arLoc2, const BGSKeyword* arKey)
{
    uint32_t id1 = arLoc1->iFormID;
    uint32_t id2 = arLoc2->iFormID;
    uint32_t high_id;
    uint32_t low_id;
    if (id1 > id2) {
        high_id = id1;
        low_id = id2;
    } else {
        high_id = id2;
        low_id = id1;
    }
    uint32_t key_id = arKey->iFormID;
    uint32_t key_crc;
    FUN_141b107a0(&key_crc, key_id, 0);
    LocLinkEntry* entry = 0;
    bool has_entry = Table_140381530::Find(key_crc, key_id, entry);
    bool result = false;
    LocationLinkArray* Value;
    if ((has_entry & has_entry) != 0 && (Value = entry->Value) != 0) {
        uint32_t iSize = Value->base.size;
        int found = -1;
        uint32_t i = 0;
        if (iSize != 0) {
            uint64_t offset = 0;
            do {
                if (found != -1)
                    break;
                const LocPair* pair = reinterpret_cast<const LocPair*>(reinterpret_cast<const char*>(Value->allocator.data) + offset);
                if (pair->first == high_id && pair->second == low_id)
                    found = i;
                ++i;
                offset += 8;
            } while (i < iSize);
        }
        result = found != -1;
    }
    return result;
}
}   // namespace f4m_140381530

// @f4 0x1403818a0
namespace f4m_1403818a0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint32_t auiValue, uint32_t auiSeed);
}

class BGSKeyword
{
public:
    void* pVTable;
    uint64_t uiSourceFiles;
    uint32_t uiFlags;
    uint32_t uiFormID;
};

// BSTArray<BSTTuple<unsigned int, unsigned int>>: pairs of location form ids.
class LinkedLocationArray
{
public:
    void Clear()
    {
        if (kAllocator.data)
        {
            kAllocator.Deallocate();
            kBase.size = 0;
        }
    }

    bool FUN_140384380(LinkedLocationArray& arDestination) const;

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
};

// One slot of the keyword -> linked locations scatter table.
struct LinkedLocationEntry
{
    uint32_t uiKeywordID;
    LinkedLocationArray* pLocations;
    LinkedLocationEntry* pNext;
};

class LinkedLocationMap
{
public:
    bool GetAt(uint32_t auiKeywordID, LinkedLocationArray*& arpLocations) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKeywordID, 0);
        const LinkedLocationEntry* pFound = 0;
        if (pEntries)
        {
            const LinkedLocationEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKeywordID == auiKeywordID)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = (pFound != 0);
        if (bFound)
            arpLocations = pFound->pLocations;
        return bFound;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    const LinkedLocationEntry* pSentinel;
    uint64_t uiAllocatorPad;
    LinkedLocationEntry* pEntries;
};

extern LinkedLocationMap DAT_1436e8ce0;

class BGSLocation
{
public:
    static void GetLinkedLocations(const BGSKeyword& arKey, LinkedLocationArray& arOutArray);
};

// src: PC_PDB_2019 0x1403818a0
// Copies the location pairs linked by the keyword into the output array.
void BGSLocation::GetLinkedLocations(const BGSKeyword& arKey, LinkedLocationArray& arOutArray)
{
    arOutArray.Clear();
    LinkedLocationArray* pLocations;
    if (DAT_1436e8ce0.GetAt(arKey.uiFormID, pLocations) && pLocations)
        pLocations->FUN_140384380(arOutArray);
}
}   // namespace f4m_1403818a0

// @f4 0x140381960
namespace f4m_140381960 {
class BSReadWriteLock;
extern BSReadWriteLock DAT_1459d6538;
extern void FUN_141b10930(BSReadWriteLock *);
extern void FUN_141b10bf0(BSReadWriteLock *);

class BGSSaveGameBuffer {
public:
  void SaveVariableSizedValue(unsigned aiVariableValue);
  void SaveFormID(unsigned aiFormID, unsigned aiUnusuedMetaDataArg);
};

template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  unsigned size() const { return capacity - freeCount; }
  struct iterator {
    Slot<T> *cur;
    Slot<T> *end;
    iterator &operator++() {
      do {
        ++cur;
      } while (cur < end && !cur->next);
      return *this;
    }
    bool operator!=(const iterator &other) const { return cur != other.cur; }
  };
  iterator begin() const {
    iterator it;
    it.cur = 0;
    it.end = 0;
    if (entries) {
      it.cur = entries;
      it.end = entries + capacity;
      bool bDone = false;
      do {
        if (it.cur >= it.end)
          bDone = true;
        else if (it.cur->next)
          bDone = true;
        else
          ++it.cur;
      } while (!bDone);
    }
    return it;
  }
  Slot<T> *endSlot() const { return entries ? entries + capacity : 0; }
};

struct RefFlags {
  unsigned flags, referenceState;
};
struct FormPair {
  unsigned first, second;
};
struct PairArray {
  FormPair *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
};
struct SaveRefFlags {
  BGSSaveGameBuffer *&rBuffer;
};

extern Table<RefFlags> DAT_1436e8d48;
extern Table<PairArray *> DAT_1436e8ce8;
extern void FUN_1403850d0(Table<RefFlags> *, SaveRefFlags *);

class BGSLocation {
public:
  static void SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140381960
void BGSLocation::SaveGameStaticData(BGSSaveGameBuffer *apSaveGameBuffer) {
  FUN_141b10930(&DAT_1459d6538);
  apSaveGameBuffer->SaveVariableSizedValue(DAT_1436e8d48.size());
  SaveRefFlags functor = {apSaveGameBuffer};
  FUN_1403850d0(&DAT_1436e8d48, &functor);
  FUN_141b10bf0(&DAT_1459d6538);
  apSaveGameBuffer->SaveVariableSizedValue(DAT_1436e8ce8.size());
  for (Table<PairArray *>::iterator it = DAT_1436e8ce8.begin(); it.cur != DAT_1436e8ce8.endSlot(); ++it) {
    Slot<PairArray *> *pSlot = it.cur;
    if (pSlot) {
      PairArray *pArray = pSlot->value;
      if (pArray && pArray->size) {
        apSaveGameBuffer->SaveFormID(pSlot->key, 0);
        unsigned uiCount = pArray->size;
        apSaveGameBuffer->SaveVariableSizedValue(uiCount);
        for (unsigned i = 0; i < uiCount; ++i) {
          const FormPair &rPair = pArray->data[i];
          apSaveGameBuffer->SaveFormID(rPair.first, 0);
          apSaveGameBuffer->SaveFormID(rPair.second, 0);
        }
      }
    }
  }
}
}   // namespace f4m_140381960

// @f4 0x140381ef0
namespace f4m_140381ef0 {
void FUN_140381f00();

void FUN_140381ef0(void)
{
    FUN_140381f00();
    return;
}
}   // namespace f4m_140381ef0

// @f4 0x140381f00
namespace f4m_140381f00 {
class BGSLocation {
public:
    static void KillSDM();
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    void Deallocate(void* block, bool aligned);

protected:
    static void UpdateInitState(char* storage, uint32_t* initState);
};

struct SpecialRefMetaData {
    uint32_t flags;
    uint32_t seenTime;
};

void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_14038a6d0(uint32_t& formID, SpecialRefMetaData& metadata);

class LocationLinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Delete() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
        MemoryManager::Instance().Deallocate(this, false);
    }
};

template <class Value>
struct LocationMap {
    struct Entry {
        uint32_t formID;
        Value value;
        Entry* next;
    };

    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint8_t unknown18[8];
    Entry* entries;
};

extern LocationMap<SpecialRefMetaData> DAT_1436e8d48;
extern LocationMap<LocationLinkArray*> DAT_1436e8ce8;
extern BSReadWriteLock DAT_1459d6538;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextChange {
public:
    explicit MemoryContextChange(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() const { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x140381f00
void BGSLocation::KillSDM() {
    const MemoryContextChange context(0x68);
    DAT_1459d6538.LockForWrite();
    LocationMap<SpecialRefMetaData>::Entry* metadata = DAT_1436e8d48.entries;
    if (metadata) {
        for (uint32_t remaining = DAT_1436e8d48.capacity; remaining; ++metadata) {
            --remaining;
            if (metadata->next) {
                FUN_14038a6d0(metadata->formID, metadata->value);
                metadata->next = nullptr;
            }
        }
    } else {
        DAT_1436e8d48.capacity = 0;
    }
    DAT_1436e8d48.freeCount = DAT_1436e8d48.capacity;
    DAT_1436e8d48.lastFree = DAT_1436e8d48.capacity;
    DAT_1459d6538.UnlockWrite();

    LocationMap<LocationLinkArray*>::Entry* links = DAT_1436e8ce8.entries;
    if (links) {
        for (uint32_t remaining = DAT_1436e8ce8.capacity; remaining; ++links) {
            --remaining;
            if (links->next) {
                if (links->value) {
                    links->value->Delete();
                }
                links->next = nullptr;
            }
        }
    } else {
        DAT_1436e8ce8.capacity = 0;
    }
    DAT_1436e8ce8.freeCount = DAT_1436e8ce8.capacity;
    DAT_1436e8ce8.lastFree = DAT_1436e8ce8.capacity;
    context.Restore();
}
}   // namespace f4m_140381f00
