// src/f4staging/f4blk_141dd0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dda250
namespace f4m_141dda250 {
// hclSimClothInstance::~hclSimClothInstance (src: RTTI vtable name stored first). Frees the
// thread-allocated blocks, releases the referenced objects it holds, then frees the arrays.

class MemoryAllocator {
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int n);
    virtual void BlockFree(void* p, int n);
    virtual void* BufAlloc(int& n);
    virtual void BufFree(void* p, int n);
};
extern char DAT_14382a4d0[];

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* p, int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

void FUN_1414aea50(BlockAllocator* allocator, void* p);

template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
    ~HkArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            ((MemoryAllocator*)DAT_14382a4d0)->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

struct Vector16 {
    float v[4];
};

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThisReferencedObject();
    }
}

struct ObjectSlot {
    uint64_t unk00;
    hkReferencedObject* object;  // +0x08
};

static inline void ReleaseSlots(HkArray<ObjectSlot>& slots)
{
    for (int i = 0; i < slots.size; ++i)
        RemoveReference(slots.data[i].object);
}

class hclSimClothInstance : public hkReferencedObject {
public:
    virtual ~hclSimClothInstance();

    hkReferencedObject* clothData;                // +0x10
    HkArray<Vector16> array18;                    // +0x18
    HkArray<Vector16> array28;                    // +0x28
    HkArray<Vector16> array38;                    // +0x38
    uint8_t unk48[0x68];
    HkArray<ObjectSlot> slotsB0;                  // +0xb0
    HkArray<ObjectSlot> slotsC0;                  // +0xc0
    HkArray<hkReferencedObject*> objectsD0;       // +0xd0
    HkArray<hkReferencedObject*> objectsE0;       // +0xe0
    hkReferencedObject* objectF0;                 // +0xf0
    uint8_t unkF8[0x18];
    HkArray<hkReferencedObject*> objects110;      // +0x110
    uint8_t unk120[0x48];
    HkArray<uint64_t> array168;                   // +0x168
    HkArray<uint32_t> array178;                   // +0x178
    uint8_t unk188[0x34];
    int32_t blockCount;                           // +0x1bc
    void* block;                                  // +0x1c0
    uint8_t unk1c8[0x10];
    void* smallBlock;                             // +0x1d8
};

hclSimClothInstance::~hclSimClothInstance()
{
    if (blockCount) {
        void* p = block;
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(DAT_145b02960);
        FUN_1414aea50(tm->allocator, p);
    }
    void* small = smallBlock;
    if (small) {
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(DAT_145b02960);
        tm->allocator->BlockFree(small, 0x20);
        smallBlock = 0;
    }
    RemoveReference(clothData);
    for (int i = 0; i < objectsD0.size; ++i)
        RemoveReference(objectsD0.data[i]);
    for (int i = 0; i < objectsE0.size; ++i)
        RemoveReference(objectsE0.data[i]);
    for (int i = 0; i < objects110.size; ++i)
        RemoveReference(objects110.data[i]);
    ReleaseSlots(slotsB0);
    for (int i = 0; i < slotsC0.size; ++i)
        RemoveReference(slotsC0.data[i].object);
    if (objectF0)
        RemoveReference(objectF0);
}
}   // namespace f4m_141dda250
