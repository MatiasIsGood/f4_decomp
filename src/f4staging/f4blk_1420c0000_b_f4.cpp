// src/f4staging/f4blk_1420c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420cb0a0
namespace f4m_1420cb0a0 {
extern void FUN_14206dde0(void* slotInfo);                                        // Scaleform::GFx::AS3::SlotInfo::~SlotInfo
extern void FUN_1420c84b0(void* arrayData, const void* pheapAddr, unsigned __int64 newCapacity);   // ArrayDataBase<...>::Reserve
extern void FUN_1421aca00(void* stringNode);                                      // Scaleform::GFx::ASStringNode::ReleaseNode

namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
    unsigned __int64 GetCapacity() const { return Capacity; }
};

namespace GFx {

struct ASStringNode {
    uint8_t pad0[0x18];
    uint32_t RefCount;

    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

namespace AS3 {

struct ASStringPtr {
    ASStringNode* pNode;
    ~ASStringPtr() {
        if (pNode) {
            pNode->Release();
        }
    }
};

struct SlotInfo {
    uint8_t data[0x28];
    ~SlotInfo() {
        FUN_14206dde0(this);
    }
};

// One slot of the AS3 property map: the key string, the padding the pair carries, and the slot payload.
struct SlotContainerType {
    struct SlotPair {
        ASStringPtr Key;
        uint64_t Pad8;
        SlotInfo Value;
    };
};

} // namespace AS3
} // namespace GFx

template <typename T, int SID>
struct AllocatorLH {
    static void DestructArray(T* p, unsigned __int64 count) {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p) {
            p->~T();
        }
    }
};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayDataBase {
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity) {
        FUN_1420c84b0(this, pheapAddr, newCapacity);
    }

    // src: PC_PDB_2019 0x1420cb0a0
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
};

typedef GFx::AS3::SlotContainerType::SlotPair SlotEntry_1420cb0a0;

template <>
void ArrayDataBase<SlotEntry_1420cb0a0, AllocatorLH<SlotEntry_1420cb0a0, 332>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr,
    unsigned __int64 newSize) {
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<SlotEntry_1420cb0a0, 332>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

} // namespace Scaleform
}   // namespace f4m_1420cb0a0

// @f4 0x1420cb170
namespace f4m_1420cb170 {
extern void FUN_14206dde0(void* slotInfo);
extern void FUN_1420c8550(void* arrayData, const void* pheapAddr, unsigned __int64 newCapacity);
extern void FUN_1421aca00(void* stringNode);

namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
    unsigned __int64 GetCapacity() const { return Capacity; }
};

namespace GFx {

struct ASStringNode {
    uint8_t pad0[0x18];
    uint32_t RefCount;

    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

namespace AS3 {

struct ASStringPtr {
    ASStringNode* pNode;
    ~ASStringPtr() {
        if (pNode) {
            pNode->Release();
        }
    }
};

struct SlotInfo {
    uint8_t data[0x28];
    ~SlotInfo() {
        FUN_14206dde0(this);
    }
};

struct Slots {
    struct Pair {
        ASStringPtr Key;
        uint64_t Pad8;
        SlotInfo Value;
    };
};

} // namespace AS3
} // namespace GFx

template <typename T, int SID>
struct AllocatorLH {
    static void DestructArray(T* p, unsigned __int64 count) {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p) {
            p->~T();
        }
    }
};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayDataBase {
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity) {
        FUN_1420c8550(this, pheapAddr, newCapacity);
    }

    // src: PC_PDB_2019 0x1420cb170
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
};

template <>
void ArrayDataBase<GFx::AS3::Slots::Pair, AllocatorLH<GFx::AS3::Slots::Pair, 332>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr,
    unsigned __int64 newSize) {
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<GFx::AS3::Slots::Pair, 332>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

} // namespace Scaleform
}   // namespace f4m_1420cb170
