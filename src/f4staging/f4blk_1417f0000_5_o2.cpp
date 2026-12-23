// src/f4staging/f4blk_1417f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417f5170
namespace f4m_1417f5170 {
class hkMemoryAllocator;

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (hkArrayUtil::_reserveMore)
void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int sizeElem);

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
            FUN_1414d7200(alloc, this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t) { this->_pushBack(DAT_14382a4d0, t); }
};

// src: Havok (hkMapOperations<K>)
template <class K>
struct hkMapOperations
{
};

// src: Havok (hkMapBase<K, V, Ops>; only clear() is used here)
template <class K, class V, class Ops>
class hkMapBase
{
public:
    void clear();

    void* m_elem;              // 00
    int m_numElems;            // 08
    int m_hashMod;             // 0c
};

// src: PC_PDB_2019 (hkVersionPatchManager, reduced to the members used here)
class hkVersionPatchManager
{
public:
    struct PatchInfo;

    void addPatch(const PatchInfo* p);

    void* vtable;                                           // 00
    unsigned int m_memSizeAndRefCount;                      // 08
    void* m_uidFromClassVersion;                            // 10
    hkArray<const PatchInfo*> m_patchInfos;                 // 18
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_patchIndexFromUid;   // 28
};

// src: PC_PDB_2019 (isValidPatch)
unsigned int isValidPatch(const hkVersionPatchManager::PatchInfo* p);

// src: PC_PDB_2019 0x1417f5170
// Registers a patch and invalidates the uid lookup, which is rebuilt on demand.
void hkVersionPatchManager::addPatch(const PatchInfo* p)
{
    if (isValidPatch(p)) {
        m_patchInfos.pushBack(p);
        m_patchIndexFromUid.clear();
    }
}
}   // namespace f4m_1417f5170

// @f4 0x1417f5f50
namespace f4m_1417f5f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1417f7590(void*, void*, void*);

void* FUN_1417f5f50(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1417f7590(apArg2, apArg3, &apArg1->m18);
    return apArg2;
}
}   // namespace f4m_1417f5f50

// @f4 0x1417f5f90
namespace f4m_1417f5f90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1417f6390(void*);

void FUN_1417f5f90(Object* apArg1)
{
    FUN_1417f6390(apArg1->m10);
}
}   // namespace f4m_1417f5f90

// @f4 0x1417f5fa0
namespace f4m_1417f5fa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1417f6430(void*);

void FUN_1417f5fa0(Object* apArg1)
{
    FUN_1417f6430(apArg1->m10);
}
}   // namespace f4m_1417f5fa0

// @f4 0x1417f5fb0
namespace f4m_1417f5fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1417f6450(void*);

void FUN_1417f5fb0(Object* apArg1)
{
    FUN_1417f6450(apArg1->m10);
}
}   // namespace f4m_1417f5fb0
