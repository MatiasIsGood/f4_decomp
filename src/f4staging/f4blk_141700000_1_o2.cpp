// src/f4staging/f4blk_141700000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>

// @f4 0x141701a40
namespace f4m_141701a40 {
struct DispatchObject141701a40 { const void* dispatch; };
extern const char DAT_142dc1ab0[];

DispatchObject141701a40* FUN_141701a40(DispatchObject141701a40* self)
{
    self->dispatch = DAT_142dc1ab0;
    return self;
}
}   // namespace f4m_141701a40

// @f4 0x141701a60
namespace f4m_141701a60 {
// src: RTTI
class BSIRagdollDriverSingleton
{
public:
    BSIRagdollDriverSingleton() {}
    virtual ~BSIRagdollDriverSingleton();

    void FUN_141701a60();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSIRagdollDriverSingleton::FUN_141701a60()
{
    this->BSIRagdollDriverSingleton::BSIRagdollDriverSingleton();
}
}   // namespace f4m_141701a60

// @f4 0x141701a80
namespace f4m_141701a80 {
// Returns the smaller of two signed integers.
int FUN_141701a80(int a_left, int a_right)
{
	return a_left < a_right ? a_left : a_right;
}
}   // namespace f4m_141701a80

// @f4 0x141701a90
namespace f4m_141701a90 {
// src: reasoned; passes its argument back unchanged.
int FUN_141701a90(int value)
{
    return value;
}
}   // namespace f4m_141701a90

// @f4 0x141701aa0
namespace f4m_141701aa0 {
int FUN_141701aa0(int value)
{
    return value;
}
}   // namespace f4m_141701aa0

// @f4 0x141701ab0
namespace f4m_141701ab0 {
// Returns its argument unchanged.
void* FUN_141701ab0(void* object)
{
    return object;
}
}   // namespace f4m_141701ab0

// @f4 0x141701ac0
namespace f4m_141701ac0 {
// Does nothing (an empty override or callback).
void FUN_141701ac0()
{
}
}   // namespace f4m_141701ac0

// @f4 0x141701ad0
namespace f4m_141701ad0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct ThreadContext_141701ad0 {
    char unk00[0x58];
    void* allocator;  // 58
};

void* FUN_1414ae9f0(void* allocator, unsigned int size);

// src: Windows import (TlsGetValue); FUN_1414ae9f0 for count 48-byte items on this thread allocator. Name unknown.
void* FUN_141701ad0(unsigned int count)
{
    ThreadContext_141701ad0* context = static_cast<ThreadContext_141701ad0*>(TlsGetValue(DAT_145b02960));
    return FUN_1414ae9f0(context->allocator, count * 48);
}
}   // namespace f4m_141701ad0

// @f4 0x141701b00
namespace f4m_141701b00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class Allocator_141701b00 {
public:
    virtual void Slot00();
    virtual void* Slot01(unsigned int size);
};

struct ThreadContext_141701b00 {
    char unk00[0x58];
    Allocator_141701b00* allocator;  // 58
};

// src: Windows import (TlsGetValue); allocates count 48-byte items from this thread allocator (slot 1). Name unknown.
void* FUN_141701b00(unsigned int count)
{
    ThreadContext_141701b00* context = static_cast<ThreadContext_141701b00*>(TlsGetValue(DAT_145b02960));
    return context->allocator->Slot01(count * 48);
}
}   // namespace f4m_141701b00

// @f4 0x141701b30
namespace f4m_141701b30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint32_t Elem;

Elem* FUN_141701b30(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_141701b30

// @f4 0x141701b80
namespace f4m_141701b80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[6]; };

Elem* FUN_141701b80(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_141701b80

// @f4 0x141701bd0
namespace f4m_141701bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[6]; };

Elem* FUN_141701bd0(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_141701bd0

// @f4 0x141701c20
namespace f4m_141701c20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1414aea50(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void FUN_141701c20(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    FUN_1414aea50(r->m_heap, p);
}
}   // namespace f4m_141701c20

// @f4 0x141701c50
namespace f4m_141701c50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class Allocator_141701c50 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* block, unsigned int size);
};

struct ThreadContext_141701c50 {
    char unk00[0x58];
    Allocator_141701c50* allocator;  // 58
};

// src: Windows import (TlsGetValue); returns count 48-byte items to this thread allocator (slot 2). Name unknown.
void FUN_141701c50(void* block, unsigned int count)
{
    ThreadContext_141701c50* context = static_cast<ThreadContext_141701c50*>(TlsGetValue(DAT_145b02960));
    context->allocator->Slot02(block, count * 48);
}
}   // namespace f4m_141701c50

// @f4 0x141701c90
namespace f4m_141701c90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<float>(float* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(float)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141701c90

// @f4 0x141701d00
namespace f4m_141701d00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class ScrapHeap
{
public:
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* bottom;
};

void FUN_141507190(ScrapHeap* heap, void* block, int size);

void FUN_141701d00(void* block, int count)
{
    int size = (count * 48 + 127) & ~127;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(DAT_145b02960);
    int alignedSize = (size + 15) & ~15;
    if (size <= heap->maxSize && (char*)block + alignedSize == heap->top && heap->bottom != block)
    {
        heap->top = (char*)block;
        return;
    }
    FUN_141507190(heap, block, alignedSize);
}
}   // namespace f4m_141701d00

// @f4 0x141701d70
namespace f4m_141701d70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// class key unknown (no RTTI)
class hkQsTransformf {
    uint8_t data[48];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkQsTransformf>(hkQsTransformf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkQsTransformf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_141701d70

// @f4 0x141701e50
namespace f4m_141701e50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct ScratchHeap_141701e50
{
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* FUN_141506f20(ScratchHeap_141701e50* heap, int size);

struct Allocation_141701e50
{
    void* data;
    int count;
};

Allocation_141701e50* FUN_141701e50(Allocation_141701e50* self, int n)
{
    ScratchHeap_141701e50* heap = (ScratchHeap_141701e50*)TlsGetValue(DAT_145b02960);
    int bytes = (n * 4 + 0x7f) & ~0x7f;
    char* newCursor = heap->cursor + bytes;
    char* mem;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        mem = heap->cursor;
        heap->cursor = newCursor;
    }
    else
    {
        mem = (char*)FUN_141506f20(heap, bytes);
    }
    self->data = mem;
    self->count = n;
    return self;
}
}   // namespace f4m_141701e50

// @f4 0x141701eb0
namespace f4m_141701eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* FUN_141506f20(void* self, uint32_t size);
extern "C" uint32_t DAT_145b02960;

struct FUN_141701e50_Result {
    void* ptr;
    uint32_t size;
    uint32_t pad0c;
};

struct FUN_141701e50_Tls {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t pad14;
    void* unk18;
    void* unk20;
};

extern "C" FUN_141701e50_Result* FUN_141701eb0(FUN_141701e50_Result* result, uint32_t size)
{
    FUN_141701e50_Tls* tls = static_cast<FUN_141701e50_Tls*>(TlsGetValue(DAT_145b02960));
    uint32_t aligned = (size * 4 + 0x7f) & 0xffffff80;
    void* base = tls->unk18;
    void* newPtr = static_cast<uint8_t*>(base) + static_cast<int64_t>(static_cast<int32_t>(aligned));
    if (static_cast<int32_t>(aligned) <= static_cast<int32_t>(tls->unk10) && newPtr <= tls->unk20) {
        tls->unk18 = newPtr;
    } else {
        base = FUN_141506f20(tls, aligned);
    }
    result->ptr = base;
    result->size = size;
    return result;
}
}   // namespace f4m_141701eb0

// @f4 0x141701f10
namespace f4m_141701f10 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

namespace hkbRagdollDriver
{
    struct KeyframeInfo
    {
        char data[48];
    };
}

// src: PC_PDB_2019 0x141701f10
template <>
hkLocalBuffer<hkbRagdollDriver::KeyframeInfo>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbRagdollDriver::KeyframeInfo)) + 127) & ~127;
    m_data = reinterpret_cast<hkbRagdollDriver::KeyframeInfo*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_141701f10

// @f4 0x141701f80
namespace f4m_141701f80 {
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
struct hkQsTransformf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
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
hkLocalBuffer<hkQsTransformf>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkQsTransformf>(numElements);
    m_size = numElements;
}
}   // namespace f4m_141701f80

// @f4 0x141701ff0
namespace f4m_141701ff0 {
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
struct hkVector4f {
    uint8_t data[0x10];  // src: reasoned (the size the code uses)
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
hkLocalBuffer<hkVector4f>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkVector4f>(numElements);
    m_size = numElements;
}
}   // namespace f4m_141701ff0
