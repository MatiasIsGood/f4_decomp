// src/f4staging/f4blk_1417d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "havok_base.h"

// @f4 0x1417d4030
namespace f4m_1417d4030 {
// FUN_1417d4030: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1417d4030(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417d4030

// @f4 0x1417d4040
namespace f4m_1417d4040 {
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

int hkDataClassDict::getDeclaredMemberIndexByName(const char* nameIn) const
{
    InternedString internedMemberName = intern(nameIn);
    for (int i = 0; i < m_memberInfo.getSize(); ++i)
    {
        if (m_memberInfo[i].m_name == internedMemberName)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace f4m_1417d4040

// @f4 0x1417d4100
namespace f4m_1417d4100 {
void FUN_1417d4100(int64_t argument1,int argument2,uint64_t *argument3)
{
  uint64_t value1;
  uint64_t *value2;

  value2 = (uint64_t *)((int64_t)argument2 * 0x20 + *(int64_t *)(argument1 + 0x40));
  value1 = *value2;
  argument3[1] = argument1;
  *argument3 = value1;
  argument3[2] = value2[2];
  argument3[3] = value2[3];
  return;
}
}   // namespace f4m_1417d4100

// @f4 0x1417d4130
namespace f4m_1417d4130 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int FUN_1417d4130(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1417d4130

// @f4 0x1417d4140
namespace f4m_1417d4140 {
void* FUN_1416dc990(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner_1417d4140 {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; FUN_1416dc990 on the +0x10 member with the whole text (length -1). Name unknown.
void* FUN_1417d4140(Owner_1417d4140* owner, const char* text)
{
    return FUN_1416dc990(owner->text, text, (unsigned long long)-1);
}
}   // namespace f4m_1417d4140

// @f4 0x1417d4150
namespace f4m_1417d4150 {
void* FUN_1416dc990(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner_1417d4150 {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; FUN_1416dc990 on the +0x10 member with the whole text (length -1), a second copy. Name unknown.
void* FUN_1417d4150(Owner_1417d4150* owner, const char* text)
{
    return FUN_1416dc990(owner->text, text, (unsigned long long)-1);
}
}   // namespace f4m_1417d4150

// @f4 0x1417d4160
namespace f4m_1417d4160 {
extern "C" void FUN_1414d7200(void* a, void* b, uint32_t c);
extern "C" char DAT_14382a4d0;

struct Cls_1417d4160 {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint8_t unk10[0x10];
    int32_t index;
};

extern "C" int32_t FUN_1417d4160(Cls_1417d4160* self)
{
    int32_t idx = self->index;
    if (idx != -1) {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        int32_t next = *reinterpret_cast<int32_t*>(base + static_cast<int64_t>(idx) * 16 + 8);
        self->index = next;
        return idx;
    }
    uint32_t size = self->size;
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (size == cap) {
        FUN_1414d7200(&DAT_14382a4d0, self, 0x10);
    }
    ++self->size;
    return static_cast<int32_t>(size);
}
}   // namespace f4m_1417d4160

// @f4 0x1417d41d0
namespace f4m_1417d41d0 {
extern "C" void FUN_1414d7200(void* a, void* b, uint32_t c);
extern "C" char DAT_14382a4d0;

struct Cls_1417d4160 {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint8_t unk10[0x10];
    int32_t index;
};

extern "C" int32_t FUN_1417d41d0(Cls_1417d4160* self)
{
    int32_t idx = self->index;
    if (idx != -1) {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        int32_t next = *reinterpret_cast<int32_t*>(base + static_cast<int64_t>(idx) * 16 + 8);
        self->index = next;
        return idx;
    }
    uint32_t size = self->size;
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (size == cap) {
        FUN_1414d7200(&DAT_14382a4d0, self, 0x10);
    }
    ++self->size;
    return static_cast<int32_t>(size);
}
}   // namespace f4m_1417d41d0

// @f4 0x1417d4240
namespace f4m_1417d4240 {
// src: reasoned; an (object, index) cursor returned by value
struct Cursor_1417d4240 {
    void* object;              // 00
    unsigned long long index;  // 08
};

class Container_1417d4240 {
public:
    Cursor_1417d4240 FUN_1417d4240();
};

// src: reasoned; a cursor at the start of this container. Name unknown.
Cursor_1417d4240 Container_1417d4240::FUN_1417d4240()
{
    Cursor_1417d4240 cursor;
    cursor.object = this;
    cursor.index = 0;
    return cursor;
}
}   // namespace f4m_1417d4240

// @f4 0x1417d4250
namespace f4m_1417d4250 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1417d4250(void* apArg1, Object* apArg2)
{
    apArg2->m0 = apArg1;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1417d4250

// @f4 0x1417d4260
namespace f4m_1417d4260 {
__int64 FUN_1417d4260(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1417d4260

// @f4 0x1417d4270
namespace f4m_1417d4270 {
__int64 FUN_1417d4270(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1417d4270

// @f4 0x1417d4280
namespace f4m_1417d4280 {
struct Object_1417d4280
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1417d4280(const Object_1417d4280* object)
{
    return object->value;
}
}   // namespace f4m_1417d4280

// @f4 0x1417d4290
namespace f4m_1417d4290 {
__int64 FUN_1417d4290(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1417d4290

// @f4 0x1417d42a0
namespace f4m_1417d42a0 {
struct Inner_1417d42a0
{
    uint8_t unk00[0x10];
    void* value; // 0x10
};

struct Object_1417d42a0
{
    void* FUN_1417d42a0() const;

    uint8_t unk00[0x10];
    Inner_1417d42a0* inner; // 0x10
};

// Returns the inner object's value.
void* Object_1417d42a0::FUN_1417d42a0() const
{
    return inner->value;
}
}   // namespace f4m_1417d42a0

// @f4 0x1417d42b0
namespace f4m_1417d42b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int FUN_1417d42b0(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_1417d42b0

// @f4 0x1417d42c0
namespace f4m_1417d42c0 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_1417d42c0(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace f4m_1417d42c0

// @f4 0x1417d42f0
namespace f4m_1417d42f0 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_1417d42f0(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace f4m_1417d42f0

// @f4 0x1417d4320
namespace f4m_1417d4320 {
void FUN_1417c8d30();

void FUN_1417d4320(void)
{
    FUN_1417c8d30();
    return;
}
}   // namespace f4m_1417d4320

// @f4 0x1417d4330
namespace f4m_1417d4330 {
void FUN_1417c8d30();

void FUN_1417d4330(void)
{
    FUN_1417c8d30();
    return;
}
}   // namespace f4m_1417d4330

// @f4 0x1417d4340
namespace f4m_1417d4340 {
void FUN_1417c8d30();

void FUN_1417d4340(void)
{
    FUN_1417c8d30();
    return;
}
}   // namespace f4m_1417d4340

// @f4 0x1417d4350
namespace f4m_1417d4350 {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry_1417d4350 {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array_1417d4350 {
    Entry_1417d4350* entries;  // 00
};

// src: reasoned; the pointer of entry i. Name unknown.
void* FUN_1417d4350(const Array_1417d4350* array, int i)
{
    return array->entries[i].pointer;
}
}   // namespace f4m_1417d4350

// @f4 0x1417d4360
namespace f4m_1417d4360 {
typedef uint64_t hkUlong;

struct hkStringMapOperations
{
    void* m_unused;
};

struct hkContainerHeapAllocator;

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);

    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// hkString::strDup; the allocator argument is not passed at this call site
char* FUN_141654fb0(const char* src);

namespace
{
    struct InternedStringHandle
    {
        const char* m_cachedString;
        bool operator==(const InternedStringHandle& o) const { return m_cachedString == o.m_cachedString; }
    };
}

struct hkDataObjectDictTracker_FUN_1417d4360
{
    char pad0[0x78];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_interned;  // +0x78

    InternedStringHandle intern(const char* s)
    {
        InternedStringHandle h;
        if (s)
        {
            const char* r = (const char*)m_interned.getWithDefault((hkUlong)s, 0);
            if (r == 0)
            {
                r = FUN_141654fb0(s);
                m_interned.insert((hkUlong)r, (hkUlong)r);
            }
            h.m_cachedString = r;
        }
        else
        {
            h.m_cachedString = 0;
        }
        return h;
    }
};

class hkDataWorldDict
{
public:
    char pad0[0x10];
    hkDataObjectDictTracker_FUN_1417d4360* m_tracker;  // +0x10
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
};

class hkDataClassImpl
{
public:
    virtual ~hkDataClassImpl();
    virtual void* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
    virtual bool isSuperClass(const hkDataClassImpl* k) const;
    virtual int getNumDeclaredMembers() const;
    virtual void getDeclaredMemberInfo(int i, void* info) const;
    virtual int getDeclaredMemberIndexByName(const char* name) const;
    virtual int getNumMembers() const;
    virtual void getMemberInfo(int i, void* info) const;
    virtual int getMemberIndexByName(const char* nameIn) const;

    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    T* val() const { return m_pntr; }
    operator T*() const { return m_pntr; }
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo
    {
        InternedStringHandle m_name;
        char pad[0x18];
    };

    virtual int getMemberIndexByName(const char* nameIn) const;

    hkDataWorldDict* m_world;                       // +0x10
    const char* m_name;                             // +0x18
    int m_version;                                  // +0x20
    hkRefPtr<hkDataClassDict> m_parent;             // +0x28
    hkArrayBase<Enum*> m_enums;                     // +0x30
    hkArrayBase<MemberInfo> m_memberInfo;           // +0x40
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;     // +0x50
};

// src: PC_PDB_2019 0x1417d4360
int hkDataClassDict::getMemberIndexByName(const char* nameIn) const
{
    InternedStringHandle name = m_world->m_tracker->intern(nameIn);
    for (const hkDataClassDict* c = this; c != 0; c = c->m_parent)
    {
        for (int i = 0; i < c->m_memberInfo.getSize(); ++i)
        {
            if (c->m_memberInfo[i].m_name == name)
            {
                return i - c->getNumDeclaredMembers() + c->getNumMembers();
            }
        }
    }
    return -1;
}
}   // namespace f4m_1417d4360

// @f4 0x1417d4440
namespace f4m_1417d4440 {
// StructArrayImplementation::Object, virtual function slot 25.  src: RTTI
struct StructArrayObject {
    uint64_t data0;  // 0x00
    uint64_t data1;  // 0x08
    uint64_t data2;  // 0x10
    uint64_t data3;  // 0x18

    void copyInto(const StructArrayObject* src, StructArrayObject* dst) const;
};

// Copy the object's fields into the destination, leaving the second field clear.
void StructArrayObject::copyInto(const StructArrayObject* src, StructArrayObject* dst) const {
    dst->data0 = src->data0;
    dst->data1 = 0;
    dst->data2 = src->data2;
    dst->data3 = src->data3;
}
}   // namespace f4m_1417d4440

// @f4 0x1417d4460
namespace f4m_1417d4460 {
// src: PC_PDB_2019 0x1417d4460

struct hkDataClass_MemberInfo
{
    const char* m_name;
    const void* m_owner;
    void* m_type;
    const void* m_valuePtr;
};

struct hkMemberInfoArray
{
    hkDataClass_MemberInfo* m_data;
    int m_size;
    int m_capacity;
};

struct hkDataClassDict;

struct hkDataClassImplVTable
{
    void* m_slots[9];
    int (*m_getNumMembers)(const hkDataClassDict*);
};

struct hkDataClassDict
{
    const hkDataClassImplVTable* m_vtable;  // 0
    char m_pad0[32];                        // 8
    hkDataClassDict* m_parent;              // 40
    char m_pad1[16];                        // 48
    hkMemberInfoArray m_memberInfo;         // 64
};

void FUN_1417d4460(const hkDataClassDict* self, int memberIndex, hkDataClass_MemberInfo& info)
{
    int index = memberIndex - self->m_vtable->m_getNumMembers(self);
    const hkDataClassDict* dict = self;
    while (dict)
    {
        index += dict->m_memberInfo.m_size;
        if (index >= 0)
            break;
        dict = dict->m_parent;
    }
    if (!dict)
        return;
    const hkDataClass_MemberInfo& member = dict->m_memberInfo.m_data[index];
    info.m_name = member.m_name;
    info.m_owner = dict;
    info.m_type = member.m_type;
    info.m_valuePtr = member.m_valuePtr;
}
}   // namespace f4m_1417d4460

// @f4 0x1417d44e0
namespace f4m_1417d44e0 {
void FUN_1417d44e0(uint64_t argument1,uint64_t *argument2,uint64_t *argument3)
{
  uint64_t value1;

  value1 = *argument2;
  argument3[1] = 0;
  *argument3 = value1;
  argument3[2] = argument2[2];
  argument3[3] = argument2[3];
  return;
}
}   // namespace f4m_1417d44e0

// @f4 0x1417d45b0
namespace f4m_1417d45b0 {
int FUN_1417d45b0()
{
    return 0;
}
}   // namespace f4m_1417d45b0

// @f4 0x1417d45c0
namespace f4m_1417d45c0 {
// src: PC_PDB_2019 (hkDataObjectDict), 48 bytes
class hkDataObjectDict {
public:
    virtual int getMemberIterator() const;
};

// No member iterator is available for the base dictionary.
// src: PC_PDB_2019 0x1417d45c0
int hkDataObjectDict::getMemberIterator() const
{
    return 0;
}
}   // namespace f4m_1417d45c0

// @f4 0x1417d45d0
namespace f4m_1417d45d0 {
// StructArrayImplementation::Object, virtual function slot 8.  src: RTTI
// Reads the first word of the element at the given index.  src: reasoned name
struct StructArrayElement {
    uint64_t value;  // 0x00
    uint64_t unk08;  // 0x08
};

struct StructArrayStorage {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    StructArrayElement* elements;  // 0x10
};

struct StructArrayObject {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    StructArrayStorage* storage;  // 0x10

    uint64_t getElement(int index) const;
};

uint64_t StructArrayObject::getElement(int index) const {
    return storage->elements[index].value;
}
}   // namespace f4m_1417d45d0

// @f4 0x1417d45f0
namespace f4m_1417d45f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct MemberData
{
    char const* m_name;
    uint8_t unknown008[8];
};

struct hkArrayBase
{
    MemberData* m_data;
    uint32_t m_size;
    uint32_t m_capacity;
};

struct hkDataObjectDict
{
    uint8_t unknown000[0x18];
    hkArrayBase m_memberData;
    uint32_t m_createdDuringPatching;
};

char const* FUN_1417d45f0(hkDataObjectDict const* object, int it)
{
    return object->m_memberData.m_data[it].m_name;
}
}   // namespace f4m_1417d45f0

// @f4 0x1417d4600
namespace f4m_1417d4600 {
struct StructInstance;

struct ArrayElement
{
    StructInstance* value;
    uint64_t metadata;
};

struct StructArrayStorage
{
    uint64_t size;
    uint64_t capacity;
    const ArrayElement* entries;
};

struct ElementHandle;

struct StructArrayObject
{
    const void* dispatch;
    uint64_t arrayType;
    const StructArrayStorage* storage;

    ElementHandle FUN_1417d4600(int32_t index) const;
};

struct ElementHandle
{
    const StructArrayObject* owner;
    StructInstance* value;
};

ElementHandle StructArrayObject::FUN_1417d4600(int32_t index) const
{
    ElementHandle result = { this, storage->entries[index].value };
    return result;
}
}   // namespace f4m_1417d4600

// @f4 0x1417d4620
namespace f4m_1417d4620 {
struct Pair {
    void* first;
    void* second;
};

struct Owner {
    char m_space[0x18];
    void** m_table;
    Pair FUN_1417d4620(int index);
};

Pair Owner::FUN_1417d4620(int index) {
    Pair result = {this, m_table[index * 2]};
    return result;
}
}   // namespace f4m_1417d4620

// @f4 0x1417d4640
namespace f4m_1417d4640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_1417d4640(Object* apArg1)
{
    return apArg1->m18->m10;
}
}   // namespace f4m_1417d4640

// @f4 0x1417d4650
namespace f4m_1417d4650 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_1417d4650(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_1417d4650

// @f4 0x1417d4690
namespace f4m_1417d4690 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_1417d4690(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_1417d4690

// @f4 0x1417d46d0
namespace f4m_1417d46d0 {
void FUN_1417c8d70();

void FUN_1417d46d0(void)
{
    FUN_1417c8d70();
    return;
}
}   // namespace f4m_1417d46d0

// @f4 0x1417d46e0
namespace f4m_1417d46e0 {
void FUN_1417c8d70();

void FUN_1417d46e0(void)
{
    FUN_1417c8d70();
    return;
}
}   // namespace f4m_1417d46e0

// @f4 0x1417d46f0
namespace f4m_1417d46f0 {
void FUN_1417c8d70();

void FUN_1417d46f0(void)
{
    FUN_1417c8d70();
    return;
}
}   // namespace f4m_1417d46f0

// @f4 0x1417d4700
namespace f4m_1417d4700 {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry_1417d4700 {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array_1417d4700 {
    Entry_1417d4700* entries;  // 00
};

// src: reasoned; the 32-bit value of entry i. Name unknown.
unsigned int FUN_1417d4700(const Array_1417d4700* array, int i)
{
    return array->entries[i].value;
}
}   // namespace f4m_1417d4700

// @f4 0x1417d4710
namespace f4m_1417d4710 {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry_1417d4710 {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array_1417d4710 {
    Entry_1417d4710* entries;  // 00
};

// src: reasoned; the 32-bit value of entry i, a second accessor. Name unknown.
unsigned int FUN_1417d4710(const Array_1417d4710* array, int i)
{
    return array->entries[i].value;
}
}   // namespace f4m_1417d4710

// @f4 0x1417d4720
namespace f4m_1417d4720 {
unsigned int FUN_1417d4720(const void* context, unsigned int value)
{
    return value + 1;
}
}   // namespace f4m_1417d4720

// @f4 0x1417d4730
namespace f4m_1417d4730 {
// src: PC_PDB_2019 0x1417d4730  StructArrayImplementation::Object::getNextMember
struct Object
{
    void** vtbl;              // 0x00
    int getNextMember(int it) const;
};

int Object::getNextMember(int it) const
{
    return it + 1;
}
}   // namespace f4m_1417d4730

// @f4 0x1417d4740
namespace f4m_1417d4740 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void FUN_1417d4740(Object* apArg1)
{
    apArg1->m0->vf6();
}
}   // namespace f4m_1417d4740

// @f4 0x1417d4750
namespace f4m_1417d4750 {
// src: PC_PDB_2019 0x1417d4750  virtual int hkDataClassDict::getNumDeclaredMembers() const
struct FUN_1417d4750
{
    uint8_t pad0[0x48];   // 0x00
    int value;                // 0x48
    int get() const;
};

int FUN_1417d4750::get() const
{
    return value;
}
}   // namespace f4m_1417d4750

// @f4 0x1417d4760
namespace f4m_1417d4760 {
struct Node_1417d4760 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node_1417d4760* next;   
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t value;         
};

uint32_t FUN_1417d4760(Node_1417d4760* node)
{
    Node_1417d4760* child = node->next;
    uint32_t total = node->value;
    while (child)
    {
        total += child->value;
        child = child->next;
    }
    return total;
}
}   // namespace f4m_1417d4760

// @f4 0x1417d4780
namespace f4m_1417d4780 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1417d4780();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1417d4780()
{
    return form;
}
}   // namespace f4m_1417d4780

// @f4 0x1417d4790
namespace f4m_1417d4790 {
class hkDataClassImpl;

class hkDataClass {
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClass getParent() const;

private:
    hkDataClassImpl* m_impl;   // +0x00
};

class hkDataClassImpl {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();

    virtual hkDataClassImpl* getParent() const;   // slot 4
};

// src: PC_PDB_2019 0x1417d4790
hkDataClass hkDataClass::getParent() const
{
    return hkDataClass(m_impl->getParent());
}
}   // namespace f4m_1417d4790

// @f4 0x1417d47b0
namespace f4m_1417d47b0 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_1417d47b0(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1417d47b0

// @f4 0x1417d47c0
namespace f4m_1417d47c0 {
struct Object_1417d47c0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_1417d47c0(const Object_1417d47c0* object)
{
    return object->value;
}
}   // namespace f4m_1417d47c0

// @f4 0x1417d47d0
namespace f4m_1417d47d0 {
struct Object_1417d47d0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_1417d47d0(const Object_1417d47d0* object)
{
    return object->value;
}
}   // namespace f4m_1417d47d0

// @f4 0x1417d47e0
namespace f4m_1417d47e0 {
struct Object_1417d47e0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_1417d47e0(const Object_1417d47e0* object)
{
    return object->value;
}
}   // namespace f4m_1417d47e0

// @f4 0x1417d47f0
namespace f4m_1417d47f0 {
struct Object_1417d47f0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_1417d47f0(const Object_1417d47f0* object)
{
    return object->value;
}
}   // namespace f4m_1417d47f0

// @f4 0x1417d4800
namespace f4m_1417d4800 {
struct Object_1417d4800
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_1417d4800(const Object_1417d4800* object)
{
    return object->value;
}
}   // namespace f4m_1417d4800

// @f4 0x1417d4810
namespace f4m_1417d4810 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d4810(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4810

// @f4 0x1417d4820
namespace f4m_1417d4820 {
struct Object_1417d4820
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_1417d4820(const Object_1417d4820* object)
{
    return object->value;
}
}   // namespace f4m_1417d4820

// @f4 0x1417d4830
namespace f4m_1417d4830 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d4830(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4830

// @f4 0x1417d4840
namespace f4m_1417d4840 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d4840(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4840

// @f4 0x1417d4850
namespace f4m_1417d4850 {
struct Object_1417d4850
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_1417d4850(const Object_1417d4850* object)
{
    return object->value;
}
}   // namespace f4m_1417d4850

// @f4 0x1417d4860
namespace f4m_1417d4860 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d4860(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4860

// @f4 0x1417d4870
namespace f4m_1417d4870 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d4870(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4870

// @f4 0x1417d4880
namespace f4m_1417d4880 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d4880(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d4880

// @f4 0x1417d4890
namespace f4m_1417d4890 {
struct Object_1417d4890
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_1417d4890(const Object_1417d4890* object)
{
    return object->value;
}
}   // namespace f4m_1417d4890

// @f4 0x1417d48a0
namespace f4m_1417d48a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d48a0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d48a0

// @f4 0x1417d48b0
namespace f4m_1417d48b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d48b0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d48b0

// @f4 0x1417d48c0
namespace f4m_1417d48c0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d48c0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d48c0

// @f4 0x1417d48d0
namespace f4m_1417d48d0 {
struct Object_1417d48d0
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_1417d48d0(const Object_1417d48d0* object)
{
    return object->value;
}
}   // namespace f4m_1417d48d0

// @f4 0x1417d48e0
namespace f4m_1417d48e0 {
// Object whose flags word lives at offset 8.
struct Unk1417d48e0 {
    void* unk00;
    uint32_t unk08;
};

// Returns the flags word with the top bit cleared.
uint32_t FUN_1417d48e0(Unk1417d48e0* obj) {
    return obj->unk08 & ~(1u << 31);
}
}   // namespace f4m_1417d48e0

// @f4 0x1417d48f0
namespace f4m_1417d48f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1417d48f0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1417d48f0

// @f4 0x1417d4900
namespace f4m_1417d4900 {
class Source_1417d4900 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual int Slot05();
};

// src: reasoned layout from this function
struct View_1417d4900 {
    void* unk00;               // 00
    void* unk08;               // 08
    void* unk10;               // 10
    Source_1417d4900* source;  // 18
    int stride;                // 20
};

// src: reasoned; the source slot 5 size divided by the stride (an element count). Name unknown.
int FUN_1417d4900(const View_1417d4900* view)
{
    return view->source->Slot05() / view->stride;
}
}   // namespace f4m_1417d4900

// @f4 0x1417d4920
namespace f4m_1417d4920 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int FUN_1417d4920(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace f4m_1417d4920

// @f4 0x1417d4930
namespace f4m_1417d4930 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_1417d4930(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_1417d4930

// @f4 0x1417d4940
namespace f4m_1417d4940 {
// src: reasoned layout from this function
struct View_1417d4940 {
    char unk00[0x18];
    int kind;          // 18
    int unk1c;         // 1c
    void* unk20;       // 20
    int first;         // 28
    int unk2c;         // 2c
    void* unk30;       // 30
    int second;        // 38
};

// src: reasoned; the value that goes with the kind (0: +0x28, 1: +0x38, otherwise 0). Name unknown.
int FUN_1417d4940(const View_1417d4940* view)
{
    switch (view->kind) {
    case 0:
        return view->first;
    case 1:
        return view->second;
    }
    return 0;
}
}   // namespace f4m_1417d4940

// @f4 0x1417d4960
namespace f4m_1417d4960 {
int FUN_141935b60(void* format);

// src: reasoned layout from this function
struct View_1417d4960 {
    char unk00[0x18];
    int size;         // 18
    int unk1c;        // 1c
    void* unk20;      // 20
    void* format;     // 28
};

// src: reasoned; the size divided by FUN_141935b60 of the format (an element count). Name unknown.
int FUN_1417d4960(const View_1417d4960* view)
{
    int size = view->size;
    return size / FUN_141935b60(view->format);
}
}   // namespace f4m_1417d4960

// @f4 0x1417d4980
namespace f4m_1417d4980 {
int FUN_141935b60(void* format);

class Source_1417d4980 {
public:
    virtual void Slot00();
    virtual void* Slot01();
};

struct View_1417d4980 {
    void* unk00;               // 00
    void* unk08;               // 08
    Source_1417d4980* source;  // 10
};

// src: reasoned; FUN_141935b60 of the source slot 1 result. Name unknown.
int FUN_1417d4980(const View_1417d4980* view)
{
    return FUN_141935b60(view->source->Slot01());
}
}   // namespace f4m_1417d4980

// @f4 0x1417d4a20
namespace f4m_1417d4a20 {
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
    void getTrackedStructArrays(hkDataClassDict* c, hkBool32 baseClass, hkArray<hkDataArrayImpl*>::Temp& arraysOut);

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

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex (the shared map has no name at this address).
int FUN_1417d4140(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::getTrackedStructArrays(hkDataClassDict* c, hkBool32 baseClass, hkArray<hkDataArrayImpl*>::Temp& arraysOut)
{
    {
        ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
        if (map && map->getSize() > 0)
        {
            hkDataArrayImpl** dst = arraysOut.expandBy(map->getSize());
            ArrayMap::Iterator iter = map->getIterator();
            for (; map->isValid(iter); iter = map->getNext(iter))
            {
                *dst++ = map->getKey(iter);
            }
        }
    }

    if (baseClass)
    {
        for (int i = FUN_1417d4140(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
        {
            getTrackedStructArrays(m_derivedFromParent.getValue(i), baseClass, arraysOut);
        }
    }
}
}   // namespace f4m_1417d4a20

// @f4 0x1417d4b90
namespace f4m_1417d4b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1417d4b90(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4b90

// @f4 0x1417d4ba0
namespace f4m_1417d4ba0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1417d4ba0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4ba0

// @f4 0x1417d4bb0
namespace f4m_1417d4bb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1417d4bb0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4bb0

// @f4 0x1417d4bc0
namespace f4m_1417d4bc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1417d4bc0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4bc0

// @f4 0x1417d4bd0
namespace f4m_1417d4bd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1417d4bd0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4bd0

// @f4 0x1417d4be0
namespace f4m_1417d4be0 {
void* FUN_141936920(void* target, void* source, int value);

class Source_1417d4be0 {
public:
    virtual void Slot00();
    virtual void* Slot01();
};

class Target_1417d4be0 {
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
    virtual void* Slot12();
};

struct View_1417d4be0 {
    void* unk00;                 // 00
    void* unk08;                 // 08
    Target_1417d4be0* target;    // 10
    Source_1417d4be0* source;    // 18
    int value;                   // 20
};

// src: reasoned; FUN_141936920 on the target slot 12 result with the source slot 1 result and the +0x20 value. Name unknown.
void* FUN_1417d4be0(const View_1417d4be0* view)
{
    void* source = view->source->Slot01();
    return FUN_141936920(view->target->Slot12(), source, view->value);
}
}   // namespace f4m_1417d4be0

// @f4 0x1417d4c20
namespace f4m_1417d4c20 {
// src: reasoned; the record slot 12 returns keeps its value at +0x30
struct Record_1417d4c20 {
    char unk00[0x30];
    void* value;  // 30
};

class Source_1417d4c20 {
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
    virtual Record_1417d4c20* Slot12();
};

struct View_1417d4c20 {
    void* unk00;               // 00
    void* unk08;               // 08
    Source_1417d4c20* source;  // 10
};

// src: reasoned; the +0x30 value of the record the source slot 12 returns. Name unknown.
void* FUN_1417d4c20(const View_1417d4c20* view)
{
    return view->source->Slot12()->value;
}
}   // namespace f4m_1417d4c20

// @f4 0x1417d4c40
namespace f4m_1417d4c40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1417d4c40(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4c40

// @f4 0x1417d4c50
namespace f4m_1417d4c50 {
struct Inner_1417d4c50
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct Object_1417d4c50
{
    void* FUN_1417d4c50() const;

    uint8_t unk00[0x10];
    Inner_1417d4c50* inner; // 0x10
};

// Returns the inner object's value.
void* Object_1417d4c50::FUN_1417d4c50() const
{
    return inner->value;
}
}   // namespace f4m_1417d4c50

// @f4 0x1417d4c60
namespace f4m_1417d4c60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_1417d4c60(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1417d4c60

// @f4 0x1417d4c70
namespace f4m_1417d4c70 {
// src: RTTI (ArrayOfTuplesImplementation::View, virtual function slot 1)

namespace ArrayOfTuplesImplementation {

// The tuple-array accessor held by a View.  Its second virtual slot returns
// the array object.  src: RTTI
class TupleArrayAccess {
public:
    virtual void* First() = 0;
    virtual void* GetArray() = 0;
};

// Header of a tuple array: the element store is kept at +8.  src: RTTI
struct TupleArray {
    char reserved[8];
    void* storage;
};

class View {
public:
    void* GetStorage();

private:
    char reserved[0x10];
    TupleArrayAccess* access;
};

void* View::GetStorage() {
    TupleArray* const array = static_cast<TupleArray*>(access->GetArray());
    return array->storage;
}

} // namespace ArrayOfTuplesImplementation
}   // namespace f4m_1417d4c70

// @f4 0x1417d4c90
namespace f4m_1417d4c90 {
// src: PC_PDB_2019 0x1417d4c90
class hkTypeManager;
class hkDataWorldDict {
public:
    virtual class hkTypeManager & getTypeManager();
};

class hkTypeManager & hkDataWorldDict::getTypeManager()
{
    return *reinterpret_cast<class hkTypeManager*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace f4m_1417d4c90

// @f4 0x1417d4ca0
namespace f4m_1417d4ca0 {
// src: reasoned layout: a flag at +0x18
struct View_1417d4ca0 {
    char unk00[0x18];
    int wide;  // 18
};

// src: reasoned; 8 when the flag is set, else 4 (an element size). Name unknown.
int FUN_1417d4ca0(const View_1417d4ca0* view)
{
    return view->wide == 0 ? 4 : 8;
}
}   // namespace f4m_1417d4ca0

// @f4 0x1417d4cc0
namespace f4m_1417d4cc0 {
class hkDataArrayImpl
{
public:
    virtual int getUnderlyingIntegerSize() const;
};

// src: PC_PDB_2019 0x1417d4cc0
int hkDataArrayImpl::getUnderlyingIntegerSize() const
{
    return 0;
}
}   // namespace f4m_1417d4cc0

// @f4 0x1417d4cd0
namespace f4m_1417d4cd0 {
struct MapStorage
{
    uint8_t unknown000[0x8];
    int32_t value;
    uint8_t unknown00c[0x4];
};

struct PointerMap
{
    MapStorage* storage;
};

int32_t FUN_1417d4cd0(const PointerMap* object, int32_t index)
{
    return object->storage[index].value;
}
}   // namespace f4m_1417d4cd0

// @f4 0x1417d4ce0
namespace f4m_1417d4ce0 {
struct Table_1417d4ce0
{
    void** entries;   
};

void* FUN_1417d4ce0(Table_1417d4ce0* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace f4m_1417d4ce0

// @f4 0x1417d4cf0
namespace f4m_1417d4cf0 {
struct Table_1417d4cf0
{
    void* data;
};

void* FUN_1417d4cf0(Table_1417d4cf0* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_1417d4cf0

// @f4 0x1417d4d00
namespace f4m_1417d4d00 {
struct Table_1417d4d00
{
    void* data;
};

void* FUN_1417d4d00(Table_1417d4d00* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_1417d4d00

// @f4 0x1417d4d10
namespace f4m_1417d4d10 {
void FUN_1417c8e20();

void FUN_1417d4d10(void)
{
    FUN_1417c8e20();
    return;
}
}   // namespace f4m_1417d4d10

// @f4 0x1417d4d20
namespace f4m_1417d4d20 {
void FUN_1417c8e20();

void FUN_1417d4d20(void)
{
    FUN_1417c8e20();
    return;
}
}   // namespace f4m_1417d4d20

// @f4 0x1417d4d30
namespace f4m_1417d4d30 {
void FUN_1417c8e20();

void FUN_1417d4d30(void)
{
    FUN_1417c8e20();
    return;
}
}   // namespace f4m_1417d4d30

// @f4 0x1417d4d40
namespace f4m_1417d4d40 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_1417d4d40(Object* apArg1)
{
    apArg1->m0->vf3();
}
}   // namespace f4m_1417d4d40

// @f4 0x1417d4d50
namespace f4m_1417d4d50 {
// src: PC_PDB_2019 0x1417d4d50  virtual int hkDataClassDict::getVersion() const
struct FUN_1417d4d50
{
    uint8_t pad0[0x20];   // 0x00
    int value;                // 0x20
    int get() const;
};

int FUN_1417d4d50::get() const
{
    return value;
}
}   // namespace f4m_1417d4d50

// @f4 0x1417d4d60
namespace f4m_1417d4d60 {
void FUN_1416dc990(void* a, void* b, int64_t value);

// Forwards with the value widened.
void FUN_1417d4d60(void* a, void* b, int32_t value)
{
    FUN_1416dc990(a, b, value);
}
}   // namespace f4m_1417d4d60

// @f4 0x1417d4d70
namespace f4m_1417d4d70 {
void FUN_1416dc990();

void FUN_1417d4d70(void)
{
    FUN_1416dc990();
    return;
}
}   // namespace f4m_1417d4d70

// @f4 0x1417d4d80
namespace f4m_1417d4d80 {
void FUN_1417c8e30();

void FUN_1417d4d80(void)
{
    FUN_1417c8e30();
    return;
}
}   // namespace f4m_1417d4d80

// @f4 0x1417d4d90
namespace f4m_1417d4d90 {
void FUN_1417c8e30();

void FUN_1417d4d90(void)
{
    FUN_1417c8e30();
    return;
}
}   // namespace f4m_1417d4d90

// @f4 0x1417d4da0
namespace f4m_1417d4da0 {
// src: PC_PDB_2019 0x1417d4da0
class hkDataClassDict;
struct hkStringMapOperations;

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
};

template <typename Value, typename Allocator>
class hkStringMap
{
public:
    Value getWithDefault(const char* key, Value def) const;

private:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 0x1417d4da0
template <>
hkDataClassDict* hkStringMap<hkDataClassDict*, hkContainerHeapAllocator>::getWithDefault(
    const char* key, hkDataClassDict* def) const
{
    return reinterpret_cast<hkDataClassDict*>(
        m_map.getWithDefault(reinterpret_cast<hkUlong>(key), reinterpret_cast<hkUlong>(def)));
}
}   // namespace f4m_1417d4da0

// @f4 0x1417d4db0
namespace f4m_1417d4db0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1417d4db0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4db0

// @f4 0x1417d4dc0
namespace f4m_1417d4dc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1417d4dc0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4dc0

// @f4 0x1417d4dd0
namespace f4m_1417d4dd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1417d4dd0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4dd0

// @f4 0x1417d4de0
namespace f4m_1417d4de0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1417d4de0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4de0

// @f4 0x1417d4df0
namespace f4m_1417d4df0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1417d4df0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4df0

// @f4 0x1417d4e00
namespace f4m_1417d4e00 {
struct StructArrayStorage;

struct StructArrayObject {
    const void* dispatch;
    uint64_t arrayType;
    const StructArrayStorage* storage;

    const StructArrayStorage* FUN_1417d4e00() const;
};

const StructArrayStorage* StructArrayObject::FUN_1417d4e00() const
{
    return storage;
}
}   // namespace f4m_1417d4e00

// @f4 0x1417d4e10
namespace f4m_1417d4e10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1417d4e10(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1417d4e10

// @f4 0x1417d4e20
namespace f4m_1417d4e20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_1417d4e20(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_1417d4e20

// @f4 0x1417d4e30
namespace f4m_1417d4e30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1417d4e30(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1417d4e30

// @f4 0x1417d4e40
namespace f4m_1417d4e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1417d4e40(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1417d4e40

// @f4 0x1417d4e50
namespace f4m_1417d4e50 {
// FUN_1417d4e50: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class Inner_1417d4e50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object_1417d4e50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_1417d4e50* inner;  // 10

    void FUN_1417d4e50();
};

void Object_1417d4e50::FUN_1417d4e50()
{
    inner->Unk07();
}
}   // namespace f4m_1417d4e50

// @f4 0x1417d4e60
namespace f4m_1417d4e60 {
// FUN_1417d4e60: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1417d4e60(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1417d4e60

// @f4 0x1417d4e70
namespace f4m_1417d4e70 {
unsigned __int64 FUN_1417c8ad0(unsigned __int64, unsigned __int64);
void FUN_1417c90b0(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_1417d4e70(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_1417c8ad0(auiArg0, auiArg2);
	FUN_1417c90b0(auiArg0, auiArg1, r0);
	return auiArg1;
}
}   // namespace f4m_1417d4e70

// @f4 0x1417d4eb0
namespace f4m_1417d4eb0 {
struct _hkDataObject_MemberHandle;
struct hkDataObject_Handle;
struct hkDataClass_MemberInfo;
class hkDataObject_Value;
class hkDataClassImpl;
class hkDataArrayImpl;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataObject_Value accessByName(const char* name) = 0;
    virtual unsigned hasMember(const char* name) const = 0;
    virtual int getMemberIterator() const = 0;
    virtual unsigned isValid(int iterator) const = 0;
    virtual int getNextMember(int iterator) const = 0;
    virtual const char* getMemberName(int iterator) const = 0;
    virtual const hkDataObject_Value getMemberValue(int iterator) const = 0;
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle* handle) = 0;
    virtual const char* asString(const _hkDataObject_MemberHandle* handle) = 0;
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
    virtual hkDataObjectImpl* asObject(const _hkDataObject_MemberHandle* handle) = 0;
    virtual const hkReal* asVec(const _hkDataObject_MemberHandle* handle, int size) = 0;
    virtual hkReal asReal(const _hkDataObject_MemberHandle* handle) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkInt64 value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, int value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkReal* value, int size) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkReal value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const char* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataObjectImpl* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value) = 0;
    virtual void getMemberInfo(const _hkDataObject_MemberHandle* handle, hkDataClass_MemberInfo& info) = 0;
    virtual unsigned isSet(const _hkDataObject_MemberHandle* handle) = 0;
    virtual unsigned createdDuringPatching() const = 0;
    virtual void destroy() = 0;
    virtual void destroyMember(const char* name) = 0;
    virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle*>& handles) const = 0;
};

namespace
{
struct InternedString
{
    const char* m_string;
};
}

class hkDataArrayImpl : public hkDataRefCounted
{};

struct StructArrayImplementation : hkDataArrayImpl
{
    struct Object : hkDataObjectImpl
    {
        virtual unsigned hasMember(const char* name) const;
        virtual InternedString internString(const char* name) const;

        StructArrayImplementation* m_array;
    };

    struct Member
    {
        InternedString m_name;
        hkDataArrayImpl* m_values;
    };

    hkArrayBase<Member> m_members;
};

// src: PC_PDB_2019 0x1417d4eb0
unsigned StructArrayImplementation::Object::hasMember(const char* name) const
{
    const InternedString key = internString(name);
    for (int i = 0; i < m_array->m_members.getSize(); ++i)
    {
        if (key.m_string == m_array->m_members[i].m_name.m_string)
            return 1;
    }
    return 0;
}
}   // namespace f4m_1417d4eb0

// @f4 0x1417d4f10
namespace f4m_1417d4f10 {
struct Inner_1417d4f10
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Middle_1417d4f10
{
    uint64_t unk00;
    uint64_t unk08;
    Inner_1417d4f10* unk10;
};

struct Outer_1417d4f10
{
    uint64_t unk00;
    uint64_t unk08;
    Middle_1417d4f10* unk10;
};

struct Container_1417d4f10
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
    uint64_t unk78;
};

void* FUN_1417c8e30(Container_1417d4f10* container, void* key, void* unused);
void* FUN_141654fb0(void* key);
void FUN_1417c8ee0(Container_1417d4f10* container, void* key, void* value);
void FUN_1417d0c10(Outer_1417d4f10* outer, void* value);

void FUN_1417d4f10(Outer_1417d4f10* outer, void* key)
{
    Middle_1417d4f10* middle = outer->unk10;
    Inner_1417d4f10* inner = middle->unk10;
    Container_1417d4f10* container = (Container_1417d4f10*)inner->unk10;

    void* value;
    if (key != 0)
    {
        value = FUN_1417c8e30((Container_1417d4f10*)((uint8_t*)container + 0x78), key, 0);
        if (value == 0)
        {
            void* created = FUN_141654fb0(key);
            value = created;
            FUN_1417c8ee0((Container_1417d4f10*)((uint8_t*)container + 0x78), created, created);
        }
    }
    else
    {
        value = 0;
    }

    FUN_1417d0c10(outer, value);
}
}   // namespace f4m_1417d4f10

// @f4 0x1417d4ff0
namespace f4m_1417d4ff0 {
struct hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

// Open-addressing pointer map: key -> chain head index.
struct IndexMap {
    void* elem;
    int numElems;
    int hashMod;

    uint64_t FUN_1416dc990(uint64_t key, uint64_t defaultValue) const;
    int FUN_1416dca50(hkMemoryAllocator* allocator, uint64_t key, uint64_t value);
};

// One value in a key's chain; next is the index of the following value or -1.
struct ChainValue {
    uint64_t value;
    int next;
};

// A multi-map: each key owns a linked chain of values stored in one array.
struct MultiMap {
    ChainValue* valueChain;
    int size;
    int capacityAndFlags;
    IndexMap indexMap;
    int freeChainStart;

    int FUN_1417d4160();
    int FUN_1417d4ff0(uint64_t key, const uint64_t& value);
};

// Adds value to the front of key's chain.
int MultiMap::FUN_1417d4ff0(uint64_t key, const uint64_t& value)
{
    int next = static_cast<int>(indexMap.FUN_1416dc990(key, static_cast<uint64_t>(-1)));
    int index = FUN_1417d4160();
    ChainValue& entry = valueChain[index];
    entry.value = value;
    entry.next = next;
    return indexMap.FUN_1416dca50(&DAT_14382a4d0, key, index);
}
}   // namespace f4m_1417d4ff0
