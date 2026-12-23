// src/f4staging/f4blk_1405c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1405ce000
namespace f4m_1405ce000 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405cc760(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405ce000(void* object, uint32_t flags)
{
    FUN_1405cc760(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405ce000

// @f4 0x1405ce060
namespace f4m_1405ce060 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405cc8d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405ce060(void* object, uint32_t flags)
{
    FUN_1405cc8d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405ce060

// @f4 0x1405ce0c0
namespace f4m_1405ce0c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405aea20(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405ce0c0(void* object, uint32_t flags)
{
    FUN_1405aea20(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405ce0c0

// @f4 0x1405ce120
namespace f4m_1405ce120 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405ce120(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1405ce120

// @f4 0x1405ce180
namespace f4m_1405ce180 {
// src: RTTI (class key)
class BGSHeadPart;

class ScrapHeap;

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BGSHeadPart*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BGSHeadPartPtrArrayScrap::Add(BGSHeadPart*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSHeadPart*));
    new (&static_cast<BGSHeadPart**>(data)[index]) BGSHeadPart*(static_cast<BGSHeadPart*&&>(item));
    return index;
}
}   // namespace f4m_1405ce180

// @f4 0x1405ce1e0
namespace f4m_1405ce1e0 {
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
uint32_t FUN_1405ce1e0(ScrapPointerArray* array, void* const& value)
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
}   // namespace f4m_1405ce1e0

// @f4 0x1405ce240
namespace f4m_1405ce240 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405ce240(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1405ce240

// @f4 0x1405ce2a0
namespace f4m_1405ce2a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405ce2a0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1405ce2a0

// @f4 0x1405ce300
namespace f4m_1405ce300 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1405ce300(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1405ce300

// @f4 0x1405ce370
namespace f4m_1405ce370 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_1405ce370(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1405ce370

// @f4 0x1405ce410
namespace f4m_1405ce410 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// A form index (empty is 0xFFFF), allocated on the engine heap.
struct E410Index {
    uint16_t value;   // 00

    E410Index() : value(0xFFFF) {}

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.FUN_141b0f2e0(block, false);
    }
};

// A list of form indices.
struct E410List {
    E410Index* indices;   // 00
    uint32_t count;       // 08
};

class E410Form;

bool FUN_1402f6790(E410List* list, E410Form* form);      // whether the form is listed
uint16_t FUN_140568ff0(E410Form* form, uint32_t unk);     // the form's index

// src: reasoned name (adds a form to an index list; the real name is not known yet).
// Unless already listed: makes a list one longer, copies the indices over, appends the form's index and frees the old
// list.
void FUN_1405ce410(E410List* list, E410Form* form)
{
    if (!form || FUN_1402f6790(list, form)) {
        return;
    }
    E410Index* indices = new E410Index[list->count + 1];
    for (uint32_t i = 0; i < list->count; ++i) {
        indices[i] = list->indices[i];
    }
    E410Index* added = &indices[list->count];
    added->value = FUN_140568ff0(form, 2);
    delete[] list->indices;
    ++list->count;
    list->indices = indices;
}
}   // namespace f4m_1405ce410

// @f4 0x1405ce540
namespace f4m_1405ce540 {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuOpenCloseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuOpenCloseEvent*));
}
}   // namespace f4m_1405ce540

// @f4 0x1405ce580
namespace f4m_1405ce580 {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSHeadPartPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSHeadPart*));
}
}   // namespace f4m_1405ce580

// @f4 0x1405ce5c0
namespace f4m_1405ce5c0 {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSRelationshipPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSRelationship*));
}
}   // namespace f4m_1405ce5c0

// @f4 0x1405ce600
namespace f4m_1405ce600 {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESBoundObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESBoundObject*));
}
}   // namespace f4m_1405ce600

// @f4 0x1405ce640
namespace f4m_1405ce640 {
struct TESNPC;  // TESNPC
class ScrapHeap;

// BSTArray<TESNPC*, BSScrapArrayAllocator>
struct TESNPCPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESNPCPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESNPC*));
}
}   // namespace f4m_1405ce640

// @f4 0x1405ce680
namespace f4m_1405ce680 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_1405ce680(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1405ce680

// @f4 0x1405ce6d0
namespace f4m_1405ce6d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405ce6d0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce6d0

// @f4 0x1405ce720
namespace f4m_1405ce720 {
extern uint8_t  DAT_1438cc980; // src: reasoned
extern uint32_t DAT_1438cce00; // src: reasoned

void  FUN_141b0f450( void* heap, uint32_t* state );                                    // src: reasoned
void* FUN_141b0efd0( void* heap, size_t size, uint32_t alignment, uint32_t zeroFlag ); // src: reasoned

void* FUN_1405ce720( void*, uint32_t count ) // src: reasoned
{
    if ( DAT_1438cce00 != 2 )
    {
        FUN_141b0f450( &DAT_1438cc980, &DAT_1438cce00 );
    }
    return FUN_141b0efd0( &DAT_1438cc980, static_cast<size_t>( count ) * 48, 0, 0 );
}
}   // namespace f4m_1405ce720

// @f4 0x1405ce770
namespace f4m_1405ce770 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405ce770(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce770

// @f4 0x1405ce7c0
namespace f4m_1405ce7c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405ce7c0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce7c0

// @f4 0x1405ce810
namespace f4m_1405ce810 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405ce810(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce810

// @f4 0x1405ce860
namespace f4m_1405ce860 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405ce860(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce860

// @f4 0x1405ce9b0
namespace f4m_1405ce9b0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void FUN_1405c7a40(void* context, ArgList* args, void* value, bool flag);

void FUN_1405ce9b0(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    FUN_1405c7a40(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace f4m_1405ce9b0

// @f4 0x1405cea10
namespace f4m_1405cea10 {
class TESBoundObject;

namespace BGSMod
{
	namespace Property
	{
		struct Mod
		{
			unsigned __int64 Data;
			unsigned int uiTarget : 11;
			unsigned int eOp : 2;
			unsigned int eType : 3;
			short sStep;
		};

		class BridgeI
		{
		public:
			virtual ~BridgeI();
			virtual void ApplyMods(void* apData, const Mod* aModA, const TESBoundObject* apObj, unsigned int auiCount) const = 0;
		};

		template <class T> class Bridge : public BridgeI
		{
		public:
			struct TargetInfo
			{
				void (*pApply)(T* apData, const Mod* apMod, const TESBoundObject* apObj, bool abApply);
				char pad08[0x30 - 0x8];
			};

			virtual void ApplyMods(void* apData, const Mod* aModA, const TESBoundObject* apObj, unsigned int auiCount) const;
		};
	}
}

class TESNPC
{
public:
	class InstanceData
	{
	public:
		virtual void V00();
		virtual void V01();
		virtual void V02();
		virtual void V03();
		virtual void V04();
		virtual void V05();
		virtual void V06();
		virtual void V07();
		virtual void V08();
		virtual void V09();
		virtual void V10();
		virtual void V11();
		virtual void V12();
		virtual void V13();
		virtual void V14();
		virtual void V15();
		virtual void V16();
		virtual void V17();
		virtual void PostApplyMods(const TESBoundObject* apObj);
	};
};

extern BGSMod::Property::Bridge<TESNPC::InstanceData>::TargetInfo DAT_143715700[6]; // TESNPC::InstanceData's mod targets

// src: PC_PDB_2019 0x1405cea10 (Shared/TESForms/Character/TESNPC.cpp)
template <> void BGSMod::Property::Bridge<TESNPC::InstanceData>::ApplyMods(void* apData, const Mod* aModA,
	const TESBoundObject* apObj, unsigned int auiCount) const
{
	TESNPC::InstanceData* pData = static_cast<TESNPC::InstanceData*>(apData);
	const Mod* pMod = aModA;
	for (unsigned int i = 0; i < auiCount; ++i, ++pMod)
	{
		const unsigned int uiTarget = pMod->uiTarget;
		if (uiTarget < 6 && DAT_143715700[uiTarget].pApply)
			DAT_143715700[uiTarget].pApply(pData, pMod, apObj, true);
	}
	if (pData)
		pData->PostApplyMods(apObj);
}
}   // namespace f4m_1405cea10

// @f4 0x1405ceab0
namespace f4m_1405ceab0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30_1405ceab0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1405ceab0

// @f4 0x1405cebf0
namespace f4m_1405cebf0 {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSRelationshipPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405cebf0

// @f4 0x1405cec20
namespace f4m_1405cec20 {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESBoundObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405cec20

// @f4 0x1405cecb0
namespace f4m_1405cecb0 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct Page_1405cecb0 {
    uint64_t items[6];
    Page_1405cecb0* next;
};

struct ChunkQueue_1405cecb0 {
    uint64_t unk00;
    Page_1405cecb0* head;
    Page_1405cecb0** tailNext;
    Page_1405cecb0* tail;
    Page_1405cecb0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1405cecb0* cur, Page_1405cecb0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued 64-bit entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1405cecb0::Clear(bool freePages) {
    while (count != 0) {
        Page_1405cecb0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[6]) {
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
            Page_1405cecb0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1405cecb0

// @f4 0x1405cedf0
namespace f4m_1405cedf0 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// src: PC_PDB_2019 (class name)
class NiAVObject;

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// src: PC_PDB_2019 0x1405cedf0
template <>
void BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6>::ClearFront(bool freePages)
{
    front->~value_type();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<value_type*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_1405cedf0

// @f4 0x1405cee70
namespace f4m_1405cee70 {
extern void FUN_1405c47d0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1405cee70(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_1405c47d0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1405cee70

// @f4 0x1405cef50
namespace f4m_1405cef50 {
void FUN_1405cef50(uint32_t *argument1,uint64_t argument2,uint32_t *argument3,uint32_t *argument4)



{

  if (argument1 != (uint32_t *)0x0) {

    *argument1 = *argument3;

    argument1[1] = *argument4;

    argument1[2] = argument4[1];

    argument1[3] = argument4[2];

    argument1[4] = argument4[3];

    argument1[5] = argument4[4];

    argument1[6] = argument4[5];

    argument1[7] = argument4[6];

    argument1[8] = argument4[7];

    argument1[9] = argument4[8];

    *(uint64_t *)(argument1 + 10) = argument2;

  }

  return;

}
}   // namespace f4m_1405cef50

// @f4 0x1405cefa0
namespace f4m_1405cefa0 {
struct FUN_1405cefa0_Target
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c[0x04];
    uint64_t unk10;
};

extern "C" void FUN_1405cefa0(FUN_1405cefa0_Target* self, uint64_t val_rdx, uint32_t* val_r8, uint32_t* val_r9)
{
    if (self != nullptr)
    {
        uint64_t r8_val = *(uint64_t*)val_r8;
        self->unk00 = r8_val;
        uint32_t r9_val = *val_r9;
        self->unk08 = r9_val;
        self->unk10 = val_rdx;
    }
}
}   // namespace f4m_1405cefa0

// @f4 0x1405cefc0
namespace f4m_1405cefc0 {
void FUN_1405cefc0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_1405cefc0

// @f4 0x1405cefe0
namespace f4m_1405cefe0 {
void FUN_1405cefe0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_1405cefe0
