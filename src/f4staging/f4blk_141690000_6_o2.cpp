// src/f4staging/f4blk_141690000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x141696970
namespace f4m_141696970 {
struct Owner_141696970 {
    uint8_t unk00[0x20];
    uint32_t unk20;
};

struct Result_141696970 {
    uint32_t value;
};

void FUN_1416945d0(Owner_141696970* owner, uint32_t* found, uint32_t key, uint8_t flag, uint32_t arg1, uint32_t arg2);
void FUN_14168f090(Owner_141696970* owner);

Result_141696970* FUN_141696970(Owner_141696970* owner, Result_141696970* result, uint32_t flags, uint32_t arg1, uint32_t arg2)
{
    uint32_t found;
    FUN_1416945d0(owner, &found, owner->unk20, (uint8_t)(flags & 1), arg1, arg2);
    if (found)
    {
        result->value = 1;
        return result;
    }
    if (flags & 2)
        FUN_14168f090(owner);
    result->value = 0;
    return result;
}
}   // namespace f4m_141696970

// @f4 0x141696a00
namespace f4m_141696a00 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

struct RecordBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint32_t unk10;
};

void FUN_141696a00(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t records = static_cast<uint32_t>(count & 0x3fffffff);
        uint32_t bytes = records * 3 * 16;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->unk10 = 0;
}
}   // namespace f4m_141696a00

// @f4 0x141696ad0
namespace f4m_141696ad0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141696ad0(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141696ad0

// @f4 0x141696b30
namespace f4m_141696b30 {
// The plain layout of an hkArrayBase: the heap block, the element count and the
// capacity with its flag bits packed into the top two.  src: RTTI
// (hkContainerHeapAllocator::Allocator vtable at DAT_14382a4d0).
struct hkArrayLayout {
    void* data;                 // 0x00
    int32_t size;               // 0x08
    int32_t capacityAndFlags;   // 0x0c
};

extern unsigned char DAT_14382a4d0[];

// Grow the block of an hkArray through its allocator; result is 1 when the
// block was reallocated.  src: reasoned name
extern "C" uint32_t* FUN_1414d7140(uint32_t* result, void* allocator, hkArrayLayout* array, int32_t count, int32_t itemSize);

// Make room for count items of 24 bytes, doubling the capacity when possible.
// result is 0 when the array was already large enough.  src: reasoned name
uint32_t* hkArrayBase_Reserve24(hkArrayLayout* array, uint32_t* result, int32_t count)
{
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t grown = capacity * 2;
        if (count < grown)
            count = grown;
        FUN_1414d7140(result, DAT_14382a4d0, array, count, 0x18);
    } else {
        *result = 0;
    }
    return result;
}
}   // namespace f4m_141696b30

// @f4 0x141696b90
namespace f4m_141696b90 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hkcdDynamicTree {
public:
    // class key unknown (no RTTI)
    struct CodecRawUint {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, n, sizeof(hkcdDynamicTree::CodecRawUint));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141696b90

// @f4 0x141696be0
namespace f4m_141696be0 {
void FUN_141696c00(void* object, void* result, int count);

// src: reasoned; FUN_141696c00 with the count doubled, returning the result pointer. Name unknown.
void* FUN_141696be0(void* object, void* result, int count)
{
    FUN_141696c00(object, result, count * 2);
    return result;
}
}   // namespace f4m_141696be0

// @f4 0x141696c00
namespace f4m_141696c00 {
// Havok collision: grows the node storage of a dynamic AABB tree and links the new nodes into the free list.

// src: Havok (class name)
struct hkResult {
    enum {
        HK_SUCCESS = 0,  // src: Havok
        HK_FAILURE = 1   // src: Havok
    };

    hkResult(int result) : m_enum(result) {}
    bool isSuccess() const { return m_enum == HK_SUCCESS; }

    int m_enum;
};

// src: Havok (class name)
class hkMemoryAllocator;

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 (symbol name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// Fills numBytes bytes at dst with value.
void FUN_1416550c0(void* dst, int value, int numBytes);

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int index) { return m_data[index]; }

    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int doubled = capacity * 2;
            const int newCapacity = n < doubled ? doubled : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, newCapacity, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    T* expandBy(int n)
    {
        const int oldSize = m_size;
        const int newSize = oldSize + n;
        const int capacity = getCapacity();
        if (capacity < newSize) {
            const int doubled = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize < doubled ? doubled : newSize, sizeof(T));
        }
        m_size += n;
        return m_data + oldSize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree {
    // src: Havok (class name)
    struct AnisotropicMetric {
    };

    // src: Havok (class name)
    struct CodecRawUint {
        typedef uint32_t Index;

        // One node of the tree; while the node is free its first word links to the next free node.
        struct Node {
            Index m_nextFree;  // src: reasoned name
            uint32_t unk04;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
        };
    };

    // src: Havok (class name)
    template <int Unknown, class Metric, class Codec>
    struct DynamicStorage {
        typedef typename Codec::Node Node;
        typedef typename Codec::Index Index;

        hkResult reserveNodes(int numNodes);

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        Index m_firstFree;
    };

    // src: PC_PDB_2019 0x141696c00
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, CodecRawUint>::reserveNodes(int numNodes)
    {
        if (numNodes) {
            const int firstNew = m_nodes.getSize() < 1 ? 1 : m_nodes.getSize();
            if (!m_nodes.reserve(m_nodes.getSize() + numNodes + 1).isSuccess()) {
                return hkResult(hkResult::HK_FAILURE);
            }
            const int oldSize = m_nodes.getSize();
            Node* newNodes = m_nodes.expandBy(m_nodes.getCapacity() - oldSize);
            FUN_1416550c0(newNodes, 0, (m_nodes.getSize() - oldSize) * sizeof(Node));
            const int last = m_nodes.getSize() - 1;
            for (int i = firstNew; i <= last; ++i) {
                m_nodes[i].m_nextFree = i < last ? Index(i + 1) : m_firstFree;
            }
            m_firstFree = firstNew;
        }
        return hkResult(hkResult::HK_SUCCESS);
    }
}
}   // namespace f4m_141696c00

// @f4 0x141696db0
namespace f4m_141696db0 {
// Havok heap allocator tag; carries no state.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
};

// Growable array header: data pointer, element count, capacity with flags.  // src: PDB 1.10.155
template <typename T, typename Allocator>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArray<unsigned int, hkContainerHeapAllocator>::swap  // src: PDB 1.10.155
void FUN_141696db0(hkArray<unsigned int, hkContainerHeapAllocator>* self,
                   hkArray<unsigned int, hkContainerHeapAllocator>* a)
{
    unsigned int* data = self->m_data;
    self->m_data = a->m_data;
    a->m_data = data;

    int size = self->m_size;
    self->m_size = a->m_size;
    a->m_size = size;

    int capacityAndFlags = self->m_capacityAndFlags;
    self->m_capacityAndFlags = a->m_capacityAndFlags;
    a->m_capacityAndFlags = capacityAndFlags;
}
}   // namespace f4m_141696db0

// @f4 0x141696de0
namespace f4m_141696de0 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void FUN_141696de0(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141696de0

// @f4 0x141696e10
namespace f4m_141696e10 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void FUN_141696e10(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141696e10

// @f4 0x141696e40
namespace f4m_141696e40 {
uint64_t FUN_141696c00(uint64_t, uint64_t, uint64_t);

int64_t FUN_141696e40(int64_t *argument1,int *argument2)



{

  int value1;

  int64_t value2;

  int *value3;

  uint8_t auStackX_8 [8];

  

  if ((int)argument1[2] == 0) {

    value3 = (int *)FUN_141696c00((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(1));

    value1 = *value3;

    *argument2 = value1;

    if (value1 != 0) {

      return 0;

    }

  }

  else {

    *argument2 = 0;

  }

  value2 = argument1[2];

  *(uint32_t *)(argument1 + 2) = *(uint32_t *)(*argument1 + (int64_t)(int)value2 * 0x30);

  return (int64_t)(int)value2;

}
}   // namespace f4m_141696e40

// @f4 0x141696eb0
namespace f4m_141696eb0 {
// The Havok heap allocator used by the arrays below.
class Unknown14382a4d0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void BufFree(void* data, int numBytes);
};

extern Unknown14382a4d0 DAT_14382a4d0;

inline Unknown14382a4d0& GetArrayAllocator()
{
    return DAT_14382a4d0;
}

struct Unknown141696eb0Result {
    int value;
};

// An array of 4-byte items: data, size, capacity with flags in the top bits.
struct Unknown141696eb0Inner {
    Unknown141696eb0Inner() : data(nullptr), size(0), capacityAndFlags(0x80000000) {}
    ~Unknown141696eb0Inner()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            GetArrayAllocator().BufFree(data, (capacityAndFlags & 0x3fffffff) * 4);
        }
        data = nullptr;
        capacityAndFlags = 0x80000000;
    }

    int* data;
    int size;
    int capacityAndFlags;
};

// A 0x40-byte element whose first member is an inner array.
struct Unknown141696eb0Item {
    Unknown141696eb0Inner unk00;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void FUN_1414d7140(Unknown141696eb0Result* result, Unknown14382a4d0* allocator, void* array, int capacity, int itemSize);

// An array of 0x40-byte items.
class Unknown141696eb0 {
public:
    Unknown141696eb0Item* data;
    int size;
    int capacityAndFlags;

    Unknown141696eb0Result* FUN_141696eb0(Unknown141696eb0Result* result, int newSize);
};

__forceinline void DestroyItems(Unknown141696eb0Item* items, int count)
{
    for (int i = count - 1; i >= 0; i--) {
        items[i].~Unknown141696eb0Item();
    }
}

__forceinline void ConstructItems(Unknown141696eb0Item* items, int count)
{
    for (int i = 0; i < count; i++) {
        new (items + i) Unknown141696eb0Item();
    }
}

// Grows the storage if needed, destroys the items past the new size and builds the new ones.
Unknown141696eb0Result* Unknown141696eb0::FUN_141696eb0(Unknown141696eb0Result* result, int newSize)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize) {
        int doubled = capacity * 2;
        FUN_1414d7140(result, &DAT_14382a4d0, this, newSize < doubled ? doubled : newSize, 0x40);
        if (result->value != 0) {
            return result;
        }
    } else {
        result->value = 0;
    }
    DestroyItems(data + newSize, size - newSize);
    ConstructItems(data + size, newSize - size);
    size = newSize;
    return result;
}
}   // namespace f4m_141696eb0
