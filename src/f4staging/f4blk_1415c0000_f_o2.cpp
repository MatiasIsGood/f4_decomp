// src/f4staging/f4blk_1415c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1415cf120
namespace f4m_1415cf120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415cf120 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415cf120 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415cf120*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415cf120 { uint8_t data[48]; };

struct DynamicStack_1415cf120 {
    Slot_1415cf120* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415cf120* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415cf120(int32_t cap);
    __forceinline ~DynamicStack_1415cf120();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415cf120 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415cf120* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415cf120* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415cf120(hkLifoAllocator_1415cf120* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415cf120(hkLifoAllocator_1415cf120* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415cf120::DynamicStack_1415cf120(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415cf120* alloc = (hkLifoAllocator_1415cf120*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415cf120) + 0x7f) & ~0x7f;
    Slot_1415cf120* p = (Slot_1415cf120*)FastBlockAlloc_1415cf120(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415cf120::~DynamicStack_1415cf120() {
    Slot_1415cf120* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415cf120) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415cf120* alloc = (hkLifoAllocator_1415cf120*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415cf120(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415cf120));
    }
}

extern "C" void FUN_1415cf840(const void* tree, DynamicStack_1415cf120& stack, void* query);

// src: PC_PDB_2019 0x1415cf120
void unary_1415cf120(const void* tree, void* query) {
    DynamicStack_1415cf120 stack(64);
    FUN_1415cf840(tree, stack, query);
}
}   // namespace f4m_1415cf120

// @f4 0x1415cf250
namespace f4m_1415cf250 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415cf250 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415cf250 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415cf250*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415cf250 { uint8_t data[48]; };

struct DynamicStack_1415cf250 {
    Slot_1415cf250* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415cf250* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415cf250(int32_t cap);
    __forceinline ~DynamicStack_1415cf250();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415cf250 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415cf250* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415cf250* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415cf250(hkLifoAllocator_1415cf250* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415cf250(hkLifoAllocator_1415cf250* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415cf250::DynamicStack_1415cf250(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415cf250* alloc = (hkLifoAllocator_1415cf250*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415cf250) + 0x7f) & ~0x7f;
    Slot_1415cf250* p = (Slot_1415cf250*)FastBlockAlloc_1415cf250(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415cf250::~DynamicStack_1415cf250() {
    Slot_1415cf250* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415cf250) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415cf250* alloc = (hkLifoAllocator_1415cf250*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415cf250(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415cf250));
    }
}

extern "C" void FUN_1415cfe00(const void* tree, DynamicStack_1415cf250& stack, void* query);

// src: PC_PDB_2019 0x1415cf250
void unary_1415cf250(const void* tree, void* query) {
    DynamicStack_1415cf250 stack(64);
    FUN_1415cfe00(tree, stack, query);
}
}   // namespace f4m_1415cf250

// @f4 0x1415cf380
namespace f4m_1415cf380 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415cf380 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415cf380 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415cf380*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415cf380 { uint8_t data[48]; };

struct DynamicStack_1415cf380 {
    Slot_1415cf380* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415cf380* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415cf380(int32_t cap);
    __forceinline ~DynamicStack_1415cf380();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415cf380 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415cf380* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415cf380* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415cf380(hkLifoAllocator_1415cf380* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415cf380(hkLifoAllocator_1415cf380* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415cf380::DynamicStack_1415cf380(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415cf380* alloc = (hkLifoAllocator_1415cf380*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415cf380) + 0x7f) & ~0x7f;
    Slot_1415cf380* p = (Slot_1415cf380*)FastBlockAlloc_1415cf380(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415cf380::~DynamicStack_1415cf380() {
    Slot_1415cf380* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415cf380) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415cf380* alloc = (hkLifoAllocator_1415cf380*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415cf380(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415cf380));
    }
}

extern "C" void FUN_1415d0310(const void* tree, DynamicStack_1415cf380& stack, void* query);

// src: PC_PDB_2019 0x1415cf380
void unary_1415cf380(const void* tree, void* query) {
    DynamicStack_1415cf380 stack(64);
    FUN_1415d0310(tree, stack, query);
}
}   // namespace f4m_1415cf380

// @f4 0x1415cf4b0
namespace f4m_1415cf4b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415cf4b0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415cf4b0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415cf4b0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415cf4b0 { uint8_t data[48]; };

struct DynamicStack_1415cf4b0 {
    Slot_1415cf4b0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415cf4b0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415cf4b0(int32_t cap);
    __forceinline ~DynamicStack_1415cf4b0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415cf4b0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415cf4b0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415cf4b0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415cf4b0(hkLifoAllocator_1415cf4b0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415cf4b0(hkLifoAllocator_1415cf4b0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415cf4b0::DynamicStack_1415cf4b0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415cf4b0* alloc = (hkLifoAllocator_1415cf4b0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415cf4b0) + 0x7f) & ~0x7f;
    Slot_1415cf4b0* p = (Slot_1415cf4b0*)FastBlockAlloc_1415cf4b0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415cf4b0::~DynamicStack_1415cf4b0() {
    Slot_1415cf4b0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415cf4b0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415cf4b0* alloc = (hkLifoAllocator_1415cf4b0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415cf4b0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415cf4b0));
    }
}

extern "C" void FUN_1415d0820(const void* tree, DynamicStack_1415cf4b0& stack, void* query);

// src: PC_PDB_2019 0x1415cf4b0
void unary_1415cf4b0(const void* tree, void* query) {
    DynamicStack_1415cf4b0 stack(64);
    FUN_1415d0820(tree, stack, query);
}
}   // namespace f4m_1415cf4b0

// @f4 0x1415cf5e0
namespace f4m_1415cf5e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415cf5e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415cf5e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415cf5e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415cf5e0 { uint8_t data[48]; };

struct DynamicStack_1415cf5e0 {
    Slot_1415cf5e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415cf5e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415cf5e0(int32_t cap);
    __forceinline ~DynamicStack_1415cf5e0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415cf5e0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415cf5e0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415cf5e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415cf5e0(hkLifoAllocator_1415cf5e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415cf5e0(hkLifoAllocator_1415cf5e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415cf5e0::DynamicStack_1415cf5e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415cf5e0* alloc = (hkLifoAllocator_1415cf5e0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415cf5e0) + 0x7f) & ~0x7f;
    Slot_1415cf5e0* p = (Slot_1415cf5e0*)FastBlockAlloc_1415cf5e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415cf5e0::~DynamicStack_1415cf5e0() {
    Slot_1415cf5e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415cf5e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415cf5e0* alloc = (hkLifoAllocator_1415cf5e0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415cf5e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415cf5e0));
    }
}

extern "C" void FUN_1415d0c30(const void* tree, DynamicStack_1415cf5e0& stack, void* query);

// src: PC_PDB_2019 0x1415cf5e0
void unary_1415cf5e0(const void* tree, void* query) {
    DynamicStack_1415cf5e0 stack(64);
    FUN_1415d0c30(tree, stack, query);
}
}   // namespace f4m_1415cf5e0

// @f4 0x1415cf710
namespace f4m_1415cf710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415cf710 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415cf710 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415cf710*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415cf710 { uint8_t data[48]; };

struct DynamicStack_1415cf710 {
    Slot_1415cf710* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415cf710* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415cf710(int32_t cap);
    __forceinline ~DynamicStack_1415cf710();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415cf710 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415cf710* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415cf710* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415cf710(hkLifoAllocator_1415cf710* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415cf710(hkLifoAllocator_1415cf710* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415cf710::DynamicStack_1415cf710(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415cf710* alloc = (hkLifoAllocator_1415cf710*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415cf710) + 0x7f) & ~0x7f;
    Slot_1415cf710* p = (Slot_1415cf710*)FastBlockAlloc_1415cf710(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415cf710::~DynamicStack_1415cf710() {
    Slot_1415cf710* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415cf710) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415cf710* alloc = (hkLifoAllocator_1415cf710*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415cf710(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415cf710));
    }
}

extern "C" void FUN_1415d1040(const void* tree, DynamicStack_1415cf710& stack, void* query);

// src: PC_PDB_2019 0x1415cf710
void unary_1415cf710(const void* tree, void* query) {
    DynamicStack_1415cf710 stack(64);
    FUN_1415d1040(tree, stack, query);
}
}   // namespace f4m_1415cf710
