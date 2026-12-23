// src/f4staging/f4blk_1403a0000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x1403a7e40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403a7e40 {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTriShape, a NiAVObject; only its reference count is used here)
class BSTriShape : public NiRefObject
{
};

class TESLandTexture;
class hknpShape;

// src: PC_PDB_2019 (NiObjectGarbage: objects released later instead of at once)
class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& arspObject);   // 0x141ba5830
};

// Only the member this function reads.  src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    char pad0000[0x100d];
    bool bClearingData;   // 0x100d  src: reasoned name (set while the loaded data is torn down)
};

extern TESDataHandler* DAT_1458cf080;   // the TESDataHandler singleton

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

// src: PC_PDB_2019 (NiPoint2)
struct NiPoint2
{
    float x;
    float y;
};

class TESObjectLAND
{
public:
    // src: PC_PDB_2019 (TESObjectLAND::LoadedLandData, 25976 bytes; the members before 0x6378 are plain data)
    class LoadedLandData
    {
    private:
        ~LoadedLandData();

        char pad0000[0x6378];
        BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> SaveLoadHfDataA;   // 0x6378
        NiPointer<BSTriShape> spGeom[4];                                           // 0x6390
        NiPointer<BSTriShape> spBorder;                                            // 0x63b0
        NiPoint2 HeightExtents;                                                    // 0x63b8
        TESLandTexture* pDefQuadTexture[4];                                        // 0x63c0
        TESLandTexture* pQuadTextureArray[4][12];                                  // 0x63e0
        int iCellX;                                                                // 0x6560
        int iCellY;                                                                // 0x6564
        float fBaseHeight;                                                         // 0x6568
        LoadedLandData* pNext;                                                     // 0x6570
    };
};

class hknpShape : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x1403a7e40
TESObjectLAND::LoadedLandData::~LoadedLandData()
{
    MemoryContextScope kContext(0x69);
    for (uint32_t i = 0; i < 4; ++i)
    {
        if (spGeom[i] && DAT_1458cf080 && !DAT_1458cf080->bClearingData)
            NiObjectGarbage::Add(NiPointer<NiRefObject>(spGeom[i]));
        spGeom[i] = 0;
    }
}
}   // namespace f4m_1403a7e40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
