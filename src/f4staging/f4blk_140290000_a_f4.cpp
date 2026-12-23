// src/f4staging/f4blk_140290000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14029a410
namespace f4m_14029a410 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}

    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14029a410Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase constructor and destructor.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// The engine's dynamic array on the scrap heap.  src: PC_PDB_2019 (BSTArray layout)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { FUN_141b10d00(&base); }
    BSTArray(const BSTArray& aCopy);
    ~BSTArray()
    {
        if (allocator.pBuffer) {
            T* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.pBuffer); }
    T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }

    uint32_t Add(const T& aItem)
    {
        Unknown14029a410Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) T(aItem);
        }
        return index;
    }

    Allocator allocator;
    BSTArrayBase base;
};

namespace BSDismember {

// A triangle of the cap and the edges that cut it.  src: PC_PDB_2019 BSDismember::ConnectedTRI
struct ConnectedTRI {
    explicit ConnectedTRI(uint64_t auiTriID) : uiMyTriID(auiTriID), bVisited(false) {}
    ConnectedTRI(const ConnectedTRI& aCopy) : uiMyTriID(aCopy.uiMyTriID), EdgeIndex(aCopy.EdgeIndex), bVisited(aCopy.bVisited) {}

    uint64_t uiMyTriID;
    BSTArray<unsigned int, BSScrapArrayAllocator> EdgeIndex;
    bool bVisited;
};

// A texture coordinate.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

// A colour with alpha.  src: PC_PDB_2019 NiColorA
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// The geometry of a dismemberment cap.  src: PC_PDB_2019 BSDismember::MeatCapData
struct MeatCapData {
    // An edge cut by the cap and the triangles that share it.  src: PC_PDB_2019 BSDismember::MeatCapData::EdgeIntersect
    struct EdgeIntersect {
        uint64_t uiTriID[64];
        uint16_t uiEdgeVert0;
        uint16_t uiEdgeVert1;
        uint16_t uiIntersectedVert;
        uint16_t uiNumIntersections;
    };

    NiPoint3 VertexA[2048];
    NiPoint3 NormalA[2048];
    NiPoint3 BinormalA[2048];
    NiPoint3 TangentA[2048];
    NiPoint2 TexCoord0A[2048];
    NiPoint2 TexCoord1A[2048];
    NiColorA ColorA[2048];
    NiColorA SkinBoneWeightsA[2048];
    uint8_t SkinBoneIndicesA[8192];
    float EyeData[2048];
    uint16_t IndexA[6144];
    uint16_t OldToNewIndexArray[6144];
    EdgeIntersect EdgeIntersectA[6144];
    uint16_t ucFlags[2048];
    uint16_t uiIndexCount;
    uint16_t uiVertCount;
    uint16_t OldToNewIndexCount;
    uint32_t EdgeIntersectCount;
};

typedef BSTArray<ConnectedTRI, BSScrapArrayAllocator> ConnectedTRIArray;

// Walks the triangles from one to the next across shared edges.  src: PC_PDB_2019 BSDismember::FindLoopFunctor
struct FindLoopFunctor {
    FindLoopFunctor(ConnectedTRIArray& arConnectivityA, MeatCapData* apMeatCapData)
        : rConnectivityA(arConnectivityA), pMeatCapData(apMeatCapData), LastTri(0xffffffff), Connected(0), bLoopFound(false)
    {
    }

    bool FindLoop(uint64_t auiTriID);

    ConnectedTRIArray& rConnectivityA;
    MeatCapData* pMeatCapData;
    uint64_t LastTri;
    uint32_t Connected;
    bool bLoopFound;
};

inline uint32_t FindTri(const ConnectedTRIArray& arConnectivityA, uint64_t auiTriID)
{
    for (uint32_t i = 0; i < arConnectivityA.base.size; ++i) {
        if (arConnectivityA[i].uiMyTriID == auiTriID) {
            return i;
        }
    }
    return 0xffffffff;
}

bool ValidateMeatCapData(MeatCapData* apMeatCapData);

// Checks that the cut edges of the cap form one closed loop of triangles.  src: PC_PDB_2019 0x14029a410
bool ValidateMeatCapData(MeatCapData* apMeatCapData)
{
    ConnectedTRIArray ConnectivityA;
    if (apMeatCapData->EdgeIntersectCount > 10) {
        for (uint32_t i = 0; i < apMeatCapData->EdgeIntersectCount; ++i) {
            MeatCapData::EdgeIntersect& edge = apMeatCapData->EdgeIntersectA[i];
            for (uint32_t j = 0; j < edge.uiNumIntersections; ++j) {
                uint64_t triID = edge.uiTriID[j];
                uint32_t index = FindTri(ConnectivityA, triID);
                if (index == 0xffffffff) {
                    ConnectedTRI tri(triID);
                    tri.EdgeIndex.Add(i);
                    ConnectivityA.Add(tri);
                } else {
                    ConnectivityA[index].EdgeIndex.Add(i);
                }
            }
        }
    }
    bool result;
    if (ConnectivityA.base.size) {
        FindLoopFunctor functor(ConnectivityA, apMeatCapData);
        if (functor.FindLoop(ConnectivityA[0].uiMyTriID) && functor.Connected == ConnectivityA.base.size) {
            result = true;
        } else {
            result = false;
        }
    } else {
        result = false;
    }
    return result;
}

}  // namespace BSDismember
}   // namespace f4m_14029a410
