// src/f4staging/f4blk_142650000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include <cstdint>

// @f4 0x142652230
namespace f4m_142652230 {
struct FUN_142652230;
void FUN_14260caf0(FUN_142652230* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142652230
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142652230();
};

FUN_142652230::FUN_142652230() :
	bFlag(false)
{
	FUN_14260caf0(this);
}
}   // namespace f4m_142652230

// @f4 0x142652260
namespace f4m_142652260 {
struct FUN_142652260;
void FUN_14260caf0(FUN_142652260* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142652260
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142652260();
};

FUN_142652260::FUN_142652260() :
	bFlag(false)
{
	FUN_14260caf0(this);
}
}   // namespace f4m_142652260

// @f4 0x1426526b0
namespace f4m_1426526b0 {
typedef void (*ReleaseFn_1426526b0)(void*);

struct Handle_1426526b0
{
    Handle_1426526b0(Handle_1426526b0&& other)
        : object(other.object), release(other.release)
    {
        other.object = 0;
        other.release = 0;
    }
    ~Handle_1426526b0()
    {
        if (release)
            release(object);
        object = 0;
    }

    void* object;                   // 0x00
    ReleaseFn_1426526b0 release;    // 0x08
};

struct HandlePair_1426526b0
{
    HandlePair_1426526b0(Handle_1426526b0 a, Handle_1426526b0 b);

    Handle_1426526b0 first;         // 0x00
    Handle_1426526b0 second;        // 0x10
};

HandlePair_1426526b0::HandlePair_1426526b0(Handle_1426526b0 a, Handle_1426526b0 b)
    : first(std::move(a)), second(std::move(b))
{
}
}   // namespace f4m_1426526b0

// @f4 0x142652750
namespace f4m_142652750 {
extern "C" void FUN_14260caf0(void* self, void* arg);

struct Sub_142652750 {
    uint8_t unk00[8];
    void* field08;
    uint8_t field10;
};

struct Cls_142652750 {
    uint32_t field0;
    uint32_t field4;
    uint8_t unk08[0x10];
    void* field18;
    uint8_t field20;
    uint8_t unk21[0x1f7];
    uint8_t unk218[0x10];
    void* field228;
    uint8_t field230;
};

extern "C" Cls_142652750* FUN_142652750(Cls_142652750* self, uint32_t a, uint32_t b, void* c, void* d)
{
    self->field0 = a;
    self->field4 = b;
    Sub_142652750* p = reinterpret_cast<Sub_142652750*>(&self->unk08);
    p->field08 = nullptr;
    p->field10 = 0;
    FUN_14260caf0(p, c);
    Sub_142652750* q = reinterpret_cast<Sub_142652750*>(self->unk218);
    q->field08 = nullptr;
    q->field10 = 0;
    FUN_14260caf0(q, d);
    return self;
}
}   // namespace f4m_142652750

// @f4 0x1426527a0
namespace f4m_1426527a0 {
extern "C" {
    extern void* DAT_14305a4d0;
    extern void* DAT_143038348;
}

struct CallbackBase_1426527a0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1426527a0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1426527a0 : public CallbackBase_1426527a0 {
    ~Callback_1426527a0();
};

// src: PDB 1.10.155
Callback_1426527a0::~Callback_1426527a0() {
    vftable = &DAT_14305a4d0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426527a0

// @f4 0x1426527f0
namespace f4m_1426527f0 {
extern void* DAT_143045de8;
extern void* DAT_143038348;

struct BaseCallbackStub {
    void* vftable;
    uint64_t m_unk08;
    uint64_t m_unk10;

    ~BaseCallbackStub() {
        vftable = &DAT_143038348;
    }
};

struct FUN_1426527f0 : public BaseCallbackStub {
    void* m_context;
    void (*m_cleanup)(void*);

    ~FUN_1426527f0();
};

FUN_1426527f0::~FUN_1426527f0() {
    vftable = &DAT_143045de8;
    if (m_cleanup) {
        m_cleanup(m_context);
    }
    m_context = nullptr;
}
}   // namespace f4m_1426527f0

// @f4 0x142652840
namespace f4m_142652840 {
extern "C" {
    extern void* DAT_14305a4d0;
    extern void* DAT_143038348;
}

struct CallbackBase_142652840 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142652840() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142652840 : public CallbackBase_142652840 {
    ~Callback_142652840();
};

// src: PDB 1.10.155
Callback_142652840::~Callback_142652840() {
    vftable = &DAT_14305a4d0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142652840

// @f4 0x142652890
namespace f4m_142652890 {
struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

void FUN_142653940();
void FUN_142652be0(void*) throw();
extern void* DAT_1465a34c0;

void FUN_142652890(Object* apArg1, void* apArg2)
{
    try
    {
        FUN_142653940();
    }
    catch (...)
    {
        FUN_142652be0(apArg1);
        throw;
    }
    void* begin = apArg1->m0;
    if (begin != 0)
    {
        void* end = apArg1->m8;
        if (begin != end)
        {
            void* cur = begin;
            do
            {
                if (cur != 0)
                {
                    FUN_142652be0(cur);
                }
                cur = (uint8_t*)cur + 0x128;
            } while (cur != end);
        }
        ((void(*)(void*) throw())DAT_1465a34c0)(apArg1->m0);
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        apArg1->m10 = 0;
    }
}
}   // namespace f4m_142652890

// @f4 0x142652910
namespace f4m_142652910 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142652910(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142652910

// @f4 0x142652950
namespace f4m_142652950 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142652950(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142652950

// @f4 0x142652990
namespace f4m_142652990 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142652990(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142652990

// @f4 0x1426529d0
namespace f4m_1426529d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426529d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426529d0

// @f4 0x142652a10
namespace f4m_142652a10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142652a10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142652a10

// @f4 0x142652a50
namespace f4m_142652a50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142652a50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142652a50

// @f4 0x142652a90
namespace f4m_142652a90 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142652a90 {
    uint64_t raw[0x128 / 8];
};

struct Vec_142652a90 {
    Elem_142652a90* first;
    Elem_142652a90* last;
    Elem_142652a90* end;

    void FUN_142652a90();
};

void FUN_142652be0(Elem_142652a90* p);

// src: reasoned name (destroy and free element range)
void Vec_142652a90::FUN_142652a90() {
    Elem_142652a90* p = first;
    if (p) {
        for (Elem_142652a90* q = last; p != q; ++p) {
            if (p) {
                FUN_142652be0(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142652a90

// @f4 0x142652b00
namespace f4m_142652b00 {
extern char DAT_14305a508[],DAT_14305a558[],DAT_14305a568[];
extern void FUN_1425fc630(void*);
extern void FUN_1426befa0(void*);
struct OperationView { void* vtable; unsigned __int64 field08,field10,field18,field20; };
struct AuthenticationStorage { void* jobVtable; __int64 field08; unsigned __int64 field10; void* collectionVtable;  unsigned __int64 field020; unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; unsigned __int64 field0e0; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; OperationView operation;  unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; ~AuthenticationStorage(){FUN_1426befa0(this);} };
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class FUN_142652b00:public AuthenticationStorage { public: CallbackHandle callback; ~FUN_142652b00(); };
// src: RTTI AccountQuickCreateFlow destructor and AuthenticationFlow base cleanup, 0x142652b00
FUN_142652b00::~FUN_142652b00(){jobVtable=DAT_14305a508;collectionVtable=DAT_14305a558;operation.vtable=DAT_14305a568;operation.field20=static_cast<unsigned __int64>(_InterlockedOr64(&field08,0));FUN_1425fc630(&operation);}
}   // namespace f4m_142652b00

// @f4 0x142652b90
namespace f4m_142652b90 {
struct CB
{
    void* ctx;
    void (*fn)(void*);
    ~CB()
    {
        if (fn)
            fn(ctx);
        ctx = 0;
    }
};

struct CBPair
{
    CB a;
    CB b;
    void FUN_142652b90();
};

void CBPair::FUN_142652b90()
{
    this->~CBPair();
}
}   // namespace f4m_142652b90

// @f4 0x142652be0
namespace f4m_142652be0 {
// bnet::_impl::HttpRequestSlot::~HttpRequestSlot (reasoned name: a 0x128-byte Bethesda.net record kept in the
// stride-0x128 slot ranges whose destroy loops call this; layout reasoned from this destructor): releases the two
// owned callback pointers, then frees the three bnet fixed-string buffers.

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString, reduced): heap text once it no longer fits m_local
    template <unsigned int N>
    class FixedString
    {
    public:
        ~FixedString()
        {
            if (m_begin)
            {
                DAT_1465a34c0(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        char* m_begin;      // 00
        char* m_end;        // 08
        char* m_capacity;   // 10
        size_t m_length;    // 18
        char m_local[N];    // 20
    };

    // reasoned: a pointer released through the deleter stored next to it
    struct OwnedPointer
    {
        ~OwnedPointer()
        {
            if (m_deleter)
                m_deleter(m_pointer);
            m_pointer = 0;
        }

        void* m_pointer;              // 00
        void (*m_deleter)(void*);     // 08
    };

    class HttpRequestSlot
    {
    public:
        ~HttpRequestSlot();

        void* m_owner;                // 000
        FixedString<72> m_url;        // 008
        FixedString<32> m_method;     // 070
        FixedString<40> m_body;       // 0b0
        OwnedPointer m_request;       // 0f8
        void* m_context;              // 108
        OwnedPointer m_response;      // 110
        void* m_userData;             // 120
    };

    HttpRequestSlot::~HttpRequestSlot()
    {
    }
}
}
}   // namespace f4m_142652be0

// @f4 0x142652ca0
namespace f4m_142652ca0 {
struct CallbackOwnedPointer142652ca0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142652ca0* MoveCallbackOwnedPointer_142652ca0(CallbackOwnedPointer142652ca0* destination, CallbackOwnedPointer142652ca0* source)
{
    const CallbackOwnedPointer142652ca0::Release sourceRelease = source->release;
    const CallbackOwnedPointer142652ca0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142652ca0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142652ca0

// @f4 0x142652d40
namespace f4m_142652d40 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class BeamUserData;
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

template class Callback<UniquePtr<BeamUserData>, HttpResponseInfo>;

}
}   // namespace f4m_142652d40

// @f4 0x142652db0
namespace f4m_142652db0 {
// FUN_142652db0  // src: reasoned

void FreeDefaultAlignedAllocation(void*);

namespace bnet {

class LegalDocument {};

namespace _impl {
template<class T> class StdAllocator {};
template<class T, int N, int M, class A> class FixedVector {};
}

template<class T> class UniquePtr {
    T* p;
public:
    ~UniquePtr();
};

class HttpResponseInfo {};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template<class T, class U> class Callback : public BaseCallback {
    void* m_pad0;
    void* m_pad1;
    void* m_arg;
    void (*m_fn)(void*);
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
private:
    virtual ~Callback() {
        if (m_fn) m_fn(m_arg);
        m_arg = 0;
    }
};

} // namespace bnet

template class bnet::Callback<
    bnet::UniquePtr< bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >,
    bnet::HttpResponseInfo>;
}   // namespace f4m_142652db0

// @f4 0x142652e20
namespace f4m_142652e20 {
namespace bnet
{
    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}
    };

    class BeamUserData;
    class HttpResponseInfo;

    template <class T>
    class UniquePtr
    {
    };

    template <class R, class A>
    class Callback : public BaseCallback
    {
    public:
        virtual ~Callback()
        {
            if (m_cleanup)
                m_cleanup(m_object);
            m_object = 0;
        }

        void* FUN_142652e20(uint32_t flags);

        char pad08[0x10];
        void* m_object;                 // 0x18
        void (*m_cleanup)(void*);       // 0x20
    };

    typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamCallback;
}

void* bnet::BeamCallback::FUN_142652e20(uint32_t flags)
{
    this->Callback::~Callback();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142652e20

// @f4 0x142652e90
namespace f4m_142652e90 {
void FUN_142652890(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142652e90(void* apArg1, int apArg2)
{
    FUN_142652890(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142652e90

// @f4 0x142652ec0
namespace f4m_142652ec0 {
void FUN_142652b00(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142652ec0(void* apArg1, int apArg2)
{
    FUN_142652b00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142652ec0

// @f4 0x142652f60
namespace f4m_142652f60 {
void FUN_142652be0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142652f60(void* apArg1, int apArg2)
{
    FUN_142652be0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142652f60

// @f4 0x142652f90
namespace f4m_142652f90 {
// src: PC_PDB_2019 0x142652f90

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

class Callback_142652f90 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142652f90> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142652f90::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_142652f90
