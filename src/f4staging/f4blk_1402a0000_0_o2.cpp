// src/f4staging/f4blk_1402a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1402a0010
namespace f4m_1402a0010 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1402a0010();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1402a0010()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1402a0010

// @f4 0x1402a0070
namespace f4m_1402a0070 {
extern "C" void FUN_141b14580(void* alloc, void* page);
extern "C" void FUN_141b13890(void* q);

struct Page_1402a0070 {
    uint32_t items[32];
    Page_1402a0070* next;
};

struct ChunkQueue_1402a0070 {
    void* alloc;
    Page_1402a0070* head;
    Page_1402a0070** tailNext;
    Page_1402a0070* tail;
    Page_1402a0070* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1402a0070* cur, Page_1402a0070* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b14580(alloc, cur);
        head = next;
    }

    ~ChunkQueue_1402a0070();
};

// Drains remaining uint32 items and returns pages via the queue allocator.
// src: reasoned name
ChunkQueue_1402a0070::~ChunkQueue_1402a0070() {
    while (count != 0) {
        Page_1402a0070* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1402a0070* next = freeList->next;
        FUN_141b14580(alloc, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1402a0070

// @f4 0x1402a0190
namespace f4m_1402a0190 {
extern "C" void FUN_141b14580(void* alloc, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefObj_1402a0190 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1402a0190 {
    RefObj_1402a0190* ptr;

    ~Item_1402a0190() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct Page_1402a0190 {
    Item_1402a0190 items[32];
    Page_1402a0190* next;
};

struct ChunkQueue_1402a0190 {
    void* alloc;
    Page_1402a0190* head;
    Page_1402a0190** tailNext;
    Page_1402a0190* tail;
    Page_1402a0190* freeList;
    Item_1402a0190* headPtr;
    Item_1402a0190* curItem;
    uint32_t count;

    void PopFrontPage(Page_1402a0190* cur, Page_1402a0190* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b14580(alloc, cur);
        head = next;
    }

    ~ChunkQueue_1402a0190();
};

// Releases remaining smart-pointer items and returns pages via the queue allocator.
// src: reasoned name
ChunkQueue_1402a0190::~ChunkQueue_1402a0190() {
    while (count != 0) {
        curItem->~Item_1402a0190();
        Page_1402a0190* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1402a0190* next = freeList->next;
        FUN_141b14580(alloc, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1402a0190

// @f4 0x1402a02c0
namespace f4m_1402a02c0 {
void FUN_1402a0fa0(void*, unsigned char);
void FUN_141b13890(void*);

void FUN_1402a02c0(void* apArg1)
{
    FUN_1402a0fa0(apArg1, 1);
    FUN_141b13890(apArg1);
}
}   // namespace f4m_1402a02c0

// @f4 0x1402a0300
namespace f4m_1402a0300 {
struct RObj_1402a0300 { void (**vt)(RObj_1402a0300*); long ref; };
struct RHold_1402a0300 { RObj_1402a0300* p; };
void FUN_1402a0300(RHold_1402a0300* self)
{
    RObj_1402a0300* o = self->p;
    if (o && _InterlockedDecrement(&o->ref) == 0)
        o->vt[1](o);
}
}   // namespace f4m_1402a0300

// @f4 0x1402a0320
namespace f4m_1402a0320 {
extern void* DAT_142c6a698[];

void FUN_1402a0320(void** apObject)
{
	*apObject = DAT_142c6a698;
}
}   // namespace f4m_1402a0320

// @f4 0x1402a0330
namespace f4m_1402a0330 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1402a0330(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1402a0330

// @f4 0x1402a0370
namespace f4m_1402a0370 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1402a0370();
};

void ObjectStub::FUN_1402a0370()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1402a0370

// @f4 0x1402a03c0
namespace f4m_1402a03c0 {
extern "C" {
    void FUN_141b114b0(void* param);
    void FUN_141b10fc0(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void FUN_1402a03c0(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        FUN_141b114b0(sub_obj);
        sub_obj->field_18 = 0;
    }

    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace f4m_1402a03c0

// @f4 0x1402a03f0
namespace f4m_1402a03f0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_1461e0900;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b14580(ScrapHeap* heap, void* block);
void FUN_141d0dec0(void* pool, void* block);

class Holder_1402a03f0
{
public:
    void FUN_1402a03f0();

    char pad[0x347118];
    void* blockA;       // 0x347118
    void* blockB;       // 0x347120
    char pad2[0x347140 - 0x347128];
    void* scrapBlock;   // 0x347140
};

void Holder_1402a03f0::FUN_1402a03f0()
{
    if (scrapBlock)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(DAT_1438cc980.GetThreadScrapHeap(), scrapBlock);
    }
    if (blockA)
        FUN_141d0dec0(&DAT_1461e0900, blockA);
    if (blockB)
        FUN_141d0dec0(&DAT_1461e0900, blockB);
}
}   // namespace f4m_1402a03f0

// @f4 0x1402a0520
namespace f4m_1402a0520 {
extern char DAT_142c4bb83;
struct S_1402a0520 { char pad0[0x1000]; void* p; };
void* FUN_1402a0520(S_1402a0520* self)
{
    return self->p ? self->p : (void*)&DAT_142c4bb83;
}
}   // namespace f4m_1402a0520

// @f4 0x1402a0540
namespace f4m_1402a0540 {
extern void FUN_141b45660();
struct S_1402a0540 { void* p; };
void (*FUN_1402a0540(S_1402a0540* self))()
{
    void (*r)() = &FUN_141b45660;
    if (!self->p) r = 0;
    return r;
}
}   // namespace f4m_1402a0540

// @f4 0x1402a0560
namespace f4m_1402a0560 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a0560 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402a0560(Owner_1402a0560* p) { return p->value; }
}   // namespace f4m_1402a0560

// @f4 0x1402a0570
namespace f4m_1402a0570 {
// Four floats held as one 16-byte vector.
struct Quad_1402a0570
{
	__m128 m_value;  // 00

	Quad_1402a0570 FUN_1402a0570() const;
};

// Returns a copy of the vector (through the hidden result pointer).
Quad_1402a0570 Quad_1402a0570::FUN_1402a0570() const
{
	Quad_1402a0570 result;
	result.m_value = m_value;
	return result;
}
}   // namespace f4m_1402a0570

// @f4 0x1402a0580
namespace f4m_1402a0580 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a0580 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402a0580(Owner_1402a0580* p) { return p->value; }
}   // namespace f4m_1402a0580

// @f4 0x1402a0590
namespace f4m_1402a0590 {
uint64_t FUN_1402a0590(const unsigned char* object)
{
    return *reinterpret_cast<const uint64_t*>(object);
}
}   // namespace f4m_1402a0590

// @f4 0x1402a05a0
namespace f4m_1402a05a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a05a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402a05a0(Owner_1402a05a0* p) { return p->value; }
}   // namespace f4m_1402a05a0

// @f4 0x1402a05b0
namespace f4m_1402a05b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a05b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402a05b0(Owner_1402a05b0* p) { return p->value; }
}   // namespace f4m_1402a05b0

// @f4 0x1402a05c0
namespace f4m_1402a05c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402a05c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1402a05c0(Owner_1402a05c0* p) { return p->value; }
}   // namespace f4m_1402a05c0

// @f4 0x1402a05d0
namespace f4m_1402a05d0 {
struct V4_1402a05d0 { float x, y, z, w; };
V4_1402a05d0* FUN_1402a05d0(V4_1402a05d0* self, float s, V4_1402a05d0* src)
{
    *self = *src;
    self->x *= s;
    self->y *= s;
    self->z *= s;
    self->w *= s;
    return self;
}
}   // namespace f4m_1402a05d0

// @f4 0x1402a0620
namespace f4m_1402a0620 {
struct V2_1402a0620 { float x, y; };
V2_1402a0620* FUN_1402a0620(V2_1402a0620* self, float s, V2_1402a0620* src)
{
    *self = *src;
    self->x *= s;
    self->y *= s;
    return self;
}
}   // namespace f4m_1402a0620

// @f4 0x1402a0640
namespace f4m_1402a0640 {
struct __declspec(align(16)) V4a_1402a0640 { float x, y, z, w; };
V4a_1402a0640* FUN_1402a0640(V4a_1402a0640* self, float s, V4a_1402a0640* src)
{
    __m128 sc = _mm_set1_ps(s);
    __m128 v = _mm_load_ps(&src->x);
    __m128 r = _mm_mul_ps(v, sc);
    _mm_store_ps(&self->x, r);
    return self;
}
}   // namespace f4m_1402a0640

// @f4 0x1402a0660
namespace f4m_1402a0660 {
struct V4_1402a0660 { float x, y, z, w; };
V4_1402a0660* FUN_1402a0660(V4_1402a0660* src, V4_1402a0660* out, float s)
{
    *out = *src;
    out->x *= s;
    out->y *= s;
    out->z *= s;
    out->w *= s;
    return out;
}
}   // namespace f4m_1402a0660

// @f4 0x1402a06b0
namespace f4m_1402a06b0 {
struct __declspec(align(16)) V4a_1402a06b0 { float x, y, z, w; };
struct __declspec(align(16)) M3_1402a06b0 { V4a_1402a06b0 c0, c1, c2; };
V4a_1402a06b0* FUN_1402a06b0(M3_1402a06b0* m, V4a_1402a06b0* out, V4a_1402a06b0* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    _mm_store_ps(&out->x, r);
    return out;
}
}   // namespace f4m_1402a06b0

// @f4 0x1402a06e0
namespace f4m_1402a06e0 {
struct __declspec(align(16)) V4a_1402a06e0 { float x, y, z, w; };
struct __declspec(align(16)) M4_1402a06e0 { V4a_1402a06e0 c0, c1, c2, c3; };
V4a_1402a06e0* FUN_1402a06e0(M4_1402a06e0* m, V4a_1402a06e0* out, V4a_1402a06e0* v)
{
    __m128 vv = _mm_load_ps(&v->x);
    __m128 c3 = _mm_load_ps(&m->c3.x);
    __m128 vy = _mm_shuffle_ps(vv, vv, 0x55);
    __m128 vx = _mm_shuffle_ps(vv, vv, 0x00);
    __m128 vz = _mm_shuffle_ps(vv, vv, 0xaa);
    __m128 p1 = _mm_mul_ps(vy, _mm_load_ps(&m->c1.x));
    __m128 p0 = _mm_mul_ps(vx, _mm_load_ps(&m->c0.x));
    __m128 p2 = _mm_mul_ps(vz, _mm_load_ps(&m->c2.x));
    __m128 r = _mm_add_ps(p1, p0);
    r = _mm_add_ps(r, p2);
    __m128 vw = _mm_shuffle_ps(c3, c3, 0xff);
    r = _mm_mul_ps(r, vw);
    r = _mm_add_ps(r, c3);
    _mm_store_ps(&out->x, r);
    return out;
}
}   // namespace f4m_1402a06e0

// @f4 0x1402a0720
namespace f4m_1402a0720 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1402a0720(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402a0720

// @f4 0x1402a0730
namespace f4m_1402a0730 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1402a0730(Obj* self) { self->m_value += 0x30; return self; }
}   // namespace f4m_1402a0730

// @f4 0x1402a0740
namespace f4m_1402a0740 {
// FUN_1402a0740: four-component float subtraction, returning this minus a_rhs by value.

struct Float4
{
    Float4& operator-=(const Float4& a_rhs)
    {
        x -= a_rhs.x;
        y -= a_rhs.y;
        z -= a_rhs.z;
        w -= a_rhs.w;
        return *this;
    }

    Float4 FUN_1402a0740(const Float4& a_rhs) const;

    float x;
    float y;
    float z;
    float w;
};

Float4 Float4::FUN_1402a0740(const Float4& a_rhs) const
{
    Float4 result(*this);
    result -= a_rhs;
    return result;
}
}   // namespace f4m_1402a0740

// @f4 0x1402a07a0
namespace f4m_1402a07a0 {
struct Point2 {
    float x;
    float y;

    Point2() {}
    Point2 FUN_1402a07a0(const Point2& other) const;
};

// FUN_1402a07a0: the difference of two points (this minus other).  src: reasoned name (placeholder kept)
Point2 Point2::FUN_1402a07a0(const Point2& other) const
{
    Point2 result = *this;
    result.x -= other.x;
    result.y -= other.y;
    return result;
}
}   // namespace f4m_1402a07a0

// @f4 0x1402a07d0
namespace f4m_1402a07d0 {
// Four-float addition from the reviewed New Vegas reference.
struct Float4 {
 float r,g,b,a;
 Float4 FUN_1402a07d0(const Float4& d) const;
};
Float4 Float4::FUN_1402a07d0(const Float4& d) const {
 Float4 c=*this;
 c.r+=d.r; c.g+=d.g; c.b+=d.b; c.a+=d.a;
 return c;
}
}   // namespace f4m_1402a07d0

// @f4 0x1402a0830
namespace f4m_1402a0830 {
// The callable's vtable: slot 2 takes the value and the referenced argument.  src: reasoned name
struct CallableVtbl
{
    void* m_pad00[2];
    void (*slot2)(void* self, int a2, int& a3);   // +0x10
};

// The callable stored by the functor.  src: reasoned name
struct Callable
{
    CallableVtbl* m_pVtable;   // +0x00
};

// The functor that owns the callable.  src: reasoned name
struct Functor
{
    uint8_t   m_pad00[0x18];
    Callable* m_pCallable;     // +0x18
};

// Reports a call on an empty functor.  src: symbol (std::_Xbad_function_call)
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// Invokes the stored callable.  src: reasoned name
void FUN_1402a0830(Functor* self, int a2, int a3)
{
    Callable* pCallable = self->m_pCallable;
    if (pCallable == NULL)
        std::_Xbad_function_call();

    pCallable->m_pVtable->slot2(pCallable, a2, a3);
}
}   // namespace f4m_1402a0830

// @f4 0x1402a0870
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402a0870 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1402a0870(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402a0870
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402a08e0
namespace f4m_1402a08e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a698;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402a08e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a698;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402a08e0

// @f4 0x1402a0930
namespace f4m_1402a0930 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6a698;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1402a0930(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6a698;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1402a0930

// @f4 0x1402a0980
namespace f4m_1402a0980 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;         // 00
    void* pBuffer;            // 08
    unsigned int uiCapacity;  // 10
};

// BSTArrayBase::~BSTArrayBase (protected; called by placeholder until BSTArray.h declares it)
void FUN_141b10fc0(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace BSDismember {
    // src: PC_PDB_2019 (struct and member names, layout)
    struct ConnectedTRI {
        static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        uint64_t uiMyTriID;                    // 00
        BSScrapArray<unsigned int> EdgeIndex;  // 08
        bool bVisited;                         // 28
    };

    // src: PC_PDB_2019 0x1402a0980 (the compiler-generated scalar deleting destructor, emitted by these deletes)
    inline void DeleteConnectedTRIs(ConnectedTRI** appTris)
    {
        for (int i = 0; i < 3; ++i)
            delete appTris[i];
    }

    extern void (*const spfnDeleteConnectedTRIs)(ConnectedTRI**) = &DeleteConnectedTRIs;
}
}   // namespace f4m_1402a0980

// @f4 0x1402a0a00
namespace f4m_1402a0a00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402a03f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402a0a00(void* object, uint32_t flags)
{
    FUN_1402a03f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402a0a00

// @f4 0x1402a0b20
namespace f4m_1402a0b20 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1402a0b20(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1402a0b20

// @f4 0x1402a0b80
namespace f4m_1402a0b80 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1402a0b80();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1402a0b80()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 48);
}
}   // namespace f4m_1402a0b80

// @f4 0x1402a0bc0
namespace f4m_1402a0bc0 {
struct BSDismember_SortedBoneData;  // BSDismember::SortedBoneData
class ScrapHeap;

// BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>
struct BSDismember_SortedBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSDismember_SortedBoneDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSDismember::SortedBoneData) */);
}
}   // namespace f4m_1402a0bc0

// @f4 0x1402a0c30
namespace f4m_1402a0c30 {
struct ScrapHeap;

template <class Entry>
struct ScrapArray
{
    ScrapHeap* heap;
    Entry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct EntryData;
struct ArrayEntry
{
    uint64_t key;
    ScrapArray<EntryData> values;
    uint64_t entryState;
};

void FUN_141b114b0(void* storage);
void FUN_141b10fc0(uint32_t* count);

inline void ClearValues(ScrapArray<EntryData>& values)
{
    if (values.entries)
    {
        FUN_141b114b0(&values);
        values.count = 0;
    }
    FUN_141b10fc0(&values.count);
}

void FUN_1402a0c30(ScrapArray<ArrayEntry>* array, bool freeStorage)
{
    ArrayEntry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                ClearValues(entry->values);
                ++entry;
            } while (--remaining);
        }
        if (freeStorage)
            FUN_141b114b0(array);
        array->count = 0;
    }
}
}   // namespace f4m_1402a0c30

// @f4 0x1402a0cc0
namespace f4m_1402a0cc0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1402a0cc0(bool enable);
};

void NiCamera::FUN_1402a0cc0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402a0cc0

// @f4 0x1402a0cf0
namespace f4m_1402a0cf0 {
extern "C" void FUN_141b14580(void* alloc, void* page);

struct Page_1402a0cf0 {
    uint32_t items[32];
    Page_1402a0cf0* next;
};

struct ChunkQueue_1402a0cf0 {
    void* alloc;
    Page_1402a0cf0* head;
    Page_1402a0cf0** tailNext;
    Page_1402a0cf0* tail;
    Page_1402a0cf0* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1402a0cf0* cur, Page_1402a0cf0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b14580(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued 32-bit items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1402a0cf0::Clear(bool freePages) {
    while (count != 0) {
        Page_1402a0cf0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1402a0cf0* next = freeList->next;
            FUN_141b14580(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1402a0cf0

// @f4 0x1402a0e40
namespace f4m_1402a0e40 {
// Hands a page back to the allocator the queue was built with.
extern "C" void FUN_141b14580(void* alloc, void* page);

struct RefObj_1402a0e40 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
};

struct Item_1402a0e40 {
    RefObj_1402a0e40* obj;
};

struct Page_1402a0e40 {
    enum { ITEMS_PER_PAGE = 32 };

    Item_1402a0e40 items[ITEMS_PER_PAGE];
    Page_1402a0e40* next;
};

struct ChunkQueue_1402a0e40 {
    void* alloc;
    Page_1402a0e40* head;
    Page_1402a0e40** tailNext;
    Page_1402a0e40* tail;
    Page_1402a0e40* freeList;
    Item_1402a0e40* headPtr;
    Item_1402a0e40* curItem;
    uint32_t count;

    // Drops the front page: the queue either recycles it into the free list or hands it back.
    void PopFrontPage(Page_1402a0e40* cur, Page_1402a0e40* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b14580(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Empties the queue: releases every held object, then drains the remaining pages and the free list.
// src: reasoned name
void ChunkQueue_1402a0e40::Clear(bool freePages) {
    while (count != 0) {
        RefObj_1402a0e40* obj = curItem->obj;
        if (obj != NULL) {
            long left = _InterlockedDecrement(&obj->refCount);
            if (left == 0) {
                obj->ReleaseThis();
            }
        }
        Page_1402a0e40* cur = head;
        ++curItem;
        if (curItem >= cur->items + Page_1402a0e40::ITEMS_PER_PAGE) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1402a0e40* next = freeList->next;
            FUN_141b14580(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1402a0e40

// @f4 0x1402a0fa0
namespace f4m_1402a0fa0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1461e0900[];
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0e470(void* mgr);
void __fastcall FUN_141b14580(void* heap, void* ptr);
void __fastcall FUN_141d0dec0(void* pool, void* ptr);
}

struct Item_1402a0fa0 {
    uint8_t pad0[0x347118];
    void* pA;
    void* pB;
    uint8_t pad1[0x18];
    void* pBuf;
    uint8_t pad2[0x28];

    ~Item_1402a0fa0() {
        if (pBuf) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            void* heap = FUN_141b0e470(DAT_1438cc980);
            FUN_141b14580(heap, pBuf);
        }
        if (pA) {
            FUN_141d0dec0(DAT_1461e0900, pA);
        }
        if (pB) {
            FUN_141d0dec0(DAT_1461e0900, pB);
        }
    }
};

struct Page_1402a0fa0 {
    Item_1402a0fa0 items[1];
    Page_1402a0fa0* next;
};

struct Arena_1402a0fa0 {
    void* pHeap;
    Page_1402a0fa0* head;
    Page_1402a0fa0** tailNext;
    Page_1402a0fa0* tail;
    Page_1402a0fa0* freeList;
    Item_1402a0fa0* headPtr;
    Item_1402a0fa0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1402a0fa0* cur, Page_1402a0fa0* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0;
            curItem = 0;
            tailNext = &head;
            tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b14580(pHeap, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys all arena objects and optionally frees active and free-list pages.
// src: PC_PDB_2019 0x1402a0fa0
void Arena_1402a0fa0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1402a0fa0();
        Page_1402a0fa0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[1]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0;
    headPtr = 0;
    curItem = 0;
    tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            Page_1402a0fa0* next = freeList->next;
            FUN_141b14580(pHeap, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1402a0fa0
