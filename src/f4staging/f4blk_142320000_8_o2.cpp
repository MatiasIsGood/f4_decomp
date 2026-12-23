// src/f4staging/f4blk_142320000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1423280a0
namespace f4m_1423280a0 {
extern "C" void FUN_14210ec90(void* ptr);
extern "C" void FUN_140003110(void* ptr);

struct Cls_142075910 {
    void* unk00;
};

extern "C" Cls_142075910* FUN_1423280a0(Cls_142075910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        FUN_14210ec90(self->unk00);
    }
    if ((flags & 1) != 0) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1423280a0

// @f4 0x1423280e0
namespace f4m_1423280e0 {
class MemoryHeap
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
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_1423280e0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423280e0

// @f4 0x142328120
namespace f4m_142328120 {
class Heap_142328120
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Free(void* memory);   // 0x60
};

extern Heap_142328120* DAT_146577eb0;

// Stand-in for the destroyed type; its destructor is FUN_14210ead0.
class Object_FUN_14210ead0
{
public:
    ~Object_FUN_14210ead0();

    static void operator delete(void* memory) { DAT_146577eb0->Free(memory); }

    void* FUN_142328120(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it through the heap when bit 0 of the flags is set.
void* Object_FUN_14210ead0::FUN_142328120(uint32_t flags)
{
    this->Object_FUN_14210ead0::~Object_FUN_14210ead0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142328120

// @f4 0x142328160
namespace f4m_142328160 {
struct FUN_142328160_Heap {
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
    virtual void Deallocate(void* block);
};

struct FUN_142328160_Object;

void FUN_14210ead0(FUN_142328160_Object* object);

extern FUN_142328160_Heap* DAT_146577eb0;

// Scalar deleting destructor: runs the destructor body and frees the object on request.
FUN_142328160_Object* FUN_142328160(FUN_142328160_Object* object, uint32_t flags)
{
    FUN_14210ead0(object);
    if (flags & 1) {
        DAT_146577eb0->Deallocate(object);
    }
    return object;
}
}   // namespace f4m_142328160

// @f4 0x1423281a0
namespace f4m_1423281a0 {
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142eeafb8;

struct Cls_1423281a0 {
    void* vtable;
};

extern "C" Cls_1423281a0* FUN_1423281a0(Cls_1423281a0* self, uint32_t flags)
{
    self->vtable = &DAT_142eeafb8;
    FUN_14210ead0(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_1423281a0

// @f4 0x1423281f0
namespace f4m_1423281f0 {
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_1423281f0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" Cls_1423281f0* FUN_1423281f0(Cls_1423281f0* self, uint32_t flags)
{
    void* p = self->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
    }
    FUN_14210ead0(self);
    if (flags & 1) {
        void** vt = *reinterpret_cast<void***>(DAT_146577eb0);
        reinterpret_cast<void(*)(void*, void*)>(vt[12])(DAT_146577eb0, self);
    }
    return self;
}
}   // namespace f4m_1423281f0

// @f4 0x142328240
namespace f4m_142328240 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

struct GraphNode;

void ReleaseGraphNodeChildren(GraphNode* node);

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the node's children, then frees it from the global heap when flag bit 0 is set)
void* GraphNode_Destroy_142328240(GraphNode* object, unsigned int flags)
{
    ReleaseGraphNodeChildren(object);
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142328240

// @f4 0x142328280
namespace f4m_142328280 {
void FUN_14210ebf0(void* object) throw();     // IncRef
void FUN_14210ec90(void* object) throw();     // DecRef

struct Value_142328280
{
    char pad00[0x10];
    int type;           // 0x10
};

struct ValueArray_142328280
{
    Value_142328280** data;     // 0x00
    uint64_t count;             // 0x08
};

void FUN_142329350(ValueArray_142328280* array, ValueArray_142328280* same, uint64_t newCount);

struct Owner_142328280
{
    char pad00[0x10];
    ValueArray_142328280 values;    // 0x10

    void FUN_142328280(Value_142328280* value);
};

void Owner_142328280::FUN_142328280(Value_142328280* value)
{
    if (values.count == 1)
    {
        Value_142328280** slot = values.data;
        if ((*slot)->type == 0xb)
        {
            if (value)
                FUN_14210ebf0(value);
            if (*slot)
                FUN_14210ec90(*slot);
            *slot = value;
            return;
        }
    }
    if (value)
        FUN_14210ebf0(value);
    FUN_142329350(&values, &values, values.count + 1);
    Value_142328280** last = values.data + (values.count - 1);
    if (last)
    {
        if (value)
            FUN_14210ebf0(value);
        *last = value;
    }
    if (value)
        FUN_14210ec90(value);
}
}   // namespace f4m_142328280

// @f4 0x142328340
namespace f4m_142328340 {
extern "C" bool FUN_142328340(void* arg1, void* arg2, uint8_t arg3, uint8_t arg4)
{
    if (arg3 != 0 || arg4 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_142328340

// @f4 0x142328350
namespace f4m_142328350 {
// Returns true when the low byte of the fourth argument is zero.
bool FUN_142328350(int a1, int a2, int a3, unsigned char a4)
{
    return a4 == 0;
}
}   // namespace f4m_142328350

// @f4 0x142328360
namespace f4m_142328360 {
bool FUN_142328360(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}
}   // namespace f4m_142328360

// @f4 0x142328370
namespace f4m_142328370 {
bool FUN_142328370(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}
}   // namespace f4m_142328370

// @f4 0x142328380
namespace f4m_142328380 {
bool FUN_142328380(const void*, const void*, const void*, unsigned char value)
{
    return value == 0;
}
}   // namespace f4m_142328380

// @f4 0x142328390
namespace f4m_142328390 {
class ChildVisitor14232 {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual bool Visit(bool a, bool b, bool c);
};

struct ChildList14232 {
    void* vtable;
    void* owner;
    ChildVisitor14232** children;
    uint64_t count;
};

// src: reasoned name (asks every child in turn, stopping at the first that refuses)
bool FUN_142328390(ChildList14232* list, bool a, bool b, bool c)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        ChildVisitor14232* child = list->children[i];
        if (child && !child->Visit(a, b, c))
            return false;
    }
    return true;
}
}   // namespace f4m_142328390

// @f4 0x142328420
namespace f4m_142328420 {
extern "C" bool FUN_142328420(void* arg1, void* arg2, uint8_t arg3, uint8_t arg4)
{
    if (arg3 != 0 || arg4 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_142328420

// @f4 0x142328430
namespace f4m_142328430 {
void FUN_142329350(void*, void*, int);

void FUN_142328430(void* apArg1)
{
    FUN_142329350(apArg1, apArg1, 0);
}
}   // namespace f4m_142328430

// @f4 0x142328440
namespace f4m_142328440 {
class ShaderAllocator {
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
    virtual void* Allocate(size_t size, uint32_t flags);
};

struct GeometryDesc;

class ShaderManager {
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
    virtual ShaderAllocator* GetAllocator(GeometryDesc* desc);
};

extern ShaderManager* DAT_146577eb0;
extern float DAT_142c54428;

struct GeometryDesc {
    void FUN_142328440(ShaderAllocator* allocator);

    uint8_t unk00[0x18];
    uint8_t shape[0x24];
    float radius;
    float height;
};

void FUN_142327810(void* object, uint8_t* shape, float height, float radius);

// Creates the geometry object for the description.
void GeometryDesc::FUN_142328440(ShaderAllocator* allocator) {
    if (!allocator) {
        allocator = DAT_146577eb0->GetAllocator(this);
    }
    void* memory = allocator->Allocate(0x48, 0);
    if (memory) {
        FUN_142327810(memory, shape, height, radius * 0.05f);
    }
}
}   // namespace f4m_142328440

// @f4 0x142328570
namespace f4m_142328570 {
// src: PC_PDB_2019 0x142328570

extern "C" void* DAT_146577eb0;
extern "C" char DAT_142d274a0[];   // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char DAT_142eeafd8[];   // CacheAsBitmapFilter vtable

typedef void* (__fastcall *AllocFn)(void* self, unsigned __int64 size, unsigned flags);
typedef void* (__fastcall *GetHeapFn)(void* self, const void* filter);

struct FilterLayout {
    void* vptr;
    volatile unsigned int RefCount;
    unsigned int gap;
    unsigned int Type;
    bool Frozen;
};

class CacheAsBitmapFilter {
public:
    void* Clone(void* pheap) const;
};

// src: PC_PDB_2019 0x142328570
void* CacheAsBitmapFilter::Clone(void* pheap) const
{
    if (!pheap)
        pheap = ((GetHeapFn)(*(void***)DAT_146577eb0)[15])(DAT_146577eb0, this);
    void* mem = ((AllocFn)(*(void***)pheap)[10])(pheap, sizeof(FilterLayout), 0);
    if (mem) {
        FilterLayout* p = (FilterLayout*)mem;
        p->Type = 0xb;
        p->Frozen = false;
        p->vptr = DAT_142d274a0;
        p->RefCount = 1;
        p->vptr = DAT_142eeafd8;
        return mem;
    }
    return 0;
}
}   // namespace f4m_142328570

// @f4 0x142328990
namespace f4m_142328990 {
// Scaleform::Render::ShadowFilter::Clone  // src: PDB 1.10.155 (Render_Filters.obj)

namespace Scaleform
{
    namespace Render
    {
        // Scaleform::MemoryHeap  // src: PDB 1.10.155
        // Filter clones are allocated through the heap that owns the filter;
        // when no heap is passed, the global heap resolves it for the object.
        struct MemoryHeap
        {
            virtual void reserved00();
            virtual void reserved01();
            virtual void reserved02();
            virtual void reserved03();
            virtual void reserved04();
            virtual void reserved05();
            virtual void reserved06();
            virtual void reserved07();
            virtual void reserved08();
            virtual void reserved09();
            virtual void* Alloc(unsigned int size, unsigned int flags); // src: PDB 1.10.155
            virtual void reserved11();
            virtual void reserved12();
            virtual void reserved13();
            virtual void reserved14();
            virtual MemoryHeap* GetAllocHeap(void* user); // src: PDB 1.10.155
        };

        // Scaleform::Render::ShadowFilter  // src: PDB 1.10.155
        struct ShadowFilter
        {
            unsigned char pad00[0x18];   // Filter base  // src: reasoned
            unsigned char Params[0x24];  // 0x18: filter parameters block  // src: PDB 1.10.155
            float Distance;              // 0x3c  // src: PDB 1.10.155
            float Angle;                 // 0x40  // src: PDB 1.10.155
            unsigned int pad44;          // 0x44  // src: reasoned

            ShadowFilter* Clone(MemoryHeap* heap); // src: PDB 1.10.155
        };

        // ShadowFilter placement constructor: builds the clone from the source
        // filter's parameters, angle and scaled distance.  // src: PDB 1.10.155
        extern ShadowFilter* FUN_142327c40(
            void* mem, void* params, float angle, float scaledDistance);

        extern MemoryHeap* DAT_146577eb0;

        ShadowFilter* ShadowFilter::Clone(MemoryHeap* heap)
        {
            if (heap == nullptr)
                heap = DAT_146577eb0->GetAllocHeap(this);
            ShadowFilter* clone = reinterpret_cast<ShadowFilter*>(heap->Alloc(0x48, 0));
            if (clone != nullptr)
                return FUN_142327c40(clone, Params, Angle, Distance * 0.05f);
            return clone;
        }
    }
}
}   // namespace f4m_142328990

// @f4 0x142328a10
namespace f4m_142328a10 {
extern "C" void FUN_14210ebf0(void* ptr);

extern "C" void FUN_142328a10(void** self, void** src)
{
    if (self == nullptr) {
        return;
    }
    void* ptr = *src;
    if (ptr != nullptr) {
        FUN_14210ebf0(ptr);
    }
    *self = *src;
}
}   // namespace f4m_142328a10

// @f4 0x142328aa0
namespace f4m_142328aa0 {
// Releases a counted array of referenced objects in reverse order, skipping empty slots.
void FUN_14210ec90(void* object);

void FUN_142328aa0(void** items, size_t count)
{
    void** entry = items + count - 1;
    while (count != 0) {
        void* object = *entry;
        if (object)
            FUN_14210ec90(object);
        --entry;
        --count;
    }
}
}   // namespace f4m_142328aa0

// @f4 0x142328b00
namespace f4m_142328b00 {
struct FUN_142328b00_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void** unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

extern "C" void FUN_142328b00(FUN_142328b00_Struct* self)
{
    if (self->unk28 == 0) {
        for (uint64_t i = 0; i < self->unk18; ++i) {
            uint8_t* item = reinterpret_cast<uint8_t*>(self->unk10[i]);
            item[0x14] = 1;
        }
        self->unk28 = 1;
    }
}
}   // namespace f4m_142328b00

// @f4 0x142328b40
namespace f4m_142328b40 {
// Owner of a one-byte flag at 0x29; the class is not identified yet.
class Unknown142328b40 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    unsigned char unk28;
    bool unk29;

    bool FUN_142328b40();
};

// Returns the flag stored at 0x29.
bool Unknown142328b40::FUN_142328b40()
{
    return unk29;
}
}   // namespace f4m_142328b40

// @f4 0x142328b50
namespace f4m_142328b50 {
// Owner of an 8-byte pointer at 0x10; the class is not identified yet.
class Unknown142328b50 {
public:
    void* unk00;
    void* unk08;
    void* unk10;

    void* FUN_142328b50();
};

// Returns the pointer stored at 0x10.
void* Unknown142328b50::FUN_142328b50()
{
    return unk10;
}
}   // namespace f4m_142328b50

// @f4 0x142328b60
namespace f4m_142328b60 {
struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t* arr;
};

uint64_t FUN_142328b60(Holder* self, size_t idx) {
    return self->arr[idx];
}
}   // namespace f4m_142328b60

// @f4 0x142328b70
namespace f4m_142328b70 {
struct Object_142328b70
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t FUN_142328b70(const Object_142328b70* object)
{
    return object->value;
}
}   // namespace f4m_142328b70

// @f4 0x142328b80
namespace f4m_142328b80 {
struct Object_142328b80
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142328b80(const Object_142328b80* object)
{
    return object->value;
}
}   // namespace f4m_142328b80

// @f4 0x142328b90
namespace f4m_142328b90 {
// FUN_142328b90: returns the pointer field at offset 8 of the object.
// The owning class is not declared by the pack, so a stand-in type is used.
struct Struct_142328b90
{
    int unk00;
    void * ptr08;
};

void * FUN_142328b90(Struct_142328b90 * a)
{
    return a->ptr08;
}
}   // namespace f4m_142328b90

// @f4 0x142328c70
namespace f4m_142328c70 {
struct Object_142328c70
{
    char pad00[0x10];
    int type;               // 0x10
};

void FUN_14210ebf0(void* obj) throw();      // add ref
void FUN_14210ec90(void* obj) throw();      // release

struct Ref_142328c70
{
    Object_142328c70* ptr;
};

struct Slot_142328c70
{
    Object_142328c70* ptr;
};

void FUN_142328ba0(void* list, uint64_t key, Ref_142328c70* ref) throw();

struct Holder_142328c70
{
    char pad00[0x10];
    Slot_142328c70* slots;      // 0x10
    uint64_t count;             // 0x18

    void FUN_142328c70(uint64_t key, Object_142328c70* value);
};

void Holder_142328c70::FUN_142328c70(uint64_t key, Object_142328c70* value)
{
    if (count == 1)
    {
        Slot_142328c70* slot = slots;
        if (slot->ptr->type == 0xb)
        {
            if (value)
                FUN_14210ebf0(value);
            if (slot->ptr)
                FUN_14210ec90(slot->ptr);
            slot->ptr = value;
            return;
        }
    }
    if (value)
        FUN_14210ebf0(value);
    Ref_142328c70 ref = { value };
    FUN_142328ba0(&slots, key, &ref);
    if (value)
        FUN_14210ec90(value);
}
}   // namespace f4m_142328c70

// @f4 0x142328d10
namespace f4m_142328d10 {
// Stand-in for the object whose state is inspected. Fields are named at their byte offsets.
struct RefState {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t count1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t flag37;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3a;
    uint8_t flag3b;
};

bool FUN_142328d10(RefState* state)
{
    return (state->flag37 > 0 || state->flag3b > 0) && state->count1c > 0;
}
}   // namespace f4m_142328d10

// @f4 0x142328d30
namespace f4m_142328d30 {
struct Object;

struct Object
{
	char pad00[0x1c];
	unsigned int u1c;
	float f20;
	float f24;
};



unsigned char FUN_142328d30(Object* apThis)
{
	float v0 = apThis->f24;
	if (apThis->f20 > 20.0f || v0 > 20.0f)
	{
	if (apThis->u1c > 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_142328d30

// @f4 0x142328d60
namespace f4m_142328d60 {
// Always true (a trivial override).
bool FUN_142328d60()
{
    return true;
}
}   // namespace f4m_142328d60

// @f4 0x142328d70
namespace f4m_142328d70 {
uint64_t FUN_142936d3e(uint64_t, uint64_t, uint32_t, uint64_t);

extern unsigned char DAT_143872850[];

bool FUN_142328d70(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = FUN_142936d3e((arg1 + 0x18), reinterpret_cast<uintptr_t>(DAT_143872850), 0x50, arg4);
    return static_cast<uint32_t>(value1) != 0;
}
}   // namespace f4m_142328d70

// @f4 0x142328da0
namespace f4m_142328da0 {
// Always true (a trivial override).
bool FUN_142328da0()
{
    return true;
}
}   // namespace f4m_142328da0

// @f4 0x142328db0
namespace f4m_142328db0 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual bool unknown010();
};

struct Container
{
    uint8_t unknown000[0x10];
    Element** elements;
    uint64_t count;
    uint8_t unknown020[9];
    uint8_t flag029;
};

bool FUN_142328db0(Container* object)
{
    if (object->flag029)
        return true;

    for (uint32_t i = 0; i < object->count; ++i)
    {
        Element* element = object->elements[i];
        if (element && element->unknown010())
            return true;
    }
    return false;
}
}   // namespace f4m_142328db0

// @f4 0x142328e20
namespace f4m_142328e20 {
struct Object;

struct Object
{
	char pad00[0x1c];
	unsigned int u1c;
	char pad20[0x17];
	unsigned char u37;
};



unsigned char FUN_142328e20(Object* apThis)
{
	if (apThis->u37 > 0)
	{
	if (apThis->u1c > 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_142328e20

// @f4 0x142328e40
namespace f4m_142328e40 {
// Reasoned: whether both the byte at 0x37 and the count at 0x1c are nonzero.
struct FUN_142328e40_Object
{
    bool FUN_142328e40() const;

    uint8_t  unk00[0x1c];
    uint32_t count;  // 0x1c
    uint8_t  unk20[0x17];
    uint8_t  level;  // 0x37
};

bool FUN_142328e40_Object::FUN_142328e40() const
{
    if (level > 0 && count > 0)
        return true;
    return false;
}
}   // namespace f4m_142328e40

// @f4 0x142328e60
namespace f4m_142328e60 {
// Always true (a trivial override).
bool FUN_142328e60()
{
    return true;
}
}   // namespace f4m_142328e60

// @f4 0x142328e70
namespace f4m_142328e70 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_142329350(Object* object, Object* target, uint64_t count);
void FUN_14210ebf0(void* source);

void FUN_142328e70(Object* object, void* const& source)
{
    FUN_142329350(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_14210ebf0(source);
        *last = source;
    }
}
}   // namespace f4m_142328e70

// @f4 0x142328ed0
namespace f4m_142328ed0 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_142329350(Object* object, Object* target, uint64_t count);
void FUN_14210ebf0(void* source);

void FUN_142328ed0(Object* object, void* const& source)
{
    FUN_142329350(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_14210ebf0(source);
        *last = source;
    }
}
}   // namespace f4m_142328ed0

// @f4 0x142328f30
namespace f4m_142328f30 {
// The block move from the C runtime; declared here so it binds to this image.
extern "C" void* memmove(void* dst, const void* src, size_t count);

// A heap array of reference counted objects.  src: reasoned name
struct PtrList {
    void** data;     // 0x00
    size_t count;    // 0x08
};

extern "C" void FUN_14210ec90(void* object);
extern "C" void FUN_142329350(PtrList* list, PtrList* source, size_t index);

// Removes the element at index: releases it, shifts the rest down and drops the count.
// src: reasoned name
void RemovePointerAt(PtrList* self, size_t index)
{
    if (self->count == 1)
        return FUN_142329350(self, self, 0);
    void* item = self->data[index];
    if (item)
        FUN_14210ec90(item);
    memmove(&self->data[index], &self->data[index + 1],
            (self->count - index - 1) * sizeof(void*));
    --self->count;
}
}   // namespace f4m_142328f30
