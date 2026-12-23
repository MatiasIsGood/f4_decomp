// src/f4staging/f4blk_1424f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1424f0010
namespace f4m_1424f0010 {
struct TaggedObject_1424f0010 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(void* arg) = 0;
};

struct HandleTable_1424f0010 {
    uint8_t unk00[0x10];                    
    uint32_t flags;                         
    uint64_t handles;                       
};

struct ElementSource_1424f0010 {
    uint8_t unk00[0x08];                    
    uint64_t* elements;                     
    uint8_t unk10[0x08];                    
    uint32_t count;                         
};

bool FUN_1424f0010(HandleTable_1424f0010* context,
                   uint32_t (*callback)(uint64_t*, uint64_t*),
                   void** arg3,
                   ElementSource_1424f0010* array)
{
    for (uint32_t i = 0; i < array->count; ++i) {
        uint64_t* elements = array->elements;
        uint32_t index = callback(&elements[i], elements);
        uint64_t* table;
        if ((context->flags & 0x80000000u) != 0)
            table = &context->handles;
        else
            table = reinterpret_cast<uint64_t*>(context->handles);
        uint64_t bits = table[index] & ~uint64_t(1);
        TaggedObject_1424f0010* object = reinterpret_cast<TaggedObject_1424f0010*>(bits);
        object->unk20(*arg3);
    }
    return true;
}
}   // namespace f4m_1424f0010

// @f4 0x1424f00a0
namespace f4m_1424f00a0 {
// One element reachable through the indexed table.  src: reasoned name
struct Element;

struct ElementVtbl {
    void* pad000[0xf];                  // +0x00 .. +0x77
    void (*apply)(Element* self, void* context);   // +0x78
};

struct Element {
    ElementVtbl* vtable;
};

// Indexed table with small-buffer inline storage.  src: reasoned name
struct IndexTable {
    void* pad000[2];
    uint32_t flags10;       // +0x10, high bit selects the inline storage
    char pad014[4];
    void** inline18;        // +0x18
};

// List of objects passed to the callback.  src: reasoned name
struct CallbackList {
    char pad000[8];
    void* data;             // +8
    char pad010[8];
    uint32_t count;         // +0x18
    uint32_t pad01c;
};

// Selects the index for one element.  src: reasoned name
uint32_t (*FUN_1424f00a0_callback)(void* element);

// Applies the element for every list entry.  src: reasoned name
bool FUN_1424f00a0(IndexTable* self, uint32_t (*callback)(void*), void* context,
                   CallbackList* list)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        char* base = (char*)list->data;
        uint32_t index = callback(base + (size_t)i * 8);

        void** table;
        if (self->flags10 & 0x80000000)
            table = (void**)&self->inline18;
        else
            table = (void**)self->inline18;

        Element* element = (Element*)((uintptr_t)table[index] & ~(uintptr_t)1);
        element->vtable->apply(element, context);
    }
    return true;
}
}   // namespace f4m_1424f00a0

// @f4 0x1424f0130
namespace f4m_1424f0130 {
struct EntryVtbl_1424f0130 {
    void* unk00;                                       
    uint64_t (*getKey)(void* self);                    
    void* unk10;                                       
    void* unk18;                                       
    void* unk20;                                       
    void* unk28;                                       
    void* unk30;                                       
    void* unk38;                                       
    void* unk40;                                       
    void* unk48;                                       
    void* unk50;                                       
    void* unk58;                                       
    void* unk60;                                       
    void* unk68;                                       
    void* unk70;                                       
    void* unk78;                                       
    void (*unk80)(void* self, void* handler);           
};

struct Object_1424f0130 {
    EntryVtbl_1424f0130* vtbl;                         
};

struct HandlerVtbl_1424f0130 {
    void* unk00;                                       
    void* unk08;                                       
    void* unk10;                                       
    void* (*process)(void* self, uint64_t key);         
};

struct Handler_1424f0130 {
    HandlerVtbl_1424f0130* vtbl;                       
};

struct State_1424f0130 {
    uint64_t unk00;                                    
    uint64_t unk08;                                    
    uint32_t flags;                                    
    uint32_t unk14;                                    
    uint64_t* table;                                   
};

struct Object2_1424f0130 {
    uint64_t unk00;                                    
    uint64_t* data;                                    
    uint64_t unk10;                                    
    uint32_t count;                                    
};

bool FUN_1424f0130(State_1424f0130* state, uint32_t (*callback)(uint64_t* element, uint64_t* base),
                   Handler_1424f0130** handler, Object2_1424f0130* array)
{
    for (uint32_t i = 0; i < array->count; ++i) {
        uint64_t* data = array->data;
        uint32_t index = callback(&data[i], data);
        uint64_t* table = (state->flags & 0x80000000) ? (uint64_t*)&state->table : state->table;
        Object_1424f0130* entry = (Object_1424f0130*)(table[index] & ~(uint64_t)1);
        Handler_1424f0130* h = *handler;
        if (h->vtbl->process(h, entry->vtbl->getKey(entry)) != 0)
            entry->vtbl->unk80(entry, handler);
    }
    return true;
}
}   // namespace f4m_1424f0130

// @f4 0x1424f0200
namespace f4m_1424f0200 {
// src: PC_PDB_2019 0x1424f0200

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// A resizable array of unsigned ints holding its allocator state and its elements on the heap.
template <class T>
class BSScrapArray {
public:
    uint32_t size() const { return uiSize; }
    const T* begin() const { return pData; }

    uint64_t qwAllocator;   // 0x00
    T*       pData;         // 0x08
    uint64_t uiCapacity;    // 0x10
    uint32_t uiSize;        // 0x18
};

// A small array that keeps up to N elements inline and moves to the heap when it grows.
template <class T, uint32_t N>
class BSTSmallArray {
public:
    T* data() { return (uiSizeAndFlags & kInlineFlag) ? local : pData; }
    T& operator[](uint32_t index) { return data()[index]; }

    enum { kInlineFlag = 0x80000000 };

    uint32_t uiSizeAndFlags;   // 0x00
    uint32_t uiCapacity;       // 0x04
    union {
        T* pData;              // 0x08
        T  local[N];
    };
};

class MovementControllerAI {
public:
    class ActiveArbiterSmartPtr {
    public:
        void* pArbiter;
    };

    // Calls arMappingFunctor on every index in arMappingArray, hands the resulting arbiter to arModifyFunctor and
    // stops as soon as a functor asks it to.
    template <class MappingFunctor, class ModifyFunctor, class T>
    bool ForEachArbiterMapping(MappingFunctor& arMappingFunctor, ModifyFunctor& arModifyFunctor,
                               BSScrapArray<T> const& arMappingArray)
    {
        BSContainer::ForEachResult result = BSContainer::ForEachResult::kContinue;
        for (uint32_t i = 0; i < arMappingArray.size(); i++) {
            if (result != BSContainer::ForEachResult::kContinue)
                break;
            result = arModifyFunctor(spArbitersA[arMappingFunctor(arMappingArray.begin()[i])]);
        }
        return result == BSContainer::ForEachResult::kContinue;
    }

    uint64_t qwRefCount;      // 0x00
    uint64_t qwInterface;     // 0x08
    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;   // 0x10
};

template bool MovementControllerAI::ForEachArbiterMapping<
    unsigned int (unsigned int),
    BSContainer::ForEachResult (MovementControllerAI::ActiveArbiterSmartPtr&),
    unsigned int>(unsigned int (&)(unsigned int),
                  BSContainer::ForEachResult (&)(MovementControllerAI::ActiveArbiterSmartPtr&),
                  BSScrapArray<unsigned int> const&);
}   // namespace f4m_1424f0200

// @f4 0x1424f0290
namespace f4m_1424f0290 {
// An object with 64-bit flags at +0x0.
struct Flags_1424f0290
{
	unsigned __int64 m_flags;  // 00

	int FUN_1424f0290();
};

// Sets bit 0 and returns 1.
int Flags_1424f0290::FUN_1424f0290()
{
	m_flags |= 1;
	return 1;
}
}   // namespace f4m_1424f0290

// @f4 0x1424f02a0
namespace f4m_1424f02a0 {
// An object with 64-bit flags at +0x0.
struct Flags_1424f02a0
{
	unsigned __int64 m_flags;  // 00

	int FUN_1424f02a0();
};

// Sets bit 0 and returns 1.
int Flags_1424f02a0::FUN_1424f02a0()
{
	m_flags |= 1;
	return 1;
}
}   // namespace f4m_1424f02a0

// @f4 0x1424f02b0
namespace f4m_1424f02b0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<char*,uint>>: a BSTArray<BSTTuple<char*,uint>, BSScrapArrayAllocator>.
class BSTTupleCharUintScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCharUintScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCharUintScrapArray* BSTTupleCharUintScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<char*,uint>) */);
    return this;
}
}   // namespace f4m_1424f02b0

// @f4 0x1424f0320
namespace f4m_1424f0320 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>>: a BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>.
class BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapArray* BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace f4m_1424f0320

// @f4 0x1424f0390
namespace f4m_1424f0390 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<char*,uint>, BSScrapArrayAllocator>
class BSTTupleCharUintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCharUintScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCharUintScrapBSTArray* BSTTupleCharUintScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<char*,uint>) */);
    return this;
}
}   // namespace f4m_1424f0390

// @f4 0x1424f0400
namespace f4m_1424f0400 {
extern "C" {
    void FUN_141b10d00(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* FUN_1424f0400(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0xb8);
    return self;
}
}   // namespace f4m_1424f0400

// @f4 0x1424f0430
namespace f4m_1424f0430 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
class BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace f4m_1424f0430

// @f4 0x1424f04a0
namespace f4m_1424f04a0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c4b9d0[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries_1424f04a0(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c4b9d0, fields};
    FUN_141b10d50(entries, callback, count, 0x8);
    return fields;
}
}   // namespace f4m_1424f04a0

// @f4 0x1424f0500
namespace f4m_1424f0500 {
void FUN_141b10d00(void*);

void* FUN_1424f0500(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1424f0500

// @f4 0x1424f0530
namespace f4m_1424f0530 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c52e70[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries_1424f0530(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c52e70, fields};
    FUN_141b10d50(entries, callback, count, 0x8);
    return fields;
}
}   // namespace f4m_1424f0530

// @f4 0x1424f0590
namespace f4m_1424f0590 {
void FUN_141b10d00(void*);

void* FUN_1424f0590(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_1424f0590

// @f4 0x1424f05e0
namespace f4m_1424f05e0 {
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

void* FUN_1424f05e0(void* apArg1)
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
}   // namespace f4m_1424f05e0

// @f4 0x1424f0620
namespace f4m_1424f0620 {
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

void* FUN_1424f0620(void* apArg1)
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
}   // namespace f4m_1424f0620

// @f4 0x1424f06f0
namespace f4m_1424f06f0 {
extern "C" {
    void FUN_141b10d00(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* FUN_1424f06f0(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0xb8);
    return self;
}
}   // namespace f4m_1424f06f0

// @f4 0x1424f0720
namespace f4m_1424f0720 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c4b9d0[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries_1424f0720(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c4b9d0, fields};
    FUN_141b10d50(entries, callback, count, 0x8);
    return fields;
}
}   // namespace f4m_1424f0720

// @f4 0x1424f0780
namespace f4m_1424f0780 {
void FUN_141b10d00(void*);

void* FUN_1424f0780(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1424f0780

// @f4 0x1424f07b0
namespace f4m_1424f07b0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c52e70[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries_1424f07b0(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c52e70, fields};
    FUN_141b10d50(entries, callback, count, 0x8);
    return fields;
}
}   // namespace f4m_1424f07b0

// @f4 0x1424f0810
namespace f4m_1424f0810 {
void FUN_141b10d00(void*);

void* FUN_1424f0810(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_1424f0810

// @f4 0x1424f08e0
namespace f4m_1424f08e0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1424f08e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1424f08e0

// @f4 0x1424f0b20
namespace f4m_1424f0b20 {
// src: PC_PDB_2019 0x1424f0b20
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arOther) : NiPoint3(arOther) {}
    float w;
};

extern const NiPoint3 DAT_145c08da0;

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    void* m_pScrap;
};

class BSTObjectArenaMovingSphere : public BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaMovingSphere();
    void* m_pField08;
    void* m_pField10;
    void* m_pField18;
    void* m_pField20;
    void* m_pField28;
    void* m_pField30;
    unsigned int m_uiField38;
};

inline BSTObjectArenaMovingSphere::BSTObjectArenaMovingSphere()
{
    m_pField18 = 0;
    m_pField20 = 0;
    m_pField08 = 0;
    m_pField10 = &m_pField08;
    m_pField28 = 0;
    m_pField30 = 0;
    m_uiField38 = 0;
}

typedef BSTObjectArenaMovingSphere BSTObjectArenaObstaclePolygon;

class MovementVector
{
public:
    MovementVector() : EulerAngles(DAT_145c08da0), fSpeed(0.0f) {}
    NiPoint3A EulerAngles;
    float fSpeed;
};

class MovementHandlerUpdateDataSmallDelta
{
public:
    MovementHandlerUpdateDataSmallDelta(float afTimeDelta);

    BSTObjectArenaMovingSphere MovingSphereObstacles;   // 0x00
    BSTObjectArenaObstaclePolygon PolygonObstacles;     // 0x40
    MovementVector Translation;                         // 0x80
    NiPoint3 Angle;                                     // 0xa0
    bool bValidGoalData;                                // 0xac
    float fPredictedGoalPathingDistance;                // 0xb0
    float fPredictedGoalSpeedAtGoal;                    // 0xb4
    bool bPredictedGoalSoftGoalRadius;                  // 0xb8
    bool bValidActionData;                              // 0xb9
    float fDistanceUntilAction;                         // 0xbc
    float fRequestedSpeedAtAction;                      // 0xc0
    float fTimeDelta;                                   // 0xc4
    float fMaxAcceleration;                             // 0xc8
    float fMaxDeceleration;                             // 0xcc
    NiPoint3 MaxRotationSpeed;                          // 0xd0
    float fAngleAcceleration;                           // 0xdc
};

MovementHandlerUpdateDataSmallDelta::MovementHandlerUpdateDataSmallDelta(float afTimeDelta)
    : Angle(DAT_145c08da0)
{
    fTimeDelta = afTimeDelta;
    bValidGoalData = false;
    fPredictedGoalPathingDistance = 0.0f;
    fPredictedGoalSpeedAtGoal = 0.0f;
    bPredictedGoalSoftGoalRadius = false;
    bValidActionData = false;
    fDistanceUntilAction = 0.0f;
    fRequestedSpeedAtAction = 0.0f;
    fMaxAcceleration = 0.0f;
    fMaxDeceleration = 0.0f;
    MaxRotationSpeed.x = 0.0f;
    MaxRotationSpeed.y = 0.0f;
    MaxRotationSpeed.z = 0.0f;
    fAngleAcceleration = 0.0f;
}
}   // namespace f4m_1424f0b20

// @f4 0x1424f0cc0
namespace f4m_1424f0cc0 {
struct Object;

struct Object
{
    float m0; // +0x0
    int m4; // +0x4
    float m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xdf];
    float mf0; // +0xf0
    float mf4; // +0xf4
    float mf8; // +0xf8
    uint8_t padfc[0x4];
    float m100; // +0x100
    float m104; // +0x104
    float m108; // +0x108
    uint8_t pad10c[0x4];
    int m110; // +0x110
    uint8_t pad114[0xc];
    float m120; // +0x120
    uint8_t pad124[0xc];
    float m130; // +0x130
    float m134; // +0x134
    float m138; // +0x138
    float m13c; // +0x13c
    float m140; // +0x140
    float m144; // +0x144
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_1424f0b20(void*);

Object* FUN_1424f0cc0(Object* apArg1, float apArg2)
{
    apArg1->m4 = 0;
    (&apArg1->m0)[0] = apArg2;
    apArg1->m8 = apArg2;
    FUN_1424f0b20(&apArg1->m10);
    apArg1->mf0 = DAT_145c08da0;
    apArg1->mf4 = DAT_145c08da4;
    apArg1->mf8 = DAT_145c08da8;
    apArg1->m100 = DAT_145c08da0;
    apArg1->m104 = DAT_145c08da4;
    (&apArg1->m108)[0] = DAT_145c08da8;
    apArg1->m120 = apArg2;
    apArg1->m110 = 0;
    apArg1->m130 = DAT_145c08da0;
    apArg1->m134 = DAT_145c08da4;
    apArg1->m138 = DAT_145c08da8;
    apArg1->m13c = DAT_145c08da0;
    apArg1->m140 = DAT_145c08da4;
    apArg1->m144 = DAT_145c08da8;
    return apArg1;
}
}   // namespace f4m_1424f0cc0

// @f4 0x1424f0dd0
namespace f4m_1424f0dd0 {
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

    void FUN_1424f0dd0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424f0dd0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424f0dd0

// @f4 0x1424f0e10
namespace f4m_1424f0e10 {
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

    void FUN_1424f0e10();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424f0e10()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424f0e10

// @f4 0x1424f0e40
namespace f4m_1424f0e40 {
class BSFixedString
{
public:
	~BSFixedString();

	const char* data;
};

struct NamedEntry {
	BSFixedString name;
	uint64_t value;
};

// Inline storage for eleven entries, or a heap block when bit 31 of the capacity is clear.
class SmallEntryAllocator
{
public:
	void FUN_141b11be0();

	uint32_t IsLocal() const { return capacity >> 31; }
	NamedEntry* GetData() { return IsLocal() ? reinterpret_cast<NamedEntry*>(storage.local) : storage.heap; }

	uint32_t capacity;
	uint32_t pad04;
	union {
		NamedEntry* heap;
		char local[0xb0];
	} storage;
};

void FUN_141b10fc0(BSTArrayBase* base);

struct NamedEntryArray : SmallEntryAllocator, BSTArrayBase {
	void FUN_1424f0e40();
};

// Releases every entry's name, frees the block and empties the array.
void NamedEntryArray::FUN_1424f0e40()
{
	if (GetData()) {
		uint32_t count = size;
		NamedEntry* item = GetData();
		for (uint32_t i = 0; i < count; ++i) {
			item->~NamedEntry();
			++item;
		}
		FUN_141b11be0();
		size = 0;
	}
	FUN_141b10fc0(this);
}
}   // namespace f4m_1424f0e40

// @f4 0x1424f0ec0
namespace f4m_1424f0ec0 {
// A refcounted object: vtable at +0, refcount at +8.
struct RefObject {
    virtual void Release(int flags);
    long refCount;
};

// The owning structure: an 8-byte lock, then the heap allocator block, then the element count.
struct BSTRefArray {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void FUN_141b114b0(BSTRefArray* array);
extern void* FUN_141b10fc0(void* sizeField);

void* FUN_1424f0ec0(BSTRefArray* self)
{
    RefObject** data = static_cast<RefObject**>(self->allocator.data);
    if (data) {
        unsigned int count = self->base.size;
        if (count != 0) {
            RefObject** it = data;
            size_t n = count;
            do {
                RefObject* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    object->Release(1);
                }
                ++it;
            } while (--n != 0);
        }
        FUN_141b114b0(self);
        self->base.size = 0;
    }
    return FUN_141b10fc0(&self->base.size);
}
}   // namespace f4m_1424f0ec0

// @f4 0x1424f0f30
namespace f4m_1424f0f30 {
// src: PC_PDB_2019 0x1424f0f30
// BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> >::~BSTArray()
// (BSPathfinding/MovementControllerAI.cpp): releases the agents, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// A movement agent (reduced: reference count at +8, deleted through its virtual destructor).
class MovementAgent1424f0f30
{
public:
    virtual ~MovementAgent1424f0f30();

    volatile long uiRefCount;   // 08
};

class MovementControllerAI
{
public:
    // src: PC_PDB_2019 (MovementControllerAI::ActiveAgentSmartPtr: an agent pointer whose low bit is a flag)
    class ActiveAgentSmartPtr
    {
    public:
        ~ActiveAgentSmartPtr()
        {
            uiBits &= ~(uintptr_t)1;
            MovementAgent1424f0f30* agent = (MovementAgent1424f0f30*)uiBits;
            if (agent && _InterlockedDecrement(&agent->uiRefCount) == 0)
                delete agent;
        }

        uintptr_t uiBits;
    };
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> >;
}   // namespace f4m_1424f0f30

// @f4 0x1424f0fc0
namespace f4m_1424f0fc0 {
struct RefCounted
{
    virtual void Destroy(uint32_t flags);
    long references;
};

struct TaggedReference
{
    uintptr_t value;

    void Release()
    {
        if (value &= ~uintptr_t(1))
        {
            RefCounted* object = reinterpret_cast<RefCounted*>(value);
            if (_InterlockedDecrement(&object->references) == 0)
            {
                object->Destroy(1);
            }
        }
    }
};

struct SmallReferenceArray
{
    uint32_t capacityAndStorage;
    union
    {
        TaggedReference* allocated;
        TaggedReference local[2];
    } entries;
    uint32_t count;

    TaggedReference* Data()
    {
        const uint32_t inlineStorage = capacityAndStorage >> 31;
        return inlineStorage ? entries.local : entries.allocated;
    }

    void FUN_1424f0fc0();
};

void FUN_141b11be0(SmallReferenceArray* array);
void FUN_141b10fc0(uint32_t* count);

void SmallReferenceArray::FUN_1424f0fc0()
{
    if (Data())
    {
        const uint32_t entryCount = count;
        TaggedReference* entry = Data();
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                entry->Release();
                ++entry;
            }
            while (--remaining);
        }
        FUN_141b11be0(this);
        count = 0;
    }
    return FUN_141b10fc0(&count);
}
}   // namespace f4m_1424f0fc0
