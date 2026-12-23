// src/f4staging/f4blk_140840000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140840000
namespace f4m_140840000 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_140840000(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_140840000

// @f4 0x140840040
namespace f4m_140840040 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140840040(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140840040

// @f4 0x140840070
namespace f4m_140840070 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140840070(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140840070

// @f4 0x1408400d0
namespace f4m_1408400d0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1408400d0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1408400d0(PointerArray_1408400d0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1408400d0

// @f4 0x140840130
namespace f4m_140840130 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140840130 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140840130(PointerArray_140840130* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140840130

// @f4 0x140840190
namespace f4m_140840190 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140840190 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140840190(PointerArray_140840190* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140840190

// @f4 0x1408401f0
namespace f4m_1408401f0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1408401f0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1408401f0(PointerArray_1408401f0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1408401f0

// @f4 0x140840250
namespace f4m_140840250 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140840250 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140840250(PointerArray_140840250* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140840250

// @f4 0x1408403d0
namespace f4m_1408403d0 {
class Element;

class Target
{
public:
    virtual void unknown000(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_1408403d0(Element** source);

    Target** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1408403d0(Element** source)
{
    Target** current = count == 0 ? 0 : items;
    Target** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        Target* item = *current;
        Element* element = *source;
        item->unknown000(element);
    }
    return 1;
}
}   // namespace f4m_1408403d0

// @f4 0x140840460
namespace f4m_140840460 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140840460(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140840460

// @f4 0x1408405e0
namespace f4m_1408405e0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace VATSCamera {
// The base of the VATS camera states.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BaseState {
public:
    BaseState();
    virtual ~BaseState();

    BSTArray targets;
};

// src: modding community (Buffout 4 PDB)
BaseState::BaseState()
{
}
}
}   // namespace f4m_1408405e0

// @f4 0x140840630
namespace f4m_140840630 {
struct VATSCamera_ModifierBase;  // VATSCamera::ModifierBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<VATSCamera::ModifierBase*, BSTArrayHeapAllocator>
struct VATSCamera_ModifierBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140840630();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VATSCamera_ModifierBasePtrArray::FUN_140840630()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140840630

// @f4 0x1408406c0
namespace f4m_1408406c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14083f8b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408406c0(void* apArg1, int apArg2)
{
    FUN_14083f8b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1408406c0

// @f4 0x140840720
namespace f4m_140840720 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d08128[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

void* FUN_140840720(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d08128;
    if ((&apArg1->m8)[0] != 0)
    {
        FUN_141b111f0(&apArg1->m8, apArg2);
        apArg1->m18 = 0;
    }
    FUN_141b10fc0(&apArg1->m18);
    FUN_141b11250(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140840720

// @f4 0x1408407b0
namespace f4m_1408407b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14083f2f0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1408407b0(void* object, uint32_t flags)
{
    FUN_14083f2f0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1408407b0

// @f4 0x140840810
namespace f4m_140840810 {
extern "C" {
    void FUN_141b10fc0(void* base);
    void FUN_141b11250(void* allocator);
    void FUN_141b0f450(uint64_t* manager, int* state);
    extern uint64_t DAT_1438cc980;
    extern int DAT_1438cce00;
    extern void* DAT_142d08128[];
}

struct ItemArray_140840810 : BSTArrayHeapAllocator {
    BSTArrayBase items;                 

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct CameraState_140840810 {
    void* vtable;                       
    ItemArray_140840810 items;          
};

CameraState_140840810* FUN_140840810(CameraState_140840810* object, int flags)
{
    object->vtable = DAT_142d08128;
    object->items.Destroy();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140840810

// @f4 0x1408408a0
namespace f4m_1408408a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1408408a0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408408a0

// @f4 0x1408408e0
namespace f4m_1408408e0 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void FUN_14083eab0(unsigned __int64, void*);
void FUN_1408408e0(Obj* self, unsigned __int64 a) { FUN_14083eab0(a, self->m_v); }
}   // namespace f4m_1408408e0

// @f4 0x1408408f0
namespace f4m_1408408f0 {
// Spring state of the FOV modifier: the current value and the target it is driven toward.
struct FOVSpringState {
    float current;
    float unknown4;
    float unknown8;
    float target;
};

// The modifier holds its spring state through a pointer at +8.
struct FOVSpringModifier {
    void* vtable;
    FOVSpringState* spring;
};

// The object whose field receives the spring output.
struct FOVSpringOutput {
    char unknown[0x3c];
    float value;
};

void FUN_1404a68a0(FOVSpringState* spring, float target, float* out);

// Advances the spring toward its target and copies the current value into the output field.
void FUN_1408408f0(FOVSpringModifier* self, FOVSpringOutput* output) {
    FOVSpringState* spring = self->spring;
    FUN_1404a68a0(spring, spring->target, &output->value);
    output->value = spring->current;
}
}   // namespace f4m_1408408f0

// @f4 0x140840930
namespace f4m_140840930 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void FUN_14083e940(unsigned __int64, void*);
void FUN_140840930(Obj* self, unsigned __int64 a) { FUN_14083e940(a, self->m_v); }
}   // namespace f4m_140840930

// @f4 0x140840940
namespace f4m_140840940 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void FUN_14083e830(unsigned __int64, void*);
void FUN_140840940(Obj* self, unsigned __int64 a) { FUN_14083e830(a, self->m_v); }
}   // namespace f4m_140840940

// @f4 0x140840950
namespace f4m_140840950 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void FUN_14083e560(unsigned __int64, void*);
void FUN_140840950(Obj* self, unsigned __int64 a) { FUN_14083e560(a, self->m_v); }
}   // namespace f4m_140840950

// @f4 0x140840960
namespace f4m_140840960 {
// addr: 0x140840960
// src: public symbol VATSCamera Modifier ModFuncStateCopy StateOutput Call, PC_PDB_2019 0x140840960

namespace VATSCamera
{
    struct NiPoint4_140840960
    {
        float x;
        float y;
        float z;
        float w;

        NiPoint4_140840960& operator=(const NiPoint4_140840960& arOther)
        {
            float fX = arOther.x;
            float fW = arOther.w;
            float fZ = arOther.z;
            float fY = arOther.y;
            x = fX;
            y = fY;
            z = fZ;
            w = fW;
            return *this;
        }
    };

    struct NiMatrix3_140840960
    {
        NiPoint4_140840960 entry[3];
    };

    struct NiPoint3_140840960
    {
        float x;
        float y;
        float z;
    };

    struct StateOutput_140840960
    {
        NiMatrix3_140840960 Rotation;
        NiPoint3_140840960 Translation;
        float fFOV;
    };

    struct ModFuncStateCopy_140840960
    {
    };

    class ModifierBase_140840960
    {
    public:
        virtual ~ModifierBase_140840960();
    };

    template <typename T, typename U>
    class Modifier_140840960 : public ModifierBase_140840960
    {
    public:
        U& rData;

        virtual void FUN_140840960(U& arOutput);
    };

    void Modifier_140840960<ModFuncStateCopy_140840960, StateOutput_140840960>::FUN_140840960(StateOutput_140840960& arOutput)
    {
        arOutput = rData;
    }
}
}   // namespace f4m_140840960

// @f4 0x140840a00
namespace f4m_140840a00 {
struct VATSCamera_ModifierBase;  // VATSCamera::ModifierBase

// BSTArray<VATSCamera::ModifierBase*, BSTArrayHeapAllocator>
struct VATSCamera_ModifierBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VATSCamera_ModifierBasePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140840a00

// @f4 0x140840a60
namespace f4m_140840a60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140840a60(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140840a60(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140840a60

// @f4 0x140840b60
namespace f4m_140840b60 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140840b60(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140840b60

// @f4 0x140840bb0
namespace f4m_140840bb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140840bb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140840bb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140840bb0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140840bb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140840bb0(void* context, Entry140840bb0** item)
{
    EntryManager140840bb0* manager = DAT_1458cd0a0;
    Entry140840bb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140840bb0

// @f4 0x140840c00
namespace f4m_140840c00 {
extern "C" void FUN_140840fa0();
extern "C" void FUN_1408415c0();
extern "C" void* FUN_140d3ca50(void* self);
extern "C" void* DAT_145aa4278;
extern "C" uint8_t DAT_145a592b1;
extern "C" uint8_t DAT_145a592b2;
extern "C" uint8_t DAT_145a592b3;
extern "C" uint8_t DAT_145a54484;

extern "C" void FUN_140840c00()
{
    FUN_140840fa0();
    if (DAT_145a592b3 != 0) {
        if (DAT_145a592b1 != 0) {
            FUN_1408415c0();
        }
        if (DAT_145a592b2 == 0) {
            FUN_140840fa0();
        }
        DAT_145a54484 = 0;
        void* obj = FUN_140d3ca50(DAT_145aa4278);
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x139) = 1;
        DAT_145a592b3 = 0;
    }
}
}   // namespace f4m_140840c00

// @f4 0x140840c60
namespace f4m_140840c60 {
extern void* DAT_145aa4388;
extern uint8_t DAT_145a592b3;
extern void* DAT_145aa4288;
extern void* DAT_14374d8c8;
extern void* DAT_145a544d0;
extern uint8_t DAT_145a592b2;
extern uint8_t DAT_1437497f2;
extern uint8_t DAT_145a592b0;
extern void* DAT_145aa4358;
extern void* DAT_145aa4278;
extern uint8_t DAT_145a54484;
extern void* DAT_1458d0ab0;
extern uint8_t DAT_145a592b5;
extern uint8_t DAT_146723030;
extern uint8_t DAT_145a592b1;

struct Object_140840c60;

struct GlobalRoot_140840c60
{
    uint8_t unk00[0x8b0];           
    Object_140840c60* actor;         
};

struct Controller_140840c60
{
    uint8_t unk00[0x58];            
    uint64_t unk58;                 
};

struct CellInfo_140840c60
{
    uint8_t unk00[0x3d];            
    uint8_t flag3d;                 
};

struct Settings_140840c60
{
    uint8_t unk00[0x108];           
    uint8_t unk108;                 
};

struct Target_140840c60
{
    uint8_t unk00[0xa0];            
    uint8_t unkA0;                  
};

struct Holder_140840c60
{
    uint8_t unk00[0x140];           
    Target_140840c60* unk140;       
};

struct DialogState_140840c60
{
    uint8_t unk00[0x139];           
    uint8_t unk139;                 
};

struct Effect_140840c60
{
    uint8_t unk00[0x10];            
    uint16_t flags10;               
};

struct PlayerState_140840c60
{
    uint8_t unk00[0xa0];            
    Object_140840c60* currentActor;  
    uint64_t unkA8;                 
    uint8_t unkB0;                  
};

Object_140840c60* FUN_1400f7a80(Controller_140840c60* controller);
Object_140840c60* FUN_1404935e0(Object_140840c60* actor);
Object_140840c60* FUN_140152eb0(void* source);
CellInfo_140840c60* FUN_140493070(Object_140840c60* actor, uint32_t index);
void FUN_1407c1800(CellInfo_140840c60* cell, void* data, int* mode, uint32_t flags);
DialogState_140840c60* FUN_140d3ca50(void* source);
Effect_140840c60* FUN_1407dfef0(PlayerState_140840c60* player, uint32_t index);
void FUN_1408410f0();
void FUN_1408412d0();

void FUN_140840c60()
{
    GlobalRoot_140840c60* root = (GlobalRoot_140840c60*)DAT_145aa4388;
    DAT_145a592b3 = 1;
    Object_140840c60* actor = root->actor;

    if (!actor)
        actor = FUN_1400f7a80((Controller_140840c60*)DAT_145aa4288);

    while (actor && FUN_1404935e0(actor))
        actor = FUN_1404935e0(actor);

    if (!actor)
        actor = FUN_140152eb0(DAT_14374d8c8);

    if (actor && !FUN_140493070(actor, 0)->flag3d)
        actor = FUN_140152eb0(DAT_14374d8c8);

    Settings_140840c60* settings = (Settings_140840c60*)DAT_145a544d0;
    DAT_145a592b2 = 0;
    uint8_t enabled = settings->unk108 & 1;
    DAT_1437497f2 = 0;
    DAT_145a592b0 = enabled;

    Controller_140840c60* controller = (Controller_140840c60*)DAT_145aa4288;
    if (controller->unk58 == 0 && actor == FUN_1400f7a80(controller))
    {
        int mode = 2;
        Target_140840c60* target = ((Holder_140840c60*)DAT_145aa4358)->unk140;
        FUN_1407c1800(FUN_140493070(actor, 0), &target->unkA0, &mode, 0);
    }

    DAT_145a54484 = 1;
    FUN_140d3ca50(DAT_145aa4278)->unk139 = 0;

    PlayerState_140840c60* player = (PlayerState_140840c60*)DAT_1458d0ab0;
    DAT_145a592b5 = player->unkB0;
    Effect_140840c60* effect = FUN_1407dfef0(player, 0);
    if (effect)
        effect->flags10 |= 0x1000;

    DAT_146723030 = 1;
    ((PlayerState_140840c60*)DAT_1458d0ab0)->currentActor = actor;
    ((PlayerState_140840c60*)DAT_1458d0ab0)->unkB0 = 0;
    FUN_1408410f0();

    if (DAT_145a592b1)
        FUN_1408412d0();
}
}   // namespace f4m_140840c60

// @f4 0x140840e00
namespace f4m_140840e00 {
extern "C" void FUN_1408415c0();
extern "C" void FUN_140840fa0();
extern "C" void* FUN_140d3ca50(void* self);
extern "C" char DAT_145a592b3;
extern "C" char DAT_145a592b1;
extern "C" char DAT_145a592b2;
extern "C" char DAT_145a54484;
extern "C" void* DAT_145aa4278;

extern "C" void FUN_140840e00()
{
    if (DAT_145a592b3 == 0) {
        return;
    }
    if (DAT_145a592b1 != 0) {
        FUN_1408415c0();
    }
    if (DAT_145a592b2 == 0) {
        FUN_140840fa0();
    }
    void* self = DAT_145aa4278;
    DAT_145a54484 = 0;
    void* obj = FUN_140d3ca50(self);
    *reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(obj) + 0x139) = 1;
    DAT_145a592b3 = 0;
}
}   // namespace f4m_140840e00

// @f4 0x140840e60
namespace f4m_140840e60 {
struct Type_145aa4288;
struct Type_1458d3300;
struct Result4;
struct Result6;
struct Type4_98;
struct Type5_80;
class Type6_10;
class Type7_18;

struct Type_145aa4288
{
	char pad00[0x98];
	Type4_98* p98;
};

struct Type_1458d3300
{
	char pad00[0x48];
	unsigned __int64 u48;
};

struct Result4
{
	char pad00[0x738];
	unsigned __int64 u738;
};

struct Result6
{
	char pad00[0x10];
	unsigned short u10;
};

struct Type4_98
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x50];
	Type5_80* p80;
};

struct Type5_80
{
	char pad00[0x10];
	Type6_10* p10;
	Type7_18* p18;
};

class Type6_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

class Type7_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

extern unsigned char DAT_145a592b1;
extern unsigned char DAT_145a54484;
extern Type_145aa4288* DAT_145aa4288;
extern unsigned char DAT_145c0a2d0;
extern Type_1458d3300* DAT_1458d3300;
extern unsigned __int64 DAT_145a592b8;
extern unsigned __int64 DAT_1458d0ab0;
extern unsigned __int64 DAT_145a592c0;
extern unsigned __int64 DAT_1467220e8;
extern char DAT_1459d96b0[];
extern char DAT_1459d9710[];
void FUN_1408412d0();
void FUN_1406556f0(Type4_98*);
void FUN_14064c030(Type4_98*, unsigned int);
void FUN_14064d320(Type4_98*, unsigned int);
Result4* FUN_14006b2a0();
void FUN_140651be0(Type4_98*, unsigned __int64, unsigned char);
Result6* FUN_1407dfef0(unsigned __int64, unsigned int);
void FUN_14064da60(Type4_98*, float);
void FUN_1427daa80(unsigned __int64, void*);
void FUN_1427dabe0(unsigned __int64);
void FUN_1427dad60(unsigned __int64);
void FUN_1427dad70(unsigned __int64, void*);
void FUN_140d0cdf0();

void FUN_140840e60()
{
	DAT_145a54484 = 0;
	if (!DAT_145a592b1)
	{
	FUN_1408412d0();
	}
	Type_145aa4288* v0 = DAT_145aa4288;
	DAT_145c0a2d0 = 1;
	Type4_98* v1 = v0->p98;
	if (v1)
	{
	DAT_145a592b8 = DAT_1458d3300->u48;
	FUN_1406556f0(v1);
	FUN_14064c030(v1, 0);
	FUN_14064d320(v1, 3);
	Result4* r4 = FUN_14006b2a0();
	unsigned __int64 v2 = r4->u738;
	if (v2)
	{
	FUN_140651be0(v1, v2, 1);
	}
	Result6* r6 = FUN_1407dfef0(DAT_1458d0ab0, 0);
	if (r6)
	{
	r6->u10 = r6->u10 | 0x1000;
	}
	DAT_145a592c0 = v1->u28;
	v1->u28 = 0;
	FUN_14064da60(v1, 0.0f);
	FUN_1427daa80(DAT_1467220e8, DAT_1459d96b0);
	FUN_1427dabe0(DAT_1467220e8);
	FUN_1427dad60(DAT_1467220e8);
	FUN_1427dad70(DAT_1467220e8, DAT_1459d9710);
	v1->p80->p10->V45(1);
	v1->p80->p18->V45(1);
	}
	FUN_140d0cdf0();
}
}   // namespace f4m_140840e60

// @f4 0x140840fa0
namespace f4m_140840fa0 {
class BGSDistantObjectBlock;
class BGSTerrainChunk;
struct ImageSpaceBaseData;
class ImageSpaceManager;
class Sky;
class TESWaterReflections;
class TESWaterSystem;
class WorldCameraMode;
class BGSDistantObjectBlock {
public:
    static void SetMapMode(bool);
};
class BGSTerrainChunk {
public:
    static void AttachWater(bool);
    static void SetMapMode(bool);
};
class ImageSpaceManager {
public:
    void SetOverrideBaseData(ImageSpaceBaseData const *);
    void ResetToBaseData();
};
class Sky {
public:
    enum WeatherStateOperation {};
    friend class WorldCameraMode;
protected:
    void PerformWeatherStateOp(Sky::WeatherStateOperation);
public:
    void Update(float);
    void ClearStoredCloudTextures();
};
class TESWaterSystem {
public:
    TESWaterReflections * FindWaterReflectionCubeMap(bool);
};
class WorldCameraMode {
public:
    static void UndoCameraMoveTransition();
private:
    static void ReturnWorldToNormal();
};

extern uint8_t DAT_1437497f2;
extern uint8_t * DAT_1458d0ab0;
extern int64_t DAT_1458d3300;
extern uint8_t DAT_145a54484;
extern char DAT_145a592b0;
extern char DAT_145a592b1;
extern uint8_t DAT_145a592b2;
extern char DAT_145a592b3;
extern uint8_t DAT_145a592b5;
extern uint64_t DAT_145a592b8;
extern uint64_t DAT_145a592c0;
extern int64_t DAT_145aa4288;
extern uint8_t DAT_145c0a2d0;
extern uint8_t * DAT_1467220e8;

// src: PC_PDB_2019 0x140840fa0
void WorldCameraMode::UndoCameraMoveTransition()
{
    uint8_t *self;
    uint8_t *v1;

    if (DAT_145a592b3 != '\0') {
        DAT_145a54484 = 1;
        if (DAT_145a592b1 == '\0') {
            WorldCameraMode::ReturnWorldToNormal();
        }
        DAT_145c0a2d0 = 0;
        DAT_1437497f2 = 1;
        if (DAT_145a592b0 != '\0') {
            BGSTerrainChunk::AttachWater(false);
        }
        BGSTerrainChunk::SetMapMode(false);
        BGSDistantObjectBlock::SetMapMode(false);
        self = *(uint8_t **)(DAT_145aa4288 + 0x98);
        if (self != (uint8_t *)0x0) {
            ((Sky *)(self))->PerformWeatherStateOp((Sky::WeatherStateOperation)(1));
            {
                uint64_t saved = DAT_145a592b8;
                *(uint64_t *)(DAT_1458d3300 + 0x48) = saved;
            }
            {
                uint8_t mode = DAT_145a592b5;
                DAT_1458d0ab0[0xb0] = mode;
            }
            ((ImageSpaceManager *)(DAT_1467220e8))->SetOverrideBaseData((ImageSpaceBaseData const *)((uint8_t *)0x0));
            ((ImageSpaceManager *)(DAT_1467220e8))->ResetToBaseData();
            *(uint64_t *)(self + 0x28) = DAT_145a592c0;
            DAT_145a592c0 = 0;
            *(uint8_t *)(*(int64_t *)(self + 0x88) + 0x512) = 1;
            ((Sky *)(self))->Update(0.0f);
            ((Sky *)(self))->ClearStoredCloudTextures();
        }
        DAT_145a592b8 = 0;
        v1 = ((uint8_t *)(((TESWaterSystem *)(DAT_1458d0ab0))->FindWaterReflectionCubeMap(false)));
        if (v1 != (uint8_t *)0x0) {
            *(uint16_t *)(v1 + 0x10) = *(uint16_t *)(v1 + 0x10) & 0xefff;
        }
        *(uint64_t *)(DAT_1458d0ab0 + 0xa0) = 0;
        DAT_145a592b2 = 1;
    }
    return;
}
}   // namespace f4m_140840fa0
