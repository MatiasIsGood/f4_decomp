// src/f4staging/f4blk_1407b0000_9_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1407b90e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1407b90e0 {
#define NIPOINT3_SPECIAL_MEMBERS

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint32_t DAT_145a40020;

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

extern uint32_t DAT_145a40058;
extern BSFixedString DAT_145a40050;
extern BSFixedString DAT_145a40060;
extern BSFixedString DAT_145a40068;
void FUN_142bbeb40();
void FUN_142bbeb50();
void FUN_142bbeb60();

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode;
class BSGeometry;
class BSMultiBoundNode;

class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual NiNode* IsNiNode();
    virtual NiNode* IsSwitchNode();
    virtual NiNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pkExtra;
};

class NiTransform {
public:
    float m_Rotate[3][4];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject : public NiObjectNET {
public:
    void SetLocalTranslate(const NiPoint3& arTranslate) { m_kLocal.m_Translate.x = arTranslate.x; m_kLocal.m_Translate.y = arTranslate.y; m_kLocal.m_Translate.z = arTranslate.z; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    float m_kWorldBound[4];
    void* m_spCollisionObject;
    uint64_t m_uFlags;
    void* unk110;
    void* unk118;
};

class BSGeometry : public NiAVObject {
};

class NiNode : public NiAVObject {
public:
    uint32_t GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }

    void* m_kChildrenVtbl;
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize2;
    uint16_t m_usSize;
    uint16_t m_usGrowBy;
    void* unk138;
};

class BSMultiBoundNode : public NiNode {
public:
    void SetCullingMode(uint32_t auiMode) { uiCullingMode = auiMode; }

    void* spMultiBound;
    uint32_t uiCullingMode;
};

class NiStream {
public:
    NiObject* GetObjectAt(uint32_t auiIndex) const { return m_kTopObjects[auiIndex]; }

    virtual ~NiStream();
    void* unk008[107];
    NiObject** m_kTopObjects;
};

class BSStream : public NiStream {
};

class BGSTerrainNode;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
};

class BGSTerrainChunk {
public:
    BGSTerrainChunk(BGSTerrainNode* apNode, BSStream& arLoadedStream, int aiCellX, int aiCellY);

    BGSTerrainNode* pNode;
    NiPointer<BSGeometry> spLandMesh;
    NiPointer<BSMultiBoundNode> spWaterNode;
    NiPointer<BSMultiBoundNode> spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

// src: PC_PDB_2019 0x1407b90e0
BGSTerrainChunk::BGSTerrainChunk(BGSTerrainNode* apNode, BSStream& arLoadedStream, int aiCellX, int aiCellY)
    : pNode(apNode), bDoneLoading(false), bAttached(false), bWaterAttached(false), bPrepared(false)
{
    ++DAT_145a40020;
    MemoryContextScope scope(0x52);
    NiObject* pObject = arLoadedStream.GetObjectAt(0);
    // Q14: the three function-local statics (chunkname, landname, watername) written out by hand, because the shared
    // symbol map has no names for them or their guard yet
    if (!(DAT_145a40058 & 1)) {
        DAT_145a40058 |= 1;
        new (&DAT_145a40050) BSFixedString("chunk");
        atexit(FUN_142bbeb40);
    }
    if (!(DAT_145a40058 & 2)) {
        DAT_145a40058 |= 2;
        new (&DAT_145a40060) BSFixedString("land");
        atexit(FUN_142bbeb50);
    }
    if (!(DAT_145a40058 & 4)) {
        DAT_145a40058 |= 4;
        new (&DAT_145a40068) BSFixedString("water");
        atexit(FUN_142bbeb60);
    }
    if (pObject->IsNiNode()) {
        spNode = static_cast<BSMultiBoundNode*>(arLoadedStream.GetObjectAt(0));
        spNode->SetLocalTranslate(NiPoint3(static_cast<float>(aiCellX << 12), static_cast<float>(aiCellY << 12), 0.0f));
        spNode->SetCullingMode(1);
        if (spNode->GetName() == DAT_145a40050) {
            for (uint32_t i = 0; i < spNode->GetArrayCount(); ++i) {
                BSGeometry* pGeometry = spNode->GetAt(i)->IsGeometry();
                BSMultiBoundNode* pMultiBound = spNode->GetAt(i)->IsMultiBoundNode();
                const BSFixedString& name = pGeometry ? pGeometry->GetName() : pMultiBound->GetName();
                if (name == DAT_145a40060)
                    spLandMesh = pGeometry;
                else if (name == DAT_145a40068)
                    spWaterNode = pMultiBound;
            }
        }
    }
}
}   // namespace f4m_1407b90e0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
