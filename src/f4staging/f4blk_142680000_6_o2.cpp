// src/f4staging/f4blk_142680000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1426860f0
namespace f4m_1426860f0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426860f0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426860f0

// @f4 0x142686120
namespace f4m_142686120 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142686120(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142686120

// @f4 0x142686150
namespace f4m_142686150 {
extern "C" {
    extern void* DAT_1430681b8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142686150 {
    ~Member_142686150() {
        FUN_14260c2a0(this);
    }
};

struct Base_142686150 {
    void* vftable;
    ~Base_142686150() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142686150 : public Base_142686150 {
    char unk08[0x215d0];
    Member_142686150 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142686150();
};

// src: PDB 1.10.155
HttpRequest_142686150::~HttpRequest_142686150() {
    vftable = &DAT_1430681b8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142686150

// @f4 0x1426861b0
namespace f4m_1426861b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426861b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426861b0

// @f4 0x1426861f0
namespace f4m_1426861f0 {
extern "C" {
    extern void* DAT_1430681b8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426861f0 {
    ~Member_1426861f0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426861f0 {
    void* vftable;
    ~Base_1426861f0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426861f0 : public Base_1426861f0 {
    char unk08[0x215d0];
    Member_1426861f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426861f0();
};

// src: PDB 1.10.155
HttpRequest_1426861f0::~HttpRequest_1426861f0() {
    vftable = &DAT_1430681b8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426861f0

// @f4 0x142686250
namespace f4m_142686250 {
// src: reasoned name -- releases two owned resources of a compound holder:
// a three-pointer array block freed through the registered cleanup callback,
// and a callback/context pair invoked directly.
typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

class CompoundHolder {
public:
    void* object;          // 0x00
    CleanupFn callback;    // 0x08
    void* arrayObject;     // 0x10
    void* arrayEnd;        // 0x18
    void* arrayCapacity;   // 0x20

    void FUN_142686250();
};

void CompoundHolder::FUN_142686250()
{
    if (this->arrayObject) {
        DAT_1465a34c0(this->arrayObject);
        this->arrayObject = nullptr;
        this->arrayEnd = nullptr;
        this->arrayCapacity = nullptr;
    }
    if (this->callback) {
        this->callback(this->object);
    }
    this->object = nullptr;
}
}   // namespace f4m_142686250

// @f4 0x142686340
namespace f4m_142686340 {
extern "C" {
    extern void* DAT_1430681b8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142686340 {
    ~Member_142686340() {
        FUN_14260c2a0(this);
    }
};

struct Base_142686340 {
    void* vftable;
    ~Base_142686340() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142686340 : public Base_142686340 {
    char unk08[0x215d0];
    Member_142686340 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142686340() {
        vftable = &DAT_1430681b8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142686340(HttpRequest_142686340* p, unsigned int flags) {
    p->~HttpRequest_142686340();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142686340

// @f4 0x1426863c0
namespace f4m_1426863c0 {
extern void (*DAT_1465a34c0)(void*);
extern void FUN_140003110(void* apBlock);

struct ManagedHandle {
    void* pValue;
    void (*pRelease)(void*);

    ~ManagedHandle() {
        if (pRelease) {
            pRelease(pValue);
        }
        pValue = 0;
    }
};

struct ManagedBuffer {
    void* pFirst;
    void* pLast;
    void* pEnd;

    ~ManagedBuffer() {
        if (pFirst) {
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

struct ManagedResource {
    ManagedHandle kHandle;
    ManagedBuffer kBuffer;

    ~ManagedResource() {}

    void* FUN_1426863c0(uint32_t auiFlags);
};

void* ManagedResource::FUN_1426863c0(uint32_t auiFlags) {
    this->~ManagedResource();
    if (auiFlags & 1) {
        FUN_140003110(this);
    }
    return this;
}
}   // namespace f4m_1426863c0

// @f4 0x142686730
namespace f4m_142686730 {
void FUN_142606a30(void*, const char*, void*);
void FUN_142685ac0(void*, const char*, int);

void FUN_142686730(void* apArg1, int apArg2, void* apArg3)
{
    FUN_142685ac0(apArg1, "price_id", apArg2);
    FUN_142606a30(apArg1, "annotation", apArg3);
}
}   // namespace f4m_142686730

// @f4 0x142686770
namespace f4m_142686770 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142686770();
};

void* DataContainer::FUN_142686770()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142686770

// @f4 0x142686790
namespace f4m_142686790 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142686790(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142686790

// @f4 0x1426867b0
namespace f4m_1426867b0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426867b0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426867b0

// @f4 0x1426867c0
namespace f4m_1426867c0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426867c0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426867c0

// @f4 0x1426867d0
namespace f4m_1426867d0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426867d0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426867d0

// @f4 0x1426867e0
namespace f4m_1426867e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426867e0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426867e0

// @f4 0x1426867f0
namespace f4m_1426867f0 {
// A byte buffer with a read position: rewind and empty it.  src: read from the code (std::vector at +0; a sibling
// copy calls std::_Container_base0::_Orphan_all, which vector::clear calls)
struct ByteStream {
    std::vector<char> buffer;
    uint64_t pos;
    bool failed;
};

void FUN_1426867f0(ByteStream* s)
{
    s->pos = 0;
    s->failed = false;
    s->buffer.clear();
}
}   // namespace f4m_1426867f0

// @f4 0x142686810
namespace f4m_142686810 {
void FUN_14260caf0(void* apArg1);

void FUN_142686810(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142686810

// @f4 0x142686840
namespace f4m_142686840 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142686840(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142686840

// @f4 0x142686850
namespace f4m_142686850 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142685d60(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142686850(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142685d60(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142686850

// @f4 0x142686890
namespace f4m_142686890 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142686890(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142686890

// @f4 0x1426869f0
namespace f4m_1426869f0 {
void FUN_1426869f0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426869f0

// @f4 0x142686a00
namespace f4m_142686a00 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142686a00(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142686a00

// @f4 0x142686a10
namespace f4m_142686a10 {
struct Object_142686a10
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142686a10(const Object_142686a10* object)
{
    return object->value;
}
}   // namespace f4m_142686a10

// @f4 0x142686a20
namespace f4m_142686a20 {
struct Object_142686a20
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142686a20(const Object_142686a20* object)
{
    return object->value;
}
}   // namespace f4m_142686a20

// @f4 0x142686a30
namespace f4m_142686a30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142686a30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142686a30

// @f4 0x142686a70
namespace f4m_142686a70 {
// src: PC_PDB_2019 0x142686a70
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl_142686a70 : UnwindBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;
	void* m_p3;

	FixedVectorImpl_142686a70(void* apFirst, void* apLast);
};

void FUN_142687c40(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_142686a70::FixedVectorImpl_142686a70(void* apFirst, void* apLast)
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	FUN_142687c40(this, apFirst, apLast);
}
}   // namespace f4m_142686a70

// @f4 0x142686ad0
namespace f4m_142686ad0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142686d00(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142686ad0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142686d00);
}
}   // namespace f4m_142686ad0

// @f4 0x142686b00
namespace f4m_142686b00 {
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class UgcMtxPurchaseFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return DAT_1465a34b8(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, UgcMtxPurchaseFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_142686b00
{
    ~CallbackHandle_142686b00();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_142686b00 FUN_142686ad0(bnet::HttpResponseCallback* callback);

// Copies a bound UgcMtxPurchaseFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_142686b00 FUN_142686b00(const bnet::ChunkedUploadCallback& callback)
{
    return FUN_142686ad0(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_142686b00

// @f4 0x142686bc0
namespace f4m_142686bc0 {
void* FUN_142686e20(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142686ad0(void* self, void* value);

void* FUN_142686bc0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142686e20(input, input, settings, extra, 0);
    FUN_142686ad0(self, value);
    return self;
}
}   // namespace f4m_142686bc0

// @f4 0x142686bf0
namespace f4m_142686bf0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142686d30(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142686bf0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142686d30);
}
}   // namespace f4m_142686bf0

// @f4 0x142686c20
namespace f4m_142686c20 {
void* FUN_142686ed0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142686bf0(void* self, void* value);

void* FUN_142686c20(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142686ed0(input, input, settings, extra, 0);
    FUN_142686bf0(self, value);
    return self;
}
}   // namespace f4m_142686c20

// @f4 0x142686c50
namespace f4m_142686c50 {
void* FUN_142686f80(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142686bf0(void* self, void* value);

void* FUN_142686c50(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142686f80(input, input, settings, extra, 0);
    FUN_142686bf0(self, value);
    return self;
}
}   // namespace f4m_142686c50

// @f4 0x142686ca0
namespace f4m_142686ca0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142686ca0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142686ca0

// @f4 0x142686cd0
namespace f4m_142686cd0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142686cd0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142686cd0

// @f4 0x142686d00
namespace f4m_142686d00 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142686d00(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142686d00

// @f4 0x142686d30
namespace f4m_142686d30 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142686d30(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142686d30

// @f4 0x142686d80
namespace f4m_142686d80 {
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
class UgcMtxPurchaseFlow;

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

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::UgcMtxPurchaseFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* FUN_142686d80(const BoundCallback* callback)
{
    return new (DAT_1465a34b8(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_142686d80

// @f4 0x142686e20
namespace f4m_142686e20 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_143068930[];
}

struct _142686e20_Sub1 {
    uint64_t m00;
    _142686e20_Sub1() : m00((uint64_t)-1) {}
};

struct _142686e20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142686e20_Sub2() : m00(0), m08(0) {}
};

struct _142686e20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142686e20_Sub1 s1;
    uint8_t pad28[8];
    _142686e20_Sub2 s2;
    uint8_t pad40[0x200];
    _142686e20_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142686e20_Base(_142686e20_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142686e20_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142686e20_CallbackBind : public _142686e20_Base {
    _142686e20_Tail tail;

    _142686e20_CallbackBind(_142686e20_CallbackBind& o)
        : _142686e20_Base(o)
    {
        vtbl = DAT_143068930;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142686e20_CallbackBind* Clone_142686e20();
};

_142686e20_CallbackBind* _142686e20_CallbackBind::Clone_142686e20() {
    return new _142686e20_CallbackBind(*this);
}
}   // namespace f4m_142686e20

// @f4 0x142686f80
namespace f4m_142686f80 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143048460[];
    extern void* DAT_1430688f8[];
}

struct _142686f80_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142686f80_MovePair(_142686f80_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142686f80_Sub1 {
    uint64_t m00;
    _142686f80_Sub1() : m00((uint64_t)-1) {}
};

struct _142686f80_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142686f80_Sub2() : m00(0), m08(0) {}
};

struct _142686f80_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142686f80_MovePair mp;
    uint64_t p28;
    _142686f80_Sub1 s1;
    uint8_t pad38[8];
    _142686f80_Sub2 s2;
    uint8_t pad50[0x200];
    _142686f80_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142686f80_Base(_142686f80_Base& o)
        : vtbl(DAT_143048460), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142686f80_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142686f80_CallbackBind : public _142686f80_Base {
    _142686f80_Tail tail;

    _142686f80_CallbackBind(_142686f80_CallbackBind& o)
        : _142686f80_Base(o)
    {
        vtbl = DAT_1430688f8;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142686f80_CallbackBind* MoveClone();
};

_142686f80_CallbackBind* _142686f80_CallbackBind::MoveClone() {
    return new _142686f80_CallbackBind(*this);
}
}   // namespace f4m_142686f80
