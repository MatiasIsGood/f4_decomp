// src/f4staging/f4blk_1415d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1415d4320
namespace f4m_1415d4320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415d4320 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415d4320 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415d4320*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415d4320 { uint8_t data[48]; };

struct DynamicStack_1415d4320 {
    Slot_1415d4320* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415d4320* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415d4320(int32_t cap);
    __forceinline ~DynamicStack_1415d4320();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415d4320 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415d4320* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415d4320* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415d4320(hkLifoAllocator_1415d4320* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415d4320(hkLifoAllocator_1415d4320* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415d4320::DynamicStack_1415d4320(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415d4320* alloc = (hkLifoAllocator_1415d4320*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415d4320) + 0x7f) & ~0x7f;
    Slot_1415d4320* p = (Slot_1415d4320*)FastBlockAlloc_1415d4320(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415d4320::~DynamicStack_1415d4320() {
    Slot_1415d4320* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415d4320) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415d4320* alloc = (hkLifoAllocator_1415d4320*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415d4320(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415d4320));
    }
}

extern "C" void FUN_1415d1520(const void* tree, DynamicStack_1415d4320& stack, void* query);

// src: PC_PDB_2019 0x1415d4320
void unary_1415d4320(const void* tree, void* query) {
    DynamicStack_1415d4320 stack(64);
    FUN_1415d1520(tree, stack, query);
}
}   // namespace f4m_1415d4320

// @f4 0x1415d4450
namespace f4m_1415d4450 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415d4450 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415d4450 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415d4450*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415d4450 { uint8_t data[48]; };

struct DynamicStack_1415d4450 {
    Slot_1415d4450* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415d4450* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415d4450(int32_t cap);
    __forceinline ~DynamicStack_1415d4450();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415d4450 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415d4450* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415d4450* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415d4450(hkLifoAllocator_1415d4450* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415d4450(hkLifoAllocator_1415d4450* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415d4450::DynamicStack_1415d4450(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415d4450* alloc = (hkLifoAllocator_1415d4450*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415d4450) + 0x7f) & ~0x7f;
    Slot_1415d4450* p = (Slot_1415d4450*)FastBlockAlloc_1415d4450(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415d4450::~DynamicStack_1415d4450() {
    Slot_1415d4450* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415d4450) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415d4450* alloc = (hkLifoAllocator_1415d4450*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415d4450(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415d4450));
    }
}

extern "C" void FUN_1415d1ac0(const void* tree, DynamicStack_1415d4450& stack, void* query);

// src: PC_PDB_2019 0x1415d4450
void unary_1415d4450(const void* tree, void* query) {
    DynamicStack_1415d4450 stack(64);
    FUN_1415d1ac0(tree, stack, query);
}
}   // namespace f4m_1415d4450

// @f4 0x1415d4580
namespace f4m_1415d4580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415d4580 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415d4580 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415d4580*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415d4580 { uint8_t data[48]; };

struct DynamicStack_1415d4580 {
    Slot_1415d4580* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415d4580* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415d4580(int32_t cap);
    __forceinline ~DynamicStack_1415d4580();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415d4580 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415d4580* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415d4580* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415d4580(hkLifoAllocator_1415d4580* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415d4580(hkLifoAllocator_1415d4580* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415d4580::DynamicStack_1415d4580(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415d4580* alloc = (hkLifoAllocator_1415d4580*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415d4580) + 0x7f) & ~0x7f;
    Slot_1415d4580* p = (Slot_1415d4580*)FastBlockAlloc_1415d4580(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415d4580::~DynamicStack_1415d4580() {
    Slot_1415d4580* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415d4580) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415d4580* alloc = (hkLifoAllocator_1415d4580*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415d4580(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415d4580));
    }
}

extern "C" void FUN_1415d2020(const void* tree, DynamicStack_1415d4580& stack, void* query);

// src: PC_PDB_2019 0x1415d4580
void unary_1415d4580(const void* tree, void* query) {
    DynamicStack_1415d4580 stack(64);
    FUN_1415d2020(tree, stack, query);
}
}   // namespace f4m_1415d4580

// @f4 0x1415d46b0
namespace f4m_1415d46b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415d46b0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415d46b0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415d46b0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415d46b0 { uint8_t data[48]; };

struct DynamicStack_1415d46b0 {
    Slot_1415d46b0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415d46b0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415d46b0(int32_t cap);
    __forceinline ~DynamicStack_1415d46b0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415d46b0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415d46b0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415d46b0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415d46b0(hkLifoAllocator_1415d46b0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415d46b0(hkLifoAllocator_1415d46b0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415d46b0::DynamicStack_1415d46b0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415d46b0* alloc = (hkLifoAllocator_1415d46b0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415d46b0) + 0x7f) & ~0x7f;
    Slot_1415d46b0* p = (Slot_1415d46b0*)FastBlockAlloc_1415d46b0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415d46b0::~DynamicStack_1415d46b0() {
    Slot_1415d46b0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415d46b0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415d46b0* alloc = (hkLifoAllocator_1415d46b0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415d46b0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415d46b0));
    }
}

extern "C" void FUN_1415d2600(const void* tree, DynamicStack_1415d46b0& stack, void* query);

// src: PC_PDB_2019 0x1415d46b0
void unary_1415d46b0(const void* tree, void* query) {
    DynamicStack_1415d46b0 stack(64);
    FUN_1415d2600(tree, stack, query);
}
}   // namespace f4m_1415d46b0

// @f4 0x1415d47e0
namespace f4m_1415d47e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415d47e0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415d47e0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415d47e0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415d47e0 { uint8_t data[48]; };

struct DynamicStack_1415d47e0 {
    Slot_1415d47e0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415d47e0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415d47e0(int32_t cap);
    __forceinline ~DynamicStack_1415d47e0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415d47e0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415d47e0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415d47e0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415d47e0(hkLifoAllocator_1415d47e0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415d47e0(hkLifoAllocator_1415d47e0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415d47e0::DynamicStack_1415d47e0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415d47e0* alloc = (hkLifoAllocator_1415d47e0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415d47e0) + 0x7f) & ~0x7f;
    Slot_1415d47e0* p = (Slot_1415d47e0*)FastBlockAlloc_1415d47e0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415d47e0::~DynamicStack_1415d47e0() {
    Slot_1415d47e0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415d47e0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415d47e0* alloc = (hkLifoAllocator_1415d47e0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415d47e0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415d47e0));
    }
}

extern "C" void FUN_1415d2bf0(const void* tree, DynamicStack_1415d47e0& stack, void* query);

// src: PC_PDB_2019 0x1415d47e0
void unary_1415d47e0(const void* tree, void* query) {
    DynamicStack_1415d47e0 stack(64);
    FUN_1415d2bf0(tree, stack, query);
}
}   // namespace f4m_1415d47e0

// @f4 0x1415d4910
namespace f4m_1415d4910 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415d4910 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415d4910 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415d4910*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415d4910 { uint8_t data[48]; };

struct DynamicStack_1415d4910 {
    Slot_1415d4910* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415d4910* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415d4910(int32_t cap);
    __forceinline ~DynamicStack_1415d4910();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415d4910 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415d4910* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415d4910* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415d4910(hkLifoAllocator_1415d4910* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415d4910(hkLifoAllocator_1415d4910* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415d4910::DynamicStack_1415d4910(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415d4910* alloc = (hkLifoAllocator_1415d4910*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415d4910) + 0x7f) & ~0x7f;
    Slot_1415d4910* p = (Slot_1415d4910*)FastBlockAlloc_1415d4910(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415d4910::~DynamicStack_1415d4910() {
    Slot_1415d4910* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415d4910) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415d4910* alloc = (hkLifoAllocator_1415d4910*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415d4910(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415d4910));
    }
}

extern "C" void FUN_1415d3180(const void* tree, DynamicStack_1415d4910& stack, void* query);

// src: PC_PDB_2019 0x1415d4910
void unary_1415d4910(const void* tree, void* query) {
    DynamicStack_1415d4910 stack(64);
    FUN_1415d3180(tree, stack, query);
}
}   // namespace f4m_1415d4910

// @f4 0x1415d4a40
namespace f4m_1415d4a40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415d4a40 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415d4a40 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415d4a40*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415d4a40 { uint8_t data[48]; };

struct DynamicStack_1415d4a40 {
    Slot_1415d4a40* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415d4a40* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415d4a40(int32_t cap);
    __forceinline ~DynamicStack_1415d4a40();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415d4a40 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415d4a40* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415d4a40* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415d4a40(hkLifoAllocator_1415d4a40* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415d4a40(hkLifoAllocator_1415d4a40* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415d4a40::DynamicStack_1415d4a40(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415d4a40* alloc = (hkLifoAllocator_1415d4a40*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415d4a40) + 0x7f) & ~0x7f;
    Slot_1415d4a40* p = (Slot_1415d4a40*)FastBlockAlloc_1415d4a40(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415d4a40::~DynamicStack_1415d4a40() {
    Slot_1415d4a40* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415d4a40) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415d4a40* alloc = (hkLifoAllocator_1415d4a40*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415d4a40(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415d4a40));
    }
}

extern "C" void FUN_1415d3730(const void* tree, DynamicStack_1415d4a40& stack, void* query);

// src: PC_PDB_2019 0x1415d4a40
void unary_1415d4a40(const void* tree, void* query) {
    DynamicStack_1415d4a40 stack(64);
    FUN_1415d3730(tree, stack, query);
}
}   // namespace f4m_1415d4a40

// @f4 0x1415d4b70
namespace f4m_1415d4b70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1415d4b70 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1415d4b70 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1415d4b70*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1415d4b70 { uint8_t data[48]; };

struct DynamicStack_1415d4b70 {
    Slot_1415d4b70* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1415d4b70* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1415d4b70(int32_t cap);
    __forceinline ~DynamicStack_1415d4b70();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1415d4b70 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1415d4b70* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1415d4b70* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1415d4b70(hkLifoAllocator_1415d4b70* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1415d4b70(hkLifoAllocator_1415d4b70* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1415d4b70::DynamicStack_1415d4b70(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1415d4b70* alloc = (hkLifoAllocator_1415d4b70*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1415d4b70) + 0x7f) & ~0x7f;
    Slot_1415d4b70* p = (Slot_1415d4b70*)FastBlockAlloc_1415d4b70(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1415d4b70::~DynamicStack_1415d4b70() {
    Slot_1415d4b70* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1415d4b70) + 0x7f) & ~0x7f;
    hkLifoAllocator_1415d4b70* alloc = (hkLifoAllocator_1415d4b70*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1415d4b70(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1415d4b70));
    }
}

extern "C" void FUN_1415d3cc0(const void* tree, DynamicStack_1415d4b70& stack, void* query);

// src: PC_PDB_2019 0x1415d4b70
void unary_1415d4b70(const void* tree, void* query) {
    DynamicStack_1415d4b70 stack(64);
    FUN_1415d3cc0(tree, stack, query);
}
}   // namespace f4m_1415d4b70

// @f4 0x1415d4ca0
namespace f4m_1415d4ca0 {
struct hkMemoryAllocator_1415d4ca0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_1415d1ac0(const void* tree, void* stack, void* wrapper);
}

struct Elem_1415d4ca0 {
    uint8_t raw[48];
};

struct hkLifoAllocator_1415d4ca0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_1415d4ca0 {
    Elem_1415d4ca0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_1415d4ca0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_1415d4ca0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_1415d4ca0* lifo = static_cast<hkLifoAllocator_1415d4ca0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_1415d4ca0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_1415d4ca0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_1415d4ca0*>(cur);
        } else {
            mem = static_cast<Elem_1415d4ca0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_1415d4ca0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_1415d4ca0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_1415d4ca0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_1415d4ca0* lifo = static_cast<hkLifoAllocator_1415d4ca0*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_1415d4ca0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_1415d4ca0)));
        }
    }
};

struct Ray_1415d4ca0 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_1415d4ca0 {
    void* collector;
    uint64_t pad08;
    Ray_1415d4ca0 ray;
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x1415d4ca0
bool hkcdTreeQueries_visible_1415d4ca0(const void* tree, const Ray_1415d4ca0& ray, void* collector) {
    Wrapper_1415d4ca0 w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray_1415d4ca0 stack(0x40);
        FUN_1415d1ac0(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace f4m_1415d4ca0
