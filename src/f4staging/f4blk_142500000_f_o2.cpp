// src/f4staging/f4blk_142500000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>

// @f4 0x14250f060
namespace f4m_14250f060 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

struct FormEntry_14250f060 { uint32_t formID; };

void FUN_14250f060(FormEntry_14250f060* form, char* out, uint32_t size) {
    char name[0x104];
    FormatTextBuffer(name, sizeof(name), "<Unknown Cell>");
    FormatTextBuffer(out, size, "0x%08x (%s)", form->formID, name);
}
}   // namespace f4m_14250f060

// @f4 0x14250f0d0
namespace f4m_14250f0d0 {
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    volatile long uiRefCount;       // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw()
    {
        T* newPtr = rhs.ptr;
        if (newPtr)
            _InterlockedIncrement(&newPtr->uiRefCount);
        T* oldPtr = ptr;
        if (oldPtr != newPtr)
        {
            ptr = newPtr;
            newPtr = oldPtr;
        }
        if (newPtr && _InterlockedDecrement(&newPtr->uiRefCount) == 0)
            delete newPtr;
        return *this;
    }
    T* ptr;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() throw() : capacity(0), usingInternal(1) {}
    uint32_t capacity : 31;
    uint32_t usingInternal : 1;
    uint32_t pad04;
    union
    {
        void* external;
        char internal[N];
    };
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase_FUN_141b10d00
{
public:
    bool SetSize(unsigned int newSize);

    T* GetData() { return Allocator::usingInternal ? (T*)Allocator::internal : (T*)Allocator::external; }
};

class BSNavmeshInfo
{
public:
    char pad[0x40];
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;     // 0x40
};

template <class T>
class BSScrapArray
{
public:
    void* allocator;
    T* data;
    char pad[8];
    uint32_t size;
};

class BSNavmeshArrayLock
{
public:
    BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);

    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> > Navmeshes;
};

// src: PC_PDB_2019 0x14250f0d0
BSNavmeshArrayLock::BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes)
{
    unsigned int count = arNavmeshes.size;
    Navmeshes.SetSize(count);
    for (unsigned int i = 0; i < count; ++i)
    {
        const BSNavmeshInfo* info = arNavmeshes.data[i];
        if (info)
            Navmeshes.GetData()[i] = info->spNavmesh;
    }
}
}   // namespace f4m_14250f0d0

// @f4 0x14250f190
namespace f4m_14250f190 {
class Writer_14250f190
{
public:
    virtual void unk00();
    virtual void unk08(uint32_t* value);
};

void FUN_14250f190(Writer_14250f190* writer, uint32_t* values, uint16_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        writer->unk08(&values[i]);
}
}   // namespace f4m_14250f190

// @f4 0x14250f1e0
namespace f4m_14250f1e0 {
class ArrayItem_14250f1e0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* context);
};

void FUN_14250f1e0(void* context, ArrayItem_14250f1e0** items, uint16_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        items[i]->unk28(context);
}
}   // namespace f4m_14250f1e0

// @f4 0x14250f230
namespace f4m_14250f230 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_14250f230(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14250f230

// @f4 0x14250f2a0
namespace f4m_14250f2a0 {
// The destination list; the element pointer array is at +0x08.  src: reasoned name
struct Destination
{
    uint8_t pad000[8];
    void**  items;   // +0x08
};

// The source object; virtual slot +0x20 reports the entry count.  src: reasoned name
struct Source
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void getCount(uint32_t* count);
};

extern "C" void FUN_14249c050(Destination* dest, uint32_t count);
extern "C" void FUN_14250f7f0(Source* self, void** item);

// Copies every entry of the source into the destination list.  src: reasoned name
bool FUN_14250f2a0(Source* self, Destination* dest)
{
    uint32_t count;
    self->getCount(&count);

    FUN_14249c050(dest, count);

    for (uint32_t i = 0; i < count; ++i)
        FUN_14250f7f0(self, &dest->items[i]);

    return true;
}
}   // namespace f4m_14250f2a0

// @f4 0x14250f310
namespace f4m_14250f310 {
extern "C" void FUN_140ef55a0(void* self, uint32_t count);

struct Cls_14250f310 {
    void** vtable;
};

struct Cls_14250f310_arg {
    uint8_t unk00[8];
    uint32_t* data;
};

extern "C" bool FUN_14250f310(Cls_14250f310* self, Cls_14250f310_arg* arg)
{
    uint32_t count;
    reinterpret_cast<void(*)(Cls_14250f310*, uint32_t*)>(self->vtable[4])(self, &count);
    FUN_140ef55a0(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint32_t* elem = arg->data + i;
            void** vtbl = self->vtable;
            reinterpret_cast<void(*)(Cls_14250f310*, uint32_t*)>(vtbl[12])(self, elem);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14250f310

// @f4 0x14250f390
namespace f4m_14250f390 {
struct Stream_140250f390_14250f390;

struct Source_140250f390_14250f390 {
    uint8_t unk00[0x8];
    uint32_t* values;
    uint8_t unk10[0x8];
    uint32_t count;
};

struct Stream_140250f390_14250f390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t count);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58(uint32_t value);
};

bool FUN_14250f390(Stream_140250f390_14250f390* stream, Source_140250f390_14250f390* source)
{
    uint32_t count = source->count;
    stream->unk20(count);
    for (uint32_t i = 0; i < count; i++)
    {
        stream->unk58(source->values[i]);
    }
    return true;
}
}   // namespace f4m_14250f390

// @f4 0x14250f400
namespace f4m_14250f400 {
void FUN_141b10d00(void*);

void* FUN_14250f400(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_14250f400

// @f4 0x14250f430
namespace f4m_14250f430 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_14250f770(Object* object, uint32_t count, uint32_t flags);

Object* FUN_14250f430(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_14250f770(object, count, flags);
    return object;
}
}   // namespace f4m_14250f430

// @f4 0x14250f480
namespace f4m_14250f480 {
void FUN_141b10d00(void*);

void* FUN_14250f480(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_14250f480

// @f4 0x14250f4d0
namespace f4m_14250f4d0 {
extern "C" void FUN_14250f4d0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* base;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t* elem = reinterpret_cast<uint64_t*>(base + static_cast<uint64_t>(index) * 8);
    if (count != 0) {
        uint64_t n = count;
        do {
            if (elem != nullptr) {
                *elem = 0;
            }
            ++elem;
        } while (--n);
    }
}
}   // namespace f4m_14250f4d0

// @f4 0x14250f510
namespace f4m_14250f510 {
class BSFixedString;
class FactoryManager_14250f510;

class FactoryCreator_14250f510
{
public:
    virtual ~FactoryCreator_14250f510();
    virtual void* Create();
};

FactoryManager_14250f510* FUN_140779780();
FactoryCreator_14250f510* FUN_14250f680(FactoryManager_14250f510* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_14250f510(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_14250f510* creator = FUN_14250f680(FUN_140779780(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_14250f510

// @f4 0x14250f580
namespace f4m_14250f580 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14250f580(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14250f580(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14250f580

// @f4 0x14250f5e0
namespace f4m_14250f5e0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_14250f5e0(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_14250f5e0

// @f4 0x14250f680
namespace f4m_14250f680 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_14250f680 { uint32_t key; void* value; ScatterEntry_14250f680* next; };

struct ScatterTable_14250f680 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14250f680* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_14250f680* entries;

    __forceinline ScatterEntry_14250f680* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterEntry_14250f680* result = 0;
        if (entries) {
            ScatterEntry_14250f680* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14250f680 {
    uint8_t pad0[0x8];
    ScatterTable_14250f680 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14250f680(Owner_14250f680* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_14250f680* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14250f680

// @f4 0x14250f730
namespace f4m_14250f730 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14250f730 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14250f730(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14250f730::FUN_14250f730(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14250f730

// @f4 0x14250f770
namespace f4m_14250f770 {
struct AttenIndexArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct AttenIndexPair
{
    uint32_t uiIndex;
    float fVolume;
};

struct ScrapFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

extern "C" {
extern const unsigned char DAT_142c49db8[];
bool FUN_141b10d50(BSTArrayBase* base, ScrapFunctor* functor, uint32_t count, uint32_t elemSize);
}

// BSTArray<AttenIndexPair,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool AttenIndexArrayInitialSetup_14250f770(AttenIndexArray* this_, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    this_->base.size = 0;
    uint32_t initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    ScrapFunctor functor;
    functor.allocator = &this_->allocator;
    functor.vftable = DAT_142c49db8;

    bool result = FUN_141b10d50(&this_->base, &functor, aiInitialSize, sizeof(AttenIndexPair));
    if (result && initial != 0)
    {
        uint64_t* pBuffer = (uint64_t*)this_->allocator.data;
        for (uint64_t i = initial; i != 0; --i)
        {
            if (pBuffer != nullptr)
                *pBuffer = 0;
            ++pBuffer;
        }
        this_->base.size = initial;
    }
    return result;
}
}   // namespace f4m_14250f770

// @f4 0x14250f7f0
namespace f4m_14250f7f0 {
struct BSStream_14250f7f0 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_14250f7f0*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_14250f7f0 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_14250f7f0* stream) {
        ((void (*)(PathingObj_14250f7f0*, BSStream_14250f7f0*))vtbl[4])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_14250f7f0*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_14250f7f0 {
    void (**vtbl)(void);
    __forceinline PathingObj_14250f7f0* Create() {
        return ((PathingObj_14250f7f0* (*)(Creator_14250f7f0*))vtbl[1])(this);
    }
};

struct FactoryEntry_14250f7f0 {
    uint32_t key;
    uint32_t unk04;
    Creator_14250f7f0* creator;
    FactoryEntry_14250f7f0* next;
};

struct FactoryManager_14250f7f0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_14250f7f0* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_14250f7f0* entries;

    __forceinline FactoryEntry_14250f7f0* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_14250f7f0* found = 0;
        if (entries != 0) {
            FactoryEntry_14250f7f0* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_14250f7f0 {
    PathingObj_14250f7f0* ptr;

    __forceinline void Assign(PathingObj_14250f7f0* p) {
        PathingObj_14250f7f0* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_14250f7f0* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_14250f7f0& FUN_140779780();
void FUN_141b107a0(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x14250f7f0
bool Read_14250f7f0(BSStream_14250f7f0* stream, SmartPtr_14250f7f0& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_14250f7f0* created = 0;
        FactoryManager_14250f7f0& mgr = FUN_140779780();
        uint32_t crc;
        FUN_141b107a0(crc, typeId, 0);
        FactoryEntry_14250f7f0* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_14250f7f0

// @f4 0x14250f910
namespace f4m_14250f910 {
extern "C" void FUN_14249c050(void* self, uint32_t count);
extern "C" void FUN_14250f7f0(void* self, void* item);

struct Cls_14250f910 {
    void* vtable;
};

struct Cls_14250f910_arg {
    uint8_t unk00[8];
    void** data;
};

extern "C" bool FUN_14250f910(Cls_14250f910* self, Cls_14250f910_arg* arg)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtbl[4])(self, &count);
    FUN_14249c050(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arg->data;
            FUN_14250f7f0(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14250f910

// @f4 0x14250f990
namespace f4m_14250f990 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b112d0(void* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b119a0(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool FUN_141b11a60(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void FUN_141b11be0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_14250f4d0(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void FUN_140784cd0(void* arr, uint32_t startIndex, uint32_t count);

class SmallAlloc_14250f990 {
public:
    void* GetData() {
        return local ? static_cast<void*>(localBuf) : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return FUN_141b119a0(this, count, itemSize, 256u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return FUN_141b11a60(this, minCount, frontCount, shiftCount, backCount, itemSize, 256u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[256];
    };
};


struct BSIntrusiveObj_14250f990 {
    virtual ~BSIntrusiveObj_14250f990();
    volatile long refCount;
};
struct BSSmartPtr_14250f990 {
    BSIntrusiveObj_14250f990* ptr;
    BSSmartPtr_14250f990() : ptr(0) {}
    ~BSSmartPtr_14250f990() {
        BSIntrusiveObj_14250f990* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct Elem_14250f990 {
    BSSmartPtr_14250f990 ptr;
};

class BSTArraySetSize_14250f990 : public SmallAlloc_14250f990, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x14250f990
bool BSTArraySetSize_14250f990::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem_14250f990* p = static_cast<Elem_14250f990*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_14250f990();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_14250f990));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_14250f990));
        }
        if (ok) {
            FUN_14250f4d0(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140784cd0(this, newSize, size - newSize);
    } else {
        FUN_14250f4d0(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_14250f990

// @f4 0x14250fad0
namespace f4m_14250fad0 {
// FUN_14250fad0: writes an object to a stream: its 32-bit type (the object's virtual at +8) through the stream's
// virtual at +0x20, then the object itself (its virtual at +0x18); for no object only a 0 is written. Always returns
// true. The stream and the object are private stand-ins with their virtuals named by offset.

class SaveStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t value);   // writes a 32-bit value
};

class SavedObject
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();             // the object's type
    virtual void unknown010();
    virtual void unknown018(SaveStream& stream);   // writes the object
};

bool FUN_14250fad0(SaveStream& stream, SavedObject* const& object)
{
    if (object)
    {
        uint32_t type = object->unknown008();
        stream.unknown020(type);
        object->unknown018(stream);
    }
    else
    {
        stream.unknown020(0);
    }
    return true;
}
}   // namespace f4m_14250fad0

// @f4 0x14250fb30
namespace f4m_14250fb30 {
// Writes a count followed by each entry's type id and the entry itself
// (a null entry writes a zero id).

struct Saver_FUN_14250fb30;

struct Item_FUN_14250fb30 {
    virtual void Unk00();
    virtual uint32_t GetTypeID();
    virtual void Unk10();
    virtual void Save(Saver_FUN_14250fb30* saver);
};

struct Saver_FUN_14250fb30 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void WriteUInt(uint32_t value);
};

struct ItemList_FUN_14250fb30 {
    void* unk00;
    Item_FUN_14250fb30** items;  // +0x08
    uint64_t unk10;
    uint32_t count;              // +0x18
};

bool FUN_14250fb30(Saver_FUN_14250fb30* saver, ItemList_FUN_14250fb30* list)
{
    uint32_t count = list->count;
    saver->WriteUInt(count);
    for (uint32_t i = 0; i < count; ++i) {
        Item_FUN_14250fb30** items = list->items;
        if (items[i]) {
            uint32_t id = items[i]->GetTypeID();
            saver->WriteUInt(id);
            items[i]->Save(saver);
        } else {
            saver->WriteUInt(0);
        }
    }
    return true;
}
}   // namespace f4m_14250fb30

// @f4 0x14250fbc0
namespace f4m_14250fbc0 {
struct RecordWriter
{
    virtual ~RecordWriter();
    virtual void BeginRecord();
    virtual void EndRecord();
    virtual void WriteBytes(const void* data, size_t size);
    virtual void WriteType(uint32_t type);
};

struct SerializableRecord
{
    virtual ~SerializableRecord();
    virtual uint32_t Type();
    virtual void Read(RecordWriter* stream);
    virtual void Write(RecordWriter* stream);
};

bool FUN_14250fbc0(RecordWriter* stream, SerializableRecord* const& record)
{
    if (record)
    {
        const uint32_t type = record->Type();
        stream->WriteType(type);
        record->Write(stream);
    }
    else
    {
        stream->WriteType(0);
    }
    return true;
}
}   // namespace f4m_14250fbc0

// @f4 0x14250fc20
namespace f4m_14250fc20 {
struct Stream_14250fc20
{
    virtual void v0();
    virtual void WriteFloat(float value);       // slot 1
    virtual void v2();
    virtual void v3();
    virtual void WriteUInt32(uint32_t value);   // slot 4
    virtual void v5();
    virtual void WriteUInt16(uint16_t value);   // slot 6
    virtual void v7();
    virtual void WriteUInt8(uint8_t value);     // slot 8
};

struct Data_14250fc20
{
    uint16_t first[3];      // 0x00
    uint16_t second[3];     // 0x06
    float scale;            // 0x0c
    uint32_t id;            // 0x10
    uint8_t flag;           // 0x14

    void FUN_14250fc20(Stream_14250fc20* stream);
};

void Data_14250fc20::FUN_14250fc20(Stream_14250fc20* stream)
{
    const uint16_t* p = first;
    size_t n = 3;
    do { stream->WriteUInt16(*p); ++p; --n; } while (n != 0);
    p = second;
    n = 3;
    do { stream->WriteUInt16(*p); ++p; --n; } while (n != 0);
    stream->WriteFloat(scale);
    stream->WriteUInt8(flag);
    stream->WriteUInt32(id);
}
}   // namespace f4m_14250fc20

// @f4 0x14250fcd0
namespace f4m_14250fcd0 {
// Input stream with typed reads and the data version.
struct LoadStream {
    virtual void v00();
    virtual void ReadFloat(float* value);
    virtual void v10();
    virtual void v18();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v28();
    virtual void ReadUInt16(uint16_t* value);
    virtual void v38();
    virtual void ReadUInt8(uint8_t* value);
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual uint32_t GetVersion();
};

extern float DAT_1438a65a8;

struct LoadedEntry {
    uint16_t first[3];
    uint16_t second[3];
    float value;
    uint32_t flags;
    uint8_t options;
};

// Reads the entry; data older than version 0x3a has no value or options, so the value gets the default and the
// options are derived from the flags.
void FUN_14250fcd0(LoadedEntry* entry, LoadStream* stream)
{
    for (int i = 0; i < 3; ++i)
        stream->ReadUInt16(&entry->first[i]);
    for (int i = 0; i < 3; ++i)
        stream->ReadUInt16(&entry->second[i]);
    if (stream->GetVersion() >= 0x3a) {
        stream->ReadFloat(&entry->value);
        stream->ReadUInt8(&entry->options);
    }
    stream->ReadUInt32(&entry->flags);
    if (stream->GetVersion() < 0x3a) {
        entry->value = DAT_1438a65a8;
        entry->options = 0;
        if (entry->flags & 0x10)
            entry->options |= 1;
        if (entry->flags & 0x40)
            entry->options |= 2;
        if (entry->flags & 0x200)
            entry->options |= 4;
        if (entry->flags & 0x1000)
            entry->options |= 8;
    }
}
}   // namespace f4m_14250fcd0

// @f4 0x14250fde0
namespace f4m_14250fde0 {
struct BSNavmeshTriangle
{
    int Rotate(int aiManualDir);

    unsigned short Vertices[3];  // Triangle vertex indices.
    unsigned short Triangles[3];  // Neighbor triangle indices, one per edge.
    float fHeight;
    unsigned int TriangleFlags;
};

// src: PC_PDB_2019 0x14250fde0
int BSNavmeshTriangle::Rotate(int aiManualDir)
{
    const bool bFirstEdge = (TriangleFlags & 1) != 0;
    const bool bSecondEdge = (TriangleFlags & 2) != 0;
    const bool bThirdEdge = (TriangleFlags & 4) != 0;
    const unsigned short usFirstTriangle = Triangles[0];
    const unsigned short usSecondTriangle = Triangles[1];
    const unsigned short usThirdTriangle = Triangles[2];

    if (((TriangleFlags & 0x10000) == 0 && aiManualDir != -1) || aiManualDir == 1)
    {
        const unsigned short usFirstVertex = Vertices[0];
        Vertices[0] = Vertices[1];
        Vertices[1] = Vertices[2];
        Vertices[2] = usFirstVertex;

        if (bFirstEdge)
        {
            TriangleFlags |= 4;
            Triangles[2] = usFirstTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~4u;
            Triangles[2] = usFirstTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (bSecondEdge)
        {
            TriangleFlags |= 1;
            Triangles[0] = usSecondTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~1u;
            Triangles[0] = usSecondTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (bThirdEdge)
        {
            TriangleFlags |= 2;
            Triangles[1] = usThirdTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~2u;
            Triangles[1] = usThirdTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (TriangleFlags & 0x20000)
            TriangleFlags = (TriangleFlags & ~0x20000u) | 0x10000;
        return 1;
    }
    else
    {
        const unsigned short usThirdVertex = Vertices[2];
        Vertices[2] = Vertices[1];
        Vertices[1] = Vertices[0];
        Vertices[0] = usThirdVertex;

        if (bFirstEdge)
        {
            TriangleFlags |= 2;
            Triangles[1] = usFirstTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~2u;
            Triangles[1] = usFirstTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (bSecondEdge)
        {
            TriangleFlags |= 4;
            Triangles[2] = usSecondTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~4u;
            Triangles[2] = usSecondTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (bThirdEdge)
        {
            TriangleFlags |= 1;
            Triangles[0] = usThirdTriangle;  // Q14: Keep the store in both arms for register allocation.
        }
        else
        {
            TriangleFlags &= ~1u;
            Triangles[0] = usThirdTriangle;  // Q14: Keep the store in both arms for register allocation.
        }

        if (TriangleFlags & 0x10000)
            TriangleFlags = (TriangleFlags & ~0x10000u) | 0x20000;
        return -1;
    }
}
}   // namespace f4m_14250fde0

// @f4 0x14250ff60
namespace f4m_14250ff60 {
struct Stream_14250ff60 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
    virtual void Unused7();
    virtual void WriteUInt8(uint8_t value);
    virtual void Unused9();
    virtual void Unused10();
    virtual void WriteUInt32(uint32_t value);
};

// Writes the record's 32-bit id, 16-bit index and byte (offsets 0, 4 and 6) to the stream.
void FUN_14250ff60(const char* record, Stream_14250ff60* stream)
{
    stream->WriteUInt32(*reinterpret_cast<const uint32_t*>(record));
    stream->WriteUInt16(*reinterpret_cast<const uint16_t*>(record + 4));
    stream->WriteUInt8(*reinterpret_cast<const uint8_t*>(record + 6));
}
}   // namespace f4m_14250ff60

// @f4 0x14250ffb0
namespace f4m_14250ffb0 {
class DispatchInterface14250ffb0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14250ffb0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14250ffb0_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14250ffb0_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_14250ffb0(uint64_t arg1, uint64_t arg2)
{
    reinterpret_cast<DispatchInterface14250ffb0_19*>(arg2)->Invoke(arg1);
    reinterpret_cast<DispatchInterface14250ffb0_26*>(arg2)->Invoke(arg1 + 0x4);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14250ffb0_2f*>(arg2)->Invoke();
    if (!(static_cast<uint32_t>(callResult3) < 0x80)) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
        return reinterpret_cast<DispatchInterface14250ffb0_50*>(arg2)->Invoke(arg1 + 0x6);
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x6) = 3;
    return callResult3;
}
}   // namespace f4m_14250ffb0
