// src/f4staging/f4blk_141bb0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141bb40d0
namespace f4m_141bb40d0 {
struct Object;
struct Arg1;
class Type2_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

class Type2_0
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
	virtual void V11(unsigned __int64);
};



unsigned int FUN_141bb40d0(Object* apThis, Arg1* apArg1)
{
	apThis->p0->V11(apArg1->u0);
	return 1;
}
}   // namespace f4m_141bb40d0

// @f4 0x141bb4100
namespace f4m_141bb4100 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_141bba1a0(unsigned __int64);

unsigned int FUN_141bb4100(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_141bba1a0(apThis->u0);
	apArg1->u0 = r0;
	return 1;
}
}   // namespace f4m_141bb4100

// @f4 0x141bb4140
namespace f4m_141bb4140 {
class FUN_141bb4140_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Apply(void* value); // 0xe8
};

// Reasoned: functor; applies the value to the target if any; continues.
struct FUN_141bb4140_Functor
{
    int32_t FUN_141bb4140(FUN_141bb4140_Target** target);
    void* value; // 0x00
};

int32_t FUN_141bb4140_Functor::FUN_141bb4140(FUN_141bb4140_Target** target)
{
    if (*target)
        (*target)->Apply(value);
    return 1;
}
}   // namespace f4m_141bb4140

// @f4 0x141bb4300
namespace f4m_141bb4300 {
class NiStream;

struct NiBound { void SaveBinary(NiStream& kStream); char data[0x10]; };
struct NiTransform { void SaveBinary(NiStream& kStream); char data[0x40]; };

struct BoundTransform
{
    NiBound kBound;
    NiTransform kTransform;
};

struct SaveFunctor_141bb4300
{
    NiStream* pStream;
};

struct BoundTransformArray_141bb4300
{
    BoundTransform* pData;
    uint32_t uiCapacity;
    uint32_t pad;
    uint32_t uiSize;
    int ForEach(const SaveFunctor_141bb4300& functor);
};

// src: PC_PDB_2019 0x141bb4300
int BoundTransformArray_141bb4300::ForEach(const SaveFunctor_141bb4300& functor)
{
    BoundTransform* last = 0;
    BoundTransform* it = 0;
    if (uiSize)
    {
        it = pData;
        last = it + uiSize;
    }
    BoundTransform* cur = it;
    for (; cur != last; ++cur)
    {
        cur->kBound.SaveBinary(*functor.pStream);
        cur->kTransform.SaveBinary(*functor.pStream);
    }
    return 1;
}
}   // namespace f4m_141bb4300

// @f4 0x141bb4370
namespace f4m_141bb4370 {
struct Element
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3f];
};

struct Array
{
    uint8_t unknown000[0x10];
    Element* begin;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void FUN_141bb2570(Element* element, void* source);
void FUN_141b900c0(uint8_t* field, void* source);

void FUN_141bb4370(Array* array, void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
    {
        FUN_141bb2570(element, source);
        FUN_141b900c0(&element->unknown010, source);
    }
}
}   // namespace f4m_141bb4370

// @f4 0x141bb43e0
namespace f4m_141bb43e0 {
class Visitor_141bb43e0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Visit(void* item);
};

struct ItemList_141bb43e0
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

int FUN_141bb43e0(ItemList_141bb43e0* list, Visitor_141bb43e0** visitor)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
        (*visitor)->Visit(*it);
    return 1;
}
}   // namespace f4m_141bb43e0

// @f4 0x141bb4440
namespace f4m_141bb4440 {
struct LinkedPart
{
	void FUN_141b90070(void* a_context);
};

struct LinkedEntry
{
	void FUN_141bb2520(void* a_context);

	uint8_t    unk00[0x10];
	LinkedPart part;  // 10
	uint8_t    unk11[0x3F];
};

struct LinkedEntryArray
{
	LinkedEntry* begin() const { return size == 0 ? 0 : data; }
	LinkedEntry* end() const { return size == 0 ? 0 : data + size; }

	LinkedEntry* data;      // 00
	uint32_t     capacity;  // 08
	uint32_t     pad0C;     // 0C
	uint32_t     size;      // 10
};

uint32_t FUN_141bb4440(LinkedEntryArray& a_entries, void* const& a_context)
{
	for (LinkedEntry* it = a_entries.begin(), *end = a_entries.end(); it != end; ++it) {
		it->FUN_141bb2520(a_context);
		it->part.FUN_141b90070(a_context);
	}
	return 1;
}
}   // namespace f4m_141bb4440

// @f4 0x141bb44b0
namespace f4m_141bb44b0 {
struct Element
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3f];
};

struct Array
{
    uint8_t unknown000[0x10];
    Element* begin;
    uint8_t unknown018[0x8];
    uint32_t count;
};

void FUN_141bb2520(Element* element, void* source);
void FUN_141b90070(uint8_t* field, void* source);

void FUN_141bb44b0(Array* array, void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
    {
        FUN_141bb2520(element, source);
        FUN_141b90070(&element->unknown010, source);
    }
}
}   // namespace f4m_141bb44b0

// @f4 0x141bb4520
namespace f4m_141bb4520 {
// Calls virtual slot 29 with the captured argument on every non-null object in the array; returns 1. Real name
// unknown.

class Element141bb4520
{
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Apply(void* argument);   // slot 29
};

struct ElementArray141bb4520 : BSTArrayHeapAllocator, BSTArrayBase
{
    Element141bb4520** begin() { Element141bb4520** p = 0; if (size) p = (Element141bb4520**)data; return p; }
    Element141bb4520** end() { Element141bb4520** p = 0; if (size) p = (Element141bb4520**)data + size; return p; }
};

int FUN_141bb4520(ElementArray141bb4520& elements, void* const& argument)
{
    for (Element141bb4520** it = elements.begin(), **last = elements.end(); it != last; ++it) {
        if (*it)
            (*it)->Apply(argument);
    }
    return 1;
}
}   // namespace f4m_141bb4520

// @f4 0x141bb4590
namespace f4m_141bb4590 {
class Source;

extern "C" void* FUN_141bba1a0(Source* source);

class ObjectArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t FUN_141bb4590(ObjectArray* object, Source* const& source)
{
    void** current = object->count == 0 ? 0 : object->items;
    void** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
        *current = FUN_141bba1a0(source);
    return 1;
}
}   // namespace f4m_141bb4590

// @f4 0x141bb4650
namespace f4m_141bb4650 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_141bb3f90(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_141bb4650(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_141bb3f90(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141bb4650

// @f4 0x141bb4730
namespace f4m_141bb4730 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_141bb4190(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_141bb4730(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_141bb4190(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_141bb4730(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141bb4730

// @f4 0x141bb4800
namespace f4m_141bb4800 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141bb4800(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141bb4800

// @f4 0x141bb4820
namespace f4m_141bb4820 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141bb4820: construct the array allocator and base, then return it.
void* FUN_141bb4820(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141bb4820

// @f4 0x141bb4840
namespace f4m_141bb4840 {
// The array object built here: the engine's heap allocator block, followed by
// the element count.  The element type is 0x50 bytes and never appears in this
// function.
class CountedArray : public BSTArrayHeapAllocator {
public:
    uint32_t count;  // 0x10: element count
};

void FUN_141b114f0(BSTArrayHeapAllocator* heap);
void FUN_141b10d00(uint32_t* count);
void FUN_141bb4ff0(CountedArray* array, uint32_t capacity, uint32_t count);

// Initialises the allocator block, then the element count, then grows the
// array to hold max(capacity, count) elements and default-constructs count.
CountedArray* FUN_141bb4840(CountedArray* array, uint32_t capacity, uint32_t count) {
    FUN_141b114f0(array);
    FUN_141b10d00(&array->count);
    FUN_141bb4ff0(array, capacity, count);
    return array;
}
}   // namespace f4m_141bb4840

// @f4 0x141bb4890
namespace f4m_141bb4890 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141bb4890: construct the array allocator and base, then return it.
void* FUN_141bb4890(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141bb4890

// @f4 0x141bb4920
namespace f4m_141bb4920 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Member20_Object k20;
};

extern void* DAT_142e16438[];
void FUN_141b94ee0();
void FUN_141b114f0(void*);
void FUN_141b10d00(void*);
void FUN_141bb4ff0(void*, unsigned int, unsigned int);

Object* FUN_141bb4920(Object* apThis, unsigned int auiArg1)
{
	FUN_141b94ee0();
	apThis->pVtable = DAT_142e16438;
	FUN_141b114f0(&apThis->k10);
	FUN_141b10d00(&apThis->k20);
	FUN_141bb4ff0(&apThis->k10, (unsigned int)auiArg1, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace f4m_141bb4920

// @f4 0x141bb4a00
namespace f4m_141bb4a00 {
struct NiAVObject;  // NiAVObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiAVObject*, BSTArrayHeapAllocator>
struct NiAVObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141bb4a00();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiAVObjectPtrArray::FUN_141bb4a00()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141bb4a00

// @f4 0x141bb4a40
namespace f4m_141bb4a40 {
struct NiTransform;  // NiTransform
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiTransform*, BSTArrayHeapAllocator>
struct NiTransformPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141bb4a40();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiTransformPtrArray::FUN_141bb4a40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141bb4a40

// @f4 0x141bb4a80
namespace f4m_141bb4a80 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_141bb4a80(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_141bb4a80

// @f4 0x141bb4b00
namespace f4m_141bb4b00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141bb4b00(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141bb4b00

// @f4 0x141bb4b80
namespace f4m_141bb4b80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141bb4b80(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_141bb4b80

// @f4 0x141bb4bd0
namespace f4m_141bb4bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141bb4bd0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141bb4bd0

// @f4 0x141bb4c10
namespace f4m_141bb4c10 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141bb4c10(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141bb4c10

// @f4 0x141bb4c50
namespace f4m_141bb4c50 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bb4c50(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bb4c50

// @f4 0x141bb4d30
namespace f4m_141bb4d30 {
extern volatile long DAT_145c08e70;   // live NiRefObject count
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class BSTArrayHeapAllocator_FUN_141b11790
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11790() throw();
    void FUN_141b11720() throw();

    void* data;
    uint32_t capacity;
    uint32_t pad;
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_141bb4d30 : public BSTArrayHeapAllocator_FUN_141b11790, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_141bb4d30() throw()
    {
        if (data)
        {
            FUN_141b11720();
            size = 0;
        }
    }
};

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;   // 0x08
};

namespace BSSkin
{
// src: RTTI (class name, virtual slot 0: deleting destructor)
class BoneData : public NiRefObject
{
public:

    void* FUN_141bb4d30(uint32_t flags);

    BSTArray_141bb4d30<void*> items;    // 0x10
};
}

void* BSSkin::BoneData::FUN_141bb4d30(uint32_t flags)
{
    this->BoneData::~BoneData();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141bb4d30

// @f4 0x141bb4dd0
namespace f4m_141bb4dd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bb2f80(void*, int);

void* FUN_141bb4dd0(void* apArg1, int apArg2)
{
    FUN_141bb2f80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bb4dd0

// @f4 0x141bb4e50
namespace f4m_141bb4e50 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfObjectPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void FUN_141bb4e50(BSTArrayOfObjectPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_141bb4e50

// @f4 0x141bb4e80
namespace f4m_141bb4e80 {
struct NiTransform;  // NiTransform

// BSTArray<NiTransform*, BSTArrayHeapAllocator>
struct NiTransformPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiTransformPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141bb4e80

// @f4 0x141bb4eb0
namespace f4m_141bb4eb0 {
void FUN_141b11720(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_141bb4eb0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_141b11720(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_141bb4eb0

// @f4 0x141bb4f00
namespace f4m_141bb4f00 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 DAT_145c08da0;

struct NiBound {
    NiPoint3 center;
    float radius;
    NiBound() : center(DAT_145c08da0), radius(0.0f) {}
};

struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
    NiTransform() : scale(1.0f) {}
};

namespace BSSkin {
struct BoundTransform {
    NiBound bound;
    NiTransform transform;
};
}

template <int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        unsigned capacity;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x141bb4f00
template <>
void BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    BSSkin::BoundTransform* next = static_cast<BSSkin::BoundTransform*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSSkin::BoundTransform;
}
}   // namespace f4m_141bb4f00

// @f4 0x141bb4f60
namespace f4m_141bb4f60 {
// Does nothing (an empty override or callback).
void FUN_141bb4f60()
{
}
}   // namespace f4m_141bb4f60

// @f4 0x141bb4f70
namespace f4m_141bb4f70 {
// Does nothing (an empty override or callback).
void FUN_141bb4f70()
{
}
}   // namespace f4m_141bb4f70

// @f4 0x141bb4f80
namespace f4m_141bb4f80 {
// Does nothing (an empty override or callback).
void FUN_141bb4f80()
{
}
}   // namespace f4m_141bb4f80

// @f4 0x141bb4f90
namespace f4m_141bb4f90 {
extern char DAT_145c0a110;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141bb4f90() const;
};

const void* BGSProcedureRangeExecState::FUN_141bb4f90() const
{
    return &DAT_145c0a110;
}
}   // namespace f4m_141bb4f90

// @f4 0x141bb4fa0
namespace f4m_141bb4fa0 {
extern char DAT_145c0a120;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141bb4fa0() const;
};

const void* BGSProcedureRangeExecState::FUN_141bb4fa0() const
{
    return &DAT_145c0a120;
}
}   // namespace f4m_141bb4fa0

// @f4 0x141bb4fb0
namespace f4m_141bb4fb0 {
uint64_t FUN_141b10d50(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c6b140[];

uint64_t FUN_141bb4fb0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c6b140);
    const uint64_t callResult1 = FUN_141b10d50((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(arg2), 0x50);
    return callResult1;
}
}   // namespace f4m_141bb4fb0

// @f4 0x141bb4ff0
namespace f4m_141bb4ff0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 DAT_145c08da0;

__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];
};

__declspec(align(16)) struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(1.0f) {}
};

// One 0x50-byte element: an anchor point and a transform.
__declspec(align(16)) struct AnchoredTransform
{
    NiPoint3 point;
    uint32_t unk0C;
    NiTransform transform;

    AnchoredTransform() : point(DAT_145c08da0), unk0C(0) {}
};

template <int Alignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator
    {
    public:
        void* data;
        uint32_t capacity;
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

struct AnchoredTransformArray
{
    BSTAlignedHeapArrayAllocator<16>::Allocator allocator;
    BSTArrayBase base;

    // Default-constructs count elements starting at index.
    void ConstructItems(uint32_t index, uint32_t count)
    {
        AnchoredTransform* item = static_cast<AnchoredTransform*>(allocator.data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (item) AnchoredTransform();
            ++item;
        }
    }

    // Grows or shrinks the block to hold count elements.
    bool SetAllocSize(uint32_t count)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&allocator);
        return FUN_141b10d50(&base, functor, count, sizeof(AnchoredTransform));
    }

    bool FUN_141bb4ff0(uint32_t capacity, uint32_t count);
};

// Empties the array, reserves room for max(capacity, count) elements and default-constructs count of them.
bool AnchoredTransformArray::FUN_141bb4ff0(uint32_t capacity, uint32_t count)
{
    base.size = 0;
    bool result = SetAllocSize(capacity > count ? capacity : count);
    if (result && count != 0) {
        ConstructItems(0, count);
        base.size = count;
    }
    return result;
}
}   // namespace f4m_141bb4ff0
