// src/f4staging/f4blk_1414f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1414fea90
namespace f4m_1414fea90 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpShape();
    uint16_t m_memSizeAndFlags;     // 0x08
    int16_t m_referenceCount;       // 0x0a
    char pad0c[4];
    uint16_t m_flags;               // 0x10
    char pad12[0x40 - 0x12];
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) throw()
        : hknpShape(flag)
    {
        if (flag.m_finishing)
            m_flags |= 4;
    }
    virtual ~hknpCompositeShape();
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag) throw()
        : hknpCompositeShape(flag)
    {
    }
    virtual ~hknpHeightFieldShape();
    char padh[0xf0 - 0x40];
};

class hknpCompressedHeightFieldShape : public hknpHeightFieldShape
{
public:
    hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag f) throw();
    virtual ~hknpCompressedHeightFieldShape();
    char padc[0x120 - 0xf0];
};

// src: PC_PDB_2019 0x1414fea90
hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag f) throw()
    : hknpHeightFieldShape(f)
{
}
}   // namespace f4m_1414fea90

// @f4 0x1414fead0
namespace f4m_1414fead0 {
struct Obj_1414fead0
{
    int FUN_1414fead0();
};

int Obj_1414fead0::FUN_1414fead0()
{
    return 0x120;
}
}   // namespace f4m_1414fead0

// @f4 0x1414feae0
namespace f4m_1414feae0 {
// Minimal view of the compressed height-field shape: only the fields read here.
typedef struct {
    char pad0[0xa0];
    int m_numColumns;                 // 0xa0
    int m_numRows;                    // 0xa4
    char pad1[0xf0 - 0xa8];
    const uint16_t* m_heights;        // 0xf0
    char pad2[0x114 - 0xf8];
    float m_offset;                   // 0x114
    float m_scale;                    // 0x118
} HeightFieldShapeView;

// src: PC_PDB_2019 0x1414feae0
float hknpCompressedHeightFieldShape_getHeightAt(
    const HeightFieldShapeView* self, int x, int z)
{
    int numColumns = self->m_numColumns;

    if (x < 0) x = 0;
    else if (x > numColumns) x = numColumns;

    int numRows = self->m_numRows;
    if (z < 0) z = 0;
    else if (z > numRows) z = numRows;

    int64_t index = ((int64_t)numColumns + 1) * (int64_t)z + (int64_t)x;
    uint16_t h = self->m_heights[index];
    return (float)h * self->m_scale + self->m_offset;
}
}   // namespace f4m_1414feae0

// @f4 0x1414feb50
namespace f4m_1414feb50 {
// src: PC_PDB_2019 0x1414feb50

namespace hkMath
{
    // Keeps value inside [min, max].
    template <typename T>
    inline T clamp(T value, T min, T max)
    {
        return (value < min) ? min : ((value > max) ? max : value);
    }
}

// The compressed height field, as much of it as the tag lookup reads.
struct hknpCompressedHeightFieldShape
{
    char            m_pad00[0xa0];  // +0x00
    int             m_numColumns;   // +0xa0
    int             m_numRows;      // +0xa4
    char            m_padA8[0x58];  // +0xa8
    unsigned short* m_shapeTags;    // +0x100
    unsigned int    m_numShapeTags; // +0x108
};

// Shape tag of the cell at the given column and row, clamped to the grid.
unsigned short hknpCompressedHeightFieldShape_getShapeTagAt(
    const hknpCompressedHeightFieldShape* shape, int x, int y)
{
    if (shape->m_numShapeTags == 0)
        return 0xffff;

    const int ix = hkMath::clamp(x, 0, shape->m_numColumns);
    const int iy = hkMath::clamp(y, 0, shape->m_numRows);

    return shape->m_shapeTags[ix + (shape->m_numColumns + 1) * iy];
}
}   // namespace f4m_1414feb50

// @f4 0x1414febb0
namespace f4m_1414febb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& n);
};

unsigned short* FUN_1414febb0(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut + reqNumInOut;
    void* result = object->unknown018(n);
    reqNumInOut = n / 2;
    return (unsigned short*)result;
}
}   // namespace f4m_1414febb0

// @f4 0x1414fec60
namespace f4m_1414fec60 {
// src: PC_PDB_2019 0x1414fec60

// Passed by value to the constructors of Havok objects that are being read
// from a file, so a constructor can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();

    unsigned int m_referenceCount;    // 0x08
    unsigned int m_memSizeAndFlags;   // 0x0c
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);

    unsigned short m_flags;           // 0x10
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding[0x30];    // up to m_edgeWeldingMap at 0x30
};

hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    // A loaded composite shape keeps its composite marker.
    if (flag.m_finishing)
        m_flags |= 4;
}
}   // namespace f4m_1414fec60

// @f4 0x1414fec90
namespace f4m_1414fec90 {
// src: PC_PDB_2019 0x1414fec90

class hkFinishLoadedObjectFlag { public: uint32_t value; };
class hknpShape {
public:
    virtual void shapeVtableAnchor();
    void* vtable;
    uint16_t flags;
    hknpShape(hkFinishLoadedObjectFlag flag);
};

class hknpCompositeShape : public hknpShape {
public:
    virtual void compositeVtableAnchor();
    inline hknpCompositeShape(hkFinishLoadedObjectFlag flag);
};

class hknpHeightFieldShape : public hknpCompositeShape {
public:
    virtual void heightFieldVtableAnchor();
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag);
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag) {
    if (flag.value) flags |= 4;
}

hknpHeightFieldShape::hknpHeightFieldShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag) {
}
}   // namespace f4m_1414fec90

// @f4 0x1414fece0
namespace f4m_1414fece0 {
struct Allocator {
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void Free(void* ptr, int size) {}
};

extern void* DAT_14382a4d0;
void FUN_14005e780(void*);
void FUN_14005e9e0(void*);
void FUN_1414d8570(void*);

struct Array {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    ~Array() throw() {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&DAT_14382a4d0)->Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    uint8_t pad0[0x30];
    unsigned char m30;
    uint8_t pad31[0x7f];
    unsigned char mb0;
    uint8_t padb1[0x3f];
    Array mf0;
    Array m100;
};

void FUN_1414fece0(Object* apArg1)
{
    apArg1->m100.~Array();
    apArg1->mf0.~Array();
    FUN_14005e9e0(&apArg1->mb0);
    FUN_14005e780(&apArg1->m30);
    FUN_1414d8570(apArg1);
}
}   // namespace f4m_1414fece0

// @f4 0x1414feda0
namespace f4m_1414feda0 {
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

void FUN_1414feda0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414feda0

// @f4 0x1414fedf0
namespace f4m_1414fedf0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1414fedf0
template <>
hkArray<unsigned short, hkContainerHeapAllocator>&
hkArray<unsigned short, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::get();
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, capacity * static_cast<int>(sizeof(unsigned short)));

        int numBytes = a.m_size * static_cast<int>(sizeof(unsigned short));
        m_data = static_cast<unsigned short*>(allocator.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(unsigned short));
    }

    const int count = a.m_size;
    m_size = count;
    unsigned short* dest = m_data;
    const unsigned short* source = a.m_data;
    for (int i = 0; i < count; ++i)
        dest[i] = source[i];
    return *this;
}
}   // namespace f4m_1414fedf0

// @f4 0x1414feec0
namespace f4m_1414feec0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414fece0(void* self);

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

hkObj* target_1414feec0(hkObj* self, uint32_t flags) {
    FUN_1414fece0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1414feec0

// @f4 0x1414fef20
namespace f4m_1414fef20 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414fef20 {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414fef20
template <>
void hkArrayBase<Elem_1414fef20>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414fef20)));
    }
    m_size = n;
}
}   // namespace f4m_1414fef20

// @f4 0x1414fefd0
namespace f4m_1414fefd0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1414fefd0
template <>
hkArrayBase<unsigned short>& hkArrayBase<unsigned short>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<unsigned short>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<unsigned short>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<unsigned short>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_1414fefd0
