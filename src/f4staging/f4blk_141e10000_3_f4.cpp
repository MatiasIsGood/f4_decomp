// src/f4staging/f4blk_141e10000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141e133e0
namespace f4m_141e133e0 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct hkVec16 {
    uint8_t unk00[0x10];
};

class hkaAnimation {
public:
    virtual ~hkaAnimation();
    uint8_t unk08[0x30];
};

class hkaLosslessCompressedAnimation : public hkaAnimation {
public:
    hkPodArray<float> m_scalarValues;
    hkPodArray<uint32_t> m_scalarOffsets;
    hkPodArray<uint64_t> m_vecValues;
    hkPodArray<hkVec16> m_dynamicQuats;
    hkPodArray<hkVec16> m_staticQuats;
    hkPodArray<uint16_t> m_quatTypes;
    hkPodArray<float> m_dynamicFloats;
    hkPodArray<uint32_t> m_floatOffsets;
    hkPodArray<uint64_t> m_floatTracks;
    hkPodArray<float> m_staticFloats;
};

// src: PC_PDB_2019 0x141e133e0
template <class T>
void instantiateDestructor(T* p) {
    p->T::~T();
}
template void instantiateDestructor<hkaLosslessCompressedAnimation>(hkaLosslessCompressedAnimation*);
}   // namespace f4m_141e133e0

// @f4 0x141e13970
namespace f4m_141e13970 {
// src: PC_PDB_2019 0x141e13970

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkaPredictiveCompressedAnimation
{
public:
    hkaPredictiveCompressedAnimation(hkFinishLoadedObjectFlag flag);
};

void finishLoadedObjecthkaPredictiveCompressedAnimation(void* p, bool finishing)
{
    if (p)
        new (p) hkaPredictiveCompressedAnimation(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace f4m_141e13970

// @f4 0x141e13cf0
namespace f4m_141e13cf0 {
extern const float DAT_142e99d98;  // interior-triangle angle threshold

template <class T> struct hkArrayStorage
{
	hkArrayStorage() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hknpCompressedMeshShapeCinfo
{
public:
	uint64_t unk00;                    // 00
	uint32_t m_userData;               // 08
	bool m_mergeCoplanarTriangles;     // 0C
	uint8_t pad0D[3];
	float m_coplanarityTolerance;      // 10
	bool m_flagInteriorTriangles;      // 14
	uint8_t pad15[0xC];
	bool m_optimizeForSpeed;           // 21
};

class hknpCompositeShape
{
public:
	hknpCompositeShape();
	virtual ~hknpCompositeShape();
	uint64_t unk08;          // 08
	uint16_t m_flags;        // 10
	uint16_t pad12;
	uint32_t m_userData;     // 14
	uint8_t unk18[0x48];
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hknpCompressedMeshShape(const hknpCompressedMeshShapeCinfo& cInfo);
	virtual ~hknpCompressedMeshShape();
	void optimizeForSpeed(bool b);

protected:
	void buildInternalData(const hknpCompressedMeshShapeCinfo& cInfo);
	void mergeCoplanarTriangles(float tolerance);
	void flagInteriorTriangles(float angle);
	void computeRuntimeInfo();

public:
	void* m_data;                          // 60
	hkArrayStorage<uint32_t> m_array68;    // 68
	int m_int78;                           // 78
	hkArrayStorage<uint32_t> m_array80;    // 80
	int m_int90;                           // 90
};

// src: PC_PDB_2019 0x141e13cf0
hknpCompressedMeshShape::hknpCompressedMeshShape(const hknpCompressedMeshShapeCinfo& cInfo) : m_data(0), m_int78(0), m_int90(0)
{
	m_flags |= 0x200;
	m_userData = cInfo.m_userData;
	buildInternalData(cInfo);
	if (cInfo.m_mergeCoplanarTriangles)
		mergeCoplanarTriangles(cInfo.m_coplanarityTolerance);
	if (cInfo.m_flagInteriorTriangles)
		flagInteriorTriangles(DAT_142e99d98);
	if (cInfo.m_optimizeForSpeed)
		optimizeForSpeed(true);
	computeRuntimeInfo();
}
}   // namespace f4m_141e13cf0

// @f4 0x141e13dc0
namespace f4m_141e13dc0 {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hknpShape {
public:
    hknpShape(hkFinishLoadedObjectFlag f);
    virtual ~hknpShape();

    void* m_pad[1];       // +0x08
    short m_flags;        // +0x10
    short m_pad2;         // +0x12
};

class hknpCompositeShape : public hknpShape {
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag f) : hknpShape(f)
    {
        if (f.m_finishing)
            m_flags |= 4;
    }
    virtual ~hknpCompositeShape();
};

class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    hknpCompressedMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpCompressedMeshShape();

    void FUN_14157ff90();
};

// src: PC_PDB_2019 0x141e13dc0
hknpCompressedMeshShape::hknpCompressedMeshShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
    if (flag.m_finishing)
        FUN_14157ff90();
}
}   // namespace f4m_141e13dc0

// @f4 0x141e13e10
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141e13e10 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;    // +00
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A map from keys to small values, stored compactly.  src: PC_PDB_2019 (class name)
template <class T>
class hknpSparseCompactMap {
public:
    // src: PC_PDB_2019 (bound name)
    ~hknpSparseCompactMap();
    unsigned char pad00[0x28];
};
// The base of every physics shape.  src: modding community (Buffout 4 PDB)
class hknpShape : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpShape();
    unsigned char pad10[0x20];
};
// A shape made of child shapes.  src: modding community (Buffout 4 PDB); fields not needed here
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;    // +30
    unsigned char pad58[0x8];
};
// A bit array.  src: modding community (Havok headers)
class hkBitField {
public:
    hkArray<unsigned int> m_words;    // +00
    int m_numBits;                    // +10
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
};
// A mesh shape stored in compressed form.  src: PC_PDB_2019 0x141e13e10 (class, field names and types)
class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpCompressedMeshShape();

    hknpCompressedMeshShapeData* m_data;    // +60
    hkBitField m_quadIsFlat;                // +68
    hkBitField m_triangleIsInterior;        // +80
    int m_numTriangles;                     // +98
    int m_numConvexShapes;                  // +9C
};

// Releases the mesh data; the members free their memory.  src: PC_PDB_2019 0x141e13e10
hknpCompressedMeshShape::~hknpCompressedMeshShape()
{
    if (m_data) {
        m_data->removeReference();
        m_data = 0;
    }
}
}   // namespace f4m_141e13e10
#pragma pop_macro("HK_FORCE_INLINE")
