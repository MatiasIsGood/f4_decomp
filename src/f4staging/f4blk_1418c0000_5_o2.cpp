// src/f4staging/f4blk_1418c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>

// @f4 0x1418c5040
namespace f4m_1418c5040 {
// src: PC_PDB_2019 0x1418c5040

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int DAT_145b02960;

class Buffer;

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;
    char* m_field28;

protected:
    void slowBlockFree(void* ptr, int size);

    friend void FUN_1418c5040(Buffer* self);
};

class Buffer {
public:
    void* m_data;
    int m_size;
};

void FUN_1418c5040(Buffer* self) {
    int count = self->m_size;
    char* data = static_cast<char*>(self->m_data);
    int size = (count * static_cast<int>(sizeof(void*)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int aligned = (size + 0xf) & ~0xf;
    if (size > allocator->m_maxSize || data + aligned != allocator->m_current ||
        allocator->m_field28 == data) {
        allocator->slowBlockFree(data, aligned);
        return;
    }
    allocator->m_current = data;
}
}   // namespace f4m_1418c5040

// @f4 0x1418c50b0
namespace f4m_1418c50b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void FUN_141507190(hkLifoAllocatorState* allocator, void* p, int numBytes);

namespace hkbSceneCharacters
{
struct SceneCharacterInfo
{
    char data[24];
};
}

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
    ~hkLocalBuffer();
};

// src: PC_PDB_2019 0x1418c50b0
template <>
hkLocalBuffer<hkbSceneCharacters::SceneCharacterInfo>::~hkLocalBuffer()
{
    int count = m_size;
    hkbSceneCharacters::SceneCharacterInfo* data = m_data;
    unsigned long tlsIndex = DAT_145b02960;
    int scaledCount = count + count * 2;
    int numBytes = scaledCount * 8 + 127;
    numBytes &= 0xffffff80;
    hkLifoAllocatorState* allocator = static_cast<hkLifoAllocatorState*>(TlsGetValue(tlsIndex));
    int alignedBytes = (numBytes + 15) & 0xfffffff0;
    if (numBytes <= allocator->m_slabSize &&
        reinterpret_cast<char*>(data) + alignedBytes == allocator->m_cur &&
        allocator->m_firstNonLifoEnd != data) {
        allocator->m_cur = data;
    } else {
        FUN_141507190(allocator, data, alignedBytes);
    }
}
}   // namespace f4m_1418c50b0

// @f4 0x1418c5120
namespace f4m_1418c5120 {
// src: PC_PDB_2019 0x1418c5120
extern "C" void FUN_1416dc710(void* self, void* alloc);
extern "C" void FUN_141507190(void* arena, void* p, int n);
extern "C" void FUN_1416dc570(void* self);
extern "C" void* (__stdcall *DAT_142c175d0)(unsigned long idx);
extern "C" unsigned int DAT_145b02960;
extern "C" unsigned char DAT_14382a4d0[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
class hkbCharacter;
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<const hkbCharacter*, int, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    FUN_1416dc710(this, DAT_14382a4d0);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)DAT_142c175d0(DAT_145b02960);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        FUN_141507190(a, p, rounded);
    }
    FUN_1416dc710(this, DAT_14382a4d0);
    FUN_1416dc570(this);
}
}   // namespace f4m_1418c5120

// @f4 0x1418c51b0
namespace f4m_1418c51b0 {
// src: PC_PDB_2019 0x1418c51b0
extern "C" void FUN_1416dc710(void* self, void* alloc);
extern "C" void FUN_141507190(void* arena, void* p, int n);
extern "C" void FUN_1416dc570(void* self);
extern "C" void* (__stdcall *DAT_142c175d0)(unsigned long idx);
extern "C" unsigned int DAT_145b02960;
extern "C" unsigned char DAT_14382a4d0[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
class hkbCharacter;
class hkbEventQueue;
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<const hkbCharacter*, hkbEventQueue*, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    FUN_1416dc710(this, DAT_14382a4d0);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)DAT_142c175d0(DAT_145b02960);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        FUN_141507190(a, p, rounded);
    }
    FUN_1416dc710(this, DAT_14382a4d0);
    FUN_1416dc570(this);
}
}   // namespace f4m_1418c51b0

// @f4 0x1418c5240
namespace f4m_1418c5240 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1418c5240(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1418c5240

// @f4 0x1418c5270
namespace f4m_1418c5270 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_1418c5270(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_1418c5270

// @f4 0x1418c52a0
namespace f4m_1418c52a0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418c52a0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418c52a0();
};

hkRefPtr_1418c52a0::~hkRefPtr_1418c52a0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418c52a0

// @f4 0x1418c5300
namespace f4m_1418c5300 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1418c5300 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1418c5300();
};

hkRefPtr_1418c5300::~hkRefPtr_1418c5300() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1418c5300

// @f4 0x1418c53a0
namespace f4m_1418c53a0 {
class Allocator_1418c53a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

void FUN_1416dc710(void* object, void* allocator);
void FUN_1416dc570(void* object);

struct Object_1418c53a0 {
    uint64_t unk00;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void FUN_1418c53a0(Object_1418c53a0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator_1418c53a0* allocator = reinterpret_cast<Allocator_1418c53a0*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    FUN_1416dc710(buffer, reinterpret_cast<Allocator_1418c53a0*>(&DAT_14382a4d0));
    FUN_1416dc570(buffer);
}
}   // namespace f4m_1418c53a0

// @f4 0x1418c5420
namespace f4m_1418c5420 {
class Allocator_1418c5420 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

typedef void (*DeleteFn_1418c5420)(void*);

extern uint32_t DAT_14382a4d0;
extern "C" {
    extern DeleteFn_1418c5420 DAT_142c17318;
}

struct LockedBuffer_1418c5420 {
    void* data;                       
    uint32_t field08;                 
    int32_t count;                    
    CRITICAL_SECTION criticalSection; 
};

void FUN_1418c5420(LockedBuffer_1418c5420* buffer)
{
    DAT_142c17318(&buffer->criticalSection);

    int32_t count = buffer->count;
    buffer->field08 = 0;

    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        Allocator_1418c5420* allocator = reinterpret_cast<Allocator_1418c5420*>(&DAT_14382a4d0);
        allocator->unk20(buffer->data, bytes);
    }

    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418c5420

// @f4 0x1418c5490
namespace f4m_1418c5490 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418c5490(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418c5490

// @f4 0x1418c54c0
namespace f4m_1418c54c0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418c54c0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace f4m_1418c54c0

// @f4 0x1418c54f0
namespace f4m_1418c54f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418c54f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418c54f0

// @f4 0x1418c5520
namespace f4m_1418c5520 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418c5520(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418c5520

// @f4 0x1418c5560
namespace f4m_1418c5560 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418c5560(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418c5560

// @f4 0x1418c5590
namespace f4m_1418c5590 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418c5590(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418c5590

// @f4 0x1418c55c0
namespace f4m_1418c55c0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418c55c0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418c55c0

// @f4 0x1418c55f0
namespace f4m_1418c55f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418c55f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418c55f0

// @f4 0x1418c5620
namespace f4m_1418c5620 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1418c5620(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1418c5620

// @f4 0x1418c5650
namespace f4m_1418c5650 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418c5650(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x38));
  return;
}
}   // namespace f4m_1418c5650

// @f4 0x1418c5690
namespace f4m_1418c5690 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

class hkbAttachmentManager
{
public:
	static void operator delete(void* p, size_t);

	uint8_t raw[0x60];
};

// src: PC_PDB_2019 0x1418c5690
void hkbAttachmentManager::operator delete(void* p, size_t)
{
	if (p) {
		hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
		router->heap->blockFree(p, sizeof(hkbAttachmentManager));
	}
}
}   // namespace f4m_1418c5690

// @f4 0x1418c56d0
namespace f4m_1418c56d0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418c56d0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1418c56d0

// @f4 0x1418c5710
namespace f4m_1418c5710 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418c5710(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace f4m_1418c5710

// @f4 0x1418c5750
namespace f4m_1418c5750 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418c5750(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418c5750

// @f4 0x1418c57a0
namespace f4m_1418c57a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418c57a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418c57a0

// @f4 0x1418c57f0
namespace f4m_1418c57f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418c57f0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418c57f0

// @f4 0x1418c5840
namespace f4m_1418c5840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418c5840(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418c5840

// @f4 0x1418c5890
namespace f4m_1418c5890 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418c5890(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418c5890

// @f4 0x1418c58e0
namespace f4m_1418c58e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1418c58e0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return;
}
}   // namespace f4m_1418c58e0

// @f4 0x1418c5920
namespace f4m_1418c5920 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418c5920(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418c5920

// @f4 0x1418c5a70
namespace f4m_1418c5a70 {
// src: PC_PDB_2019 0x1418c5a70

struct hkRefObj_1418c5a70 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_1418c5a70 {
    hkRefObj_1418c5a70* m_pntr;
};

hkRefPtr_1418c5a70* target_1418c5a70(hkRefPtr_1418c5a70* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_1418c5a70

// @f4 0x1418c5ae0
namespace f4m_1418c5ae0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_14382a4d0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1416dc570(uint64_t);
extern void FUN_1416dc710(uint64_t, uint64_t);

int64_t FUN_1418c5ae0(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  FUN_1416dc710((uint64_t)(argument1), (uint64_t)(DAT_14382a4d0));
  FUN_1416dc570((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return argument1;
}
}   // namespace f4m_1418c5ae0

// @f4 0x1418c5b40
namespace f4m_1418c5b40 {
extern uint32_t DAT_145b02960;

void FUN_1418c6930(void* object);

struct TlsContext_1418c5b40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock_1418c5b40
{
    void* unk00;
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
    TlsContext_1418c5b40* context;
};

void* FUN_1418c5b40(void* object, uint32_t flags)
{
    FUN_1418c6930(object);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsBlock_1418c5b40* tls = (TlsBlock_1418c5b40*)TlsGetValue(DAT_145b02960);
        tls->context->unk10(object, 0x20);
    }

    return object;
}
}   // namespace f4m_1418c5b40

// @f4 0x1418c5b90
namespace f4m_1418c5b90 {
extern uint32_t DAT_145b02960;

void FUN_1417205b0(void* arg, uint32_t flags);

struct WorkerObject_1418c5b90 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t size);
};

struct TlsData_1418c5b90 {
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
    WorkerObject_1418c5b90* unk58;       
};

void* FUN_1418c5b90(void* arg, uint32_t flags)
{
    FUN_1417205b0(arg, flags);
    if ((flags & 1) != 0 && arg != 0) {
        TlsData_1418c5b90* tls = (TlsData_1418c5b90*)TlsGetValue(DAT_145b02960);
        tls->unk58->unk10(arg, 0x60);
    }
    return arg;
}
}   // namespace f4m_1418c5b90

// @f4 0x1418c5be0
namespace f4m_1418c5be0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418c5be0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418c5be0

// @f4 0x1418c5c40
namespace f4m_1418c5c40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkbFootIkSceneModifier : public hkReferencedObject {
public:
    virtual ~hkbFootIkSceneModifier() {}
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* FUN_1418c5c40(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed scalar deleting destructor of hkbFootIkSceneModifier
void* hkbFootIkSceneModifier::FUN_1418c5c40(unsigned int flags) {
    this->hkbFootIkSceneModifier::~hkbFootIkSceneModifier();
    if (flags & 1)
        hkbFootIkSceneModifier::operator delete(this, sizeof(hkbFootIkSceneModifier));
    return this;
}
}   // namespace f4m_1418c5c40

// @f4 0x1418c5ca0
namespace f4m_1418c5ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418c5ca0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418c5ca0

// @f4 0x1418c5d00
namespace f4m_1418c5d00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418c5d00(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418c5d00

// @f4 0x1418c5d60
namespace f4m_1418c5d60 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418c5d60(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418c5d60

// @f4 0x1418c5dc0
namespace f4m_1418c5dc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*, int);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* FUN_1418c5dc0(Object* apArg1, int apArg2)
{
    DeleteCriticalSection(&apArg1->m10, apArg2);
    int value2 = apArg1->mc;
    apArg1->m8 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m0, ((value2 & 0x3fffffff) + (value2 & 0x3fffffff) * 4) * 8);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result3 = TlsGetValue(DAT_145b02960);
        result3->m58->vf2(apArg1, 0x38);
    }
    return apArg1;
}
}   // namespace f4m_1418c5dc0

// @f4 0x1418c5e50
namespace f4m_1418c5e50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418c1940(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418c5e50(hkObj* self, uint32_t flags) {
    FUN_1418c1940(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418c5e50

// @f4 0x1418c5ed0
namespace f4m_1418c5ed0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1418c5ed0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418c5ed0

// @f4 0x1418c5f30
namespace f4m_1418c5f30 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1418c5f30(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418c5f30

// @f4 0x1418c5f90
namespace f4m_1418c5f90 {
class Allocator_1418c5f90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer_1418c5f90 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1418c5f90(Buffer_1418c5f90* buffer, Allocator_1418c5f90* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_1418c5f90

// @f4 0x1418c5fe0
namespace f4m_1418c5fe0 {
struct hkReferencedObject_1418c5fe0 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_1418c5fe0 {
    const hkReferencedObject_1418c5fe0* m_pntr;
    ~hkRefPtr_1418c5fe0() {
        const hkReferencedObject_1418c5fe0* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator_1418c5fe0 {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase_1418c5fe0 {
    hkRefPtr_1418c5fe0* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1418c5fe0& alloc);
};

// src: PC_PDB_2019 0x1418c5fe0
void hkArrayBase_1418c5fe0::_clearAndDeallocate(hkMemoryAllocator_1418c5fe0& alloc) {
    hkRefPtr_1418c5fe0* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_1418c5fe0();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr_1418c5fe0));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_1418c5fe0
