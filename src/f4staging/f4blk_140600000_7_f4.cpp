// src/f4staging/f4blk_140600000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140607030
namespace f4m_140607030 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);

struct HeapObject {
    static void operator delete(void* block) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
    }
};

extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void operator delete(void* block) { HeapObject::operator delete(block); }
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

namespace BGSCharacterTint { namespace Template {
struct Groups : HeapObject {
    void FUN_1402a5be0();
    ~Groups() { FUN_1402a5be0(); }
};
}}
class BGSTextureSet;
class TESNPC;
class BGSColorForm;
class BGSHeadPart;
namespace BGSCharacterMorph { class Group; class FacialBoneRegion; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class TESRace {
public:
    struct FaceRelatedData {
        BGSCharacterTint::Template::Groups* pTintingTemplate;
        BSTArray<BGSTextureSet*>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
        BSTArray<TESNPC*>* pPresetNPCsA;
        BSTArray<BGSColorForm*>* pAvailableHairColorsA;
        BGSColorForm* pDefaultHairColor;
        BSTArray<BGSHeadPart*>* pHeadPartsA;
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroupsA;
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* pFacialBoneRegionsA;
        BGSCharacterMorph::FacialBoneRegion* pNeckFatFacialBoneRegion;
        NiPoint3 kNeckFatAdjustmentScales;
        BSFixedString WrinkleMapPath;
        ~FaceRelatedData();
    };
};

// src: PC_PDB_2019 0x140607030
TESRace::FaceRelatedData::~FaceRelatedData() {
    delete pTintingTemplate;
    delete pFaceDetailsTextureSetsA;
    delete pPresetNPCsA;
    delete pAvailableHairColorsA;
    delete pHeadPartsA;
    delete pMorphGroupsA;
    delete pFacialBoneRegionsA;
}
}   // namespace f4m_140607030
