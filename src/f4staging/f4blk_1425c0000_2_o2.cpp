// src/f4staging/f4blk_1425c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdint>
#include <vector>
#include <stdint.h>
#include <new>
#include <xutility>

// @f4 0x1425c2000
namespace f4m_1425c2000 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* DAT_143046048[];

Object* FUN_1425c2000(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x38, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_143046048;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace f4m_1425c2000

// @f4 0x1425c2090
namespace f4m_1425c2090 {
namespace std {
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
}

extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct PlatformAllocator {};
struct NonscalarPointerIteratorTag {};

bnet::Platform* FUN_1425ba990(bnet::Platform* first, bnet::Platform* last,
    bnet::Platform* destination, PlatformAllocator& allocator, bnet::Platform*,
    NonscalarPointerIteratorTag);

class PlatformVector : public std::_Container_base0
{
public:
    void FUN_1425c2090(size_t count);

private:
    bnet::Platform* first;
    bnet::Platform* last;
    bnet::Platform* capacityEnd;
};

// src: PC_PDB_2019 0x142598c40
void PlatformVector::FUN_1425c2090(size_t count)
{
    bnet::Platform* storage = static_cast<bnet::Platform*>(DAT_1465a34b8(count * sizeof(bnet::Platform)));
    try {
        PlatformAllocator allocator;
        FUN_1425ba990(first, last, storage, allocator, 0, NonscalarPointerIteratorTag());
    } catch (...) {
        DAT_1465a34c0(storage);
        throw;
    }

    const size_t size = last - first;
    if (first)
        DAT_1465a34c0(first);
    _Orphan_all();
    capacityEnd = storage + count;
    last = storage + size;
    first = storage;
}
}   // namespace f4m_1425c2090

// @f4 0x1425c2130
namespace f4m_1425c2130 {
extern "C" void FUN_1425c2090(void* vec, uint64_t newCap);

struct _VectorBuffer_1425c2130 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void ReserveCapacity_1425c2130(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_1425c2130::ReserveCapacity_1425c2130(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x3fffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3fffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        FUN_1425c2090(this, cap);
    }
}
}   // namespace f4m_1425c2130

// @f4 0x1425c21d0
namespace f4m_1425c21d0 {
struct Callable
{
    virtual Callable* Copy(void* storage) const;
    virtual Callable* Move(void* storage);
    virtual void Invoke();
    virtual const void* TargetType() const;
    virtual void Destroy(bool deallocate);
};

struct Callback
{
    uintptr_t inlineStorage[3];
    Callable* callable;

    bool UsesInlineStorage() const
    {
        return callable == reinterpret_cast<const Callable*>(inlineStorage);
    }

    void Reset()
    {
        if (callable)
        {
            callable->Destroy(!UsesInlineStorage());
            callable = 0;
        }
    }
};

void FUN_1425c21d0(Callback* destination, Callback& source)
{
    if (!source.callable)
    {
        destination->callable = 0;
    }
    else if (source.UsesInlineStorage())
    {
        destination->callable = source.callable->Move(destination->inlineStorage);
        source.Reset();
    }
    else
    {
        destination->callable = source.callable;
        source.callable = 0;
    }
}
}   // namespace f4m_1425c21d0

// @f4 0x1425c2250
namespace f4m_1425c2250 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_1425c2250(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_1425c2250

// @f4 0x1425c22e0
namespace f4m_1425c22e0 {
// src: reasoned name

extern unsigned char DAT_1438b11e0[];

void* FUN_1425c22e0()
{
    return DAT_1438b11e0;
}
}   // namespace f4m_1425c22e0

// @f4 0x1425c22f0
namespace f4m_1425c22f0 {
// src: reasoned name

extern unsigned char DAT_1438b1410[];

void* FUN_1425c22f0()
{
    return DAT_1438b1410;
}
}   // namespace f4m_1425c22f0

// @f4 0x1425c2300
namespace f4m_1425c2300 {
// src: reasoned name

extern unsigned char DAT_1438b1220[];

void* FUN_1425c2300()
{
    return DAT_1438b1220;
}
}   // namespace f4m_1425c2300

// @f4 0x1425c2310
namespace f4m_1425c2310 {
// src: reasoned name

extern unsigned char DAT_1438b10a0[];

void* FUN_1425c2310()
{
    return DAT_1438b10a0;
}
}   // namespace f4m_1425c2310

// @f4 0x1425c2320
namespace f4m_1425c2320 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1425c2320(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1425c2320

// @f4 0x1425c2350
namespace f4m_1425c2350 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425c2350(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425c2350

// @f4 0x1425c23a0
namespace f4m_1425c23a0 {
// FUN_1425c23a0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1425c23a0()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425c23a0

// @f4 0x1425c23e0
namespace f4m_1425c23e0 {
// FUN_1425c23e0: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425c23e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425c23e0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425c23e0 {
    Item_1425c23e0* FUN_1425c23e0(size_t a_count);
};

Item_1425c23e0* Allocator_1425c23e0::FUN_1425c23e0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425c23e0) < a_count ||
               (block = HeapAllocate_1425c23e0(a_count * sizeof(Item_1425c23e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425c23e0*>(block);
}
}   // namespace f4m_1425c23e0

// @f4 0x1425c2450
namespace f4m_1425c2450 {
// FUN_1425c2450: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425c2450 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425c2450(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425c2450 {
    Item_1425c2450* FUN_1425c2450(size_t a_count);
};

Item_1425c2450* Allocator_1425c2450::FUN_1425c2450(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425c2450) < a_count ||
               (block = HeapAllocate_1425c2450(a_count * sizeof(Item_1425c2450))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425c2450*>(block);
}
}   // namespace f4m_1425c2450

// @f4 0x1425c24c0
namespace f4m_1425c24c0 {
// FUN_1425c24c0: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425c24c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425c24c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425c24c0 {
    Item_1425c24c0* FUN_1425c24c0(size_t a_count);
};

Item_1425c24c0* Allocator_1425c24c0::FUN_1425c24c0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425c24c0) < a_count ||
               (block = HeapAllocate_1425c24c0(a_count * sizeof(Item_1425c24c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425c24c0*>(block);
}
}   // namespace f4m_1425c24c0

// @f4 0x1425c2530
namespace f4m_1425c2530 {
// FUN_1425c2530: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425c2530 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425c2530(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425c2530 {
    Item_1425c2530* FUN_1425c2530(size_t a_count);
};

Item_1425c2530* Allocator_1425c2530::FUN_1425c2530(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425c2530) < a_count ||
               (block = HeapAllocate_1425c2530(a_count * sizeof(Item_1425c2530))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425c2530*>(block);
}
}   // namespace f4m_1425c2530

// @f4 0x1425c25a0
namespace f4m_1425c25a0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_1425c25a0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_1425c25a0(Source_1425c25a0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1425c25a0

// @f4 0x1425c25c0
namespace f4m_1425c25c0 {
void* FUN_1425c25c0(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1425c25c0

// @f4 0x1425c25d0
namespace f4m_1425c25d0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1425c25d0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425c25d0

// @f4 0x1425c25e0
namespace f4m_1425c25e0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1425c25e0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425c25e0

// @f4 0x1425c25f0
namespace f4m_1425c25f0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1425c25f0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425c25f0

// @f4 0x1425c2600
namespace f4m_1425c2600 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr1F(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x1f;
}
}   // namespace f4m_1425c2600

// @f4 0x1425c2620
namespace f4m_1425c2620 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr3FF(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x3ff;
}
}   // namespace f4m_1425c2620

// @f4 0x1425c2640
namespace f4m_1425c2640 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr5F(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x5f;
}
}   // namespace f4m_1425c2640

// @f4 0x1425c2660
namespace f4m_1425c2660 {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t FUN_1425c2660() const;
};

// The count from first to third, or 16 when the span is empty.
int64_t Span::FUN_1425c2660() const
{
    return first != second ? third - first : 16;
}
}   // namespace f4m_1425c2660

// @f4 0x1425c2680
namespace f4m_1425c2680 {
struct ObjectWithRange {
  const uint32_t *begin;
  void *unk08;
  const uint32_t *end;
};

int64_t FUN_1425c2680(const ObjectWithRange *object) {
  return object->end - object->begin;
}
}   // namespace f4m_1425c2680

// @f4 0x1425c2690
namespace f4m_1425c2690 {
struct Entry;

struct EntryBuffer
{
    Entry* begin;
    Entry* end;
    Entry* capacityEnd;
    size_t inlineCount;
    uint8_t inlineStorage[sizeof(void*)];

    Entry* FUN_1425c2690();
};

Entry* EntryBuffer::FUN_1425c2690()
{
    Entry* first = begin;
    if (first == end)
        first = reinterpret_cast<Entry*>(inlineStorage);
    return first;
}
}   // namespace f4m_1425c2690

// @f4 0x1425c26a0
namespace f4m_1425c26a0 {
void* FUN_1425c26a0(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1425c26a0

// @f4 0x1425c26b0
namespace f4m_1425c26b0 {
uint64_t FUN_1425c26b0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value2 == value3)) {
        return ((value1 * 0x128) + value2);
    }
    return (((value1 * 0x128) + 0x20) + arg1);
}
}   // namespace f4m_1425c26b0

// @f4 0x1425c26d0
namespace f4m_1425c26d0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_1425c26d0(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1425c26d0

// @f4 0x1425c26e0
namespace f4m_1425c26e0 {
struct Vector_1425c26e0;
extern void (*DAT_142c176f8)(Vector_1425c26e0* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer with an extra field at 0x18.
struct Vector_1425c26e0
{
    void FUN_1425c26e0(); // clear

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
    void* unk18; // 0x18
};

void Vector_1425c26e0::FUN_1425c26e0()
{
    if (first != last)
    {
        DAT_142c176f8(this);
        last = first;
    }
    unk18 = NULL;
}
}   // namespace f4m_1425c26e0

// @f4 0x1425c2720
namespace f4m_1425c2720 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Vector_1425c2720 : public std::_Container_base0 {
    void* first;
    void* last;
};

// Clears the vector: orphans its iterators and sets its end to its start.
void FUN_1425c2720(Vector_1425c2720* vector)
{
    vector->_Orphan_all();
    vector->last = vector->first;
}
}   // namespace f4m_1425c2720

// @f4 0x1425c2790
namespace f4m_1425c2790 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1425c2790(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425c2790

// @f4 0x1425c27d0
namespace f4m_1425c27d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1425c27d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425c27d0

// @f4 0x1425c2810
namespace f4m_1425c2810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1425c2810(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425c2810

// @f4 0x1425c2850
namespace f4m_1425c2850 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1425c2850(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425c2850

// @f4 0x1425c28c0
namespace f4m_1425c28c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1425c28c0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset << 4);
    }

    return dest;
}
}   // namespace f4m_1425c28c0

// @f4 0x1425c28f0
namespace f4m_1425c28f0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_1425c28f0(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1425c28f0

// @f4 0x1425c2900
namespace f4m_1425c2900 {
struct Object_1425c2900
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1425c2900(const Object_1425c2900* object)
{
    return object->value;
}
}   // namespace f4m_1425c2900

// @f4 0x1425c2910
namespace f4m_1425c2910 {
__int64 FUN_1425c2910(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425c2910

// @f4 0x1425c2920
namespace f4m_1425c2920 {
__int64 FUN_1425c2920(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425c2920

// @f4 0x1425c2930
namespace f4m_1425c2930 {
__int64 FUN_1425c2930(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425c2930

// @f4 0x1425c2940
namespace f4m_1425c2940 {
struct Object_1425c2940
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1425c2940(const Object_1425c2940* object)
{
    return object->value;
}
}   // namespace f4m_1425c2940

// @f4 0x1425c2950
namespace f4m_1425c2950 {
__int64 FUN_1425c2950(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425c2950

// @f4 0x1425c2960
namespace f4m_1425c2960 {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockL {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* FUN_1425c2960(OwnedBlockL* self)
{
    return self->unk18;
}
}   // namespace f4m_1425c2960

// @f4 0x1425c2970
namespace f4m_1425c2970 {
// The block whose pointer field at offset 0x18 this accessor reads.
struct OwnedBlockM {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the block.
void* FUN_1425c2970(OwnedBlockM* self)
{
    return self->unk18;
}
}   // namespace f4m_1425c2970

// @f4 0x1425c2980
namespace f4m_1425c2980 {
struct PointerView1425c2980
{
    void *field00;
    void *field08;
    void *field10;
    void *value;
};

void *FUN_1425c2980(const PointerView1425c2980 *object)
{
    return object->value;
}
}   // namespace f4m_1425c2980

// @f4 0x1425c2990
namespace f4m_1425c2990 {
// Returns the constant.
uint64_t FUN_1425c2990()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace f4m_1425c2990

// @f4 0x1425c29a0
namespace f4m_1425c29a0 {
// Returns the constant.
uint64_t FUN_1425c29a0()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace f4m_1425c29a0

// @f4 0x1425c29b0
namespace f4m_1425c29b0 {
// Returns the constant.
uint64_t FUN_1425c29b0()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace f4m_1425c29b0

// @f4 0x1425c29c0
namespace f4m_1425c29c0 {
// Returns the constant.
uint64_t FUN_1425c29c0()
{
    return 0x3fffffffffffffffULL;
}
}   // namespace f4m_1425c29c0

// @f4 0x1425c29d0
namespace f4m_1425c29d0 {
extern "C" void FUN_1425c08f0(void* self, uint64_t count);
extern "C" void FUN_1425c2ae0(void* self, void* value);

struct Cls_1425c29d0 {
    void* begin;
    void* end;
    uint8_t unk10[8];
    uint64_t count;
    uint8_t unk20[0x1c];
    uint32_t inlineData[1];
};

extern "C" void FUN_1425c29d0(Cls_1425c29d0* self, uint32_t* value)
{
    void* end = self->end;
    if (self->begin == end) {
        uint64_t next = self->count + 1;
        if (next > 0x10) {
            FUN_1425c08f0(self, next);
            FUN_1425c2ae0(self, value);
            self->count = (reinterpret_cast<uint8_t*>(self->end) - reinterpret_cast<uint8_t*>(self->begin)) >> 2;
            return;
        }
        uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c + next * 4);
        if (slot != nullptr) {
            *slot = *value;
        }
        self->count += 1;
        return;
    }
    FUN_1425c2ae0(self, value);
    self->count = (reinterpret_cast<uint8_t*>(self->end) - reinterpret_cast<uint8_t*>(self->begin)) >> 2;
}
}   // namespace f4m_1425c29d0

// @f4 0x1425c2a50
namespace f4m_1425c2a50 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector1425c2a50 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void FUN_1425c2a50(const uint32_t& value);
};
// vector::_Reserve(count).
void FUN_1425c2130(UIntVector1425c2a50* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector1425c2a50::FUN_1425c2a50(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            FUN_1425c2130(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            FUN_1425c2130(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_1425c2a50

// @f4 0x1425c2ae0
namespace f4m_1425c2ae0 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector1425c2ae0 {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void FUN_1425c2ae0(const uint32_t& value);
};
// vector::_Reserve(count).
void FUN_1425c2130(UIntVector1425c2ae0* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector1425c2ae0::FUN_1425c2ae0(const uint32_t& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
        {
            FUN_1425c2130(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            FUN_1425c2130(this, 1);
        }
        new (last) uint32_t(value);
        ++last;
    }
}
}   // namespace f4m_1425c2ae0

// @f4 0x1425c2b70
namespace f4m_1425c2b70 {
struct IndexVector
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* capacityEnd;
};

void FUN_1425c2090(IndexVector* vector, size_t capacity);

void FUN_1425c2b70(IndexVector* vector, size_t capacity)
{
    if (static_cast<size_t>(vector->capacityEnd - vector->begin) < capacity) {
        if (capacity > SIZE_MAX / sizeof(*vector->begin))
            std::_Xlength_error("vector<T> too long");
        FUN_1425c2090(vector, capacity);
    }
}
}   // namespace f4m_1425c2b70

// @f4 0x1425c2bb0
namespace f4m_1425c2bb0 {
typedef void (*ReleaseFunction)(void* handle);

// Handle paired with the function that releases it.
struct ManagedHandle
{
    void* handle;
    ReleaseFunction release;  // 0x08

    void FUN_1425c2bb0();
};

// Releases the handle (when a release function is set) and clears it.
void ManagedHandle::FUN_1425c2bb0()
{
    if (release)
        release(handle);
    handle = 0;
}
}   // namespace f4m_1425c2bb0

// @f4 0x1425c2bf0
namespace f4m_1425c2bf0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2bf0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2bf0

// @f4 0x1425c2c30
namespace f4m_1425c2c30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2c30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2c30

// @f4 0x1425c2c70
namespace f4m_1425c2c70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2c70(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2c70

// @f4 0x1425c2cb0
namespace f4m_1425c2cb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2cb0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2cb0

// @f4 0x1425c2cf0
namespace f4m_1425c2cf0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2cf0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2cf0

// @f4 0x1425c2d30
namespace f4m_1425c2d30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2d30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2d30

// @f4 0x1425c2d70
namespace f4m_1425c2d70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2d70(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2d70

// @f4 0x1425c2db0
namespace f4m_1425c2db0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2db0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2db0

// @f4 0x1425c2df0
namespace f4m_1425c2df0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2df0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2df0

// @f4 0x1425c2e30
namespace f4m_1425c2e30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2e30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2e30

// @f4 0x1425c2e70
namespace f4m_1425c2e70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2e70(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2e70

// @f4 0x1425c2eb0
namespace f4m_1425c2eb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2eb0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2eb0

// @f4 0x1425c2ef0
namespace f4m_1425c2ef0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2ef0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2ef0

// @f4 0x1425c2f30
namespace f4m_1425c2f30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2f30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2f30

// @f4 0x1425c2f70
namespace f4m_1425c2f70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2f70(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2f70

// @f4 0x1425c2fb0
namespace f4m_1425c2fb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2fb0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2fb0

// @f4 0x1425c2ff0
namespace f4m_1425c2ff0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425c2ff0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425c2ff0
