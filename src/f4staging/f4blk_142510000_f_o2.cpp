// src/f4staging/f4blk_142510000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14251f0f0
namespace f4m_14251f0f0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14251f0f0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14251f0f0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 1);
}
}   // namespace f4m_14251f0f0

// @f4 0x14251f130
namespace f4m_14251f130 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14251f130(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14251f130(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14251f130

// @f4 0x14251f180
namespace f4m_14251f180 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14251ea20(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14251f180(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14251ea20(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14251f180

// @f4 0x14251f2d0
namespace f4m_14251f2d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14251f2d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14251d7d0(HashMap_14251f2d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14251efe0(HashMap_14251f2d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14251f2d0(HashMap_14251f2d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14251d7d0(map, map->entries, hash, key, value, &existed))
    {
        FUN_14251efe0(map);
    }
}
}   // namespace f4m_14251f2d0

// @f4 0x14251f360
namespace f4m_14251f360 {
struct ByteArray;
bool FUN_141b10ff0(ByteArray* array, uint32_t capacity, uint32_t elementSize);
bool FUN_141b11070(ByteArray* array, uint32_t capacity, uint32_t usedCount, uint32_t first,
                   uint32_t last, uint32_t elementSize);

struct ByteArray
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;

    bool FUN_14251f360(uint32_t newSize);
};

// Sets the element count, growing the allocation when it is too small.
bool ByteArray::FUN_14251f360(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        if (data)
        {
            size = newSize;
        }
    }
    else if (newSize == size)
    {
        ok = true;
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            ok = FUN_141b10ff0(this, newSize, 1);
        else
            ok = FUN_141b11070(this, newSize, size, 0, 0, 1);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_14251f360

// @f4 0x14251f3f0
namespace f4m_14251f3f0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_14251f3f0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_14251f3f0(PointerArray_14251f3f0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_14251f3f0

// @f4 0x14251f4c0
namespace f4m_14251f4c0 {
struct Visitor_14251f4c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 2) and answers true.
bool FUN_14251f4c0(void* object, Visitor_14251f4c0* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace f4m_14251f4c0

// @f4 0x14251f4e0
namespace f4m_14251f4e0 {
struct Visitor_14251f4e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 2) and answers true.
bool FUN_14251f4e0(void* object, Visitor_14251f4e0* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace f4m_14251f4e0

// @f4 0x14251f500
namespace f4m_14251f500 {
class SaveStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void WriteCount(uint32_t count);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void WriteByte(uint8_t value);
};

struct ByteArray {
    uint8_t* data;
    uint64_t capacity;
    uint32_t size;
};

// Writes the byte array to the stream.
bool FUN_14251f500(SaveStream* stream, const ByteArray& bytes) {
    uint32_t count = bytes.size;
    stream->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        stream->WriteByte(bytes.data[i]);
    }
    return true;
}
}   // namespace f4m_14251f500

// @f4 0x14251f570
namespace f4m_14251f570 {
class ItemVisitor;

// src: reasoned name for an element that accepts a visitor
class VisitableItem {
public:
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Accept(ItemVisitor* visitor) = 0;
};

// src: reasoned name for the array of elements to visit
struct VisitableItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

// src: reasoned name for the object notified before each batch of visits
class ItemVisitor {
public:
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void BeginVisit(uint32_t count) = 0;

    bool VisitItems(const VisitableItemArray& items);
};

// src: reasoned name from the batch notification and per-item visits
bool ItemVisitor::VisitItems(const VisitableItemArray& items)
{
    const uint32_t count = items.size;
    BeginVisit(count);
    for (uint32_t index = 0; index < count; ++index) {
        static_cast<VisitableItem**>(items.data)[index]->Accept(this);
    }
    return true;
}
}   // namespace f4m_14251f570

// @f4 0x14251f5e0
namespace f4m_14251f5e0 {
struct Writer_14251f5e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void WriteU32(uint32_t v) = 0;
};

struct Obj_14251f5e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void Write(Writer_14251f5e0* w) = 0;
};

struct Entry_14251f5e0 {
    uint32_t key;
    uint32_t pad04;
    Obj_14251f5e0* val;
    Entry_14251f5e0* next;
};

struct Map_14251f5e0 {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint8_t pad14[0x14];
    Entry_14251f5e0* entries;
};

// Serializes the entry count and each key-value pair of the hash map to the writer.
// src: PC_PDB_2019 0x14251f5e0
bool Write_14251f5e0(Writer_14251f5e0* w, const Map_14251f5e0& m) {
    w->WriteU32(m.capacity - m.freeCount);
    Entry_14251f5e0* cur = 0;
    Entry_14251f5e0* end = 0;
    if (m.entries) {
        cur = m.entries;
        end = m.entries + m.capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    while (cur != (m.entries ? m.entries + m.capacity : static_cast<Entry_14251f5e0*>(0))) {
        uint32_t k = 0;
        Obj_14251f5e0* v = 0;
        if (cur) {
            k = cur->key;
            v = cur->val;
        }
        w->WriteU32(k);
        v->Write(w);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
    return true;
}
}   // namespace f4m_14251f5e0

// @f4 0x14251f740
namespace f4m_14251f740 {
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

extern char DAT_1436cdad4[4];

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct LOSMapHash_14251f740 {
    LOSMapHash_14251f740() : unk0c(0), unk10(0), unk14(0), sentinel(DAT_1436cdad4), unk28(0), unk30(0) {}
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    char* sentinel;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct LOSArray_14251f740 {
    LOSArray_14251f740() { FUN_141b10fd0(&alloc); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk4c;
};

class BSPathingLOSMap {
public:
    BSPathingLOSMap(NiPoint3 aCenter, float afRadius);

    LOSMapHash_14251f740 map;
    LOSArray_14251f740 navMeshes;
    uint64_t unk50;
    uint32_t unk58;
    uint16_t unk5c;
    NiPoint3 center;
    float radius;
    uint32_t unk70;
};

// src: PC_PDB_2019 0x14251f740
BSPathingLOSMap::BSPathingLOSMap(NiPoint3 aCenter, float afRadius)
    : unk50(0), unk58(0), unk5c(0), center(aCenter), radius(afRadius), unk70(0)
{
}
}   // namespace f4m_14251f740

// @f4 0x14251f7e0
namespace f4m_14251f7e0 {
struct Object;

struct Member8_Object
{
	char data[0x28];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u30;
	Member38_Object k38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_140787700(void*);
void FUN_140034fd0(void*);

void FUN_14251f7e0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	FUN_140787700(&apThis->k38);
	FUN_140034fd0(&apThis->k8);
}
}   // namespace f4m_14251f7e0

// @f4 0x14251f850
namespace f4m_14251f850 {
class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
extern bool FUN_1400345a0(void *, void *, unsigned, const unsigned &,
                          const unsigned &, void *);
extern void FUN_1400363d0(void *);
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);

class BSNavmesh {
public:
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  long refCount;
  struct MeshDataArray : BSTArrayHeapAllocator, BSTArrayBase {};
  MeshDataArray Vertices;
  MeshDataArray Triangles;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshPtr;
struct BSTObjectArenaScrapAlloc {};
template <class T, class Alloc, int N> class BSTObjectArena {
public:
  struct Page {
    T elements[N];
    Page *next;
  };
  struct Iterator {
    T *entry;
    Page *page;
    Iterator(T *item, Page *block) : entry(item), page(block) {}
    void advance() {
      if (++entry >= page->elements + N) {
        page = page->next;
        if (page)
          entry = page->elements;
      }
    }
  };
  void *allocator;
  Page *first;
  Page **tailLink;
  Page *last;
  Page *freeBlocks;
  T *endPos;
  T *beginPos;
  Iterator end() const {
    T *limit = endPos;
    if (last && limit >= last->elements + N && last->next)
      limit = last->next->elements;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(first ? beginPos : 0, first);
  }
};
typedef BSTObjectArena<MeshPtr, BSTObjectArenaScrapAlloc, 32> MeshArena;
struct MeshOffsets {
  void *allocator;
  struct Kernel {
    struct NoOpPreviousValueFunctor {};
    size_t metadata[4];
    void *entries;
  } kernel;
};
struct MeshAllocatorCall {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
struct MeshArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Append(BSNavmesh *mesh) {
    MeshAllocatorCall functor = {DAT_142c4a948, this};
    unsigned index = this->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        this->capacity, sizeof(MeshPtr));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u) {
      MeshPtr *slot = static_cast<MeshPtr *>(this->data) + index;
      if (slot) {
        slot->ptr = mesh;
        _InterlockedIncrement(&mesh->refCount);
      }
    }
  }
};
class BSPathingLOSMap {
public:
  MeshOffsets NavMeshToOffsetMap;
  char *pTriangleScores;
  MeshArray NavMeshes;
  unsigned iTotalTriangleCount;
  bool Setup(const MeshArena &);
};
inline MemoryManager *ScoreAllocator() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

// src: PC_PDB_2019 0x14251f850
bool BSPathingLOSMap::Setup(const MeshArena &aNavMeshes) {
  iTotalTriangleCount = 0;
  MeshArena::Iterator cursor = aNavMeshes.begin();
  MeshArena::Iterator end = aNavMeshes.end();
  for (; cursor.entry != end.entry; cursor.advance()) {
    BSNavmesh *mesh = cursor.entry->ptr;
    if (mesh)
      _InterlockedIncrement(&mesh->refCount);
    unsigned id = mesh->QNavmeshID(), hash;
    FUN_141b107a0(hash, id, 0);
    MeshOffsets::Kernel::NoOpPreviousValueFunctor previousValueHandler;
    MeshOffsets::Kernel &kernel = NavMeshToOffsetMap.kernel;
    const unsigned savedHash = hash;
    while (!FUN_1400345a0(&kernel, kernel.entries, savedHash, id,
                          iTotalTriangleCount, &previousValueHandler))
      FUN_1400363d0(&kernel);
    iTotalTriangleCount += mesh->Triangles.size;
    NavMeshes.Append(mesh);
    if (_InterlockedDecrement(&mesh->refCount) == 0)
      delete mesh;
  }
  char *previous = pTriangleScores;
  if (previous)
    FUN_141b0f2e0(ScoreAllocator(), previous, false);
  size_t count = iTotalTriangleCount;
  pTriangleScores =
      static_cast<char *>(FUN_141b0efd0(ScoreAllocator(), count, 0, false));
  for (unsigned i = 0; i < iTotalTriangleCount; ++i)
    pTriangleScores[i] = 127;
  return true;
}
}   // namespace f4m_14251f850

// @f4 0x14251fb30
namespace f4m_14251fb30 {
extern "C" long _InterlockedIncrement(long volatile* Addend);
extern "C" long _InterlockedDecrement(long volatile* Addend);

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, uint32_t auiVal, uint32_t auiInit);
}

class BSIntrusiveRefCounted {
public:
    volatile long m_uiRefCount;
    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* m_pPtr;

    BSTSmartPointer& operator=(T* p) {
        if (p != m_pPtr) {
            T* old = m_pPtr;
            if (p) {
                p->IncRef();
            }
            m_pPtr = p;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }
};

struct BSTScatterTableEntry {
    uint32_t key;
    uint32_t value;
    BSTScatterTableEntry* next;
};

class OffsetTable {
public:
    uint8_t unk00[0x0c];
    uint32_t m_uiSize;
    uint8_t unk10[0x18 - 0x10];
    BSTScatterTableEntry* m_pSentinel;
    uint8_t unk20[0x28 - 0x20];
    BSTScatterTableEntry* m_pEntries;
    uint8_t unk30[0x38 - 0x30];

    bool GetAt(uint32_t key, uint32_t& outVal) const {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        BSTScatterTableEntry* entry = nullptr;
        if (m_pEntries) {
            BSTScatterTableEntry* cur = &m_pEntries[crc & (m_uiSize - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        entry = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != m_pSentinel);
            }
        }
        bool found = (entry != nullptr);
        if (found) {
            outVal = entry->value;
        }
        return found;
    }
};

class BSPathingLOSMap {
public:
    OffsetTable m_offsets;
    BSNavmesh** m_pNavmeshes;
    uint64_t unk40;
    uint32_t m_uiNumNavmeshes;

    bool GetNavMeshAndTriangleForIndex(uint32_t uiIndex, BSTSmartPointer<BSNavmesh>& spNavmesh, uint16_t& rusTri) const;
};

bool BSPathingLOSMap::GetNavMeshAndTriangleForIndex(uint32_t uiIndex, BSTSmartPointer<BSNavmesh>& spNavmesh, uint16_t& rusTri) const {
    if (m_uiNumNavmeshes == 0) {
        return false;
    }
    uint32_t prevOffset = 0;
    uint32_t i = 0;
    for (; i < m_uiNumNavmeshes; ++i) {
        uint32_t navId = m_pNavmeshes[i]->GetNavmeshID();
        uint32_t startOffset = 0;
        if (!m_offsets.GetAt(navId, startOffset)) {
            return false;
        }
        if (startOffset > uiIndex) {
            break;
        }
        prevOffset = startOffset;
    }
    rusTri = static_cast<uint16_t>(uiIndex - prevOffset);
    spNavmesh = m_pNavmeshes[i - 1];
    return true;
}
}   // namespace f4m_14251fb30

// @f4 0x14251fc60
namespace f4m_14251fc60 {
namespace BSCRC32 {
void GenerateCRC(unsigned& result, unsigned value, unsigned seed);
}

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value> class BSTScatterTableKernel :
    BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    const Entry* FindEntry(const Entry* table, unsigned hash, const Key& key) const {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class Key, class Value> struct BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};
template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    bool GetAt(const Key& key, Value& value) const {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const Entry* entry = FindEntry(entries, crc, key);
        bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }
};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual unsigned GetNavmeshID() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* next = other.pointer;
        T* previous = pointer;
        if (next != previous) {
            if (next)
                next->IncRef();
            pointer = next;
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }
private:
    T* pointer;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

class BSPathingLOSMap {
public:
    bool GetUnseenNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& navmesh, unsigned short& triangle) const;

private:
    BSTHashMap<unsigned, unsigned> offsets;
    bool GetNavMeshAndTriangle(unsigned index, BSTSmartPointer<BSNavmesh>& navmesh,
                              unsigned short& triangle) const {
        if (!navmeshes.size)
            return false;
        unsigned previousOffset = 0;
        unsigned meshIndex = 0;
        for (; meshIndex < navmeshes.size; ++meshIndex) {
            unsigned offset;
            if (!offsets.GetAt(navmeshes[meshIndex]->GetNavmeshID(), offset))
                return false;
            if (offset > index)
                break;
            previousOffset = offset;
        }
        triangle = static_cast<unsigned short>(index - previousOffset);
        navmesh = navmeshes[meshIndex - 1];
        return true;
    }
    signed char* visibility;
    BSTArray<BSTSmartPointer<BSNavmesh> > navmeshes;
    unsigned visibilityCount;
};

// src: PC_PDB_2019 0x14251fc60
bool BSPathingLOSMap::GetUnseenNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& navmesh,
                                                unsigned short& triangle) const {
    if (!navmeshes.size)
        return false;

    for (unsigned index = 0; index < visibilityCount; ++index) {
        if (visibility[index] <= 0 && GetNavMeshAndTriangle(index, navmesh, triangle))
            return true;
    }
    return false;
}
}   // namespace f4m_14251fc60

// @f4 0x14251fde0
namespace f4m_14251fde0 {
struct HashEntry_14251fde0
{
    uint32_t key;                     // 0x00
    uint32_t offset;                  // 0x04
    HashEntry_14251fde0* next;        // 0x08: null when the slot is empty
};

struct Table_14251fde0
{
    char pad00[0xc];
    uint32_t capacity;                // 0x0c: power of two
    char pad10[8];
    HashEntry_14251fde0* sentinel;    // 0x18
    char pad20[8];
    HashEntry_14251fde0* entries;     // 0x28
    char* base;                       // 0x30

    char* FUN_14251fde0(uint32_t key);
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

inline HashEntry_14251fde0* Find_14251fde0(Table_14251fde0* table, HashEntry_14251fde0* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_14251fde0* result = 0;
    if (entries)
    {
        HashEntry_14251fde0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}


char* Table_14251fde0::FUN_14251fde0(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry_14251fde0* found = Find_14251fde0(this, entries, hash, &key);
    uint32_t offset = 0;
    bool ok = found != 0;
    if (ok)
        offset = found->offset;
    return ok ? base + offset : 0;
}
}   // namespace f4m_14251fde0

// @f4 0x14251fe70
namespace f4m_14251fe70 {
namespace BSCRC32 {
void GenerateCRC(unsigned& result, unsigned value, unsigned seed);
}

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value> class BSTScatterTableKernel :
    BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
protected:
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    const Entry* FindEntry(const Entry* table, unsigned hash, const Key& key) const {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + ((uiSize - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }
};
template <class Key, class Value> struct BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;
};
template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    bool GetAt(const Key& key, Value& value) const {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const Entry* entry = FindEntry(entries, crc, key);
        bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }
};

class BSPathingLOSMap {
    BSTHashMap<unsigned, unsigned> offsets;
public:
    bool GetOffsetForNavMesh(unsigned meshID, unsigned& offset);
};

// src: PC_PDB_2019 0x14251fe70
bool BSPathingLOSMap::GetOffsetForNavMesh(unsigned meshID, unsigned& offset) {
    return offsets.GetAt(meshID, offset);
}
}   // namespace f4m_14251fe70

// @f4 0x14251ff00
namespace f4m_14251ff00 {
// Raises every non-positive entry of the signed byte table at +0x30 (count at +0x50) to 127.
void FUN_14251ff00(char* object)
{
    for (uint32_t i = 0; i < *reinterpret_cast<uint32_t*>(object + 0x50); ++i) {
        if ((*reinterpret_cast<signed char**>(object + 0x30))[i] <= 0) {
            (*reinterpret_cast<signed char**>(object + 0x30))[i] = 127;
        }
    }
}
}   // namespace f4m_14251ff00
