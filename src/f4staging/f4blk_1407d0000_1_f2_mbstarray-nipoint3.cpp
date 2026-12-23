// src/f4staging/f4blk_1407d0000_1_f2_mbstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x1407d1710
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1407d1710 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
extern const float DAT_142c4b1f4;

class NiPoint2 {
public:
    float x, y;
};
class TESObjectCELL;
class TESObjectLAND : public TESForm {
public:
    char childCellData[8];
    unsigned long long Data;
    TESObjectCELL* pParentCell;
    void* spQueuedTextures;
    struct LoadedLandData* pLoadedData;
    bool LoadVertices(bool abLoad3D, bool abCreateHavokData);
    bool UnLoadVertices();
    NiPoint2 GetMinMaxLandHeight();
    NiPoint3 GetWorldOffsetForBlock(int aiBlock) throw();
    void FUN_1403a6e40(int aiblock, int index, NiPoint3& vert) const throw();
};
class TESObjectCELL : public TESForm {
public:
    TESObjectLAND* GetLand();
    float GetExteriorWaterHeight();
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A(float x, float y, float z) : NiPoint3(x,y,z) {}
};
class BSMultiBoundShape : public NiRefObject {
public:
    BSMultiBoundShape() throw();
    unsigned eCullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    NiPoint3A Center, HalfExtents;
    BSMultiBoundAABB(const NiPoint3& center, const NiPoint3& extents) throw()
        : Center(center.x,center.y,center.z), HalfExtents(extents.x,extents.y,extents.z) {}
    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size,16,true);
    }
};
template<class T> class NiPointer { public: T* ptr; };
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class U> unsigned Add(U);
    BSTArray(unsigned reserve) throw() {
        this->size = 0;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor,reserve,sizeof(T));
    }
    ~BSTArray() throw() {
        if (this->data) { this->Deallocate(); this->size = 0; }
    }
};
struct WaterPointBounds { float minX, minY, maxX, maxY; };
class BoundBuilder {
public:
    BSTArray<WaterPointBounds> bounds;
    BoundBuilder() throw() : bounds(8) {}
};
typedef BSTArray<NiPointer<BSMultiBoundAABB> > MultiBounds;
extern void FUN_1407d25f0(BoundBuilder*, NiPoint3&) throw();
extern void FUN_1407d2c90(const BoundBuilder*, MultiBounds&, float) throw();
extern const NiPoint3 DAT_145c08da0;

class BGSAutoWater {
    unsigned char singleton[8];
    MultiBounds MultiBoundsA;
    void GenerateMultibounds(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x1407d1710
void BGSAutoWater::GenerateMultibounds(TESObjectCELL* apCell) {
    TESObjectLAND* land = apCell->GetLand();
    float waterHeight = apCell->GetExteriorWaterHeight();
    if (land && waterHeight > DAT_142c4b1f4) {
        bool loaded = land->pLoadedData != 0;
        if (!loaded) land->LoadVertices(false,true);
        NiPoint2 heightExtents = land->GetMinMaxLandHeight();
        if (heightExtents.y < waterHeight) {
            NiPoint3 cellBlockZeroOffset = land->GetWorldOffsetForBlock(0);
            NiPoint3 center(cellBlockZeroOffset.x,cellBlockZeroOffset.y,waterHeight);
            NiPoint3 halfExtents(2048,2048,0);
            MultiBoundsA.Add(new BSMultiBoundAABB(center,halfExtents));
        } else {
            NiPoint3 landPt(DAT_145c08da0.x,DAT_145c08da0.y,DAT_145c08da0.z);
            BoundBuilder builder;
            for (unsigned block = 0; block < 4; ++block) {
                NiPoint3 blockOffset = land->GetWorldOffsetForBlock(block);
                for (unsigned vertex = 0; vertex < 289; ++vertex) {
                    land->FUN_1403a6e40(block,vertex,landPt);
                    if (landPt.z < waterHeight) {
                        landPt.x += blockOffset.x;
                        landPt.y += blockOffset.y;
                        landPt.z += blockOffset.z;
                        FUN_1407d25f0(&builder,landPt);
                    }
                }
            }
            FUN_1407d2c90(&builder,MultiBoundsA,waterHeight);
        }
        if (!loaded) land->UnLoadVertices();
    }
}
}   // namespace f4m_1407d1710
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
