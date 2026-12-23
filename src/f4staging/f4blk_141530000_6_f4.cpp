// src/f4staging/f4blk_141530000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141536000
namespace f4m_141536000 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline uint16_t* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void FUN_1415375c0(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void FUN_141536000(void* object, void* argument)
{
    LocalArray array(0x40);
    FUN_1415375c0(object, &array, argument);
}
}   // namespace f4m_141536000

// @f4 0x141536130
namespace f4m_141536130 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline uint16_t* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void FUN_141537de0(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void FUN_141536130(void* object, void* argument)
{
    LocalArray array(0x40);
    FUN_141537de0(object, &array, argument);
}
}   // namespace f4m_141536130

// @f4 0x141536260
namespace f4m_141536260 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline uint16_t* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void FUN_141538480(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void FUN_141536260(void* object, void* argument)
{
    LocalArray array(0x40);
    FUN_141538480(object, &array, argument);
}
}   // namespace f4m_141536260

// @f4 0x141536390
namespace f4m_141536390 {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline uint16_t* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void FUN_141538ba0(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void FUN_141536390(void* object, void* argument)
{
    LocalArray array(0x40);
    FUN_141538ba0(object, &array, argument);
}
}   // namespace f4m_141536390
