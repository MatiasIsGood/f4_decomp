// src/f4staging/f4blk_140790000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <atomic>
#include <stdint.h>

// @f4 0x140790000
namespace f4m_140790000 {
extern void FUN_14249c4f0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_140790000(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_14249c4f0(data);
                data += 0xb0;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_140790000

// @f4 0x140790060
namespace f4m_140790060 {
extern void FUN_1424891c0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140790060(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1424891c0(data);
                data += 0x30;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140790060

// @f4 0x1407900d0
namespace f4m_1407900d0 {
extern void FUN_14249c4f0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_1407900d0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_14249c4f0(data);
                data += 0xb0;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_1407900d0

// @f4 0x140790170
namespace f4m_140790170 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct Element {
    void FUN_1424891c0();
    uint8_t unk00[0x30];
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        T* items = static_cast<T*>(data);
        if (items) {
            uint32_t count = size;
            if (count) {
                T* cur = items;
                size_t remaining = count;
                do {
                    cur->FUN_1424891c0();
                    ++cur;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct Owner;
void FUN_14077b5a0(Owner* owner);

struct Owner {
    void FUN_140790170();

    uint8_t unk000[0x140];
    Array<Element> elements;
};

// Destroys the element array, then the base part.
void Owner::FUN_140790170() {
    elements.Destroy();
    FUN_14077b5a0(this);
}
}   // namespace f4m_140790170

// @f4 0x140790260
namespace f4m_140790260 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140790260(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140790260

// @f4 0x1407902b0
namespace f4m_1407902b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407902b0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_1407902b0

// @f4 0x140790300
namespace f4m_140790300 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d00;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PathBuilderFactory {
    void* vtable;
};

// Stores the factory base vtable, then frees the object when the low flag bit is set.
void* FUN_140790300(PathBuilderFactory* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d00;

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
}   // namespace f4m_140790300

// @f4 0x140790350
namespace f4m_140790350 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140790350(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140790350

// @f4 0x1407903a0
namespace f4m_1407903a0 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestClosestGoal_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407903a0

// @f4 0x1407903f0
namespace f4m_1407903f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140790170(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407903f0(void* apArg1, int apArg2)
{
    FUN_140790170(apArg1, apArg2);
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
}   // namespace f4m_1407903f0

// @f4 0x1407904e0
namespace f4m_1407904e0 {
struct BSPathingLocation;  // BSPathingLocation

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSPathingLocation) */);
}
}   // namespace f4m_1407904e0

// @f4 0x140790520
namespace f4m_140790520 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
bool FUN_140790520(uint8_t *self,int64_t *a1, uint8_t *a3);
class MemoryManager {
    friend bool FUN_140790520(uint8_t *self,int64_t *a1, uint8_t *a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_145a074f0;
bool FUN_14078f150(uint8_t *, uint8_t *, uint8_t *);

void FUN_14249c4f0(uint8_t *);

bool FUN_140790520(uint8_t *self,int64_t *a1, uint8_t *a3)
{
    int *v1;
    int64_t *v2;
    uint64_t *v3;
    uint8_t *this_00;
    int v4;
    bool v5;
    int v6;
    uint64_t *home_10;

    v2 = (int64_t *)*a1;
    if (v2 != (int64_t *)0x0) {
        if (DAT_145a074f0 == 0) {
            BSCRC32::GenerateCRC(*(unsigned int *)((uint32_t *)&DAT_145a074f0), (char const *__restrict)("PathingRequestClosestGoal"), (BSCRC32::ForceCaseMode)(0), 0);
        }
        v4 = DAT_145a074f0;
        v6 = (int)((*(vfunc_t *)(*(vfunc_t **)(*v2 + 8)))(v2));
        if (v6 == v4) {
            v3 = (uint64_t *)*a1;
            home_10 = v3;
            if (v3 != (uint64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            v5 = FUN_14078f150((uint8_t *)(self + 8), (uint8_t *)&home_10,a3);
            if (v3 != (uint64_t *)0x0) {
                v1 = (int *)(v3 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
                }
            }
            goto LAB_1407905c2;
        }
    }
    v5 = false;
LAB_1407905c2:
    this_00 = *(uint8_t **)a3;
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_00) == 0) {
            FUN_14249c4f0(this_00);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
    }
    return v5;
}
}   // namespace f4m_140790520

// @f4 0x140790630
namespace f4m_140790630 {
extern "C" void FUN_1424891c0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140790630(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1424891c0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140790630

// @f4 0x1407906a0
namespace f4m_1407906a0 {
extern "C" void FUN_14249c4f0(void* self);
extern "C" void FUN_141b114b0(void* self);

struct Container_1407906a0 {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t size;
};

extern "C" void FUN_1407906a0(Container_1407906a0* self, uint8_t flag)
{
    void* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                FUN_14249c4f0(p);
                p += 0xb0;
            }
        }
        if (flag != 0) {
            FUN_141b114b0(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_1407906a0

// @f4 0x140790710
namespace f4m_140790710 {
// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void FUN_142488da0();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathingLocationArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_142488da0();
        }
        ++item;
    }
}
}   // namespace f4m_140790710

// @f4 0x140790760
namespace f4m_140790760 {
// One element of the array (0xB0 bytes). Its constructor clears a word at the start, stores
// 0x80000000 at +0x08, builds two empty sub-arrays and ends with a -1 float and a zero word.
struct ArrayElement {
    uint32_t unk00;    // +0x00
    uint32_t unk04;    // +0x04
    uint32_t unk08;    // +0x08
    uint32_t unk0C;    // +0x0C
    uint32_t unk10;    // +0x10
    uint32_t unk14;    // +0x14
    uint32_t unk18;    // +0x18
    uint32_t unk1C;    // +0x1C
    uint32_t unk20;    // +0x20
    uint32_t unk24;    // +0x24
    uint32_t unk28;    // +0x28
    uint32_t unk2C;    // +0x2C
    uint32_t unk30;    // +0x30
    uint32_t unk34;    // +0x34
    uint32_t unk38;    // +0x38
    uint32_t unk3C;    // +0x3C
    uint32_t unk40;    // +0x40
    uint32_t unk44;    // +0x44
    uint32_t unk48;    // +0x48
    uint32_t unk4C;    // +0x4C
    uint32_t unk50;    // +0x50
    uint32_t unk54;    // +0x54
    uint32_t unk58;    // +0x58
    uint32_t unk5C;    // +0x5C
    uint32_t unk60;    // +0x60
    uint32_t unk64;    // +0x64
    uint32_t unk68;    // +0x68
    uint32_t unk6C;    // +0x6C
    uint32_t unk70;    // +0x70
    uint32_t unk74;    // +0x74
    uint32_t unk78;    // +0x78
    uint32_t unk7C;    // +0x7C
    uint32_t unk80;    // +0x80
    uint32_t unk84;    // +0x84
    uint32_t unk88;    // +0x88
    uint32_t unk8C;    // +0x8C
    uint32_t unk90;    // +0x90
    uint32_t unk94;    // +0x94
    uint32_t unk98;    // +0x98
    uint32_t unk9C;    // +0x9C
    uint32_t unkA0;    // +0xA0
    uint32_t unkA4;    // +0xA4
    uint32_t unkA8;    // +0xA8
    uint32_t unkAC;    // +0xAC
};

// The dynamic array of elements: the heap allocator owns the block, the base holds the count.
// src: reasoned name (shared BSTArray heap allocator followed by the shared element count)
class ElementArray : public BSTArrayBase, public BSTArrayHeapAllocator
{
public:
    void FUN_140790760(uint32_t start, uint32_t count);
};

void FUN_14249c410(ArrayElement* element);

// Default-constructs count elements of the block, starting at the given index.
void ElementArray::FUN_140790760(uint32_t start, uint32_t count)
{
    ArrayElement* element = static_cast<ArrayElement*>(data) + start;
    if (count == 0)
        return;
    uint64_t remaining = count;
    do {
        if (element)
            FUN_14249c410(element);
        ++element;
    } while (--remaining);
}
}   // namespace f4m_140790760

// @f4 0x140790840
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140790840 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140790840(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140790840
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140790860
namespace f4m_140790860 {
// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void FUN_1424891c0();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::DestructItems(uint32_t start, uint32_t count)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1424891c0();
        ++item;
    }
}
}   // namespace f4m_140790860

// @f4 0x1407908a0
namespace f4m_1407908a0 {
void FUN_14249c4f0(void* element);

struct Element176_1407908a0
{
    uint8_t unk00[0xb0];
};

struct ElementOwner_1407908a0
{
    uint64_t unk00;
    Element176_1407908a0* elements;
};

void FUN_1407908a0(ElementOwner_1407908a0* owner, uint32_t index, uint32_t count)
{
    Element176_1407908a0* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_14249c4f0(element);
        ++element;
    }
}
}   // namespace f4m_1407908a0

// @f4 0x1407908f0
namespace f4m_1407908f0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1407908f0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1407908f0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 176);
}
}   // namespace f4m_1407908f0

// @f4 0x140790a00
namespace f4m_140790a00 {
// The object that reports the entry count.  src: reasoned name
struct CountSource {
    virtual void slot0();                     // +0x00
    virtual void slot1();                     // +0x08
    virtual void slot2();                     // +0x10
    virtual void slot3();                     // +0x18
    virtual void GetCount(uint32_t* pCount);  // +0x20
};

// One 0x30-byte entry.  src: reasoned name
struct Entry {
    uint8_t m_auData[0x30];
};

// The entry array: the data block at +0x00.  src: reasoned name
struct EntryArray {
    Entry* m_pData;   // +0x00
};

// Prepares the array for the requested entry count.  src: traced callee
extern "C" void FUN_140790b10(EntryArray* pArray, uint32_t uiCount);
// Builds one entry.  src: traced callee
extern "C" void FUN_14248b130(Entry* pEntry, CountSource* pSource);

// Rebuilds every entry from the source.  src: reasoned name
bool FUN_140790a00(CountSource* pSource, EntryArray* pArray)
{
    uint32_t uiCount;
    pSource->GetCount(&uiCount);

    FUN_140790b10(pArray, uiCount);

    for (uint32_t i = 0; i < uiCount; ++i)
        FUN_14248b130(&pArray->m_pData[i], pSource);

    return true;
}
}   // namespace f4m_140790a00

// @f4 0x140790ad0
namespace f4m_140790ad0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140790ad0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140790ad0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_140790ad0

// @f4 0x140790b10
namespace f4m_140790b10 {
struct PathingLocation_140790b10
{
    char bytes[0x30];
};

void FUN_1424891c0(PathingLocation_140790b10* item);
bool FUN_141b10ff0(void* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

class BSPathingLocationArray
{
public:
    bool FUN_140790b10(uint32_t newSize);
    void ConstructDefaultItems(uint32_t start, uint32_t count);
    void DestructItems(uint32_t start, uint32_t count);

    PathingLocation_140790b10* data;    // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
};

bool BSPathingLocationArray::FUN_140790b10(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0)
    {
        PathingLocation_140790b10* item = data;
        if (item)
        {
            if (size)
            {
                uint64_t n = size;
                do
                {
                    FUN_1424891c0(item);
                    ++item;
                } while (--n);
            }
            size = 0;
        }
    }
    else if (newSize == size)
    {
        ok = true;
    }
    else
    {
        if (newSize > capacity)
        {
            if (capacity == 0)
                ok = FUN_141b10ff0(this, newSize, 0x30);
            else
                ok = FUN_141b11070(this, newSize, size, 0, 0, 0x30);
            if (ok)
                ConstructDefaultItems(size, newSize - size);
        }
        else if (newSize < size)
        {
            DestructItems(newSize, size - newSize);
        }
        else
        {
            ConstructDefaultItems(size, newSize - size);
        }
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_140790b10

// @f4 0x140790c00
namespace f4m_140790c00 {
extern "C" void FUN_14248b260(void* elem, void* dst);

uint8_t FUN_140790c00(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_14248b260(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 48;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_140790c00

// @f4 0x140790d60
namespace f4m_140790d60 {
struct Point3_140790d60
{
    float x;
    float y;
    float z;
};

extern Point3_140790d60 DAT_145c08da0;

struct RequestFlags_140790d60
{
    void Set(uint32_t mask) { bits |= mask; }
    void Reset(uint32_t mask) { bits &= ~mask; }

    uint32_t bits;
};

class PathingRequest_FUN_14077b570
{
public:
    PathingRequest_FUN_14077b570();
    virtual ~PathingRequest_FUN_14077b570();

    uint64_t unk08;     // 08
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint64_t unk40;     // 40
    uint64_t unk48;     // 48
    uint64_t unk50;     // 50
    uint64_t unk58;     // 58
    uint64_t unk60;     // 60
    uint64_t unk68;     // 68
    uint64_t unk70;     // 70
    uint64_t unk78;     // 78
    uint64_t unk80;     // 80
    uint64_t unk88;     // 88
    uint64_t unk90;     // 90
    uint64_t unk98;     // 98
    uint64_t unkA0;     // A0
    uint64_t unkA8;     // A8
    uint64_t unkB0;     // B0
    uint64_t unkB8;     // B8
    float goalRadius;   // C0
    float searchRadius; // C4
    uint64_t unkC8;     // C8
    uint64_t unkD0;     // D0
    RequestFlags_140790d60 flags; // D8
};

// src: RTTI (PathingRequestCover)
class PathingRequestCover : public PathingRequest_FUN_14077b570
{
public:
    PathingRequestCover();
    virtual ~PathingRequestCover();

    uint64_t unkE0;         // E0
    uint64_t unkE8;         // E8
    uint64_t unkF0;         // F0
    uint64_t unkF8;         // F8
    uint64_t unk100;        // 100
    uint64_t unk108;        // 108
    uint64_t unk110;        // 110
    uint64_t unk118;        // 118
    uint64_t unk120;        // 120
    uint64_t unk128;        // 128
    uint64_t unk130;        // 130
    uint64_t unk138;        // 138
    uint64_t unk140;        // 140
    uint32_t unk148;        // 148
    float maxDistance;      // 14C
    float minDistance;      // 150
    float maxAngle;         // 154
    uint32_t maxCandidates; // 158
    uint32_t unk15C;        // 15C
    bool unk160;            // 160
    bool unk161;            // 161
    Point3_140790d60 point164; // 164
    Point3_140790d60 point170; // 170
};

PathingRequestCover::PathingRequestCover()
{
    flags.Reset(2);
    flags.Set(1);
    goalRadius = 24.0f;
    searchRadius = 128.0f;
    minDistance = 64.0f;
    maxDistance = 1024.0f;
    maxAngle = 180.0f;
    maxCandidates = 50;
    unk15C = 1;
    unk160 = false;
    unk161 = false;
    point164.x = DAT_145c08da0.x;
    point164.y = DAT_145c08da0.y;
    point164.z = DAT_145c08da0.z;
    point170.x = DAT_145c08da0.x;
    point170.y = DAT_145c08da0.y;
    point170.z = DAT_145c08da0.z;
}
}   // namespace f4m_140790d60

// @f4 0x140790e80
namespace f4m_140790e80 {
extern int DAT_145a07540;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140790e80()
{
    if (DAT_145a07540 == 0)
    {
        FUN_141b10470(&DAT_145a07540, "PathingRequestCover", 0, 0);
    }
    return DAT_145a07540;
}
}   // namespace f4m_140790e80

// @f4 0x140790ec0
namespace f4m_140790ec0 {
extern int DAT_145a07540;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140790ec0()
{
    if (DAT_145a07540 == 0)
    {
        FUN_141b10470(&DAT_145a07540, "PathingRequestCover", 0, 0);
    }
    return DAT_145a07540;
}
}   // namespace f4m_140790ec0

// @f4 0x140790f00
namespace f4m_140790f00 {
// FUN_140790f00: PathingRequestCover, virtual function slot 2. Copies the base pathing request
// into a_other, then the cover-specific settings.

class PathingRequest
{
public:
    virtual void Unk_00();

    void FUN_1424c22b0(PathingRequest* a_other);

    unsigned char pad008[0x138];
};

class PathingRequestCover : public PathingRequest
{
public:
    void FUN_140790f00(PathingRequestCover* a_other);

    uint32_t value140;
    uint32_t value144;
    uint32_t value148;
    uint32_t value14C;
    uint32_t value150;
    uint32_t value154;
    uint32_t value158;
    uint8_t pad15C;
    uint8_t flag15D;
    uint8_t flag15E;
    uint8_t flag15F;
    uint8_t flag160;
    uint8_t flag161;
    uint8_t pad162[2];
    uint32_t value164;
    uint32_t value168;
    uint32_t value16C;
};

void PathingRequestCover::FUN_140790f00(PathingRequestCover* a_other)
{
    PathingRequest::FUN_1424c22b0(a_other);
    a_other->value140 = value140;
    a_other->value144 = value144;
    a_other->value148 = value148;
    a_other->value150 = value150;
    a_other->value14C = value14C;
    a_other->value154 = value154;
    a_other->value158 = value158;
    a_other->flag15D = flag15D;
    a_other->flag15E = flag15E;
    a_other->flag15F = flag15F;
    a_other->flag160 = flag160;
    a_other->flag161 = flag161;
    a_other->value164 = value164;
    a_other->value168 = value168;
    a_other->value16C = value16C;
}
}   // namespace f4m_140790f00

// @f4 0x140790fe0
namespace f4m_140790fe0 {
uint64_t FUN_142488da0(uint64_t);
uint64_t FUN_14076c070(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1424893d0(uint64_t, uint64_t, uint64_t);
class DispatchInterface140790fe0_72 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cff6b0[];
extern uint64_t DAT_1458cd038;

uint64_t FUN_140790fe0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    FUN_142488da0((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cff6b0);
    const uint64_t value3 = DAT_1458cd038;
    outputValue1 = 0;
    FUN_14076c070(value3, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_1424893d0(arg1 + 0x8, arg2 + 0xd0, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface140790fe0_72*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace f4m_140790fe0
