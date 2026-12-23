// src/f4staging/f4blk_1426b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426be020
namespace f4m_1426be020 {
struct ResponseInfo;
void FUN_1426a90a0(ResponseInfo* info, const ResponseInfo* other);

// src: RTTI bnet::Callback<FixedString, HttpResponseInfo>
extern void* DAT_143070020[];

// src: RTTI bnet::HttpResponseInfo
struct ResponseInfo {
    void* unknown000[9];
    ResponseInfo(const ResponseInfo& other) { FUN_1426a90a0(this, &other); }
};

// A fixed-capacity string.  src: RTTI bnet::FixedString
struct FixedString {
    uint64_t length;
    char data[0x208];
    FixedString() : length(0) { data[0] = 0; }
};

// src: RTTI bnet::Callback
struct CallbackHead {
    void** vtable;
    CallbackHead() { vtable = DAT_143070020; }
    ~CallbackHead();
};

// src: RTTI bnet::Callback
struct Callback : CallbackHead {
    void* function;
    bool enabled;
    ResponseInfo info;
    void* context;
    int64_t id;
    char unknown070[8];
    FixedString text;
    FixedString error;

    Callback(const Callback& other);
};

Callback::Callback(const Callback& other)
    : function(other.function), enabled(other.enabled), info(other.info), context(other.context),
      id(-1)
{
}
}   // namespace f4m_1426be020

// @f4 0x1426be260
namespace f4m_1426be260 {
struct Object
{
	void** pVtable;
	char pad08[0x488];
	unsigned __int64 u490;
	unsigned __int64 u498;
	unsigned __int64 u4a0;
};

struct Source
{
	char pad00[0x490];
	unsigned __int64 u490;
	unsigned __int64 u498;
	unsigned __int64 u4a0;
};

void FUN_1426be020(Object* apThis, Source* apOther);
extern void* DAT_143070180[];

Object* FUN_1426be260(Object* apThis, Source* apOther)
{
	FUN_1426be020(apThis, apOther);
	apThis->pVtable = DAT_143070180;
	apThis->u490 = apOther->u490;
	apThis->u498 = apOther->u498;
	apThis->u4a0 = apOther->u4a0;
	return apThis;
}
}   // namespace f4m_1426be260

// @f4 0x1426be7d0
namespace f4m_1426be7d0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString1800 {
    StringHeapStorage heap;
    size_t length;
    char local[1800];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_1426bf740(const char*, size_t);
    InlineString1800(const InlineString1800& other);
};

// src: reasoned from inline character capacity and string append
InlineString1800::InlineString1800(const InlineString1800& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_1426bf740(other.data(), other.size());
}
}   // namespace f4m_1426be7d0

// @f4 0x1426be830
namespace f4m_1426be830 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineStringValue1800 {
    StringHeapStorage heap;
    size_t length;
    char local[1800];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_1426bf740(const char*, size_t);
    InlineStringValue1800(const InlineStringValue1800& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue1800::InlineStringValue1800(const InlineStringValue1800& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_1426bf740(other.data(), other.size());
}
}   // namespace f4m_1426be830

// @f4 0x1426beb60
namespace f4m_1426beb60 {
struct BnetHeapCharVector
{
    char* pFirst;
    char* pLast;
    char* pEnd;

    BnetHeapCharVector()
        : pFirst(0), pLast(0), pEnd(0)
    {
    }

    ~BnetHeapCharVector();

    void Clear()
    {
        pLast = pFirst;
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(pEnd - pFirst);
    }
};

class BnetFixedString
{
public:
    BnetHeapCharVector m_heap;
    size_t m_length;
    char m_inlineBuf[8];

    const char* CStr() const
    {
        return m_heap.Capacity() != 0 ? m_heap.pFirst : m_inlineBuf;
    }

    size_t Length() const
    {
        return m_length;
    }

    void FUN_1426bf740(const char* apStr, size_t auiLen);

    BnetFixedString(const BnetFixedString& arOther)
        : m_heap(), m_length(0)
    {
        m_inlineBuf[0] = 0;
        m_heap.Clear();
        FUN_1426bf740(arOther.CStr(), arOther.Length());
    }
};

// src: reasoned name (wrapper copy ctor around bnet::_impl::FixedString member)
class BnetStringHolder
{
public:
    BnetFixedString m_value;

    BnetStringHolder(const BnetStringHolder& arOther);
};

BnetStringHolder::BnetStringHolder(const BnetStringHolder& arOther)
    : m_value(arOther.m_value)
{
}
}   // namespace f4m_1426beb60

// @f4 0x1426bebc0
namespace f4m_1426bebc0 {
extern "C" void* DAT_143070020;
extern "C" void* DAT_143038348;
extern "C" void (*DAT_1465a34c0)(void*);

struct Callback_1426bebc0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern "C" void FUN_1426bebc0(Callback_1426bebc0* self)
{
    self->vtable = &DAT_143070020;
    void* p = self->unk18;
    if (p != nullptr) {
        DAT_1465a34c0(p);
        self->unk18 = nullptr;
        self->unk20 = nullptr;
        self->unk28 = nullptr;
    }
    self->vtable = &DAT_143038348;
}
}   // namespace f4m_1426bebc0

// @f4 0x1426bec00
namespace f4m_1426bec00 {
extern "C" {
    extern void* DAT_1430700d8;
    extern void* DAT_143038348;
}

struct CallbackBase_1426bec00 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1426bec00() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1426bec00 : public CallbackBase_1426bec00 {
    ~Callback_1426bec00();
};

// src: PDB 1.10.155
Callback_1426bec00::~Callback_1426bec00() {
    vftable = &DAT_1430700d8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426bec00

// @f4 0x1426bec50
namespace f4m_1426bec50 {
// bnet::Callback<bnet::_impl::FixedString<40,1,1,bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>::~Callback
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
struct CallbackBuffer_1426bec50
{
    void* first;
    void* last;
    void* end;
    ~CallbackBuffer_1426bec50()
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
    CallbackBuffer_1426bec50 result;
};

}

typedef bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> Callback_1426bec50;

void FUN_1426bec50(Callback_1426bec50* p)
{
    p->Callback_1426bec50::~Callback();
}
}   // namespace f4m_1426bec50

// @f4 0x1426beca0
namespace f4m_1426beca0 {
extern "C" {
    extern void* DAT_143045de8;
    extern void* DAT_143038348;
}

struct CallbackBase_1426beca0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1426beca0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1426beca0 : public CallbackBase_1426beca0 {
    ~Callback_1426beca0();
};

// src: PDB 1.10.155
Callback_1426beca0::~Callback_1426beca0() {
    vftable = &DAT_143045de8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426beca0

// @f4 0x1426becf0
namespace f4m_1426becf0 {
extern "C" {
    extern void* DAT_1430700d8;
    extern void* DAT_143038348;
}

struct CallbackBase_1426becf0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1426becf0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1426becf0 : public CallbackBase_1426becf0 {
    ~Callback_1426becf0();
};

// src: PDB 1.10.155
Callback_1426becf0::~Callback_1426becf0() {
    vftable = &DAT_1430700d8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1426becf0

// @f4 0x1426bed40
namespace f4m_1426bed40 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1426bed40(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1426bed40

// @f4 0x1426bed50
namespace f4m_1426bed50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426bed50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bed50

// @f4 0x1426bed90
namespace f4m_1426bed90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426bed90(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bed90

// @f4 0x1426bedd0
namespace f4m_1426bedd0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426bedd0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bedd0

// @f4 0x1426bee10
namespace f4m_1426bee10 {
struct OwnedPointer1426bee10 {
    void* data;
    void (*release)(void* data);
};

// Hands the data to its release function, if there is one, and forgets it.
void FUN_1426bee10(OwnedPointer1426bee10* pointer)
{
    if (pointer->release)
        pointer->release(pointer->data);
    pointer->data = nullptr;
}
}   // namespace f4m_1426bee10

// @f4 0x1426bee50
namespace f4m_1426bee50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426bee50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bee50

// @f4 0x1426bee90
namespace f4m_1426bee90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426bee90(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bee90

// @f4 0x1426beed0
namespace f4m_1426beed0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426beed0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426beed0

// @f4 0x1426bef10
namespace f4m_1426bef10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426bef10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426bef10

// @f4 0x1426bef50
namespace f4m_1426bef50 {
struct Holder_1426bef50
{
    void* a;
    void (*fa)(void*);
    void* b;
    void (*fb)(void*);
};

void FUN_1426bef50(Holder_1426bef50* h)
{
    try
    {
        if (h->fb)
            h->fb(h->b);
        h->b = 0;
        if (h->fa)
            h->fa(h->a);
        h->a = 0;
    }
    catch (...)
    {
        h->a = 0;
        throw;
    }
}
}   // namespace f4m_1426bef50

// @f4 0x1426befa0
namespace f4m_1426befa0 {
extern char DAT_143070058[],DAT_1430700a8[],DAT_1430700b8[],DAT_14304dc58[],DAT_14304dad0[];
extern void FUN_1425ec3a0(void*);
extern void FUN_1425fc630(void*);
extern void FUN_1425fc150(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct CompositeStorage { void* jobVtable; unsigned __int64 field08,field10; void* collectionVtable;  unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; ~CompositeStorage(){FUN_1425ec3a0(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425fc150);} };
struct ImplStorage { CompositeStorage base; Queue queue; };
struct AsyncOperationStorage { void* vtable; ~AsyncOperationStorage(){vtable=DAT_14304dad0;} };
struct ObservableStorage:public AsyncOperationStorage { unsigned __int64 field08,field10,field18,field20; ~ObservableStorage(){vtable=DAT_14304dc58;FUN_1425fc630(this);} };
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class FUN_1426befa0:public ImplStorage { public: ObservableStorage operation; CallbackHandle callback; ~FUN_1426befa0(); };
// src: RTTI AuthenticationFlow destructor and its Job, IJobCollection and operation vtables, 0x1426befa0
FUN_1426befa0::~FUN_1426befa0(){base.jobVtable=DAT_143070058;base.collectionVtable=DAT_1430700a8;operation.vtable=DAT_1430700b8;FUN_1425fc630(&operation);}
}   // namespace f4m_1426befa0
