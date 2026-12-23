// src/f4staging/f4blk_1402e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>

// @f4 0x1402e3060
namespace f4m_1402e3060 {
namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

typedef BSVisit::BSVisitControl (__cdecl *ScenegraphVisitor)(NiAVObject*);

BSVisit::BSVisitControl FUN_1402e3060(NiAVObject* ap3D, ScenegraphVisitor visitor);

BSVisit::BSVisitControl FUN_1402e3060(NiAVObject* ap3D, ScenegraphVisitor visitor)
{
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = visitor(node);
            if (result == BSVisit::SkipChildren)
            {
                result = BSVisit::Continue;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != BSVisit::Stop; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1402e3060(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402e3060

// @f4 0x1402e3130
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402e3130 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1402e3130(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1402e3130
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402e31a0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402e31a0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1402e31a0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_1402e31a0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402e3210
namespace f4m_1402e3210 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* FUN_141b10d00(uint32_t* size);
bool FUN_141b10d50(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of pointers taken from a scrap heap.
class PointerScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
PointerScrapArray* FUN_1402e3210(PointerScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    FUN_141b10d00(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    FUN_141b10d50(&array->size, &functor, capacity, 0x8);
    return array;
}
}   // namespace f4m_1402e3210

// @f4 0x1402e3280
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402e3280 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1402e3280(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_1402e3280
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402e3460
namespace f4m_1402e3460 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c6e848[];

uint64_t FUN_1402e3460(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6e848);
    FUN_140151bd0(0x61, arg1);
    return arg1;
}
}   // namespace f4m_1402e3460

// @f4 0x1402e3530
namespace f4m_1402e3530 {
struct Anonymous_namespace_AddonLoopingSoundEntry;  // `anonymous_namespace'::AddonLoopingSoundEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1402e3530();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap::FUN_1402e3530()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1402e3530

// @f4 0x1402e3560
namespace f4m_1402e3560 {
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry;  // `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::BSScrapArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1402e3560

// @f4 0x1402e3590
namespace f4m_1402e3590 {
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

    void FUN_1402e3590();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1402e3590()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1402e3590

// @f4 0x1402e35c0
namespace f4m_1402e35c0 {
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

    void FUN_1402e35c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1402e35c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1402e35c0

// @f4 0x1402e3690
namespace f4m_1402e3690 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1402e3690 {
    uint8_t unk00[8];
    void* unk08;
};

struct RefCounted_1402e3690 {
    volatile long refCount;
    uint32_t unk04;
    void* unk08;
};

struct RefCounted2_1402e3690 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1402e3690(Cls_1402e3690* self)
{
    RefCounted_1402e3690* rbx = static_cast<RefCounted_1402e3690*>(self->unk08);
    if (rbx == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&rbx->refCount) != 0) {
        return;
    }
    RefCounted2_1402e3690* rcx = static_cast<RefCounted2_1402e3690*>(rbx->unk08);
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
        }
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_1402e3690

// @f4 0x1402e3700
namespace f4m_1402e3700 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1402e3700 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted_1402e3700 {
    volatile long refCount;
    uint32_t unk04;
    void* unk08;
};

struct RefCounted2_1402e3700 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1402e3700(Cls_1402e3700* self)
{
    RefCounted_1402e3700* rbx = static_cast<RefCounted_1402e3700*>(self->unk08);
    self->unk10 = nullptr;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            RefCounted2_1402e3700* inner = static_cast<RefCounted2_1402e3700*>(rbx->unk08);
            if (inner != nullptr) {
                if (_InterlockedDecrement(&inner->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(inner);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(inner);
                }
            }
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
}
}   // namespace f4m_1402e3700

// @f4 0x1402e3780
namespace f4m_1402e3780 {
// Does nothing (an empty override or callback).
void FUN_1402e3780()
{
}
}   // namespace f4m_1402e3780

// @f4 0x1402e3790
namespace f4m_1402e3790 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1402e3790 {
    volatile long refCount;
    uint8_t unk04[4];
    void* unk08;
};

struct Inner_1402e3790 {
    void** vtable;
    volatile long refCount;
};

extern "C" void FUN_1402e3790(RefCounted_1402e3790** self)
{
    RefCounted_1402e3790* ptr = *self;
    if (ptr != nullptr) {
        if (_InterlockedDecrement(&ptr->refCount) == 0) {
            Inner_1402e3790* inner = static_cast<Inner_1402e3790*>(ptr->unk08);
            if (inner != nullptr) {
                if (_InterlockedDecrement(&inner->refCount) == 0) {
                    reinterpret_cast<void(*)(Inner_1402e3790*)>(inner->vtable[1])(inner);
                }
            }
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_1402e3790

// @f4 0x1402e3800
namespace f4m_1402e3800 {
class TESForm;
class BGSAddonNode;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory()
{
    FUN_140151c30(97);
    FUN_140151af0(this);
}
}   // namespace f4m_1402e3800

// @f4 0x1402e3890
namespace f4m_1402e3890 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void FUN_1402e4500(RefObject* object);

RefPtr* FUN_1402e3890(RefPtr* self, RefPtr* source)
{
    RefObject* newObject = source->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        FUN_1402e4500(oldObject);
    }
    return self;
}
}   // namespace f4m_1402e3890

// @f4 0x1402e39a0
namespace f4m_1402e39a0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_1402e3700(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_1402e39a0(Obj* self, int flag)
{
    FUN_1402e3700(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1402e39a0

// @f4 0x1402e3a00
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e3a00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAddonNode;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSAddonNode, 97>* FUN_1402e3a00(ConcreteFormFactory<BGSAddonNode, 97>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e3a00
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e3a70
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e3a70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAddonNode;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSAddonNode, 97>* FUN_1402e3a70(ConcreteFormFactory<BGSAddonNode, 97>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAddonNode, 97>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e3a70
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402e3ae0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402e3ae0 {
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

uint8_t* FUN_1402e3ae0(uint8_t* object, unsigned int flags)
{
    NiRefObject* referenced = *reinterpret_cast<NiRefObject**>(object + 0x8);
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
}   // namespace f4m_1402e3ae0
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402e3b50
namespace f4m_1402e3b50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6e338[];
extern unsigned char DAT_142c6e678[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458cf080;
void* FUN_140052c90(void*);
void* FUN_1401129f0(void*, void*);
void* FUN_140324400(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1402e3b50(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c6e338;
    apArg1->m68 = DAT_142c6e678;
    if (DAT_1458cf080 != 0)
    {
        FUN_1401129f0(DAT_1458cf080, apArg1);
    }
    FUN_140052c90(&apArg1->m68);
    FUN_140324400(apArg1);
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
}   // namespace f4m_1402e3b50

// @f4 0x1402e3bf0
namespace f4m_1402e3bf0 {
void FUN_1402e2320(void* object);
extern const void* const DAT_142c6e6d8[];
void FUN_141b96670(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BGSAddonNodeSoundHandleExtra; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSAddonNodeSoundHandleExtra(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c6e6d8;
    FUN_1402e2320(object);
    FUN_141b96670(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e3bf0

// @f4 0x1402e3c70
namespace f4m_1402e3c70 {
// src: modding community (Buffout 4 PDB; in an unnamed namespace)
namespace {
class AddonLoopingSoundEntry;
}

class ScrapHeap;

// BSTArray<AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(AddonLoopingSoundEntry*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t AddonLoopingSoundEntryPtrArrayScrap::Add(AddonLoopingSoundEntry*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AddonLoopingSoundEntry*));
    new (&static_cast<AddonLoopingSoundEntry**>(data)[index]) AddonLoopingSoundEntry*(static_cast<AddonLoopingSoundEntry*&&>(item));
    return index;
}
}   // namespace f4m_1402e3c70

// @f4 0x1402e3cd0
namespace f4m_1402e3cd0 {
// `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry {
    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::Add(const BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry*>(data)[index]) BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry(item);
    }
    return index;
}
}   // namespace f4m_1402e3cd0

// @f4 0x1402e3d40
namespace f4m_1402e3d40 {
struct Anonymous_namespace_AddonLoopingSoundEntry;  // `anonymous_namespace'::AddonLoopingSoundEntry
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AddonLoopingSoundEntry*, BSScrapArrayAllocator>
struct Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AddonLoopingSoundEntryPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_AddonLoopingSoundEntry*));
}
}   // namespace f4m_1402e3d40

// @f4 0x1402e3d80
namespace f4m_1402e3d80 {
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntry;  // `BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry
class ScrapHeap;

// BSTArray<`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry, BSScrapArrayAllocator>
struct BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSAddonNodeSoundHandleExtra_UpdateLoopingSoundsVoid_2_ScoredEntryArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds(void)'::`2'::ScoredEntry) */);
}
}   // namespace f4m_1402e3d80

// @f4 0x1402e3dc0
namespace f4m_1402e3dc0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>>
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402e3dc0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::FUN_1402e3dc0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_1402e3dc0

// @f4 0x1402e3e50
namespace f4m_1402e3e50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1402e3e50(bool enable);
};

void NiCamera::FUN_1402e3e50(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402e3e50

// @f4 0x1402e3e80
namespace f4m_1402e3e80 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1402e3e80(bool enable);
};

void NiCamera::FUN_1402e3e80(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402e3e80

// @f4 0x1402e3ee0
namespace f4m_1402e3ee0 {
class MemoryManager;
class BGSAddonNode;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAddonNode* FUN_1402e11d0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSAddonNode, static_cast<ENUM_FORM_ID>(97)> {
public:
    virtual BGSAddonNode* FUN_1402e3ee0();
};

// src: RTTI identifies the form factory specialization.
BGSAddonNode* ConcreteFormFactory<BGSAddonNode, static_cast<ENUM_FORM_ID>(97)>::FUN_1402e3ee0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xc8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402e11d0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402e3ee0

// @f4 0x1402e3f30
namespace f4m_1402e3f30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402e3f30(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402e3f30

// @f4 0x1402e3fd0
namespace f4m_1402e3fd0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1402e3fd0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1402e3fd0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1402e3fd0
