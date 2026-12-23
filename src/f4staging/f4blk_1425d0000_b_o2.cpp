// src/f4staging/f4blk_1425d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmemory>
#include <xutility>
#include <chrono>
#include <functional>
#include <utility>

// @f4 0x1425db020
namespace f4m_1425db020 {
void* FUN_1425db480(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425daf20(void* self, void* value);

void* FUN_1425db020(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425db480(input, input, settings, extra, 0);
    FUN_1425daf20(self, value);
    return self;
}
}   // namespace f4m_1425db020

// @f4 0x1425db050
namespace f4m_1425db050 {
extern "C" {
    void FUN_1425db3b0(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425db050 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425db050(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425db050();
};

UniquePtr_1425db050 FUN_1425db050(void* ptr) {
    return UniquePtr_1425db050(ptr, &FUN_1425db3b0);
}
}   // namespace f4m_1425db050

// @f4 0x1425db0b0
namespace f4m_1425db0b0 {
// src: PC_PDB_2019 0x1425db0b0
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_1430495d8;
void FUN_1425dbfa0(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425dbfa0(this, &source);
		vtable = &DAT_1430495d8;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425db050(BoundCallback *object);

UniquePtr FUN_1425db0b0(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425db050(object);
}
}   // namespace f4m_1425db0b0

// @f4 0x1425db150
namespace f4m_1425db150 {
void* FUN_1425db5b0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1425db050(void* self, void* value);

void* FUN_1425db150(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1425db5b0(input, input, settings, extra, 0);
    FUN_1425db050(self, value);
    return self;
}
}   // namespace f4m_1425db150

// @f4 0x1425db1c0
namespace f4m_1425db1c0 {
// src: PC_PDB_2019 0x1425db1c0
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

void FUN_1425db1c0(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425db1c0

// @f4 0x1425db210
namespace f4m_1425db210 {
// src: PC_PDB_2019 0x1425db210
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

void FUN_1425db210(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1425db210

// @f4 0x1425db260
namespace f4m_1425db260 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425db260(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db260

// @f4 0x1425db290
namespace f4m_1425db290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425db290(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db290

// @f4 0x1425db2c0
namespace f4m_1425db2c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425db2c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db2c0

// @f4 0x1425db2f0
namespace f4m_1425db2f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425db2f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db2f0

// @f4 0x1425db320
namespace f4m_1425db320 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425db320(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db320

// @f4 0x1425db350
namespace f4m_1425db350 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425db350(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db350

// @f4 0x1425db380
namespace f4m_1425db380 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425db380(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db380

// @f4 0x1425db3b0
namespace f4m_1425db3b0 {
// Object with a virtual destructor, allocated through the library's allocator hooks.
class HookedObject
{
public:
    virtual ~HookedObject();
};

// The library's free hook.
extern void (*DAT_1465a34c0)(void* memory);

// Destroys the object and returns its memory through the free hook.
void FUN_1425db3b0(HookedObject* object)
{
    if (object)
    {
        object->~HookedObject();
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425db3b0

// @f4 0x1425db400
namespace f4m_1425db400 {
typedef void* (*BNetAllocFn)(size_t);
extern BNetAllocFn DAT_1465a34b8;   // bnet allocation hook

namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {
class HttpResponseInfo;
namespace CMS { class Message; }
namespace _impl {
template <class T>
class StdAllocator {
};
template <class T, int N, int G, class A>
class FixedVector {
};
}
template <class T>
class UniquePtr {
};

class BaseCallback {
public:
    virtual ~BaseCallback();
};

template <class T, class S>
class Callback : public BaseCallback {
public:
    Callback(const Callback& other);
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
};

template <class CB, class L>
class CallbackBind : public CB {
public:
    CallbackBind(const CallbackBind& other) : CB(other), m_listener(other.m_listener), m_fct(other.m_fct) {}
    virtual ~CallbackBind();
    L* m_listener;    // 458
    void* m_fct;      // 460
};

namespace _impl {
class Memory {
public:
    template <class T, class A>
    static T* New(A arg1);
};
}
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::CMS::Message, 5, 1, bnet::_impl::StdAllocator<bnet::CMS::Message> > >, bnet::HttpResponseInfo> MessageCallback;
typedef bnet::CallbackBind<MessageCallback, BSPlatform::BSCoreServicesManager> MessageCallbackBind;

// src: PC_PDB_2019 0x1425db400
template <>
MessageCallbackBind* bnet::_impl::Memory::New<MessageCallbackBind, const MessageCallbackBind&>(const MessageCallbackBind& arg1) {
    return new (DAT_1465a34b8(sizeof(MessageCallbackBind))) MessageCallbackBind(arg1);
}
}   // namespace f4m_1425db400

// @f4 0x1425db480
namespace f4m_1425db480 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143049518[];
    extern void* DAT_143049550[];
}

struct _1425db480_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425db480_MovePair(_1425db480_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425db480_Sub1 {
    uint64_t m00;
    _1425db480_Sub1() : m00((uint64_t)-1) {}
};

struct _1425db480_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425db480_Sub2() : m00(0), m08(0) {}
};

struct _1425db480_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425db480_MovePair mp;
    uint64_t p28;
    _1425db480_Sub1 s1;
    uint8_t pad38[8];
    _1425db480_Sub2 s2;
    uint8_t pad50[0x200];
    _1425db480_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1425db480_Base(_1425db480_Base& o)
        : vtbl(DAT_143049518), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425db480_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425db480_CallbackWrapper : public _1425db480_Base {
    _1425db480_Tail tail;

    _1425db480_CallbackWrapper(_1425db480_CallbackWrapper& o)
        : _1425db480_Base(o)
    {
        vtbl = DAT_143049550;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425db480_CallbackWrapper* MoveClone();
};

_1425db480_CallbackWrapper* _1425db480_CallbackWrapper::MoveClone() {
    return new _1425db480_CallbackWrapper(*this);
}
}   // namespace f4m_1425db480

// @f4 0x1425db530
namespace f4m_1425db530 {
// src: PC_PDB_2019 0x1425db530
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_1430495d8;
void FUN_1425dbfa0(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425dbfa0(this, &source);
		vtable = &DAT_1430495d8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_1425db530(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425db530

// @f4 0x1425db5b0
namespace f4m_1425db5b0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_1430495a0[];
    extern void* DAT_1430495d8[];
}

struct _1425db5b0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1425db5b0_MovePair(_1425db5b0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1425db5b0_Sub1 {
    uint64_t m00;
    _1425db5b0_Sub1() : m00((uint64_t)-1) {}
};

struct _1425db5b0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1425db5b0_Sub2() : m00(0), m08(0) {}
};

struct _1425db5b0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1425db5b0_MovePair mp;
    uint64_t p28;
    _1425db5b0_Sub1 s1;
    uint8_t pad38[8];
    _1425db5b0_Sub2 s2;
    uint8_t pad50[0x200];
    _1425db5b0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1425db5b0_Base(_1425db5b0_Base& o)
        : vtbl(DAT_1430495a0), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1425db5b0_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _1425db5b0_CallbackWrapper : public _1425db5b0_Base {
    _1425db5b0_Tail tail;

    _1425db5b0_CallbackWrapper(_1425db5b0_CallbackWrapper& o)
        : _1425db5b0_Base(o)
    {
        vtbl = DAT_1430495d8;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _1425db5b0_CallbackWrapper* MoveClone();
};

_1425db5b0_CallbackWrapper* _1425db5b0_CallbackWrapper::MoveClone() {
    return new _1425db5b0_CallbackWrapper(*this);
}
}   // namespace f4m_1425db5b0

// @f4 0x1425db660
namespace f4m_1425db660 {
// src: PC_PDB_2019 0x1425db660
namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

namespace CMS {
class Message;
}

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedVector<CMS::Message, 5, 1, _impl::StdAllocator<CMS::Message> > MessageVector;
typedef Callback<UniquePtr<MessageVector>, HttpResponseInfo> MessageCallback;
typedef CallbackBind<MessageCallback, BSPlatform::BSCoreServicesManager> MessageCallbackBind;

template UniquePtr<MessageCallback> UniquePtr<MessageCallbackBind>::StaticCast<MessageCallback, MessageCallbackBind>(
    UniquePtr<MessageCallbackBind>&& ptr,
    void (*newDeleter)(MessageCallback*));

} // namespace bnet
}   // namespace f4m_1425db660

// @f4 0x1425db690
namespace f4m_1425db690 {
extern const char DAT_1425db320[];
void FUN_1425db660(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425db690(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425db660(self, input, DAT_1425db320, key, 0);
    return self;
}
}   // namespace f4m_1425db690

// @f4 0x1425db6c0
namespace f4m_1425db6c0 {
// src: PC_PDB_2019 0x1425db6c0
namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

namespace Status {
class ExtServerStatusResult;
}

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        return UniquePtr<To>(UniquePtr<To>(static_cast<To*>(ptr.Release()), newDeleter));
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<Status::ExtServerStatusResult>, HttpResponseInfo> ExtServerStatusCallback;
typedef CallbackBind<ExtServerStatusCallback, BSPlatform::BSCoreServicesManager> ExtServerStatusCallbackBind;

template UniquePtr<ExtServerStatusCallback> UniquePtr<ExtServerStatusCallbackBind>::StaticCast<ExtServerStatusCallback, ExtServerStatusCallbackBind>(
    UniquePtr<ExtServerStatusCallbackBind>&& ptr,
    void (*newDeleter)(ExtServerStatusCallback*));

} // namespace bnet
}   // namespace f4m_1425db6c0

// @f4 0x1425db6f0
namespace f4m_1425db6f0 {
extern const char DAT_1425db350[];
void FUN_1425db6c0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425db6f0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425db6c0(self, input, DAT_1425db350, key, 0);
    return self;
}
}   // namespace f4m_1425db6f0

// @f4 0x1425db720
namespace f4m_1425db720 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425db720(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425db720

// @f4 0x1425db790
namespace f4m_1425db790 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425db790(size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425db790

// @f4 0x1425db850
namespace f4m_1425db850 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143049698;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425db850(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143049698;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425db850

// @f4 0x1425db8d0
namespace f4m_1425db8d0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430496d8;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425db8d0(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430496d8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425db8d0

// @f4 0x1425db950
namespace f4m_1425db950 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143049698;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425db950(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143049698;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425db950

// @f4 0x1425db9d0
namespace f4m_1425db9d0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430496d8;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425db9d0(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430496d8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425db9d0

// @f4 0x1425dba50
namespace f4m_1425dba50 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143049698;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425dba50(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143049698;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425dba50

// @f4 0x1425dbad0
namespace f4m_1425dbad0 {
// src: PDB 1.10.155
// std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_d63480f72a49d2082d1e27bc3155bb9a>,std::allocator<std::_Func_class<void,enum BSPlatform::BNetResult,unsigned __int64,BSPlatform::BSExternalServerStatusInfo const & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil> > >

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const unsigned char DAT_1430496d8[];

extern void *FUN_141b0efd0(void *manager, unsigned int size, unsigned int alignment, unsigned int zeroed); // src: PDB 1.10.155 MemoryManager::Allocate
extern void FUN_141b0f450(void *cbuffer, unsigned int *fence); // src: PDB 1.10.155 MemoryManager::UpdateInitState

namespace std {
	__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct FuncImpl {
	const void *vtable;
	void *field08;
	void *field10;
};

struct FuncClass {
	char pad[0x18];
	FuncImpl *impl;
};

struct LambdaVal {
	void *eresult;
	void *arStatusInfoOut;
};

void FUN_1425dbad0(FuncClass *func, LambdaVal *val, void *allocator) // src: PDB 1.10.155
{
	FuncImpl *impl;

	if (DAT_1438cce00 != 2) {
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	}

	impl = (FuncImpl *)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, 0);
	if (impl == nullptr) {
		std::_Xbad_alloc();
		__debugbreak();
	}

	impl->vtable = DAT_1430496d8;
	impl->field08 = val->eresult;
	impl->field10 = val->arStatusInfoOut;
	func->impl = impl;
}
}   // namespace f4m_1425dbad0

// @f4 0x1425dbd50
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425dbd50 {
#define _VARIADIC_MAX 10

template<class T, class Allocator> class BSTArray;
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
private:
    const char* data;
};
namespace bnet {
class AsyncOperationProxy {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other) { FUN_1425ada40(other); }
    ~AsyncOperationProxy();
private:
    void FUN_1425ada40(AsyncOperationProxy& other);
    unsigned char observer[24];
    unsigned long long m_operationId;
};
}
namespace BSPlatform {
enum BNetResult : int;
class BSCreation;
struct BSExternalServerStatusInfo;
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
protected:
    BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy)
        : proxy(std::move(aAsyncProxy)), startTime(0), state(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
    }
    BSAsyncRequestBase(BSAsyncRequestBase&& other)
        : proxy(std::move(other.proxy)), startTime(other.startTime),
          name(std::move(other.name)), state(other.state) {}
private:
    bnet::AsyncOperationProxy proxy;
    long long startTime;
    BSFixedString name;
    unsigned state;
};
template<class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
    BSAsyncRequest(BSAsyncRequest&& other);
private:
    Callback callback;
};
typedef std::function<void (BNetResult, unsigned long long, const BSExternalServerStatusInfo&)> RequestCallback;
// src: PC_PDB_2019 0x1425dbd50
template<> BSAsyncRequest<RequestCallback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, RequestCallback&& aCallback)
    : BSAsyncRequestBase(std::move(aAsyncProxy)), callback(std::move(aCallback)) {}
}
}   // namespace f4m_1425dbd50
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425dbe50
namespace f4m_1425dbe50 {
// src: PC_PDB_2019 0x1425dbe50
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_143049518;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_1425dbe50 {
	__forceinline CallbackBase_1425dbe50() {}
	virtual ~CallbackBase_1425dbe50();
};

struct OwnedPtr_1425dbe50 {
	void *ptr;
	void *deleter;
	OwnedPtr_1425dbe50() : ptr(0), deleter(0) {}
	~OwnedPtr_1425dbe50();
};

struct Http_1425dbe50 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_1425dbe50()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_1425dbe50 : CallbackBase_1425dbe50 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_1425dbe50 owned;
	void *field_28;
	Http_1425dbe50 http;

	CallbackStub_1425dbe50(const CallbackStub_1425dbe50 &other);
};

CallbackStub_1425dbe50::CallbackStub_1425dbe50(const CallbackStub_1425dbe50 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (FUN_14259b540(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_1425dbe50

// @f4 0x1425dbfa0
namespace f4m_1425dbfa0 {
// src: PC_PDB_2019 0x1425dbfa0
// Callback copy constructor: store the Callback vtable, copy the two leading fields, leave the
// owning pointer empty, default-init the HttpResponseInfo string slots, and assert that the source
// did not have data set. Class name is unique per address (Q6).
extern void *DAT_1430495a0;
bool FUN_14259b540(const char *expr, const char *a, const char *b, int line);

struct __declspec(novtable) CallbackBase_1425dbfa0 {
	__forceinline CallbackBase_1425dbfa0() {}
	virtual ~CallbackBase_1425dbfa0();
};

struct OwnedPtr_1425dbfa0 {
	void *ptr;
	void *deleter;
	OwnedPtr_1425dbfa0() : ptr(0), deleter(0) {}
	~OwnedPtr_1425dbfa0();
};

struct Http_1425dbfa0 {
	unsigned long long http_30;
	char pad_38[8];
	unsigned long long http_40;
	unsigned char http_48;
	char pad_49[0x207];
	unsigned long long http_250;
	unsigned char http_258;

	Http_1425dbfa0()
	{
		http_30 = 0xffffffffffffffffull;
		http_40 = 0;
		http_48 = 0;
		http_250 = 0;
		http_258 = 0;
	}
};

struct CallbackStub_1425dbfa0 : CallbackBase_1425dbfa0 {
	void *field_08;
	unsigned char m_dataSet;
	char pad_11[7];
	OwnedPtr_1425dbfa0 owned;
	void *field_28;
	Http_1425dbfa0 http;

	CallbackStub_1425dbfa0(const CallbackStub_1425dbfa0 &other);
};

CallbackStub_1425dbfa0::CallbackStub_1425dbfa0(const CallbackStub_1425dbfa0 &other)
	: field_08(other.field_08), m_dataSet(other.m_dataSet), field_28(0)
{
	const bool data_ok = !m_dataSet;
	if (!data_ok) {
		if (FUN_14259b540(
			    "!m_dataSet",
			    "In Callback copy constructor: Copy construction only valid before the data is set.",
			    "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/Callback.h",
			    0x48))
			__debugbreak();
	}
}
}   // namespace f4m_1425dbfa0
