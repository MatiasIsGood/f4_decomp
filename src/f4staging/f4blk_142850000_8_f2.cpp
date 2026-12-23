// src/f4staging/f4blk_142850000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142858360
namespace f4m_142858360 {
// src: PC_PDB_2019 0x142858360 (BSVisit::TraverseScenegraphGeometries<lambda>)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class NiNode;
class BSGeometry;

// src: PC_PDB_2019 (NiAVObject), the virtual slots this traversal uses
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual NiNode* IsNode();          // 0x20
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual BSGeometry* IsGeometry();  // 0x40

    unsigned char pad08[0x118];
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject>>)
template <class T>
class NiTObjectArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                    // 0x00
    unsigned short m_usMaxSize;    // 0x08
    unsigned short m_usSize;       // 0x0a
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad120[0x8];
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x128
};

// The skinning data of a geometry: its bone count.
struct BSSkinInstanceData
{
    unsigned char pad00[0x60];
    unsigned int uiBoneCount;      // 0x60
};

class BSGeometry : public NiAVObject
{
public:
    unsigned char pad120[0x18];
    BSSkinInstanceData* pSkinInstance;   // 0x138
};

extern float DAT_146721ba8;

namespace BSVisit
{
enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};
}

// Finds a geometry skinned with the expected number of bones.
struct FindSkinnedGeometryVisitor
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        rbFound = apGeometry->pSkinInstance && DAT_146721ba8 == (float)apGeometry->pSkinInstance->uiBoneCount;
        return rbFound ? BSVisit::BSVISIT_STOP : BSVisit::BSVISIT_CONTINUE;
    }

    bool& rbFound;
};

// BSVisit::TraverseScenegraphGeometries for the visitor above (its lambda's name cannot be spelled here):
// calls the visitor on every geometry below an object, depth first, until it says stop.
BSVisit::BSVisitControl FUN_142858360(NiAVObject* apAVObject, FindSkinnedGeometryVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    if (eResult == BSVisit::BSVISIT_STOP)
                        break;
                    eResult = FUN_142858360(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace f4m_142858360
