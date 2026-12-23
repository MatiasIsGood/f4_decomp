// src/f4staging/f4blk_142480000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <new>

// @f4 0x14248b070
namespace f4m_14248b070 {
struct Entry_14248b070
{
    char pad[0x14];
    uint8_t value;      // 0x14
    char pad15[3];
};

struct Table_14248b070
{
    char pad[0x28];
    Entry_14248b070* entries;   // 0x28 (stride 0x18)
    char pad30[8];
    uint32_t count;             // 0x38
    Entry_14248b070* Get(uint16_t i) { if (i >= count) return 0; return &entries[i]; }
};

struct Self_14248b070
{
    char pad00[0x10];
    void* source;               // 0x10
    char pad18[0x10];
    uint16_t index;             // 0x28

    Entry_14248b070* GetEntry();
    bool FUN_14248b070(uint8_t flag);
};

struct Global_14248b070
{
    char pad[8];
};

extern Global_14248b070* DAT_1458ceb18;
bool FUN_142489ab0(Self_14248b070* self, void* arg);
bool FUN_14250ee00(void* source, Table_14248b070** out);
bool FUN_140789170(uint8_t flag, uint8_t value);

inline Entry_14248b070* Self_14248b070::GetEntry()
{
    Table_14248b070* table;
    if (!FUN_14250ee00(source, &table))
        return 0;
    return table->Get(index);
}

bool Self_14248b070::FUN_14248b070(uint8_t flag)
{
    if (!source || index == 0xffff)
    {
        if (!FUN_142489ab0(this, DAT_1458ceb18 + 1))
            return false;
        if (!source || index == 0xffff)
            return false;
    }
    Entry_14248b070* entry = GetEntry();
    if (!entry)
        return false;
    return FUN_140789170(flag, entry->value);
}
}   // namespace f4m_14248b070

// @f4 0x14248b130
namespace f4m_14248b130 {
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& value);
    virtual bool ReadDouble(double& value);
    virtual bool ReadInt64(__int64& value);
    virtual bool ReadUInt(unsigned int& value);
    virtual bool ReadInt(int& value);
    virtual bool ReadUShort(unsigned short& value);
    virtual bool ReadShort(short& value);
    virtual bool ReadByte(unsigned char& value);
    virtual bool ReadChar(char& value);
    virtual bool ReadBool(bool& value);
    virtual bool DoReadNumericID(unsigned int& value, bool& resolved);
    virtual bool ReadNumericID(unsigned int& value);
};

class BSPathingStreamWrite;
class BSPathingSpace;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<T*>(this->data)[index]; }
};

class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    void reset()
    {
        T* old = pointer;
        if (old) {
            pointer = 0;
            Policy::Release(old);
        }
    }

private:
    T* pointer;
};

class bhkWorld;
struct PathingCellHandle;

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& stream) const = 0;
    virtual void Read(BSPathingStreamRead& stream) = 0;
    virtual void ResolveFormIDs(BSPathingStreamRead& stream) = 0;
    virtual bool operator==(const PathingCellHandle& other) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& space) const = 0;
    virtual bhkWorld* GetHavokWorld() const = 0;
    virtual bool IsValid() const = 0;

    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;
};

template <class T, class Policy, unsigned int MaxTypes> class BSTPathingFactoryManager {
public:
    static bool Read(BSPathingStreamRead& stream, BSTSmartPointer<T, Policy>& value);
};

class BSNavmeshInfo;
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
};

class BSPathing {
public:
    virtual ~BSPathing();
    virtual const BSTArray<BSNavmeshInfo*>* FindNavMeshInfoForCell(const BSPathingCell* cell);
};

extern "C" BSNavmeshInfoMap* DAT_145a05f90;
extern "C" BSPathing* DAT_1458ceb18;

class BSPathingLocation {
public:
    void Read(BSPathingStreamRead& stream);

private:
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const BSTArray<BSNavmeshInfo*>* navmeshInfos;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

// src: PC_PDB_2019 0x14248b130
void BSPathingLocation::Read(BSPathingStreamRead& stream)
{
    stream.ReadFloat(position.x);
    stream.ReadFloat(position.y);
    stream.ReadFloat(position.z);
    BSTPathingFactoryManager<BSPathingCell, BSTSmartPointerIntrusiveRefCount, 64>::Read(stream, cell);
    if (cell.get() && !cell->IsValid())
        cell.reset();

    unsigned int formID = 0;
    stream.ReadNumericID(formID);
    if (formID)
        navmeshInfo = DAT_145a05f90->GetNavMeshInfo(formID);
    else
        navmeshInfo = 0;
    stream.ReadUShort(triangleIndex);
    stream.ReadByte(flags);
    stream.ReadByte(userData);

    if (navmeshInfo) {
        navmeshInfos = 0;
    } else if (cell.get()) {
        navmeshInfos = DAT_1458ceb18->FindNavMeshInfoForCell(cell.get());
        if (navmeshInfos && navmeshInfos->size == 1) {
            navmeshInfo = (*navmeshInfos)[0];
            navmeshInfos = 0;
        } else {
            triangleIndex = 0xffff;
        }
    }
}
}   // namespace f4m_14248b130

// @f4 0x14248b260
namespace f4m_14248b260 {
struct Cls_14248b260 {
    float f00;
    float f04;
    float f08;
    uint8_t unk0c[4];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    uint16_t unk28;
    uint8_t unk2a;
    uint8_t unk2b;
};

extern "C" void FUN_14248b260(Cls_14248b260* self, void* writer)
{
    void** vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(writer, self->f00);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(writer, self->f04);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(writer, self->f08);

    void* p = self->unk20;
    if (p != nullptr) {
        void** pvtbl = *reinterpret_cast<void***>(p);
        uint32_t n = reinterpret_cast<uint32_t(*)(void*)>(pvtbl[1])(p);
        void** wvtbl = *reinterpret_cast<void***>(writer);
        reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[4])(writer, n);
        void* p2 = self->unk20;
        void** pvtbl2 = *reinterpret_cast<void***>(p2);
        reinterpret_cast<void(*)(void*, void*)>(pvtbl2[2])(p2, writer);
    } else {
        void** wvtbl = *reinterpret_cast<void***>(writer);
        reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[4])(writer, 0);
    }

    void* q = self->unk10;
    uint32_t v = 0;
    if (q != nullptr) {
        v = *reinterpret_cast<uint32_t*>(q);
    }
    void** wvtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[0xb])(writer, v);

    wvtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, uint16_t)>(wvtbl[6])(writer, self->unk28);

    wvtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, uint8_t)>(wvtbl[8])(writer, self->unk2a);

    wvtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<void(*)(void*, uint8_t)>(wvtbl[8])(writer, self->unk2b);
}
}   // namespace f4m_14248b260

// @f4 0x14248b320
namespace f4m_14248b320 {
struct Cls_14248b320 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t unk28;
    uint8_t unk2a;
};

struct RefCounted_14248b320 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14248b320(Cls_14248b320* self, const uint32_t* src, void** ref)
{
    self->unk00 = src[0];
    self->unk04 = src[1];
    self->unk08 = src[2];
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk2a = 0;

    void* rax = *ref;
    void* rcx = self->unk20;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14248b320*>(rax)->refCount);
        }
        self->unk20 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14248b320*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }

    if (self->unk10 != nullptr) {
        self->unk2a |= 1;
        self->unk18 = nullptr;
        self->unk28 = 0xffff;
        return;
    }

    void* rax2 = self->unk18;
    if (rax2 != nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x10) == 1) {
        self->unk2a |= 1;
        void** p = *reinterpret_cast<void***>(rax2);
        void* rcx2 = p[0];
        self->unk18 = nullptr;
        self->unk10 = rcx2;
        self->unk28 = 0xffff;
        return;
    }

    self->unk2a &= 0xfe;
    self->unk10 = nullptr;
    self->unk28 = 0xffff;
}
}   // namespace f4m_14248b320

// @f4 0x14248b9a0
namespace f4m_14248b9a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14248b9a0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14248b9a0Functor {
    const void* const* vtable;
    Unknown14248b9a0Allocator* allocator;
};

class Unknown14248b9a0ScrapArray;

bool FUN_141b10f40(BSTArrayBase* base, Unknown14248b9a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_14248c1f0(Unknown14248b9a0ScrapArray* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown14248b9a0Iterator {
public:
    explicit Unknown14248b9a0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown14248b9a0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown14248b9a0Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown14248b9a0ScrapArray {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    void Push(void* const& item)
    {
        Unknown14248b9a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    Unknown14248b9a0Allocator allocator;
    BSTArrayBase base;
};

// A BSTArray of pointers on the heap allocator.
class Unknown14248b9a0Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown14248b9a0Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown14248b9a0Iterator<void*>(first);
    }
    Unknown14248b9a0Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown14248b9a0Iterator<void*>(last);
    }

    bool CopyTo(Unknown14248b9a0ScrapArray& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown14248b9a0Array::CopyTo(Unknown14248b9a0ScrapArray& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_14248c1f0(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown14248b9a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_14248b9a0

// @f4 0x14248bb30
namespace f4m_14248bb30 {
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
bool FUN_14248bb30(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_14248bb30

// @f4 0x14248bba0
namespace f4m_14248bba0 {
class Registry_14248bba0
{
public:
    virtual void r0();
    virtual void r1();
    virtual void* Lookup(uint32_t id);      // 0x10
};

extern Registry_14248bba0* DAT_145a05f90;

class Object_14248bba0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool GetId(uint32_t* id);       // 0x60

    bool FUN_14248bba0(void** out);
};

bool Object_14248bba0::FUN_14248bba0(void** out)
{
    uint32_t id = 0;
    bool result = GetId(&id);
    if (id != 0)
        *out = DAT_145a05f90->Lookup(id);
    else
        *out = 0;
    return result;
}
}   // namespace f4m_14248bba0

// @f4 0x14248bc80
namespace f4m_14248bc80 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_14248bc80(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_14248bc80(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_14248bc80

// @f4 0x14248bd10
namespace f4m_14248bd10 {
class BSFixedString;
class FactoryManager_14248bd10;

class FactoryCreator_14248bd10
{
public:
    virtual ~FactoryCreator_14248bd10();
    virtual void* Create();
};

FactoryManager_14248bd10* FUN_140777450();
FactoryCreator_14248bd10* FUN_14248be70(FactoryManager_14248bd10* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_14248bd10(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_14248bd10* creator = FUN_14248be70(FUN_140777450(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_14248bd10

// @f4 0x14248bd70
namespace f4m_14248bd70 {
struct HashSetEntry {
    uint32_t key;
    uint64_t value;
    HashSetEntry* next;
};

struct HashSetHeader {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08;
    HashSetEntry* sentinel;
};

// src: reasoned name (BSTScatterTable-style lookup of a 32-bit key in its hash bucket chain)
HashSetEntry* FindHashEntry(HashSetHeader* table, HashSetEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashSetEntry* result = 0;
    if (entries) {
        HashSetEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14248bd70

// @f4 0x14248bdd0
namespace f4m_14248bdd0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_14248bdd0(const void* table, const uint32_t* key, uint64_t* outValue)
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
}   // namespace f4m_14248bdd0

// @f4 0x14248be70
namespace f4m_14248be70 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_14248be70 { uint32_t key; void* value; ScatterEntry_14248be70* next; };

struct ScatterTable_14248be70 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14248be70* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_14248be70* entries;

    __forceinline ScatterEntry_14248be70* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterEntry_14248be70* result = 0;
        if (entries) {
            ScatterEntry_14248be70* e = &entries[hash & (capacity - 1)];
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

struct Owner_14248be70 {
    uint8_t pad0[0x8];
    ScatterTable_14248be70 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14248be70(Owner_14248be70* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_14248be70* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14248be70

// @f4 0x14248bf50
namespace f4m_14248bf50 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_14248bf50(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_14248bf50

// @f4 0x14248bfb0
namespace f4m_14248bfb0 {
struct BSStream_14248bfb0 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_14248bfb0*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_14248bfb0 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_14248bfb0* stream) {
        ((void (*)(PathingObj_14248bfb0*, BSStream_14248bfb0*))vtbl[3])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_14248bfb0*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_14248bfb0 {
    void (**vtbl)(void);
    __forceinline PathingObj_14248bfb0* Create() {
        return ((PathingObj_14248bfb0* (*)(Creator_14248bfb0*))vtbl[1])(this);
    }
};

struct FactoryEntry_14248bfb0 {
    uint32_t key;
    uint32_t unk04;
    Creator_14248bfb0* creator;
    FactoryEntry_14248bfb0* next;
};

struct FactoryManager_14248bfb0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_14248bfb0* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_14248bfb0* entries;

    __forceinline FactoryEntry_14248bfb0* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_14248bfb0* found = 0;
        if (entries != 0) {
            FactoryEntry_14248bfb0* e = &entries[hash & (capacity - 1)];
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

struct SmartPtr_14248bfb0 {
    PathingObj_14248bfb0* ptr;

    __forceinline void Assign(PathingObj_14248bfb0* p) {
        PathingObj_14248bfb0* old = ptr;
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
            PathingObj_14248bfb0* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_14248bfb0& FUN_140777450();
void FUN_141b107a0(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x14248bfb0
bool Read_14248bfb0(BSStream_14248bfb0* stream, SmartPtr_14248bfb0& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_14248bfb0* created = 0;
        FactoryManager_14248bfb0& mgr = FUN_140777450();
        uint32_t crc;
        FUN_141b107a0(crc, typeId, 0);
        FactoryEntry_14248bfb0* e = mgr.Find(typeId, crc);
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
}   // namespace f4m_14248bfb0
