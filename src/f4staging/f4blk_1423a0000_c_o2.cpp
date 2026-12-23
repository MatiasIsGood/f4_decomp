// src/f4staging/f4blk_1423a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1423ac040
namespace f4m_1423ac040 {
// src: PC_PDB_2019 0x1423ac040
class MemMgr_1423ac040
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr_1423ac040* DAT_146577eb0;

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};
}

struct Elem_1423ac040
{
	char m_pad0[0x10];
	Scaleform::RefCountNTSImpl* m_p;
	char m_pad1[8];

	~Elem_1423ac040()
	{
		if (m_p != 0)
			m_p->Release();
	}
};

class Array_1423ac040
{
public:
	Elem_1423ac040* m_pData;
	unsigned __int64 m_uiSize;

	~Array_1423ac040();
};

// src: PC_PDB_2019 0x1423ac040
Array_1423ac040::~Array_1423ac040()
{
	Elem_1423ac040* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem_1423ac040* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem_1423ac040();
			--p;
		} while (--uiCount != 0);
	}

	if (m_pData != 0)
	{
		MemMgr_1423ac040& mgr = *DAT_146577eb0;
		mgr.Free(m_pData);
	}
}
}   // namespace f4m_1423ac040

// @f4 0x1423ac0c0
namespace f4m_1423ac0c0 {
// src: reasoned name. Decrements a reference count and releases through a global manager.
void FUN_14226e9b0(void* obj);

struct RefObj
{
    uint8_t pad[8];    // 0x00
    int32_t refCount;  // 0x08
};
struct Self { RefObj* obj; };
struct Manager { void** vtbl; };
extern Manager* DAT_146577eb0;

void FUN_1423ac0c0(Self* self)
{
    RefObj* o = self->obj;
    if (!o)
        return;
    if (--o->refCount != 0)
        return;
    FUN_14226e9b0(o);
    Manager* m = DAT_146577eb0;
    ((void(*)(Manager*, RefObj*))m->vtbl[12])(m, o);
}
}   // namespace f4m_1423ac0c0

// @f4 0x1423ac100
namespace f4m_1423ac100 {
extern unsigned __int64 DAT_146577eb0; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void FUN_14226ea00(void* pObject); // Scaleform::Render::Text::TextFormat::~TextFormat // src: PDB 1.10.155

struct TextFormat
{
    void* vtable;   // 0x00
    int refCount;   // 0x08
};

// Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::~ConstPtr // src: PDB 1.10.155
void FUN_1423ac100(TextFormat** thisptr)
{
    TextFormat* object = *thisptr;
    if (object != nullptr && --object->refCount == 0)
    {
        FUN_14226ea00(object);
        void** heap = (void**)DAT_146577eb0;
        void** vtable = (void**)*heap;
        ((void(*)(void*, void*))vtable[0xC])(heap, object);
    }
}
}   // namespace f4m_1423ac100

// @f4 0x1423ac1f0
namespace f4m_1423ac1f0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace Render
    {
        namespace Text
        {
            struct Style;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            struct StyleKey
            {
                int Type;
                StringLH Value;
                UPInt HashValue;
            };

            template <class C>
            class StyleHashFunc
            {
            };
        }
    }

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        C Value;
    };

    typedef HashNode<GFx::Text::StyleKey, Render::Text::Style*, GFx::Text::StyleHashFunc<GFx::Text::StyleKey> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::Text::StyleKey, 325>, HashsetNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1423ac1f0
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace f4m_1423ac1f0

// @f4 0x1423ac380
namespace f4m_1423ac380 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1423ac380(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1423ac380

// @f4 0x1423ac420
namespace f4m_1423ac420 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1423ac420(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1423ac420

// @f4 0x1423ac4c0
namespace f4m_1423ac4c0 {
struct Movie;

// Garbage-collected object: reference count in the low 22 bits of the word at 0x20, flags above.
struct CollectedObject
{
    uint8_t headerData[0x20];
    uint32_t refCount;  // 0x20

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
};

void FUN_1420c6790(CollectedObject* object);

// Drops one reference and hands the object to the collector.
inline void ReleaseObject(CollectedObject* object)
{
    if ((object->refCount & 0x3fffff) == 0)
        return;
    --object->refCount;
    FUN_1420c6790(object);
}

// True when the pointer carries the weak tag in bit 0.
inline bool IsTagged(CollectedObject* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

// Host state; set once the movie is shutting down.
struct MovieHost
{
    uint8_t headerData[0xa8];
    bool shuttingDown;  // 0xa8
};

// Pending notification: the host, the movie to notify and the object it concerns.
struct PendingNotify
{
    MovieHost* host;
    Movie* movie;              // 0x08
    CollectedObject* object;   // 0x10 (tagged pointer)

    void FUN_1423ac4c0();
};

void FUN_142081560(Movie* movie, CollectedObject* object);

// Delivers the notification unless the host is shutting down, then drops the object reference.
void PendingNotify::FUN_1423ac4c0()
{
    if (!host->shuttingDown)
    {
        Movie* target = movie;
        CollectedObject* held = object;
        if (held)
            held->AddRef();
        FUN_142081560(target, held);
        if (held && !IsTagged(held))
            ReleaseObject(held);
    }
    if (object)
    {
        if (IsTagged(object))
            object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
        else
            ReleaseObject(object);
    }
}
}   // namespace f4m_1423ac4c0

// @f4 0x1423ac590
namespace f4m_1423ac590 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1423ac590(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1423ac590

// @f4 0x1423ac630
namespace f4m_1423ac630 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1423ac630(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1423ac630

// @f4 0x1423ac6d0
namespace f4m_1423ac6d0 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1423ac6d0(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1423ac6d0

// @f4 0x1423ac770
namespace f4m_1423ac770 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1423ac770(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1423ac770

// @f4 0x1423ac810
namespace f4m_1423ac810 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void FUN_142081560(void* target, Object* object);
extern void FUN_1420c6790(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            FUN_1420c6790(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void FUN_1423ac810(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        FUN_142081560(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            FUN_1420c6790(held);
        }
    }
}
}   // namespace f4m_1423ac810

// @f4 0x1423ac8b0
namespace f4m_1423ac8b0 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void FUN_142081480(void* object, Counter** counter);
void FUN_1421aca00(Counter* counter);

void FUN_1423ac8b0(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        FUN_142081480(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        FUN_1421aca00(counter);
    }
}
}   // namespace f4m_1423ac8b0

// @f4 0x1423ac8f0
namespace f4m_1423ac8f0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload payload;
};

struct SetBoolContext
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload p;
    p.b = value;
    slot->payload = p;
}

void FUN_1423ac8f0(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423ac8f0

// @f4 0x1423ac940
namespace f4m_1423ac940 {
// src: PC_PDB_2019 0x1423ac940  UnboxArgV2<...>::~UnboxArgV2
struct Ctx { uint8_t pad[0x18]; int32_t refCount; };
void FUN_1421aca00(Ctx*);
struct Owner { uint8_t pad[0xa8]; uint8_t skip; };
struct Payload { uint32_t value; uint32_t pad04; uint64_t extra; };
struct Target { uint32_t flags; uint8_t pad[0xc]; Payload payload; };
struct Guard {
    Owner* owner; Target* target; uint32_t value; uint32_t pad14;
    uint64_t pad18; Ctx* context;
    void FUN();
};
void Guard::FUN()
{
    Ctx* ctx = context;
    if (--ctx->refCount == 0) FUN_1421aca00(ctx);
    if (!owner->skip) {
        Target* t = target;
        uint32_t v = value;
        uint32_t f = t->flags;
        f = (f & 0xffffffe2) | 2;
        t->flags = f;
        Payload p; p.value = v;
        t->payload = p;
    }
}
}   // namespace f4m_1423ac940

// @f4 0x1423ac990
namespace f4m_1423ac990 {
// Scaleform-style value: SetInt sets the kind (2 = int) and stores the int in the 16-byte data union.
union ValueData_1423ac990
{
    ValueData_1423ac990() {}
    ValueData_1423ac990(int32_t v) : intValue(v) {}
    int32_t intValue;
    uint64_t words[2];
};
struct Value_1423ac990
{
    void SetKind(uint32_t k) { flags = (flags & ~0x1fu) | k; }
    void SetInt(int32_t v) { SetKind(2); data = ValueData_1423ac990(v); }
    uint32_t flags;
    uint32_t pad04;
    uint64_t pad08;
    ValueData_1423ac990 data;
};

struct Machine_1423ac990
{
    char pad00[0xa8];
    bool locked;                // 0xA8
};

struct SetIntArgs_1423ac990
{
    Machine_1423ac990* machine;
    Value_1423ac990* result;
    int32_t value;
};
void FUN_1423ac990(SetIntArgs_1423ac990* args)
{
    if (!args->machine->locked)
    {
        Value_1423ac990* result = args->result;
        result->SetInt(args->value);
    }
}
}   // namespace f4m_1423ac990

// @f4 0x1423ac9e0
namespace f4m_1423ac9e0 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void FUN_142081480(void* object, Counter** counter);
void FUN_1421aca00(Counter* counter);

void FUN_1423ac9e0(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        FUN_142081480(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        FUN_1421aca00(counter);
    }
}
}   // namespace f4m_1423ac9e0

// @f4 0x1423aca20
namespace f4m_1423aca20 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423aca20
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1423aca20 payload;
};

struct SetBoolContext_1423aca20
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423aca20 p;
    p.b = value;
    slot->payload = p;
}

void FUN_1423aca20(SetBoolContext_1423aca20* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423aca20

// @f4 0x1423aca90
namespace f4m_1423aca90 {
namespace Scaleform {
namespace GFx {
struct ASStringNode {
    const char* text;
    void* manager;
    ASStringNode* lowerCase;
    unsigned references;
};

namespace AS3 {
struct VM {
    void* state[21];
    bool exceptionPending;
};

union ValueData {
    long integer;
    uint64_t words[2];
};

struct Value {
    unsigned flags;
    uint64_t metadata;
    ValueData data;

};

struct UnboxedArguments {
    VM* vm;
    Value* result;
    long integer;
    long argument;
    void* stringReference;
    ASStringNode* stringNode;

    ~UnboxedArguments();
};
}
}
}

extern "C" void FUN_1421aca00(Scaleform::GFx::ASStringNode* node);

Scaleform::GFx::AS3::UnboxedArguments::~UnboxedArguments()
{
    ASStringNode* node = stringNode;
    if (--node->references == 0)
        FUN_1421aca00(node);

    if (!vm->exceptionPending)
    {
        Value* destination = result;
        unsigned flags = destination->flags;
        long resultInteger = integer;
        destination->flags = (flags & ~0x1Du) | 2;
        ValueData output;
        output.integer = resultInteger;
        destination->data = output;
    }
}
}   // namespace f4m_1423aca90

// @f4 0x1423acae0
namespace f4m_1423acae0 {
struct TimeSpan {
    double start;
    double length;
};

struct TimerState {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    TimeSpan span;
};

struct TimerOwner {
    uint8_t unk00[0xa8];
    bool paused;
};

struct TimerStart {
    void FUN_1423acae0();

    TimerOwner* owner;
    TimerState* timer;
    double time;
};

// Starts the timer at time unless the owner is paused.
void TimerStart::FUN_1423acae0() {
    if (!owner->paused) {
        TimerState* state = timer;
        TimeSpan span;
        span.start = time;
        state->flags = (state->flags & ~0x1b) | 4;
        state->span = span;
    }
}
}   // namespace f4m_1423acae0

// @f4 0x1423acb20
namespace f4m_1423acb20 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void FUN_142081480(void* object, Counter** counter);
void FUN_1421aca00(Counter* counter);

void FUN_1423acb20(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        FUN_142081480(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        FUN_1421aca00(counter);
    }
}
}   // namespace f4m_1423acb20

// @f4 0x1423acb60
namespace f4m_1423acb60 {
struct Ref1423acb60 {
    uint8_t pad00[0x20];
    uint32_t refCount;   // 20, low 22 bits
};
// Release a reference that dropped.
void FUN_1420c6790(Ref1423acb60* ref);

struct Object1423acb60 {
    uint8_t pad00[0xc8];
    uintptr_t handle;   // c8: a pointer, or a tagged count when bit 0 is set
    void FUN_1423acb60();
};
// Finish the object's release.
void FUN_14206e3c0(Object1423acb60* object);

void Object1423acb60::FUN_1423acb60()
{
    uintptr_t value = handle;
    if (value != 0)
    {
        if (value & 1)
        {
            handle = value - 1;
        }
        else
        {
            Ref1423acb60* ref = reinterpret_cast<Ref1423acb60*>(value);
            uint32_t count = ref->refCount;
            if (count & 0x3fffff)
            {
                ref->refCount = count - 1;
                FUN_1420c6790(ref);
            }
        }
    }
    FUN_14206e3c0(this);
}
}   // namespace f4m_1423acb60

// @f4 0x1423acbd0
namespace f4m_1423acbd0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423acbd0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423acbd0

// @f4 0x1423acc50
namespace f4m_1423acc50 {
uint64_t FUN_1423ac040(uint64_t);
uint64_t FUN_1420c6790(uint64_t);

extern unsigned char DAT_142f04b50[];

uint64_t FUN_1423acc50(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value1 - 0x1;
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
            return FUN_1423ac040(arg1 + 0x8);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            FUN_1420c6790(value1);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
            return FUN_1423ac040(arg1 + 0x8);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
        return FUN_1423ac040(arg1 + 0x8);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
    return FUN_1423ac040(arg1 + 0x8);
}
}   // namespace f4m_1423acc50

// @f4 0x1423accc0
namespace f4m_1423accc0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423accc0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423accc0

// @f4 0x1423acd40
namespace f4m_1423acd40 {
extern void FUN_1421aca00(void* object);
extern void FUN_14210ec90(void* object);
extern void FUN_14206c290(void* object);
inline void ReleaseOwnedResource(void* object)
{
    unsigned int* references = reinterpret_cast<unsigned int*>(static_cast<char*>(object) + 0x18);
    if (--*references == 0)
        FUN_1421aca00(object);
}
// src: reasoned name; releases three retained resources and an optional owned object before base cleanup.
void DestroyThreeResourceOwner(void* object)
{
    char* state = static_cast<char*>(object);
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x58));
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x50));
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x48));
    void* owned = *reinterpret_cast<void**>(state + 0x40);
    if (owned)
        FUN_14210ec90(owned);
    FUN_14206c290(object);
}
}   // namespace f4m_1423acd40

// @f4 0x1423acd90
namespace f4m_1423acd90 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423acd90(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423acd90

// @f4 0x1423ace00
namespace f4m_1423ace00 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ace00(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ace00

// @f4 0x1423ace90
namespace f4m_1423ace90 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423ace90(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423ace90

// @f4 0x1423acf00
namespace f4m_1423acf00 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423acf00(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423acf00

// @f4 0x1423acf80
namespace f4m_1423acf80 {
struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

struct Owner
{
    uint8_t unknown000[0x18];
    void* target;
};

extern Allocator* DAT_146577eb0;

void FUN_1422fe250(Owner* object);

void FUN_1423acf80(Owner* object)
{
    void* target = object->target;
    uintptr_t alignedBits = (uintptr_t)target & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        DAT_146577eb0->unknown060((void*)alignedBits);
    FUN_1422fe250(object);
}
}   // namespace f4m_1423acf80

// @f4 0x1423acff0
namespace f4m_1423acff0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void FUN_14206e3c0(HandleOwner* object);
void FUN_1420c6790(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void FUN_1423acff0(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            FUN_14206e3c0(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            FUN_1420c6790(target);
        }
    }
    FUN_14206e3c0(object);
}
}   // namespace f4m_1423acff0
