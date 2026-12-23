// src/f4staging/f4blk_141aa0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141aab070
#pragma push_macro("HKBASE")
namespace f4m_141aab070 {
// src: PC_PDB_2019 0x141aab070
#define HKBASE __declspec(novtable)
struct Allocator_14382a4d0
{
    struct VTable
    {
        void* slots[4];
        void (*bufFree)(Allocator_14382a4d0* self, void* p, int numBytes); // +0x20
    };
    VTable* vtbl;
};
extern Allocator_14382a4d0 DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkArray()
    {
        for (int i = m_size - 1; i >= 0; i--)
            m_data[i].~T();
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            DAT_14382a4d0.vtbl->bufFree(&DAT_14382a4d0, m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class HKBASE hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class HKBASE hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class __declspec(novtable) hkDisplayGeometry : public hkReferencedObject
{
public:
    virtual ~hkDisplayGeometry();
    char pad10[0x60];
};

class __declspec(novtable) hkDisplayMesh : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayMesh();
    hkRefPtr<hkReferencedObject> m_mesh;   // +0x70
    hkArray<unsigned char> m_meshAsTagfile; // +0x78
    char pad88[8];
};

hkDisplayMesh::~hkDisplayMesh()
{
}
}   // namespace f4m_141aab070
#pragma pop_macro("HKBASE")
