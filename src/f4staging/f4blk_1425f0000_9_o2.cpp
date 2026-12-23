// src/f4staging/f4blk_1425f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1425f9040
namespace f4m_1425f9040 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1425f9040 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Payload* p, Deleter d) : m_ptr(p), m_deleter(d) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1425f9040;

Owner FUN_1425f9040(Owner&& source, Deleter newDeleter) {
    return Owner(Owner(source.Release(), newDeleter));
}
}   // namespace f4m_1425f9040

// @f4 0x1425f9070
namespace f4m_1425f9070 {
struct Request1425f9070;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425f9040(Request1425f9070* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425f9070 {
    Request1425f9070* FUN_1425f9070(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request1425f9070* Request1425f9070::FUN_1425f9070(void* name, void* unused, void* context)
{
    FUN_1425f9040(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_1425f9070

// @f4 0x1425f92f0
namespace f4m_1425f92f0 {
void FUN_1425ec320(void* collection);
void FUN_142649ad0(void* lock);
void FUN_1425f1b20(void* buffer);
void FUN_1425afd50(void* buffer);

typedef void (*BufferLifetimeFunction)(void*);
void FUN_142937244(void* buffers, size_t stride, int count,
                   BufferLifetimeFunction construct, BufferLifetimeFunction destroy);

namespace bnet
{
    // src: RTTI
    class __declspec(novtable) Job
    {
    public:
        virtual ~Job();

    private:
        uint64_t reserved08;
        uint64_t reserved10;
    };

    // src: RTTI
    class __declspec(novtable) IJobCollection
    {
    public:
        virtual ~IJobCollection();
    };

    // src: RTTI
    template <class T>
    class UniquePtr;

    namespace ta
    {
        // src: RTTI
        struct ThreadSafe;
    }

    // src: RTTI
    template <class T>
    class __declspec(novtable) IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue();
    };

    // src: reasoned name for the two queue buffers
    struct QueueBuffer
    {
        uint64_t reserved00;
        uint64_t reserved08;
        uint64_t reserved10;
        uint64_t reserved18;
        uint64_t reserved20;
        uint64_t reserved28;
        uint64_t reserved30;
        uint64_t reserved38;
    };

    // src: RTTI
    template <class T, class ThreadingPolicy>
    class ProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        ProducerConsumerQueue() : activeBuffer(0)
        {
            FUN_142937244(buffers, sizeof(QueueBuffer), 2, FUN_1425f1b20, FUN_1425afd50);
        }

        virtual ~ProducerConsumerQueue();

    private:
        int activeBuffer;
        QueueBuffer buffers[2];
    };

    namespace _detail
    {
        // src: reasoned name for the collection lock
        class CollectionLock
        {
        public:
            CollectionLock()
            {
                FUN_142649ad0(this);
            }

        private:
            void* state;
        };

        // src: RTTI
        class __declspec(novtable) Composite : public Job, public IJobCollection
        {
        public:
            Composite()
            {
                FUN_1425ec320(this);
            }

            virtual ~Composite();

        private:
            uint64_t reserved20;
            uint64_t reserved28;
            uint64_t reserved30;
            uint64_t reserved38;
            uint64_t reserved40;
            uint64_t reserved48;
            uint64_t reserved50;
            uint64_t reserved58;
            uint64_t reserved60;
            uint64_t reserved68;
            uint64_t reserved70;
            uint64_t reserved78;
            uint64_t reserved80;
            uint64_t reserved88;
            uint64_t reserved90;
            uint64_t reserved98;
            uint64_t reservedA0;
            uint64_t reservedA8;
            uint64_t reservedB0;
            uint64_t reservedB8;
            uint64_t reservedC0;
            uint64_t reservedC8;
            uint64_t reservedD0;
            uint64_t reservedD8;
        };

        // src: RTTI
        template <class ThreadingPolicy>
        class implComposite : public Composite
        {
        public:
            virtual ~implComposite();

        private:
            CollectionLock collectionLock;
        };
    }

    // src: RTTI
    template <class ThreadingPolicy>
    class Composite : public _detail::implComposite<ThreadingPolicy>
    {
    public:
        Composite();
        virtual ~Composite();

    private:
        ProducerConsumerQueue<UniquePtr<Job>, ThreadingPolicy> pendingJobs;
    };

    // src: RTTI
    template <>
    Composite<ta::ThreadSafe>::Composite()
    {
    }
}
}   // namespace f4m_1425f92f0

// @f4 0x1425f9390
namespace f4m_1425f9390 {
// src: PC_PDB_2019 0x1425f9390
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425f9390 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425f9390();
};

void FUN_1425fa380(void* apThis);

FixedVectorImpl2_1425f9390::FixedVectorImpl2_1425f9390()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425fa380(this);
}
}   // namespace f4m_1425f9390

// @f4 0x1425f93d0
namespace f4m_1425f93d0 {
void FUN_14257a230(void*, void*, void*);

void* FUN_1425f93d0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_14257a230(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f93d0

// @f4 0x1425f9400
namespace f4m_1425f9400 {
// Small-buffer string: header, length, then the inline characters.
struct InlineString
{
    void* vtable;
    uint64_t length;    // 0x08
    char buffer[0x10];  // 0x10
};

void FUN_14257a450(InlineString* string, const char* text, uint64_t length);

// Copy-constructs string from other: starts empty, then assigns other's characters.
InlineString* FUN_1425f9400(InlineString* string, const InlineString* other)
{
    string->length = 0;
    string->buffer[0] = 0;
    FUN_14257a450(string, other->buffer, other->length);
    return string;
}
}   // namespace f4m_1425f9400

// @f4 0x1425f9430
namespace f4m_1425f9430 {
void FUN_1425fa5e0(void*, void*, void*);

void* FUN_1425f9430(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_1425fa5e0(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f9430

// @f4 0x1425f9460
namespace f4m_1425f9460 {
// src: PC_PDB_2019 0x1425f9460
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425f9460 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425f9460();
};

void FUN_1425fa6f0(void* apThis);

FixedVectorImpl2_1425f9460::FixedVectorImpl2_1425f9460()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425fa6f0(this);
}
}   // namespace f4m_1425f9460

// @f4 0x1425f94a0
namespace f4m_1425f94a0 {
// Buffer of a fixed-capacity string: an allocator pointer, the current
// length and the character data. src: reasoned
struct BNetFixedBuffer {
	void* allocator;
	unsigned __int64 length;
	char data;
};

// Appends characters to a fixed-size string buffer. src: reasoned
void FUN_14257a5d0(BNetFixedBuffer* target, const char* text, unsigned __int64 length);

// Clears the buffer and copies in the contents of another one. src: reasoned
BNetFixedBuffer* FUN_1425f94a0(BNetFixedBuffer* target, const BNetFixedBuffer* source)
{
	target->length = 0;
	target->data = 0;
	FUN_14257a5d0(target, &source->data, source->length);
	return target;
}
}   // namespace f4m_1425f94a0

// @f4 0x1425f94d0
namespace f4m_1425f94d0 {
// src: PC_PDB_2019 0x1425f94d0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425f94d0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425f94d0();
};

void FUN_1425fa380(void* apThis);

FixedVectorImpl2_1425f94d0::FixedVectorImpl2_1425f94d0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425fa380(this);
}
}   // namespace f4m_1425f94d0

// @f4 0x1425f9510
namespace f4m_1425f9510 {
void FUN_14257a230(void*, void*, void*);

void* FUN_1425f9510(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_14257a230(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f9510

// @f4 0x1425f9540
namespace f4m_1425f9540 {
void FUN_14257a450(void*, void*, void*);

void* FUN_1425f9540(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_14257a450(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f9540

// @f4 0x1425f9570
namespace f4m_1425f9570 {
void FUN_1425fa5e0(void*, void*, void*);

void* FUN_1425f9570(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_1425fa5e0(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f9570

// @f4 0x1425f95a0
namespace f4m_1425f95a0 {
// src: PC_PDB_2019 0x1425f95a0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425f95a0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425f95a0();
};

void FUN_1425fa6f0(void* apThis);

FixedVectorImpl2_1425f95a0::FixedVectorImpl2_1425f95a0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425fa6f0(this);
}
}   // namespace f4m_1425f95a0

// @f4 0x1425f95e0
namespace f4m_1425f95e0 {
void FUN_14257a5d0(void*, void*, void*);

void* FUN_1425f95e0(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_14257a5d0(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f95e0

// @f4 0x1425f9610
namespace f4m_1425f9610 {
extern void* DAT_14304d5a8[];
extern void* DAT_14304d5f8[];
void FUN_1425f92f0(void* apThis);

void** FUN_1425f9610(void** apThis)
{
	FUN_1425f92f0(apThis);
	apThis[0] = DAT_14304d5a8;
	apThis[3] = DAT_14304d5f8;
	return apThis;
}
}   // namespace f4m_1425f9610

// @f4 0x1425f9640
namespace f4m_1425f9640 {
extern "C" {
    void FUN_142649af0(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_1425f9640(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        FUN_142649af0(value);
    }
    return self;
}
}   // namespace f4m_1425f9640

// @f4 0x1425f9670
namespace f4m_1425f9670 {
extern "C" {
    void FUN_142649b00(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_1425f9670(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        FUN_142649b00(value);
    }
    return self;
}
}   // namespace f4m_1425f9670

// @f4 0x1425f96e0
namespace f4m_1425f96e0 {
namespace bnet {

namespace ta {
struct ThreadSafe;
}

class Job
{
public:
    virtual ~Job();

    Job* volatile m_next;          // 08, cleared with xchg by the ctor
    volatile long m_state;         // 10
    volatile long m_refCount;      // 14
};

class IJobCollection
{
public:
    virtual ~IJobCollection();
};

namespace _detail {
// bnet::_detail::Composite (src: RTTI ??_7Composite@_detail@bnet@@), built by the unbound constructor at this address
namespace FUN_1425ec320 {
class Composite : public Job, public IJobCollection
{
public:
    Composite();
    virtual ~Composite();

    char m_children[0xe0 - 0x20];  // 20, first four pointers zeroed by the ctor
};
}
}

// member at 0xe0, built by the unbound constructor at this address
namespace FUN_142649ad0 {
struct JobList
{
    JobList();
    ~JobList();
};
}

namespace _detail {

template<class Policy>
class implComposite : public FUN_1425ec320::Composite
{
public:
    implComposite();

    FUN_142649ad0::JobList m_jobs;
};

// src: RTTI ??_7?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@6BJob@2@@
template<>
implComposite<ta::ThreadSafe>::implComposite()
{
}

} // namespace _detail
} // namespace bnet
}   // namespace f4m_1425f96e0

// @f4 0x1425f9a90
namespace f4m_1425f9a90 {
extern void* DAT_14304d6c8[];
extern void* DAT_14304d718[];
void FUN_1425f92f0(void* apThis);

void** FUN_1425f9a90(void** apThis)
{
	FUN_1425f92f0(apThis);
	apThis[0] = DAT_14304d6c8;
	apThis[3] = DAT_14304d718;
	return apThis;
}
}   // namespace f4m_1425f9a90

// @f4 0x1425f9ac0
namespace f4m_1425f9ac0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Product;
struct Object2_1425f9ac0;
struct Object3_1425f9ac0;
struct Object4_1425f9ac0;
struct Object5_1425f9ac0;
struct Object6_1425f9ac0;
struct Object7_1425f9ac0;
struct Object8_1425f9ac0;
struct Object9_1425f9ac0;
struct Object10_1425f9ac0;

struct Product
{
    Product(Object2_1425f9ac0* other);
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x10f];
    unsigned char m1b0; // +0x1b0
    uint8_t pad1b1[0x37];
    unsigned char m1e8; // +0x1e8
    uint8_t pad1e9[0x10f];
    unsigned char m2f8; // +0x2f8
    uint8_t pad2f9[0x37];
    unsigned char m330; // +0x330
    uint8_t pad331[0x10f];
    unsigned char m440; // +0x440
    uint8_t pad441[0x37];
    unsigned char m478; // +0x478
    uint8_t pad479[0x10f];
    unsigned char m588; // +0x588
    uint8_t pad589[0x7];
    void* m590; // +0x590
    unsigned char m598; // +0x598
    uint8_t pad599[0x97];
    int m630; // +0x630
    unsigned char m634; // +0x634
};

struct Object2_1425f9ac0
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    uint8_t pad81[0x27];
    void* ma8; // +0xa8
    unsigned char mb0; // +0xb0
    uint8_t padb1[0x107];
    void* m1b8; // +0x1b8
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x2f];
    void* m1f0; // +0x1f0
    unsigned char m1f8; // +0x1f8
    uint8_t pad1f9[0x107];
    void* m300; // +0x300
    unsigned char m308; // +0x308
    uint8_t pad309[0x2f];
    void* m338; // +0x338
    unsigned char m340; // +0x340
    uint8_t pad341[0x107];
    void* m448; // +0x448
    unsigned char m450; // +0x450
    uint8_t pad451[0x2f];
    void* m480; // +0x480
    unsigned char m488; // +0x488
    uint8_t pad489[0xff];
    unsigned char m588; // +0x588
    uint8_t pad589[0x7];
    void* m590; // +0x590
    uint8_t pad598[0x8];
    void* m5a0; // +0x5a0
    unsigned char m5a8; // +0x5a8
    uint8_t pad5a9[0x87];
    int m630; // +0x630
    unsigned char m634; // +0x634
};

struct Object3_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object4_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object5_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object6_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object7_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object8_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object9_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object10_1425f9ac0
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void FUN_14257a230(void*, void*, void*);
void FUN_14257a450(void*, void*, void*);
void FUN_14257a5d0(Object10_1425f9ac0*, void*, void*);
void FUN_14259b920(void*, void*, int);
void FUN_1425fa5e0(Object6_1425f9ac0*, void*, void*);

// src: PDB 1.10.155 0x1425f9ac0 (bnet::Product copy constructor)
Product::Product(Object2_1425f9ac0* other)
{
    Object3_1425f9ac0* sub = (Object3_1425f9ac0*)&this->ma0;
    sub->m8 = 0;
    sub->m10 = 0;
    FUN_14257a230(sub, &other->mb0, other->ma8);
    Object4_1425f9ac0* sub2 = (Object4_1425f9ac0*)&this->m1b0;
    sub2->m8 = 0;
    sub2->m10 = 0;
    FUN_14257a450(sub2, &other->m1c0, other->m1b8);
    Object5_1425f9ac0* sub3 = (Object5_1425f9ac0*)&this->m1e8;
    sub3->m8 = 0;
    sub3->m10 = 0;
    FUN_14257a230(sub3, &other->m1f8, other->m1f0);
    Object6_1425f9ac0* sub4 = (Object6_1425f9ac0*)&this->m2f8;
    sub4->m8 = 0;
    sub4->m10 = 0;
    FUN_1425fa5e0(sub4, &other->m308, other->m300);
    Object7_1425f9ac0* sub5 = (Object7_1425f9ac0*)&this->m330;
    sub5->m8 = 0;
    sub5->m10 = 0;
    FUN_14257a230(sub5, &other->m340, other->m338);
    Object8_1425f9ac0* sub6 = (Object8_1425f9ac0*)&this->m440;
    sub6->m8 = 0;
    sub6->m10 = 0;
    FUN_14257a450(sub6, &other->m450, other->m448);
    Object9_1425f9ac0* sub7 = (Object9_1425f9ac0*)&this->m478;
    sub7->m8 = 0;
    sub7->m10 = 0;
    FUN_14257a230(sub7, &other->m488, other->m480);
    this->m588 = other->m588;
    this->m590 = other->m590;
    Object10_1425f9ac0* sub8 = (Object10_1425f9ac0*)&this->m598;
    sub8->m8 = 0;
    sub8->m10 = 0;
    FUN_14257a5d0(sub8, &other->m5a8, other->m5a0);
    this->m630 = other->m630;
    this->m634 = other->m634;
    FUN_14259b920(other, this, 0x80);
    FUN_14259b920(&other->m80, &this->m80, 0 + 0x20);
}
}   // namespace f4m_1425f9ac0

// @f4 0x1425f9c60
namespace f4m_1425f9c60 {
extern void* DAT_14304d668[];
extern void* DAT_14304d6b8[];
void FUN_1425f92f0(void* apThis);

void** FUN_1425f9c60(void** apThis)
{
	FUN_1425f92f0(apThis);
	apThis[0] = DAT_14304d668;
	apThis[3] = DAT_14304d6b8;
	return apThis;
}
}   // namespace f4m_1425f9c60

// @f4 0x1425f9c90
namespace f4m_1425f9c90 {
extern void* DAT_14304d608[];
extern void* DAT_14304d658[];
void FUN_1425f92f0(void* apThis);

void** FUN_1425f9c90(void** apThis)
{
	FUN_1425f92f0(apThis);
	apThis[0] = DAT_14304d608;
	apThis[3] = DAT_14304d658;
	return apThis;
}
}   // namespace f4m_1425f9c90

// @f4 0x1425f9cc0
namespace f4m_1425f9cc0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425f9cc0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f9cc0

// @f4 0x1425f9cd0
namespace f4m_1425f9cd0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425f9cd0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425f9cd0

// @f4 0x1425f9ce0
namespace f4m_1425f9ce0 {
void FUN_142649b50(void* apObject);

void FUN_1425f9ce0(void** apThis)
{
	if (*apThis)
		FUN_142649b50(*apThis);
}
}   // namespace f4m_1425f9ce0

// @f4 0x1425f9cf0
namespace f4m_1425f9cf0 {
void FUN_142649b60(void* apObject);

void FUN_1425f9cf0(void** apThis)
{
	if (*apThis)
		FUN_142649b60(*apThis);
}
}   // namespace f4m_1425f9cf0

// @f4 0x1425f9d00
namespace f4m_1425f9d00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425f9d00(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f9d00

// @f4 0x1425f9d40
namespace f4m_1425f9d40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425f9d40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f9d40

// @f4 0x1425f9d80
namespace f4m_1425f9d80 {
struct FUN_1425f9d80;
void FUN_1425f3620(FUN_1425f9d80* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1425f9d80
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1425f9d80();
};

FUN_1425f9d80::FUN_1425f9d80() :
	bFlag(false)
{
	FUN_1425f3620(this);
}
}   // namespace f4m_1425f9d80

// @f4 0x1425f9db0
namespace f4m_1425f9db0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1425ab850(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1425f9db0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1425ab850(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1425f9db0

// @f4 0x1425f9e20
namespace f4m_1425f9e20 {
struct BnetBuffer_1425f9e20;
void FUN_1425ab7e0(BnetBuffer_1425f9e20* self);
struct BnetBuffer_1425f9e20 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1425f9e20& Reset();
};
BnetBuffer_1425f9e20& BnetBuffer_1425f9e20::Reset() { Clear(); FUN_1425ab7e0(this); return *this; }
}   // namespace f4m_1425f9e20

// @f4 0x1425f9e50
namespace f4m_1425f9e50 {
struct FUN_1425f9e50;
void FUN_1425f3620(FUN_1425f9e50* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1425f9e50
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1425f9e50();
};

FUN_1425f9e50::FUN_1425f9e50() :
	bFlag(false)
{
	FUN_1425f3620(this);
}
}   // namespace f4m_1425f9e50

// @f4 0x1425f9e80
namespace f4m_1425f9e80 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1425ab850(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_1425f9e80(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1425ab850(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_1425f9e80

// @f4 0x1425f9ef0
namespace f4m_1425f9ef0 {
struct BnetBuffer_1425f9ef0;
void FUN_1425ab7e0(BnetBuffer_1425f9ef0* self);
struct BnetBuffer_1425f9ef0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1425f9ef0& Reset();
};
BnetBuffer_1425f9ef0& BnetBuffer_1425f9ef0::Reset() { Clear(); FUN_1425ab7e0(this); return *this; }
}   // namespace f4m_1425f9ef0

// @f4 0x1425f9f90
namespace f4m_1425f9f90 {
struct DispatchReleaser1425f9f90 { const void* dispatch; };
extern const char DAT_143038348[];
void FUN_140003110(DispatchReleaser1425f9f90* self);

DispatchReleaser1425f9f90* FUN_1425f9f90(DispatchReleaser1425f9f90* self, uint32_t flags)
{
    self->dispatch = DAT_143038348;
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1425f9f90

// @f4 0x1425f9fc0
namespace f4m_1425f9fc0 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallerVoidCdeclBnetInternalBNetBnetInternalBNet; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallerVoidCdeclBnetInternalBNetBnetInternalBNet(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_1425f9fc0

// @f4 0x1425f9ff0
namespace f4m_1425f9ff0 {
extern void FUN_1425ec3a0(void*);
extern void FUN_1425afd50(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet {
class Job; template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; };
}
struct __declspec(novtable) CompositeStorage {  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; unsigned __int64 fielde0; virtual ~CompositeStorage(){FUN_1425ec3a0(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425afd50);} };
struct Record { CompositeStorage composite; Queue queue; };
void* FUN_1425fa070(Record* object,unsigned int flags) {
 object->~Record(); if(flags&1) FreeDefaultAlignedAllocation(object); return object;
}
}   // namespace f4m_1425f9ff0
