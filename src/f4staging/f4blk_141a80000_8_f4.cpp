// src/f4staging/f4blk_141a80000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141a88060
namespace f4m_141a88060 {
// src: PC_PDB_2019 0x141a88060

extern "C" void* DAT_14382a4d0[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void destroy() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            long cur, next;
            do {
                cur = *p;
                next = (cur & ~0xffffL) | ((cur - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(p, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                ((hkReferencedObject*)this)->destroy();
            }
        }
    }
};

class hkxMeshSection : public hkReferencedObject {
public:
    int m_dummy;
};

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArray() {
        T* p = m_data;
        for (long long i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hkxMesh : public hkReferencedObject {
public:
    hkArray<hkRefPtr<hkxMeshSection>> m_sections;
    hkArray<hkRefPtr<hkxMeshSection>> m_userChannelInfos;

    virtual ~hkxMesh();
};

hkxMesh::~hkxMesh() {
}
}   // namespace f4m_141a88060
