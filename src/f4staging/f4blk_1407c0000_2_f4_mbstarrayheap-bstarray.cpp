// src/f4staging/f4blk_1407c0000_2_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x1407c27c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407c27c0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AutoMemContext {
    int32_t previous;
    AutoMemContext(int32_t aiContext)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previous;
    }
};

class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    static MultiCellVisibilityData* GetSingleton();
    void UnregisterDynamicObject(NiAVObject* apObject);
};
}

class BGSDistantTreeBlock {
public:
    static void DeallocateStaticData();
};

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abFull);
};

class BSDistantObjectInstanceRenderer {
public:
    ~BSDistantObjectInstanceRenderer();

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

extern NiPointer<NiAVObject> DAT_145a544b8;
extern NiPointer<NiAVObject> DAT_145a544d0;
extern NiPointer<NiAVObject> DAT_145a544d8;
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;
inline BSPrecomputedVisibility::MultiCellVisibilityData* BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()
{
    return DAT_1458d0aa8;
}
extern BSDistantObjectInstanceRenderer* DAT_146723068;
extern BSTArray<uint32_t>* DAT_145a54490;

class BGSTerrainManager {
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x1407c27c0
void BGSTerrainManager::KillSDM()
{
    AutoMemContext memContext(0x51);

    DAT_145a544b8 = 0;

    if (BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()) {
        if (DAT_145a544d0)
            BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()->UnregisterDynamicObject(DAT_145a544d0);
        if (DAT_145a544d8)
            BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()->UnregisterDynamicObject(DAT_145a544d8);
    }

    DAT_145a544d8 = 0;
    DAT_145a544d0 = 0;

    BGSDistantTreeBlock::DeallocateStaticData();
    BGSTerrainChunk::DeallocateStaticData(true);

    delete DAT_146723068;
    delete DAT_145a54490;
}
}   // namespace f4m_1407c27c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
