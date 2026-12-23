// src/f4staging/f4blk_141f90000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f9e0a0
namespace f4m_141f9e0a0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator DAT_14382a4d0;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return DAT_14382a4d0; }

struct hkElem16 { char b[16]; };

template <class T>
struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkaReferenceFrame : public hkReferencedObject
{
public:
    char m_pad[0x38];
};

class hkaParameterizedReferenceFrame : public hkaReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame();
    hkArray<hkElem16> m_parameters;
};

class hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    float m_topAngle;
    float m_radius;
};

// src: PC_PDB_2019 0x141f9e0a0
hkaParameterizedReferenceFrame::~hkaParameterizedReferenceFrame()
{
}
}   // namespace f4m_141f9e0a0

// @f4 0x141f9e2d0
namespace f4m_141f9e2d0 {
// src: PC_PDB_2019 0x141f9e2d0
// hkaAngularReferenceFrame's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return DAT_14382a4d0;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Element141f9e2d0
{
    uint8_t unk00[0x10];
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkaParameterizedReferenceFrame : public hkReferencedObject
{
public:
    virtual ~hkaParameterizedReferenceFrame() {}

    uint8_t unk10[0x48 - 0x10];
    hkArray<Element141f9e2d0, hkContainerHeapAllocator> m_array;
};

class __declspec(novtable) hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaAngularReferenceFrame() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkaAngularReferenceFrame) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141f9e2d0(unsigned int auiFlags);

    uint8_t unk58[0x70 - 0x58];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkaAngularReferenceFrame::FUN_141f9e2d0(unsigned int auiFlags)
{
    this->hkaAngularReferenceFrame::~hkaAngularReferenceFrame();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141f9e2d0

// @f4 0x141f9e460
namespace f4m_141f9e460 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject { public: uint16_t m_memSizeAndFlags; uint16_t m_referenceCount; uint32_t pad0c; };
class hkaAnimationPreviewColorContainer : public hkReferencedObject {
public:
    virtual ~hkaAnimationPreviewColorContainer();
    hkArray<unsigned, hkContainerHeapAllocator> m_previewColor;   // 10
};

// src: PC_PDB_2019 0x141f9e460
hkaAnimationPreviewColorContainer::~hkaAnimationPreviewColorContainer() {
}
}   // namespace f4m_141f9e460
