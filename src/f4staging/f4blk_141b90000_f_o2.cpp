// src/f4staging/f4blk_141b90000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b9f0b0
namespace f4m_141b9f0b0 {
// An interned engine string; only its destruction is needed here.
// src: RTTI (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();

    void* data; // +0x00
};

// One entry of the string-keyed map: a hash word, the key and the value.
// src: reasoned name
struct MapEntry {
    uint64_t hash;     // +0x00
    BSFixedString key; // +0x08
    void* value;       // +0x10
};

// The map's counters and its entry array.  src: reasoned name
struct StringMap {
    uint32_t field00; // +0x00
    uint32_t count;   // +0x04
    uint32_t field08; // +0x08
    uint32_t field0c; // +0x0c
    uint8_t pad10[0x10];
    MapEntry* data;   // +0x20
};

// The object carrying the map.  src: reasoned name
struct MapHolder {
    uint8_t pad00[8];
    StringMap map; // +0x08
};

// Releases an entry's value and its key.  src: reasoned name
extern "C" void FUN_1401ed3e0(void* entry, void* key);

// Copies the source map's entries into the holder.  src: reasoned name
extern "C" void FUN_141b9f380(StringMap* source, MapHolder** target);

// Empties the target map and then refills it from the source map.
// src: reasoned name
void AssignMap(MapHolder* source, MapHolder* target)
{
    if (source == target)
        return;

    if (target->map.data != NULL) {
        MapEntry* entry = target->map.data;
        uint32_t remaining = target->map.count;
        while (remaining != 0) {
            --remaining;
            if (entry->value != NULL) {
                FUN_1401ed3e0(entry, &entry->key);
                entry->value = NULL;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
    } else {
        target->map.count = 0;
    }

    target->map.field08 = target->map.count;
    target->map.field0c = target->map.count;

    MapHolder* holder = target;
    FUN_141b9f380(&source->map, &holder);
}
}   // namespace f4m_141b9f0b0

// @f4 0x141b9f380
namespace f4m_141b9f380 {
extern "C" {
    void FUN_141b107a0(void* outHash, uint32_t key, int seed);
    bool FUN_140cf6000(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void FUN_140cfb730(void* tbl);
}

struct Val_141b9f380 {
    uint8_t data[8];
};

struct Entry_141b9f380 {
    uint32_t key;
    uint8_t pad_kv[4];
    Val_141b9f380 val;
    Entry_141b9f380* next;
};

struct Table_141b9f380 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_141b9f380* entries;

    void InsertOrGrow(const uint32_t& k, const Val_141b9f380& v)
    {
        uint32_t h;
        bool created;
        FUN_141b107a0(&h, k, 0);
        uint32_t hh = h;
        if (!FUN_140cf6000(this, entries, hh, &k, &v, &created)) {
            do {
                FUN_140cfb730(this);
            } while (!FUN_140cf6000(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_141b9f380 {
    uint64_t pad0;
    Table_141b9f380 tbl;
};

struct DstWrap_141b9f380 {
    Outer_141b9f380* inner;
};

struct SrcTable_141b9f380 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_141b9f380* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x141b9f380
    void ForEachImpl_141b9f380(DstWrap_141b9f380* dst);
};

void SrcTable_141b9f380::ForEachImpl_141b9f380(DstWrap_141b9f380* dst)
{
    Entry_141b9f380* cur = NULL;
    Entry_141b9f380* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_141b9f380* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_141b9f380

// @f4 0x141b9f4a0
namespace f4m_141b9f4a0 {
struct Entry_141b9f4a0
{
    uint32_t code;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* next;
};

struct Container_141b9f4a0
{
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry_141b9f4a0* entries;
};

struct ValueMap_141b9f4a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* values;
};

struct Record_141b9f4a0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t limit;
    uint8_t flag;
    uint8_t unk11;
    uint16_t unk12;
};

struct Context_141b9f4a0
{
    uint64_t unk00;
    uint64_t unk08;
    ValueMap_141b9f4a0* valueMap;
    Record_141b9f4a0* records;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t count;
    uint64_t unk30;
    uint32_t sentinel;
    uint32_t unk3c;
};

void FUN_141b9d370(Context_141b9f4a0* context, uint32_t category, uint32_t slot, uint32_t flags);

// src: PC_PDB_2019 0x141b9f4a0
void FUN_141b9f4a0(Container_141b9f4a0* container, Context_141b9f4a0** contextPtr)
{
    Entry_141b9f4a0* entry = 0;
    Entry_141b9f4a0* firstEnd = 0;
    if (container->entries != 0)
    {
        entry = container->entries;
        firstEnd = entry + container->count;
        bool keepGoing = true;
        while (keepGoing)
        {
            if (entry >= firstEnd) break;
            if (entry->next != 0) break;
            ++entry;
        }
    }

    Entry_141b9f4a0* end = 0;
    if (container->entries != 0)
        end = container->entries + container->count;
    else
        end = 0;

    if (entry == end)
        return;

    while (entry != end)
    {
        uint32_t code = entry->code;
        uint32_t category = (code >> 16) & 0xFF;
        uint32_t slot = (code >> 8) & 0xFF;
        Context_141b9f4a0* context = *contextPtr;
        uint32_t index = category == context->sentinel ? 0 : category;
        uint32_t mapped = index;
        if (index >= context->count)
            goto issue;
        if (context->valueMap != 0)
        {
            mapped = context->valueMap->values[index];
            if (slot != 0xFF)
            {
                if (context->records[mapped].limit <= slot)
                    goto issue;
                mapped += slot + 1;
            }
        }
        else if (slot != 0xFF)
        {
            goto issue;
        }
        if (mapped == 0xFFFFFFFF)
            goto issue;
        if (context->records[mapped].flag == 0)
            goto advance;
    issue:
        FUN_141b9d370(context, category, slot, 0);
    advance:
        do
        {
            ++entry;
        } while (entry < firstEnd && entry->next == 0);
    }
}
}   // namespace f4m_141b9f4a0

// @f4 0x141b9f5d0
namespace f4m_141b9f5d0 {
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

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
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


class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pString == arRHS.pString; }
    const char* pString;
};
// A static BSFixedString (unnamed in the symbol map).
extern BSFixedString DAT_145c08f00;

// The lambda passed to ForEach (captures the result by reference): stop at the first matching name.
struct FindDisabledSegmentFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, const BSFixedString& arName) const
    {
        if (arName == DAT_145c08f00)
            rbResult = false;
        return rbResult ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& rbResult;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedString, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<FindDisabledSegmentFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x141b9f5d0
void FUN_141b9f5d0(const TargetTable* apTable, const FindDisabledSegmentFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_141b9f5d0

// @f4 0x141b9f660
namespace f4m_141b9f660 {
struct GeometrySegment {
  unsigned uiFirstIndex, uiTriangles, uiParent, uiChildren;
  unsigned char ucDisableCount;
};

struct SegmentMap {
  void *pMetadata[3];
  unsigned *pIndices;
};

struct BSGeometrySegmentData {
  void *vtable;
  unsigned uiRefCount;
  SegmentMap *pMap;
  GeometrySegment *pSegments;
  void *pMaterials;
  unsigned uiCapacity, uiSegmentCount, uiTotalCount, uiMaterialCount, uiDefaultSegment;
  bool bDirty;

  __forceinline unsigned GetFlatIndex(unsigned auiSegment, unsigned auiSubSegment) const {
    auiSegment = auiSegment == uiDefaultSegment ? 0u : auiSegment;
    unsigned uiIndex = ~0u;
    if (auiSegment < uiSegmentCount) {
      if (pMap) {
        unsigned uiFirst = pMap->pIndices[auiSegment];
        if (auiSubSegment == 0xff)
          uiIndex = uiFirst;
        else if (pSegments[uiFirst].uiChildren > auiSubSegment)
          uiIndex = (1 + auiSubSegment) + uiFirst;
      } else if (auiSubSegment == 0xff)
        uiIndex = auiSegment;
    }
    return uiIndex;
  }
  __forceinline bool IsSegmentEnabled(unsigned auiSegment, unsigned auiSubSegment) const {
    unsigned uiIndex = GetFlatIndex(auiSegment, auiSubSegment);
    return uiIndex != ~0u && !pSegments[uiIndex].ucDisableCount;
  }
  void DisableSegment(unsigned auiSegment, unsigned auiSubSegment, bool abForce);
  // the compiler inlines one level of DisableSegment; its inner call stays out of line
  __forceinline void DisableSegmentInline(unsigned auiSegment, unsigned auiSubSegment) {
    unsigned uiIndex = GetFlatIndex(auiSegment, auiSubSegment);
    if (uiIndex != ~0u && ++pSegments[uiIndex].ucDisableCount) {
      bDirty = true;
      if (auiSubSegment != 0xff && IsSegmentEnabled(auiSegment, 0xff))
        DisableSegment(auiSegment, 0xff, false);
    }
  }
};

struct SegmentNameEntry {
  unsigned uiKey;
  BSFixedString value;
  SegmentNameEntry *pNext;
};

struct SegmentNameTable {
  unsigned uiPad;
  unsigned uiCapacity;
  char pad8[0x18];
  SegmentNameEntry *pTable;
};

struct SegmentNameIterator {
  SegmentNameEntry *pCurrent;
  SegmentNameEntry *pEnd;
  SegmentNameIterator() : pCurrent(0), pEnd(0) {}
  void Begin(SegmentNameEntry *apCurrent, SegmentNameEntry *apEnd) {
    pCurrent = apCurrent;
    pEnd = apEnd;
    while (!AtOccupiedOrEnd(pCurrent, pEnd))
      ++pCurrent;
  }
  static bool AtOccupiedOrEnd(const SegmentNameEntry *apEntry, const SegmentNameEntry *apEnd) {
    return apEntry >= apEnd || apEntry->pNext;
  }
  void operator++() {
    do
      ++pCurrent;
    while (pCurrent < pEnd && !pCurrent->pNext);
  }
};

// captures of the lambda, in order
struct DisableSegmentsLambda {
  BSGeometrySegmentData *pThis;
  __forceinline void operator()(unsigned auiKey, const BSFixedString &arName) const {
    unsigned uiSegment = (auiKey >> 16) & 0xff;
    unsigned uiSubSegment = (auiKey >> 8) & 0xff;
    if (pThis->IsSegmentEnabled(uiSegment, uiSubSegment))
      pThis->DisableSegmentInline(uiSegment, uiSubSegment);
  }
};

// src: PC_PDB_2019 0x141b9f660
// BSTScatterTableBase<...unsigned int, BSFixedString...>::ForEachImpl<lambda>
void FUN_141b9f660(const SegmentNameTable *self, const DisableSegmentsLambda &aFunctor) {
  SegmentNameIterator it;
  if (self->pTable)
    it.Begin(self->pTable, self->pTable + self->uiCapacity);
  SegmentNameEntry *pLast = self->pTable ? self->pTable + self->uiCapacity : 0;
  for (; it.pCurrent != pLast; ++it)
    aFunctor(it.pCurrent->uiKey, it.pCurrent->value);
}
}   // namespace f4m_141b9f660

// @f4 0x141b9f850
namespace f4m_141b9f850 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t source, uint64_t count);
    uint64_t total;
};

void FUN_141b9f850(Object* object, uint64_t source, uint32_t count)
{
    object->total += object->unknown028(source, (uint64_t)count * 2);
}
}   // namespace f4m_141b9f850

// @f4 0x141b9f870
namespace f4m_141b9f870 {
// Stream helper: writes a run of 16-bit characters and advances the position.
struct CharStream
{
    virtual ~CharStream();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Vf4();
    virtual void Vf5();
    virtual unsigned long long WriteBytes(const void* data, unsigned long long byteCount);
    unsigned long long position;
};
void FUN_141b9f870(CharStream* stream, const unsigned short* chars, unsigned int count)
{
    unsigned long long written = stream->WriteBytes(chars, count * 2u);
    stream->position += written;
}
}   // namespace f4m_141b9f870

// @f4 0x141b9f890
namespace f4m_141b9f890 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<char>(NiStream& stream, char* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace f4m_141b9f890

// @f4 0x141b9f8c0
namespace f4m_141b9f8c0 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void FUN_141b9f8c0(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 2);
    subObject->total += result;
}
}   // namespace f4m_141b9f8c0

// @f4 0x141b9f8f0
namespace f4m_141b9f8f0 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<uint32_t>(NiStream& stream, uint32_t* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace f4m_141b9f8f0

// @f4 0x141b9f920
namespace f4m_141b9f920 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141b9f920(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::FUN_141b9f920(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace f4m_141b9f920

// @f4 0x141b9f950
namespace f4m_141b9f950 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<char>(NiStream& stream, char* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace f4m_141b9f950

// @f4 0x141b9f980
namespace f4m_141b9f980 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void FUN_141b9f980(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace f4m_141b9f980

// @f4 0x141b9f9b0
namespace f4m_141b9f9b0 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint32_t>(NiStream& stream, uint32_t* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace f4m_141b9f9b0

// @f4 0x141b9fc70
namespace f4m_141b9fc70 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_141b9fcd0(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_141b9fc70(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_141b9fcd0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141b9fc70

// @f4 0x141b9fcd0
namespace f4m_141b9fcd0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_1401ec390(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_141b9fcd0 {
    uint8_t unk00[8];
    uint8_t unk08[0x10];
    void* unk18;
    void* unk20;
    uint8_t unk28[8];
    uint8_t unk30[0x28];
    uint8_t unk58[0x10];
};

extern "C" void FUN_141b9fcd0(Cls_141b9fcd0* self)
{
    void* p18 = self->unk18;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p18, false);

    void* p20 = self->unk20;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p20, false);

    FUN_141b41e60(&self->unk58);
    FUN_1401ec390(&self->unk30);
    FUN_141b41e60(&self->unk08);
}
}   // namespace f4m_141b9fcd0

// @f4 0x141b9fd90
namespace f4m_141b9fd90 {
// Stand-in for BSFixedString; its copy constructor is FUN_141b41ed0.
class BSFixedString_FUN_141b41ed0
{
public:
    BSFixedString_FUN_141b41ed0(const BSFixedString_FUN_141b41ed0& other) throw();

    const char* data;
};

struct Entry_141b9fd90
{
    Entry_141b9fd90(const Entry_141b9fd90& other) throw();

    uint32_t id;                            // 0x00
    BSFixedString_FUN_141b41ed0 name;       // 0x08
    uint64_t value;                         // 0x10
};

Entry_141b9fd90::Entry_141b9fd90(const Entry_141b9fd90& other) throw() : id(other.id), name(other.name), value(other.value)
{
}
}   // namespace f4m_141b9fd90

// @f4 0x141b9fdd0
namespace f4m_141b9fdd0 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b9fcd0(Counted* object);
void FUN_141b0f450(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* FUN_141b9fdd0(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_141b9fcd0(previous);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141b9fdd0

// @f4 0x141b9fe50
namespace f4m_141b9fe50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b9fcd0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_141b9fe50(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_141b9fcd0(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_141b9fe50

// @f4 0x141b9ff90
namespace f4m_141b9ff90 {
void FUN_140cfc200(void*);

int FUN_141b9ff90(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_140cfc200(v1);
    return 1;
}
}   // namespace f4m_141b9ff90

// @f4 0x141b9ffb0
namespace f4m_141b9ffb0 {
void FUN_141b41ed0(void*, void*);

bool FUN_141b9ffb0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41ed0(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_141b9ffb0

// @f4 0x141b9ffd0
namespace f4m_141b9ffd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSGeometrySegmentData;

void FUN_141b9c620(BSGeometrySegmentData* object);  // BSGeometrySegmentData's destructor

// src: RTTI (slot 0 of BSGeometrySegmentData's vtable, .?AVBSGeometrySegmentData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSGeometrySegmentData* object, unsigned int flags)
{
    FUN_141b9c620(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b9ffd0
