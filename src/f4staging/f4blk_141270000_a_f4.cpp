// src/f4staging/f4blk_141270000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include <stdlib.h>

// @f4 0x14127ae00
namespace f4m_14127ae00 {
// src: PC_PDB_2019 0x14127ae00 (function name, local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts; GetRenderer, QHUDRainRenderer)

// Private stand-ins until include/ has the types.

class BSStringPool
{
public:
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructor, the destructor)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, DecRefCount, IncRefCount; the destructor in slot 0, DeleteThis in slot 1)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (the slots NiObject adds, by their offset)
class NiObject : public NiRefObject
{
public:
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0A0();
    virtual void unknownVirtual0A8();
    virtual void unknownVirtual0B0();
    virtual void unknownVirtual0B8();
    virtual void unknownVirtual0C0();
    virtual void unknownVirtual0C8();
    virtual void unknownVirtual0D0();
    virtual void unknownVirtual0D8();
    virtual void unknownVirtual0E0();
    virtual void unknownVirtual0E8();
    virtual void unknownVirtual0F0();
    virtual void unknownVirtual0F8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
};

// src: PDB 1.10.155 (base)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    uint8_t unknown000[0x30];
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

class NiCamera;

// src: PDB 1.10.155 (members, the constructor and its parameters)
class NiUpdateData
{
public:
    NiUpdateData(float aTime = 0.0f, unsigned int aFlags = 0)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (member, Update, SetTranslate, SetScale and their parameters, GetObjectByName in slot 46); the
// other slots NiAVObject adds by their offset
class NiAVObject : public NiObjectNET
{
public:
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual NiAVObject* GetObjectByName(const BSFixedString& aName);
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1A0();
    virtual void unknownVirtual1A8();
    virtual void unknownVirtual1B0();
    virtual void unknownVirtual1B8();
    virtual void unknownVirtual1C0();
    virtual void unknownVirtual1C8();

    void Update(NiUpdateData& arData);

    void SetTranslate(float x, float y, float z)
    {
        m_kLocal.m_Translate.x = x;
        m_kLocal.m_Translate.y = y;
        m_kLocal.m_Translate.z = z;
    }

    // the scale is kept as its magnitude, as the game's own copy of SetScale shows
    void SetScale(float fScale) { m_kLocal.m_fScale = static_cast<float>(fabs(fScale)); }

    uint8_t unknown028[8];
    NiTransform m_kLocal;  // 30
};

// src: PDB 1.10.155 (DetachChild in slot 61); the other slots NiNode adds by their offset
class NiNode : public NiAVObject
{
public:
    virtual void unknownVirtual1D0();
    virtual void unknownVirtual1D8();
    virtual void unknownVirtual1E0();
    virtual void DetachChild(NiAVObject* apChild);
};

// src: PDB 1.10.155 (member, the conversion, operator->, operator*, operator=, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(previous);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the array's layout: the allocator's block, then the element count; operator[])
template <class T, class Storage>
class BSTArray : protected Storage, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

// src: PDB 1.10.155 (member, Get)
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (member, QCtrl)
    struct EntryBase
    {
        unsigned int QCtrl() const { return Ctrl.Get(); }

        uint8_t unknown000[0xC];
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[8];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        uint8_t unknown018[8];
        T Data;  // 20
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (member, operator!, operator->)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };

    // src: PDB 1.10.155 (function name and parameter): whether the handle's entry holds its data
    template <class EntryType, class Database>
    bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
    {
        if (!arHandle)
            return false;
        const unsigned int uiState = arHandle->QCtrl() & RS_MASK;
        return uiState == RS_AVAILABLE || uiState == RS_RELEASING;
    }
}

// src: PDB 1.10.155 (enumerators)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0
};

namespace BSModelDB
{
    // src: PDB 1.10.155 (members, the constructor)
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType()
                : eLODFadeMult(LOD_MULT_NONE), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
                  bUseErrorMarker(true), bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true)
            {
            }

            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };

    BSResource::ErrorCode Demand(const char* apNameText, NiPointer<NiNode>& arResult, const DBTraits::ArgsType& arArgs);
}

class BSShaderUtil
{
public:
    static void SetTexturesCanDegrade(NiAVObject* apRoot, bool aCanDegrade);
};

// src: PDB 1.10.155 (enumerators)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5
};

// src: PDB 1.10.155 (enumerators)
enum UI_DEPTH_PRIORITY
{
    UIDP_UNDEFINED = 0,
    UIDP_3D_UNDER_HUD = 1,
    UIDP_BOOK = 2,
    UIDP_SCOPE = 3,
    UIDP_SWF_LOADER = 4,
    UIDP_HUD = 5,
    UIDP_STANDARD = 6
};

namespace Interface3D
{
    // src: PDB 1.10.155 (enumerators)
    enum BackgroundMode
    {
        BG_LIVE = 0,
        BG_STATIC = 1,
        BG_SOLID_COLOR = 2
    };

    enum OffscreenMenuSize
    {
        OM_PIPBOY = 0,
        OM_FULL_FRAME = 1,
        OM_FULL_FRAME_TEXT = 2
    };

    enum ScreenMode
    {
        SM_NONE = 0,
        SM_WORLD_ATTACHED = 1,
        SM_SCREEN_ATTACHED = 2
    };

    // src: PDB 1.10.155 (members, methods and their parameters)
    class Renderer
    {
    public:
        static Renderer* Create(const BSFixedString& astrName, UI_DEPTH_PRIORITY aeDepth, float aFOV,
                                bool aAlwaysRenderWhenEnabled);
        static Renderer* GetByName(const BSFixedString& astrName);

        void MainScreen_SetBackgroundMode(BackgroundMode aeMode);
        void MainScreen_SetScreenAttached3D(NiAVObject* apRoot3D);
        void MainScreen_SetPostAA(bool abVal) { bPostAA = abVal; }
        void MainScreen_SetOpacityAlpha(float aOpacityAlpha) { OpacityAlpha = aOpacityAlpha; }
        void MainScreen_SetClearDepthStencil(bool abClear) { bClearDepthStencilMainScreen = abClear; }
        void Offscreen_SetRenderTargetSize(OffscreenMenuSize aeSize);
        void Offscreen_SetDisplayMode(ScreenMode aeMode, const char* apScreenGeomName, const char* apScreenMaterialName);
        void Offscreen_SetClearRenderTarget(bool abClear) { bClearRenderTarget = abClear; }
        void Offscreen_SetClearDepthStencil(bool abClear) { bClearDepthStencilOffscreen = abClear; }

    private:
        uint8_t unknown000[0x48];
        float OpacityAlpha;                 // 48
        uint8_t unknown04C[4];
        bool bClearRenderTarget;            // 50
        bool bClearDepthStencilMainScreen;  // 51
        bool bClearDepthStencilOffscreen;   // 52
        bool bPostAA;                       // 53
    };
}

// src: PDB 1.10.155 (CreateBackgroundSimpleManager and its parameters)
class SimpleAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();

protected:
    bool CreateBackgroundSimpleManager(NiAVObject& ar3DForInfo, IO_TASK_PRIORITY aePriority);

    uint8_t unknown008[0x10];
};

// src: f4decomp symbol map (the two settings)
extern SettingT<INISettingCollection> sPowerArmorGeometryNif;
extern SettingT<INISettingCollection> sFlatModelMaterial;

// fHUDOpacity (src: PDB 1.10.155), read through its placeholder: the shared map does not name it
extern SettingT<INIPrefSettingCollection> DAT_143782620;

// src: PC_PDB_2019 0x14127ae00 (class name); src: PDB 1.10.155 (members, methods)
class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder
{
private:
    void InitModels();
    void InitializePAHUDGeom();
    Interface3D::Renderer* GetRenderer(const BSFixedString& astrName);

    uint8_t unknown018[0xD0];
    NiPointer<NiNode> spPADashDials;                                                // 0E8
    NiPointer<NiNode> spPipboyPAGlass;                                              // 0F0
    NiAVObject* pPADashLightSpot;                                                   // 0F8
    NiAVObject* pPADashLightScope;                                                  // 100
    NiAVObject* pPADashLightAux;                                                    // 108
    NiAVObject* pPADash;                                                            // 110
    NiAVObject* pPlane;                                                             // 118
    NiAVObject* pCompass;                                                           // 120
    BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                                                       BSResource::EntryDBTraits<BSModelDB::DBTraits,
                                                                                 BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
                                     BSResource::EntryDB<BSModelDB::DBTraits> >,
             BSTArrayHeapAllocator> Queued3D;                                       // 128
    uint8_t unknown140[0x28];
    NiPointer<NiNode> spdbHUDRain;                                                  // 168
    uint8_t unknown170[5];
    bool bAmmoDirty;                                                                // 175
};

extern unsigned int DAT_145adba08;    // QHUDRainRenderer's guard bit
extern BSFixedString DAT_145adba00;   // QHUDRainRenderer's HUDRainRendererStr (src: PDB 1.10.155)
void FUN_142bf1b00();                 // HUDRainRendererStr's destructor, run at exit

// src: PDB 1.10.155 (function name, the static's name; file-static in the original). The name of the HUD rain's
// renderer. The function-local static of QHUDRainRenderer, which the game inlines here, written out as the compiler
// generates it (guard bit, construction, registration), because the checker binds only placeholders.
static const BSFixedString& QHUDRainRenderer()
{
    if ((DAT_145adba08 & 1) == 0)
    {
        DAT_145adba08 |= 1;
        new (&DAT_145adba00) BSFixedString("HUDRainRenderer");
        atexit(FUN_142bf1b00);
    }
    return DAT_145adba00;
}

// src: PC_PDB_2019 0x14127bfe0 (function name, parameter name). The renderer of that name, created if there is none.
Interface3D::Renderer* PowerArmorGeometry::GetRenderer(const BSFixedString& astrName)
{
    Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(astrName);
    if (!pRenderer)
        pRenderer = Interface3D::Renderer::Create(astrName, UIDP_STANDARD, 0.0f, false);
    return pRenderer;
}

// Loads the power armor HUD's three models (the dashboard, the Pip-Boy's glass and the HUD rain), taking each from
// the queued loads when all three were queued and that one is available: finds the dashboard's parts and lights,
// places the glass, and puts the rain on its own screen-attached renderer.
void PowerArmorGeometry::InitModels()
{
    BSModelDB::DBTraits::ArgsType dbArgs;

    if (Queued3D.size == 3 && BSResource::QAvailable(Queued3D[0]))
        spPADashDials = Queued3D[0]->QData();
    else
        BSModelDB::Demand(sPowerArmorGeometryNif.uValue.str, spPADashDials, dbArgs);

    if (spPADashDials)
    {
        pPADash = spPADashDials->GetObjectByName(BSFixedString("PADash01:0"));
        pPlane = spPADashDials->GetObjectByName(BSFixedString("Plane001"));
        pCompass = spPADashDials->GetObjectByName(BSFixedString("Compass"));
        BSShaderUtil::SetTexturesCanDegrade(spPADashDials, false);
        pPADashLightSpot = spPADashDials->GetObjectByName(BSFixedString("DashLightSpot:0"));
        // the scope and aux lights take each other's node, as in the game
        pPADashLightScope = spPADashDials->GetObjectByName(BSFixedString("DashLightAux:0"));
        pPADashLightAux = spPADashDials->GetObjectByName(BSFixedString("DashLightScope:0"));
        CreateBackgroundSimpleManager(*spPADashDials, IO_TASK_PRIORITY_MID);
        InitializePAHUDGeom();
    }

    if (Queued3D.size == 3 && BSResource::QAvailable(Queued3D[1]))
    {
        spPipboyPAGlass = Queued3D[1]->QData();
    }
    else
    {
        dbArgs.bCreateFadeNode = true;
        BSModelDB::Demand("Interface/Objects/PADashPipboyScreen.nif", spPipboyPAGlass, dbArgs);
    }

    if (spPipboyPAGlass)
    {
        spPipboyPAGlass->SetTranslate(-0.5f, 325.0f, -37.0f);
        NiUpdateData updateData;
        spPipboyPAGlass->Update(updateData);
        BSShaderUtil::SetTexturesCanDegrade(spPipboyPAGlass, false);
    }

    if (Queued3D.size == 3 && BSResource::QAvailable(Queued3D[2]))
        spdbHUDRain = Queued3D[2]->QData();
    else
        BSModelDB::Demand("Effects/CameraAttachedFX/CameraAttach_WetArmorView.nif", spdbHUDRain, dbArgs);

    if (spdbHUDRain)
    {
        Interface3D::Renderer* pRenderer = GetRenderer(QHUDRainRenderer());
        pRenderer->MainScreen_SetScreenAttached3D(spdbHUDRain);
        spdbHUDRain->SetScale(0.57f);
        spdbHUDRain->SetTranslate(0.0f, 351.0f, 0.0f);
        NiUpdateData updateData2;
        spdbHUDRain->Update(updateData2);
        pRenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, 0, sFlatModelMaterial.uValue.str);
        pRenderer->Offscreen_SetClearRenderTarget(false);
        pRenderer->Offscreen_SetRenderTargetSize(Interface3D::OM_FULL_FRAME);
        pRenderer->MainScreen_SetPostAA(true);
        pRenderer->MainScreen_SetBackgroundMode(Interface3D::BG_LIVE);
        pRenderer->MainScreen_SetOpacityAlpha(DAT_143782620.uValue.f);
        pRenderer->MainScreen_SetClearDepthStencil(false);
        pRenderer->Offscreen_SetClearDepthStencil(false);
        spPADashDials->DetachChild(spdbHUDRain);
    }

    if (spPADashDials)
    {
        NiUpdateData data;
        spPADashDials->Update(data);
    }

    bAmmoDirty = true;
}
}   // namespace f4m_14127ae00
