// src/f4staging/f4blk_142610000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142619000
namespace f4m_142619000 {
void* FUN_142619850(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142618fa0(void* self, void* value);

void* FUN_142619000(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142619850(input, input, settings, extra, 0);
    FUN_142618fa0(self, value);
    return self;
}
}   // namespace f4m_142619000

// @f4 0x142619030
namespace f4m_142619030 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142619440(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142619030(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142619440);
}
}   // namespace f4m_142619030

// @f4 0x142619060
namespace f4m_142619060 {
void* FUN_142619910(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142619030(void* self, void* value);

void* FUN_142619060(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142619910(input, input, settings, extra, 0);
    FUN_142619030(self, value);
    return self;
}
}   // namespace f4m_142619060

// @f4 0x142619090
namespace f4m_142619090 {
void* FUN_1426199c0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142619030(void* self, void* value);

void* FUN_142619090(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426199c0(input, input, settings, extra, 0);
    FUN_142619030(self, value);
    return self;
}
}   // namespace f4m_142619090

// @f4 0x1426190c0
namespace f4m_1426190c0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142619470(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426190c0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142619470);
}
}   // namespace f4m_1426190c0

// @f4 0x142619160
namespace f4m_142619160 {
// src: placeholder name FUN_142619160 (no PDB entry for this address)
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

void FUN_142619160(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142619160

// @f4 0x1426191b0
namespace f4m_1426191b0 {
// src: placeholder name FUN_1426191b0 (no PDB entry for this address)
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

void FUN_1426191b0(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_1426191b0

// @f4 0x142619200
namespace f4m_142619200 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142619200(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619200

// @f4 0x142619230
namespace f4m_142619230 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142619230(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619230

// @f4 0x142619260
namespace f4m_142619260 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142619260(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619260

// @f4 0x142619290
namespace f4m_142619290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142619290(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619290

// @f4 0x1426192c0
namespace f4m_1426192c0 {
struct HeapObject
{
    virtual void Destroy(uint32_t deleteFlags);
};

extern void (*DAT_1465a34c0)(void* memory);

void FUN_1426192c0(HeapObject* object)
{
    if (object)
    {
        object->Destroy(0);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426192c0

// @f4 0x1426192f0
namespace f4m_1426192f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426192f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426192f0

// @f4 0x142619320
namespace f4m_142619320 {
extern void* DAT_1465a34c0;

void FUN_1425de070(void* apArg1);

void FUN_142619320(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1425de070(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142619320

// @f4 0x142619350
namespace f4m_142619350 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142619350(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619350

// @f4 0x142619380
namespace f4m_142619380 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142619380(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619380

// @f4 0x1426193b0
namespace f4m_1426193b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426193b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426193b0

// @f4 0x1426193e0
namespace f4m_1426193e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426193e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426193e0

// @f4 0x142619410
namespace f4m_142619410 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142619410(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619410

// @f4 0x142619440
namespace f4m_142619440 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142619440(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142619440

// @f4 0x142619470
namespace f4m_142619470 {
extern void* DAT_1465a34c0;

void FUN_1425de070(void* apArg1);

void FUN_142619470(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1425de070(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142619470

// @f4 0x1426194a0
namespace f4m_1426194a0 {
extern bool DAT_1438b09ad;
extern uint32_t DAT_1438b09b4;

void FUN_1425a7380(void* context, uint32_t channel, const char* tag, const char* format, va_list args);

void FUN_1426194a0(void* context, const char* format, ...)
{
    if (DAT_1438b09ad)
    {
        va_list args;
        va_start(args, format);
        FUN_1425a7380(context, DAT_1438b09b4, "BDK Test", format, args);
    }
}
}   // namespace f4m_1426194a0

// @f4 0x1426194e0
namespace f4m_1426194e0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class DownloadFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::DownloadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* FUN_1426194e0(const BoundCallback* callback)
{
    return new (DAT_1465a34b8(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_1426194e0

// @f4 0x142619580
namespace f4m_142619580 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_143052288[];
}

struct _142619580_Sub1 {
    uint64_t m00;
    _142619580_Sub1() : m00((uint64_t)-1) {}
};

struct _142619580_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142619580_Sub2() : m00(0), m08(0) {}
};

struct _142619580_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142619580_Sub1 s1;
    uint8_t pad28[8];
    _142619580_Sub2 s2;
    uint8_t pad40[0x200];
    _142619580_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142619580_Base(_142619580_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142619580_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142619580_CallbackBind : public _142619580_Base {
    _142619580_Tail tail;

    _142619580_CallbackBind(_142619580_CallbackBind& o)
        : _142619580_Base(o)
    {
        vtbl = DAT_143052288;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142619580_CallbackBind* Clone_142619580();
};

_142619580_CallbackBind* _142619580_CallbackBind::Clone_142619580() {
    return new _142619580_CallbackBind(*this);
}
}   // namespace f4m_142619580

// @f4 0x142619630
namespace f4m_142619630 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143052170[];
    extern void* DAT_1430521a8[];
}

struct _142619630_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142619630_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142619630_Sub1 {
    uint64_t m00;
    _142619630_Sub1() : m00((uint64_t)-1) {}
};

struct _142619630_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142619630_Sub2() : m00(0), m08(0) {}
};

struct _142619630_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142619630_Zero3 z;
    _142619630_Sub1 s1;
    uint8_t pad38[8];
    _142619630_Sub2 s2;
    uint8_t pad50[0x200];
    _142619630_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142619630_Base(const _142619630_Base& o)
        : vtbl(DAT_143052170), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142619630_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142619630_CallbackBind : public _142619630_Base {
    _142619630_Tail tail;

    _142619630_CallbackBind(const _142619630_CallbackBind& o)
        : _142619630_Base(o)
    {
        vtbl = DAT_1430521a8;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142619630_CallbackBind* Clone();
};

_142619630_CallbackBind* _142619630_CallbackBind::Clone() {
    return new _142619630_CallbackBind(*this);
}
}   // namespace f4m_142619630

// @f4 0x1426196e0
namespace f4m_1426196e0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143052170[];
    extern void* DAT_1430521a8[];
}

struct _1426196e0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426196e0_MovePair(_1426196e0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426196e0_Sub1 {
    uint64_t m00;
    _1426196e0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426196e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426196e0_Sub2() : m00(0), m08(0) {}
};

struct _1426196e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426196e0_MovePair mp;
    uint64_t p28;
    _1426196e0_Sub1 s1;
    uint8_t pad38[8];
    _1426196e0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426196e0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426196e0_Base(_1426196e0_Base& o)
        : vtbl(DAT_143052170), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426196e0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426196e0_CallbackBind : public _1426196e0_Base {
    _1426196e0_Tail tail;

    _1426196e0_CallbackBind(_1426196e0_CallbackBind& o)
        : _1426196e0_Base(o)
    {
        vtbl = DAT_1430521a8;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426196e0_CallbackBind* MoveClone();
};

_1426196e0_CallbackBind* _1426196e0_CallbackBind::MoveClone() {
    return new _1426196e0_CallbackBind(*this);
}
}   // namespace f4m_1426196e0

// @f4 0x1426197a0
namespace f4m_1426197a0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_1430521e0[];
    extern void* DAT_143052218[];
}

struct _1426197a0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _1426197a0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _1426197a0_Sub1 {
    uint64_t m00;
    _1426197a0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426197a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426197a0_Sub2() : m00(0), m08(0) {}
};

struct _1426197a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426197a0_Zero3 z;
    _1426197a0_Sub1 s1;
    uint8_t pad38[8];
    _1426197a0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426197a0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426197a0_Base(const _1426197a0_Base& o)
        : vtbl(DAT_1430521e0), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _1426197a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426197a0_CallbackBind : public _1426197a0_Base {
    _1426197a0_Tail tail;

    _1426197a0_CallbackBind(const _1426197a0_CallbackBind& o)
        : _1426197a0_Base(o)
    {
        vtbl = DAT_143052218;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426197a0_CallbackBind* Clone();
};

_1426197a0_CallbackBind* _1426197a0_CallbackBind::Clone() {
    return new _1426197a0_CallbackBind(*this);
}
}   // namespace f4m_1426197a0

// @f4 0x142619850
namespace f4m_142619850 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_1430521e0[];
    extern void* DAT_143052218[];
}

struct _142619850_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142619850_MovePair(_142619850_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142619850_Sub1 {
    uint64_t m00;
    _142619850_Sub1() : m00((uint64_t)-1) {}
};

struct _142619850_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142619850_Sub2() : m00(0), m08(0) {}
};

struct _142619850_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142619850_MovePair mp;
    uint64_t p28;
    _142619850_Sub1 s1;
    uint8_t pad38[8];
    _142619850_Sub2 s2;
    uint8_t pad50[0x200];
    _142619850_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142619850_Base(_142619850_Base& o)
        : vtbl(DAT_1430521e0), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142619850_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142619850_CallbackBind : public _142619850_Base {
    _142619850_Tail tail;

    _142619850_CallbackBind(_142619850_CallbackBind& o)
        : _142619850_Base(o)
    {
        vtbl = DAT_143052218;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142619850_CallbackBind* MoveClone();
};

_142619850_CallbackBind* _142619850_CallbackBind::MoveClone() {
    return new _142619850_CallbackBind(*this);
}
}   // namespace f4m_142619850

// @f4 0x142619910
namespace f4m_142619910 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b4d8[];
    extern void* DAT_143052250[];
}

struct _142619910_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142619910_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142619910_Sub1 {
    uint64_t m00;
    _142619910_Sub1() : m00((uint64_t)-1) {}
};

struct _142619910_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142619910_Sub2() : m00(0), m08(0) {}
};

struct _142619910_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142619910_Zero3 z;
    _142619910_Sub1 s1;
    uint8_t pad38[8];
    _142619910_Sub2 s2;
    uint8_t pad50[0x200];
    _142619910_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142619910_Base(const _142619910_Base& o)
        : vtbl(DAT_14303b4d8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142619910_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142619910_CallbackBind : public _142619910_Base {
    _142619910_Tail tail;

    _142619910_CallbackBind(const _142619910_CallbackBind& o)
        : _142619910_Base(o)
    {
        vtbl = DAT_143052250;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142619910_CallbackBind* Clone();
};

_142619910_CallbackBind* _142619910_CallbackBind::Clone() {
    return new _142619910_CallbackBind(*this);
}
}   // namespace f4m_142619910

// @f4 0x1426199c0
namespace f4m_1426199c0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b4d8[];
    extern void* DAT_143052250[];
}

struct _1426199c0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426199c0_MovePair(_1426199c0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426199c0_Sub1 {
    uint64_t m00;
    _1426199c0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426199c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426199c0_Sub2() : m00(0), m08(0) {}
};

struct _1426199c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426199c0_MovePair mp;
    uint64_t p28;
    _1426199c0_Sub1 s1;
    uint8_t pad38[8];
    _1426199c0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426199c0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426199c0_Base(_1426199c0_Base& o)
        : vtbl(DAT_14303b4d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426199c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426199c0_CallbackBind : public _1426199c0_Base {
    _1426199c0_Tail tail;

    _1426199c0_CallbackBind(_1426199c0_CallbackBind& o)
        : _1426199c0_Base(o)
    {
        vtbl = DAT_143052250;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426199c0_CallbackBind* MoveClone();
};

_1426199c0_CallbackBind* _1426199c0_CallbackBind::MoveClone() {
    return new _1426199c0_CallbackBind(*this);
}
}   // namespace f4m_1426199c0

// @f4 0x142619a80
namespace f4m_142619a80 {
class Obj_FUN_14269a770
{
public:
    Obj_FUN_14269a770(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*DAT_1465a34b8)(size_t);

Obj_FUN_14269a770* FUN_142619a80(void* a1, void* a2, void* a3, const uint32_t& a4, void* a5)
{
    return new (DAT_1465a34b8(sizeof(Obj_FUN_14269a770))) Obj_FUN_14269a770(a1, a2, a3, a4, a5);
}
}   // namespace f4m_142619a80

// @f4 0x142619b10
namespace f4m_142619b10 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern "C" AllocateFn DAT_1465a34b8;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace FUN_14269d010 {
struct Request {
    char storage[0x22668];
    Request(__int64 globalInfo, __int64 internalUser, __int64 fileLocation,
            unsigned int platform, __int64 callback);
};
}

namespace bnet { namespace _impl { namespace Memory {
// New<CdpKeyRequest, GlobalInfo&, InternalUser&, CdpFileLocation&, Platform&, CallbackBind&&>  // src: PDB 1.10.155
__int64 New(__int64 globalInfo, __int64 internalUser, __int64 fileLocation,
            const unsigned int* platform, __int64 callback)
{
    void* memory = (void*)DAT_1465a34b8(0x22668);
    return (__int64)new (memory) FUN_14269d010::Request(
        globalInfo, internalUser, fileLocation, *platform, callback);
}
}}}
}   // namespace f4m_142619b10

// @f4 0x142619ba0
namespace f4m_142619ba0 {
extern void* (*DAT_1465a34b8)(size_t);
struct ContextPrefix {  unsigned __int64 field000; unsigned __int64 field008; unsigned __int64 field010; unsigned __int64 field018; unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; };
struct AllocationInterface { unsigned __int64 field00; };
struct FactoryContext:public ContextPrefix,public AllocationInterface {};
class _FUN_1425de040 { public: _FUN_1425de040(AllocationInterface*,void*,void*,void*,void*); };
_FUN_1425de040* FUN_142619ba0(FactoryContext* const& first,void* const& second,void* const& third,void* const& fourth,void* const& fifth) {
 return new(DAT_1465a34b8(0x30)) _FUN_1425de040(static_cast<AllocationInterface*>(first),second,third,fourth,fifth);
}
}   // namespace f4m_142619ba0

// @f4 0x142619c40
namespace f4m_142619c40 {
extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook
extern void (*DAT_1465a34c0)(void* p);                   // bnet free hook

namespace bnet
{
    // The 0x408-byte object this factory builds; its constructor is unnamed in the symbol map.
    namespace FUN_14261f260
    {
        struct Object
        {
            Object(void* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7);


            char data[0x408];
        };
    }
    using FUN_14261f260::Object;

    // Allocates the object through the bnet allocation hook and constructs it from the arguments. Real name unknown.
    Object* FUN_142619c40(void* const& arArg1, void* const& arArg2, void* const& arArg3, void* const& arArg4,
                          void* apArg5, void* apArg6, void* apArg7)
    {
        Object* pObject = new (DAT_1465a34b8(sizeof(Object))) Object(arArg1, arArg2, arArg3, arArg4, apArg5, apArg6, apArg7);
        return pObject;
    }
}
}   // namespace f4m_142619c40

// @f4 0x142619cf0
namespace f4m_142619cf0 {
// src: reasoned -- allocator + out-of-line constructor family
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426249a0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, unsigned int e, void* f);
};
}

void* FUN_142619cf0(void* p1, void* p2, void** p3, void* p4, int* p5, void* p6)
{
    return new (DAT_1465a34b8(0x22668))
        FUN_1426249a0::Obj(p1, p2, *p3, p4, (unsigned int)*p5, p6);
}
}   // namespace f4m_142619cf0

// @f4 0x142619de0
namespace f4m_142619de0 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142619de0 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142619de0 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142619de0 inner;         // 0x18
};

void FUN_142619de0(Outer142619de0* self, Inner142619de0* other)
{
    self->hasValue = true;

    Inner142619de0& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142619de0* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_142619de0

// @f4 0x142619e30
namespace f4m_142619e30 {
namespace bnet {

class BaseTarget_142619e30 {};
class DerivedSource_142619e30 : public BaseTarget_142619e30 {};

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
bnet::UniquePtr<bnet::BaseTarget_142619e30> FUN_142619e30(
    bnet::UniquePtr<bnet::DerivedSource_142619e30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142619e30*))
{
    bnet::UniquePtr<bnet::DerivedSource_142619e30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142619e30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142619e30>(static_cast<bnet::BaseTarget_142619e30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142619e30

// @f4 0x142619e60
namespace f4m_142619e60 {
extern const char DAT_142587520[];
void FUN_142619e30(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142619e60(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142619e30(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_142619e60

// @f4 0x142619e90
namespace f4m_142619e90 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

template <class T>
struct UniquePtr {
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

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> FUN_142619e90(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    bnet::UniquePtr<bnet::TargetObject> tmp(ptr.Release(), newDeleter);
    bnet::UniquePtr<bnet::TargetObject> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_142619e90

// @f4 0x142619ec0
namespace f4m_142619ec0 {
struct Request142619ec0;
// The completion callback.
void FUN_142619350(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142619e90(Request142619ec0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142619ec0 {
    Request142619ec0* FUN_142619ec0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142619350 as its callback.
Request142619ec0* Request142619ec0::FUN_142619ec0(void* name, void* unused, void* context)
{
    FUN_142619e90(this, name, FUN_142619350, context, 0);
    return this;
}
}   // namespace f4m_142619ec0

// @f4 0x142619ef0
namespace f4m_142619ef0 {
namespace bnet {

class BaseTarget_142619ef0 {};
class DerivedSource_142619ef0 : public BaseTarget_142619ef0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142619ef0> FUN_142619ef0(
    bnet::UniquePtr<bnet::DerivedSource_142619ef0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142619ef0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142619ef0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142619ef0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142619ef0>(static_cast<bnet::BaseTarget_142619ef0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142619ef0

// @f4 0x142619f20
namespace f4m_142619f20 {
struct Request142619f20;
// The completion callback.
void FUN_142619380(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142619ef0(Request142619f20* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142619f20 {
    Request142619f20* FUN_142619f20(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142619380 as its callback.
Request142619f20* Request142619f20::FUN_142619f20(void* name, void* unused, void* context)
{
    FUN_142619ef0(this, name, FUN_142619380, context, 0);
    return this;
}
}   // namespace f4m_142619f20

// @f4 0x142619f50
namespace f4m_142619f50 {
namespace bnet {

class BaseTarget_142619f50 {};
class DerivedSource_142619f50 : public BaseTarget_142619f50 {};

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
bnet::UniquePtr<bnet::BaseTarget_142619f50> FUN_142619f50(
    bnet::UniquePtr<bnet::DerivedSource_142619f50>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142619f50*))
{
    bnet::UniquePtr<bnet::DerivedSource_142619f50> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142619f50>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142619f50>(static_cast<bnet::BaseTarget_142619f50*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142619f50

// @f4 0x142619f80
namespace f4m_142619f80 {
struct Request142619f80;
// The completion callback.
void FUN_1425875b0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142619f50(Request142619f80* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142619f80 {
    Request142619f80* FUN_142619f80(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425875b0 as its callback.
Request142619f80* Request142619f80::FUN_142619f80(void* name, void* unused, void* context)
{
    FUN_142619f50(this, name, FUN_1425875b0, context, 0);
    return this;
}
}   // namespace f4m_142619f80

// @f4 0x142619fb0
namespace f4m_142619fb0 {
namespace bnet {

class BaseTarget_142619fb0 {};
class DerivedSource_142619fb0 : public BaseTarget_142619fb0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142619fb0> FUN_142619fb0(
    bnet::UniquePtr<bnet::DerivedSource_142619fb0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142619fb0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142619fb0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142619fb0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142619fb0>(static_cast<bnet::BaseTarget_142619fb0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142619fb0

// @f4 0x142619fe0
namespace f4m_142619fe0 {
void FUN_1425fbb30();

class Object_142619fe0
{
public:
    Object_142619fe0* FUN_142619fe0(void* arg, void* unused, void* c);
    void FUN_142619fb0(void* arg, void (*callback)(), void* c, int flags);
};

Object_142619fe0* Object_142619fe0::FUN_142619fe0(void* arg, void* unused, void* c)
{
    FUN_142619fb0(arg, FUN_1425fbb30, c, 0);
    return this;
}
}   // namespace f4m_142619fe0
