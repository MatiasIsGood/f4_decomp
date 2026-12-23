// src/f4staging/f4blk_142650000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142656010
namespace f4m_142656010 {
struct Input
{
    uint32_t field_0;
    uint32_t field_4;
};

struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void FUN_14260f250(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t FUN_142682670(Input* input);
void* FUN_142679c70(uint32_t first, uint32_t second);
char FUN_142682e30(Input* input);
void FUN_1425fbba0(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* FUN_142656010(Owner* owner, void* output, Input* input, void* extra)
{
    FUN_14260f250(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = FUN_142682670(input);
    void* value = FUN_142679c70(first, second);
    if (FUN_142682e30(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        FUN_1425fbba0(output, &owner->target);
    }
    return output;
}
}   // namespace f4m_142656010

// @f4 0x1426560b0
namespace f4m_1426560b0 {
struct AddFingerprintRequest;
struct Object2;

struct AddFingerprintRequest
{
    uint8_t pad0[0x22648];
    Object2* m22648;
};

struct Object2
{
    uint8_t pad0[0x248];
    unsigned char m248;
};

extern char DAT_14305b070[];
extern char DAT_14305b020[];
extern char DAT_14305afa0[];

const char* FUN_14267f480(AddFingerprintRequest*, int, void*);

const char* FUN_1426560b0(AddFingerprintRequest* apArg1, int apArg2, void* apArg3)
{
    bool is199 = false;
    switch (apArg2)
    {
    case 0x190:
        return DAT_14305afa0;
    case 0x191:
        return DAT_14305b020;
    case 0x199:
        is199 = true;
        break;
    }
    if (is199)
    {
        return DAT_14305b070;
    }
    if (apArg1->m22648 != 0)
    {
        return (const char*)((uint8_t*)apArg1->m22648 + 0x248);
    }
    return FUN_14267f480(apArg1, apArg2, apArg3);
}
}   // namespace f4m_1426560b0

// @f4 0x142656100
namespace f4m_142656100 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned char u10;
	unsigned char u11;
};

struct Arg1
{
	unsigned char u0;
};



void FUN_142656100(Object* apThis, Arg1* apArg1)
{
	apThis->u10 = 1;
	unsigned char v0 = apArg1->u0;
	apThis->u11 = (unsigned char)v0;
}
}   // namespace f4m_142656100

// @f4 0x142656200
namespace f4m_142656200 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142656200 {
    ~Member_142656200() {
        FUN_14260c2a0(this);
    }
};

struct Base_142656200 {
    void* vftable;
    ~Base_142656200() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142656200 : public Base_142656200 {
    char unk08[0x215d0];
    Member_142656200 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142656200();
};

// src: PDB 1.10.155
HttpRequest_142656200::~HttpRequest_142656200() {
    vftable = &DAT_1430593a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142656200

// @f4 0x142656260
namespace f4m_142656260 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142656260 {
    ~Member_142656260() {
        FUN_14260c2a0(this);
    }
};

struct Base_142656260 {
    void* vftable;
    ~Base_142656260() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142656260 : public Base_142656260 {
    char unk08[0x215d0];
    Member_142656260 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142656260() {
        vftable = &DAT_1430593a8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142656260(HttpRequest_142656260* p, unsigned int flags) {
    p->~HttpRequest_142656260();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142656260

// @f4 0x142656470
namespace f4m_142656470 {
// twin propagate: copied from matched 0x14264cd40 (byte-identical normalised body), references renamed positionally

struct LegalDocResponse {
  char pad0[0x248];
  char additionalInfo[1];
};

struct AcceptLegalDocRequest {
  char pad0[0x22648];
  const LegalDocResponse *response;
};

extern const char DAT_143059ea8[];
extern const char DAT_143059ef0[];
extern const char *FUN_14267f480(const AcceptLegalDocRequest *, int, int);

static const char *GetStatusInfo(int statusCode)
{
  switch (statusCode) {
  case 400:
    return DAT_143059ea8;
  case 401:
    return DAT_143059ef0;
  default:
    return 0;
  }
}

const char *FUN_142656470(const AcceptLegalDocRequest *self, int statusCode, int errorCode)
{
  const char *info = GetStatusInfo(statusCode);
  if (info) {
    return info;
  }
  if (self->response) {
    return self->response->additionalInfo;
  }
  return FUN_14267f480(self, statusCode, errorCode);
}
}   // namespace f4m_142656470

// @f4 0x1426564b0
namespace f4m_1426564b0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Object* FUN_1426564b0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg1->u8;
	apThis->u8 = v0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}
}   // namespace f4m_1426564b0

// @f4 0x1426564d0
namespace f4m_1426564d0 {
// FUN_1426564d0: calls the function the global DAT_1465a34b8 points to with 0x470.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_1426564d0()
{
    DAT_1465a34b8(0x470);
}
}   // namespace f4m_1426564d0

// @f4 0x1426564e0
namespace f4m_1426564e0 {
// FUN_1426564e0: calls the function the global DAT_1465a34b8 points to with 0xe88.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_1426564e0()
{
    DAT_1465a34b8(0xe88);
}
}   // namespace f4m_1426564e0

// @f4 0x1426564f0
namespace f4m_1426564f0 {
// FUN_1426564f0: calls the function the global DAT_1465a34b8 points to with 0x22668.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_1426564f0()
{
    DAT_1465a34b8(0x22668);
}
}   // namespace f4m_1426564f0

// @f4 0x142656500
namespace f4m_142656500 {
// FUN_142656500: calls the function the global DAT_1465a34b8 points to with 0x22670.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_142656500()
{
    DAT_1465a34b8(0x22670);
}
}   // namespace f4m_142656500

// @f4 0x142656510
namespace f4m_142656510 {
struct ScriptObject;
void FUN_142656820(ScriptObject* object);

typedef std::unique_ptr<ScriptObject, void (*)(ScriptObject*)> ScriptObjectPtr;

ScriptObjectPtr FUN_142656510(ScriptObject* object)
{
    return ScriptObjectPtr(object, FUN_142656820);
}
}   // namespace f4m_142656510

// @f4 0x142656540
namespace f4m_142656540 {
void* FUN_142656930(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142656510(void* self, void* value);

void* FUN_142656540(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142656930(input, input, settings, extra, 0);
    FUN_142656510(self, value);
    return self;
}
}   // namespace f4m_142656540

// @f4 0x142656570
namespace f4m_142656570 {
void* FUN_1426569e0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142656510(void* self, void* value);

void* FUN_142656570(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426569e0(input, input, settings, extra, 0);
    FUN_142656510(self, value);
    return self;
}
}   // namespace f4m_142656570

// @f4 0x1426565a0
namespace f4m_1426565a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142656850(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426565a0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142656850);
}
}   // namespace f4m_1426565a0

// @f4 0x1426565d0
namespace f4m_1426565d0 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* FUN_142657170(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_1426565a0(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_1426565d0(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_142657170(memory, source) : nullptr;
    FUN_1426565a0(result, created);
    return result;
}
}   // namespace f4m_1426565d0

// @f4 0x142656630
namespace f4m_142656630 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_142656630;
void FUN_1425fdff0(BaseCb_142656630* self, const BaseCb_142656630* other);

struct __declspec(novtable) BaseCb_142656630 {
    virtual ~BaseCb_142656630();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142656630(const BaseCb_142656630& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class UserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142656630 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142656630(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::UserCredentialsAuthenticationFlow> BindT_142656630;

struct SharedPtr_142656630;
void FUN_1426565a0(SharedPtr_142656630* self, BindT_142656630* ptr);

struct SharedPtr_142656630 {
    void* p;
    SharedPtr_142656630(BindT_142656630* ptr) { FUN_1426565a0(this, ptr); }
    ~SharedPtr_142656630();
};

SharedPtr_142656630 Create_142656630(const BindT_142656630& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_142656630));
    return SharedPtr_142656630(new (mem) BindT_142656630(src));
}
}   // namespace f4m_142656630

// @f4 0x142656710
namespace f4m_142656710 {
// src: placeholder name FUN_142656710 (no PDB entry for this address)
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

void FUN_142656710(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_142656710

// @f4 0x142656760
namespace f4m_142656760 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142656760(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142656760

// @f4 0x142656790
namespace f4m_142656790 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142656790(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142656790

// @f4 0x1426567c0
namespace f4m_1426567c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426567c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426567c0

// @f4 0x1426567f0
namespace f4m_1426567f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426567f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426567f0

// @f4 0x142656820
namespace f4m_142656820 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142656820(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142656820

// @f4 0x142656850
namespace f4m_142656850 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142656850(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142656850

// @f4 0x142656880
namespace f4m_142656880 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305b670[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_142656880 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142656880 {
    uint8_t buf[0xA28];
    InnerObj_142656880() { FUN_1425fea60(this); }
    ~InnerObj_142656880();
};

struct SubA_142656880 {
    uint64_t f0;
    uint64_t f8;
    SubA_142656880() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142656880 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142656880() : ptr(0), flag(0) {}
};

struct CallbackBase_142656880 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142656880 inner;
    SubA_142656880 subA;
    SubBuf_142656880 subB;
    SubBuf_142656880 subC;

    CallbackBase_142656880()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142656880();
};

struct CallbackBind_142656880 : CallbackBase_142656880 {
    void* target;
    MemFnPtr_142656880 fn;

    CallbackBind_142656880(void* t, MemFnPtr_142656880 f) : CallbackBase_142656880(), target(t), fn(f) {
        vftable = DAT_14305b670;
    }
};

CallbackBind_142656880 FUN_142656880(void* target, MemFnPtr_142656880 fn) {
    return CallbackBind_142656880(target, fn);
}
}   // namespace f4m_142656880

// @f4 0x142656930
namespace f4m_142656930 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305b638[];
}

struct _142656930_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _142656930_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _142656930_Sub1 {
    uint64_t m00;
    _142656930_Sub1() : m00((uint64_t)-1) {}
};

struct _142656930_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142656930_Sub2() : m00(0), m08(0) {}
};

struct _142656930_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142656930_Zero3 z;
    _142656930_Sub1 s1;
    uint8_t pad38[8];
    _142656930_Sub2 s2;
    uint8_t pad50[0x200];
    _142656930_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142656930_Base(const _142656930_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _142656930_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142656930_CallbackBind : public _142656930_Base {
    _142656930_Tail tail;

    _142656930_CallbackBind(const _142656930_CallbackBind& o)
        : _142656930_Base(o)
    {
        vtbl = DAT_14305b638;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142656930_CallbackBind* Clone();
};

_142656930_CallbackBind* _142656930_CallbackBind::Clone() {
    return new _142656930_CallbackBind(*this);
}
}   // namespace f4m_142656930

// @f4 0x1426569e0
namespace f4m_1426569e0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305b638[];
}

struct _1426569e0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _1426569e0_MovePair(_1426569e0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _1426569e0_Sub1 {
    uint64_t m00;
    _1426569e0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426569e0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426569e0_Sub2() : m00(0), m08(0) {}
};

struct _1426569e0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _1426569e0_MovePair mp;
    uint64_t p28;
    _1426569e0_Sub1 s1;
    uint8_t pad38[8];
    _1426569e0_Sub2 s2;
    uint8_t pad50[0x200];
    _1426569e0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _1426569e0_Base(_1426569e0_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _1426569e0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _1426569e0_CallbackBind : public _1426569e0_Base {
    _1426569e0_Tail tail;

    _1426569e0_CallbackBind(_1426569e0_CallbackBind& o)
        : _1426569e0_Base(o)
    {
        vtbl = DAT_14305b638;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _1426569e0_CallbackBind* MoveClone();
};

_1426569e0_CallbackBind* _1426569e0_CallbackBind::MoveClone() {
    return new _1426569e0_CallbackBind(*this);
}
}   // namespace f4m_1426569e0

// @f4 0x142656aa0
namespace f4m_142656aa0 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_142657170(void*, void*);

void FUN_142656aa0(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_142657170(result, apArg1);
    }
}
}   // namespace f4m_142656aa0

// @f4 0x142656ad0
namespace f4m_142656ad0 {
// Copies a bnet session-auth callback binding into a new heap block (UserCredentialsAuthenticationFlow).
// Reasoned: allocates sizeof(CallbackBind) through the bnet allocator and copy-constructs it.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);

namespace bnet
{
	class SessionAuthResult;
	class HttpResponseInfo;
	class __multiple_inheritance UserCredentialsAuthenticationFlow;
}

void* FUN_1425fdff0(void* callback, const void* other);

namespace bnet
{
	template <class R, class I>
	class __declspec(novtable) Callback
	{
	public:
		Callback(const Callback& other) { FUN_1425fdff0(this, &other); }
		virtual ~Callback();

		char m_body[0xe68];
	};

	template <class C, class L>
	class CallbackBind : public C
	{
	public:
		CallbackBind(const CallbackBind& other) : C(other), m_listener(other.m_listener), m_fct(other.m_fct) {}

		L* m_listener;
		void (L::*m_fct)();
	};

	typedef CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>, UserCredentialsAuthenticationFlow> SessionAuthBind;
}

bnet::SessionAuthBind* FUN_142656ad0(const bnet::SessionAuthBind& other)
{
	return new (DAT_1465a34b8(sizeof(bnet::SessionAuthBind))) bnet::SessionAuthBind(other);
}
}   // namespace f4m_142656ad0

// @f4 0x142656b60
namespace f4m_142656b60 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; its constructor is known by address and the caller supplies the full allocation extent.
class _FUN_1426c2f50 { public: _FUN_1426c2f50(void*,void*,void*,int,void*); };
_FUN_1426c2f50* FUN_142656b60(void* first,void* const& second,void* const& third,const int& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_1426c2f50(first,second,third,fourth,fifth);
}
}   // namespace f4m_142656b60

// @f4 0x142656bf0
namespace f4m_142656bf0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_1426c2c90 { public: _FUN_1426c2c90(void*,void*,void*,void*,unsigned int,void*); };
_FUN_1426c2c90* FUN_142656bf0(void* first,void* const& second,void* const& third,void* const& fourth,const unsigned int& fifth,void* sixth) {
 return new(DAT_1465a34b8(0x22670)) _FUN_1426c2c90(first,second,third,fourth,fifth,sixth);
}
}   // namespace f4m_142656bf0

// @f4 0x142656c90
namespace f4m_142656c90 {
namespace bnet {

class BaseTarget_142656c90 {};
class DerivedSource_142656c90 : public BaseTarget_142656c90 {};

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
bnet::UniquePtr<bnet::BaseTarget_142656c90> FUN_142656c90(
    bnet::UniquePtr<bnet::DerivedSource_142656c90>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142656c90*))
{
    bnet::UniquePtr<bnet::DerivedSource_142656c90> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142656c90>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142656c90>(static_cast<bnet::BaseTarget_142656c90*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142656c90

// @f4 0x142656cc0
namespace f4m_142656cc0 {
struct Request142656cc0;
// The completion callback.
void FUN_1426567f0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142656c90(Request142656cc0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142656cc0 {
    Request142656cc0* FUN_142656cc0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1426567f0 as its callback.
Request142656cc0* Request142656cc0::FUN_142656cc0(void* name, void* unused, void* context)
{
    FUN_142656c90(this, name, FUN_1426567f0, context, 0);
    return this;
}
}   // namespace f4m_142656cc0

// @f4 0x142656cf0
namespace f4m_142656cf0 {
namespace bnet {

class BaseTarget_142656cf0 {};
class DerivedSource_142656cf0 : public BaseTarget_142656cf0 {};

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
bnet::UniquePtr<bnet::BaseTarget_142656cf0> FUN_142656cf0(
    bnet::UniquePtr<bnet::DerivedSource_142656cf0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142656cf0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142656cf0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142656cf0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142656cf0>(static_cast<bnet::BaseTarget_142656cf0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142656cf0

// @f4 0x142656d20
namespace f4m_142656d20 {
extern const char DAT_1425fd830[];
void FUN_142656cf0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142656d20(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142656cf0(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_142656d20
