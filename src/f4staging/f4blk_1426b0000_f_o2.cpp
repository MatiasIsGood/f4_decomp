// src/f4staging/f4blk_1426b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1426bf070
namespace f4m_1426bf070 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142650980(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1426bf070(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142650980(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf070

// @f4 0x1426bf0e0
namespace f4m_1426bf0e0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1426bf740(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1426bf0e0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1426bf740(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf0e0

// @f4 0x1426bf150
namespace f4m_1426bf150 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142650980(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1426bf150(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142650980(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf150

// @f4 0x1426bf1c0
namespace f4m_1426bf1c0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1426bf740(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1426bf1c0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1426bf740(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf1c0

// @f4 0x1426bf230
namespace f4m_1426bf230 {
struct CallbackOwnedPointer1426bf230 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426bf230* MoveCallbackOwnedPointer_1426bf230(CallbackOwnedPointer1426bf230* destination, CallbackOwnedPointer1426bf230* source)
{
    const CallbackOwnedPointer1426bf230::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426bf230::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426bf230::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426bf230

// @f4 0x1426bf2a0
namespace f4m_1426bf2a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x44f];
    int m470;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x44f];
    int m470;
};

void FUN_1425926e0(Object*, Object2*);
void FUN_142650980(Object*, void*, void*);

Object* FUN_1426bf2a0(Object* apArg1, Object2* apArg2)
{
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m8 = (&apArg1->m0)[0];
    void* __restrict rax = apArg2->m10;
    if (rax != apArg2->m0)
    {
        FUN_1425926e0(apArg1, apArg2);
        apArg1->m18 = apArg2->m18;
    }
    else
    {
        auto t1 = apArg2->m18;
        FUN_142650980(apArg1, &apArg2->m20, (t1));
    }
    apArg2->m18 = 0;
    apArg2->m20 = 0;
    apArg2->m8 = (&apArg2->m0)[0];
    apArg1->m470 = apArg2->m470;
    return apArg1;
}
}   // namespace f4m_1426bf2a0

// @f4 0x1426bf320
namespace f4m_1426bf320 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1426bf740(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1426bf320(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1426bf740(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1426bf320

// @f4 0x1426bf440
namespace f4m_1426bf440 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::`scalar deleting destructor' (written out by hand)
void FreeDefaultAlignedAllocation(void* p); // operator delete
extern void (*DAT_1465a34c0)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer_1426bf440
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer_1426bf440()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer_1426bf440 result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> Callback_1426bf440;

void* FUN_1426bf440(Callback_1426bf440* p, unsigned int flags)
{
    p->Callback_1426bf440::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_1426bf440

// @f4 0x1426bf4b0
namespace f4m_1426bf4b0 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class CdpAuthenticationResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<CdpAuthenticationResult>, HttpResponseInfo>;

}
}   // namespace f4m_1426bf4b0

// @f4 0x1426bf520
namespace f4m_1426bf520 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::`scalar deleting destructor' (written out by hand)
void FreeDefaultAlignedAllocation(void* p); // operator delete
extern void (*DAT_1465a34c0)(void* p); // bnet free

namespace bnet {

namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString;
}

class HttpResponseInfo;

class BaseCallback
{
public:
    virtual ~BaseCallback() {}
    void* pad[2];
};

// The stored result's heap block.
struct CallbackBuffer_1426bf520
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer_1426bf520()
    {
        if (first)
        {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

template <class Result, class Info> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}
    CallbackBuffer_1426bf520 result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> Callback_1426bf520;

void* FUN_1426bf520(Callback_1426bf520* p, unsigned int flags)
{
    p->Callback_1426bf520::~Callback();
    if (flags & 1)
        FreeDefaultAlignedAllocation(p);
    return p;
}
}   // namespace f4m_1426bf520

// @f4 0x1426bf590
namespace f4m_1426bf590 {
// src: placeholder name FUN_1426bf590 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426bf590)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_143045de8;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_1426bf590(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_143045de8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1426bf590

// @f4 0x1426bf600
namespace f4m_1426bf600 {
// src: placeholder name FUN_1426bf600 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426bf600)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_1430700d8;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_1426bf600(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_1430700d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1426bf600

// @f4 0x1426bf670
namespace f4m_1426bf670 {
void FUN_140003110(void *object);

extern void *DAT_143038348;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1426bf670(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_143038348;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1426bf670

// @f4 0x1426bf6a0
namespace f4m_1426bf6a0 {
struct Callback_1426bf6a0
{
    void* data;                 // +0
    void (*pfnRelease)(void*);  // +8

    ~Callback_1426bf6a0()
    {
        if (pfnRelease)
            pfnRelease(data);
        data = 0;
    }
};

class Holder_1426bf6a0
{
public:
    void* FUN_1426bf6a0(uint32_t flags);

    Callback_1426bf6a0 first;       // 0x00
    Callback_1426bf6a0 second;      // 0x10
};

void* Holder_1426bf6a0::FUN_1426bf6a0(uint32_t flags)
{
    this->Holder_1426bf6a0::~Holder_1426bf6a0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1426bf6a0

// @f4 0x1426bf710
namespace f4m_1426bf710 {
// The authentication flow base object. Only the members this unit needs are declared.
// src: RTTI (?AVAuthenticationFlow@bnet@@)
namespace bnet {
class AuthenticationFlow {
public:
    // src: RTTI vtable slot 0, a scalar deleting destructor: it runs the flow's
    // destructor body and then frees the object when the low flag bit is set.
    void* Destroy(unsigned int flags);
};
}

// Tears down the flow's members and restores its base subobjects.  src: RTTI vtable owner
void FUN_1426befa0(bnet::AuthenticationFlow* flow);
// Releases a block returned by the engine's default aligned allocator.
void FreeDefaultAlignedAllocation(void* block);

void* bnet::AuthenticationFlow::Destroy(unsigned int flags)
{
    FUN_1426befa0(this);
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_1426bf710

// @f4 0x1426bf740
namespace f4m_1426bf740 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 1799;
    }

    void FUN_1426bf740(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[1800];
};

void FixedString::FUN_1426bf740(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426bf740

// @f4 0x1426bf970
namespace f4m_1426bf970 {
extern "C" void FUN_142594520(void* self, void* src);

struct Cls_1426bf970 {
    uint8_t unk00[8];
    void* field08;
    uint8_t unk10[4];
    uint32_t field14;
    uint8_t unk18[0x18];
    uint8_t field30[0x108];
    uint8_t field138[0x28];
};

extern "C" void FUN_1426bf970(Cls_1426bf970* self, void* a2, uint8_t* a3)
{
    self->field08 = a2;
    self->field14 = *reinterpret_cast<uint32_t*>(a3 + 4);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = *reinterpret_cast<uint32_t*>(a3);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x18;
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    p[0x20] = 0;
    *reinterpret_cast<uint64_t*>(p + 8) = *reinterpret_cast<uint64_t*>(p);
    FUN_142594520(p, a3 + 0x18);
    uint8_t* q = reinterpret_cast<uint8_t*>(self) + 0x138;
    *reinterpret_cast<uint64_t*>(q + 0x18) = 0;
    q[0x20] = 0;
    *reinterpret_cast<uint64_t*>(q + 8) = *reinterpret_cast<uint64_t*>(q);
    FUN_142594520(q, a3 + 0x228);
}
}   // namespace f4m_1426bf970

// @f4 0x1426bfa00
namespace f4m_1426bfa00 {
struct Object_1426bfa00 {
    uint32_t id;
};
void FUN_1426bf970(Object_1426bfa00* object, void* a, void* b);

// Builds the object through FUN_1426bf970 and stores the id.
void FUN_1426bfa00(Object_1426bfa00* object, uint32_t id, void* a, void* b)
{
    FUN_1426bf970(object, a, b);
    object->id = id;
}
}   // namespace f4m_1426bfa00

// @f4 0x1426bfa30
namespace f4m_1426bfa30 {
// src: PC_PDB_2019 0x1426bfa30

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1426bfa30 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1426bfa30> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1426bfa30::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1426bfa30

// @f4 0x1426bfaa0
namespace f4m_1426bfaa0 {
// src: PC_PDB_2019 0x1426bfaa0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1426bfaa0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1426bfaa0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1426bfaa0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1426bfaa0

// @f4 0x1426bfb10
namespace f4m_1426bfb10 {
struct HttpResponseInfo
{
    uint8_t data[0x48];
};

struct ResponseBody
{
    uint8_t data[0x428];
};

struct RequestHandle;
struct ResponseText;

class FlowBase
{
public:
    virtual ~FlowBase();
};

class FlowListener
{
public:
    virtual ~FlowListener();
};

// Login flow that receives HTTP responses.
class AuthenticationFlow : public FlowBase, public FlowListener
{
};

typedef void (AuthenticationFlow::*ResponseHandler)(RequestHandle* request, HttpResponseInfo* info, ResponseText* text,
                                                     ResponseBody* body);

// Callback bound to a flow member: stores the response and forwards it when invoked.
class BoundResponseCallback
{
public:
    virtual ~BoundResponseCallback();
    virtual void FUN_1426bfb10();

    RequestHandle* request;    // 0x08
    bool prepared;             // 0x10
    uint8_t pad11[7];
    HttpResponseInfo info;     // 0x18
    ResponseText* text;        // 0x60
    ResponseBody body;         // 0x68
    AuthenticationFlow* flow;  // 0x490
    ResponseHandler handler;   // 0x498
};

void FUN_1426bce70(BoundResponseCallback* callback);

// Prepares the stored response if needed, then calls the bound member of the flow with it.
void BoundResponseCallback::FUN_1426bfb10()
{
    ResponseText* responseText = text;
    if (!prepared)
        FUN_1426bce70(this);
    (flow->*handler)(request, &info, responseText, &body);
}
}   // namespace f4m_1426bfb10

// @f4 0x1426bfb60
namespace f4m_1426bfb60 {
// src: PDB 1.10.155

struct UniquePtr_1426bfb60 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_1426bfb60() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_1426bfb60& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_1426bfb60() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_1426bfb60 {
    uint8_t data[0x428];
};

struct BaseA_1426bfb60 { int a; };
struct BaseB_1426bfb60 { int b; };
struct TargetObj_1426bfb60 : BaseA_1426bfb60, BaseB_1426bfb60 {};

struct CallbackBind_1426bfb60 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_1426bfb60 up;
    void* arg2;
    Arg3_1426bfb60 arg3;
    TargetObj_1426bfb60* obj;
    void (TargetObj_1426bfb60::*fn)(void*, UniquePtr_1426bfb60&, void*, const Arg3_1426bfb60&);

    void Call();
};

void CallbackBind_1426bfb60::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_1426bfb60 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_1426bfb60

// @f4 0x1426bfbf0
namespace f4m_1426bfbf0 {
// src: PDB 1.10.155

struct UniquePtr_1426bfbf0 {
    void* ptr;
    void (*deleter)(void*);
    UniquePtr_1426bfbf0() : ptr(0), deleter(0) {}
    __forceinline void Take(UniquePtr_1426bfbf0& other)
    {
        auto takenDeleter = other.deleter;
        other.deleter = 0;
        deleter = takenDeleter;
        auto takenPtr = other.ptr;
        other.ptr = 0;
        ptr = takenPtr;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_1426bfbf0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_1426bfbf0 {
    uint8_t data[0x428];
};

struct BaseA_1426bfbf0 { int a; };
struct BaseB_1426bfbf0 { int b; };
struct TargetObj_1426bfbf0 : BaseA_1426bfbf0, BaseB_1426bfbf0 {};

struct CallbackBind_1426bfbf0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_1426bfbf0 up;
    void* arg2;
    Arg3_1426bfbf0 arg3;
    TargetObj_1426bfbf0* obj;
    void (TargetObj_1426bfbf0::*fn)(void*, UniquePtr_1426bfbf0&, void*, const Arg3_1426bfbf0&);

    void Call();
};

void CallbackBind_1426bfbf0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_1426bfbf0 tmp;
        tmp.Take(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_1426bfbf0

// @f4 0x1426bfc80
namespace f4m_1426bfc80 {
// Does nothing (an empty override or callback).
void FUN_1426bfc80()
{
}
}   // namespace f4m_1426bfc80

// @f4 0x1426bfc90
namespace f4m_1426bfc90 {
// Stand-in for the object whose byte at +0x50 is set.
struct FlagTarget {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    uint8_t flag50; // +0x50
};

void FUN_1426bfc90(FlagTarget* self)
{
    self->flag50 = 1;
}
}   // namespace f4m_1426bfc90

// @f4 0x1426bfca0
namespace f4m_1426bfca0 {
class CallbackBind_1426bfca0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426bed50
{
public:
    ~FUN_1426bed50();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426bfca0Ptr
{
public:
    ~CallbackBind_1426bfca0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfca0* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfca0*);
};

CallbackBind_1426bfca0Ptr FUN_1426bca20(const CallbackBind_1426bfca0& source);
FUN_1426bed50 FUN_1426bdc00(CallbackBind_1426bfca0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfca0.
class CallbackBind_1426bfca0
{
public:
    virtual FUN_1426bed50 Clone() const;
};

// src: PDB 1.10.155 0x1426bfca0
FUN_1426bed50 CallbackBind_1426bfca0::Clone() const
{
    return FUN_1426bdc00(FUN_1426bca20(*this));
}
}   // namespace f4m_1426bfca0

// @f4 0x1426bfd00
namespace f4m_1426bfd00 {
class CallbackBind_1426bfd00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425bdce0
{
public:
    ~FUN_1425bdce0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426bfd00Ptr
{
public:
    ~CallbackBind_1426bfd00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfd00* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfd00*);
};

CallbackBind_1426bfd00Ptr FUN_1426bcb30(const CallbackBind_1426bfd00& source);
FUN_1425bdce0 FUN_1426bdc60(CallbackBind_1426bfd00Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfd00.
class CallbackBind_1426bfd00
{
public:
    virtual FUN_1425bdce0 Clone() const;
};

// src: PDB 1.10.155 0x1426bfd00
FUN_1425bdce0 CallbackBind_1426bfd00::Clone() const
{
    return FUN_1426bdc60(FUN_1426bcb30(*this));
}
}   // namespace f4m_1426bfd00

// @f4 0x1426bfd60
namespace f4m_1426bfd60 {
class CallbackBind_1426bfd60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426bed90
{
public:
    ~FUN_1426bed90();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426bfd60Ptr
{
public:
    ~CallbackBind_1426bfd60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426bfd60* m_ptr;
    void (*m_deleter)(CallbackBind_1426bfd60*);
};

CallbackBind_1426bfd60Ptr FUN_1426bcbc0(const CallbackBind_1426bfd60& source);
FUN_1426bed90 FUN_1426bdcc0(CallbackBind_1426bfd60Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426bfd60.
class CallbackBind_1426bfd60
{
public:
    virtual FUN_1426bed90 Clone() const;
};

// src: PDB 1.10.155 0x1426bfd60
FUN_1426bed90 CallbackBind_1426bfd60::Clone() const
{
    return FUN_1426bdcc0(FUN_1426bcbc0(*this));
}
}   // namespace f4m_1426bfd60

// @f4 0x1426bfdc0
namespace f4m_1426bfdc0 {
class CallbackWrapper_1426bfdc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1426bfdc0Ptr
{
public:
    ~CallbackWrapper_1426bfdc0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1426bfdc0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426bfdc0*);
};

CallbackWrapper_1426bfdc0Ptr FUN_1426bcc50(const CallbackWrapper_1426bfdc0& source);
FUN_142590ef0 FUN_1426bdba0(CallbackWrapper_1426bfdc0Ptr&& source);

// bnet::CallbackWrapper, the instance whose Clone is at 0x1426bfdc0.
class CallbackWrapper_1426bfdc0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1426bfdc0
FUN_142590ef0 CallbackWrapper_1426bfdc0::Clone() const
{
    return FUN_1426bdba0(FUN_1426bcc50(*this));
}
}   // namespace f4m_1426bfdc0

// @f4 0x1426bfe20
namespace f4m_1426bfe20 {
// src: reasoned 0x1426bfe20, bnet::AccountQuickCreateFlow tick (virtual function slot 2)
struct ChildObj_1426bfe20
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void UnknownVirtual18();
	virtual void UnknownVirtual20();
	virtual long long GetValue();
};

struct SubObject_1426bfe20
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual ChildObj_1426bfe20* GetResult();
	uint64_t uiUnknown08;
	uint64_t uiUnknown10;
	uint64_t uiUnknown18;
	uint64_t uiUnknown20;
	uint64_t uiFlags;
};

struct ResultInner_1426bfe20
{
	virtual void UnknownVirtual00();
	virtual void Finish();
};

struct Handler_1426bfe20;

// Holds a result object and its release function; built by FUN_1426bdd20.
struct PendingCall_1426bfe20
{
	~PendingCall_1426bfe20() { if (pFunc) pFunc(pInner); }
	ResultInner_1426bfe20* pInner;
	void (*pFunc)(void*);
	void Dispatch(Handler_1426bfe20* apHandler);   // name is a guess
};

struct Handler_1426bfe20
{
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void Handle(PendingCall_1426bfe20* apResult);
};

class Task_1426bfe20
{
public:
	virtual void UnknownVirtual00();
	virtual void UnknownVirtual08();
	virtual void UnknownVirtual10();
	virtual void UnknownVirtual18();
	virtual void UnknownVirtual20();
	virtual void UnknownVirtual28();
	virtual void UnknownVirtual30();
	virtual ChildObj_1426bfe20* GetChild();
	uint64_t uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
	long long iOffset;
	uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
	uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
	uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8;
	uint64_t uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138;
	ChildObj_1426bfe20* pResult;
	SubObject_1426bfe20* pSub;
	uint64_t uiUnknown150, uiUnknown158;
	Handler_1426bfe20* pHandler;
	uint64_t uiUnknown168;
	uint8_t bFlag;
};

inline void PendingCall_1426bfe20::Dispatch(Handler_1426bfe20* apHandler)
{
	if (apHandler)
		apHandler->Handle(this);
	else
		pInner->Finish();
}

void FUN_1426427e0(Task_1426bfe20* apTask);
void FUN_1425fc720(Task_1426bfe20* apTask);
PendingCall_1426bfe20 FUN_1426bdd20(SubObject_1426bfe20** appSub);

void FUN_1426bfe20(Task_1426bfe20* apTask)
{
	if (apTask->bFlag)
		FUN_1426427e0(apTask);
	FUN_1425fc720(apTask);
	ChildObj_1426bfe20* pChild = apTask->GetChild();
	long long iOffset = apTask->iOffset;
	if (pChild->GetValue() + iOffset == 0) {
		if (apTask->bFlag)
			apTask->pSub->uiFlags = 0x3000000000008;
		apTask->pResult = apTask->pSub->GetResult();
		FUN_1426bdd20(&apTask->pSub).Dispatch(apTask->pHandler);
	}
}
}   // namespace f4m_1426bfe20

// @f4 0x1426bfef0
namespace f4m_1426bfef0 {
namespace bnet
{
// Shared state the flow reports its result into.
struct FlowState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* result;
};

class AuthenticationFlow {
public:
    void FUN_142642860(void* result);
    void FUN_1426bfef0(void* result);

    // Atomic read of the completion value (an interlocked OR with zero).
    int64_t GetCompletion() { return _InterlockedOr64(&completion, 0); }

    FlowState* GetState() { return *reinterpret_cast<FlowState**>(reinterpret_cast<uint8_t*>(this) + 0x148); }

    const void* const* vtable;
    int64_t completion;
};
}

// Completes the flow with the given result unless it has already completed.
void bnet::AuthenticationFlow::FUN_1426bfef0(void* result)
{
    if (!GetCompletion()) {
        GetState()->result = result;
        FUN_142642860(result);
    }
}
}   // namespace f4m_1426bfef0

// @f4 0x1426bff30
namespace f4m_1426bff30 {
struct BufferView {
    BufferView(char* apStart, char* apEnd) : pStart(apStart), pEnd(apEnd) {}
    char* pStart;
    char* pEnd;
};

class Buffer1426bff30 {
public:
    BufferView FUN_1426bff30() const;

    char unknown[0x938];
    char* pHeapData;
    char unknown940[8];
    char* pHeapEnd;
    char* pCursor;
    char inlineData[8];
};

BufferView Buffer1426bff30::FUN_1426bff30() const
{
    char* pStart = pHeapData;
    char* pEnd = pCursor;
    if (pHeapEnd - pStart == 0)
        pStart = (char*)inlineData;
    return BufferView(pStart, pEnd);
}
}   // namespace f4m_1426bff30

// @f4 0x1426bff60
namespace f4m_1426bff60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1426bff60(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1426bff60

// @f4 0x1426bff70
namespace f4m_1426bff70 {
struct UnkObject {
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
    void* unk60;
};

void* FUN_1426bff70(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1426bff70

// @f4 0x1426bff80
namespace f4m_1426bff80 {
struct CallbackView1426bff80
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

void *FUN_1426bff80(const CallbackView1426bff80 *callback)
{
    return callback->value;
}
}   // namespace f4m_1426bff80

// @f4 0x1426bff90
namespace f4m_1426bff90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1426bff90(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1426bff90

// @f4 0x1426bffa0
namespace f4m_1426bffa0 {
struct BufferView {
    BufferView(char* apStart, char* apEnd) : pStart(apStart), pEnd(apEnd) {}
    char* pStart;
    char* pEnd;
};

class Buffer1426bffa0 {
public:
    BufferView FUN_1426bffa0() const;

    char unknown[0x980];
    char* pHeapData;
    char unknown940[8];
    char* pHeapEnd;
    char* pCursor;
    char inlineData[8];
};

BufferView Buffer1426bffa0::FUN_1426bffa0() const
{
    char* pStart = pHeapData;
    char* pEnd = pCursor;
    if (pHeapEnd - pStart == 0)
        pStart = (char*)inlineData;
    return BufferView(pStart, pEnd);
}
}   // namespace f4m_1426bffa0

// @f4 0x1426bffd0
namespace f4m_1426bffd0 {
struct UnkObject {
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
    uint8_t unk58;
};

void* FUN_1426bffd0(UnkObject* self) {
    return &self->unk58;
}
}   // namespace f4m_1426bffd0

// @f4 0x1426bffe0
namespace f4m_1426bffe0 {
// Stand-in for the object whose field at +0x08 is handed back.
struct RefTarget {
    void* unk00;    // +0x00
    void* ptr08;    // +0x08
};

void* FUN_1426bffe0(RefTarget* self)
{
    return self->ptr08;
}
}   // namespace f4m_1426bffe0

// @f4 0x1426bfff0
namespace f4m_1426bfff0 {
// FUN_1426bfff0: 8-byte field getter at offset 0x8.
// src: reasoned â€” plain qword getter shape.
struct Self1426bfff0 {
    void* f00;
    long long value;
};

long long FUN_1426bfff0(Self1426bfff0* self) {
    return self->value;
}
}   // namespace f4m_1426bfff0
