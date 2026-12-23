// src/f4staging/f4blk_142680000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x142688040
namespace f4m_142688040 {
struct Element_142688040 {
    uint8_t bytes[0x40];
};

struct InsertTag_142688040 {};

struct Iterator_142688040 {
    Element_142688040* ptr;
    Iterator_142688040(Element_142688040* p) : ptr(p) {}
};

struct Vector_142688040;
void FUN_142687530(Vector_142688040* self, Iterator_142688040 where, void* a, void* b, InsertTag_142688040 tag);

struct Vector_142688040 {
    Element_142688040* first;
    Element_142688040* last;
    Element_142688040* end;

    Iterator_142688040 FUN_142688040(Iterator_142688040 where, void* a, void* b);
};

// src: reasoned
Iterator_142688040 Vector_142688040::FUN_142688040(Iterator_142688040 where, void* a, void* b) {
    ptrdiff_t offset = where.ptr - first;
    InsertTag_142688040 tag;
    FUN_142687530(this, where, a, b, tag);
    return Iterator_142688040(first + offset);
}
}   // namespace f4m_142688040

// @f4 0x142688100
namespace f4m_142688100 {
struct Element_142688100 {
    char data[0x40];
};
void FUN_142687890(Element_142688100* first, Element_142688100* middle, Element_142688100* last, void* a, void* b);

// Rotates [first, last) at middle (FUN_142687890), returning where first's element ends up.
Element_142688100* FUN_142688100(Element_142688100* first, Element_142688100* middle, Element_142688100* last)
{
    if (first != middle && middle != last) {
        FUN_142687890(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_142688100

// @f4 0x142688590
namespace f4m_142688590 {
void FUN_1426885f0(void* apThis);

void* FUN_142688590(void* apThis)
{
	FUN_1426885f0(apThis);
	return apThis;
}
}   // namespace f4m_142688590

// @f4 0x1426885b0
namespace f4m_1426885b0 {
// src: PC_PDB_2019 0x1426885b0
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl2_1426885b0 : UnwindBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426885b0();
};

void FUN_1426891b0(void* apThis);

FixedVectorImpl2_1426885b0::FixedVectorImpl2_1426885b0()
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1426891b0(this);
}
}   // namespace f4m_1426885b0

// @f4 0x1426885f0
namespace f4m_1426885f0 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

class FixedStringMove_1426885f0;
extern void FUN_142689220(FixedStringMove_1426885f0* self, const char* s, size_t n);

class FixedStringMove_1426885f0 {
public:
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[33];

    FixedStringMove_1426885f0(FixedStringMove_1426885f0&& other);
    FixedStringMove_1426885f0() : heap(), len(0) {}
};

// FUN_1426885f0 is the move constructor of the 32-character fixed string.
FixedStringMove_1426885f0::FixedStringMove_1426885f0(FixedStringMove_1426885f0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_142689220(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426885f0

// @f4 0x142688680
namespace f4m_142688680 {
// src: PC_PDB_2019 0x142688680
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl2_142688680 : UnwindBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142688680();
};

void FUN_1426891b0(void* apThis);

FixedVectorImpl2_142688680::FixedVectorImpl2_142688680()
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1426891b0(this);
}
}   // namespace f4m_142688680

// @f4 0x142688bb0
namespace f4m_142688bb0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_142688bb0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_142688bb0

// @f4 0x142688bc0
namespace f4m_142688bc0 {
extern "C" {
    extern void* DAT_143048460;
    extern void* DAT_143038348;
}

struct CallbackBase_142688bc0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142688bc0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142688bc0 : public CallbackBase_142688bc0 {
    ~Callback_142688bc0();
};

// src: PDB 1.10.155
Callback_142688bc0::~Callback_142688bc0() {
    vftable = &DAT_143048460;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142688bc0

// @f4 0x142688c10
namespace f4m_142688c10 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142688c10(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142688c10

// @f4 0x142688c40
namespace f4m_142688c40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142688c40(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142688c40

// @f4 0x142688c70
namespace f4m_142688c70 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_142688c70(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_142688c70

// @f4 0x142688cc0
namespace f4m_142688cc0 {
struct RecordStorage;
void FUN_142689f80(RecordStorage*);
struct RecordStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~RecordStorage() { FUN_142689f80(this); }
};

struct InlineRecordList {
    RecordStorage heap;
    size_t inlineSize;
    ~InlineRecordList();
};
void FUN_142689490(InlineRecordList*);
void FUN_14268a1c0(InlineRecordList*);

// src: reasoned from inline and heap element destruction followed by storage release
InlineRecordList::~InlineRecordList() {
    if (heap.begin == heap.end)
        FUN_142689490(this);
    else
        FUN_14268a1c0(this);
    inlineSize = 0;
}
}   // namespace f4m_142688cc0

// @f4 0x142688d00
namespace f4m_142688d00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142688d00(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142688d00

// @f4 0x142688d40
namespace f4m_142688d40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142688d40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142688d40

// @f4 0x142688d80
namespace f4m_142688d80 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142688d80(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142688d80

// @f4 0x142688db0
namespace f4m_142688db0 {
void FUN_142689f80();

void FUN_142688db0(void)
{
    FUN_142689f80();
    return;
}
}   // namespace f4m_142688db0

// @f4 0x142688dc0
namespace f4m_142688dc0 {
// FUN_142688dc0: destructor of bnet::UgcMtxPurchaseFlow.
// src: RTTI ??_R0?AVUgcMtxPurchaseFlow@bnet@@@8 0x1438bb588 (vtables bound in the symbol map)

extern void (*DAT_1465a34c0)(void*);

void FUN_1425fc630(void* pObj);
void FUN_142689490(void* pObj);
void FUN_14268a1c0(void* pObj);
void FUN_142689f80(void* pObj);
void FUN_1429372a8(void* pArray, size_t uiSize, int iCount, void (*pDtor)(void*));
void DAT_1425fc150(void* pItem);

struct RefCountedObject
{
    virtual void Unk0();
    virtual void DeleteThis();
    uint32_t uiUnk08;
    long lRefCount;

    long DecRefCount()
    {
        long lNew = _InterlockedDecrement(&lRefCount);
        if (lNew == 0)
            DeleteThis();
        return lNew;
    }
};

struct RefPtr
{
    RefCountedObject* p;
    ~RefPtr()
    {
        if (p)
            p->DecRefCount();
    }
};

struct CallbackSlot
{
    void* pArg;
    void (*pFunc)(void*);
    ~CallbackSlot()
    {
        if (pFunc)
            pFunc(pArg);
        pArg = 0;
    }
};

struct PtrVector
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    uint64_t uiUnk18;
    ~PtrVector()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        uiUnk18 = 0;
        if (pBegin) {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

struct SlotStorage
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    ~SlotStorage() { FUN_142689f80(this); }
};

struct SlotVector : SlotStorage
{
    uint64_t uiCount;
    ~SlotVector()
    {
        if (pBegin == pEnd)
            FUN_142689490(this);
        else
            FUN_14268a1c0(this);
        uiCount = 0;
    }
};

namespace bnet
{
    enum BNetError { BNetError_None };

    class Job
    {
    public:
        virtual void unk0();
        int64_t iUnk08;
        uint64_t uiUnk10;
    };

    struct IJobCollection { virtual void unk0(); };

    namespace _detail
    {
        struct Composite : Job, IJobCollection
        {
            virtual ~Composite();
            uint64_t uiUnk20;
            uint64_t uiUnk28;
            uint64_t uiUnk30;
            uint64_t uiUnk38;
            uint64_t uiUnk40;
            uint64_t uiUnk48;
            uint64_t uiUnk50;
            uint64_t uiUnk58;
            uint64_t uiUnk60;
            uint64_t uiUnk68;
            uint64_t uiUnk70;
            uint64_t uiUnk78;
            uint64_t uiUnk80;
            uint64_t uiUnk88;
            uint64_t uiUnk90;
            uint64_t uiUnk98;
            uint64_t uiUnkA0;
            uint64_t uiUnkA8;
            uint64_t uiUnkB0;
            uint64_t uiUnkB8;
            uint64_t uiUnkC0;
            uint64_t uiUnkC8;
            uint64_t uiUnkD0;
            uint64_t uiUnkD8;
        };
    }

    template <class T> class UniquePtr { };

    struct QueueSlots
    {
        uint64_t uiSlot00;
        uint64_t uiSlot08;
        uint64_t uiSlot10;
        uint64_t uiSlot18;
        uint64_t uiSlot20;
        uint64_t uiSlot28;
        ~QueueSlots() { FUN_1429372a8(this, 0x18, 2, DAT_1425fc150); }
    };

    template <class T> struct IProducerConsumerQueue
    {
        virtual void unk0();
        uint64_t uiUnk08;
        ~IProducerConsumerQueue() {}
    };

    struct JobQueue : IProducerConsumerQueue<UniquePtr<Job> >
    {
        QueueSlots m_slots;
    };

    struct JobBase : _detail::Composite
    {
        JobQueue m_queue;
    };

    namespace _impl
    {
        class AsyncOperation
        {
        public:
            virtual ~AsyncOperation() {}
            uint64_t uiUnk08;
        };

        template <class T, class E> struct Observable : T
        {
            virtual ~Observable() { FUN_1425fc630(this); }
            uint64_t uiUnk10;
            uint64_t uiUnk18;
        };
    }

    struct UgcMtxPurchaseFlow : JobBase, _impl::Observable<_impl::AsyncOperation, BNetError>
    {
        virtual ~UgcMtxPurchaseFlow();
        int64_t iSnapshot140;
        uint64_t uiUnk148;
        CallbackSlot m_callback;
        uint64_t uiUnk160;
        RefPtr m_ref;
        uint64_t uiUnk170;
        SlotVector m_slots;
        uint64_t uiUnk198;
        uint64_t uiUnk1A0;
        uint64_t uiUnk1A8;
        uint64_t uiUnk1B0;
        uint64_t uiUnk1B8;
        uint64_t uiUnk1C0;
        uint64_t uiUnk1C8;
        uint64_t uiUnk1D0;
        uint64_t uiUnk1D8;
        uint64_t uiUnk1E0;
        uint64_t uiUnk1E8;
        uint64_t uiUnk1F0;
        uint64_t uiUnk1F8;
        uint64_t uiUnk200;
        uint64_t uiUnk208;
        uint64_t uiUnk210;
        uint64_t uiUnk218;
        uint64_t uiUnk220;
        uint64_t uiUnk228;
        uint64_t uiUnk230;
        uint64_t uiUnk238;
        uint64_t uiUnk240;
        uint64_t uiUnk248;
        uint64_t uiUnk250;
        uint64_t uiUnk258;
        uint64_t uiUnk260;
        uint64_t uiUnk268;
        uint64_t uiUnk270;
        uint64_t uiUnk278;
        uint64_t uiUnk280;
        uint64_t uiUnk288;
        uint64_t uiUnk290;
        PtrVector m_vec;
    };

    UgcMtxPurchaseFlow::~UgcMtxPurchaseFlow()
    {
        iSnapshot140 = _InterlockedOr64(&iUnk08, 0);
        FUN_1425fc630(static_cast<_impl::Observable<_impl::AsyncOperation, BNetError>*>(this));
    }
}
}   // namespace f4m_142688dc0

// @f4 0x142688f40
namespace f4m_142688f40 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142689220(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142688f40(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142689220(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142688f40

// @f4 0x142688fb0
namespace f4m_142688fb0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142689220(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142688fb0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142689220(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142688fb0
