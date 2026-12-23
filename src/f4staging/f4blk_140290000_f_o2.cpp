// src/f4staging/f4blk_140290000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <string.h>

// @f4 0x14029f060
namespace f4m_14029f060 {
extern "C" extern void* DAT_1458d4e78;
extern "C" void** FUN_1402a1c00(void* arr);

struct Inner_14029f060 { uint8_t pad00[0x10]; void* key; };
struct Sub_14029f060 { uint64_t vt; volatile long refCount; uint32_t pad0c; uint8_t pad10[0x18]; Inner_14029f060* inner; };

struct NiNode_14029f060;
struct BSGeom_14029f060 {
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
    virtual Sub_14029f060* GetSub();
};
struct NiAVObject_14029f060 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_14029f060* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_14029f060* IsGeometry();
};
struct NiNode_14029f060 : public NiAVObject_14029f060 {
    uint8_t pad08[0x120];
    NiAVObject_14029f060** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_14029f060 {
    void* arr;
    uint32_t operator()(BSGeom_14029f060* g) const {
        Sub_14029f060* s = g->GetSub();
        if (s && s->inner->key != DAT_1458d4e78) {
            void** slot = FUN_1402a1c00(arr);
            if (slot) {
                *slot = s;
                _InterlockedIncrement(&s->refCount);
            }
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x14029f060
uint32_t Traverse_14029f060(NiAVObject_14029f060* obj, Functor_14029f060& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_14029f060* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_14029f060* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_14029f060* child = node->children[i];
                    res = Traverse_14029f060(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_14029f060

// @f4 0x14029f140
namespace f4m_14029f140 {
extern "C" void FUN_1402994a0(void* a, void* g);

struct NiNode_14029f140;
struct BSGeom_14029f140 {

};
struct NiAVObject_14029f140 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode_14029f140* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom_14029f140* IsGeometry();
};
struct NiNode_14029f140 : public NiAVObject_14029f140 {
    uint8_t pad08[0x120];
    NiAVObject_14029f140** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor_14029f140 {
    void** pTarget;
    uint32_t operator()(BSGeom_14029f140* g) const {
        FUN_1402994a0(*pTarget, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x14029f140
uint32_t Traverse_14029f140(NiAVObject_14029f140* obj, Functor_14029f140& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom_14029f140* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode_14029f140* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject_14029f140* child = node->children[i];
                    res = Traverse_14029f140(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace f4m_14029f140

// @f4 0x14029f1f0
namespace f4m_14029f1f0 {
void FUN_14029c9c0(void* arg1, void* arg2, uint32_t arg3);

uint32_t FUN_14029f1f0(void* object, void* context)
{
    uint32_t result = 0;

    if (object != 0) {
        void* node = ((void* (__fastcall**)(void*))*(void**)object)[4](object);
        if (node != 0) {
            if (*(void**)((char*)node + 0x100) != 0) {
                FUN_14029c9c0(*(void**)context, node, **(uint32_t**)((char*)context + 8));
            }

            uint32_t count = *(uint16_t*)((char*)node + 0x132);
            uint32_t index = 0;
            if (count != 0) {
                uintptr_t offset = 0;
                do {
                    if (result == 1) {
                        break;
                    }
                    void* child = *(void**)(*(char**)((char*)node + 0x128) + offset);
                    if (child != 0) {
                        result = FUN_14029f1f0(child, context);
                    }
                    ++index;
                    offset += 8;
                } while (index < count);
            }
        }
    }

    return result;
}
}   // namespace f4m_14029f1f0

// @f4 0x14029f2f0
namespace f4m_14029f2f0 {
// The scrap-heap manager and the word holding its one-time setup state.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(void* manager, uint32_t* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc(void);
}

// Take a block from the shared scrap heap, setting the manager up on first use.
inline void* ScrapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
}

void* FUN_14029f2f0(size_t count)
{
    void* ptr = 0;
    if (count == 0)
        ;
    else if (((size_t)(-1) / 40 < count) || (ptr = ScrapAllocate(count * 40)) == 0)
        std::_Xbad_alloc();
    return ptr;
}
}   // namespace f4m_14029f2f0

// @f4 0x14029f360
namespace f4m_14029f360 {
struct Arg2;
struct Result0;
struct Object;
struct Type3_8;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
	unsigned __int64 u10;
};

struct Type3_8
{
	unsigned int u0;
};

Result0* FUN_141ba1c10(unsigned __int64, unsigned int);
void FUN_14029c9c0(unsigned __int64, Result0*, unsigned int);
void FUN_14029ec60(unsigned __int64, unsigned int, unsigned __int64);

void FUN_14029f360(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned int v0 = apArg2->u0;
	Result0* r0 = FUN_141ba1c10(auiArg1, v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u100)
	{
	FUN_14029c9c0(apThis->u0, v1, apThis->p8->u0);
	}
	}
	FUN_14029ec60(auiArg1, v0, apThis->u10);
}
}   // namespace f4m_14029f360

// @f4 0x14029f5f0
namespace f4m_14029f5f0 {
void FUN_14029f6b0(void* apThis);

void* FUN_14029f5f0(void* apThis)
{
	FUN_14029f6b0(apThis);
	return apThis;
}
}   // namespace f4m_14029f5f0

// @f4 0x14029f610
namespace f4m_14029f610 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14029f610 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14029f610* FUN_14029f610();
};

extern void FUN_141b10d00(void*);

Cls14029f610* Cls14029f610::FUN_14029f610()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14029f610

// @f4 0x14029f640
namespace f4m_14029f640 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14029f640 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14029f640* FUN_14029f640();
};

extern void FUN_141b10d00(void*);

Cls14029f640* Cls14029f640::FUN_14029f640()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14029f640

// @f4 0x14029f670
namespace f4m_14029f670 {
struct S {
    char pad00[0x1000];
    uint64_t a1000;
    uint32_t a1008;
};

S* FUN_14029f670(S* self)
{
    self->a1000 = 0;
    self->a1008 = 0;
    return self;
}
}   // namespace f4m_14029f670

// @f4 0x14029f690
namespace f4m_14029f690 {
struct S {
    char pad00[0x1000];
    uint64_t a1000;
    uint32_t a1008;
};

S* FUN_14029f690(S* self)
{
    self->a1000 = 0;
    self->a1008 = 0;
    return self;
}
}   // namespace f4m_14029f690

// @f4 0x14029f6b0
namespace f4m_14029f6b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14029f6b0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14029f6b0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<unsigned int, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14029f6b0
class Unknown14029f6b0 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x14029f6b0
    Unknown14029f6b0* FUN_14029f6b0(const Unknown14029f6b0& aCopy);

    const uint32_t* begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return first;
    }
    const uint32_t* end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14029f6b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(uint32_t));
    }

    void Add(const uint32_t& item)
    {
        Unknown14029f6b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

Unknown14029f6b0* Unknown14029f6b0::FUN_14029f6b0(const Unknown14029f6b0& aCopy)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    const uint32_t* item = aCopy.begin();
    const uint32_t* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_14029f6b0

// @f4 0x14029f7a0
namespace f4m_14029f7a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14029f7a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14029f7a0* FUN_14029f7a0();
};

extern void FUN_141b10d00(void*);

Cls14029f7a0* Cls14029f7a0::FUN_14029f7a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14029f7a0

// @f4 0x14029f7d0
namespace f4m_14029f7d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14029f7d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14029f7d0* FUN_14029f7d0();
};

extern void FUN_141b10d00(void*);

Cls14029f7d0* Cls14029f7d0::FUN_14029f7d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14029f7d0

// @f4 0x14029f830
namespace f4m_14029f830 {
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

void* FUN_14029f830(void* apArg1)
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
}   // namespace f4m_14029f830

// @f4 0x14029f870
namespace f4m_14029f870 {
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

void* FUN_14029f870(void* apArg1)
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
}   // namespace f4m_14029f870

// @f4 0x14029f8b0
namespace f4m_14029f8b0 {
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

void* FUN_14029f8b0(void* apArg1)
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
}   // namespace f4m_14029f8b0

// @f4 0x14029f8f0
namespace f4m_14029f8f0 {
void FUN_141b13830(void* apThis);

void* FUN_14029f8f0(void* apThis)
{
	FUN_141b13830(apThis);
	return apThis;
}
}   // namespace f4m_14029f8f0

// @f4 0x14029f920
namespace f4m_14029f920 {
// An object with an intrusive reference count at +8.
struct RefCounted14029f920 {
    void* unk00;
    long refCount;
};

// A counted reference to a RefCounted14029f920.
struct RefPointer14029f920 {
    RefPointer14029f920(RefCounted14029f920* object);

    RefCounted14029f920* object;
};

// Takes a new reference to the object.
RefPointer14029f920::RefPointer14029f920(RefCounted14029f920* object) : object(object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_14029f920

// @f4 0x14029f940
namespace f4m_14029f940 {
struct Copy3_14029f940 { uint64_t a; uint64_t b; uint64_t c; };
Copy3_14029f940* FUN_14029f940(Copy3_14029f940* self, Copy3_14029f940* src)
{
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_14029f940

// @f4 0x14029f960
namespace f4m_14029f960 {
struct Copy3_14029f960 { uint64_t a; uint64_t b; uint64_t c; };
Copy3_14029f960* FUN_14029f960(Copy3_14029f960* self, Copy3_14029f960* src)
{
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_14029f960

// @f4 0x14029f980
namespace f4m_14029f980 {
struct DispatchObject14029f980 { const void* dispatch; };
extern const char DAT_142c6a698[];

DispatchObject14029f980* FUN_14029f980(DispatchObject14029f980* self)
{
    self->dispatch = DAT_142c6a698;
    return self;
}
}   // namespace f4m_14029f980

// @f4 0x14029f990
namespace f4m_14029f990 {
extern char DAT_142c6a6e8;
struct Src_14029f990 { uint64_t a, b, c; };
struct Dst_14029f990 { void* vtbl; uint64_t a, b, c; };
Dst_14029f990* FUN_14029f990(Dst_14029f990* self, Src_14029f990* src)
{
    self->vtbl = &DAT_142c6a6e8;
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_14029f990

// @f4 0x14029f9c0
namespace f4m_14029f9c0 {
// Returns the object itself.
void* FUN_14029f9c0(void* self) { return self; }
}   // namespace f4m_14029f9c0

// @f4 0x14029f9d0
namespace f4m_14029f9d0 {
// Returns the object itself.
void* FUN_14029f9d0(void* self) { return self; }
}   // namespace f4m_14029f9d0

// @f4 0x14029f9e0
namespace f4m_14029f9e0 {
// Returns the object itself.
void* FUN_14029f9e0(void* self) { return self; }
}   // namespace f4m_14029f9e0

// @f4 0x14029f9f0
namespace f4m_14029f9f0 {
// Returns the object itself.
void* FUN_14029f9f0(void* self) { return self; }
}   // namespace f4m_14029f9f0

// @f4 0x14029fa00
namespace f4m_14029fa00 {
extern "C" void FUN_14029f6b0(void* self, void* src);

extern "C" void* FUN_14029fa00(void* self, void* src)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<uint64_t*>(s);
    FUN_14029f6b0(dst + 8, s + 8);
    dst[0x28] = s[0x28];
    return self;
}
}   // namespace f4m_14029fa00

// @f4 0x14029fa40
namespace f4m_14029fa40 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

namespace BSDismember {
// A TRI file joined to a dismembered part.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ConnectedTRI {
    ConnectedTRI(uint64_t id);

    // BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10d00(void* array);

    uint64_t id;
    BSScrapArrayAllocator allocator;
    uint8_t items[8];
    bool loaded;
};

// src: modding community (Buffout 4 PDB)
ConnectedTRI::ConnectedTRI(uint64_t id) : id(id)
{
    FUN_141b10d00(items);
    loaded = false;
}
}
}   // namespace f4m_14029fa40

// @f4 0x14029fa70
namespace f4m_14029fa70 {
// src: PC_PDB_2019 0x14029fa70
// BSDismember::DismembermentData::DismembermentData(const InitParams& arInitParams): copies the cut transforms and
// plane, resolves the triangle shape's vertex/index streams and allocates one flag byte per triangle.

struct NiMatrix3 {
    __m128 entry[3];

    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& other) {
        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[0])));
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[1])));
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), _mm_load_ps(reinterpret_cast<const float*>(&other.entry[2])));
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;    // 00
    union {
        struct {
            NiPoint3 m_Translate;  // 30
            float m_fScale;        // 3c
        };
        __m128 m_TranslateScale;
    };

    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform& other) : m_Rotate(other.m_Rotate) {
        m_fScale = 1.0f;
        _mm_store_ps(reinterpret_cast<float*>(&m_TranslateScale), _mm_load_ps(reinterpret_cast<const float*>(&other.m_TranslateScale)));
    }
};

namespace BSGraphics {
struct TriShapeDataAccess {
    void* pDirect;              // 00
    uint8_t unknown08[0x18];    // 08
    uint32_t uiDataOffset;      // 20
    uint32_t unknown24;         // 24
    uint8_t* pData;             // 28
    uint8_t* pFallback;         // 30
};
}

struct IndexBuffer;

struct TriShapeVtbl {
    void* unknownSlots[61];
    IndexBuffer* (*GetCustomIndexBuffer)(void* shape);  // 1e8
};

struct TriShape {
    TriShapeVtbl* vtable;           // 000
    uint8_t unknown008[0x148];      // 008
    uint64_t uiVertexDesc;          // 150
    uint8_t unknown158[0x8];        // 158
    uint32_t uiNumTris;             // 160
    uint8_t unknown164[0x1c];       // 164
    uint32_t uiNumCustomIndices;    // 180
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1461e0900;
extern const __m128 DAT_142c6a740;
extern const __m128 DAT_142c6a750;

BSGraphics::TriShapeDataAccess* FUN_141d2c2a0(TriShape* shape, bool create);                                   // Utility::GetTriShapeDataAccess
BSGraphics::TriShapeDataAccess* FUN_141d0dd70(void* renderer, IndexBuffer* buffer, bool create);  // Renderer::GetTriShapeDataAccess
uint64_t FUN_141bb1620(TriShape* shape);                                                                        // BSGeometry::GetVertexDesc
void FUN_141b0f450(void* manager, uint32_t* state);                                                             // MemoryManager::UpdateInitState
void* FUN_141b0e470(void* manager);                                                                             // MemoryManager::GetThreadScrapHeap
void* FUN_141b13f70(void* scrapHeap, uint64_t size, uint64_t alignment);                                        // ScrapHeap::Allocate

namespace BSDismember {
struct MeatCapData;
void FUN_14029fd70(MeatCapData* data);  // MeatCapData::MeatCapData

struct MeatCapData {
    MeatCapData() { FUN_14029fd70(this); }

    uint8_t data[0x347010];
};

struct DismembermentData {
    struct InitParams {
        NiTransform kSharedXForm;   // 00
        NiTransform kOriginOffset;  // 40
        __m128 vCutPos;             // 80
        __m128 vCutNormal;          // 90
        TriShape* pOriginalTri;     // a0
    };

    DismembermentData(const InitParams& arInitParams);

    MeatCapData MCData;                          // 000000
    NiTransform kRefPose;                        // 347010
    NiTransform kSharedXForm;                    // 347050
    NiTransform kOriginOffset;                   // 347090
    __m128 vCutPos;                              // 3470d0
    __m128 vCutNormal;                           // 3470e0
    __m128 vMinExtents;                          // 3470f0
    __m128 vMaxExtents;                          // 347100
    TriShape* pOriginalTri;                      // 347110
    BSGraphics::TriShapeDataAccess* pTriData;    // 347118
    BSGraphics::TriShapeDataAccess* pCustomData; // 347120
    const uint8_t* pVerts;                       // 347128
    const uint8_t* pIndices;                     // 347130
    const uint8_t* pBones;                       // 347138
    uint8_t* pFlags;                             // 347140
    uint64_t uiVertDesc;                         // 347148
    uint32_t uiStride;                           // 347150
    uint32_t uiSegment;                          // 347154
    uint32_t uiSubSegment;                       // 347158
    uint32_t uiNumTris;                          // 34715c
    bool bNoBodyStump;                           // 347160
    bool bForceBody;                             // 347161
    bool bForceLimb;                             // 347162
    bool bValid;                                 // 347163
};

DismembermentData::DismembermentData(const InitParams& arInitParams)
    : kSharedXForm(arInitParams.kSharedXForm),
      kOriginOffset(arInitParams.kOriginOffset),
      vCutPos(arInitParams.vCutPos),
      vCutNormal(arInitParams.vCutNormal),
      pOriginalTri(arInitParams.pOriginalTri),
      pTriData(0),
      pCustomData(0) {
    if (pOriginalTri) {
        pTriData = FUN_141d2c2a0(pOriginalTri, true);
        pVerts = pTriData->pData;
        pBones = pVerts + ((pOriginalTri->uiVertexDesc >> 26) & 0x3c);
        IndexBuffer* customIndices = pOriginalTri->vtable->GetCustomIndexBuffer(pOriginalTri);
        if (customIndices) {
            uiNumTris = pOriginalTri->uiNumCustomIndices / 3;
            pCustomData = FUN_141d0dd70(&DAT_1461e0900, customIndices, true);
            pIndices = pCustomData->pDirect ? pCustomData->pData + pCustomData->uiDataOffset : pCustomData->pFallback;
        } else {
            uiNumTris = pOriginalTri->uiNumTris;
            pIndices = pTriData->pDirect ? pTriData->pData + pTriData->uiDataOffset : pTriData->pFallback;
        }
        uiVertDesc = FUN_141bb1620(pOriginalTri);
        uiStride = static_cast<uint32_t>((uiVertDesc << 2) & 0x3c);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        pFlags = static_cast<uint8_t*>(FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), uiNumTris, 16));
        memset(pFlags, 0, uiNumTris);
        const __m128 minExtents = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142c6a740));
        const __m128 maxExtents = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142c6a750));
        _mm_store_ps(reinterpret_cast<float*>(&vMinExtents), minExtents);
        _mm_store_ps(reinterpret_cast<float*>(&vMaxExtents), maxExtents);
    }
}
}
}   // namespace f4m_14029fa70

// @f4 0x14029fd70
namespace f4m_14029fd70 {
struct Element_14029fd70
{
    uint64_t first;              
    uint64_t second;             
};

struct Cell_14029fd70
{
    uint16_t unk00;              
    uint16_t unk02;              
    uint16_t unk04;              
    uint16_t unk06;              
    uint8_t unk08[0x200];        
};

struct Object_14029fd70
{
    uint8_t unk00[0x20000];              
    Element_14029fd70 array1[2048];      
    Element_14029fd70 array2[2048];      
    uint8_t unk30000[0xa200];            
    Cell_14029fd70 array3[6144];         
    uint8_t unk346200[0xe00];            
    uint32_t field347000;                
    uint16_t field347004;                
    uint16_t unk347006;                  
    uint32_t field347008;                
};

void FUN_1402a1780(Object_14029fd70* object);

Object_14029fd70* FUN_14029fd70(Object_14029fd70* object)
{
    uint64_t* first = &object->array1[0].second;
    for (int i = 0x7ff; i >= 0; --i)
    {
        first[-1] = 0;
        first[0] = 0;
        first += 2;
    }

    uint64_t* second = &object->array2[0].second;
    for (int i = 0x7ff; i >= 0; --i)
    {
        second[-1] = 0;
        second[0] = 0;
        second += 2;
    }

    Cell_14029fd70* cell = object->array3;
    for (int i = 0x17ff; i >= 0; --i)
    {
        cell->unk04 = 0;
        cell->unk06 = 0;
        ++cell;
    }

    object->field347000 = 0;
    object->field347004 = 0;
    object->field347008 = 0;
    FUN_1402a1780(object);
    return object;
}
}   // namespace f4m_14029fd70

// @f4 0x14029fe50
namespace f4m_14029fe50 {
union __declspec(align(16)) NiColorA
{
public:
    struct
    {
        float r, g, b, a;
    };
    struct
    {
        uint32_t rBits, gBits, bBits, aBits;
    };
    struct
    {
        uint64_t rg;
        uint64_t ba;
    };

    NiColorA()
    {
        rg = 0;
        ba = 0;
    }
};

struct __declspec(align(16)) NiPoint3A
{
    float x, y, z, w;

    NiPoint3A& operator=(const NiPoint3A& value)
    {
        _mm_store_ps(&x, _mm_load_ps(&value.x));
        return *this;
    }
};

union __declspec(align(16)) NiPoint2
{
public:
    struct
    {
        float x, y;
    };
    uint64_t bits;

    NiPoint2& operator=(const NiPoint2& value)
    {
        bits = value.bits;
        return *this;
    }
};

struct __declspec(align(16)) BoneIndex
{
    unsigned char value[4];
};

struct __declspec(align(16)) Index
{
    uint16_t value;
};

union __declspec(align(16)) EyeData
{
    float value;
    uint32_t bits;
};

extern uint32_t DAT_143848ca0;
extern uint32_t DAT_143848ca4;
extern uint32_t DAT_143848ca8;
extern uint32_t DAT_143848cac;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern NiPoint2 DAT_145c08fd8;

namespace BSDismember
{
struct VertexData
{
    NiColorA Color;
    NiColorA BoneWeights;
    NiPoint3A Position;
    NiPoint3A Normal;
    NiPoint3A Binormal;
    NiPoint3A Tangent;
    NiPoint2 TexCoord0;
    NiPoint2 TexCoord1;
    BoneIndex uiBoneIndex;
    Index uiOriginalIndex;
    Index uiMyIndex;
    EyeData fEyeData;

    VertexData();
};

// src: PC_PDB_2019 0x14029fe50
VertexData::VertexData()
{
    __m128 zero = _mm_setzero_ps();
    Color.rBits = DAT_143848ca0;
    Color.gBits = DAT_143848ca4;
    Color.bBits = DAT_143848ca8;
    const uint32_t alpha = DAT_143848cac;

    _mm_store_ss(&BoneWeights.r, zero);
    Color.aBits = alpha;
    _mm_store_ss(&BoneWeights.g, zero);
    _mm_store_ss(&BoneWeights.b, zero);
    _mm_store_ss(&BoneWeights.a, zero);

    Tangent.x = DAT_145c08da0;
    Tangent.y = DAT_145c08da4;
    Tangent.z = DAT_145c08da8;
    Position = Normal = Binormal = Tangent;

    TexCoord0 = TexCoord1 = DAT_145c08fd8;
    memset(uiBoneIndex.value, 0, sizeof(uiBoneIndex.value));
    fEyeData.bits = 0;
    uiMyIndex.value = 0xffff;
}
}
}   // namespace f4m_14029fe50

// @f4 0x14029ff10
namespace f4m_14029ff10 {
void FUN_14029ff90();

void FUN_14029ff10(void)
{
    FUN_14029ff90();
    return;
}
}   // namespace f4m_14029ff10

// @f4 0x14029ff20
namespace f4m_14029ff20 {
struct BSDismember_SortedBoneData;  // BSDismember::SortedBoneData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>
struct BSDismember_SortedBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14029ff20();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSDismember_SortedBoneDataArrayScrap::FUN_14029ff20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14029ff20

// @f4 0x14029ff50
namespace f4m_14029ff50 {
struct S_14029ff50 { char pad0[0x1000]; void* p; };
void FUN_14029ff50(S_14029ff50* self)
{
    if (self->p)
        self->p = 0;
}
}   // namespace f4m_14029ff50

// @f4 0x14029ff70
namespace f4m_14029ff70 {
struct S_14029ff70 { char pad0[0x1000]; void* p; };
void FUN_14029ff70(S_14029ff70* self)
{
    if (self->p)
        self->p = 0;
}
}   // namespace f4m_14029ff70

// @f4 0x14029ff90
namespace f4m_14029ff90 {
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b114b0(uint64_t);

void FUN_14029ff90(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          FUN_141b114b0((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        FUN_141b10fc0((uint64_t)(value1));
        value1 = value1 + 0xc;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b114b0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_14029ff90
