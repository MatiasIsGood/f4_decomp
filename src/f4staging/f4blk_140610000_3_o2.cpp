// src/f4staging/f4blk_140610000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140613000
namespace f4m_140613000 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db430;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_1437162b0;        // TESResponse -> camera target alias

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetCameraTargetAlias(uint32_t aID);
};

// src: PC_PDB_2019 0x140613000
void TESResponse::SetCameraTargetAlias(uint32_t aID)
{
    DAT_1459db430.LockForWrite();
    if (aID == (uint32_t)-1)
        DAT_1437162b0.Remove(this);
    else
        DAT_1437162b0.SetAt(this, aID);
    DAT_1459db430.UnlockWrite();
}
}   // namespace f4m_140613000

// @f4 0x140613220
namespace f4m_140613220 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db438;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_1437162e0;        // TESResponse -> camera location alias

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetCameraLocationAlias(uint32_t aID);
};

// src: PC_PDB_2019 0x140613220
void TESResponse::SetCameraLocationAlias(uint32_t aID)
{
    DAT_1459db438.LockForWrite();
    if (aID == (uint32_t)-1)
        DAT_1437162e0.Remove(this);
    else
        DAT_1437162e0.SetAt(this, aID);
    DAT_1459db438.UnlockWrite();
}
}   // namespace f4m_140613220

// @f4 0x140613450
namespace f4m_140613450 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};



// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESResponse;

typedef BSTScatterTableTraits<const TESResponse*, bool, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESResponse*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESResponse*, bool,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock DAT_1459db428;                       // guards the TESResponse override maps
extern BSTScatterTable<OverrideTraits> DAT_143716280;        // TESResponse -> stop on scene end flag

// src: PC_PDB_2019
class TESResponse
{
public:
    void SetStopOnSceneEnd(bool abFlag);
};

// src: PC_PDB_2019 0x140613450
void TESResponse::SetStopOnSceneEnd(bool abFlag)
{
    DAT_1459db428.LockForWrite();
    if (!abFlag)
        DAT_143716280.Remove(this);
    else
        DAT_143716280.SetAt(this, abFlag);
    DAT_1459db428.UnlockWrite();
}
}   // namespace f4m_140613450

// @f4 0x1406135d0
namespace f4m_1406135d0 {
class TESForm_1406135d0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual const char* GetFormEditorID();   // 0x1d0
};

struct TopicInfo_1406135d0
{
    uint32_t FormID() const { return original ? original->formID : formID; }

    char pad00[0x14];
    uint32_t formID;                    // 0x14
    char pad18[0x30 - 0x18];
    TopicInfo_1406135d0* original;      // 0x30
};

struct TESFile_1406135d0
{
    char pad00[0x70];
    char filename[0x104];               // 0x70
};

struct FileArray_1406135d0
{
    TESFile_1406135d0** data;           // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
};

struct TESDataHandler_1406135d0
{
    TESFile_1406135d0* GetFile(uint32_t formID) const
    {
        uint32_t index = formID >> 24;
        if (index == 0xfe)
        {
            uint32_t lightIndex = (formID >> 12) & 0xfff;
            if (lightIndex < smallFiles.size)
                return smallFiles.data[lightIndex];
        }
        else if (index < files.size)
            return files.data[index];
        return 0;
    }

    char pad00[0xfc0];
    FileArray_1406135d0 files;          // 0xfc0
    FileArray_1406135d0 smallFiles;     // 0xfd8
};

extern TESDataHandler_1406135d0* DAT_1458cf080;
extern const char* DAT_1437161c0;
extern const char DAT_142cbcd68[];   // "Data\Sound\Voice"

void FUN_1406124f0(const void* owner, char* fileName, void* speaker, TopicInfo_1406135d0* info, bool full);
bool BuildVoiceFilePath(const void* owner, char* path, const char* root, const char* plugin, const char* voiceType, const char* fileName, const char* extension);

// Builds the voice file path of a topic info line for a voice type.
bool FUN_1406135d0(const void* owner, char* path, TESForm_1406135d0* voiceType, void* speaker, TopicInfo_1406135d0* info)
{
    char fileName[260];
    FUN_1406124f0(owner, fileName, speaker, info, false);
    if (voiceType)
    {
        uint32_t formID = info->FormID();
        TESDataHandler_1406135d0* dataHandler = DAT_1458cf080;
        TESFile_1406135d0* file = dataHandler->GetFile(formID);
        if (file)
        {
            const char* voiceName = voiceType->GetFormEditorID();
            if (voiceName)
            {
                const char* plugin = file->filename;
                if (plugin && BuildVoiceFilePath(owner, path, "Data\\Sound\\Voice", plugin, voiceName, fileName, DAT_1437161c0))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1406135d0

// @f4 0x1406136f0
namespace f4m_1406136f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void FUN_141b0f2e0(MemoryManager *, void *, bool);

template <class Pair> struct ScatterEntry {
  Pair value;
  ScatterEntry *next;
  void clear() {
    if (next) {
      value.destroy();
      next = 0;
    }
  }
};
template <class Pair> struct ScatterTable {
  unsigned state;
  unsigned capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  const void *sentinel;
  void *allocator;
  ScatterEntry<Pair> *entries;
  typedef ScatterEntry<Pair> Entry;
  void releaseStorage() {
    freeMemory(entries);
    entries = 0;
    capacity = 0;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
  void destroyEntries() {
    Entry *entry = entries;
    for (unsigned remaining = capacity; remaining--; ++entry)
      entry->clear();
  }
  static void freeMemory(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
  }
};
struct DialogueResponse;
struct TESForm;
struct TESIdleForm;
struct BGSSoundDescriptorForm;
void FUN_140617210(DialogueResponse *&, TESForm *&);
struct ResponseForm {
  DialogueResponse *key;
  TESForm *value;
  void destroy() { FUN_140617210(key, value); }
};
void FUN_140617240(DialogueResponse *&, bool &);
struct ResponseFlag {
  DialogueResponse *key;
  bool value;
  void destroy() { FUN_140617240(key, value); }
};
void FUN_140617230(DialogueResponse *&, TESIdleForm *&);
struct ResponseIdle {
  DialogueResponse *key;
  TESIdleForm *value;
  void destroy() { FUN_140617230(key, value); }
};
void FUN_140617220(DialogueResponse *&, BGSSoundDescriptorForm *&);
struct ResponseSound {
  DialogueResponse *key;
  BGSSoundDescriptorForm *value;
  void destroy() { FUN_140617220(key, value); }
};
void FUN_140617200(DialogueResponse *&, int &);
struct ResponseAlias {
  DialogueResponse *key;
  int value;
  void destroy() { FUN_140617200(key, value); }
};
extern ScatterTable<ResponseForm> DAT_143716250;
extern ScatterTable<ResponseFlag> DAT_143716280;
extern ScatterTable<ResponseIdle> DAT_143716310;
extern ScatterTable<ResponseIdle> DAT_143716340;
extern ScatterTable<ResponseSound> DAT_143716370;
extern ScatterTable<ResponseAlias> DAT_1437162b0;
extern ScatterTable<ResponseAlias> DAT_1437162e0;

void FUN_1406136f0() {
  if (DAT_143716250.entries) {
    DAT_143716250.destroyEntries();
    DAT_143716250.releaseStorage();
  } else {
    DAT_143716250.capacity = 0;
  }
  DAT_143716250.resetFreeSlots();
  if (DAT_143716280.entries) {
    DAT_143716280.destroyEntries();
    DAT_143716280.releaseStorage();
  } else {
    DAT_143716280.capacity = 0;
  }
  DAT_143716280.resetFreeSlots();
  if (DAT_143716310.entries) {
    DAT_143716310.destroyEntries();
    DAT_143716310.releaseStorage();
  } else {
    DAT_143716310.capacity = 0;
  }
  DAT_143716310.resetFreeSlots();
  if (DAT_143716340.entries) {
    DAT_143716340.destroyEntries();
    DAT_143716340.releaseStorage();
  } else {
    DAT_143716340.capacity = 0;
  }
  DAT_143716340.resetFreeSlots();
  if (DAT_143716370.entries) {
    DAT_143716370.destroyEntries();
    DAT_143716370.releaseStorage();
  } else {
    DAT_143716370.capacity = 0;
  }
  DAT_143716370.resetFreeSlots();
  if (DAT_1437162b0.entries) {
    DAT_1437162b0.destroyEntries();
    DAT_1437162b0.releaseStorage();
  } else {
    DAT_1437162b0.capacity = 0;
  }
  DAT_1437162b0.resetFreeSlots();
  if (DAT_1437162e0.entries) {
    DAT_1437162e0.destroyEntries();
    DAT_1437162e0.releaseStorage();
  } else {
    DAT_1437162e0.capacity = 0;
  }
  DAT_1437162e0.resetFreeSlots();
}
}   // namespace f4m_1406136f0

// @f4 0x140613ad0
namespace f4m_140613ad0 {
// src: reasoned name: its only caller passes "Data\Sound\Voice", a plugin name, a voice type folder and a
// file name; this joins them as root\plugin\voicetype\file.extension into a MAX_PATH buffer.
bool BuildVoiceFilePath(const void* owner, char* path, const char* root, const char* pluginName,
                        const char* voiceType, const char* fileName, const char* extension)
{
    (void)owner;
    path[0] = '\0';
    strcat_s(path, 260, root);
    strcat_s(path, 260, "\\");
    strcat_s(path, 260, pluginName);
    strcat_s(path, 260, "\\");
    strcat_s(path, 260, voiceType);
    strcat_s(path, 260, "\\");
    strcat_s(path, 260, fileName);
    strcat_s(path, 260, ".");
    strcat_s(path, 260, extension);
    return true;
}
}   // namespace f4m_140613ad0

// @f4 0x140613bb0
namespace f4m_140613bb0 {
extern const char DAT_142c4bb83[];
extern const char DAT_142cbcdb0[];  // "TopicInfo %08X \"%s\" in Quest %s (%08x) Topic %s (%08x)"
extern const char DAT_142cbcde8[];  // "TopicInfo %08X \"%s\" in UNKNOWN quest or topic"
extern unsigned char DAT_1436cb140[];  // TESForm RTTI descriptor
extern unsigned char DAT_1436d1440[];  // TESTopicInfo RTTI descriptor
extern unsigned char DAT_1438cc980[];  // MemoryManager instance buffer
extern unsigned int DAT_1438cce00;     // MemoryManager init fence

// __RTDynamicCast  // src: PDB 1.10.155
extern void* FUN_142936c62(void* object, int baseOffset, void* fromType, void* toType, int flags);
// TESTopicInfo::GetInfoDisplayText  // src: PDB 1.10.155
extern void FUN_140620dc0(void* topicInfo, void* outText, bool fullText);
// BSsprintf  // src: PDB 1.10.155
extern int FUN_1400431d0(char* buffer, unsigned __int64 size, const char* format, ...);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* buffer, unsigned int* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* buffer, void* memory, bool align);

struct TESForm {
    void* vtbl;
    unsigned char gap0[0x0c];
    unsigned int iFormID;  // 0x14
};

struct TESTopic {
    void* vtbl;
    unsigned char gap0[0x0c];
    unsigned int iFormID;       // 0x14
    unsigned char gap1[0x28];
    void* pOwnerQuest;          // 0x40
};

struct TESTopicInfo {
    void* vtbl;
    unsigned char gap0[0x0c];
    unsigned int iFormID;       // 0x14
    unsigned char gap1[8];
    void* pParentTopic;         // 0x20
};

struct BSString {
    char* pString;      // 0x00
    unsigned int uiLen; // 0x08
};

struct TESFormVtable {
    unsigned char gap[0x1d0];
    const char* (*getEditorID)(TESForm*);
};

inline const char* GetEditorID(TESForm* form)
{
    return ((TESFormVtable*)form->vtbl)->getEditorID(form);
}

// `anonymous namespace'::ResponseWarn  // src: PC_PDB_2019 0x140613bb0
void FUN_140613bb0(const char* apTypeText, TESForm* apOwner, unsigned int auiID)
{
    char formstring[272];

    TESTopicInfo* pInfo = (TESTopicInfo*)FUN_142936c62(apOwner, 0, DAT_1436cb140, DAT_1436d1440, 0);
    TESTopic* pParentTopic = (TESTopic*)pInfo->pParentTopic;
    TESForm* pOwnerQuest = (TESForm*)pParentTopic->pOwnerQuest;

    BSString infotext;
    infotext.pString = nullptr;
    infotext.uiLen = 0;
    FUN_140620dc0(pInfo, &infotext, true);

    const char* pString = DAT_142c4bb83;
    if (pOwnerQuest != nullptr)
    {
        unsigned int questFormID = pOwnerQuest->iFormID;
        unsigned int topicFormID = pParentTopic->iFormID;
        if (infotext.pString != nullptr)
            pString = infotext.pString;
        unsigned int iFormID = pInfo->iFormID;
        const char* topicEditorID = GetEditorID((TESForm*)pParentTopic);
        const char* questEditorID = GetEditorID(pOwnerQuest);
        FUN_1400431d0(formstring, 0x104, DAT_142cbcdb0, iFormID, pString, questEditorID,
                      questFormID, topicEditorID, topicFormID);
    }
    else
    {
        if (infotext.pString != nullptr)
            pString = infotext.pString;
        FUN_1400431d0(formstring, 0x104, DAT_142cbcde8, pInfo->iFormID, pString);
    }

    char* allocated = infotext.pString;
    if (allocated != nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, allocated, false);
    }
}
}   // namespace f4m_140613bb0

// @f4 0x140613d40
namespace f4m_140613d40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140613d40(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140613d40

// @f4 0x140613dc0
namespace f4m_140613dc0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140613dc0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140613dc0

// @f4 0x140613e50
namespace f4m_140613e50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140613e50(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140613e50

// @f4 0x140613ea0
namespace f4m_140613ea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140613ea0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140613ea0

// @f4 0x140613f20
namespace f4m_140613f20 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140613f20(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140613f20

// @f4 0x140613f40
namespace f4m_140613f40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140613f40(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140613f40

// @f4 0x140613f70
namespace f4m_140613f70 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140613f70: hash a 64-bit value with the supplied seed.
uint32_t FUN_140613f70(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140613f70

// @f4 0x140613f90
namespace f4m_140613f90 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140613f90(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140613f90

// @f4 0x140613fb0
namespace f4m_140613fb0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140613fb0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140613fb0
