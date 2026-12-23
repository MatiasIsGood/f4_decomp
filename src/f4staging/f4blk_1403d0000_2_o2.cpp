// src/f4staging/f4blk_1403d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <utility>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403d20c0
namespace f4m_1403d20c0 {
extern uint8_t DAT_143828470;

struct NextObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void* v25();
};

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();

    int FUN_1403d20c0(void* arg2);
};

int FUN_141d7fb80(void* a, void* b, void* c);

int Object::FUN_1403d20c0(void* arg2)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        NextObj* next = *(NextObj**)((uint8_t*)this + 0x100);
        if (next) {
            if (next->v25()) {
                FUN_141d7fb80(next, &DAT_143828470, &DAT_143828470);
            }
        }
        void* inner = this->v4();
        if (inner) {
            uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    Object* child = *(Object**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                    result = child->FUN_1403d20c0(arg2);
                    ++i;
                } while (i < count);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d20c0

// @f4 0x1403d2190
namespace f4m_1403d2190 {
// Stand-in types for the object graph walked by FUN_1403d2190.
// src: reasoned name — recursive search over a node tree.

struct Node;

struct SearchData {
    char unused[0x10];
};

// Object stored at Node+0x100.  Its vtable entry at +0xc8 is the probe below.
struct Probe {
    virtual void p00() {}
    virtual void p01() {}
    virtual void p02() {}
    virtual void p03() {}
    virtual void p04() {}
    virtual void p05() {}
    virtual void p06() {}
    virtual void p07() {}
    virtual void p08() {}
    virtual void p09() {}
    virtual void p10() {}
    virtual void p11() {}
    virtual void p12() {}
    virtual void p13() {}
    virtual void p14() {}
    virtual void p15() {}
    virtual void p16() {}
    virtual void p17() {}
    virtual void p18() {}
    virtual void p19() {}
    virtual void p20() {}
    virtual void p21() {}
    virtual void p22() {}
    virtual void p23() {}
    virtual void p24() {}
    virtual void* test() { return 0; }
};

// The child collection returned by the Node vtable entry at +0x20.
struct ChildList {
    char pad0[0x128];
    Node** items;
    char pad1[0x2];
    uint16_t count;
};

// Recursive node.  The vtable entry at +0x20 yields the child collection.
struct Node {
    virtual void n00() {}
    virtual void n01() {}
    virtual void n02() {}
    virtual void n03() {}
    virtual ChildList* children() { return 0; }
    char pad0[0xF8];
    Probe* probe;
};

void FUN_141d81840(Probe* p);

int FUN_1403d2190(Node* node, SearchData* data) {
    uint32_t i = 0;
    int found = 0;
    if (node) {
        Probe* p = node->probe;
        if (p && p->test()) FUN_141d81840(p);
        ChildList* cl = node->children();
        if (cl) {
            uint16_t count = cl->count;
            for (; i < count; ++i) {
                if (found == 1) break;
                Node* child = cl->items[i];
                found = FUN_1403d2190(child, data);
            }
        }
    }
    return found;
}
}   // namespace f4m_1403d2190

// @f4 0x1403d2250
namespace f4m_1403d2250 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1403cc480(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1403d2250(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1403cc480(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1403d2250(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d2250

// @f4 0x1403d2330
namespace f4m_1403d2330 {
class NiNode;

class NiObjectController {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void* GetTarget();
};

void FUN_141d81840(NiObjectController* controller);

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();

    uint8_t unk008[0xf8];
    NiObjectController* controller;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return data[index]; }
        uint16_t GetSize() const { return size; }

        void* vtable;
        NiAVObject** data;
        uint16_t capacity;
        uint16_t size;
    };

    uint8_t unk108[0x18];
    ChildArray children;
};

// Updates every controller in the subtree; stops when a visit returns 1.
uint32_t FUN_1403d2330(NiAVObject* object, void* context) {
    uint32_t i = 0;
    uint32_t result = 0;
    if (object) {
        NiObjectController* controller = object->controller;
        if (controller && controller->GetTarget()) {
            FUN_141d81840(controller);
        }
        NiNode* node = object->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (; i < count && result != 1; ++i) {
                result = FUN_1403d2330(node->children.GetAt(i), context);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d2330

// @f4 0x1403d2400
namespace f4m_1403d2400 {
struct hkVector4_1403d2400
{
    __m128 m_quad;
};

struct hkTransform_1403d2400
{
    hkVector4_1403d2400 m_col0;
    hkVector4_1403d2400 m_col1;
    hkVector4_1403d2400 m_col2;
    hkVector4_1403d2400 m_translation;
};

struct QueryFilterData_1403d2400
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1403d2400 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1403d2400 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1403d2400 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void FUN_1403c6970(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1403d2400* queryFilterData, void* targetShape, hkTransform_1403d2400* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_1403d2400(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1403d2400* targetFilterData, void* queryInfo, const hkTransform_1403d2400* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1403d2400 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    FUN_1403c6970(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1403d2400

// @f4 0x1403d25c0
namespace f4m_1403d25c0 {
// FUN_1403d25c0: subscribes a member function of an FOCollisionListener to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *DAT_145b02960.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* FUN_1403d25c0(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __multiple_inheritance FOCollisionListener;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> hknpEventSignal;
typedef void (FOCollisionListener::*CollisionHandler)(const hknpEventHandlerInput&, const hknpEvent&);

template hknpEventSignal::Slot* hknpEventSignal::FUN_1403d25c0<FOCollisionListener, CollisionHandler>(FOCollisionListener* object, CollisionHandler method, const char* name);
}   // namespace f4m_1403d25c0

// @f4 0x1403d2650
namespace f4m_1403d2650 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d2650 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d2650* FUN_1403d2650();
};

extern void FUN_141b10d00(void*);

Cls1403d2650* Cls1403d2650::FUN_1403d2650()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403d2650

// @f4 0x1403d2680
namespace f4m_1403d2680 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d2680 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d2680* FUN_1403d2680();
};

extern void FUN_141b10d00(void*);

Cls1403d2680* Cls1403d2680::FUN_1403d2680()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403d2680

// @f4 0x1403d26b0
namespace f4m_1403d26b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d26b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d26b0* FUN_1403d26b0();
};

extern void FUN_141b10d00(void*);

Cls1403d26b0* Cls1403d26b0::FUN_1403d26b0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403d26b0

// @f4 0x1403d2700
namespace f4m_1403d2700 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d2700 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d2700* FUN_1403d2700();
};

extern void FUN_141b10d00(void*);

Cls1403d2700* Cls1403d2700::FUN_1403d2700()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403d2700

// @f4 0x1403d2730
namespace f4m_1403d2730 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d2730 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d2730* FUN_1403d2730();
};

extern void FUN_141b10d00(void*);

Cls1403d2730* Cls1403d2730::FUN_1403d2730()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403d2730

// @f4 0x1403d2760
namespace f4m_1403d2760 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1403d2760(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1403d2760

// @f4 0x1403d2780
namespace f4m_1403d2780 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1403d2780(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1403d2780

// @f4 0x1403d27a0
namespace f4m_1403d27a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d27a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d27a0* FUN_1403d27a0();
};

extern void FUN_141b10d00(void*);

Cls1403d27a0* Cls1403d27a0::FUN_1403d27a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403d27a0

// @f4 0x1403d27d0
namespace f4m_1403d27d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1403d27d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1403d27d0

// @f4 0x1403d27f0
namespace f4m_1403d27f0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_1403d27f0(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1403d27f0

// @f4 0x1403d2850
namespace f4m_1403d2850 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1403d2850(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1403d2850

// @f4 0x1403d2950
namespace f4m_1403d2950 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1403d2950(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1403d2950

// @f4 0x1403d29a0
namespace f4m_1403d29a0 {
struct Result
{
    uint8_t unknown000[0xa0];
    void* unknown0a0;
    uint8_t unknown0a8[0x50];
    uint32_t unknown0f8;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1403d29a0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x100);
    result->unknown0f8 = 0;
    result->unknown0a0 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1403d29a0

// @f4 0x1403d2a00
namespace f4m_1403d2a00 {
struct ScrapHeap;

struct PoolBlock
{
    PoolBlock*& Next()
    {
        const size_t nextOffset = 0x20;
        return *reinterpret_cast<PoolBlock**>(
            reinterpret_cast<char*>(this) + nextOffset);
    }

    uint32_t& UsedCount()
    {
        const size_t usedCountOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(
            reinterpret_cast<char*>(this) + usedCountOffset);
    }
};

struct BlockPool
{
    ScrapHeap* heap;
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* firstBlock;
    PoolBlock* spareBlock;
};

void FUN_141b13830(BlockPool* pool);
PoolBlock* FUN_141b138a0(BlockPool* pool, uint32_t bytes);

BlockPool* FUN_1403d2a00(BlockPool* pool)
{
    FUN_141b13830(pool);
    pool->blockCapacity = 8;
    pool->count = 0;
    pool->firstBlock = 0;
    pool->spareBlock = 0;
    const uint32_t blockSize = 128;
    PoolBlock* block = FUN_141b138a0(pool, blockSize);
    block->UsedCount() = 0;
    block->Next() = 0;
    pool->firstBlock = block;
    return pool;
}
}   // namespace f4m_1403d2a00

// @f4 0x1403d2a50
namespace f4m_1403d2a50 {
struct Result
{
    uint8_t unknown000[0xa0];
    void* unknown0a0;
    uint8_t unknown0a8[0x50];
    uint32_t unknown0f8;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1403d2a50(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x100);
    result->unknown0f8 = 0;
    result->unknown0a0 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1403d2a50

// @f4 0x1403d2b30
namespace f4m_1403d2b30 {
void FUN_1403d30b0(void* apThis);

void* FUN_1403d2b30(void* apThis)
{
	FUN_1403d30b0(apThis);
	return apThis;
}
}   // namespace f4m_1403d2b30

// @f4 0x1403d2b50
namespace f4m_1403d2b50 {
extern const char DAT_1436e9e14[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1403d2b50(Entry* entry)
{
    entry->field_10 = DAT_1436e9e14;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1403d2b50

// @f4 0x1403d2c40
namespace f4m_1403d2c40 {
struct AllocNode {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    void* unk20;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
};

struct Target {
    void* unk00;
    int unk08;
    int unk0C;
    AllocNode* unk10;
    void* unk18;
};

void FUN_141b13830(Target* p);
AllocNode* FUN_141b138a0(Target* p, uint32_t count);

Target* FUN_1403d2c40(Target* p) {
    FUN_141b13830(p);
    p->unk08 = 0;
    p->unk0C = 8;
    p->unk10 = 0;
    p->unk18 = 0;
    AllocNode* node = FUN_141b138a0(p, 0x80);
    node->unk68 = 0;
    node->unk20 = 0;
    p->unk10 = node;
    return p;
}
}   // namespace f4m_1403d2c40

// @f4 0x1403d2c90
namespace f4m_1403d2c90 {
struct PoolSlot
{
    void* object;
    PoolSlot* next;
};
struct PoolPage
{
    PoolSlot slots[10];
    PoolPage* next;
    uint8_t pageStorage[0x50];
    uint32_t used;
};
struct PoolAllocator;
struct PagePool
{
    PoolAllocator* allocator;
    uint32_t size;
    uint32_t slotsPerPage;
    PoolPage* firstPage;
    PoolSlot* freeSlots;
};

PoolAllocator** FUN_141b13830(PoolAllocator** allocator);
PoolPage* FUN_141b138a0(PagePool* pool, uint32_t bytes);

PagePool* FUN_1403d2c90(PagePool* pool)
{
    FUN_141b13830(&pool->allocator);
    pool->slotsPerPage = 10;
    pool->size = 0;
    pool->firstPage = 0;
    pool->freeSlots = 0;

    PoolPage* page = FUN_141b138a0(pool, 0x100);
    page->used = 0;
    page->next = 0;
    pool->firstPage = page;
    return pool;
}
}   // namespace f4m_1403d2c90

// @f4 0x1403d2d10
namespace f4m_1403d2d10 {
void FUN_1403d30b0(void*);

void* FUN_1403d2d10(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1403d30b0(ptr);
    return apArg1;
}
}   // namespace f4m_1403d2d10

// @f4 0x1403d2d30
namespace f4m_1403d2d30 {
extern unsigned char DAT_1436e9e14[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_141b0f450(void*, unsigned*);
extern "C" void* FUN_141b0e470(void*);

struct TableTail
{
    void* pThreadScrapHeap;
    void* pTable;
};

struct PhysicsHashMap
{
    char m_gap0[0xc];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    TableTail m_tail;

    PhysicsHashMap* FUN_1403d2d30();
};

PhysicsHashMap* PhysicsHashMap::FUN_1403d2d30()
{
    pTerminator = DAT_1436e9e14;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    TableTail tail = { FUN_141b0e470(DAT_1438cc980), nullptr };
    m_tail = tail;
    return this;
}
}   // namespace f4m_1403d2d30

// @f4 0x1403d2df0
namespace f4m_1403d2df0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1403d2df0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2df0

// @f4 0x1403d2e30
namespace f4m_1403d2e30 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1403d2e30(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2e30

// @f4 0x1403d2e70
namespace f4m_1403d2e70 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1403d2e70(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2e70

// @f4 0x1403d2eb0
namespace f4m_1403d2eb0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1403d2eb0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2eb0

// @f4 0x1403d2ef0
namespace f4m_1403d2ef0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1403d2ef0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2ef0

// @f4 0x1403d2f30
namespace f4m_1403d2f30 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1403d2f30(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2f30

// @f4 0x1403d2f70
namespace f4m_1403d2f70 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1403d2f70(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2f70

// @f4 0x1403d2fb0
namespace f4m_1403d2fb0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1403d2fb0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2fb0
