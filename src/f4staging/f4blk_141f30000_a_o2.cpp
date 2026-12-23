// src/f4staging/f4blk_141f30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <cstdint>

// @f4 0x141f3aaf0
namespace f4m_141f3aaf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f3aaf0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f3aaf0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f3aaf0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f3aaf0;

struct DynamicStack_141f3aaf0 {
    Slot_141f3aaf0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f3aaf0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f3aaf0(int32_t cap);
    __forceinline ~DynamicStack_141f3aaf0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f3aaf0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f3aaf0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f3aaf0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f3aaf0(hkLifoAllocator_141f3aaf0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f3aaf0(hkLifoAllocator_141f3aaf0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f3aaf0::DynamicStack_141f3aaf0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f3aaf0* alloc = (hkLifoAllocator_141f3aaf0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f3aaf0) + 0x7f) & ~0x7f;
    Slot_141f3aaf0* p = (Slot_141f3aaf0*)FastBlockAlloc_141f3aaf0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f3aaf0::~DynamicStack_141f3aaf0() {
    Slot_141f3aaf0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f3aaf0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f3aaf0* alloc = (hkLifoAllocator_141f3aaf0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f3aaf0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f3aaf0));
    }
}

extern "C" void FUN_141f3a570(const void* tree, DynamicStack_141f3aaf0& stack, void* query);

// src: PC_PDB_2019 0x141f3aaf0
void unary_141f3aaf0(const void* tree, void* query) {
    DynamicStack_141f3aaf0 stack(64);
    FUN_141f3a570(tree, stack, query);
}
}   // namespace f4m_141f3aaf0

// @f4 0x141f3acb0
namespace f4m_141f3acb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* p = m_cur;
        void* nextPtr = static_cast<char*>(p) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
inline T* hkAllocateStack(int n) {
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <typename T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
        T* p = n ? hkAllocateStack<T>(n) : 0;
        this->m_data = p;
        m_localMemory = p;
        this->m_capacityAndFlags = n | 0x80000000;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};
namespace hkcdDynamicTree { class DefaultTree48Storage; }
template <template <int, class> class STACK, int N, int M>
struct hkcdTreeQueries {
    template <class A, class B>
    struct SlotPair { int m_a; int m_b; };
};
namespace hkcdTreeQueriesStacks {
template <int N, class T>
struct Dynamic {
    Dynamic(int reserve);
    hkLocalArray<T> m_stack;   // 00
};
}
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage, hkcdDynamicTree::DefaultTree48Storage> SlotPair48;

// src: PC_PDB_2019 0x141f3acb0
template <>
hkcdTreeQueriesStacks::Dynamic<64, SlotPair48>::Dynamic(int reserve) : m_stack(reserve > 64 ? reserve : 64) {}
}   // namespace f4m_141f3acb0

// @f4 0x141f3ae10
namespace f4m_141f3ae10 {
extern "C" uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* FUN_141506f20(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_141f3ae10 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_141f3ae10 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_141f3ae10(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141f3ae10
hkLocalArray_141f3ae10::hkLocalArray_141f3ae10(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint64_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_141f3ae10* lifo = static_cast<hkLifoAllocator_141f3ae10*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(FUN_141506f20(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f3ae10

// @f4 0x141f3afd0
namespace f4m_141f3afd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f3afd0)

struct hkMemoryAllocator_141f3afd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f3afd0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f3afd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f3afd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f3afd0<Elem_141f3afd0>;
}   // namespace f4m_141f3afd0
