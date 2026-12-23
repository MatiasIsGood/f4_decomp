// src/f4staging/f4blk_1417d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1417d3010
namespace f4m_1417d3010 {
class RealArrayView;

void FUN_1417d3010(RealArrayView*)
{
}
}   // namespace f4m_1417d3010

// @f4 0x1417d3020
namespace f4m_1417d3020 {
struct Entry_1417d3020 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

struct EntryPair_1417d3020 {
    uint64_t unk00;
    Entry_1417d3020* entry;
};

struct Notifier_1417d3020 {
    uint64_t unk00;
    uint64_t unk08;
    EntryPair_1417d3020* entries;
    int count;
    int unk1c;
    uint64_t unk20;
    uint64_t unk28;
    int state;
};

void FUN_1417d3020(Notifier_1417d3020* notifier)
{
    int i = 0;
    if (notifier->count > 0) {
        do {
            notifier->entries[i].entry->unk10();
            ++i;
        } while (i < notifier->count);
    }
    notifier->state = 0;
}
}   // namespace f4m_1417d3020

// @f4 0x1417d30a0
namespace f4m_1417d30a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


void FUN_1417d30a0(Object* apArg1)
{
    Object2* value = apArg1->m10;
    apArg1->m28 = 0;
    Object3* value3 = value->m18;
    int value2 = (&apArg1->m3c)[0];
    apArg1->m38 = 0;
    if (value2 >= 0)
    {
        value3->vf4(apArg1->m30, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    apArg1->m18 = 0;
    apArg1->m40 = 0;
}
}   // namespace f4m_1417d30a0

// @f4 0x1417d3100
namespace f4m_1417d3100 {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void FUN_1417d3100(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1417d3100

// @f4 0x1417d3110
namespace f4m_1417d3110 {
// The inner object only needs the virtual slot at +0x10.  src: reasoned name
struct Target
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void* Call();   // vtable +0x10
};

struct Middle { unsigned char pad18[0x18]; Target* target; };
struct Outer { unsigned char pad10[0x10]; Middle* middle; };

// Calls the target's virtual method through the two levels of indirection.
extern "C" void* FUN_1417d3110(Outer* self)
{
    return self->middle->target->Call();
}
}   // namespace f4m_1417d3110

// @f4 0x1417d3120
namespace f4m_1417d3120 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataWorldDict;

struct hkTypeManager
{
    struct Type;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void FUN_1417d34b0(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs)
{
    FUN_1417d34b0(typeIn, this, 1, destroyStructs);
}

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    void clear(int oindex, hkBool32 destroyStructs = false);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;
};

void hkDataObjectDict::clear(int oindex, hkBool32 destroyStructs)
{
    if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
    {
        Union& value = m_memberData[oindex].m_value;
        value.clear(minfo->m_type, destroyStructs);
    }
}
}   // namespace f4m_1417d3120

// @f4 0x1417d31b0
namespace f4m_1417d31b0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4c8;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1417d31b0();
};

void BufferStub::FUN_1417d31b0()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4c8;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417d31b0

// @f4 0x1417d3210
namespace f4m_1417d3210 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1417d3210();
};

void BufferStub::FUN_1417d3210()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417d3210

// @f4 0x1417d3270
namespace f4m_1417d3270 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1417d3270();
};

void BufferStub::FUN_1417d3270()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417d3270

// @f4 0x1417d32d0
namespace f4m_1417d32d0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4c8;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1417d32d0();
};

void BufferStub::FUN_1417d32d0()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4c8;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417d32d0

// @f4 0x1417d3330
namespace f4m_1417d3330 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_1417d3330(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1417d3330

// @f4 0x1417d3390
namespace f4m_1417d3390 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1417d3390 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item1417d3390 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1417d3390 {
    Item1417d3390* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_1417d3390();
};

// hkArray::clearAndDeallocate.
void HavokArray1417d3390::FUN_1417d3390()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1417d3390*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417d3390)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1417d3390

// @f4 0x1417d33f0
namespace f4m_1417d33f0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1417d33f0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item1417d33f0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1417d33f0 {
    Item1417d33f0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_1417d33f0();
};

// hkArray::clearAndDeallocate.
void HavokArray1417d33f0::FUN_1417d33f0()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1417d33f0*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1417d33f0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1417d33f0

// @f4 0x1417d3450
namespace f4m_1417d3450 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4c8;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1417d3450(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4c8[4](&DAT_14382a4c8, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1417d3450

// @f4 0x1417d34b0
namespace f4m_1417d34b0 {
// src: PC_PDB_2019 0x1417d34b0
// Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

void FUN_141654f80(char* s);

namespace hkTypeManager {

enum SubType
{
	SUBTYPE_VOID = 0,
	SUBTYPE_BYTE,
	SUBTYPE_INT,
	SUBTYPE_REAL,
	SUBTYPE_VEC_4,
	SUBTYPE_VEC_8,
	SUBTYPE_VEC_12,
	SUBTYPE_VEC_16,
	SUBTYPE_OBJECT,
	SUBTYPE_STRUCT,
	SUBTYPE_CSTRING,
	SUBTYPE_CLASS,
	SUBTYPE_POINTER,
	SUBTYPE_TUPLE
};

struct Type
{
	int m_subType;
	Type* m_parent;
	void* m_extra;
};

}

struct DictRefObject
{
	void** vfptr;
	int memSizeAndFlags;
	int referenceCount;
};

static void releaseOne(DictRefObject* obj)
{
	if (!obj)
		return;
	if (--obj->referenceCount == 0)
	{
		typedef void (__fastcall *DtorFn)(DictRefObject*, int);
		(*(DtorFn*)obj->vfptr)(obj, 1);
	}
}

namespace {

class Union
{
public:
	static void clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs);
};

// src: PC_PDB_2019 0x1417d34b0
void Union::clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs)
{
	int subType = typeIn->m_subType;
	if ((unsigned)(subType - 8) > 1u)
	{
		switch (subType)
		{
		case 7:
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		case 6:
		{
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (destroyStructs)
					{
						typedef void (__fastcall *DestroyFn)(DictRefObject*);
						(*(DestroyFn*)((char*)obj->vfptr + 0xe0))(obj);
					}
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		}
		case 5:
			for (int i = 0; i < n; ++i)
			{
				char** slot = (char**)u + i;
				FUN_141654f80(*slot);
				*slot = 0;
			}
			break;
		default:
			break;
		}
	}
	else
	{
		releaseOne(*(DictRefObject**)u);
		*(void**)u = 0;
	}
}

}
}   // namespace f4m_1417d34b0

// @f4 0x1417d35e0
namespace f4m_1417d35e0 {
int FUN_1417d35e0()
{
    return 0;
}
}   // namespace f4m_1417d35e0

// @f4 0x1417d35f0
namespace f4m_1417d35f0 {
// src: PC_PDB_2019 0x1417d35f0  virtual unsigned int hkDataObjectDict::createdDuringPatching() const
struct FUN_1417d35f0
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    int get() const;
};

int FUN_1417d35f0::get() const
{
    return value;
}
}   // namespace f4m_1417d35f0

// @f4 0x1417d3600
namespace f4m_1417d3600 {
// Does nothing (an empty override or callback).
void FUN_1417d3600()
{
}
}   // namespace f4m_1417d3600

// @f4 0x1417d3610
namespace f4m_1417d3610 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void FUN_1417d34b0(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    FUN_1417d34b0(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* FUN_141654fb0(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = FUN_141654fb0(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;
    hkDataObject_MemberHandle m_handle;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    inline hkMemoryAllocator& getAllocator() { return *m_class->m_world->m_allocator; }

    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;

    struct MemberAccess
    {
        MemberAccess(const MemberInfo* m, int i) : info(m), index(i) {}
        const MemberInfo* info;
        int index;
    };

    virtual void destroy();

    void clear(int oindex, hkBool32 destroyStructs = false)
    {
        if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
        {
            Union& value = m_memberData[oindex].m_value;
            value.clear(minfo->m_type, destroyStructs);
        }
    }

    MemberAccess _readAccess(MemberHandle handle, hkTypeManager::SubType subType);
    MemberAccess _writeAccess(MemberHandle handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::destroy()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        clear(i, true);
    }
    m_memberData._clearAndDeallocate(getAllocator());
}
}   // namespace f4m_1417d3610

// @f4 0x1417d3700
namespace f4m_1417d3700 {
// Does nothing (an empty override or callback).
void FUN_1417d3700()
{
}
}   // namespace f4m_1417d3700

// @f4 0x1417d3710
namespace f4m_1417d3710 {
struct Container_1417d4f10;

struct Inner_1417d3710
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    uint64_t unk60;                       
    uint64_t unk68;                       
    uint64_t unk70;                       
    uint8_t unk78;                        
};

struct Intermediate_1417d3710
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Inner_1417d3710* inner;               
};

struct Mid_1417d3710
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Intermediate_1417d3710* intermediate; 
};

struct Outer_1417d3710
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Mid_1417d3710* mid;                   
};
void* FUN_1417c8e30(Container_1417d4f10*,void*,void*);
void* FUN_141654fb0(void* key);
void FUN_1417c8ee0(Container_1417d4f10*,void*,void*);
void FUN_1417d61a0(Outer_1417d3710* self, void* entry, bool flag);

void FUN_1417d3710(Outer_1417d3710* self, void* key)
{
    Inner_1417d3710* inner = self->mid->intermediate->inner;
    void* entry;

    if (key != 0)
    {
        entry = FUN_1417c8e30((Container_1417d4f10*)&inner->unk78, key, (void*)0);
        if (entry == 0)
        {
            void* created = FUN_141654fb0(key);
            entry = created;
            FUN_1417c8ee0((Container_1417d4f10*)&inner->unk78, created, created);
        }
    }
    else
    {
        entry = 0;
    }

    FUN_1417d61a0(self, entry, true);
}
}   // namespace f4m_1417d3710

// @f4 0x1417d37b0
namespace f4m_1417d37b0 {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element1417d37b0
{
    char data[0x8];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d37b0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase1417d37b0<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray1417d37b0 : public hkArrayBase1417d37b0<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(DAT_14382a4c8, n); }
};

template class hkArray1417d37b0<Element1417d37b0>;
}   // namespace f4m_1417d37b0

// @f4 0x1417d3820
namespace f4m_1417d3820 {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char DAT_14382a4d0[];

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1417d3820(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4d0, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1417d3820

// @f4 0x1417d3870
namespace f4m_1417d3870 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7200(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* FUN_1417d3870(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(DAT_14382a4d0, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_1417d3870

// @f4 0x1417d38f0
namespace f4m_1417d38f0 {
extern unsigned char DAT_14382a4c8[];
void FUN_1414d7140(__int64, __int64, __int64, int, int);
__int64 FUN_1417c8d30(__int64);
__int64 FUN_1417c8d70(__int64, __int64);
__int64 FUN_1417c8e20(__int64, __int64);
void FUN_1417c90b0(__int64, __int64, __int64);

void FUN_1417d38f0(__int64 a0, __int64 a1)
{
    unsigned char valid;
    unsigned int cap = *(unsigned int*)((char*)a1 + 12) & (unsigned int)0x3fffffff;
    unsigned int rsrv = *(unsigned int*)((char*)a0 + 16);
    if ((int)cap < (int)rsrv) {
        unsigned int doubled = cap + cap;
        if ((int)rsrv < (int)doubled) {
            rsrv = doubled;
        }
        FUN_1414d7140((__int64)&valid, (__int64)DAT_14382a4c8, a1, (int)rsrv, 8);
    }
    __int64 map = a0 + 8;
    __int64 iter = FUN_1417c8d30(map);
    FUN_1417c90b0(map, (__int64)&valid, iter);
    if (valid != 0) {
        do {
            __int64 value = FUN_1417c8e20(map, iter);
            __int64* data = *(__int64**)a1;
            int index = *(int*)((char*)a1 + 8);
            data[index] = value;
            ++*(int*)((char*)a1 + 8);
            iter = FUN_1417c8d70(map, iter);
            FUN_1417c90b0(map, (__int64)&valid, iter);
        } while (valid != 0);
    }
    return;
}
}   // namespace f4m_1417d38f0

// @f4 0x1417d39b0
namespace f4m_1417d39b0 {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;
class hkStridedBasicArray;
class hkDataWorld;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void FUN_1417d34b0(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    FUN_1417d34b0(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataWorld* getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const { return 0; }
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
    virtual const hkReal* asVec(int index) const { return 0; }
    virtual void setVec(int index, const hkReal* val) {}
    virtual const char* asString(int index) const { return 0; }
    virtual void setString(int index, const char* val) {}
    virtual hkReal asReal(int index) const { return (hkReal)0; }
    virtual void setReal(int index, hkReal val) {}
    virtual int asInt(int index) const { return 0; }
    virtual void setInt(int index, int val) {}
    virtual hkInt64 asInt64(int index) const { return 0; }
    virtual void setInt64(int index, hkInt64 val) {}
    virtual hkDataObjectImpl* asObject(int index) const { return 0; }
};

class hkDataObjectDict : public hkDataObjectImpl
{
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);
    void findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* FUN_141654fb0(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = FUN_141654fb0(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex and
// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at these addresses).
int FUN_1417d4140(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);
int FUN_1417d4150(const hkDataWorldDict::ObjectTracker::ObjectsFromClassMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const
{
    hkDataClassDict* c = findTrackedClass(className);
    if (c)
    {
        for (int i = FUN_1417d4150(&m_objectsFromClass, c); i != -1; i = m_objectsFromClass.getNextIndex(i))
        {
            objectsOut.pushBack(m_objectsFromClass.getValue(i));
        }
        if (addStructs)
        {
            ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
            if (map && map->getSize() > 0)
            {
                ArrayMap::Iterator iter = map->getIterator();
                for (; map->isValid(iter); iter = map->getNext(iter))
                {
                    hkDataArrayImpl* a = map->getKey(iter);

                    for (int j = 0; j < a->getSize(); ++j)
                    {
                        objectsOut.pushBack(a->asObject(j));
                    }
                }
            }
        }
        if (baseClass)
        {
            for (int i = FUN_1417d4140(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
                findTrackedObjectsByBase(m_derivedFromParent.getValue(i)->getName(), baseClass, addStructs, objectsOut);
            }
        }
    }
}
}   // namespace f4m_1417d39b0

// @f4 0x1417d3c30
namespace f4m_1417d3c30 {
void FUN_1417d3c30(int64_t argument1,int64_t *argument2)



{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  int64_t value4;

  int64_t value5;

  

  value1 = *argument2 + (int64_t)(int)argument2[1] * 8;

  for (value2 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x20); value2 != 0;

      value2 = *(int64_t *)(value2 + 0x28)) {

    value5 = (int64_t)*(int *)(value2 + 0x48);

    value4 = *(int64_t *)(value2 + 0x40);

    value1 = value1 + value5 * -8;

    value3 = 0;

    if (0 < value5) {

      do {

        *(int64_t *)(value1 + value3 * 8) = value4;

        value3 = value3 + 1;

        value4 = value4 + 0x20;

      } while (value3 < value5);

    }

  }

  return;

}
}   // namespace f4m_1417d3c30

// @f4 0x1417d3c90
namespace f4m_1417d3c90 {
void FUN_1417d3c90(int64_t argument1,int64_t *argument2)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;
  int64_t value4;
  int64_t value5;

  value1 = *argument2 + (int64_t)(int)argument2[1] * 8;
  for (value2 = *(int64_t *)(argument1 + 0x10); value2 != 0; value2 = *(int64_t *)(value2 + 0x28)) {
    value5 = (int64_t)*(int *)(value2 + 0x48);
    value4 = *(int64_t *)(value2 + 0x40);
    value1 = value1 + value5 * -8;
    value3 = 0;
    if (0 < value5) {
      do {
        *(int64_t *)(value1 + value3 * 8) = value4;
        value3 = value3 + 1;
        value4 = value4 + 0x20;
      } while (value3 < value5);
    }
  }
  return;
}
}   // namespace f4m_1417d3c90

// @f4 0x1417d3cf0
namespace f4m_1417d3cf0 {
struct Record_1417d3cf0
{
    uint64_t unk00;                
    void* owner;                   
    uint64_t unk10;                
    uint64_t unk18;                
};

struct Node_1417d3cf0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
    Node_1417d3cf0* next;          
    uint64_t unk30;                
    uint64_t unk38;                
    Record_1417d3cf0* records;     
    int32_t count;                 
};

struct Context_1417d3cf0
{
    Record_1417d3cf0* records;     
    int32_t index;                 
};

void FUN_1417d3cf0(Node_1417d3cf0* head, Context_1417d3cf0* context)
{
    Record_1417d3cf0* dest = context->records + context->index;
    Node_1417d3cf0* current = head;
    while (current != 0)
    {
        int32_t count = current->count;
        Record_1417d3cf0* source = current->records;
        dest -= count;
        for (int32_t i = 0; i < count; ++i)
        {
            dest[i].unk00 = source[i].unk00;
            dest[i].owner = head;
            dest[i].unk10 = source[i].unk10;
            dest[i].unk18 = source[i].unk18;
        }
        current = current->next;
    }
}
}   // namespace f4m_1417d3cf0

// @f4 0x1417d3d80
namespace f4m_1417d3d80 {
// src: reasoned - chained pointer 0x20 -> 0x18
void* FUN_1417d3d80(void* self)
{
    void* inner = *(void**)((char*)self + 0x20);
    return *(void**)((char*)inner + 0x18);
}
}   // namespace f4m_1417d3d80

// @f4 0x1417d3d90
namespace f4m_1417d3d90 {
struct Inner1417d3d90 {
    uint8_t unk00[0x18];
    void *value;             // 0x18
};

struct Self1417d3d90 {
    uint8_t unk00[0x20];
    Inner1417d3d90 *inner;   // 0x20
};

void *FUN_1417d3d90(Self1417d3d90 *self)
{
    return self->inner->value;
}
}   // namespace f4m_1417d3d90

// @f4 0x1417d3da0
namespace f4m_1417d3da0 {
// FUN_1417d3da0: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner_1417d3da0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3da0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1417d3da0* inner;  // 20

    void* FUN_1417d3da0();
};

void* Object_1417d3da0::FUN_1417d3da0()
{
    return inner->value;
}
}   // namespace f4m_1417d3da0

// @f4 0x1417d3db0
namespace f4m_1417d3db0 {
// FUN_1417d3db0: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner_1417d3db0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3db0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1417d3db0* inner;  // 20

    void* FUN_1417d3db0();
};

void* Object_1417d3db0::FUN_1417d3db0()
{
    return inner->value;
}
}   // namespace f4m_1417d3db0

// @f4 0x1417d3dc0
namespace f4m_1417d3dc0 {
// FUN_1417d3dc0: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner_1417d3dc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3dc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1417d3dc0* inner;  // 20

    void* FUN_1417d3dc0();
};

void* Object_1417d3dc0::FUN_1417d3dc0()
{
    return inner->value;
}
}   // namespace f4m_1417d3dc0

// @f4 0x1417d3dd0
namespace f4m_1417d3dd0 {
// FUN_1417d3dd0: returns the pointer at +0x18 of the object held at +0x38.
// src: reasoned (name unknown)
struct Inner_1417d3dd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3dd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    Inner_1417d3dd0* inner;  // 38

    void* FUN_1417d3dd0();
};

void* Object_1417d3dd0::FUN_1417d3dd0()
{
    return inner->value;
}
}   // namespace f4m_1417d3dd0

// @f4 0x1417d3de0
namespace f4m_1417d3de0 {
// FUN_1417d3de0: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct Inner_1417d3de0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3de0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1417d3de0* inner;  // 20

    void* FUN_1417d3de0();
};

void* Object_1417d3de0::FUN_1417d3de0()
{
    return inner->value;
}
}   // namespace f4m_1417d3de0

// @f4 0x1417d3df0
namespace f4m_1417d3df0 {
// FUN_1417d3df0: returns the pointer at +0x18 of the object held at +0x10.
// src: reasoned (name unknown)
struct Inner_1417d3df0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

struct Object_1417d3df0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1417d3df0* inner;  // 10

    void* FUN_1417d3df0();
};

void* Object_1417d3df0::FUN_1417d3df0()
{
    return inner->value;
}
}   // namespace f4m_1417d3df0

// @f4 0x1417d3e00
namespace f4m_1417d3e00 {
// src: REASONED follows the stored pointers and returns the final field.
uint64_t ReadNestedQwordAt10And10And18(const void* const* fields) {
    const void* const* level1 = static_cast<const void* const*>(fields[2]);
    const uint64_t* level2 = static_cast<const uint64_t*>(level1[2]);
    return level2[3];
}
}   // namespace f4m_1417d3e00

// @f4 0x1417d3e10
namespace f4m_1417d3e10 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e10(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e10

// @f4 0x1417d3e20
namespace f4m_1417d3e20 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e20(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e20

// @f4 0x1417d3e30
namespace f4m_1417d3e30 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e30(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e30

// @f4 0x1417d3e40
namespace f4m_1417d3e40 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e40(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e40

// @f4 0x1417d3e50
namespace f4m_1417d3e50 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e50(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e50

// @f4 0x1417d3e60
namespace f4m_1417d3e60 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e60(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e60

// @f4 0x1417d3e70
namespace f4m_1417d3e70 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e70(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e70

// @f4 0x1417d3e80
namespace f4m_1417d3e80 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e80(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e80

// @f4 0x1417d3e90
namespace f4m_1417d3e90 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3e90(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3e90

// @f4 0x1417d3ea0
namespace f4m_1417d3ea0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3ea0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3ea0

// @f4 0x1417d3eb0
namespace f4m_1417d3eb0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3eb0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3eb0

// @f4 0x1417d3ec0
namespace f4m_1417d3ec0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3ec0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3ec0

// @f4 0x1417d3ed0
namespace f4m_1417d3ed0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3ed0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3ed0

// @f4 0x1417d3ee0
namespace f4m_1417d3ee0 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t FUN_1417d3ee0(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace f4m_1417d3ee0

// @f4 0x1417d3ef0
namespace f4m_1417d3ef0 {
class ByteArrayImplementation;

int FUN_1417d3ef0(const ByteArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3ef0

// @f4 0x1417d3f00
namespace f4m_1417d3f00 {
class RealArrayImplementation;

int FUN_1417d3f00(const RealArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3f00

// @f4 0x1417d3f10
namespace f4m_1417d3f10 {
class CstringArrayImplementation;

int FUN_1417d3f10(const CstringArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3f10

// @f4 0x1417d3f20
namespace f4m_1417d3f20 {
class ArrayArrayImplementation;

int FUN_1417d3f20(const ArrayArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3f20

// @f4 0x1417d3f30
namespace f4m_1417d3f30 {
class PointerArrayImplementation;

int FUN_1417d3f30(const PointerArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3f30

// @f4 0x1417d3f40
namespace f4m_1417d3f40 {
// Tuple metadata returned by the slot-1 accessor.  src: RTTI
struct TupleHeader {
    uint32_t elementCount;   // 6 selects the handled case
};

// Explicit callback table; the accept entry lives at offset 0x50.  src: RTTI
struct CallbackTable {
    void* slot00;
    void* slot01;
    void* slot02;
    void* slot03;
    void* slot04;
    void* slot05;
    void* slot06;
    void* slot07;
    void* slot08;
    void* slot09;
    void* (*accept)(void* self, void* value);
};

// A consumer whose first member points at its callback table.  src: RTTI
struct TupleConsumer {
    CallbackTable* callbacks;
};

// ArrayOfTuplesImplementation, virtual function slot 6.  src: RTTI
class ArrayOfTuplesImplementation {
public:
    virtual void* slot0();
    virtual TupleHeader* slot1();
    virtual void* slot2();
    virtual void* slot3();
    virtual void* slot4();
    virtual void* slot5();
    void* FUN_1417d3f40();

private:
    void* m_ownedNode;
    TupleConsumer* m_consumer;
};

void* FUN_141935b80(void* tuple, TupleConsumer* consumer);

void* ArrayOfTuplesImplementation::FUN_1417d3f40()
{
    TupleHeader* header = slot1();
    if (header->elementCount == 6) {
        CallbackTable* table = m_consumer->callbacks;
        void* value = FUN_141935b80(header, m_consumer);
        return table->accept(m_consumer, value);
    }
    return nullptr;
}
}   // namespace f4m_1417d3f40

// @f4 0x1417d3f90
namespace f4m_1417d3f90 {
// FUN_1417d3f90: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1417d3f90 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_1417d3f90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1417d3f90* inner;  // 10

    void FUN_1417d3f90();
};

void Object_1417d3f90::FUN_1417d3f90()
{
    inner->Unk06();
}
}   // namespace f4m_1417d3f90

// @f4 0x1417d3fa0
namespace f4m_1417d3fa0 {
class RealArrayView;

int FUN_1417d3fa0(const RealArrayView*)
{
    return 0;
}
}   // namespace f4m_1417d3fa0

// @f4 0x1417d3fb0
namespace f4m_1417d3fb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1417d3fb0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d3fb0

// @f4 0x1417d3fc0
namespace f4m_1417d3fc0 {
class VariableIntArrayImplementation;

int FUN_1417d3fc0(const VariableIntArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3fc0

// @f4 0x1417d3fd0
namespace f4m_1417d3fd0 {
class VecArrayImplementation;

int FUN_1417d3fd0(const VecArrayImplementation*)
{
    return 0;
}
}   // namespace f4m_1417d3fd0

// @f4 0x1417d3fe0
namespace f4m_1417d3fe0 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t FUN_141935b80(uint64_t);

uint64_t FUN_1417d3fe0(int64_t *argument1)

{
  int64_t value1;
  int *destination2;
  uint64_t value3;
  
  destination2 = (int *)(*reinterpret_cast<const StoredCallback1*>((*argument1 + 8)))();
  if (*destination2 == 6) {
    value1 = **(int64_t **)(argument1[2] + 0x10);
    value3 = FUN_141935b80((uint64_t)(destination2));
                    
                    
    value3 = (*reinterpret_cast<const StoredCallback2*>((value1 + 0x50)))((uint64_t)(*(uint64_t *)(argument1[2] + 0x10)), (uint64_t)(value3));
    return value3;
  }
  return 0;
}
}   // namespace f4m_1417d3fe0
