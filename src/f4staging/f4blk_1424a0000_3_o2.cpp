// src/f4staging/f4blk_1424a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1424a3040
namespace f4m_1424a3040 {
// A reference-counted engine object.  src: reasoned name
struct Reference
{
    virtual ~Reference();
    long m_lRefCount;   // 0x08
};

// The pathing location record being assigned.  src: symbol
// (?FormatPathingLocation@@YAXAEBUPathingLocation@@PEADH@Z gives the type name)
struct PathingLocation
{
    uint8_t m_auGap00[0x20];
    Reference* m_pRef20;   // 0x20
    uint8_t m_auGap28[8];
    Reference* m_pRef30;   // 0x30
};

// Copies the record's common fields and its first reference member.
// src: reasoned name
extern "C" void FUN_1424891f0(PathingLocation* self, const PathingLocation* other);

// src: reasoned name — copy-assigns the pathing location's expired member.
PathingLocation* FUN_1424a3040(PathingLocation* self, const PathingLocation* other)
{
    FUN_1424891f0(self, other);

    Reference* pNew = other->m_pRef30;
    Reference* pOld = self->m_pRef30;
    if (pNew != pOld)
    {
        if (pNew != NULL)
            _InterlockedIncrement(&pNew->m_lRefCount);
        self->m_pRef30 = pNew;
        if (pOld != NULL)
        {
            if (_InterlockedDecrement(&pOld->m_lRefCount) == 0)
                delete pOld;
        }
    }

    return self;
}
}   // namespace f4m_1424a3040

// @f4 0x1424a3180
namespace f4m_1424a3180 {
class BSPathingSolution;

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
//   AutoRegisterCreator<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingSolution>* AutoRegisterCreator_BSPathingSolution_BSTSmartPointerPathingFactoryManager_BSPathingSolution_64_ScalarDeletingDestructor(IBSTCreator<BSPathingSolution>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingSolution>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1424a3180

// @f4 0x1424a31d0
namespace f4m_1424a31d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSPathingSolution;

// src: RTTI (IBSTCreator<BSPathingSolution>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424a31d0(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingSolution>::FUN_1424a31d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424a31d0

// @f4 0x1424a3220
namespace f4m_1424a3220 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSPathingSolution;

// src: RTTI (IBSTCreator<BSPathingSolution>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424a3220(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingSolution>::FUN_1424a3220(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424a3220

// @f4 0x1424a3270
namespace f4m_1424a3270 {
class BSPathingSolution;

// Interface for factory creators producing objects of type T.
template <class T>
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
//   BSTDerivedCreator<BSPathingSolution, BSPathingSolution>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingSolution>* BSTDerivedCreator_BSPathingSolution_ScalarDeletingDestructor(IBSTCreator<BSPathingSolution>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingSolution>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424a3270

// @f4 0x1424a32c0
namespace f4m_1424a32c0 {
class BSPathingSolution;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BSPathingSolution> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingSolution>* IBSTCreator_BSPathingSolution_ScalarDeletingDestructor(IBSTCreator<BSPathingSolution>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingSolution>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424a32c0

// @f4 0x1424a3310
namespace f4m_1424a3310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424fb4f0(void*, int);

void* FUN_1424a3310(void* apArg1, int apArg2)
{
    FUN_1424fb4f0(apArg1, apArg2);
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
}   // namespace f4m_1424a3310

// @f4 0x1424a3410
namespace f4m_1424a3410 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424a3410(bool enable);
};

void NiCamera::FUN_1424a3410(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424a3410

// @f4 0x1424a3440
namespace f4m_1424a3440 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424a3440(bool enable);
};

void NiCamera::FUN_1424a3440(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424a3440

// @f4 0x1424a3470
namespace f4m_1424a3470 {
extern "C" {
void FUN_1424fb4f0(void* elem);
void FUN_141b11be0(void* arr);
}

struct _Elem_1424a3470 {
    uint8_t raw[0x38];
    ~_Elem_1424a3470() { FUN_1424fb4f0(this); }
};

struct _SmallArr_1424a3470 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x70];
    };
    uint32_t size;

    _Elem_1424a3470* Data() {
        return local ? (_Elem_1424a3470*)inlineBuf : (_Elem_1424a3470*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_1424a3470* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_1424a3470();
            ++p;
        }
    }

    void ClearElements_1424a3470(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_1424a3470::ClearElements_1424a3470(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_1424a3470* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_1424a3470

// @f4 0x1424a3500
namespace f4m_1424a3500 {
// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::BSPathingNode  // src: modding community (Buffout 4 PDB)
    void FUN_1424cac60();

    uint8_t bytes[72];
};
class ScrapHeap;

// BSTArray<BSPathingNode, BSScrapArrayAllocator>
struct BSPathingNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathingNodeArrayScrap::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_1424cac60();
        }
        ++item;
    }
}
}   // namespace f4m_1424a3500

// @f4 0x1424a3550
namespace f4m_1424a3550 {
extern "C" void FUN_1424fb4c0(void* self);

struct Cls_1424a3550 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

extern "C" void FUN_1424a3550(Cls_1424a3550* self, uint32_t index, uint32_t count)
{
    uint8_t* base;
    if (self->flags & 0x80000000U) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = static_cast<uint8_t*>(self->data);
    }
    uint8_t* item = base + static_cast<uint64_t>(index) * 0x38;
    if (count != 0) {
        uint64_t n = count;
        do {
            if (item != nullptr) {
                FUN_1424fb4c0(item);
            }
            item += 0x38;
        } while (--n);
    }
}
}   // namespace f4m_1424a3550

// @f4 0x1424a35d0
namespace f4m_1424a35d0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingSolution;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingSolution* FUN_14249c410(void* memory);  // BSPathingSolution's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<BSPathingSolution, BSPathingSolution>'s vtable, shared by the factory classes built on it). Makes a new BSPathingSolution on the
// engine heap for this creator.
BSPathingSolution* Create(BSTDerivedCreator<BSPathingSolution, BSPathingSolution>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    if (memory) {
        return FUN_14249c410(memory);
    }
    return 0;
}
}   // namespace f4m_1424a35d0

// @f4 0x1424a3620
namespace f4m_1424a3620 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_14249c4f0(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_1424a3620(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_14249c4f0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1424a3620

// @f4 0x1424a3690
namespace f4m_1424a3690 {
struct ElementReference;
struct ArrayElement
{
    uint8_t elementData[0x30];
    ElementReference* reference;
};

void FUN_1424fb4f0(ArrayElement* element);

struct ElementArray
{
    uint32_t storageFlags;
    union
    {
        ArrayElement* heapElements;
        ArrayElement inlineElements[1];
    };

    ArrayElement* Data()
    {
        if (storageFlags & 0x80000000)
            return inlineElements;
        return heapElements;
    }

    void FUN_1424a3690(uint32_t firstIndex, uint32_t count);
};

void ElementArray::FUN_1424a3690(uint32_t firstIndex, uint32_t count)
{
    ArrayElement* element = Data() + firstIndex;
    if (count)
    {
        size_t remaining = count;
        do
        {
            FUN_1424fb4f0(element);
            ++element;
        } while (--remaining);
    }
}
}   // namespace f4m_1424a3690

// @f4 0x1424a3700
namespace f4m_1424a3700 {
struct FUN_1424a3700_Struct
{
    uint8_t unk00[0x90];
    uint64_t unk90;
    uint8_t unk98[0x08];
    uint32_t unka0;
};

extern "C" uint64_t FUN_1424a3700(FUN_1424a3700_Struct* self)
{
    if (self->unka0 == 0)
    {
        return 0;
    }

    return self->unk90;
}
}   // namespace f4m_1424a3700

// @f4 0x1424a3720
namespace f4m_1424a3720 {
struct FUN_1424a3720_Entry
{
    uint8_t data[0x48];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_1424a3720_Array
{
    FUN_1424a3720_Entry* FUN_1424a3720();

    FUN_1424a3720_Entry* data;     // 0x00
    uint64_t             capacity; // 0x08
    uint32_t             size;     // 0x10
};

FUN_1424a3720_Entry* FUN_1424a3720_Array::FUN_1424a3720()
{
    return &data[size - 1];
}
}   // namespace f4m_1424a3720

// @f4 0x1424a3740
namespace f4m_1424a3740 {
struct Entry {
    uint8_t data[72];
};

struct Array {
    Entry* entries;
    uint8_t pad8[0x8];
    uint32_t count;

    bool Empty() const { return count == 0; }
    Entry* Last() { return &entries[count - 1]; }
};

struct Container {
    uint8_t pad0[0x90];
    Array array;
};

Entry* FUN_1424a3740(Container* container)
{
    if (container->array.Empty()) {
        return nullptr;
    }
    return container->array.Last();
}
}   // namespace f4m_1424a3740

// @f4 0x1424a3770
namespace f4m_1424a3770 {
// BSTScatterTableEntry<uint, IBSTCreator<BSPathingSolution>*>: one slot of the hash table.
struct UintIBSTCreatorBSPathingSolutionEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSPathingSolutionEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSPathingSolution>*: the counts of a hash table.
struct UintIBSTCreatorBSPathingSolutionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSPathingSolutionEntry* GetNewEntry(UintIBSTCreatorBSPathingSolutionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSPathingSolutionEntry* UintIBSTCreatorBSPathingSolutionEntryKernel::GetNewEntry(UintIBSTCreatorBSPathingSolutionEntry* entries)
{
    UintIBSTCreatorBSPathingSolutionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1424a3770

// @f4 0x1424a3860
namespace f4m_1424a3860 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize48(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x48);
}
}   // namespace f4m_1424a3860

// @f4 0x1424a38b0
namespace f4m_1424a38b0 {
struct Source_1424a38b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* outCount);
};

struct Target_1424a38b0 {
    uint64_t unk00;
    void* items;
};

struct Item_1424a38b0 {
    uint8_t unk00[0x48];
};

void FUN_1424a3e90(Target_1424a38b0* target, uint32_t count);
void FUN_1424cae70(Item_1424a38b0* item, void* source);

bool FUN_1424a38b0(Source_1424a38b0* source, Target_1424a38b0* target)
{
    uint32_t count;
    source->unk20(&count);
    FUN_1424a3e90(target, count);

    for (uint32_t i = 0; i < count; ++i)
    {
        Item_1424a38b0* items = (Item_1424a38b0*)target->items;
        FUN_1424cae70(&items[i], source);
    }

    return true;
}
}   // namespace f4m_1424a38b0

// @f4 0x1424a3920
namespace f4m_1424a3920 {
extern "C" void FUN_1411ec210(void* self, uint32_t count);
extern "C" void FUN_1424cae70(void* element, void* arg);

struct Vtable_1424a3920 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*slot4)(void* self, uint32_t* out);
};

struct Object_1424a3920 {
    Vtable_1424a3920* vtable;
};

struct Container_1424a3920 {
    void* data;
};

extern "C" bool FUN_1424a3920(Object_1424a3920* self, Container_1424a3920* container)
{
    uint32_t count;
    self->vtable->slot4(self, &count);
    FUN_1411ec210(container, count);
    for (uint32_t i = 0; i < count; ++i) {
        uint8_t* base = static_cast<uint8_t*>(container->data);
        FUN_1424cae70(base + static_cast<uint64_t>(i) * 0x48, self);
    }
    return true;
}
}   // namespace f4m_1424a3920

// @f4 0x1424a3990
namespace f4m_1424a3990 {
struct Elem38 {
    uint8_t data[0x38];
};

struct InlineArr38 {
    uint32_t flags00;
    uint32_t unk04;
    union {
        Elem38* ptr08;
        Elem38 inline08[1];
    };
};

struct BaseV20 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v20(uint32_t* out);
};

extern void FUN_1424a3f80(InlineArr38* a2, uint32_t count);
extern void FUN_1424fb840(Elem38* e, BaseV20* self);

bool copy_elems_38(BaseV20* self, InlineArr38* a2) {
    uint32_t count;
    self->v20(&count);
    FUN_1424a3f80(a2, count);
    for (uint32_t i = 0; i < count; ++i) {
        Elem38* base = (a2->flags00 & 0x80000000) ? a2->inline08 : a2->ptr08;
        FUN_1424fb840(&base[i], self);
    }
    return true;
}
}   // namespace f4m_1424a3990

// @f4 0x1424a3a30
namespace f4m_1424a3a30 {
// src: reasoned name

void FUN_1424cae70(void*, void*);

bool FUN_1424a3a30(char* rcx, char* rdx)
{
    FUN_1424cae70(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424a3a30

// @f4 0x1424a3a50
namespace f4m_1424a3a50 {
// src: reasoned name

void FUN_1424fb840(void*, void*);

bool FUN_1424a3a50(char* rcx, char* rdx)
{
    FUN_1424fb840(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424a3a50

// @f4 0x1424a3a70
namespace f4m_1424a3a70 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1424a3a70(Arg* first, Arg* second);
};

void FUN_1424a3d60(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1424a3a70(Arg* first, Arg* second)
{
    FUN_1424a3d60(&member, first, &second);
    return true;
}
}   // namespace f4m_1424a3a70

// @f4 0x1424a3a90
namespace f4m_1424a3a90 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1424a3c10(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1424a3a90(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_1424a3c10(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1424a3a90

// @f4 0x1424a3b40
namespace f4m_1424a3b40 {
extern "C" void FUN_1424cae30(void*);

struct Item_1424a3b40 {
    uint8_t unk00[0x48];
};

struct Arr_1424a3b40 {
    Item_1424a3b40* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void FUN_1424a3b40(Arr_1424a3b40* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        if (arr->data) {
            Item_1424a3b40* it = arr->data;
            if (size) {
                size_t i = size;
                do {
                    FUN_1424cae30(it);
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_1424a3b40* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            FUN_1424cae30(it);
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_1424a3b40));
    arr->base.size -= count;
}
}   // namespace f4m_1424a3b40

// @f4 0x1424a3c10
namespace f4m_1424a3c10 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1424a3770(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1424a3c10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1424a3770(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1424a3c10

// @f4 0x1424a3d60
namespace f4m_1424a3d60 {
void FUN_141b107a0(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool FUN_1424a2870(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void FUN_1424a3a90(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_1424a3d60(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	FUN_141b107a0(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!FUN_1424a2870(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		FUN_1424a3a90(a_map);
	}
}
}   // namespace f4m_1424a3d60

// @f4 0x1424a3e00
namespace f4m_1424a3e00 {
struct BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingData;  // `BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData, BSScrapArrayAllocator>
struct BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingSolution_SmoothHeightsBSPathingRequest_5_SmoothingDataArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 16  /* sizeof(`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 16  /* sizeof(`BSPathingSolution::SmoothHeights(BSPathingRequest*)'::`5'::SmoothingData) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1424a3e00

// @f4 0x1424a3e90
namespace f4m_1424a3e90 {
// A 0x48-byte array element; only its destructor is used here.
struct Element {
    void FUN_1424cae30();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

// BSTArray<Element, BSScrapArrayAllocator>.
struct ElementArray : BSScrapArrayAllocator, BSTArrayBase {
    bool FUN_1424a3e90(uint32_t newSize);
    void FUN_1424a3500(uint32_t index, uint32_t count);
    void FUN_1411eba20(uint32_t index, uint32_t count);
};

// Resizes the array, constructing new elements or destroying the removed ones.
bool ElementArray::FUN_1424a3e90(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        Element* items = static_cast<Element*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].FUN_1424cae30();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = Allocate(newSize, sizeof(Element));
        } else {
            result = Reallocate(newSize, size, 0, 0, sizeof(Element));
        }
        if (result) {
            FUN_1424a3500(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1411eba20(newSize, size - newSize);
    } else {
        FUN_1424a3500(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1424a3e90

// @f4 0x1424a3f80
namespace f4m_1424a3f80 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b112d0(void* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b119a0(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool FUN_141b11a60(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void FUN_141b11be0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_1424a3550(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void FUN_1424a3690(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void FUN_1424fb4f0(void* p);

class SmallAlloc_1424a3f80 {
public:
    void* GetData() {
        return local ? static_cast<void*>(localBuf) : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return FUN_141b119a0(this, count, itemSize, 112u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return FUN_141b11a60(this, minCount, frontCount, shiftCount, backCount, itemSize, 112u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[112];
    };
};


struct Elem_1424a3f80 {
    uint8_t unk00[0x38];
    ~Elem_1424a3f80() { FUN_1424fb4f0(this); }
};

class BSTArraySetSize_1424a3f80 : public SmallAlloc_1424a3f80, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x1424a3f80
bool BSTArraySetSize_1424a3f80::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem_1424a3f80* p = static_cast<Elem_1424a3f80*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_1424a3f80();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_1424a3f80));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_1424a3f80));
        }
        if (ok) {
            FUN_1424a3550(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1424a3690(this, newSize, size - newSize);
    } else {
        FUN_1424a3550(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1424a3f80
