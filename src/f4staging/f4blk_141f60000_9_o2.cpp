// src/f4staging/f4blk_141f60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f69850
namespace f4m_141f69850 {
// src: modding community (hkbEvent: the event id first)
struct hkbEvent {
    int32_t id;
};

// src: modding community (hkbEventProperty: an event id and its payload, 16 bytes)
struct hkbEventProperty {
    int32_t id;
    int32_t unk04;
    void* payload;
};

// src: reasoned layout. The behavior context field the handlers flag.
struct hkbContext {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint8_t flags;  // 40
};

// src: reasoned layout. The limb list the modifier cycles through.
struct LimbList {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int32_t count;  // 38
};

extern uint8_t DAT_142dc26c1;  // the flag a handled event sets in the context

// src: RTTI (.?AVBSLimbCycleModifier@@); fields from this function
class BSLimbCycleModifier {
public:
    virtual ~BSLimbCycleModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    LimbList* limbs;                    // 58
    hkbEventProperty previousEvent;     // 60
    hkbEventProperty nextEvent;         // 70
    hkbEventProperty resetEvent;        // 80
    void* unk90;
    void* unk98;
    int16_t currentLimb;                // A0
};

// src: modding community (hkbNode::handleEvent, slot 9) and RTTI. With more than one limb, the previous, next and
// reset events step the current limb back, forward (both wrapping round) or to the first one.
void handleEvent(BSLimbCycleModifier* modifier, hkbContext& context, const hkbEvent& event)
{
    if (modifier->limbs && modifier->limbs->count > 1) {
        int32_t id = event.id;
        if (id == modifier->previousEvent.id) {
            context.flags |= DAT_142dc26c1;
            int32_t limb = modifier->currentLimb - 1;
            if (limb < 0) {
                limb = (int16_t)modifier->limbs->count - 1;
            }
            modifier->currentLimb = (int16_t)limb;
        } else if (id == modifier->nextEvent.id) {
            context.flags |= DAT_142dc26c1;
            int32_t limb = modifier->currentLimb + 1;
            int32_t next = 0;
            if (limb < modifier->limbs->count) {
                next = limb;
            }
            modifier->currentLimb = (int16_t)next;
        } else if (id == modifier->resetEvent.id) {
            context.flags |= DAT_142dc26c1;
            modifier->currentLimb = 0;
        }
    }
}
}   // namespace f4m_141f69850

// @f4 0x141f698f0
namespace f4m_141f698f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141f68ec0(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f698f0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xa8);
    return mem ? FUN_141f68ec0(mem, arg) : 0;
}
}   // namespace f4m_141f698f0

// @f4 0x141f69c90
namespace f4m_141f69c90 {
// The heap allocator object the engine's arrays free through.  Its first member
// is the vtable pointer and slot +0x20 is the deallocation entry.
// src: reasoned name (DAT_14382a4d0, allocator vtable used by hkArray)
struct hkAllocatorVtbl {
    uint8_t pad00[0x20];                                              // 0x00
    void (__fastcall* deallocate)(void* allocator, void* block, int32_t bytes);  // 0x20
};

struct hkAllocator {
    hkAllocatorVtbl* vtbl;  // 0x00
};

extern hkAllocator DAT_14382a4d0;

// An hkArray of 16-bit elements, as much of it as the release path reads.
// src: reasoned name (hkArrayBase layout)
struct hkArray16 {
    void* data;                 // 0x00
    int32_t size;               // 0x08
    int32_t capacityAndFlags;   // 0x0C
};

// Releases the heap block of one inner array and resets it.
// src: reasoned name (hkArray release)
static inline void hkArray16_release(hkArray16* array)
{
    array->size = 0;
    if (array->capacityAndFlags >= 0)
        DAT_14382a4d0.vtbl->deallocate(&DAT_14382a4d0, array->data,
                                       (array->capacityAndFlags & 0x3FFFFFFF) * 2);
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}

// Releases count inner arrays, from the last one back to the first.
// src: reasoned name (hkArray<hkArray<short>> element cleanup)
void hkArrayArray_destroyElements(hkArray16* elements, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
        hkArray16_release(&elements[i]);
}
}   // namespace f4m_141f69c90

// @f4 0x141f69d50
namespace f4m_141f69d50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkQsTransformf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkQsTransformf>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkQsTransformf>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f69d50

// @f4 0x141f69e60
namespace f4m_141f69e60 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkShortArray_141f69e60
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(uint16_t));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    uint16_t* m_data;                   // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

struct ArrayHolder_141f69e60
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_141f69e60();

    hkShortArray_141f69e60* m_data;     // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void ArrayHolder_141f69e60::FUN_141f69e60()
{
    hkShortArray_141f69e60* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i]._clearAndDeallocate();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkShortArray_141f69e60));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f69e60

// @f4 0x141f69f30
namespace f4m_141f69f30 {
struct SolverBlock
{
    float coefficients[12];
};

struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long DAT_145b02960;
extern HeapAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void FUN_141507190(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct SolverBuffer
{
    SolverBlock* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    SolverBlock* scratchBlocks;
    int32_t scratchCount;

    void FUN_141f69f30();
};

void SolverBuffer::FUN_141f69f30()
{
    SolverBlock* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(SolverBlock)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(DAT_145b02960));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        FUN_141507190(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &DAT_14382a4d0;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(SolverBlock));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f69f30

// @f4 0x141f69ff0
namespace f4m_141f69ff0 {
// src: checked FO4 packed ownership release reference; target reverse inner-array destruction, four member refs and base binding recovered independently.
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator DAT_14382a4d0;
struct Ref{virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct RefPtr{Ref* value;void Reset(){if(value)value->RemoveReference();value=0;}~RefPtr(){Reset();}};
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;RefPtr reference58;void* field60;RefPtr reference68;void* field70;RefPtr reference78;void* field80;RefPtr reference88;Array<Array<unsigned short> > arrays;void FUN_14171ccb0();void FUN_141f69ff0();};
void Object::FUN_141f69ff0(){Array<unsigned short>* data=arrays.data;for(int i=arrays.count-1;i>=0;--i)data[i].Clear(DAT_14382a4d0);arrays.Clear(DAT_14382a4d0);reference88.Reset();reference78.Reset();reference68.Reset();reference58.Reset();FUN_14171ccb0();}
}   // namespace f4m_141f69ff0
