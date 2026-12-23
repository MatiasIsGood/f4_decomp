// src/f4staging/f4blk_140630000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140634720
namespace f4m_140634720 {
// src: PC_PDB_2019 0x140634720
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator s_alloc;
};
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

template <class T, class Alloc>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            DAT_14382a4d0.vtbl->bufFree(&DAT_14382a4d0, m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    void clearAndDeallocate(Allocator_14382a4d0& alloc) { clearAndDeallocate((hkMemoryAllocator&)alloc); }
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

class hkError : public hkReferencedObject
{
public:
    virtual ~hkError() {}
};

class HavokError : public hkError
{
public:
    struct hkFileLine { const char* file; int line; };
    virtual ~HavokError();
protected:
    void KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& a);
public:
    hkArray<hkFileLine, hkContainerHeapAllocator> m_array;
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;
};

HavokError::~HavokError()
{
    KillArray(m_array);
    m_map.clearAndDeallocate(DAT_14382a4d0);
}
}   // namespace f4m_140634720
