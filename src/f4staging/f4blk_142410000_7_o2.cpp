// src/f4staging/f4blk_142410000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1424173b0
namespace f4m_1424173b0 {
struct Record_1424173b0
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void FUN_1424173b0(const Record_1424173b0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1424173b0

// @f4 0x1424173c0
namespace f4m_1424173c0 {
struct Record_1424173c0
{
    unsigned char unknown[0x68];
    double value;
};

void FUN_1424173c0(Record_1424173c0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1424173c0

// @f4 0x1424173d0
namespace f4m_1424173d0 {
struct Record_1424173d0
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void FUN_1424173d0(const Record_1424173d0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1424173d0

// @f4 0x1424173e0
namespace f4m_1424173e0 {
struct Record_1424173e0
{
    unsigned char unknown[0x70];
    double value;
};

void FUN_1424173e0(Record_1424173e0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1424173e0

// @f4 0x1424173f0
namespace f4m_1424173f0 {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const DAT_142f19010[];
extern const ObjectDefinition DAT_142f18ac0;

void FUN_142216d90(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
MovieChild* FUN_142216df0(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void FUN_1420cfe40(MovieRoot*, MovieChild*);
void FUN_14205f840(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* FUN_1424173f0(MovieLoadContext* context);
};

MovieInstance* MovieInstance::FUN_1424173f0(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        FUN_142216d90(newRoot, context, &DAT_142f18ac0);
        newRoot->dispatch = DAT_142f19010;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        child = FUN_142216df0(child, context, &DAT_142f18ac0);
    }
    else
        child = nullptr;
    FUN_1420cfe40(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        FUN_14205f840(wrapper, root);
    return this;
}
}   // namespace f4m_1424173f0

// @f4 0x1424174d0
namespace f4m_1424174d0 {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const DAT_142f18fb0[];
extern const ObjectDefinition DAT_142f18e20;

void FUN_142166e80(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
MovieChild* FUN_142166960(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void FUN_1420cfe40(MovieRoot*, MovieChild*);
void FUN_14205f840(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* FUN_1424174d0(MovieLoadContext* context);
};

MovieInstance* MovieInstance::FUN_1424174d0(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        FUN_142166e80(newRoot, context, &DAT_142f18e20);
        newRoot->dispatch = DAT_142f18fb0;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        child = FUN_142166960(child, context, &DAT_142f18e20);
    }
    else
        child = nullptr;
    FUN_1420cfe40(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        FUN_14205f840(wrapper, root);
    return this;
}
}   // namespace f4m_1424174d0

// @f4 0x1424175b0
namespace f4m_1424175b0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142166e80(ConstructedObject* object);

extern const char DAT_142f18fb0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1424175b0(ConstructedObject* object)
{
    FUN_142166e80(object);
    object->vtable = &DAT_142f18fb0;
    return object;
}
}   // namespace f4m_1424175b0

// @f4 0x1424175e0
namespace f4m_1424175e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19010[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1424175e0();
};
// Base class constructor.
void FUN_142216d90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1424175e0()
{
    FUN_142216d90(this);
    vftable = DAT_142f19010;
    return this;
}
}   // namespace f4m_1424175e0

// @f4 0x142417610
namespace f4m_142417610 {
struct Counted_142417610
{
    char pad00[0x20];
    uint32_t refs;              // 0x20
};

class Owner_142417610
{
public:
    void FUN_142417610();
    void FUN_14206e3c0();

    char pad00[0xc8];
    uintptr_t tagged;           // 0xc8
};

void FUN_1420c6790(Counted_142417610* object);

void Owner_142417610::FUN_142417610()
{
    uintptr_t value = tagged;
    if (value)
    {
        if (value & 1)
        {
            tagged = value - 1;
            FUN_14206e3c0();
            return;
        }
        Counted_142417610* object = (Counted_142417610*)value;
        uint32_t count = object->refs;
        if (count & 0x3fffff)
        {
            object->refs = count - 1;
            FUN_1420c6790(object);
        }
    }
    FUN_14206e3c0();
}
}   // namespace f4m_142417610

// @f4 0x142417670
namespace f4m_142417670 {
struct ScriptObject
{
    void* dispatch;
    uintptr_t taggedCollector;
    ScriptObject* next;
    ScriptObject* previous;
    uint32_t referenceState;
};

struct ScriptBinding
{
    std::aligned_storage<0xc8, 8>::type bindingState;
    uintptr_t taggedObject;
};

void FUN_1420c6790(ScriptObject* object);
void FUN_14206e3c0(ScriptBinding* binding);

void FUN_142417670(ScriptBinding* binding)
{
    const uintptr_t taggedObject = binding->taggedObject;
    if (taggedObject)
    {
        if (static_cast<uint8_t>(taggedObject) & 1)
        {
            binding->taggedObject = taggedObject - 1;
            return FUN_14206e3c0(binding);
        }

        ScriptObject* object = reinterpret_cast<ScriptObject*>(taggedObject);
        const uint32_t state = object->referenceState;
        if (state & 0x3fffff)
        {
            object->referenceState = state - 1;
            FUN_1420c6790(object);
        }
    }

    return FUN_14206e3c0(binding);
}
}   // namespace f4m_142417670

// @f4 0x1424176d0
namespace f4m_1424176d0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1424176d0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1424176d0

// @f4 0x142417740
namespace f4m_142417740 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_142417740(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142417740

// @f4 0x1424177b0
namespace f4m_1424177b0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f19630;
extern const void* const DAT_142f19aa0[];
extern const void* const DAT_142f19a20[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLDocument
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLDocument(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f19aa0;
    }
    static Pickable<XMLDocument> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLDocument
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLDocument(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f19a20;
    }
};
}}

namespace Classes { namespace fl_xml {
class XMLDocument;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f19630 (TypeInfo "XMLDocument", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLDocument> ClassTraits::fl_xml::XMLDocument::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLDocument> ctr(new (mh) XMLDocument(vm, DAT_142f19630));
    Pickable<InstanceTraits::fl_xml::XMLDocument> itr(new (mh) InstanceTraits::fl_xml::XMLDocument(vm, DAT_142f19630));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1424177b0

// @f4 0x142417890
namespace f4m_142417890 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f191e0;
extern const void* const DAT_142f19b00[];
extern const void* const DAT_142f19b60[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLNodeType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNodeType(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f19b00;
    }
    static Pickable<XMLNodeType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLNodeType;
}}

namespace Classes { namespace fl_xml {
class XMLNodeType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t ELEMENT_NODE;
    uint32_t TEXT_NODE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNodeType(ClassTraits::fl_xml::XMLNodeType& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f19b60;
        ELEMENT_NODE = 1;
        TEXT_NODE = 3;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f191e0 (TypeInfo "XMLNodeType", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLNodeType> ClassTraits::fl_xml::XMLNodeType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLNodeType> ctr(new (mh) XMLNodeType(vm, DAT_142f191e0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_xml::XMLNodeType> itr(static_cast<InstanceTraits::fl_xml::XMLNodeType*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f191e0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_xml::XMLNodeType> cl(new (mh) Classes::fl_xml::XMLNodeType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142417890

// @f4 0x142417990
namespace f4m_142417990 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f19270;
extern const void* const DAT_142f19920[];
extern const void* const DAT_142f198a0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_xml {
class XMLNode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNode(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f19920;
    }
    static Pickable<XMLNode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_xml {
class XMLNode
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    XMLNode(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f198a0;
    }
};
}}

namespace Classes { namespace fl_xml {
class XMLNode;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f19270 (TypeInfo "XMLNode", package "flash.xml"; its factory slot is this function)
Pickable<ClassTraits::fl_xml::XMLNode> ClassTraits::fl_xml::XMLNode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<XMLNode> ctr(new (mh) XMLNode(vm, DAT_142f19270));
    Pickable<InstanceTraits::fl_xml::XMLNode> itr(new (mh) InstanceTraits::fl_xml::XMLNode(vm, DAT_142f19270));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142417990

// @f4 0x142417a70
namespace f4m_142417a70 {
void FUN_1420be0d0(void *);

void *FUN_142417a70(void *object)
{
    FUN_1420be0d0(object);
    return object;
}
}   // namespace f4m_142417a70

// @f4 0x142417a90
namespace f4m_142417a90 {
void FUN_1420be0d0(void* apThis);

void* FUN_142417a90(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_142417a90

// @f4 0x142417ab0
namespace f4m_142417ab0 {
// FUN_142417ab0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142417ab0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142417ab0 a_pred);

void FUN_142417ab0(void* a_first, void* a_last, Less_142417ab0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142417ab0

// @f4 0x142417ac0
namespace f4m_142417ac0 {
// FUN_142417ac0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142417ac0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_142417ac0 a_pred);

void FUN_142417ac0(void* a_first, void* a_last, Less_142417ac0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_142417ac0

// @f4 0x142417b10
namespace f4m_142417b10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19aa0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142417b10();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142417b10()
{
    FUN_142166e80(this);
    vftable = DAT_142f19aa0;
    return this;
}
}   // namespace f4m_142417b10

// @f4 0x142417b40
namespace f4m_142417b40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19a20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142417b40();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142417b40()
{
    FUN_142166ee0(this);
    vftable = DAT_142f19a20;
    return this;
}
}   // namespace f4m_142417b40

// @f4 0x142417b70
namespace f4m_142417b70 {
struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned char u90;
	char pad91[0x7];
	unsigned __int64 u98;
};
extern void* DAT_142f19980[];
void FUN_142417c10(Object* apThis);

Object* FUN_142417b70(Object* apThis)
{
	FUN_142417c10(apThis);
	apThis->pVtable = DAT_142f19980;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u98 = 0;
	return apThis;
}
}   // namespace f4m_142417b70

// @f4 0x142417bb0
namespace f4m_142417bb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19920[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142417bb0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142417bb0()
{
    FUN_142166e80(this);
    vftable = DAT_142f19920;
    return this;
}
}   // namespace f4m_142417bb0

// @f4 0x142417be0
namespace f4m_142417be0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f198a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142417be0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142417be0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f198a0;
    return this;
}
}   // namespace f4m_142417be0

// @f4 0x142417c10
namespace f4m_142417c10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20]; // +0x8
    Object2* m28; // +0x28
    uint8_t pad30[0x10]; // +0x30
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    int m60; // +0x60
    uint8_t pad64[0x4]; // +0x64
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x80]; // +0x0
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10]; // +0x0
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208]; // +0x0
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40]; // +0x0
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18]; // +0x0
    int m18; // +0x18
};

extern unsigned char DAT_142f19800[];
void FUN_142166f40(Object*, void*, void*, void*);

void* FUN_142417c10(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    FUN_142166f40(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = DAT_142f19800;
    (&apArg1->m40)[0] = 0;
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    Object5* nameStr = (Object5*)((uint8_t*)apArg1->m28->m80->m10->m208 + 0x40);
    apArg1->m58 = nameStr;
    ++((Object6*)nameStr)->m18;
    apArg1->m60 = 0;
    Object5* valueStr = (Object5*)((uint8_t*)apArg1->m28->m80->m10->m208 + 0x40);
    apArg1->m68 = valueStr;
    ++((Object6*)valueStr)->m18;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    return apArg1;
}
}   // namespace f4m_142417c10

// @f4 0x142417c90
namespace f4m_142417c90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f19b00[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_142417c90();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_142417c90()
{
    FUN_142166e80(this);
    vftable = DAT_142f19b00;
    return this;
}
}   // namespace f4m_142417c90

// @f4 0x142417cc0
namespace f4m_142417cc0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	unsigned int u50;
	unsigned int u54;
};
extern void* DAT_142f19b60[];
void FUN_14205f840(Object* apThis);

Object* FUN_142417cc0(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f19b60;
	apThis->u50 = 1;
	apThis->u54 = 3;
	return apThis;
}
}   // namespace f4m_142417cc0

// @f4 0x142417d20
namespace f4m_142417d20 {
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
void FUN_142417d20(HandleOwner* object) {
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
}   // namespace f4m_142417d20

// @f4 0x142417d90
namespace f4m_142417d90 {
struct Counted_142417d90
{
    char pad00[0x20];
    uint32_t refs;              // 0x20
};

void FUN_1420c6790(Counted_142417d90* object);

static inline void Release(uintptr_t* slot)
{
    uintptr_t value = *slot;
    if (value)
    {
        if (value & 1)
            *slot = value - 1;
        else
        {
            Counted_142417d90* object = (Counted_142417d90*)value;
            uint32_t count = object->refs;
            if (count & 0x3fffff)
            {
                object->refs = count - 1;
                FUN_1420c6790(object);
            }
        }
    }
}

class Owner_142417d90
{
public:
    void FUN_142417d90();
    void FUN_142417ec0();

    char pad00[0x80];
    uintptr_t c80;
    uintptr_t c88;
    char pad90[8];
    uintptr_t c98;
};

void Owner_142417d90::FUN_142417d90()
{
    Release(&c98);
    Release(&c88);
    Release(&c80);
    FUN_142417ec0();
}
}   // namespace f4m_142417d90

// @f4 0x142417e50
namespace f4m_142417e50 {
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
void FUN_142417e50(HandleOwner* object) {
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
}   // namespace f4m_142417e50

// @f4 0x142417ec0
namespace f4m_142417ec0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    unsigned RefCount;   // 20
private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr {
public:
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
}}}

namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() {
        ASStringNode* pThisNode = pNode;
        if (--pThisNode->RefCount == 0)
            pThisNode->ReleaseNode();
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Object : public RefCountBaseGC<328> {
};
namespace Instances { namespace fl_xml {
// XMLNode as laid out after its base (the base destructor is FUN_14206c290).
class XMLNode {
public:
    void FUN_142417ec0();   // XMLNode::~XMLNode
    void FUN_14206c290();   // base class destructor
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SPtr<Object> pFirstChild;      // 40
    SPtr<Object> pLastChild;       // 48
    SPtr<Object> pParent;          // 50
    ASString kLocalName;           // 58
    uint64_t unk60;
    ASString kNodeValue;           // 68
    SPtr<Object> pPrevSibling;     // 70
    SPtr<Object> pNextSibling;     // 78
};
}}
}
}}

// src: PC_PDB_2019 0x142417ec0 (XMLNode::~XMLNode: members in reverse order, then the base destructor)
void Scaleform::GFx::AS3::Instances::fl_xml::XMLNode::FUN_142417ec0() {
    pNextSibling.~SPtr();
    pPrevSibling.~SPtr();
    kNodeValue.~ASString();
    kLocalName.~ASString();
    pParent.~SPtr();
    pLastChild.~SPtr();
    pFirstChild.~SPtr();
    FUN_14206c290();
}
}   // namespace f4m_142417ec0

// @f4 0x142417fe0
namespace f4m_142417fe0 {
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
void FUN_142417fe0(HandleOwner* object) {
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
}   // namespace f4m_142417fe0
