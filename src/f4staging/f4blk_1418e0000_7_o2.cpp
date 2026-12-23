// src/f4staging/f4blk_1418e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418e7000
namespace f4m_1418e7000 {
struct Entry_1418e7000 { unsigned char unknown[4]; int key; };

bool FUN_1418e7000(const Entry_1418e7000* left, const Entry_1418e7000* right)
{
    return right->key < left->key;
}
}   // namespace f4m_1418e7000

// @f4 0x1418e7010
namespace f4m_1418e7010 {
// src: PC_PDB_2019 0x1418e7010
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkTaskGraph { public: struct TaskIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator DAT_14382a4d0;

template<>
void hkArray<hkHandle<unsigned short, 65535u, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned short, 65535u, hkTaskGraph::TaskIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkHandle<unsigned short, 65535u, hkTaskGraph::TaskIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace f4m_1418e7010

// @f4 0x1418e7070
namespace f4m_1418e7070 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418e7070 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418e7070 {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418e7070
template <>
hkResult hkArray<Elem_1418e7070, Alloc_1418e7070>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418e7070::get(), this, newCap, static_cast<int>(sizeof(Elem_1418e7070)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418e7070

// @f4 0x1418e70f0
namespace f4m_1418e70f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418e70f0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418e70f0 {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418e70f0
template <>
void hkArray<Elem_1418e70f0, Alloc_1418e70f0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418e70f0::get(), this, newCap, static_cast<int>(sizeof(Elem_1418e70f0)));
    }
    m_size = n;
}
}   // namespace f4m_1418e70f0

// @f4 0x1418e7150
namespace f4m_1418e7150 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418e7150 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418e7150 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418e7150
template <>
void hkArray<Elem_1418e7150, Alloc_1418e7150>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418e7150::get(), this, newCap, static_cast<int>(sizeof(Elem_1418e7150)));
    }
    m_size = n;
}
}   // namespace f4m_1418e7150

// @f4 0x1418e71b0
namespace f4m_1418e71b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418e71b0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418e71b0 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418e71b0
template <>
void hkArray<Elem_1418e71b0, Alloc_1418e71b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418e71b0::get(), this, newCap, static_cast<int>(sizeof(Elem_1418e71b0)));
    }
    m_size = n;
}
}   // namespace f4m_1418e71b0

// @f4 0x1418e7210
namespace f4m_1418e7210 {
void FUN_1418e7210(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1418e7210

// @f4 0x1418e7240
namespace f4m_1418e7240 {
void FUN_1418e7240(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1418e7240

// @f4 0x1418e7270
namespace f4m_1418e7270 {
// src: PC_PDB_2019 0x1418e7270  hkTask* hkRefPtr<hkTask>::val() const
struct FUN_1418e7270
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_1418e7270::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1418e7270

// @f4 0x1418e7280
namespace f4m_1418e7280 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_1418e7280(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace f4m_1418e7280

// @f4 0x1418e7290
namespace f4m_1418e7290 {
// src: PC_PDB_2019 0x1418e7290
//
// hkSemaphore::hkSemaphore: a spin-counted semaphore is a Win32 semaphore with
// the requested counts and no name, so the handle is all it keeps.

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreW(void* lpSemaphoreAttributes, long lInitialCount,
                                                               long lMaximumCount, const wchar_t* lpName);

class hkSemaphore
{
public:
	hkSemaphore(int initialCount, int maxCount, int numSpinIterations);

	void* m_semaphore;   // +0
};

hkSemaphore::hkSemaphore(int initialCount, int maxCount, int numSpinIterations)
{
	m_semaphore = CreateSemaphoreW(NULL, initialCount, maxCount, NULL);
}
}   // namespace f4m_1418e7290

// @f4 0x1418e72c0
namespace f4m_1418e72c0 {
// src: PC_PDB_2019 0x1418e72c0

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

class hkSemaphore
{
public:
    ~hkSemaphore();

private:
    void* m_handle;
};

hkSemaphore::~hkSemaphore()
{
    CloseHandle(m_handle);
}
}   // namespace f4m_1418e72c0

// @f4 0x1418e72d0
namespace f4m_1418e72d0 {
void FUN_1418e72d0(void** handleHolder)
{
    WaitForSingleObject(*handleHolder, INFINITE);
}
}   // namespace f4m_1418e72d0

// @f4 0x1418e72f0
namespace f4m_1418e72f0 {
// src: PC_PDB_2019 0x1418e72f0
// hkSemaphore::release

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

class hkSemaphore
{
public:
    void release(int count);

private:
    void* m_semaphore;      // 0x00
};

void hkSemaphore::release(int count)
{
    ReleaseSemaphore(m_semaphore, count, 0);
}
}   // namespace f4m_1418e72f0

// @f4 0x1418e7310
namespace f4m_1418e7310 {
void FUN_1418e72d0();

void FUN_1418e7310(void)
{
    FUN_1418e72d0();
    return;
}
}   // namespace f4m_1418e7310

// @f4 0x1418e7320
namespace f4m_1418e7320 {
void FUN_1418e72f0();

void FUN_1418e7320(void)
{
    FUN_1418e72f0();
    return;
}
}   // namespace f4m_1418e7320

// @f4 0x1418e7330
namespace f4m_1418e7330 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_1418e7330(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1418e7330

// @f4 0x1418e7360
namespace f4m_1418e7360 {
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 FUN_1418e7360(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}
}   // namespace f4m_1418e7360

// @f4 0x1418e7380
namespace f4m_1418e7380 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }
    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount) throw();
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    char data[0x28];
};

struct hkCounts_1418e7380
{
    int size;
    int capacityAndFlags;
    hkCounts_1418e7380() throw() : size(0), capacityAndFlags(0x80000000) {}
};

struct hkArrayEmpty_1418e7380
{
    void* data;
    hkCounts_1418e7380 counts;
    hkArrayEmpty_1418e7380() throw() : data(0) {}
};

struct hkReferencedObjectHeader_1418e7380
{
    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
    hkReferencedObjectHeader_1418e7380() throw() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
};

class hkDebugDisplay : public hkReferencedObjectHeader_1418e7380
{
public:
    // src: PC_PDB_2019 0x1418e7380
    hkDebugDisplay() throw();
    virtual ~hkDebugDisplay();

    char pad0c[4];
    hkArrayEmpty_1418e7380 m_debugDisplayHandlers;     // 0x10
    hkCriticalSection* m_arrayLock;                    // 0x20
};

hkDebugDisplay::hkDebugDisplay() throw()
{
    m_arrayLock = new hkCriticalSection(1000);
}
}   // namespace f4m_1418e7380

// @f4 0x1418e7410
namespace f4m_1418e7410 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd3e78[];
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_1418e7410(Object* apArg1)
{
    void* value = apArg1->m20;
    apArg1->m0 = DAT_142dd3e78;
    if (value != 0)
    {
        DeleteCriticalSection(value);
        Object2* result2 = TlsGetValue(DAT_145b02960);
        result2->m58->vf2(value, 0x28);
    }
    int value5 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value5 >= 0)
    {
        ((Object4*)DAT_14382a4d0)->vf4(apArg1->m10, (value5 & 0x3fffffff) * 8);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418e7410

// @f4 0x1418e74b0
namespace f4m_1418e74b0 {
// src: PC_PDB_2019 0x1418e74b0
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

template <class T> class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
    void pushBack(const T& e)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(T));
        m_data[m_size++] = e;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(&m_section); }
    void leave() { LeaveCriticalSection(&m_section); }
    char m_section[0x28];
};

class hkDebugDisplayHandler;

class hkDebugDisplay
{
public:
    void addDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay);
    char pad[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers; // 0x10
    hkCriticalSection* m_arrayLock;                         // 0x20
};

void hkDebugDisplay::addDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay)
{
    m_arrayLock->enter();
    m_debugDisplayHandlers.pushBack(debugDisplay);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e74b0

// @f4 0x1418e7530
namespace f4m_1418e7530 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler;

// Havok 2014.1 hkDebugDisplay.h
class hkDebugDisplay : public hkReferencedObject, public hkSingleton<hkDebugDisplay>
{
    friend class hkSingleton<hkDebugDisplay>;

public:
    void removeDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay);

protected:
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    mutable class hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e7530
void hkDebugDisplay::removeDebugDisplayHandler(hkDebugDisplayHandler* debugDisplay)
{
    m_arrayLock->enter();
    int index = m_debugDisplayHandlers.indexOf(debugDisplay);
    if (index >= 0)
    {
        m_debugDisplayHandlers.removeAt(index);
    }
    m_arrayLock->leave();
}
}   // namespace f4m_1418e7530

// @f4 0x1418e75c0
namespace f4m_1418e75c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void FUN_1418e75c0(int64_t argument1)
{
  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 0x20)));
  *(uint32_t *)(argument1 + 0x18) = 0;
                     LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 0x20)));
  return;
}
}   // namespace f4m_1418e75c0

// @f4 0x1418e75f0
namespace f4m_1418e75f0 {
struct CRITICAL_SECTION_STUB;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STUB* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STUB* cs);

class hkResult
{
public:
    hkResult() {}
    int m_enum;
};

class hkCriticalSection;
class hkDisplayGeometry;

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkTransformf
{
    char pad[0x40];
};

class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual hkResult addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, int flags);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);

    hkDebugDisplayHandler** m_data;     // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1c
    hkCriticalSection* m_arrayLock;     // 0x20
};

// src: PC_PDB_2019 0x1418e75f0
void hkDebugDisplay::addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint)
{
    EnterCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
    for (int i = 0; i < m_size; ++i)
        m_data[i]->addGeometry(geometries, transform, id, tag, shapeIdHint, 0);
    LeaveCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
}
}   // namespace f4m_1418e75f0

// @f4 0x1418e76b0
namespace f4m_1418e76b0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

class hkDisplayGeometry;
class hkCriticalSection;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}
    virtual void padSlot1() {}
    virtual hkResult addGeometry(hkDisplayGeometry* geometry, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint) = 0;
};

struct hkDebugDisplayHandlerArray
{
    hkDebugDisplayHandler** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void* m_vtable;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    int32_t m_pad0C;
    hkDebugDisplayHandlerArray m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;

    void addGeometry(hkDisplayGeometry* geometry, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
};

// src: PC_PDB_2019 0x1418e76b0
void hkDebugDisplay::addGeometry(hkDisplayGeometry* geometry, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint)
{
    EnterCriticalSection(m_arrayLock);
    for (int i = 0; i < m_debugDisplayHandlers.m_size; ++i)
    {
        m_debugDisplayHandlers.m_data[i]->addGeometry(geometry, id, tag, shapeIdHint);
    }
    LeaveCriticalSection(m_arrayLock);
}
}   // namespace f4m_1418e76b0

// @f4 0x1418e7750
namespace f4m_1418e7750 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, void*, void*, void*, int, void*);
};

struct StackObj70
{
};

extern "C" void* DAT_142c17530;
extern "C" void* DAT_142c17538;

void FUN_1418e7750(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5, void* apArg6)
{
    ((void (__stdcall *)(void*))DAT_142c17538)(apArg1->m20);
    int i = 0;
    if (apArg1->m18 > i)
    {
        StackObj70 tmp;
        intptr_t offset = 0;
        do
        {
            Object2* sub = (Object2*)(*(void**)((uint8_t*)apArg1->m10 + offset));
            sub->vf3(&tmp, apArg2, apArg3, apArg4, apArg5, apArg6);
            ++i;
            offset += 8;
        } while (i < apArg1->m18);
    }
    ((void (__stdcall *)(void*))DAT_142c17530)(apArg1->m20);
}
}   // namespace f4m_1418e7750

// @f4 0x1418e7810
namespace f4m_1418e7810 {
// src: PC_PDB_2019 0x1418e7810
// Havok's hkDebugDisplay::setGeometryPickable: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkBool
{
public:
    char m_bool;
};

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual hkResult setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::setGeometryPickable(hkBool a0, unsigned __int64 a1, int a2)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->setGeometryPickable(a0, a1, a2);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e7810

// @f4 0x1418e78a0
namespace f4m_1418e78a0 {
struct CRITICAL_SECTION_STUB;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STUB* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STUB* cs);

class hkResult
{
public:
    hkResult() {}
    int m_enum;
};


class hkCriticalSection;
class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual hkResult setGeometryColor(unsigned int color, unsigned __int64 id, int tag);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void setGeometryColor(unsigned int color, unsigned __int64 id, int tag);

    hkDebugDisplayHandler** m_data;     // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1c
    hkCriticalSection* m_arrayLock;     // 0x20
};

// src: PC_PDB_2019 0x1418e78a0
void hkDebugDisplay::setGeometryColor(unsigned int color, unsigned __int64 id, int tag)
{
    EnterCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
    for (int i = 0; i < m_size; ++i)
        m_data[i]->setGeometryColor(color, id, tag);
    LeaveCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
}
}   // namespace f4m_1418e78a0

// @f4 0x1418e7940
namespace f4m_1418e7940 {
// src: PC_PDB_2019 0x1418e7940
// Havok's hkDebugDisplay::updateGeometry: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkTransformf;

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual hkResult updateGeometry(hkTransformf const& transform, unsigned __int64 id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void updateGeometry(hkTransformf const& transform, unsigned __int64 id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::updateGeometry(hkTransformf const& a0, unsigned __int64 a1, int a2)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->updateGeometry(a0, a1, a2);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e7940

// @f4 0x1418e79e0
namespace f4m_1418e79e0 {
// src: PC_PDB_2019 0x1418e79e0
// Havok's hkDebugDisplay::updateGeometry: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkMatrix4f;

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual hkResult updateGeometry(hkMatrix4f const& transform, unsigned __int64 id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void updateGeometry(hkMatrix4f const& transform, unsigned __int64 id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::updateGeometry(hkMatrix4f const& a0, unsigned __int64 a1, int a2)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->updateGeometry(a0, a1, a2);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e79e0

// @f4 0x1418e7a80
namespace f4m_1418e7a80 {
// src: PC_PDB_2019 0x1418e7a80
// Havok's hkDebugDisplay::updateGeometry: under the handler-array lock, forwards the geometry update to every
// registered debug display handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkQsTransformf;

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    hkResult updateGeometry(const hkQsTransformf& transform, unsigned __int64 id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void updateGeometry(const hkQsTransformf& transform, unsigned __int64 id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::updateGeometry(const hkQsTransformf& transform, unsigned __int64 id, int tag)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->updateGeometry(transform, id, tag);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e7a80

// @f4 0x1418e7b10
namespace f4m_1418e7b10 {
// src: PC_PDB_2019 0x1418e7b10
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection((_RTL_CRITICAL_SECTION*)m_section); }
    void leave() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)m_section); }
    char m_section[0x28];
};

struct hkResult { int m_enum; };
class hkMatrix4f;

class hkDebugDisplayHandler
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10();
    virtual hkResult skinGeometry(unsigned __int64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag);
};

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
};

class hkDebugDisplay
{
public:
    void skinGeometry(unsigned __int64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag);
    char pad00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers; // +0x10
    hkCriticalSection* m_debugDisplayCriticalSection;       // +0x20
};

void hkDebugDisplay::skinGeometry(unsigned __int64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag)
{
    m_debugDisplayCriticalSection->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->skinGeometry(ids, numIds, poseModel, numPoseModel, worldFromModel, tag);
    m_debugDisplayCriticalSection->leave();
}
}   // namespace f4m_1418e7b10

// @f4 0x1418e7bf0
namespace f4m_1418e7bf0 {
// src: PC_PDB_2019 0x1418e7bf0
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection((_RTL_CRITICAL_SECTION*)m_section); }
    void leave() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)m_section); }
    char m_section[0x28];
};

struct hkResult { int m_enum; };
class hkQsTransformf;

class hkDebugDisplayHandler
{
public:
    hkResult skinGeometry(unsigned __int64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag);
};

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
};

class hkDebugDisplay
{
public:
    void skinGeometry(unsigned __int64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag);
    char pad00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers; // +0x10
    hkCriticalSection* m_debugDisplayCriticalSection;       // +0x20
};

void hkDebugDisplay::skinGeometry(unsigned __int64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag)
{
    m_debugDisplayCriticalSection->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->skinGeometry(ids, numIds, poseModel, numPoseModel, worldFromModel, tag);
    m_debugDisplayCriticalSection->leave();
}
}   // namespace f4m_1418e7bf0

// @f4 0x1418e7cc0
namespace f4m_1418e7cc0 {
struct CRITICAL_SECTION_STUB;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STUB* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STUB* cs);

class hkResult
{
public:
    hkResult() {}
    int m_enum;
};

class hkCriticalSection;

class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual hkResult removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);

    hkDebugDisplayHandler** m_data;     // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1c
    hkCriticalSection* m_arrayLock;     // 0x20
};

// src: PC_PDB_2019 0x1418e7cc0
void hkDebugDisplay::removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint)
{
    EnterCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
    for (int i = 0; i < m_size; ++i)
        m_data[i]->removeGeometry(id, tag, shapeIdHint);
    LeaveCriticalSection((CRITICAL_SECTION_STUB*)m_arrayLock);
}
}   // namespace f4m_1418e7cc0

// @f4 0x1418e7d60
namespace f4m_1418e7d60 {
typedef uint32_t hkUint32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkTransformf;
class hkQsTransformf;

class hkVector4f
{
public:
    void setTransformedPos(const hkTransformf& t, const hkVector4f& v);
    void setTransformedPos(const hkQsTransformf& t, const hkVector4f& v);

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
    __forceinline float& operator()(int i) { return m_quad.m128_f32[i]; }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    // hkQsTransformf::setFromTransformNoScale
    void FUN_141871230(const hkTransformf& t);

    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkDisplayGeometry;

template<typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkCriticalSection
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void enter() { EnterCriticalSection(&m_section); }
    __forceinline void leave() { LeaveCriticalSection(&m_section); }

    CRITICAL_SECTION m_section;
};

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform, hkColor::Argb color, int id, int tag);
    virtual hkResult displayGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, hkColor::Argb color, int id, int tag);

    void displayModelSpacePose(int numTransforms, const short* parentIndices, const hkQsTransformf* modelSpacePose, const hkQsTransformf& worldFromModel, hkColor::Argb color, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
    void updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

// src: PC_PDB_2019 0x1418e7d60
void hkDebugDisplay::updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->updateCamera(from, to, up, nearPlane, farPlane, fov, name);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e7d60

// @f4 0x1418e7e70
namespace f4m_1418e7e70 {
// src: PC_PDB_2019 0x1418e7e70
// Havok's hkDebugDisplay::displayPoint: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkVector4f;

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual hkResult displayPoint(hkVector4f const& position, unsigned int color, int id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void displayPoint(hkVector4f const& position, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::displayPoint(hkVector4f const& a0, unsigned int a1, int a2, int a3)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayPoint(a0, a1, a2, a3);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e7e70

// @f4 0x1418e7f10
namespace f4m_1418e7f10 {
// src: PC_PDB_2019 0x1418e7f10
// Havok's hkDebugDisplay::displayLine: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkVector4f;

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual hkResult displayLine(hkVector4f const& start, hkVector4f const& end, unsigned int color, int id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void displayLine(hkVector4f const& start, hkVector4f const& end, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::displayLine(hkVector4f const& a0, hkVector4f const& a1, unsigned int a2, int a3, int a4)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayLine(a0, a1, a2, a3, a4);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e7f10

// @f4 0x1418e7fd0
namespace f4m_1418e7fd0 {
// src: PC_PDB_2019 0x1418e7fd0
// Havok's hkDebugDisplay::displayTriangle: under the handler-array lock, forwards the call to every registered debug display
// handler.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkVector4f;

class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(m_section); }
    void leave() { LeaveCriticalSection(m_section); }

    uint8_t m_section[0x28];
};

class hkDebugDisplayHandler
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual hkResult displayTriangle(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, unsigned int color, int id, int tag);
};

template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDebugDisplay
{
public:
    void displayTriangle(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, unsigned int color, int id, int tag);

    uint8_t unk00[0x10];
    hkArray<hkDebugDisplayHandler*> m_debugDisplayHandlers;
    hkCriticalSection* m_arrayLock;
};

void hkDebugDisplay::displayTriangle(hkVector4f const& a0, hkVector4f const& a1, hkVector4f const& a2, unsigned int a3, int a4, int a5)
{
    m_arrayLock->enter();
    for (int i = 0; i < m_debugDisplayHandlers.getSize(); i++)
        m_debugDisplayHandlers[i]->displayTriangle(a0, a1, a2, a3, a4, a5);
    m_arrayLock->leave();
}
}   // namespace f4m_1418e7fd0
