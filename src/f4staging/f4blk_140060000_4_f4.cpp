// src/f4staging/f4blk_140060000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140064bc0
namespace f4m_140064bc0 {
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
    BSTObjectArenaScrapAllocBase();
};
class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {public:void* Allocate(unsigned int bytes) const;};
class WarnedReferenceSet : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        void* Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };
    unsigned int uiActiveEntry,uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
public:
    WarnedReferenceSet() : uiActiveEntry(0),uiAllocatedSize(6),pRoot(0),pAvailNodes(0)
    {
        Node* root=static_cast<Node*>(Allocate(128));
        root->uiUsedEntries=0;
        root->pNodes[0]=0;
        pRoot=root;
    }
};
class TESObjectCELL;
struct hknpBSMaterialProperties;
class hknpSphereShape : public hkReferencedObject {public:static hknpSphereShape* createSphereShape(const hkVector4f&,float);};
class TES {public:TESObjectCELL* GetSkyCell() const;};
extern "C" TES* DAT_145aa4288;   // the TES singleton
extern const float DAT_1436ceb24;                         // fHk2BSScaleSC (this file's copy)
static const float DAT_1458cf190 = 1.0f / DAT_1436ceb24;  // fBS2HkScaleSC (this file's copy, dynamically initialized)
extern "C" const hkVector4f DAT_143828470;   // the zero vector (sphere centre)
class HeightFieldCaster
{
    WarnedReferenceSet WarnedRef;
    TESObjectCELL* pCell;
    TESObjectCELL* pSkyCell;
    hknpBSMaterialProperties* pMaterialProperties;
    hkRefPtr<hknpSphereShape> spShape;
    float fCastLen,fRadius,fMaxHeight;
public:
    HeightFieldCaster(TESObjectCELL* apCell,hknpBSMaterialProperties* apMaterialProperties,float afRadius,float afLen,float afMaxHeight);
};

// src: PC_PDB_2019 0x140064bc0
HeightFieldCaster::HeightFieldCaster(TESObjectCELL* apCell,hknpBSMaterialProperties* apMaterialProperties,float afRadius,float afLen,float afMaxHeight)
    : pCell(apCell),pSkyCell(0),pMaterialProperties(apMaterialProperties),fCastLen(afLen)
{
    const float scale=DAT_1458cf190;
    const float radius=scale*afRadius;
    fRadius=afRadius;
    fMaxHeight=scale*afMaxHeight;
    spShape.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(DAT_143828470,radius));
    pSkyCell=DAT_145aa4288->GetSkyCell();
}
}   // namespace f4m_140064bc0
