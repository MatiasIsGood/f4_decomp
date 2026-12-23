// src/f4staging/f4blk_1406f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <intrin.h>

// @f4 0x1406fd120
namespace f4m_1406fd120 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_143740560[];

uint8_t FUN_1406fd120(const void*, uint32_t index)
{
    return DAT_143740560[index].type;
}
}   // namespace f4m_1406fd120

// @f4 0x1406fd140
namespace f4m_1406fd140 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406fd140(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406fd140

// @f4 0x1406fd150
namespace f4m_1406fd150 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	char pad3c[0x4];
	unsigned int u40;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Arg2
{
	unsigned int u0;
};



void FUN_1406fd150(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->u10;
	apArg1->u4 = apThis->u14;
	apArg1->u8 = apThis->u18;
	apArg1->u10 = apThis->u20;
	apArg1->u18 = apThis->u28;
	apArg1->u20 = apThis->u30;
	apArg1->u24 = apThis->u34;
	apArg1->u28 = apThis->u38;
	unsigned int v0 = apThis->u40;
	apArg2->u0 = v0;
}
}   // namespace f4m_1406fd150

// @f4 0x1406fd190
namespace f4m_1406fd190 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1406fd190(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406fd190

// @f4 0x1406fd1a0
namespace f4m_1406fd1a0 {
struct Self1406fd1a0 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - field accessor at offset 0x20
float FUN_1406fd1a0(Self1406fd1a0* self)
{
    return self->value;
}
}   // namespace f4m_1406fd1a0

// @f4 0x1406fd1b0
namespace f4m_1406fd1b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1406fd1b0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406fd1b0

// @f4 0x1406fd1c0
namespace f4m_1406fd1c0 {
class BGSProcedureSandbox;

bool FUN_1406fd1c0(const BGSProcedureSandbox*)
{
    return true;
}
}   // namespace f4m_1406fd1c0

// @f4 0x1406fd1d0
namespace f4m_1406fd1d0 {
struct Object_1406fd1d0
{
    uint8_t unk00[0x68];
    uint32_t value; // 0x68
};

// Returns the 32-bit field at offset 0x68.
uint32_t FUN_1406fd1d0(const Object_1406fd1d0* object)
{
    return object->value;
}
}   // namespace f4m_1406fd1d0

// @f4 0x1406fd1e0
namespace f4m_1406fd1e0 {
// Returns the 32-bit value stored at offset 4 of the object.
// src: reasoned name from the field read
int FUN_1406fd1e0(int* object)
{
    return object[1];
}
}   // namespace f4m_1406fd1e0

// @f4 0x1406fd1f0
namespace f4m_1406fd1f0 {
int* FUN_1406fd1f0(const int* src, int* dst)
{
    *dst = *src;
    return dst;
}
}   // namespace f4m_1406fd1f0

// @f4 0x1406fd200
namespace f4m_1406fd200 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

unsigned int FUN_1406fd200(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1406fd200

// @f4 0x1406fd210
namespace f4m_1406fd210 {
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

    void FUN_1406fd210(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1406fd210(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_1406fd210

// @f4 0x1406fd250
namespace f4m_1406fd250 {
struct DispatchView1406fd250 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView1406fd250* view, uint32_t index, uint32_t width);

void FUN_1406fd250(void* self, uint32_t index)
{
    DispatchView1406fd250 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1406fd250

// @f4 0x1406fd290
namespace f4m_1406fd290 {
extern "C" float FUN_140d86820();

extern "C" bool FUN_1406fd290()
{
    float val = FUN_140d86820();
    return (val > 0.0f);
}
}   // namespace f4m_1406fd290

// @f4 0x1406fd2e0
namespace f4m_1406fd2e0 {
// src: reasoned name, an item and its heap priority.
struct PriorityHeapEntry {
    uint32_t item;
    float priority;
};

// src: reasoned name, an array-backed binary heap.
struct PriorityHeap : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t SiftDown(uint32_t index);
};

// src: reasoned name, moves an entry down the heap and returns its final index.
uint32_t PriorityHeap::SiftDown(uint32_t index)
{
    if (index >= size / 2) {
        return index;
    }

    PriorityHeapEntry entry;
    memcpy_s(&entry, sizeof(entry), &static_cast<PriorityHeapEntry*>(data)[index], sizeof(entry));

    const uint32_t startIndex = index;
    while (index < size / 2) {
        uint32_t child = 2 * index + 1;
        if (child < size - 1) {
            const uint32_t right = child + 1;
            const PriorityHeapEntry* entries = static_cast<const PriorityHeapEntry*>(data);
            if (!(entries[right].priority >= entries[child].priority)) {
                child = right;
            }
        }

        PriorityHeapEntry* entries = static_cast<PriorityHeapEntry*>(data);
        if (!(entry.priority >= entries[child].priority)) {
            break;
        }

        memcpy_s(&entries[index], sizeof(entry), &entries[child], sizeof(entry));
        index = child;
    }

    if (index != startIndex) {
        memcpy_s(&static_cast<PriorityHeapEntry*>(data)[index], sizeof(entry), &entry, sizeof(entry));
    }

    return index;
}
}   // namespace f4m_1406fd2e0

// @f4 0x1406fd3d0
namespace f4m_1406fd3d0 {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintFloatArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace f4m_1406fd3d0

// @f4 0x1406fd400
namespace f4m_1406fd400 {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SandBoxTargetArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 20  /* sizeof(SandBoxTarget) */);
}
}   // namespace f4m_1406fd400

// @f4 0x1406fd430
namespace f4m_1406fd430 {
// addr: 0x1406fd430
// src: public symbol name, PC_PDB_2019 0x1406fd430

struct Tuple_1406fd430
{
    unsigned int first;
    float second;
};

struct Heap_1406fd430
{
    Tuple_1406fd430* data;
};

unsigned int FUN_1406fd430(Heap_1406fd430* self, unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    Tuple_1406fd430 tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &self->data[aiIndex], sizeof(tempBuffer));
    unsigned int origIndex = aiIndex;
    while (aiIndex > 0)
    {
        unsigned int parent = (aiIndex - 1) >> 1;
        if (tempBuffer.second >= self->data[parent].second)
            break;
        memcpy_s(&self->data[aiIndex], sizeof(tempBuffer), &self->data[parent], sizeof(tempBuffer));
        aiIndex = parent;
    }
    if (aiIndex != origIndex)
        memcpy_s(&self->data[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace f4m_1406fd430

// @f4 0x1406fd560
namespace f4m_1406fd560 {
// A heap of pointers kept in the engine's dynamic array, the top element first.
struct PointerHeap : BSTArrayHeapAllocator, BSTArrayBase {
    bool FUN_1406fd560();
    void FUN_1406fd2e0(uint32_t index);

    void** items() { return static_cast<void**>(data); }

    // Removes count elements at an index without keeping the order: the gap is filled from the end.
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t after = size - index - count;
        uint32_t moved = after < count ? after : count;
        uint32_t source = size - moved;
        MoveItems(data, index, source, moved, sizeof(void*));
        size -= count;
    }

    void RemoveLast() { --size; }
};

// Removes the top element; false when the heap is empty.  With more than one element the last one takes the
// top's place and FUN_1406fd2e0 moves it down to where it belongs.
bool PointerHeap::FUN_1406fd560()
{
    if (size == 0) {
        return false;
    }
    if (size == 1) {
        RemoveFast(0, 1);
        return true;
    }
    void** first = &items()[0];
    void** last = &items()[size - 1];
    void* top = *first;
    *first = *last;
    *last = top;
    RemoveLast();
    FUN_1406fd2e0(0);
    return true;
}
}   // namespace f4m_1406fd560

// @f4 0x1406fd5f0
namespace f4m_1406fd5f0 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void FUN_141b10d00(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { FUN_141b10fd0(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { FUN_141b11250(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        FUN_141b10d00(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        FUN_141b10fc0(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const BSTTuple& aRhs) : first(aRhs.first), second(aRhs.second) {}

    T1 first;
    T2 second;
};

namespace TupleUtils {
    template <class T1, class T2> class SecondObjectGreaterThanOperator;
}

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator> {
protected:
    bool PushImpl(const T& aValue);
    uint32_t MoveUp(uint32_t aiIndex);
};

// src: PC_PDB_2019 0x1406fd5f0
template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PushImpl(const T& aValue)
{
    uint32_t index = this->Add(aValue);
    bool added = index != 0xFFFFFFFF;
    if (added) {
        MoveUp(index);
    }
    return added;
}

template bool BSTBinaryHeap<BSTTuple<uint32_t, float>, TupleUtils::SecondObjectGreaterThanOperator<uint32_t, float>, BSTArrayHeapAllocator>::PushImpl(const BSTTuple<uint32_t, float>&);
}   // namespace f4m_1406fd5f0

// @f4 0x1406fd6e0
namespace f4m_1406fd6e0 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_143740560[];

const char* FUN_1406fd6e0(const void*, uint32_t index)
{
    return DAT_143740560[index].name;
}
}   // namespace f4m_1406fd6e0

// @f4 0x1406fd700
namespace f4m_1406fd700 {
struct IndexedObjectRecord { void* object; void* metadata; void* context; };
extern IndexedObjectRecord DAT_143740568[];
// src: reasoned name; reads the object pointer from a fixed table of three-pointer records.
void* GetIndexedObjectRecord(void* context, unsigned int index)
{
    return DAT_143740568[index].object;
}
}   // namespace f4m_1406fd700

// @f4 0x1406fd720
namespace f4m_1406fd720 {
// FUN_1406fd720: calls virtual function 1 of the object in entry a_index of the table DAT_143740568.
// src: reasoned (name unknown)
class Inner_1406fd720 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406fd720 {
    Inner_1406fd720* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406fd720 DAT_143740568[];

struct Object_1406fd720 {
    uint64_t unk00;  // 00

    void FUN_1406fd720(uint32_t a_index);
};

void Object_1406fd720::FUN_1406fd720(uint32_t a_index)
{
    DAT_143740568[a_index].object->Unk01();
}
}   // namespace f4m_1406fd720

// @f4 0x1406fd740
namespace f4m_1406fd740 {
extern "C" uint64_t DAT_145a057e0;

uint64_t FUN_1406fd740()
{
    return DAT_145a057e0;
}
}   // namespace f4m_1406fd740

// @f4 0x1406fd750
namespace f4m_1406fd750 {
extern "C" uint64_t DAT_145a057e0;

uint64_t FUN_1406fd750()
{
    return DAT_145a057e0;
}
}   // namespace f4m_1406fd750

// @f4 0x1406fd760
namespace f4m_1406fd760 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_145a057e0;

const char* FUN_1406fd760()
{
    return &DAT_145a057e0;
}
}   // namespace f4m_1406fd760

// @f4 0x1406fd770
namespace f4m_1406fd770 {
// Reasoned: whether the first flag (0x10) is set and the second (0x11) clear.
struct FUN_1406fd770_Object
{
    bool FUN_1406fd770() const;

    uint8_t unk00[0x10];
    bool    first;  // 0x10
    bool    second; // 0x11
};

bool FUN_1406fd770_Object::FUN_1406fd770() const
{
    if (first && !second)
        return true;
    return false;
}
}   // namespace f4m_1406fd770

// @f4 0x1406fd790
namespace f4m_1406fd790 {
// Stand-in for the object whose field at 0x10 is read.
struct UnkObject_1406fd790 {
    uint64_t unk00;
    uint64_t unk08;
    int32_t unk10;
};

int32_t FUN_1406fd790(UnkObject_1406fd790* self) {
    return self->unk10;
}
}   // namespace f4m_1406fd790

// @f4 0x1406fd7a0
namespace f4m_1406fd7a0 {
// Reads the word at offset 0x10 of the object.
// src: reasoned name from the field offset it reads
int FUN_1406fd7a0(int* object)
{
    return object[4];
}
}   // namespace f4m_1406fd7a0

// @f4 0x1406fd7b0
namespace f4m_1406fd7b0 {
// Returns the float at offset 0x30 of the object, the twelfth float slot.
float FUN_1406fd7b0(float* fields)
{
    return fields[12];
}
}   // namespace f4m_1406fd7b0

// @f4 0x1406fd7c0
namespace f4m_1406fd7c0 {
struct Self1406fd7c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t b28;
    uint8_t b29;
    uint8_t b2a;
    uint8_t value;
};

uint32_t FUN_1406fd7c0(const Self1406fd7c0* self)
{
    return self->value & 3;
}
}   // namespace f4m_1406fd7c0

// @f4 0x1406fd7d0
namespace f4m_1406fd7d0 {
class BSFixedString;
extern BSFixedString DAT_1459da1c0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSandboxParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes> {
public:
    virtual const BSFixedString& FUN_1406fd7d0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::FUN_1406fd7d0() const
{
    return DAT_1459da1c0;
}
}   // namespace f4m_1406fd7d0

// @f4 0x1406fd7e0
namespace f4m_1406fd7e0 {
class BSFixedString;
extern BSFixedString DAT_1459da1c8;

class BGSProcedureSandboxExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406fd7e0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>::FUN_1406fd7e0() const
{
    return DAT_1459da1c8;
}
}   // namespace f4m_1406fd7e0

// @f4 0x1406fd7f0
namespace f4m_1406fd7f0 {
// Returns the address of the static data object bound at this address.
extern "C" const char DAT_1459da1c0;

const char* FUN_1406fd7f0()
{
    return &DAT_1459da1c0;
}
}   // namespace f4m_1406fd7f0

// @f4 0x1406fd800
namespace f4m_1406fd800 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xEA.
uint8_t FUN_1406fd800(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0xEA);
}
}   // namespace f4m_1406fd800

// @f4 0x1406fd810
namespace f4m_1406fd810 {
void FUN_1406fd810(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_1406fd810

// @f4 0x1406fd870
namespace f4m_1406fd870 {
void FUN_1406fd870(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 20);
    array->elements.size -= count;
}
}   // namespace f4m_1406fd870

// @f4 0x1406fda10
namespace f4m_1406fda10 {
struct SandBoxTarget;  // SandBoxTarget
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_1406fce60(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool SandBoxTargetArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 20  /* sizeof(SandBoxTarget) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 20  /* sizeof(SandBoxTarget) */);
        }
        if (result) {
            FUN_1406fce60(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_1406fce60(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1406fda10

// @f4 0x1406fdab0
namespace f4m_1406fdab0 {
// addr: 0x1406fdab0
// src: public symbol name, PC_PDB_2019 0x1406fdab0

struct SandboxRefObject_1406fdab0 {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

class SandboxFurnitureInfo_1406fdab0 {
public:
    char pad[8];
    SandboxRefObject_1406fdab0* ref;
    char pad2[0x50 - 0x10];

    ~SandboxFurnitureInfo_1406fdab0() {
        SandboxRefObject_1406fdab0* r = ref;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->DeleteThis(1);
    }
};

class SandboxFurnitureInfoArray_1406fdab0 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void FUN_1406fcea0(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t index, uint32_t count);
void FUN_1406fcff0(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t index, uint32_t count);

bool FUN_1406fdab0(SandboxFurnitureInfoArray_1406fdab0* arr, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (arr->data) {
            SandboxFurnitureInfo_1406fdab0* items = (SandboxFurnitureInfo_1406fdab0*)arr->data;
            uint32_t n = arr->size;
            for (uint32_t i = 0; i < n; ++i)
                items[i].~SandboxFurnitureInfo_1406fdab0();
            arr->size = 0;
        }
    } else if (aiNewSize == arr->size) {
        ok = true;
    } else {
        if (aiNewSize > arr->capacity) {
            if (arr->capacity == 0)
                ok = FUN_141b10ff0(arr, aiNewSize, sizeof(SandboxFurnitureInfo_1406fdab0));
            else
                ok = FUN_141b11070(arr, aiNewSize, arr->size, 0, 0, sizeof(SandboxFurnitureInfo_1406fdab0));
            if (ok)
                FUN_1406fcea0(arr, arr->size, aiNewSize - arr->size);
        } else if (aiNewSize < arr->size) {
            FUN_1406fcff0(arr, aiNewSize, arr->size - aiNewSize);
        } else {
            FUN_1406fcea0(arr, arr->size, aiNewSize - arr->size);
        }
    }
    if (ok)
        arr->size = aiNewSize;
    return ok;
}
}   // namespace f4m_1406fdab0

// @f4 0x1406fdc50
namespace f4m_1406fdc50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406fdc50(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406fdc50

// @f4 0x1406fdca0
namespace f4m_1406fdca0 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406fdca0(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406fdca0

// @f4 0x1406fdcf0
namespace f4m_1406fdcf0 {
// src: RTTI .?AVBGSProcedureSay@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSay {
public:
    virtual uint32_t FUN_1406fdcf0();  // vtable slot 17
    virtual bool FUN_1406feb30();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureSay::FUN_1406fdcf0()
{
    return 5;
}
}   // namespace f4m_1406fdcf0
