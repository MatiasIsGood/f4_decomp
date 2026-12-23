// src/f4staging/f4blk_1405f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1405fc010
namespace f4m_1405fc010 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405fc010(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405fc010

// @f4 0x1405fc090
namespace f4m_1405fc090 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405fc090(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405fc090

// @f4 0x1405fc120
namespace f4m_1405fc120 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1405fc120(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405fc120

// @f4 0x1405fc170
namespace f4m_1405fc170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405fc170(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405fc170

// @f4 0x1405fc1f0
namespace f4m_1405fc1f0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405fc1f0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405fc1f0

// @f4 0x1405fc210
namespace f4m_1405fc210 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405fc210(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405fc210

// @f4 0x1405fc2e0
namespace f4m_1405fc2e0 {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor_1405fc2e0 {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_1405fc520(RecordArray* array, DestroyFunctor_1405fc2e0* functor);

void FUN_1405fc2e0(RecordArray* array, bool freeMemory)
{
    DestroyFunctor_1405fc2e0 functor;
    FUN_1405fc520(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1405fc2e0

// @f4 0x1405fc4c0
namespace f4m_1405fc4c0 {
// An object handle: the four-byte index-and-age pair the engine compares by value.
struct BSPointerHandle
{
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    bool operator==(const BSPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    unsigned int uiHandle;   // 0x0
};

// The engine's dynamic array: the allocator's block first, the element count at 0x10.
template <class T>
class BSTArray
{
public:
    T* pData;                // 0x00
    unsigned int uiCapacity; // 0x08
    unsigned int uiPad;      // 0x0c
    unsigned int uiSize;     // 0x10
};

// One target a quest can point at, with the reference handle it resolves to.
struct RefData
{
    unsigned char ucUnknown[0x50];   // 0x00
    BSPointerHandle Handle;          // 0x50
};

// The search predicate: the stored handle of an entry against the wanted one.
struct CompareTarget
{
    bool operator()(const RefData* pData, BSPointerHandle aValue) const
    {
        return pData && pData->Handle == aValue;
    }
};

// src: PC_PDB_2019 0x1405fc4c0
unsigned int Find(const BSTArray<RefData*>& arArray, const BSPointerHandle& arValue,
                  unsigned int aiStartIndex, const CompareTarget& arFunctor)
{
    unsigned int uiResult = (unsigned int)-1;
    for (unsigned int i = aiStartIndex; i < arArray.uiSize && uiResult == (unsigned int)-1; ++i)
    {
        if (arFunctor(arArray.pData[i], arValue))
        {
            uiResult = i;
        }
    }
    return uiResult;
}
}   // namespace f4m_1405fc4c0

// @f4 0x1405fc5e0
namespace f4m_1405fc5e0 {
// FUN_1405fc5e0: hands each 32-bit value of a small array to FUN_1405fbd70 with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps up to two
// values in place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class IdVisitor;

uint32_t FUN_1405fbd70(IdVisitor& visitor, const uint32_t& id);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[8];
    };
};

struct SmallIdArray
{
    uint32_t FUN_1405fc5e0(IdVisitor& visitor);

    bool empty() const { return base.size == 0; }
    uint32_t* begin() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()); }
    uint32_t* end() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallIdArray::FUN_1405fc5e0(IdVisitor& visitor)
{
    uint32_t result = 1;
    for (uint32_t id : *this)
    {
        result = FUN_1405fbd70(visitor, id);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405fc5e0

// @f4 0x1405fc680
namespace f4m_1405fc680 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct TESQuestTarget
{
    struct REF_DATA
    {
        uint64_t uiField00;
        uint64_t uiField08;
        uint64_t uiField10;
        uint64_t uiField18;
        uint64_t uiField20;
        uint64_t uiField28;
        uint64_t uiField30;
        uint64_t uiField38;
        uint64_t uiField40;
        uint64_t uiField48;
        uint32_t hReferenceBits;
    };
};

struct TargetHandle
{
    uint32_t iBits;
};

struct TargetFlagsOwner
{
    uint8_t cFlags;
};

struct UpdateTargetRefFunctor
{
    TargetHandle* pHandle;
    TargetFlagsOwner* pOwner;

    BSContainer::ForEachResult operator()(TESQuestTarget::REF_DATA* apData) const;
};

void FUN_1405fb4a0(TESQuestTarget::REF_DATA* apRefData, bool abFlag1, bool abFlag4);

inline BSContainer::ForEachResult UpdateTargetRefFunctor::operator()(TESQuestTarget::REF_DATA* apData) const
{
    if (apData->hReferenceBits == pHandle->iBits)
    {
        FUN_1405fb4a0(
            apData,
            (static_cast<uint32_t>(pOwner->cFlags) & 1u) > 0u,
            (static_cast<uint32_t>(pOwner->cFlags) & 4u) > 0u);
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return !this->size ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return !this->size ? 0 : static_cast<T*>(this->data) + this->size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor);
};

// src: PC_PDB_2019 0x1405fc680
template <>
template <>
BSContainer::ForEachResult BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>::ForEach<UpdateTargetRefFunctor>(const UpdateTargetRefFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (TESQuestTarget::REF_DATA** pIt = begin(), **pEnd = end(); pIt != pEnd; ++pIt)
    {
        eResult = arFunctor(*pIt);
        if (eResult == BSContainer::kStop)
            break;
    }
    return eResult;
}
}   // namespace f4m_1405fc680

// @f4 0x1405fc6f0
namespace f4m_1405fc6f0 {
struct Element_1405fc6f0
{
    char pad[24];
    void FUN_1405fc5e0(void* arg);
};

struct Owner_1405fc6f0
{
    char pad00[0xb8];
    Element_1405fc6f0* elements;    // 0xb8

    uint32_t FUN_1405e2ba0(uint32_t key);
    void FUN_1405fc6f0(void* arg, uint32_t key);
};

void Owner_1405fc6f0::FUN_1405fc6f0(void* arg, uint32_t key)
{
    uint32_t index = FUN_1405e2ba0(key);
    if (index != 0xffffffff)
        elements[index].FUN_1405fc5e0(arg);
}
}   // namespace f4m_1405fc6f0

// @f4 0x1405fc740
namespace f4m_1405fc740 {
// Reads a record's raw data: the locked buffer plus a cursor and the form version.
struct RecordReader {
    uint8_t ReadByte() { return *cursor++; }

    const uint8_t* data;
    uint32_t size;
    uint32_t unk0c;
    const uint8_t* cursor;
    uint16_t version;
};

void FUN_141b47f50(RecordReader* reader);
void FUN_141b47fb0(RecordReader* reader);

struct ColorRecord {
    uint8_t first[4];
    uint8_t second[4];
    uint8_t flags;
};

struct LoadedForm {
    uint8_t unk00[0x2b0];
    uint16_t version;
    uint8_t unk2b2[6];
    uint32_t dataSize;

    bool FUN_1405fc740(ColorRecord* record);
};

bool FUN_1401317f0(LoadedForm* form, const uint8_t* data, uint32_t size);

// Loads the colour record; files before version 0x52 have no first colour.
bool LoadedForm::FUN_1405fc740(ColorRecord* record) {
    RecordReader reader;
    reader.size = dataSize;
    FUN_141b47f50(&reader);
    reader.cursor = reader.data;
    reader.version = version;
    bool loaded = FUN_1401317f0(this, reader.data, reader.size);
    if (loaded) {
        record->second[0] = reader.ReadByte();
        record->second[1] = reader.ReadByte();
        record->second[2] = reader.ReadByte();
        record->second[3] = reader.ReadByte();
        record->flags = *reader.cursor;
        reader.cursor += 4;
        if (reader.version >= 0x52) {
            record->first[0] = reader.ReadByte();
            record->first[1] = reader.ReadByte();
            record->first[2] = reader.ReadByte();
            record->first[3] = reader.ReadByte();
        }
    }
    FUN_141b47fb0(&reader);
    return loaded;
}
}   // namespace f4m_1405fc740

// @f4 0x1405fc850
namespace f4m_1405fc850 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405fc850(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405fc850

// @f4 0x1405fc8d0
namespace f4m_1405fc8d0 {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned int u50;
	char pad54[0x4];
	unsigned __int64 u58;
	unsigned char u60;
};

extern unsigned int DAT_1438cce04;
void FUN_14077ff40();

Object* FUN_1405fc8d0(Object* apThis)
{
	FUN_14077ff40();
	apThis->u50 = DAT_1438cce04;
	apThis->u58 = 0;
	apThis->u60 = 0;
	return apThis;
}
}   // namespace f4m_1405fc8d0

// @f4 0x1405fc900
namespace f4m_1405fc900 {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405fc900();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestTarget_REF_DATAPtrArray::FUN_1405fc900()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405fc900

// @f4 0x1405fc990
namespace f4m_1405fc990 {
uint64_t FUN_140780030(uint64_t);
uint64_t FUN_14000da30(uint64_t, uint32_t);

uint64_t FUN_1405fc990(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (value1 == 0) {
        return FUN_140780030(arg1);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return FUN_140780030(arg1);
    }
    FUN_14000da30(value1, 1);
    return FUN_140780030(arg1);
}
}   // namespace f4m_1405fc990

// @f4 0x1405fc9d0
namespace f4m_1405fc9d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1405fc9d0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1405fc9d0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1405fc9d0

// @f4 0x1405fca90
namespace f4m_1405fca90 {
struct Arg1;
struct Type1_58;

struct Arg1
{
	char pad00[0x58];
	Type1_58* p58;
};

struct Type1_58
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_14000da30(Type1_58*, unsigned int);
void FUN_140780030(Arg1*);
void FUN_141b0f450(void*, void*);

unsigned int FUN_1405fca90(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_58* v0 = apArg1->p58;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	FUN_14000da30(v0, 1);
	}
	}
	FUN_140780030(apArg1);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	}
	return 1;
}
}   // namespace f4m_1405fca90

// @f4 0x1405fcb00
namespace f4m_1405fcb00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14000da30(void*, int);
void* FUN_140780030(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1405fcb00(Object* apArg1, int apArg2)
{
    if (apArg1->m58 != 0)
    {
        void* value = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m0) == 0)
        {
            FUN_14000da30(value, 1);
        }
    }
    FUN_140780030(apArg1);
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
}   // namespace f4m_1405fcb00

// @f4 0x1405fcb90
namespace f4m_1405fcb90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1405fcb90(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1405fcb90

// @f4 0x1405fcbf0
namespace f4m_1405fcbf0 {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTarget_REF_DATAPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget_REF_DATA*));
}
}   // namespace f4m_1405fcbf0

// @f4 0x1405fcc30
namespace f4m_1405fcc30 {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestTarget_REF_DATAPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405fcc30

// @f4 0x1405fcc90
namespace f4m_1405fcc90 {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESQuestTarget_REF_DATAPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESQuestTarget_REF_DATA*));
}
}   // namespace f4m_1405fcc90

// @f4 0x1405fcd10
namespace f4m_1405fcd10 {
void FUN_1405fcd10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405fcd10

// @f4 0x1405fcd70
namespace f4m_1405fcd70 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1405fcd70(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1405fcd70(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1405fcd70

// @f4 0x1405fce10
namespace f4m_1405fce10 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1405fce10(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1405fce10(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1405fce10

// @f4 0x1405fcea0
namespace f4m_1405fcea0 {
void FUN_1405fcea0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405fcea0

// @f4 0x1405fcf00
namespace f4m_1405fcf00 {
struct Object;

struct Member58_Object
{
	char data[0x2b];
};

struct Object
{
	char pad00[0x58];
	Member58_Object k58;
	unsigned char u83;
};

unsigned __int64 FUN_1424891f0(void*);

void FUN_1405fcf00(Object* apThis)
{
	unsigned char v0 = apThis->u83;
	unsigned __int64 r0 = FUN_1424891f0(&apThis->k58);
	unsigned __int64 v1 = r0;
	apThis->u83 = (unsigned char)v0;
}
}   // namespace f4m_1405fcf00

// @f4 0x1405fcf50
namespace f4m_1405fcf50 {
struct Object;

struct Member10_Object
{
	char data[0x2b];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned char u3b;
};

unsigned __int64 FUN_1424891f0(void*);

void FUN_1405fcf50(Object* apThis)
{
	unsigned char v0 = apThis->u3b;
	unsigned __int64 r0 = FUN_1424891f0(&apThis->k10);
	unsigned __int64 v1 = r0;
	apThis->u3b = (unsigned char)v0;
}
}   // namespace f4m_1405fcf50
