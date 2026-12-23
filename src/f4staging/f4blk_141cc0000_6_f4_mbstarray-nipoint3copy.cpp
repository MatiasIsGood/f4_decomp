// src/f4staging/f4blk_141cc0000_6_f4_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x141cc6860
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141cc6860 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiCloningProcess;
class BGSKeyword;

// src: PC_PDB_2019 (BSFurnitureMarker, 0x20 bytes; field names reasoned)
struct BSFurnitureMarker
{
    NiPoint3 kOffset;          // 0x00
    BGSKeyword* pKeyword;      // 0x10
    float fHeading;            // 0x18
    unsigned int uiFlags;      // 0x1c
};

namespace
{
    // src: modding community (BSTArray over the shared allocator and base)
    template <class T>
    class MarkerArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }

        // Grows the block to hold at least the count.
        void Reserve(uint32_t auiCount)
        {
            if (auiCount > capacity)
                SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, auiCount, sizeof(T));
        }

        // Appends a copy of the item.
        void Add(const T& arItem)
        {
            uint32_t uiIndex;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
                uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
            }
            if (uiIndex != uint32_t(-1))
                new (&static_cast<T*>(data)[uiIndex]) T(arItem);
        }
    };
}

// src: PC_PDB_2019 (NiExtraData)
class NiExtraData
{
public:
    void CopyMembers(NiExtraData* apDest, NiCloningProcess& arCloning);

    void* pVtable;           // 0x00
    unsigned int uiRefCount; // 0x08
    void* pName;             // 0x10
};

// src: PC_PDB_2019 (BSFurnitureMarkerNode: the markers at 0x18)
class BSFurnitureMarkerNode : public NiExtraData
{
public:
    void CopyMembers(BSFurnitureMarkerNode* apDest, NiCloningProcess& arCloning);

    MarkerArray<BSFurnitureMarker> kMarkers;   // 0x18
};

// Copies the extra data and appends this node's markers to the clone's.
// src: PC_PDB_2019 0x141cc6860
void BSFurnitureMarkerNode::CopyMembers(BSFurnitureMarkerNode* apDest, NiCloningProcess& arCloning)
{
    NiExtraData::CopyMembers(apDest, arCloning);
    const uint32_t uiCount = kMarkers.size;
    MarkerArray<BSFurnitureMarker>& rDestMarkers = apDest->kMarkers;
    rDestMarkers.Reserve(rDestMarkers.size + uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        rDestMarkers.Add(kMarkers[i]);
}
}   // namespace f4m_141cc6860
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
