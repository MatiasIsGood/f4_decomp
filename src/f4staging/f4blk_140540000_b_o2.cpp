// src/f4staging/f4blk_140540000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14054b060
namespace f4m_14054b060 {
extern "C" void FUN_141b41e60(void* self);

struct Cls_14054b060 {
    uint8_t unk00[8];
    uint8_t unk08[0x18];
    void* unk20;
    void* unk28;
    uint8_t unk30[8];
    uint8_t unk38[8];
};

struct RefCounted_14054b060 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14054b060(Cls_14054b060* self)
{
    FUN_141b41e60(&self->unk38);
    void* p28 = self->unk28;
    if (p28 != nullptr) {
        RefCounted_14054b060* rc = static_cast<RefCounted_14054b060*>(p28);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    void* p20 = self->unk20;
    if (p20 != nullptr) {
        RefCounted_14054b060* rc = static_cast<RefCounted_14054b060*>(p20);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    FUN_141b41e60(&self->unk08);
    FUN_141b41e60(self);
}
}   // namespace f4m_14054b060

// @f4 0x14054b0e0
namespace f4m_14054b0e0 {
extern "C" long _InterlockedDecrement(long* value);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Object
{
    RefCounted* refCounted;
    BSFixedString fixedString;
};

void FUN_14054b0e0(Object* object)
{
    object->fixedString.~BSFixedString();
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown000(1);
}
}   // namespace f4m_14054b0e0

// @f4 0x14054b120
namespace f4m_14054b120 {
extern "C" __declspec(dllimport) void* __cdecl FUN_142c17668(void* self);

struct FUN_14054b120_Struct {
    void* unk00;
};

extern "C" void FUN_14054b120(FUN_14054b120_Struct* self)
{
    void* p = self->unk00;
    void* vtable = *reinterpret_cast<void**>(p);
    int32_t offset = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* obj = reinterpret_cast<uint8_t*>(p) + offset;
    void* result = FUN_142c17668(obj);
    if (result != nullptr) {
        void* p2 = self->unk00;
        void* vtable2 = *reinterpret_cast<void**>(p2);
        int32_t offset2 = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable2) + 4);
        void* obj2 = reinterpret_cast<uint8_t*>(p2) + offset2;
        void* result2 = FUN_142c17668(obj2);
        void* vtable3 = *reinterpret_cast<void**>(result2);
        typedef void (*Func)(void*);
        Func func = *reinterpret_cast<Func*>(reinterpret_cast<uint8_t*>(vtable3) + 0x10);
        func(result2);
    }
}
}   // namespace f4m_14054b120

// @f4 0x14054b170
namespace f4m_14054b170 {
extern "C" __declspec(dllimport) void* __cdecl FUN_142c17668(void* self);

struct FUN_14054b120_Struct {
    void* unk00;
};

extern "C" void FUN_14054b170(FUN_14054b120_Struct* self)
{
    void* p = self->unk00;
    void* vtable = *reinterpret_cast<void**>(p);
    int32_t offset = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* obj = reinterpret_cast<uint8_t*>(p) + offset;
    void* result = FUN_142c17668(obj);
    if (result != nullptr) {
        void* p2 = self->unk00;
        void* vtable2 = *reinterpret_cast<void**>(p2);
        int32_t offset2 = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable2) + 4);
        void* obj2 = reinterpret_cast<uint8_t*>(p2) + offset2;
        void* result2 = FUN_142c17668(obj2);
        void* vtable3 = *reinterpret_cast<void**>(result2);
        typedef void (*Func)(void*);
        Func func = *reinterpret_cast<Func*>(reinterpret_cast<uint8_t*>(vtable3) + 0x10);
        func(result2);
    }
}
}   // namespace f4m_14054b170

// @f4 0x14054b1c0
namespace f4m_14054b1c0 {
void FUN_140550cf0(void*, void*, int);

void* FUN_14054b1c0(void* apArg1, void* apArg2)
{
    FUN_140550cf0(apArg1, apArg2, 0);
    return apArg1;
}
}   // namespace f4m_14054b1c0

// @f4 0x14054b200
namespace f4m_14054b200 {
// FUN_14054b200: smart pointer assignment. Takes a reference to the new object and releases the
// old one, deleting it with the last reference.

class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;
};

struct RefCountedPtr
{
    RefCountedPtr& FUN_14054b200(const RefCountedPtr& a_rhs);

    RefCountedObject* object;
};

RefCountedPtr& RefCountedPtr::FUN_14054b200(const RefCountedPtr& a_rhs)
{
    RefCountedObject* newObject = a_rhs.object;
    RefCountedObject* oldObject = object;
    if (newObject != oldObject) {
        if (newObject) {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0) {
            delete oldObject;
        }
    }
    return *this;
}
}   // namespace f4m_14054b200

// @f4 0x14054b260
namespace f4m_14054b260 {
class ScrapHeap;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. A heap object with an intrusive reference count at +0.
class SharedBlock {
public:
    void FUN_14054afd0();  // tears the object down before its memory is freed

    volatile long refCount;  // 00
};

// src: modding community (BSTSmartPointer with an intrusive count: assignment takes the new reference first)
class SharedBlockPtr {
public:
    SharedBlockPtr& FUN_14054b260(const SharedBlockPtr& other);

    SharedBlock* object;  // 00
};

// Points at other's object: takes its reference, then drops the old one, destroying and freeing it when it was
// the last.
SharedBlockPtr& SharedBlockPtr::FUN_14054b260(const SharedBlockPtr& other)
{
    SharedBlock* incoming = other.object;
    SharedBlock* old = object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        object = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->FUN_14054afd0();
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace f4m_14054b260

// @f4 0x14054b2e0
namespace f4m_14054b2e0 {
struct Object_14054b2e0
{
    uint64_t pad;
    uint32_t value;         // 0x08
};

void FUN_141c91e10(Object_14054b2e0* self, uint32_t value) throw();

Object_14054b2e0* FUN_14054b2e0(Object_14054b2e0* self, uint32_t value)
{
    self->value = value;
    FUN_141c91e10(self, value);
    return self;
}
}   // namespace f4m_14054b2e0

// @f4 0x14054b300
namespace f4m_14054b300 {
struct FloatHolder_14054b300 {
    void* unk00;   
    float value;   
};

void FUN_141c91e10(FloatHolder_14054b300* self);

FloatHolder_14054b300* FUN_14054b300(FloatHolder_14054b300* self, float value)
{
    self->value = value;
    FUN_141c91e10(self);
    return self;
}
}   // namespace f4m_14054b300

// @f4 0x14054b320
namespace f4m_14054b320 {
struct FloatHolder_14054b300;

struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};
void FUN_141c91e10(FloatHolder_14054b300*);

FlaggedObject* FUN_14054b320(FlaggedObject* self, bool value)
{
    self->flag = (uint8_t)value;
    FUN_141c91e10((FloatHolder_14054b300*)self);
    return self;
}
}   // namespace f4m_14054b320

// @f4 0x14054b350
namespace f4m_14054b350 {
// Stand-in for BSFixedString; its assignment operator is FUN_141b41ed0.
class BSFixedString_FUN_141b41ed0
{
public:
    BSFixedString_FUN_141b41ed0& operator=(const BSFixedString_FUN_141b41ed0& other);

    const char* data;
};

class RefObject_14054b350
{
public:
    virtual ~RefObject_14054b350() {}

    long refCount;
};

struct Settings_14054b350
{
    BSFixedString_FUN_141b41ed0 name;       // 0x00
    BSFixedString_FUN_141b41ed0 group;      // 0x08
    uint64_t value;                         // 0x10
    uint32_t flags;                         // 0x18
    uint32_t pad1c;
    RefObject_14054b350* first;             // 0x20
    RefObject_14054b350* second;            // 0x28
    uint32_t extraA;                        // 0x30
    uint32_t extraB;                        // 0x34
    BSFixedString_FUN_141b41ed0 tail;       // 0x38

    Settings_14054b350& FUN_14054b350(const Settings_14054b350& other);
};

static void Assign_14054b350(RefObject_14054b350*& dst, RefObject_14054b350* src)
{
    RefObject_14054b350* old = dst;
    if (src != old)
    {
        if (src)
            _InterlockedIncrement(&src->refCount);
        dst = src;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }
}

Settings_14054b350& Settings_14054b350::FUN_14054b350(const Settings_14054b350& other)
{
    name = other.name;
    group = other.group;
    value = other.value;
    flags = other.flags;
    Assign_14054b350(first, other.first);
    Assign_14054b350(second, other.second);
    extraA = other.extraA;
    extraB = other.extraB;
    tail = other.tail;
    return *this;
}
}   // namespace f4m_14054b350

// @f4 0x14054b440
namespace f4m_14054b440 {
void FUN_1426f0fb0(void* apThis);

void* FUN_14054b440(void* apThis)
{
	FUN_1426f0fb0(apThis);
	return apThis;
}
}   // namespace f4m_14054b440

// @f4 0x14054b6d0
namespace f4m_14054b6d0 {
// The system file handle an OutputInfoStream writes through. Its low 30 bits hold the last error code.
struct BSSystemFile {
    uint32_t errorCode : 30;
    uint32_t unk30 : 1;
    uint32_t unk31 : 1;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();

    uint64_t absoluteCurrentPos;  // 08
};

// src: RTTI .?AVOutputInfoStream@?A0xca8c400b@@ (base NiBinaryStream); slot 1 of its vtable is
// NiBinaryStream's "operator bool() const", the stream-is-usable test.
class OutputInfoStream : public NiBinaryStream {
public:
    virtual bool FUN_14054b6d0() const;

    char buffer[0x200];   // 010 pending bytes, flushed when full
    BSSystemFile file;    // 210
    uint32_t bufferUsed;  // 220
};

// The stream is usable while its file reports no error.
bool OutputInfoStream::FUN_14054b6d0() const
{
    return file.errorCode == 0;
}
}   // namespace f4m_14054b6d0

// @f4 0x14054b6e0
namespace f4m_14054b6e0 {
// Reasoned: 0 when the flag at 0x08 is set, -1 otherwise.
struct FUN_14054b6e0_Object
{
    int32_t FUN_14054b6e0() const;

    uint64_t unk00;
    bool     flag; // 0x08
};

int32_t FUN_14054b6e0_Object::FUN_14054b6e0() const
{
    return flag ? 0 : -1;
}
}   // namespace f4m_14054b6e0

// @f4 0x14054b6f0
namespace f4m_14054b6f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b6f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b6f0(Owner_14054b6f0* p) { return p->value; }
}   // namespace f4m_14054b6f0

// @f4 0x14054b700
namespace f4m_14054b700 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b700 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b700(Owner_14054b700* p) { return p->value; }
}   // namespace f4m_14054b700

// @f4 0x14054b710
namespace f4m_14054b710 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b710 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b710(Owner_14054b710* p) { return p->value; }
}   // namespace f4m_14054b710

// @f4 0x14054b720
namespace f4m_14054b720 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b720 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b720(Owner_14054b720* p) { return p->value; }
}   // namespace f4m_14054b720

// @f4 0x14054b730
namespace f4m_14054b730 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b730 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b730(Owner_14054b730* p) { return p->value; }
}   // namespace f4m_14054b730

// @f4 0x14054b740
namespace f4m_14054b740 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b740 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b740(Owner_14054b740* p) { return p->value; }
}   // namespace f4m_14054b740

// @f4 0x14054b750
namespace f4m_14054b750 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b750 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b750(Owner_14054b750* p) { return p->value; }
}   // namespace f4m_14054b750

// @f4 0x14054b760
namespace f4m_14054b760 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b760 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b760(Owner_14054b760* p) { return p->value; }
}   // namespace f4m_14054b760

// @f4 0x14054b770
namespace f4m_14054b770 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b770 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b770(Owner_14054b770* p) { return p->value; }
}   // namespace f4m_14054b770

// @f4 0x14054b780
namespace f4m_14054b780 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b780 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b780(Owner_14054b780* p) { return p->value; }
}   // namespace f4m_14054b780

// @f4 0x14054b790
namespace f4m_14054b790 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b790 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b790(Owner_14054b790* p) { return p->value; }
}   // namespace f4m_14054b790

// @f4 0x14054b7a0
namespace f4m_14054b7a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b7a0(Owner_14054b7a0* p) { return p->value; }
}   // namespace f4m_14054b7a0

// @f4 0x14054b7b0
namespace f4m_14054b7b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b7b0(Owner_14054b7b0* p) { return p->value; }
}   // namespace f4m_14054b7b0

// @f4 0x14054b7c0
namespace f4m_14054b7c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b7c0(Owner_14054b7c0* p) { return p->value; }
}   // namespace f4m_14054b7c0

// @f4 0x14054b7d0
namespace f4m_14054b7d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7d0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b7d0(Owner_14054b7d0* p) { return p->value; }
}   // namespace f4m_14054b7d0

// @f4 0x14054b7e0
namespace f4m_14054b7e0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7e0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b7e0(Owner_14054b7e0* p) { return p->value; }
}   // namespace f4m_14054b7e0

// @f4 0x14054b7f0
namespace f4m_14054b7f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b7f0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b7f0(Owner_14054b7f0* p) { return p->value; }
}   // namespace f4m_14054b7f0

// @f4 0x14054b800
namespace f4m_14054b800 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b800 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b800(Owner_14054b800* p) { return p->value; }
}   // namespace f4m_14054b800

// @f4 0x14054b810
namespace f4m_14054b810 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054b810 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054b810(Owner_14054b810* p) { return p->value; }
}   // namespace f4m_14054b810

// @f4 0x14054b820
namespace f4m_14054b820 {
struct Vector3
{
    float x;
    float y;
    float z;
};

Vector3* FUN_14054b820(Vector3* object, float scale, const Vector3* source)
{
    *object = *source;
    object->x *= scale;
    object->y *= scale;
    object->z *= scale;
    return object;
}
}   // namespace f4m_14054b820

// @f4 0x14054b860
namespace f4m_14054b860 {
struct Vector3
{
    float x;
    float y;
    float z;
};

Vector3* FUN_14054b860(const Vector3& source, Vector3* result, float scale)
{
    *result = source;
    result->x *= scale;
    result->y *= scale;
    result->z *= scale;
    return result;
}
}   // namespace f4m_14054b860

// @f4 0x14054b8a0
namespace f4m_14054b8a0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_14054b8a0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8a0

// @f4 0x14054b8b0
namespace f4m_14054b8b0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_14054b8b0(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_14054b8b0

// @f4 0x14054b8c0
namespace f4m_14054b8c0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_14054b8c0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8c0

// @f4 0x14054b8d0
namespace f4m_14054b8d0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_14054b8d0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8d0

// @f4 0x14054b8e0
namespace f4m_14054b8e0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_14054b8e0(Obj* self) { self->m_value += 0x10; return self; }
}   // namespace f4m_14054b8e0

// @f4 0x14054b8f0
namespace f4m_14054b8f0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_14054b8f0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b8f0

// @f4 0x14054b900
namespace f4m_14054b900 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_14054b900(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14054b900

// @f4 0x14054b910
namespace f4m_14054b910 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* FUN_14054b910(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14054b910

// @f4 0x14054b930
namespace f4m_14054b930 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* FUN_14054b930(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14054b930

// @f4 0x14054b950
namespace f4m_14054b950 {
// One entry in the stride-0x18 table walked by this iterator.
struct FUN_14054b950_Entry {
    char reserved[0x10];
    void* target;
};

// Iterator holding a cursor and the end of the table.
struct FUN_14054b950_Iter {
    FUN_14054b950_Entry* current;
    FUN_14054b950_Entry* end;
};

// Advances the cursor one entry at a time, skipping entries whose target
// pointer is null, and returns the iterator.
FUN_14054b950_Iter* FUN_14054b950(FUN_14054b950_Iter* self) {
    FUN_14054b950_Entry* end = self->end;
    do {
        ++self->current;
    } while (self->current < end && self->current->target == nullptr);
    return self;
}
}   // namespace f4m_14054b950

// @f4 0x14054b970
namespace f4m_14054b970 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* FUN_14054b970(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14054b970

// @f4 0x14054b990
namespace f4m_14054b990 {
// src: RTTI
class NiPoint3
{
public:

    NiPoint3 FUN_14054b990(float divisor) const;

    float x;
    float y;
    float z;
};

// Division by a scalar: a copy scaled by the reciprocal.
NiPoint3 NiPoint3::FUN_14054b990(float divisor) const
{
    NiPoint3 result(*this);
    float scale = 1.0f / divisor;
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    return result;
}
}   // namespace f4m_14054b990

// @f4 0x14054b9e0
namespace f4m_14054b9e0 {
int FUN_14054b9e0(void* object, const float& left, const float& right)
{
    int result = 0;
    if (left > right)
        return 1;
    if (right > left)
        result = -1;
    return result;
}
}   // namespace f4m_14054b9e0

// @f4 0x14054ba00
namespace f4m_14054ba00 {
struct Record_14054ba00
{
    unsigned int field00;
    unsigned int value;
};

// src: reasoned - compares the record's value with the supplied value.
bool RecordValueEquals(const void*, const Record_14054ba00* record, const unsigned int* value)
{
    return *value == record->value;
}
}   // namespace f4m_14054ba00

// @f4 0x14054ba10
namespace f4m_14054ba10 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_14054ba10(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace f4m_14054ba10

// @f4 0x14054ba70
namespace f4m_14054ba70 {
struct VisitedObject;
struct ObjectRegistry;

typedef uint32_t (*ObjectKindQuery)(VisitedObject* object);

struct ObjectDispatch
{
    const ObjectKindQuery& GetKind() const
    {
        enum { KindSlot = 103 };
        return reinterpret_cast<const ObjectKindQuery*>(this)[KindSlot];
    }
};

struct VisitedObject
{
    const ObjectDispatch* dispatch;
};

struct CountingVisitor
{
    uint32_t count;
};

extern ObjectRegistry* DAT_145aa4388;
bool FUN_140e10890(ObjectRegistry* registry, VisitedObject* object);

uint32_t FUN_14054ba70(CountingVisitor* visitor, VisitedObject* object)
{
    uint32_t kind = object->dispatch->GetKind()(object);
    if ((kind & ~3u) == 0 && kind != 1)
    {
        if (FUN_140e10890(DAT_145aa4388, object))
        {
            ++visitor->count;
        }
    }
    return 1;
}
}   // namespace f4m_14054ba70

// @f4 0x14054bad0
namespace f4m_14054bad0 {
extern "C" {
    void FUN_140f5d870(void* param);
}

int32_t FUN_14054bad0(void* param_rdi, void* param_rsi, void** param_r8)
{
    FUN_140f5d870(*param_r8);
    return 1;
}
}   // namespace f4m_14054bad0

// @f4 0x14054bbd0
namespace f4m_14054bbd0 {
struct FORM_ENUM_STRING
{
    int formID;
    const char* formString;
    unsigned int formCode;
};

extern FORM_ENUM_STRING DAT_1436d67d0[];

class TESForm
{
public:
    struct FormSortFunc
    {
        int operator()(const TESForm* ap1, const TESForm* ap2) const;
    };

    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual const char* GetFormEditorID() const = 0;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 0x14054bbd0
int TESForm::FormSortFunc::operator()(const TESForm* ap1, const TESForm* ap2) const
{
    int iRet = 0;
    if (ap1 && ap2) {
        unsigned int type1 = DAT_1436d67d0[ap1->cFormType].formCode;
        unsigned int type2 = DAT_1436d67d0[ap2->cFormType].formCode;
        if (type1 == type2) {
            int cmp = _stricmp(ap1->GetFormEditorID(), ap2->GetFormEditorID());
            if (cmp == 0) {
                if (ap1->iFormID != ap2->iFormID) {
                    return ap1->iFormID > ap2->iFormID ? 1 : -1;
                }
            }
            return cmp;
        }
        return type1 > type2 ? 1 : -1;
    } else if (ap1) {
        return 1;
    } else if (ap2) {
        iRet = -1;
    }
    return iRet;
}
}   // namespace f4m_14054bbd0

// @f4 0x14054bca0
namespace f4m_14054bca0 {
extern const char DAT_142c9e550[];

class BSFixedString
{
public:
    const char* QString() const;
    void* pData;
};

struct ModelDetail
{
    uint64_t unk00;
    int count;
};

namespace BSFaceGenModelMap
{
struct Entry
{
    uint8_t unk00[0x10];
    ModelDetail* detail;
};
}

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiBinaryStream
{
public:
    size_t PutS(const char* s);
};

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace anonymous_namespace_14054bca0
{
struct OutputFaceGenModelsToFile
{
    char buffer[0x208];
    NiBinaryStream* pStream;

    BSContainer::ForEachResult operator()(const BSFixedString& aName, const NiPointer<BSFaceGenModelMap::Entry>& aspEntry);
};
}

// src: PC_PDB_2019 0x14054bca0
BSContainer::ForEachResult anonymous_namespace_14054bca0::OutputFaceGenModelsToFile::operator()(const BSFixedString& aName, const NiPointer<BSFaceGenModelMap::Entry>& aspEntry)
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    if (pStream)
    {
        if (aspEntry.m_pObject)
        {
            const char* name = aName.QString();
            FormatTextBuffer(buffer, sizeof(buffer), DAT_142c9e550, aspEntry.m_pObject->detail->count - 1, name);
            pStream->PutS(buffer);
        }
        eResult = BSContainer::kContinue;
    }
    return eResult;
}
}   // namespace f4m_14054bca0
