// src/f4staging/f4blk_141c00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141c03560
namespace f4m_141c03560 {
class DispatchInterface141c03560_27 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface141c03560_42 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142e1c338[];

uint64_t FUN_141c03560(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e1c338);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x88);
    if (value2 == 0) {
        return reinterpret_cast<uintptr_t>(DAT_142e1c338);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c03560_27*>(value2)->Invoke(1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x90);
    if (value5 == 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface141c03560_42*>(value5)->Invoke(1);
}
}   // namespace f4m_141c03560

// @f4 0x141c035d0
namespace f4m_141c035d0 {
struct SceneData
{
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uintptr_t unk48;
    uintptr_t unk50;
    uintptr_t unk58;
    uintptr_t unk60;
    uintptr_t unk68;
    uintptr_t unk70;
};

struct OBBContext
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;

    void FUN_141c07eb0(void* detail);
    int FUN_141c08120(void* other);
};

struct OBBNode
{
    virtual void Slot00();
    virtual bool IsTerminalNode();
    virtual bool CompareTreeRecursive(OBBNode* other, SceneData* a2, SceneData* a3, int depthA, int depthB, int idA, int idB);

    OBBContext context;
    OBBNode* leftChild;
    OBBNode* rightChild;
    int cachedId;
};

// Recursively compares this node's context with another node's, refreshing cached ids, and descends into child nodes up to the given depths.
// src: New Vegas NiOBBNode recursive comparison twin.
bool OBBNode::CompareTreeRecursive(OBBNode* other, SceneData* apThisData, SceneData* apOtherData, int depthA, int depthB, int idA,
                                  int idB)
{
    if (!other)
        return false;

    if (idA != this->cachedId)
    {
        this->context.FUN_141c07eb0(&apThisData->unk70);
        this->cachedId = idA;
    }

    if (idB != other->cachedId)
    {
        other->context.FUN_141c07eb0(&apOtherData->unk70);
        other->cachedId = idB;
    }

    if (!this->context.FUN_141c08120(&other->context))
        return false;

    if (!depthA || !depthB)
        return true;

    if (this->IsTerminalNode())
    {
        if (other->IsTerminalNode())
            return true;

        if ((!other->leftChild && !other->rightChild))
            return true;

        return this->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, depthA, depthB - 1, idA, idB) ||
               this->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, depthA, depthB - 1, idA, idB);
    }

    if (other->IsTerminalNode())
    {
        if (!this->leftChild || !this->rightChild)
            return true;

        return this->leftChild->CompareTreeRecursive(other, apThisData, apOtherData, depthA - 1, depthB, idA, idB) ||
               this->rightChild->CompareTreeRecursive(other, apThisData, apOtherData, depthA - 1, depthB, idA, idB);
    }

    if (!this->leftChild || !this->rightChild)
        return true;

    int iChildDepthA = depthA - 1;
    int iChildDepthB = depthB - 1;
    return this->leftChild->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->leftChild->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->rightChild->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->rightChild->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB);
}
}   // namespace f4m_141c035d0

// @f4 0x141c038c0
namespace f4m_141c038c0 {
class NiNode;

class NiMatrix3
{
public:
    float m_pEntry[3][3];
};

class __declspec(align(16)) NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();

    void* m_pvRefData[4];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiOBBox
{
public:
    void Transform(const NiTransform& kXform);
    int TestIntersection(const NiOBBox& kTestBox);

    float m_afBoxData[32];
};

class NiOBBNode
{
public:
    virtual ~NiOBBNode();
    virtual bool IsLeaf();
    virtual void TransformTree();
    virtual int FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
        NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0,
        unsigned int uiChangeStamp1, bool& bCollision);

protected:
    int BoxBoxCollision(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
        NiAVObject* pkObj1, bool& bCollision);

public:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141c038c0
int NiOBBNode::FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
    NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1,
    bool& bCollision)
{
    if (!pTestNode)
        return 0;

    if (uiChangeStamp0 != m_uiChangeStamp)
    {
        m_box.Transform(pkObj0->m_kWorld);
        m_uiChangeStamp = uiChangeStamp0;
    }
    if (uiChangeStamp1 != pTestNode->m_uiChangeStamp)
    {
        pTestNode->m_box.Transform(pkObj1->m_kWorld);
        pTestNode->m_uiChangeStamp = uiChangeStamp1;
    }

    if (!m_box.TestIntersection(pTestNode->m_box))
        return 0;

    if (iMaxDepth == 0 || iTestMaxDepth == 0)
        return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

    int iRet;
    if (IsLeaf())
    {
        if (pTestNode->IsLeaf() || (!pTestNode->m_pLeft && !pTestNode->m_pRight))
        {
            iRet = BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);
            if (iRet >= 1)
                return iRet;
        }
        else
        {
            int iNextTestDepth = iTestMaxDepth - 1;
            iRet = FindCollisions(pTestNode->m_pLeft, pkRoot0, pkRoot1, pkObj0, pkObj1, iMaxDepth, iNextTestDepth,
                uiChangeStamp0, uiChangeStamp1, bCollision);
            if (iRet >= 1)
                return iRet;
            iRet = FindCollisions(pTestNode->m_pRight, pkRoot0, pkRoot1, pkObj0, pkObj1, iMaxDepth, iNextTestDepth,
                uiChangeStamp0, uiChangeStamp1, bCollision);
            if (iRet >= 1)
                return iRet;
        }
    }
    else if (pTestNode->IsLeaf())
    {
        if (!m_pLeft || !m_pRight)
            return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

        int iNextDepth = iMaxDepth - 1;
        iRet = m_pLeft->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
        iRet = m_pRight->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
    }
    else
    {
        int iNextDepth = iMaxDepth - 1;
        if (!m_pLeft || !m_pRight)
            return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

        iRet = m_pLeft->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
        iRet = m_pRight->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
    }
    return 0;
}
}   // namespace f4m_141c038c0

// @f4 0x141c03cb0
namespace f4m_141c03cb0 {
struct QueryContext
{
    int unk00;
    void FUN_141c07eb0(void* detail);
    int FUN_141c0bc10(void* a1, void* a2);
};
struct ChildTest
{
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0c() = 0;
    virtual int Test(void* a1, void* a2, void* a3, void* a4, void* a5, int a6) = 0;
};
struct RayNode
{
    void* unk00;
    QueryContext context;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    ChildTest* m_0x80;
    ChildTest* m_0x84;
    int m_0x88;
    int FUN_141c03cb0(void* a1, void* a2, void* a3, void* a4, void* a5, int a6);
};
int RayNode::FUN_141c03cb0(void* a1, void* a2, void* a3, void* a4, void* a5, int a6)

{

    if (a6 != m_0x88)

    {

        context.FUN_141c07eb0((char*)a5 + 0x70);

        m_0x88 = a6;

    }

    if (!context.FUN_141c0bc10(a1, a2))

        return 0;

    int result;

    if (m_0x80 != 0)

    {

        result = m_0x80->Test(a1, a2, a3, a4, a5, a6);

        if (result >= 1)

            return result;

    }

    if (m_0x84 != 0)

    {

        result = m_0x84->Test(a1, a2, a3, a4, a5, a6);

        if (result >= 1)

            return result;

    }

    return 0;

}
}   // namespace f4m_141c03cb0

// @f4 0x141c03da0
namespace f4m_141c03da0 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Vector{float x,y,z;};struct Leaf_FUN_141c05430;
struct Node_FUN_141c05190{
void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;Node_FUN_141c05190* left;Node_FUN_141c05190* right;void* field98;
Node_FUN_141c05190() throw();static void* operator new(size_t size) throw(){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);return DAT_1438cc980.Allocate(size,0,false);}
void FUN_141c04140(void*,const unsigned short*,const Vector*,float*,Vector*,int,int,int*);
void FUN_141c04b20(Vector*,int,int,int*,int*,int*,int*);
void FUN_141c03da0(void*,const unsigned short*,const Vector*,const Vector*,float*,Vector*,int,int,int*,int*,int);
};
struct Leaf_FUN_141c05430:Node_FUN_141c05190{void* fielda0;void* fielda8;void* fieldb0;Leaf_FUN_141c05430(void*,const unsigned short*,const Vector*,const Vector*,unsigned short) throw();};
void Node_FUN_141c05190::FUN_141c03da0(void* context,const unsigned short* indices,const Vector* vertices,const Vector* extra,float* bounds,Vector* centers,int start,int end,int* scratch,int* order,int minimum){
FUN_141c04140(context,indices,vertices,bounds,centers,start,end,scratch);
if(end-start<minimum){left=0;right=0;return;}
int split,next;{int middle=0,rightStart=0;FUN_141c04b20(centers,start,end,scratch,&middle,&rightStart,order);split=middle;next=rightStart;}
if(start<split){Node_FUN_141c05190* child=new Node_FUN_141c05190;left=child;child->FUN_141c03da0(context,indices,vertices,extra,bounds,centers,start,split,order,scratch,minimum);}else if(start==split){left=new Leaf_FUN_141c05430(context,indices,vertices,extra,(unsigned short)order[start]);}
if(next<end){Node_FUN_141c05190* child=new Node_FUN_141c05190;right=child;child->FUN_141c03da0(context,indices,vertices,extra,bounds,centers,next,end,order,scratch,minimum);}else if(next==end){right=new Leaf_FUN_141c05430(context,indices,vertices,extra,(unsigned short)order[end]);}
}
}   // namespace f4m_141c03da0
