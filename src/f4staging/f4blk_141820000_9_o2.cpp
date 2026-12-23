// src/f4staging/f4blk_141820000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141829c70
namespace f4m_141829c70 {
struct Object_141829c70
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_141829c70
{
    Object_141829c70* data;
    int32_t size;
    uint32_t flags;
};

extern void* DAT_14382a4c8;
extern __m128 DAT_143828670;
void FUN_1414d7200(void*,void*,int);

Object_141829c70* FUN_141829c70(EntryArray_141829c70* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4c8, (void*)array, 0x20);

    Object_141829c70* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = DAT_143828670;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141829c70

// @f4 0x141829ce0
namespace f4m_141829ce0 {
// src: PC_PDB_2019 0x141829ce0

class hkMemoryAllocator;

extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int numElem);
};

struct hkgpConvexHullImpl {
    struct SortedEdge {
        char data[0x18];
    };
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T> {
    T& expandOne() {
        if (this->m_size == (this->m_capacityAndFlags & 0x3FFFFFFF)) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, static_cast<int>(sizeof(T)));
        }
        return this->m_data[this->m_size++];
    }
};

template hkgpConvexHullImpl::SortedEdge&
hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::expandOne();
}   // namespace f4m_141829ce0

// @f4 0x141829d30
namespace f4m_141829d30 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSphere
{
    hkVector4f m_pos;
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141829d30
template <>
hkSphere& hkArray<hkSphere, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4c8, this, sizeof(hkSphere));
    return m_data[m_size++];
}
}   // namespace f4m_141829d30

// @f4 0x141829d80
namespace f4m_141829d80 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141829d80
template <>
hkVector4f& hkArray<hkVector4f, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4c8, this, sizeof(hkVector4f));
    return m_data[m_size++];
}
}   // namespace f4m_141829d80
