// src/f4staging/f4blk_141f90000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f947f0
namespace f4m_141f947f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

extern hkMemoryAllocator DAT_14382a4d0;  // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (hkArray<T, Allocator>, reduced)
template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }

    void reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int cap2 = 2 * getCapacity();
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    void setSize(int n)
    {
        reserve(Allocator::get(), n);
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkReferencedObject)
class hkReferencedObject
{
public:
    hkReferencedObject() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
    virtual ~hkReferencedObject();

    short m_referenceCount;             // 08
    unsigned short m_memSizeAndFlags;   // 0a
};

// src: PC_PDB_2019 (hknpVehicleData, reduced)
class hknpVehicleData : public hkReferencedObject
{
public:
    float m_gravity[4];    // 10 hkVector4f
    char m_numWheels;      // 20
};

struct hknpTyremarkPoint;

// src: PC_PDB_2019 (hknpTyremarksWheel)
class hknpTyremarksWheel : public hkReferencedObject
{
public:
    static void* operator new(size_t numBytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes);
    }
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    hknpTyremarksWheel();

    void setNumPoints(int num_points);

    int m_currentPosition;                                                    // 10
    int m_numPoints;                                                          // 14
    hkArray<hknpTyremarkPoint, hkContainerHeapAllocator> m_tyremarkPoints;    // 18
};

// src: PC_PDB_2019 (hknpTyremarksInfo, Havok/Physics/Physics/Extensions/Vehicle/TyreMarks/hknpTyremarksInfo.cpp)
class hknpTyremarksInfo : public hkReferencedObject
{
public:
    hknpTyremarksInfo(const hknpVehicleData& data, int num_points);
    virtual ~hknpTyremarksInfo();

    float m_minTyremarkEnergy;                                                  // 10
    float m_maxTyremarkEnergy;                                                  // 14
    hkArray<hknpTyremarksWheel*, hkContainerHeapAllocator> m_tyremarksWheel;    // 18
};

// src: PC_PDB_2019 0x141f947f0
// One tyre-mark track per wheel of the vehicle, each holding num_points points.
hknpTyremarksInfo::hknpTyremarksInfo(const hknpVehicleData& data, int num_points)
{
    m_minTyremarkEnergy = 0.0f;
    m_maxTyremarkEnergy = 0.0f;

    m_tyremarksWheel.setSize(data.m_numWheels);

    for (int i = 0; i < m_tyremarksWheel.getSize(); i++) {
        hknpTyremarksWheel* tyremarksWheel = new hknpTyremarksWheel();
        tyremarksWheel->setNumPoints(num_points);
        m_tyremarksWheel[i] = tyremarksWheel;
    }
}
}   // namespace f4m_141f947f0

// @f4 0x141f948f0
namespace f4m_141f948f0 {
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
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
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
    void clearAndDeallocate();
    __forceinline ~hkArray() {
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
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
class hknpTyremarksWheel : public hkReferencedObject {};
class hknpTyremarksInfo : public hkReferencedObject {
public:
    virtual ~hknpTyremarksInfo();
    uint32_t m_minTyremarkEnergy;   // 10
    uint32_t m_maxTyremarkEnergy;   // 14
    hkArray<hknpTyremarksWheel*, hkContainerHeapAllocator> m_tyremarksWheel;   // 18
};

// src: PC_PDB_2019 0x141f948f0
hknpTyremarksInfo::~hknpTyremarksInfo() {
    for (int i = 0; i < m_tyremarksWheel.m_size; i++)
        m_tyremarksWheel.m_data[i]->removeReference();
}
}   // namespace f4m_141f948f0
