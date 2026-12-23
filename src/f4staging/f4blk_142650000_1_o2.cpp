// src/f4staging/f4blk_142650000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142651000
namespace f4m_142651000 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14264fd70(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142651000(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14264fd70(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142651000

// @f4 0x142651040
namespace f4m_142651040 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142651040(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142651040

// @f4 0x1426511a0
namespace f4m_1426511a0 {
void FUN_1426511a0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426511a0

// @f4 0x1426511b0
namespace f4m_1426511b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426511b0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426511b0

// @f4 0x1426511c0
namespace f4m_1426511c0 {
void FUN_142650980(void* apThis);

void* FUN_1426511c0(void* apThis)
{
	FUN_142650980(apThis);
	return apThis;
}
}   // namespace f4m_1426511c0

// @f4 0x1426512a0
namespace f4m_1426512a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142651610(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426512a0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142651610);
}
}   // namespace f4m_1426512a0

// @f4 0x1426512d0
namespace f4m_1426512d0 {
void* FUN_142651700(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426512a0(void* self, void* value);

void* FUN_1426512d0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142651700(input, input, settings, extra, 0);
    FUN_1426512a0(self, value);
    return self;
}
}   // namespace f4m_1426512d0

// @f4 0x142651300
namespace f4m_142651300 {
void* FUN_1426517b0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426512a0(void* self, void* value);

void* FUN_142651300(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426517b0(input, input, settings, extra, 0);
    FUN_1426512a0(self, value);
    return self;
}
}   // namespace f4m_142651300

// @f4 0x142651330
namespace f4m_142651330 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142651640(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142651330(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142651640);
}
}   // namespace f4m_142651330

// @f4 0x142651360
namespace f4m_142651360 {
void* FUN_142651870(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142651330(void* self, void* value);

void* FUN_142651360(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142651870(input, input, settings, extra, 0);
    FUN_142651330(self, value);
    return self;
}
}   // namespace f4m_142651360

// @f4 0x142651390
namespace f4m_142651390 {
void* FUN_142651920(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142651330(void* self, void* value);

void* FUN_142651390(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142651920(input, input, settings, extra, 0);
    FUN_142651330(self, value);
    return self;
}
}   // namespace f4m_142651390

// @f4 0x1426513c0
namespace f4m_1426513c0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142651670(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426513c0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142651670);
}
}   // namespace f4m_1426513c0

// @f4 0x1426513f0
namespace f4m_1426513f0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426516a0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426513f0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426516a0);
}
}   // namespace f4m_1426513f0

// @f4 0x142651470
namespace f4m_142651470 {
// src: placeholder name FUN_142651470 (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_142651470(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142651470

// @f4 0x1426514c0
namespace f4m_1426514c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426514c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426514c0

// @f4 0x1426514f0
namespace f4m_1426514f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426514f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426514f0

// @f4 0x142651520
namespace f4m_142651520 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142651520(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142651520

// @f4 0x142651550
namespace f4m_142651550 {
extern void* DAT_1465a34c0;

void FUN_142652890(void* apArg1);

void FUN_142651550(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142652890(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142651550

// @f4 0x142651580
namespace f4m_142651580 {
struct CallbackHolder_142651580
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern void (*DAT_1465a34c0)(void*);

void FUN_142651580(CallbackHolder_142651580* holder)
{
    if (holder == 0) {
        return;
    }

    try {
        if (holder->unk18 != 0) {
            ((void (*)(void*))holder->unk18)(holder->unk10);
        }
        holder->unk10 = 0;
        if (holder->unk08 != 0) {
            ((void (*)(void*))holder->unk08)(holder->unk00);
        }
        holder->unk00 = 0;
    } catch (...) {
        DAT_1465a34c0(holder);
        throw;
    }

    DAT_1465a34c0(holder);
}
}   // namespace f4m_142651580

// @f4 0x1426515e0
namespace f4m_1426515e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426515e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426515e0

// @f4 0x142651610
namespace f4m_142651610 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142651610(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142651610

// @f4 0x142651640
namespace f4m_142651640 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142651640(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142651640

// @f4 0x142651670
namespace f4m_142651670 {
extern void* DAT_1465a34c0;

void FUN_142652890(void* apArg1);

void FUN_142651670(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142652890(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142651670

// @f4 0x1426516a0
namespace f4m_1426516a0 {
// Deletes a bnet object holding two {data, release} pairs (released in reverse order) with the bnet free.
extern void (*DAT_1465a34c0)(void* p); // bnet free

struct ReleaseSlot_1426516a0
{
    void* data;
    void (*release)(void* data);
    ~ReleaseSlot_1426516a0()
    {
        if (release)
            release(data);
        data = 0;
    }
};

struct Object_1426516a0
{
    ReleaseSlot_1426516a0 first;
    ReleaseSlot_1426516a0 second;
};

void FUN_1426516a0(Object_1426516a0* p)
{
    if (p)
    {
        p->~Object_1426516a0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_1426516a0

// @f4 0x142651700
namespace f4m_142651700 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_14305a5d0[];
}

struct _142651700_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142651700_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142651700_Sub1 {
    uint64_t m00;
    _142651700_Sub1() : m00((uint64_t)-1) {}
};

struct _142651700_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142651700_Sub2() : m00(0), m08(0) {}
};

struct _142651700_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142651700_Zero3 z;
    _142651700_Sub1 s1;
    uint8_t pad38[8];
    _142651700_Sub2 s2;
    uint8_t pad50[0x200];
    _142651700_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142651700_Base(const _142651700_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142651700_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142651700_CallbackBind : public _142651700_Base {
    _142651700_Tail tail;

    _142651700_CallbackBind(const _142651700_CallbackBind& o)
        : _142651700_Base(o)
    {
        vtbl = DAT_14305a5d0;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142651700_CallbackBind* Clone();
};

_142651700_CallbackBind* _142651700_CallbackBind::Clone() {
    return new _142651700_CallbackBind(*this);
}
}   // namespace f4m_142651700

// @f4 0x1426517b0
namespace f4m_1426517b0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_14305a5d0[];
}

struct _1426517b0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426517b0_MovePair(_1426517b0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426517b0_Sub1 {
    uint64_t m00;
    _1426517b0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426517b0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426517b0_Sub2() : m00(0), m08(0) {}
};

struct _1426517b0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426517b0_MovePair mp;
    uint64_t p28;
    _1426517b0_Sub1 s1;
    uint8_t pad38[8];
    _1426517b0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426517b0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426517b0_Base(_1426517b0_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426517b0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426517b0_CallbackBind : public _1426517b0_Base {
    _1426517b0_Tail tail;

    _1426517b0_CallbackBind(_1426517b0_CallbackBind& o)
        : _1426517b0_Base(o)
    {
        vtbl = DAT_14305a5d0;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426517b0_CallbackBind* MoveClone();
};

_1426517b0_CallbackBind* _1426517b0_CallbackBind::MoveClone() {
    return new _1426517b0_CallbackBind(*this);
}
}   // namespace f4m_1426517b0

// @f4 0x142651870
namespace f4m_142651870 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305a4d0[];
    extern void* DAT_14305a588[];
}

struct _142651870_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142651870_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142651870_Sub1 {
    uint64_t m00;
    _142651870_Sub1() : m00((uint64_t)-1) {}
};

struct _142651870_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142651870_Sub2() : m00(0), m08(0) {}
};

struct _142651870_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142651870_Zero3 z;
    _142651870_Sub1 s1;
    uint8_t pad38[8];
    _142651870_Sub2 s2;
    uint8_t pad50[0x200];
    _142651870_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142651870_Base(const _142651870_Base& o)
        : vtbl(DAT_14305a4d0), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142651870_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142651870_CallbackBind : public _142651870_Base {
    _142651870_Tail tail;

    _142651870_CallbackBind(const _142651870_CallbackBind& o)
        : _142651870_Base(o)
    {
        vtbl = DAT_14305a588;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142651870_CallbackBind* Clone();
};

_142651870_CallbackBind* _142651870_CallbackBind::Clone() {
    return new _142651870_CallbackBind(*this);
}
}   // namespace f4m_142651870

// @f4 0x142651920
namespace f4m_142651920 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305a4d0[];
    extern void* DAT_14305a588[];
}

struct _142651920_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142651920_MovePair(_142651920_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142651920_Sub1 {
    uint64_t m00;
    _142651920_Sub1() : m00((uint64_t)-1) {}
};

struct _142651920_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142651920_Sub2() : m00(0), m08(0) {}
};

struct _142651920_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142651920_MovePair mp;
    uint64_t p28;
    _142651920_Sub1 s1;
    uint8_t pad38[8];
    _142651920_Sub2 s2;
    uint8_t pad50[0x200];
    _142651920_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142651920_Base(_142651920_Base& o)
        : vtbl(DAT_14305a4d0), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142651920_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142651920_CallbackBind : public _142651920_Base {
    _142651920_Tail tail;

    _142651920_CallbackBind(_142651920_CallbackBind& o)
        : _142651920_Base(o)
    {
        vtbl = DAT_14305a588;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142651920_CallbackBind* MoveClone();
};

_142651920_CallbackBind* _142651920_CallbackBind::MoveClone() {
    return new _142651920_CallbackBind(*this);
}
}   // namespace f4m_142651920

// @f4 0x1426519e0
namespace f4m_1426519e0 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x5e8-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* FUN_1426519e0()
{
    void* memory = DAT_1465a34b8(0x5e8);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_1426519e0

// @f4 0x142651a20
namespace f4m_142651a20 {
extern "C" void* (*DAT_1465a34b8)(size_t);

struct Handle_1426526b0
{
    void* a;
    void* b;

    Handle_1426526b0(Handle_1426526b0& other)
        : a(other.a)
        , b(other.b)
    {
        other.a = 0;
        other.b = 0;
    }
};

struct HandlePair_1426526b0
{
    Handle_1426526b0 first;
    Handle_1426526b0 second;

    HandlePair_1426526b0(Handle_1426526b0 a, Handle_1426526b0 b);
};

// src: reasoned name 0x142651a20
HandlePair_1426526b0* FUN_142651a20(Handle_1426526b0* a, Handle_1426526b0* b)
{
    return new (DAT_1465a34b8(sizeof(HandlePair_1426526b0))) HandlePair_1426526b0(*a, *b);
}
}   // namespace f4m_142651a20

// @f4 0x142651ab0
namespace f4m_142651ab0 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_1426c1b50
{
public:
    Object_FUN_1426c1b50(void* a, void* b, uint32_t c, void* d);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_1426c1b50* FUN_142651ab0(void* a, void* b, const uint32_t* c, void* d)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_1426c1b50))) Object_FUN_1426c1b50(a, b, *c, d);
}
}   // namespace f4m_142651ab0

// @f4 0x142651b30
namespace f4m_142651b30 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);
namespace FUN_1426bbd10 {
struct Obj {
    Obj(unsigned long long a, void* b, unsigned int c, unsigned int d, unsigned int e, void* f);
};
}
// FUN_142651b30: allocate a 0x22668-byte object and construct it in place. src: reasoned
void* FUN_142651b30(unsigned long long* a1, void* a2, unsigned int* a3, unsigned int* a4, unsigned int* a5, void* a6)
{
    return new (DAT_1465a34b8(0x22668)) FUN_1426bbd10::Obj(*a1, a2, *a3, *a4, *a5, a6);
}
}   // namespace f4m_142651b30

// @f4 0x142651be0
namespace f4m_142651be0 {
namespace bnet {

class BaseTarget_142651be0 {};
class DerivedSource_142651be0 : public BaseTarget_142651be0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142651be0> FUN_142651be0(
    bnet::UniquePtr<bnet::DerivedSource_142651be0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142651be0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142651be0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142651be0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142651be0>(static_cast<bnet::BaseTarget_142651be0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142651be0

// @f4 0x142651c10
namespace f4m_142651c10 {
struct Request142651c10;
// The completion callback.
void FUN_1425b9260(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142651be0(Request142651c10* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142651c10 {
    Request142651c10* FUN_142651c10(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425b9260 as its callback.
Request142651c10* Request142651c10::FUN_142651c10(void* name, void* unused, void* context)
{
    FUN_142651be0(this, name, FUN_1425b9260, context, 0);
    return this;
}
}   // namespace f4m_142651c10

// @f4 0x142651c40
namespace f4m_142651c40 {
namespace bnet {

class BaseTarget_142651c40 {};
class DerivedSource_142651c40 : public BaseTarget_142651c40 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142651c40> FUN_142651c40(
    bnet::UniquePtr<bnet::DerivedSource_142651c40>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142651c40*))
{
    bnet::UniquePtr<bnet::DerivedSource_142651c40> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142651c40>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142651c40>(static_cast<bnet::BaseTarget_142651c40*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142651c40

// @f4 0x142651c70
namespace f4m_142651c70 {
extern const char DAT_1426515e0[];
void FUN_142651c40(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142651c70(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142651c40(self, input, DAT_1426515e0, key, 0);
    return self;
}
}   // namespace f4m_142651c70

// @f4 0x142651ca0
namespace f4m_142651ca0 {
typedef uint8_t SlotStorage128[0x128];
extern void FUN_142652be0(SlotStorage128*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride128(SlotStorage128* begin, SlotStorage128* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142652be0(begin);
        }
    }
}
}   // namespace f4m_142651ca0

// @f4 0x142651ce0
namespace f4m_142651ce0 {
typedef uint8_t SlotStorage128[0x128];
extern void FUN_142652be0(SlotStorage128*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride128_142651ce0(SlotStorage128* begin, SlotStorage128* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142652be0(begin);
        }
    }
}
}   // namespace f4m_142651ce0
