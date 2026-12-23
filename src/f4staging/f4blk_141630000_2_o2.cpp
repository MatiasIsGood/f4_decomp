// src/f4staging/f4blk_141630000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141632210
namespace f4m_141632210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632210(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632210

// @f4 0x141632250
namespace f4m_141632250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632250(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632250

// @f4 0x141632290
namespace f4m_141632290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632290(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632290

// @f4 0x1416322d0
namespace f4m_1416322d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1416322d0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1416322d0

// @f4 0x141632310
namespace f4m_141632310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632310(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632310

// @f4 0x141632350
namespace f4m_141632350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632350(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632350

// @f4 0x141632390
namespace f4m_141632390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632390(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632390

// @f4 0x1416323d0
namespace f4m_1416323d0 {
// Constructor: makes sure the pooled heap is initialised and keeps the pointer its accessor returns.

struct HeapPool1416323d0
{
	void FUN_141b0f450(int32_t* a_initState);
	void* FUN_141b0e470();
};

extern HeapPool1416323d0 DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct HeapHandle1416323d0
{
	HeapHandle1416323d0();

	void* heap;  // 00
};

// src: reasoned name (constructor storing the heap pointer)
HeapHandle1416323d0::HeapHandle1416323d0()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	heap = DAT_1438cc980.FUN_141b0e470();
}
}   // namespace f4m_1416323d0

// @f4 0x141632410
namespace f4m_141632410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632410(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632410

// @f4 0x141632450
namespace f4m_141632450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632450(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632450

// @f4 0x141632490
namespace f4m_141632490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632490(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632490

// @f4 0x1416324d0
namespace f4m_1416324d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1416324d0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1416324d0

// @f4 0x141632510
namespace f4m_141632510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141632510(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141632510

// @f4 0x141632550
namespace f4m_141632550 {
void FUN_1416308a0(void*);

void* FUN_141632550(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1416308a0(ptr);
    return apArg1;
}
}   // namespace f4m_141632550

// @f4 0x141632570
namespace f4m_141632570 {
void FUN_141630990(void*);

void* FUN_141632570(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141630990(ptr);
    return apArg1;
}
}   // namespace f4m_141632570

// @f4 0x141632590
namespace f4m_141632590 {
void FUN_141630a80(void*);

void* FUN_141632590(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141630a80(ptr);
    return apArg1;
}
}   // namespace f4m_141632590

// @f4 0x1416325b0
namespace f4m_1416325b0 {
void FUN_141630b70(void*);

void* FUN_1416325b0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141630b70(ptr);
    return apArg1;
}
}   // namespace f4m_1416325b0

// @f4 0x1416325d0
namespace f4m_1416325d0 {
void FUN_141630c60(void*);

void* FUN_1416325d0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141630c60(ptr);
    return apArg1;
}
}   // namespace f4m_1416325d0

// @f4 0x1416325f0
namespace f4m_1416325f0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1416325f0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1416325f0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1416325f0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14382b67c;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1416325f0* FUN_1416325f0(InitObject_1416325f0* self)
{
    self->vtable = &DAT_14382b67c;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1416325f0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1416325f0

// @f4 0x141632650
namespace f4m_141632650 {
void FUN_141630dc0(void*);

void* FUN_141632650(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141630dc0(ptr);
    return apArg1;
}
}   // namespace f4m_141632650

// @f4 0x141632670
namespace f4m_141632670 {
void FUN_141630eb0(void*);

void* FUN_141632670(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141630eb0(ptr);
    return apArg1;
}
}   // namespace f4m_141632670

// @f4 0x141632690
namespace f4m_141632690 {
void FUN_141630fa0(void*);

void* FUN_141632690(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141630fa0(ptr);
    return apArg1;
}
}   // namespace f4m_141632690

// @f4 0x1416326b0
namespace f4m_1416326b0 {
void FUN_141631090(void*);

void* FUN_1416326b0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141631090(ptr);
    return apArg1;
}
}   // namespace f4m_1416326b0

// @f4 0x1416326d0
namespace f4m_1416326d0 {
void FUN_141631180(void*);

void* FUN_1416326d0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141631180(ptr);
    return apArg1;
}
}   // namespace f4m_1416326d0

// @f4 0x1416326f0
namespace f4m_1416326f0 {
void FUN_141631280(void*);

void* FUN_1416326f0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141631280(ptr);
    return apArg1;
}
}   // namespace f4m_1416326f0

// @f4 0x141632710
namespace f4m_141632710 {
void FUN_141631370(void*);

void* FUN_141632710(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141631370(ptr);
    return apArg1;
}
}   // namespace f4m_141632710

// @f4 0x141632730
namespace f4m_141632730 {
// The two handles the object takes from the database.
struct DatabaseHandles_141632730
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_141632730
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_141632730 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14382b664;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_141632730* FUN_141632730(InitObject_141632730* self)
{
    self->vtable = &DAT_14382b664;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_141632730 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_141632730

// @f4 0x141632790
namespace f4m_141632790 {
void FUN_141b10d00(void*);

void* FUN_141632790(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_141632790

// @f4 0x1416327c0
namespace f4m_1416327c0 {
void FUN_141b10d00(void*);

void* FUN_1416327c0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1416327c0

// @f4 0x1416327f0
namespace f4m_1416327f0 {
void FUN_141b10d00(void*);

void* FUN_1416327f0(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1416327f0

// @f4 0x141632ad0
namespace f4m_141632ad0 {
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
hkLocalArray<short>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<short>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141632ad0

// @f4 0x141632b60
namespace f4m_141632b60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

struct Alloc632b60
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest allocation served from the current slab
	int    unk14;    // 14
	void*  m_top;    // 18: next free address in the current slab
	void*  m_floor;  // 20: end of the current slab
	void*  unk28;    // 28
};

extern "C" void* FUN_141506f20(Alloc632b60* a_allocator, int a_size);

struct Buffer632b60
{
	void* m_storage;  // 00
	int   m_capacity; // 08
};

// Reserves capacity 24-byte entries from the thread's lifo allocator.
Buffer632b60* FUN_141632b60(Buffer632b60* a_this, int capacity, char const* what)
{
	Alloc632b60* alloc = static_cast<Alloc632b60*>(TlsGetValue(DAT_145b02960));
	int size = ((capacity * 3) << 5) + 0x7f;
	size &= ~0x7f;
	void* storage = alloc->m_top;
	void* new_top = static_cast<char*>(storage) + size;
	if (size > alloc->m_limit || new_top > alloc->m_floor) {
		storage = FUN_141506f20(alloc, size);
	} else {
		alloc->m_top = new_top;
	}
	a_this->m_storage = storage;
	a_this->m_capacity = capacity;
	return a_this;
}
}   // namespace f4m_141632b60

// @f4 0x141632bd0
namespace f4m_141632bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
class hkbGeneratorOutputUtils {
public:
    // class key unknown (no RTTI)
    struct TrackInfo {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkbGeneratorOutputUtils::TrackInfo>(numElements);
    m_size = numElements;
}
}   // namespace f4m_141632bd0

// @f4 0x141632c80
namespace f4m_141632c80 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_141632c80(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_141632c80

// @f4 0x141632ca0
namespace f4m_141632ca0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632ca0 {
    hkRefPtr_141632ca0(const hkRefPtr_141632ca0& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
hkRefPtr_141632ca0::hkRefPtr_141632ca0(const hkRefPtr_141632ca0& other)
{
    if (other.object)
        other.object->addReference();
    object = other.object;
}
}   // namespace f4m_141632ca0

// @f4 0x141632ce0
namespace f4m_141632ce0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632ce0 {
    hkRefPtr_141632ce0(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
hkRefPtr_141632ce0::hkRefPtr_141632ce0(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}
}   // namespace f4m_141632ce0

// @f4 0x141632d30
namespace f4m_141632d30 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_141632d30(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_141632d30

// @f4 0x141632d40
namespace f4m_141632d40 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632d40 {
    hkRefPtr_141632d40(const hkRefPtr_141632d40& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
hkRefPtr_141632d40::hkRefPtr_141632d40(const hkRefPtr_141632d40& other)
{
    if (other.object)
        other.object->addReference();
    object = other.object;
}
}   // namespace f4m_141632d40

// @f4 0x141632d80
namespace f4m_141632d80 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_141632d80(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_141632d80

// @f4 0x141632d90
namespace f4m_141632d90 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632d90 {
    hkRefPtr_141632d90(const hkRefPtr_141632d90& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
hkRefPtr_141632d90::hkRefPtr_141632d90(const hkRefPtr_141632d90& other)
{
    if (other.object)
        other.object->addReference();
    object = other.object;
}
}   // namespace f4m_141632d90

// @f4 0x141632dd0
namespace f4m_141632dd0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141632dd0 {
    hkRefPtr_141632dd0(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
hkRefPtr_141632dd0::hkRefPtr_141632dd0(hkReferencedObject* pointer)
{
    if (pointer)
        pointer->addReference();
    object = pointer;
}
}   // namespace f4m_141632dd0

// @f4 0x141632e20
namespace f4m_141632e20 {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag_141632e20 {
    bool value;
};

void FUN_1417c88c0(void* object, Tag_141632e20 tag);

// src: reasoned; FUN_1417c88c0 with a value-initialized tag argument, returning the object. Name unknown.
void* FUN_141632e20(void* object)
{
    FUN_1417c88c0(object, Tag_141632e20());
    return object;
}
}   // namespace f4m_141632e20
