// src/f4staging/f4blk_1405c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1405cd0d0
namespace f4m_1405cd0d0 {
void FUN_1405d3150(void*);

int FUN_1405cd0d0(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_1405d3150(v1);
    return 1;
}
}   // namespace f4m_1405cd0d0

// @f4 0x1405cd0f0
namespace f4m_1405cd0f0 {
void FUN_1405d31e0(void*);

int FUN_1405cd0f0(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_1405d31e0(v1);
    return 1;
}
}   // namespace f4m_1405cd0f0

// @f4 0x1405cd110
namespace f4m_1405cd110 {
// src: RTTI
class BGSHeadPart : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSHeadPart.
BGSHeadPart* FUN_1405cd110(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSHeadPart*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1405cd110

// @f4 0x1405cd140
namespace f4m_1405cd140 {
// src: RTTI
class TESFurniture : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESFurniture.
TESFurniture* FUN_1405cd140(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESFurniture*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1405cd140

// @f4 0x1405cd170
namespace f4m_1405cd170 {
enum SEX
{
    SEX_MALE,
    SEX_FEMALE
};

class TESNPC {
public:
    SEX GetSex();
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

extern void* DAT_145aa4388;

static inline void AddItem(ScrapArray* arr, TESNPC* npc)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arr);
    uint32_t index = arr->AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        TESNPC** slot = (TESNPC**)((uint8_t*)arr->data + (uint64_t)index * 8);
        if (slot) {
            *slot = npc;
        }
    }
}

class Collector {
public:
    void* race;
    SEX sex;
    bool needFlag;
    ScrapArray* out;

    int FUN_1405cd170(TESNPC* npc);
};

int Collector::FUN_1405cd170(TESNPC* npc)
{
    if (*(void**)((uint8_t*)npc + 0x1b8) == race && npc->GetSex() == sex) {
        if (!needFlag || ((uint8_t)(*(uint32_t*)((uint8_t*)npc + 0x70) >> 2) & 1)) {
            if (npc != *(TESNPC**)((uint8_t*)DAT_145aa4388 + 0xe0)) {
                AddItem(out, npc);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405cd170

// @f4 0x1405cd280
namespace f4m_1405cd280 {
extern "C" void FUN_1405cd280(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace f4m_1405cd280

// @f4 0x1405cd320
namespace f4m_1405cd320 {
extern "C" int FUN_1405887b0(void* self);
extern "C" int FUN_140588d10(int value);

struct Cls_1405cd320 {
    void* ptr00;
    int maxValue;
    uint32_t pad0c;
    void* ptr10;
    int minValue;
};

extern "C" int FUN_1405cd320(Cls_1405cd320* self, void* obj)
{
    if (obj != nullptr) {
        int value = FUN_140588d10(FUN_1405887b0(obj));
        if (value > self->maxValue) {
            self->maxValue = value;
            self->ptr00 = obj;
        }
        if (value < self->minValue) {
            self->minValue = value;
            self->ptr10 = obj;
        }
    }
    return 1;
}
}   // namespace f4m_1405cd320

// @f4 0x1405cd370
namespace f4m_1405cd370 {
extern "C" bool FUN_14071dca0(void* self, void* arg);

struct FUN_1405cd370_Struct {
    void* unk00;
    void* unk08;
};

extern "C" int FUN_1405cd370(FUN_1405cd370_Struct* self, void* ptr)
{
    if (ptr != nullptr) {
        if (FUN_14071dca0(ptr, self->unk08)) {
            self->unk00 = ptr;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1405cd370

// @f4 0x1405cd3c0
namespace f4m_1405cd3c0 {
extern "C" int FUN_1405887b0(void* self);
extern "C" void* FUN_140da4320(void* self);
extern "C" void FUN_140588910(void* self, void* a, int b);
extern "C" void* DAT_145aa4388;

extern "C" int FUN_1405cd3c0(void* self, void* obj)
{
    if (obj != nullptr) {
        if (FUN_1405887b0(obj) <= 3) {
            void* global = DAT_145aa4388;
            void* field = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x28);
            void* result = FUN_140da4320(global);
            FUN_140588910(field, result, 6);
        }
    }
    return 1;
}
}   // namespace f4m_1405cd3c0

// @f4 0x1405cd410
namespace f4m_1405cd410 {
bool IsSelectedValue(int value);

class BSScrapArrayOfPointers_1405c4410
{
public:
    uint32_t AddUnique(void* const& item);
};

struct Part_1405cd410
{
    char pad00[0x74];
    int index;              // 0x74
    void** children;        // 0x78
    char pad80[8];
    uint32_t childCount;    // 0x88

    void** begin() const { return childCount == 0 ? 0 : children; }
    void** end() const { return childCount == 0 ? 0 : children + childCount; }
};

struct Collector_1405cd410
{
    BSScrapArrayOfPointers_1405c4410* array;    // 0x00
    uint32_t* usedFlags;                        // 0x08

    int FUN_1405cd410(void* apPart);
};

int Collector_1405cd410::FUN_1405cd410(void* apPart)
{
    Part_1405cd410* part = (Part_1405cd410*)apPart;
    if (part)
    {
        bool used = (*usedFlags & (1 << part->index)) != 0;
        bool unselected = !IsSelectedValue(part->index);
        if (!used || unselected)
        {
            array->AddUnique(apPart);
            *usedFlags |= 1 << part->index;
            Collector_1405cd410 child = *this;
            void** it = part->begin();
            void** last = part->end();
            for (; it != last; ++it)
            {
                if (child.FUN_1405cd410(*it) != 1)
                    break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405cd410

// @f4 0x1405cd510
namespace f4m_1405cd510 {
class BGSHeadPart;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
            if (GetData()[i] == aItem) uiFound = i;
        return uiFound;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiAfter = size - auiIndex - auiCount;
        uint32_t uiMove = uiAfter < auiCount ? uiAfter : auiCount;
        MoveItems(GetData(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

namespace
{
    // Removes each visited head part from a scrap list; stops and records a failure when one is missing.
    struct RemovePartsFromList
    {
        BSTArray<BGSHeadPart*, BSScrapArrayAllocator>* pList;
        bool bFailed;

        BSContainer::ForEachResult operator()(BGSHeadPart* apPart);
    };

    // src: PC_PDB_2019 0x1405cd510
    BSContainer::ForEachResult RemovePartsFromList::operator()(BGSHeadPart* apPart)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apPart)
        {
            uint32_t uiIndex = pList->Find(apPart);
            if (uiIndex == 0xFFFFFFFF)
            {
                bFailed = true;
                eResult = BSContainer::Stop;
            }
            else
                pList->Remove(uiIndex);
        }
        return eResult;
    }
}
}   // namespace f4m_1405cd510

// @f4 0x1405cd750
namespace f4m_1405cd750 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1405d1df0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1405cd750 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1405cd750* FUN_1405cd750(int flags);
};

Cls1405cd750* Cls1405cd750::FUN_1405cd750(int flags)
{
    FUN_1405d1df0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1405cd750

// @f4 0x1405cd7b0
namespace f4m_1405cd7b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1405cd7b0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cd7b0

// @f4 0x1405cd830
namespace f4m_1405cd830 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1405cd830(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cd830

// @f4 0x1405cd8b0
namespace f4m_1405cd8b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1405cd8b0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cd8b0

// @f4 0x1405cd930
namespace f4m_1405cd930 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1405cd930(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cd930

// @f4 0x1405cd9b0
namespace f4m_1405cd9b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb9d28;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1405cd9b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb9d28;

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
}   // namespace f4m_1405cd9b0

// @f4 0x1405cda00
namespace f4m_1405cda00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1405cc030(void*, int);

void* FUN_1405cda00(void* apArg1, int apArg2)
{
    FUN_1405cc030((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1405cda00

// @f4 0x1405cda60
namespace f4m_1405cda60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1405cc0f0(void*, int);

void* FUN_1405cda60(void* apArg1, int apArg2)
{
    FUN_1405cc0f0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1405cda60

// @f4 0x1405cdac0
namespace f4m_1405cdac0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1405cdac0(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405cdac0

// @f4 0x1405cdb10
namespace f4m_1405cdb10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1405cdb10(void** self, uint32_t flags) {
    self[5] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405cdb10

// @f4 0x1405cdb60
namespace f4m_1405cdb60 {
struct MemoryManager;
struct Stream;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct StreamBinding
{
    virtual ~StreamBinding();
    Stream* source;
    Stream* boundStream;

    StreamBinding* FUN_1405cdb60(uint32_t destructionFlags);
};

StreamBinding* StreamBinding::FUN_1405cdb60(uint32_t destructionFlags)
{
    boundStream = 0;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1405cdb60

// @f4 0x1405cdbb0
namespace f4m_1405cdbb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1405cdbb0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405cdbb0

// @f4 0x1405cdc00
namespace f4m_1405cdc00 {
struct MemoryManager;
struct Stream;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct StreamBinding
{
    virtual ~StreamBinding();
    Stream* source;
    Stream* boundStream;

    StreamBinding* FUN_1405cdc00(uint32_t destructionFlags);
};

StreamBinding* StreamBinding::FUN_1405cdc00(uint32_t destructionFlags)
{
    boundStream = 0;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1405cdc00

// @f4 0x1405cdc50
namespace f4m_1405cdc50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1405cdc50(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1405cdc50

// @f4 0x1405cdcb0
namespace f4m_1405cdcb0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cbab58[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteBoundObjectFormFactoryOfTESNPC; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteBoundObjectFormFactoryOfTESNPC(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbab58;
    FUN_140151c30(45);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405cdcb0

// @f4 0x1405cdd20
namespace f4m_1405cdd20 {
extern const void* DAT_142cbab58[];
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void FUN_140151c30(unsigned char type);
extern void FUN_140151af0(void* factory);
extern void FUN_141b0f450(void*, unsigned int*);
extern void FUN_141b0f2e0(void*, void*, bool);
// src: RTTI ConcreteFormFactory<TESNPC,45>; reasoned deleting destructor name.
void* DeleteTESNPCFormFactory(void* factory, unsigned int flags)
{
    *static_cast<const void**>(factory) = DAT_142cbab58;
    FUN_140151c30(45);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1405cdd20

// @f4 0x1405cdd90
namespace f4m_1405cdd90 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cbab58[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESNPC; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESNPC(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbab58;
    FUN_140151c30(45);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405cdd90

// @f4 0x1405cde00
namespace f4m_1405cde00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b96670(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405cde00(void* object, uint32_t flags)
{
    FUN_141b96670(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cde00

// @f4 0x1405cde60
namespace f4m_1405cde60 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_1405cde60(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cde60

// @f4 0x1405cdee0
namespace f4m_1405cdee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1402aa9c0(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

void* FUN_1405cdee0(Object* apArg1, int apArg2)
{
    FUN_1402aa9c0(apArg1, apArg2);
    if (apArg1->m0 != 0)
    {
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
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
}   // namespace f4m_1405cdee0

// @f4 0x1405cdf60
namespace f4m_1405cdf60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1405cdf60(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1405cdf60

// @f4 0x1405cdfb0
namespace f4m_1405cdfb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1405cdfb0(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1405cdfb0
