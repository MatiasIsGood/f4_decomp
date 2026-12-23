// src/f4staging/f4blk_140510000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSFixedString.h"
#include <type_traits>
#include <stdlib.h>
#include <string.h>

// @f4 0x140518080
namespace f4m_140518080 {
// Always true (a trivial override).
bool FUN_140518080()
{
    return true;
}
}   // namespace f4m_140518080

// @f4 0x140518090
namespace f4m_140518090 {
class BGSLocalizedString {
    const char* pData;
};

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    // Flag accessor names are inferred.
    bool ShowsSky() const { return (sCellFlags >> 7) & 1; }
    bool UsesExteriorLighting() const { return (sCellFlags >> 8) & 1; }

    unsigned short sCellFlags;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    void SetAtmosphere(TESObjectCELL* apCell);

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};
extern TES* DAT_145aa4288;

class Sky {
public:
    // Mode enumerator names inferred from the interior cell flags.
    enum SKY_MODE { None, Interior, InteriorSky, Full };
    static Sky* GetInstance();
    void SetMode(SKY_MODE aeMode);

    virtual ~Sky();
    // Partial layout: the members before 0x36C are placeholders (meaning unknown).
    uint64_t uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    uint64_t uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    uint64_t uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    uint64_t uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210;
    uint64_t uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270;
    uint64_t uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8, uiUnknown2D0;
    uint64_t uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330;
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint32_t uiUnknown368;  // meaning unknown
    // SetMode stores its argument here (name is a guess).
    SKY_MODE eMode;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

class Script {
public:
    static bool ToggleSkyFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140518090
bool Script::ToggleSkyFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Sky::SKY_MODE mode;
    if (Sky::GetInstance()->eMode == Sky::None) {
        TESObjectCELL* cell = DAT_145aa4288->pInteriorCell;
        mode = Sky::Full;
        if (cell) {
            if (!cell->ShowsSky())
                mode = Sky::Interior;
            else if (!cell->UsesExteriorLighting())
                mode = Sky::InteriorSky;
        }
        Sky::GetInstance()->SetMode(mode);
        DAT_145aa4288->SetAtmosphere(cell);
    } else {
        mode = Sky::None;
        Sky::GetInstance()->SetMode(mode);
    }

    if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("Sky -> %s", mode == Sky::None ? "Off" : "On");
    return true;
}
}   // namespace f4m_140518090

// @f4 0x140518170
namespace f4m_140518170 {
uint64_t FUN_1400fbf80(uint64_t);
uint64_t FUN_141262e90(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1403edf10(uint64_t);
uint64_t FUN_1403edee0(uint64_t, bool);

extern uint64_t DAT_145aa4288;
extern __declspec(thread) uint8_t DAT_146a8c830;
extern uint8_t DAT_1458d08b0;
extern uint64_t DAT_1458e0ae0;
extern unsigned char DAT_142c9a4a4[];
extern unsigned char DAT_142c9a4a0[];
extern unsigned char DAT_142c9c6c0[];

uint8_t FUN_140518170(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg3 == 0)) {
        const uint64_t callResult171 = FUN_1403edf10(arg3);
        FUN_1403edee0(arg3, static_cast<uint8_t>(callResult171) == 0);
    } else {
        const uint64_t value431 = DAT_145aa4288;
        FUN_1400fbf80(value431);
        const uint8_t value791 = DAT_146a8c830;
        if (!(value791 == 0)) {
            const uint8_t value851 = DAT_1458d08b0;
            const uint64_t value921 = DAT_1458e0ae0;
            FUN_141262e90(value921, reinterpret_cast<uintptr_t>(DAT_142c9c6c0), (value851 != 0) ? reinterpret_cast<uintptr_t>(DAT_142c9a4a4) : reinterpret_cast<uintptr_t>(DAT_142c9a4a0));
        }
    }
    return 1;
}
}   // namespace f4m_140518170

// @f4 0x140518200
namespace f4m_140518200 {
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void FUN_141262e90(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* DAT_1458e0ae0;
// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool DAT_146a8c830;
// The words the console prints for a switch that is on and off.  src: reasoned
extern const char DAT_142c9a4a0[];
extern const char DAT_142c9a4a4[];

// A console script.  src: RTTI
class Script {
public:
    // Script::ToggleWireframeFunction  // src: modding community (Buffout 4 PDB)
    static bool ToggleWireframeFunction(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// The renderer's debug switches.  src: reasoned
struct RendererDebug {
    uint8_t pad000[0x226];
    bool wireframe;         // src: reasoned (+0x226)
    bool wireframeChanged;  // src: reasoned (+0x227)
};

// The renderer's debug switches.  src: reasoned
extern RendererDebug* DAT_146721b70;

// The console command that turns wireframe drawing on or off.
bool Script::ToggleWireframeFunction(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, uint32_t&)
{
    RendererDebug* renderer = DAT_146721b70;
    renderer->wireframeChanged = false;
    renderer->wireframe = !renderer->wireframe;
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Wireframe -> %s", !renderer->wireframe ? DAT_142c9a4a4 : DAT_142c9a4a0);
    }
    return true;
}
}   // namespace f4m_140518200

// @f4 0x140518280
namespace f4m_140518280 {
// Always true (a trivial override).
bool FUN_140518280()
{
    return true;
}
}   // namespace f4m_140518280

// @f4 0x140518290
namespace f4m_140518290 {
// Always true (a trivial override).
bool FUN_140518290()
{
    return true;
}
}   // namespace f4m_140518290

// @f4 0x1405182a0
namespace f4m_1405182a0 {
// Always true (a trivial override).
bool FUN_1405182a0()
{
    return true;
}
}   // namespace f4m_1405182a0

// @f4 0x1405182b0
namespace f4m_1405182b0 {
// Always true (a trivial override).
bool FUN_1405182b0()
{
    return true;
}
}   // namespace f4m_1405182b0

// @f4 0x1405182c0
namespace f4m_1405182c0 {
// Always true (a trivial override).
bool FUN_1405182c0()
{
    return true;
}
}   // namespace f4m_1405182c0

// @f4 0x1405182d0
namespace f4m_1405182d0 {
extern uint8_t DAT_146721bc5;

uint8_t FUN_1405182d0()
{
    const uint8_t value1 = DAT_146721bc5;
    DAT_146721bc5 = static_cast<uint8_t>(value1 == 0);
    return 1;
}
}   // namespace f4m_1405182d0

// @f4 0x1405182f0
namespace f4m_1405182f0 {
// Always true (a trivial override).
bool FUN_1405182f0()
{
    return true;
}
}   // namespace f4m_1405182f0

// @f4 0x140518300
namespace f4m_140518300 {
// Always true (a trivial override).
bool FUN_140518300()
{
    return true;
}
}   // namespace f4m_140518300

// @f4 0x140518310
namespace f4m_140518310 {
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiRTTI;
class NiStream;
class NiCloningProcess;
class NiObjectGroup;
class NiViewerStringsArray;
class NiUpdateData;
class NiCullingProcess;
class NiAVObject;
class BSFlattenedBoneTree;
class BSFlattenedBoneRef;

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }

    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)

};

class NiTransform
{
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsEffect();
    virtual void* IsLight();
    virtual void* IsNiCamera();
    virtual void* IsBoneNode();
    virtual void* IsParticleSystem();
    virtual void* IsLODNode();
    virtual void* IsBSLODTriShape();
    virtual void* IsFlattenedBoneTree();
    virtual void* IsShaderProperty();
    virtual void* IsAlphaProperty();
    virtual void* IsVertexDesc();
    virtual void* IsWaterObject();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    virtual void LoadBinary(NiStream& arStream);
    virtual void LinkObject(NiStream& arStream);
    virtual bool RegisterStreamables(NiStream& arStream);
    virtual void SaveBinary(NiStream& arStream);
    virtual bool IsEqual(NiObject* apObject);
    virtual void ProcessClone(NiCloningProcess& arCloning);
    virtual void PostLinkObject(NiStream& arStream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* apGroup);
    virtual void* IsControllerManager();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(void* apOp);
    virtual void AttachProperty(void* apProperty);
    virtual void SetMaterialNeedsUpdate(bool abNeedsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool abFlag);
    virtual void SetSelectiveUpdateFlags(bool& arSelectiveUpdate, bool abSelectiveUpdateTransforms, bool& arRigid);
    virtual void SetSelectiveUpdatePropertyControllers(bool abFlag);
    virtual void SetAppCulled(bool abAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class NiCamera : public NiAVObject
{
};

class BSSceneGraph
{
public:
    std::aligned_storage<0x140, 8>::type sceneGraphData;  // src: reasoned (scene graph members preceding the camera)
    NiCamera* spCamera;
};

class TESObjectREFR;
class TESWorldSpace;
class TES;
class PlayerCharacter
{
public:
    std::aligned_storage<0x8b0, 8>::type playerData;  // src: reasoned (player members preceding the cached worldspace)
    TESWorldSpace* pCachedWorldSpace;  // src: reasoned (fallback worldspace of the player)
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

class BGSTerrainManager
{
public:
    struct CullState
    {
        bool bCullRoot;       // src: reasoned (set by "all")
        bool bCullLand;
        bool bCullTrees;
        bool bCullObjects;
        bool bCullInstanced;
    };

    enum UPDATE_TYPE
    {
        UPDATE_TYPE_0,
        UPDATE_TYPE_1,
        UPDATE_TYPE_2  // src: reasoned (value used for a forced update)
    };

    void SetCullState(const CullState& arState);
    void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abFlag);

    std::aligned_storage<0x35, 1>::type terrainData;  // src: reasoned (terrain manager members preceding the cull state)
    CullState kActiveCullState;   // src: reasoned
    bool bHasActiveCullState;     // src: reasoned
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};


extern TES* DAT_145aa4288;
extern PlayerCharacter* DAT_145aa4388;
extern const char* DAT_14374d8c8;
extern ConsoleLog* DAT_1458e0ae0;
extern NiAVObject* DAT_145a544c0;
extern BSSceneGraph* DAT_145aa4358;
extern const char DAT_142c9ca10[];

void FUN_1407c2d80(BGSTerrainManager* apManager);
TESWorldSpace* FUN_140152eb0(const char* apEditorID);

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, ...);
    static bool ToggleLODLandFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140518310
bool Script::ToggleLODLandFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char param2[512];
    char param1[512];
    char param0[512];
    char input[512];
    param2[0] = 0;
    param1[0] = 0;
    param0[0] = 0;
    input[0] = 0;

    if (apParameters && !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
            apScript, apScriptLocals, input, param0, param1, param2))
    {
        return false;
    }

    TESWorldSpace* pWorld = DAT_145aa4288->GetWorldSpace();
    if (!pWorld)
    {
        pWorld = DAT_145aa4388->pCachedWorldSpace;
        if (!pWorld)
        {
            pWorld = FUN_140152eb0(DAT_14374d8c8);
        }
    }
    BGSTerrainManager* pManager = 0;
    if (pWorld)
    {
        pManager = pWorld->GetTerrainManager(false);
    }
    if (!pManager)
    {
        return true;
    }
    {
        bool bToggleWater = pManager->bHasActiveCullState;
        if (bToggleWater)
        {
            if (&pManager->kActiveCullState)
            {
                DAT_1458e0ae0->PrintLine("Re-enabling LOD.");
                FUN_1407c2d80(pManager);
                goto finished;
            }
            bToggleWater = false;
        }
        else
        {
            bToggleWater = false;
        }
        {
            BGSTerrainManager::CullState cs;
            cs.bCullRoot = false;
            cs.bCullLand = false;
            cs.bCullTrees = false;
            cs.bCullObjects = false;
            cs.bCullInstanced = false;

            if (!input[0] || !strcmp(input, "all"))
            {
                DAT_1458e0ae0->PrintLine("Toggling all LOD.");
                bToggleWater = true;
                cs.bCullRoot = true;
            }
            if (!strcmp(input, "water"))
            {
                DAT_1458e0ae0->PrintLine("Toggling water.");
                bToggleWater = true;
            }
            if (!strcmp(input, "land"))
            {
                DAT_1458e0ae0->PrintLine("Toggling land.");
                cs.bCullLand = true;
            }
            if (!strcmp(input, "trees"))
            {
                DAT_1458e0ae0->PrintLine("Toggling trees.");
                cs.bCullTrees = true;
            }
            if (!strcmp(input, "objects") || !strcmp(input, "buildings"))
            {
                DAT_1458e0ae0->PrintLine("Toggling objects.");
                cs.bCullObjects = true;
            }
            if (!strcmp(input, "inst"))
            {
                DAT_1458e0ae0->PrintLine("Toggling instanced LOD.");
                cs.bCullInstanced = true;
            }

            if (!bToggleWater && !cs.bCullLand && !cs.bCullObjects && !cs.bCullTrees && !cs.bCullInstanced &&
                !cs.bCullRoot)
            {
                DAT_1458e0ae0->PrintLine(DAT_142c9ca10);
            }
            else
            {
                if (DAT_145a544c0 && bToggleWater)
                {
                    DAT_145a544c0->SetAppCulled(!(DAT_145a544c0->m_uFlags & 1));
                }
                pManager->SetCullState(cs);
                BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_TYPE_2;
                pManager->Update(DAT_145aa4358->spCamera->m_kWorld.translate, eType, false);
            }
        }
    }
finished:
    return true;
}
}   // namespace f4m_140518310

// @f4 0x140518e10
namespace f4m_140518e10 {
struct LightingReference;
struct LightingNode;

struct LightingRefVTable {
    void* formSlots[58];
    const char* (*getEditorID)(LightingReference*);
    void* referenceSlots[80];
    LightingNode* (*get3DForView)(LightingReference*, bool firstPerson);
    LightingNode* (*get3D)(LightingReference*);
};

struct LightingReference {
    LightingRefVTable* methods;
    unsigned char referenceState[0xd8];
    LightingReference* baseObject;
};

struct LightingConsole {
    void FUN_141262e90(const char* format, ...);
};

extern LightingConsole* DAT_1458e0ae0;
extern LightingReference* DAT_145aa4388;
extern bool DAT_146721bd0;
extern float DAT_146721f40;
extern float DAT_146721f44;
extern bool FUN_1404e37d0(void*, void*, unsigned int*, LightingReference*, void*, void*, void*, ...);
extern void FUN_1427bc790(LightingNode*, unsigned int, bool, bool, unsigned int);

bool FUN_140518e10(void* params, void* scriptData, LightingReference* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned int* offset)
{
    char command[512], amount[512], thirdArg[512], fourthArg[512];
    command[0] = amount[0] = thirdArg[0] = fourthArg[0] = 0;
    if (params && !FUN_1404e37d0(params, scriptData, offset, subject, containingRef, script, locals,
                                 command, amount, thirdArg, fourthArg))
        return false;
    if (!params || !command[0]) {
        DAT_1458e0ae0->FUN_141262e90("cl - character light. usage:");
        DAT_1458e0ae0->FUN_141262e90(" cl [on|off|toggle] - enable/disable globally (currently %s)", DAT_146721bd0 ? "ON" : "OFF");
        DAT_1458e0ae0->FUN_141262e90(" cl apply - apply character lighting to selected ref");
        DAT_1458e0ae0->FUN_141262e90(" cl remove - remove character lighting from selected ref");
        DAT_1458e0ae0->FUN_141262e90(" cl rim <amount> - alter rim brightness (currently %f)", DAT_146721f40);
        DAT_1458e0ae0->FUN_141262e90(" cl fill <amount> - alter fill brightness (currently %f)", DAT_146721f44);
        DAT_1458e0ae0->FUN_141262e90(" cl [fpon|fpoff] - enable/disable on player first person geometry");
    } else if (strcmp(command, "toggle") == 0) {
        DAT_146721bd0 = !DAT_146721bd0;
        DAT_1458e0ae0->FUN_141262e90("Character lighting is now %s.", DAT_146721bd0 ? "ON" : "OFF");
    } else if (strcmp(command, "on") == 0) {
        DAT_146721bd0 = true;
        DAT_1458e0ae0->FUN_141262e90("Character lighting is now ON.");
    } else if (strcmp(command, "off") == 0) {
        DAT_146721bd0 = false;
        DAT_1458e0ae0->FUN_141262e90("Character lighting is now OFF.");
    } else if (strcmp(command, "apply") == 0) {
        if (subject && subject->methods->get3D(subject)) {
            FUN_1427bc790(subject->methods->get3D(subject), 28, true, false, 54);
            LightingConsole* console = DAT_1458e0ae0;
            console->FUN_141262e90("Added character lighting to %s (%s).",
                    subject->methods->getEditorID(subject), subject->baseObject->methods->getEditorID(subject->baseObject));
        } else {
            DAT_1458e0ae0->FUN_141262e90("Nothing selected.");
        }
    } else if (strcmp(command, "remove") == 0) {
        if (subject && subject->methods->get3D(subject)) {
            FUN_1427bc790(subject->methods->get3D(subject), 28, false, false, 54);
            LightingConsole* console = DAT_1458e0ae0;
            console->FUN_141262e90("Removed character lighting from %s (%s).",
                    subject->methods->getEditorID(subject), subject->baseObject->methods->getEditorID(subject->baseObject));
        } else {
            DAT_1458e0ae0->FUN_141262e90("Nothing selected.");
        }
    } else if (strcmp(command, "rim") == 0) {
        float previous = DAT_146721f40;
        DAT_146721f40 = static_cast<float>(atof(amount));
        DAT_1458e0ae0->FUN_141262e90("Changed character light RIM strength from %f to %f", previous, DAT_146721f40);
    } else if (strcmp(command, "fill") == 0) {
        float previous = DAT_146721f44;
        DAT_146721f44 = static_cast<float>(atof(amount));
        DAT_1458e0ae0->FUN_141262e90("Changed character light FILL strength from %f to %f", previous, DAT_146721f44);
    } else if (strcmp(command, "fpon") == 0) {
        FUN_1427bc790(DAT_145aa4388->methods->get3DForView(DAT_145aa4388, true), 28, true, false, 54);
        DAT_1458e0ae0->FUN_141262e90("Character light ENABLED on player first person.");
    } else if (strcmp(command, "fpoff") == 0) {
        FUN_1427bc790(DAT_145aa4388->methods->get3DForView(DAT_145aa4388, true), 28, false, false, 54);
        DAT_1458e0ae0->FUN_141262e90("Character light DISABLED on player first person.");
    }
    return true;
}
}   // namespace f4m_140518e10
