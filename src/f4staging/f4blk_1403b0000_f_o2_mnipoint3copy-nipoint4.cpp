// src/f4staging/f4blk_1403b0000_f_o2_mnipoint3copy-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "NiTransform.h"

// @f4 0x1403bf170
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_1403bf170 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

class NiUpdateContext;
class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), updateContext(0), flags(0), traversalState(0), updateState(0) {}

    float time;
    NiUpdateContext* updateContext;
    unsigned int flags;
    unsigned int traversalState;
    unsigned int updateState;
};

class NiBound {
public:
    NiPoint3 center;
    float radius;
};

class NiNode;
class NiExtraDataContainer;
class NiTimeController;
class NiCollisionObject;

class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiAVObject : public NiObjectNET {
public:
    // src: Gamebryo 3.2 NiAVObject.inl (NiAVObject::SetTranslate, NiAVObject::SetRotate)
    void SetTranslate(const NiPoint3& kTrn) { m_kLocal.m_Translate = kTrn; }
    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }
    void Update(NiUpdateData& update);

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(unsigned int index) const {
        // src: Gamebryo 3.2 NiNode.inl (NiNode::GetAt)
        if (m_kChildren.size <= index)
            return 0;
        return m_kChildren.data[index];
    }

private:
    struct ChildArray {
        virtual ~ChildArray();
        NiPointer<NiAVObject>* data;
        uint16_t capacity;
        uint16_t size;
        uint16_t count;
        uint16_t growBy;
    } m_kChildren;
};

class Main {
public:
    void Swap();
};

class BSGeometryListCullingProcess;
namespace DrawWorld {
    BSGeometryListCullingProcess* QGeometryListCullingProcess();
}

class BSShaderManager {
public:
    static void UpdateTimers(bool advance);
};

class ShadowSceneNode : public NiNode {
public:
    unsigned short GetActiveLightCount();
};

extern NiNode* DAT_145aa4358;
extern Main* DAT_145aa4278;
extern ShadowSceneNode* DAT_146721b70;

class TESObjectCELL {
public:
    struct RENDER_DATA
    {
        RENDER_DATA()
            : uiGeometryCount(1200), uiTriangleCount(800000), uiNewRenderPassCount(100),
              uiActiveLights(15), uiTotalTime(0xffffffffffffffffui64), uiAccumulateTime(8) {}

        unsigned int uiGeometryCount;       // 0x00
        unsigned int uiTriangleCount;       // 0x04
        unsigned int uiNewRenderPassCount;  // 0x08
        unsigned int uiActiveLights;        // 0x0c
        unsigned __int64 uiTotalTime;       // 0x10
        unsigned int uiAccumulateTime;      // 0x18
    };

    struct RENDER_FAILURE_DATA
    {
        RENDER_DATA RenderData;    // 0x00
        TESObjectCELL* pTestCell;  // 0x20
        NiPoint3 TestPos;          // 0x28
        NiMatrix3 TestRot;         // 0x40
    };

    struct RENDER_TEST_DATA
    {
        RENDER_DATA Thresholds;                                               // 0x00
        void (__fastcall* pFailureCallbackFunc)(RENDER_FAILURE_DATA*, void*);  // 0x20
        void* pFailureCallbackData;                                           // 0x28
    };

    static bool RenderTestPosRot(TESObjectCELL* apCell, const NiPoint3& aTestPos, const NiMatrix3& aTestRot,
                                 RENDER_TEST_DATA* apTestData);
};

// src: PC_PDB_2019 0x1403bf170
bool TESObjectCELL::RenderTestPosRot(TESObjectCELL* apCell, const NiPoint3& aTestPos, const NiMatrix3& aTestRot,
                                     RENDER_TEST_DATA* apTestData)
{
    // src: fnv_decomp src/fallout_shared/tesobjectcell.cpp UpdateAndCheckBudget (0x00558430, the FNV twin: camera root
    // fetched for each transform write and the update; the else-if threshold chain, then the callback test)
    const NiNode& cameraRoot = *DAT_145aa4358;
    cameraRoot.GetAt(0)->SetTranslate(aTestPos);
    cameraRoot.GetAt(0)->SetRotate(aTestRot);
    NiUpdateData UpdateData;
    cameraRoot.GetAt(0)->Update(UpdateData);

    unsigned __int64 uiStartTime = GetTickCount64();
    DAT_145aa4278->Swap();
    DrawWorld::QGeometryListCullingProcess();
    BSShaderManager::UpdateTimers(true);

    RENDER_FAILURE_DATA faildata;
    faildata.RenderData.uiTotalTime = GetTickCount64() - uiStartTime;
    faildata.RenderData.uiGeometryCount = 0;
    faildata.RenderData.uiTriangleCount = 0;
    unsigned short usActiveLights = DAT_146721b70->GetActiveLightCount();
    faildata.RenderData.uiActiveLights = usActiveLights;

    bool bFailed = false;
    if (faildata.RenderData.uiGeometryCount > apTestData->Thresholds.uiGeometryCount)
        bFailed = true;
    else if (faildata.RenderData.uiTriangleCount > apTestData->Thresholds.uiTriangleCount)
        bFailed = true;
    else if (faildata.RenderData.uiNewRenderPassCount > apTestData->Thresholds.uiNewRenderPassCount)
        bFailed = true;
    else if (usActiveLights > apTestData->Thresholds.uiActiveLights)
        bFailed = true;
    else if (faildata.RenderData.uiAccumulateTime > apTestData->Thresholds.uiAccumulateTime)
        bFailed = true;
    else if (faildata.RenderData.uiTotalTime > apTestData->Thresholds.uiTotalTime)
        bFailed = true;

    if (bFailed && apTestData->pFailureCallbackFunc != 0)
    {
        faildata.pTestCell = apCell;
        faildata.TestPos = aTestPos;
        faildata.TestRot = aTestRot;
        apTestData->pFailureCallbackFunc(&faildata, apTestData->pFailureCallbackData);
    }
    return bFailed == false;
}

static_assert(sizeof(NiPointer<NiAVObject>) == 8, "child slot");
static_assert(offsetof(TESObjectCELL::RENDER_FAILURE_DATA, TestRot) == 0x40, "failure rotation");
static_assert(sizeof(TESObjectCELL::RENDER_TEST_DATA) == 0x30, "test data");
}   // namespace f4m_1403bf170
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
