// src/f4staging/f4blk_141790000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x14179c000
namespace f4m_14179c000 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c000)

struct hkMemoryAllocator_14179c000 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14179c000 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c000 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c000*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c000<Elem_14179c000>;
}   // namespace f4m_14179c000

// @f4 0x14179c060
namespace f4m_14179c060 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c060)

struct hkMemoryAllocator_14179c060 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14179c060 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c060 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c060*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c060<Elem_14179c060>;
}   // namespace f4m_14179c060

// @f4 0x14179c0c0
namespace f4m_14179c0c0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c0c0)

struct hkMemoryAllocator_14179c0c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14179c0c0 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_14179c0c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14179c0c0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c0c0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c0c0<Elem_14179c0c0>;
}   // namespace f4m_14179c0c0

// @f4 0x14179c120
namespace f4m_14179c120 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c120)

struct hkMemoryAllocator_14179c120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14179c120 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_14179c120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14179c120() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c120*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c120<Elem_14179c120>;
}   // namespace f4m_14179c120

// @f4 0x14179c180
namespace f4m_14179c180 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c180)

struct hkMemoryAllocator_14179c180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14179c180 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_14179c180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c180*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c180<Elem_14179c180>;
}   // namespace f4m_14179c180

// @f4 0x14179c1e0
namespace f4m_14179c1e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14179c1e0)

struct hkMemoryAllocator_14179c1e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14179c1e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_14179c1e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c1e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c1e0<Elem_14179c1e0>;
}   // namespace f4m_14179c1e0

// @f4 0x14179c240
namespace f4m_14179c240 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14179c240)

struct hkMemoryAllocator_14179c240 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_14179c240 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_14179c240 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_14179c240() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14179c240*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14179c240<Elem_14179c240>;
}   // namespace f4m_14179c240

// @f4 0x14179c310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14179c310 {
// hkIntSpaceUtil::convert4IntToFloatAabbIntSpaceTransposed  // src: PC_PDB_2019 0x14179c310
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h and .inl,
// Common/Base/Types/Geometry/Aabb16/hkAabb16.h).
// Converts four 16-bit integer AABBs to float, transposed: minXYZOut[0..2] get the x, y and z of the four minimum
// corners, maxXYZOut[0..2] those of the four maximum corners.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (its data members); a private stand-in until
// include/ has the struct
struct hkAabb16
{
    __declspec(align(16)) hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one member this file
// defines); a private stand-in until include/ has the class
class hkIntSpaceUtil
{
public:
    static void convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16* aabbI, hkVector4* minXYZOut, hkVector4* maxXYZOut);
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl
void hkIntSpaceUtil::convert4IntToFloatAabbIntSpaceTransposed(const hkAabb16* aabbI, hkVector4* __restrict minXYZOut, hkVector4* __restrict maxXYZOut)
{
    hkIntVector iZero; iZero.setZero();
    hkIntVector intAabb0; intAabb0.load<4>((const hkUint32*)&aabbI[0]);
    hkIntVector intAabb1; intAabb1.load<4>((const hkUint32*)&aabbI[1]);
    hkIntVector intAabb2; intAabb2.load<4>((const hkUint32*)&aabbI[2]);
    hkIntVector intAabb3; intAabb3.load<4>((const hkUint32*)&aabbI[3]);

    // the minimum corners: interleave the four boxes, then widen each axis to 32 bits
    hkIntVector min_xxyyzz01; min_xxyyzz01.setMergeHead16(intAabb0, intAabb1);
    hkIntVector min_xxyyzz23; min_xxyyzz23.setMergeHead16(intAabb2, intAabb3);
    hkIntVector min_xxxxyyyy04; min_xxxxyyyy04.setMergeHead32(min_xxyyzz01, min_xxyyzz23);
    hkIntVector min_zzzz04; min_zzzz04.setMergeTail32(min_xxyyzz01, min_xxyyzz23);

    hkIntVector min_x04; min_x04.setCombineHead16To32(iZero, min_xxxxyyyy04);
    hkIntVector min_y04; min_y04.setCombineTail16To32(iZero, min_xxxxyyyy04);
    hkIntVector min_z04; min_z04.setCombineHead16To32(iZero, min_zzzz04);

    min_x04.convertS32ToF32(minXYZOut[0]);
    min_y04.convertS32ToF32(minXYZOut[1]);
    min_z04.convertS32ToF32(minXYZOut[2]);

    // the maximum corners, the same way
    hkIntVector max_xxyyzz01; max_xxyyzz01.setMergeTail16(intAabb0, intAabb1);
    hkIntVector max_xxyyzz23; max_xxyyzz23.setMergeTail16(intAabb2, intAabb3);
    hkIntVector max_xxxxyyyy04; max_xxxxyyyy04.setMergeHead32(max_xxyyzz01, max_xxyyzz23);
    hkIntVector max_zzzz04; max_zzzz04.setMergeTail32(max_xxyyzz01, max_xxyyzz23);

    hkIntVector max_x04; max_x04.setCombineHead16To32(iZero, max_xxxxyyyy04);
    hkIntVector max_y04; max_y04.setCombineTail16To32(iZero, max_xxxxyyyy04);
    hkIntVector max_z04; max_z04.setCombineHead16To32(iZero, max_zzzz04);

    max_x04.convertS32ToF32(maxXYZOut[0]);
    max_y04.convertS32ToF32(maxXYZOut[1]);
    max_z04.convertS32ToF32(maxXYZOut[2]);
}
}   // namespace f4m_14179c310
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14179c400
namespace f4m_14179c400 {
struct RecordArray_14179c500;

struct IntArray_14179c400 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct Owner_14179c400 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    uint32_t unk1c;     
    uint32_t unk20;     
    uint32_t unk24;     
    uint32_t unk28;     
    uint32_t unk2c;     
    uint32_t unk30;     
    uint32_t unk34;     
    uint32_t unk38;     
    uint32_t unk3c;     
    IntArray_14179c400 array;  
    uint32_t unk50;     
};

extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*,RecordArray_14179c500*,uint32_t);

void FUN_14179c400(Owner_14179c400* owner, int32_t value)
{
    IntArray_14179c400* array = &owner->array;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (RecordArray_14179c500*)array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
    owner->unk24--;
}
}   // namespace f4m_14179c400

// @f4 0x14179c4b0
namespace f4m_14179c4b0 {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14179c4b0 (struct BuildWorkStruct & hkArray<struct BuildWorkStruct,struct hkContainerTempAllocator>::expandOne(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct BuildWorkStruct
{
    uint8_t unknown000[0x18];
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    return m_data[m_size++];
}

extern hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& expandOne();
};

template <typename T, typename Allocator>
T& hkArray<T, Allocator>::expandOne()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template BuildWorkStruct& hkArray<BuildWorkStruct, hkContainerTempAllocator>::expandOne();
}   // namespace f4m_14179c4b0

// @f4 0x14179c500
namespace f4m_14179c500 {
struct Record_14179c500
{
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
};

struct RecordArray_14179c500
{
    Record_14179c500* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(void* lock, RecordArray_14179c500* array, uint32_t count);

Record_14179c500* FUN_14179c500(RecordArray_14179c500* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x200);

    return array->data + array->size++;
}
}   // namespace f4m_14179c500

// @f4 0x14179c570
namespace f4m_14179c570 {
// Havok's quantized bounding box.  src: PC_PDB_2019 (class name)
struct hkAabb16 {
    uint16_t m_min[3];  // src: reasoned name
    uint16_t m_key;     // src: reasoned name
    uint16_t m_max[3];  // src: reasoned name
    uint16_t m_key1;    // src: reasoned name
};

// The allocator of temporary Havok containers.  src: PC_PDB_2019 (class name)
struct hkContainerTempAllocator;

// Havok's dynamic array: data pointer, element count, capacity and flags.  src: PC_PDB_2019 (class name)
template <class T>
class hkArrayBase {
public:
    T* m_data;                 // src: reasoned name
    int m_size;                // src: reasoned name
    int m_capacityAndFlags;    // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

// A Havok array with room for N elements inside the object.  src: PC_PDB_2019 (class name)
template <class T, int N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];  // src: reasoned name
};

// The bounding-volume tree of the hybrid broad phase.  src: PC_PDB_2019 (class name)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree {
public:
    // One tree node: its box and the indices of its two children (the second is 0x7fffffff on a leaf).
    // src: PC_PDB_2019 (class name)
    struct Node {
        AabbType m_aabb;        // src: reasoned name
        int m_children[2];      // src: reasoned name
        uint64_t unk18;
    };

    hkArray<Node, hkContainerTempAllocator> m_nodes;  // src: reasoned name
};

// Flattens a tree into a list of levels and the leaves in visiting order.  src: PC_PDB_2019 (class name)
template <class KeyType, class ValueType, class AabbType>
class TraverseHelper {
public:
    typedef hknpHybridAabbTree<KeyType, ValueType, AabbType> Tree;
    typedef typename Tree::Node Node;

    // One visited node: its first leaf, the leaf counts and level indices of its two subtrees.
    // src: PC_PDB_2019 (class name)
    struct LevelData {
        int m_firstLeaf;     // src: reasoned name
        int m_leftCount;     // src: reasoned name
        int m_rightCount;    // src: reasoned name
        int m_leftLevel;     // src: reasoned name
        int m_rightLevel;    // src: reasoned name
    };

    int fillAndReturn(Node* node, int& levelIndex, int leafIndex);

    hkInplaceArray<LevelData, 32, hkContainerTempAllocator> m_levels;    // src: reasoned name
    hkInplaceArray<const Node*, 128, hkContainerTempAllocator> m_leaves; // src: reasoned name
    Tree* m_tree;                                                          // src: reasoned name
};

// Records the node at the next level and its leaves from leafIndex on; returns the index after its last leaf.
// src: PC_PDB_2019 0x14179c570
template <class KeyType, class ValueType, class AabbType>
int TraverseHelper<KeyType, ValueType, AabbType>::fillAndReturn(Node* node, int& levelIndex, int leafIndex)
{
    LevelData& level = m_levels.m_data[levelIndex];
    if (node->m_children[1] == 0x7fffffff) {
        level.m_firstLeaf = leafIndex;
        level.m_leftCount = 0;
        level.m_rightCount = 0;
        ++levelIndex;
        m_leaves.m_data[leafIndex] = node;
        return leafIndex + 1;
    }
    level.m_firstLeaf = leafIndex;
    ++levelIndex;
    level.m_leftLevel = levelIndex;
    int middle = fillAndReturn(&m_tree->m_nodes.m_data[node->m_children[0]], levelIndex, leafIndex);
    level.m_leftCount = middle - leafIndex;
    level.m_rightLevel = levelIndex;
    int end = fillAndReturn(&m_tree->m_nodes.m_data[node->m_children[1]], levelIndex, middle);
    level.m_rightCount = end - middle;
    return end;
}

template int TraverseHelper<unsigned int, unsigned int, hkAabb16>::fillAndReturn(Node* node, int& levelIndex, int leafIndex);
}   // namespace f4m_14179c570

// @f4 0x14179c6b0
namespace f4m_14179c6b0 {
struct FunctionState_14179c6b0
{
    void* unk00;                    
    uint64_t unk08;                 
    void* unk10;                    
    uint32_t unk18;                 
    uint8_t unk1c[0x404];           
    void* unk420;                   
};

void FUN_14179aa80(void* arg1, void* arg2, void* arg3, uint32_t arg4, uint64_t arg5);

void FUN_14179c6b0(FunctionState_14179c6b0* function)
{
    uint64_t arg5 = function->unk08;
    uint32_t arg4 = function->unk18;
    void* arg2 = function->unk10;
    void* arg3 = &function->unk420;
    void* arg1 = function->unk00;
    FUN_14179aa80(arg1, arg2, arg3, arg4, arg5);
    function->unk18 = 0;
}
}   // namespace f4m_14179c6b0
