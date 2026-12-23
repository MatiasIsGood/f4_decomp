// src/f4staging/f4blk_1419e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1419ed280
namespace f4m_1419ed280 {
// 295 bytes. Real name (PC_PDB_2019): hkcdInterval4::hkcdInterval4
// src: PC_PDB_2019 0x1419ed280
class hkcdInterval4
{
public:
	hkcdInterval4(const hkVector4f& d0, const hkVector4f& d1, const hkVector4f& d2, const hkVector4f& d3, const hkVector4f* verts);

	hkVector4f m_min;
	hkVector4f m_max;
};

hkcdInterval4::hkcdInterval4(const hkVector4f& d0, const hkVector4f& d1, const hkVector4f& d2, const hkVector4f& d3, const hkVector4f* verts)
{
	hkVector4f tmp0;
	hkVector4f tmp1;
	hkVector4f tmp2;
	hkVector4fUtil::dot3_1vs4(verts[0], d0, d1, d2, d3, tmp0);
	hkVector4fUtil::dot3_1vs4(verts[1], d0, d1, d2, d3, tmp1);
	hkVector4fUtil::dot3_1vs4(verts[2], d0, d1, d2, d3, tmp2);
	m_min.setMin(tmp0, tmp1);
	m_min.setMin(m_min, tmp2);
	m_max.setMax(tmp0, tmp1);
	m_max.setMax(m_max, tmp2);
}
}   // namespace f4m_1419ed280

// @f4 0x1419ed410
namespace f4m_1419ed410 {
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
    hkResult() : m_enum(HK_SUCCESS) {}

    hkResultEnum m_enum;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

namespace __hkMatrix4UtilAlgo {

hkResult setInverse(const hkMatrix4f& in, hkMatrix4f& out, const hkSimdFloat32& epsilon);

// src: PC_PDB_2019 0x1419ed410
hkResult invert(hkMatrix4f& m, const hkSimdFloat32& epsilon)
{
    hkMatrix4f out;
    hkResult result = setInverse(m, out, epsilon);
    if (result.m_enum == HK_SUCCESS) {
        m = out;
    }
    return result;
}

} // namespace __hkMatrix4UtilAlgo
}   // namespace f4m_1419ed410

// @f4 0x1419ed470
namespace f4m_1419ed470 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

class hkSimdDouble64
{
public:
    __m128d m_real;
};

class hkVector4d
{
public:
    __m128d m_quad[2];
};

class __declspec(align(32)) hkMatrix4d
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

namespace __hkMatrix4UtilAlgo
{
hkResult setInverse(const hkMatrix4d& m, hkMatrix4d& out, const hkSimdDouble64& epsilon);

// src: PC_PDB_2019 0x1419ed470
hkResult invert(hkMatrix4d& m, const hkSimdDouble64& epsilon)
{
    hkMatrix4d out;
    hkResult res = setInverse(m, out, epsilon);
    if (res.m_enum == HK_SUCCESS)
        m = out;
    return res;
}
}
}   // namespace f4m_1419ed470

// @f4 0x1419edfb0
namespace f4m_1419edfb0 {
struct HashSlot_1419e2670;
struct HashTable_1419e2670;

void FUN_1414d7140(HashSlot_1419e2670*,void*,HashTable_1419e2670*,int,int);
extern void* DAT_14382a4d0;
extern char DAT_142c4bb83;

struct HardwareInfo_1419edfb0
{
    char pad00[0x10];
    int numThreads;
};

extern HardwareInfo_1419edfb0* DAT_145b07260;

struct BlockAllocator_1419edfb0
{
    virtual void unk00();
    virtual void* unk08(int numBytes);
};

extern DWORD DAT_145b02960;

struct MemoryRouter_1419edfb0
{
    char m_pad00[0x58];
    BlockAllocator_1419edfb0* m_heap;
};

inline void* heapAlloc_1419edfb0(int numBytes)
{
    return static_cast<MemoryRouter_1419edfb0*>(TlsGetValue(DAT_145b02960))->m_heap->unk08(numBytes);
}

struct Result_1419edfb0
{
    int m_value;
};

// src: PC_PDB_2019 hkThread
class hkThread;

void FUN_14174e1d0(hkThread* thread, Result_1419edfb0* result, void* (*func)(void*), void* parameter, const char* name,
                   int stackSize);

// src: PC_PDB_2019 0x14174e170
class hkCriticalSection
{
public:
    void* operator new(size_t numBytes) throw() { return heapAlloc_1419edfb0(static_cast<int>(numBytes)); }  // src: PC_PDB_2019 0x14175b4f0

    hkCriticalSection(int spinCount) throw();  // src: PC_PDB_2019 0x14174e170

    char m_section[0x28];
};

// src: PC_PDB_2019 0x1418e7290
class hkSemaphore
{
public:
    hkSemaphore(int initialCount, int maxCount, int priority) throw();  // src: PC_PDB_2019 0x1418e7290

    void* m_semaphore;
};

// src: PC_PDB_2019 0x14174e1a0
class hkThread
{
public:
    void* operator new(size_t numBytes) throw() { return heapAlloc_1419edfb0(static_cast<int>(numBytes)); }  // src: PC_PDB_2019 0x1419eec90

    hkThread() throw();  // src: PC_PDB_2019 0x14174e1a0

    void* m_thread;
    unsigned __int64 m_threadId;
};

template <class T>
struct Object_1419edfb0
{
    Object_1419edfb0() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000)) {}
    Object_1419edfb0(T* data, int capacityAndFlags) : m_data(data), m_size(0), m_capacityAndFlags(capacityAndFlags) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void setSize(int size, const T& fill)
    {
        const int capacity = getCapacity();
        if (capacity < size)
        {
            const int doubled = capacity * 2;
            Result_1419edfb0 result;
            FUN_1414d7140(reinterpret_cast<HashSlot_1419e2670*>(&result), &DAT_14382a4d0,
                          reinterpret_cast<HashTable_1419e2670*>(this), size < doubled ? doubled : size, sizeof(T));
        }
        const int count = size - m_size;
        T* destination = m_data + m_size;
        for (int i = 0; i < count; ++i)
        {
            destination[i] = fill;
        }
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, int N>
struct InplaceArray_1419edfb0 : Object_1419edfb0<T>
{
    InplaceArray_1419edfb0() : Object_1419edfb0<T>(m_storage, static_cast<int>(0x80000000) | N) {}

    T m_storage[N];
};

// src: PC_PDB_2019 hkgpJobQueue
struct hkgpJobQueue
{
    hkgpJobQueue(int numThreads);

private:
    static void* threadStart(void* parameter);  // src: PC_PDB_2019 0x1419ee980

    InplaceArray_1419edfb0<hkThread*, 8> m_threads;
    hkCriticalSection* m_jobsLock;
    hkSemaphore* m_newJobEvent;
    hkSemaphore* m_endJobEvent;
    hkSemaphore* m_endThreadEvent;
    Object_1419edfb0<void*> m_jobs;
    Object_1419edfb0<void*> m_jobsToDelete;
    Object_1419edfb0<int> m_pendingJobIds;
    int m_numPendings;
};

// src: PC_PDB_2019 0x1419edfb0
hkgpJobQueue::hkgpJobQueue(int numThreads)
{
    if (numThreads <= 0)
    {
        numThreads = DAT_145b07260->numThreads;
    }
    m_numPendings = 0;
    m_jobsLock = new hkCriticalSection(0);
    m_newJobEvent = new (heapAlloc_1419edfb0(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_endJobEvent = new (heapAlloc_1419edfb0(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_endThreadEvent = new (heapAlloc_1419edfb0(sizeof(hkSemaphore))) hkSemaphore(0, 1000, 0);
    m_threads.setSize(numThreads, 0);
    if (numThreads > 1)
    {
        for (int i = 0; i < numThreads; ++i)
        {
            m_threads.m_data[i] = new hkThread();
            Result_1419edfb0 result;
            FUN_14174e1d0(m_threads.m_data[i], &result, threadStart, this, &DAT_142c4bb83, 0);
        }
    }
}
}   // namespace f4m_1419edfb0
