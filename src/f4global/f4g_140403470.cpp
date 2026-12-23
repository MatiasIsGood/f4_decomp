#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include <stdlib.h>
#include <intrin.h>
#include <math.h>
#include <malloc.h>

// The virtual slot labels, names of partial views, and local names for
// base subobjects and register values are ours where the symbols omit them.
typedef unsigned int uint32;
typedef unsigned __int64 uint64;

class NiAVObject;
struct NiNode;
struct BSFadeNode;
struct NiTexture;
struct NiExtraData;
struct TESObjectCELL;
struct TESObjectLAND;
class TESObjectREFR;
class TESBoundObject;
struct TESModel;
struct BGSTextureSet;
struct BGSModelMaterialSwap;
struct BGSMaterialSwap;
struct BGSDestructibleObjectForm;
struct TBO_InstanceData;
struct ExtraDataList;
struct BaseExtraList;
struct BSReadWriteLock;
class Actor;
struct AIProcess;
struct LOADED_REF_DATA;
struct OBJ_REFR;
struct IKeywordFormBase;
struct GenerationParams;
struct BSModelDBArgs;
struct BGSKeyword;
struct NavMeshObstacleManager;

extern __declspec(thread) NiAVObject *DAT_146a8c718;
extern __declspec(thread) TESObjectREFR *DAT_146a8c720;

#include "NiPoint3.h"
#include "NiPoint4.h"
#include <xmmintrin.h>

// Q14: ReferencePoint is our name for the 16-byte aligned points in OBJ_REFR.
// The shared NiPoint3A lacks the alignment used by the position correction.
class __declspec(align(16)) ReferencePoint : public NiPoint3
{
  public:
    ReferencePoint(const NiPoint3 &pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
    }
    ReferencePoint(const __m128 &kV) { _mm_store_ps(&x, kV); }
    ReferencePoint operator-(const ReferencePoint &pt) const
    {
        return ReferencePoint(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
    }
    // Q14: add the offset as the left operand.
    ReferencePoint &operator+=(const ReferencePoint &pt)
    {
        _mm_store_ps(&x, _mm_add_ps(_mm_load_ps(&pt.x), _mm_load_ps(&x)));
        return *this;
    }
};

struct __declspec(align(16)) OBJ_REFR
{
    ReferencePoint Angle;
    ReferencePoint Location;
    TESBoundObject *pObjectReference;
};

#include "NiPointer.h"

#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiTransform.h"

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// NiFlags and FormFlags are our names for the two flag views.
struct NiFlags
{
    // Q14: set the fade mask through this helper.
    void Set(unsigned __int64 auiMask) { value |= auiMask; }

    unsigned __int64 value;
};

class NiAVObject : public NiRefObject
{
  public:
    static void *operator new(size_t auiSize);
    virtual void vf002();
    virtual void vf003();
    virtual NiNode *IsNode();
    virtual void vf005();
    virtual BSFadeNode *IsFadeNode();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual bool vf034();
    virtual void vf035();
    virtual bool vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void SetAppCulled(bool abCulled);
    bool TestNiFlag(unsigned int bit) const { return ((m_uiFlags.value >> bit) & 1) != 0; }

    BSFixedString m_kName;
    struct NiTimeController *m_spControllers;
    struct NiExtraDataContainer *pExtra;
    NiAVObject *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void *m_spCollisionObject;
    NiFlags m_uiFlags;
    unsigned __int64 m_uiUserData;
    float m_fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

struct NiNode : NiAVObject
{
    // Our name for the NiTObjectArray view.
    struct ChildArray
    {
        virtual ~ChildArray();
        NiPointer<NiAVObject> *m_pBase;
        unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    } m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

struct BSLight;
struct BSShaderPropertyLightData
{
    unsigned int uiLightListFence, uiShadowAccumFlags, uiLightListChanged;
    BSTArray<BSLight *, BSTArrayHeapAllocator> lLightList;
};

struct BSFadeNode : NiNode
{
    BSFadeNode();
    struct FlattenedGeometryData;
    BSShaderPropertyLightData kLightData;
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
    BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> MergedGeomBounds;
    float fNearDistSqr, fFarDistSqr;
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius, fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA;
    float fCurrentShaderLODLevel, fPreviousShaderLODLevel;
};

struct NiTexture : NiRefObject
{
    BSFixedString m_kName;
    unsigned int uiFlags;
};

struct NiExtraData : NiRefObject
{
};

class TESBoundObject
{
  public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual bool IsMarker();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void Create3D(TESObjectREFR *apRef, NiPointer<NiAVObject> &arSp3D);

    const struct TESFileArray *SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unk1B;
    int unk1C;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
};

struct BGSBendableSpline : TESBoundObject
{
    struct SplineData
    {
        unsigned __int64 unk00, unk08;
        unsigned int unk10;
        float WindSensibility;
        float Flexibility;
    } Data;
    BGSTextureSet *pTextureSet;
};

struct TESObjectLIGH : TESBoundObject
{
    unsigned __int64 unk68, unk70, unk78, unk80, unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    float fFade;
    struct BGSSoundDescriptorForm *pSound;
    // Our name for the TESTexture view.
    struct GoboTexture
    {
        virtual void vf000();
        BSFixedString TextureName;
    } kGoboTexture;
};

struct IKeywordFormBase
{
    virtual void vf000();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, bool abUnk);
};

struct LOADED_REF_DATA
{
    struct HandleListHead
    {
        void *pHead;
    } HandleList;
    NiAVObject *m_spData3D;
    struct TESWaterForm *pCurrentWaterType;
    float fRelevantWaterHeight, fCachedRadius;
    uint16_t iFlags;
    short iUnderwaterCount;
};

struct FormFlags
{
    unsigned int value;
};

class TESObjectREFR
{
  public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual char vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual bool vf034();
    virtual void vf035();
    virtual bool vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual bool vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual NiAVObject *Load3D(bool abBackgroundLoading);
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual TESModel *GetTESModel();
    virtual void vf145();
    virtual void vf146();
    virtual NiPoint3 vf147();
    virtual NiPoint3 vf148();
    bool TestFormFlag(unsigned int bit) const { return ((iFormFlags.value >> bit) & 1) != 0; }

    const struct TESFileArray *SourceFiles;
    FormFlags iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unk1B;
    BSHandleRefObject handleRef;
    BSTEventSink<struct BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<struct BSAnimationGraphEvent> animationSink;
    BSTEventSink<struct InventoryListEvent> inventorySink;
    unsigned __int64 unk48;
    IKeywordFormBase keywordForm;
    unsigned __int64 unk58;
    BSTEventSource<struct ActorValueChangedEvent> valueEvents;
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA *pLoadedData;
    void *pInventoryList;
    ExtraDataList *spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void AttachObjectData(BSFadeNode *apNode, TESObjectREFR *apRef);

    unsigned int m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement((long *)&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement((long *)&m_uiRefCount) == 0)
            delete this;
    }
};

struct BaseExtraList
{
    struct BSExtraData *pHead;
    BSExtraData **ppTail;
    unsigned char *pFlags;
};

#include "BSReadWriteLock.h"

struct ExtraDataList
{
    unsigned __int64 unk00;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

struct BSExtraDataByte
{
    unsigned __int64 unk00, unk08, unk10;
    unsigned char ucValue;
};

class NiColor
{
  public:
    float r, g, b;
};

// BSProceduralGeometry::BendableSpline::GenerationParams
struct GenerationParams
{
    NiPoint3 StartPos;
    NiPoint3 EndPos;
    float fThickness;
    float fSegmentLength;
    float fSegmentLengthMult;
    float fSlack;
    float fFlexibility;
    float fWindSensibility;
    bool bEndDetached;
    float fNumTiles;
    NiColor Color;
    unsigned short usNumSlices;
    unsigned char ucBendAxis;
    bool bScaleTextureCoords;

    GenerationParams()
        : StartPos(NiPoint3::ZERO), EndPos(NiPoint3::ZERO), fThickness(10.0f), fSegmentLength(0.0f),
          fSegmentLengthMult(1.0f), fSlack(0.0f), fFlexibility(0.0f), fWindSensibility(0.0f), bEndDetached(false),
          fNumTiles(1.0f)
    {
        Color.r = 0.1f;
        Color.g = 0.1f;
        Color.b = 0.1f;
        usNumSlices = 4;
        ucBendAxis = 0xFF;
        bScaleTextureCoords = true;
    }
};

// BSModelDB::DBTraits::ArgsType
struct BSModelDBArgs
{
    unsigned int eLODFadeMult;
    unsigned int uiLoadLevel;
    bool bPrepareAfterLoad : 1;
    bool bFaceGenModel : 1;
    bool bUseErrorMarker : 1;
    bool bPerformProcess : 1;
    bool bCreateFadeNode : 1;
    bool bLoadTextures : 1;
};

// Q14: name the zero update time.
static const float kNoTime = 0.0f;
struct NiUpdateData
{
    float fTime;
    struct NiCamera *pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;

    NiUpdateData() : fTime(kNoTime), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

struct TESModel
{
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual BGSModelMaterialSwap *GetMaterialSwap();
};

struct TESObjectLAND
{
    virtual void vf000();
    const struct TESFileArray *SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned __int64 unk20;
    struct OBJ_LAND
    {
        unsigned int iFlags;
    } Data;

    OBJ_LAND *GetLandData() { return &Data; }
};

// WorldRoot is our name for the camera owner.
struct WorldRoot
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    NiAVObject *spCamera;
};

struct TESForm;
struct BGSDefaultObjectManager
{
    virtual void vf000();
    const struct TESFileArray *SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    // kCollisionMarker is our name for the default object at index 258.
    enum
    {
        kCollisionMarker = 258
    };
    TESForm *pObjectArray[394];
    bool pObjectInitArray[394];
};

class Actor : public TESObjectREFR
{
  public:
    // HasActorFlag is our name.
    // Q14: check the actor cast, then read the flags from the input reference.
    static bool HasActorFlag(TESObjectREFR *apRef, unsigned int bit)
    {
        Actor *pActor = apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : nullptr;
        return pActor ? apRef->TestFormFlag(bit) : false;
    }

    MagicTarget magicTarget;
    ActorState actorState;
    BSTEventSink<struct BSMovementDataChangedEvent> movementSink;
    BSTEventSink<struct BSTransformDeltaEvent> transformSink;
    BSTEventSink<struct BSSubGraphActivationUpdate> activationSink;
    BSTEventSink<struct bhkCharacterMoveFinishEvent> moveFinishSink;
    BSTEventSink<struct bhkNonSupportContactEvent> contactSink;
    BSTEventSink<struct bhkCharacterStateChangeEvent> stateChangeSink;
    unsigned __int64 unk168;
    BSTEventSource<struct MovementMessageUpdateRequestImmediate> movementEvents;
    BSTEventSource<struct PerkValueChangedEvent> perkEvents;
    BSTEventSource<struct PerkEntryUpdatedEvent> perkEntryEvents;
    BSTEventSource<struct ActorCPMEvent> cpmEvents;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm *pEditorLocForm;
    struct BGSLocation *pEditorLocation;
    AIProcess *pCurrentProcess;
};
extern unsigned char DAT_1436ea138;
extern unsigned __int64 DAT_1458d0af8;
extern unsigned char DAT_1458d4f18[];
extern unsigned __int64 DAT_1459d6ee8;
extern unsigned __int64 DAT_1459d6f10;
extern unsigned __int64 DAT_1459d6f38;
extern BSFixedString DAT_1459d7560;
extern unsigned DAT_1459d7568;
extern unsigned __int64 DAT_1459dadd0;
extern unsigned __int64 DAT_145aa4288;
extern WorldRoot *DAT_145aa4358;

void FUN_1400fec90(unsigned __int64 apTes);
void FUN_140412130(TESObjectREFR *apRef);
TBO_InstanceData *FUN_14008a430(ExtraDataList *apExtraList);
void *FUN_140093a10(ExtraDataList *apExtraList);
static_assert(sizeof(TESObjectREFR) == 0x110, "TESObjectREFR size");
static_assert(sizeof(BSModelDBArgs) == 0xC, "ArgsType size");
static_assert(sizeof(GenerationParams) == 0x48, "GenerationParams size");
static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject size");
static_assert(sizeof(BSFadeNode) == 0x1C0, "BSFadeNode size");
void FUN_14281a880(NiAVObject *apObject, float afAlpha, bool abOnlyFade);
bool FUN_1401f2e00(TESObjectREFR *apRef);
void FUN_1401f4250(TESObjectREFR *apRef, NiAVObject *ap3D);
void FUN_14040b230(TESObjectREFR *apRef, GenerationParams *apParams);
void *FUN_1404c3690(BGSTextureSet *apTextureSet);
void FUN_141cd9200(NiNode *apNode, const GenerationParams *apParams, void *apTexture, uint32 auiFlags, bool abUnk);
bool FUN_1403f6880(NiNode *apNode);
void *FUN_14013a360(TESBoundObject *apObject);
float FUN_140096af0(ExtraDataList *apExtraList);
void FUN_14013c950(void *apForm, TESBoundObject *apObject);
bool FUN_14013c6d0(NiAVObject *apObject);
void FUN_140095e90(ExtraDataList *apExtraList);
void FUN_14013c030(void *apForm, TESObjectREFR *apRef, bool abUnk);
void FUN_141cdd9c0(NiAVObject *apObject);
void FUN_1403f5fa0(NiAVObject *apObject);
void FUN_1403f6520(NiAVObject *apObject);
uint32 FUN_141b42170(BSFixedString *apString);
const char *FUN_141b41fe0(BSFixedString *apString);
void FUN_1427d61f0(const char *apPath, bool abUnk, NiPointer<NiTexture> *appTexture, bool abUnk2, bool abUnk3,
                   bool abUnk4);
void FUN_141b41d40(BSFixedString *apString, const char *apText);
void FUN_142b69ac0();
int FUN_142936bcc(void (*apCleanup)());
void *FUN_1400030d0(unsigned __int64 auiSize);
void *FUN_1404256f0(void *apMemory, NiTexture *apTexture);
void FUN_141b966c0(NiExtraData *apExtra, BSFixedString *apName);
void FUN_141b978c0(NiAVObject *apObject, NiExtraData *apExtra);
uint32 FUN_141b12c80(uint32 auiMax);
void FUN_1403f68b0(NiNode *apNode, float afAmount);
bool FUN_1401ceb20(NiAVObject *apObject);
void *FUN_141c93980(NiAVObject *apObject, BSFixedString *apName, bool abUnk, bool abUnk2);
NiMatrix3 *FUN_140408790(TESObjectREFR *apRef, NiMatrix3 *apRotate);
float FUN_1403f8540(TESObjectREFR *apRef);
void FUN_140482a30(TESObjectREFR *apRef);
void FUN_141d70fb0(NiAVObject *apObject, bool abEnable, bool abUnk, bool abUnk2);
void FUN_141ba3be0(NiAVObject *apObject, NiUpdateData *apUpdateData);
void FUN_141d81150(void *, bool);
void FUN_1427d1d50(BSFadeNode *apNode, NiAVObject *apCamera);
void FUN_1403f5910(TESObjectREFR *apRef, BSFadeNode *apNode);
void *FUN_14047fc20(TESObjectREFR *apRef);
void *FUN_1400dffb0(void *apTeleport);
void FUN_1403af540(void *apCell, bool abSet);

void *FUN_1400436a0(ExtraDataList *apExtraList, unsigned char aucType);
uint32 FUN_14003bc90(void *apInstanceExtra, NiAVObject *apParent, BSModelDBArgs *apArgs, TESObjectREFR *apRef,
                     LOADED_REF_DATA *apLoadedData, bool abForceHiRes, void *apOverride, bool abForceHiRes2);
void FUN_140404410(TESObjectREFR *apRef, NiAVObject *ap3D);
void FUN_140405810(TESObjectREFR *apRef, NiAVObject *ap3D, bool abUnk);
void FUN_140430ae0(TESObjectREFR *apRef);
void FUN_140d70870(Actor *apActor, NiAVObject *ap3D);
void FUN_1427bc790(NiAVObject *apObject, int aiFlag, bool abSet, bool abUnk, int aiFlag2);
int FUN_140db8920(Actor *apActor);
void FUN_140e6fb60(AIProcess *apProcess);
unsigned int FUN_140e44ad0(AIProcess *apProcess);
bool FUN_14063bdc0(TESObjectREFR *apRef, NiAVObject *ap3D);
void *FUN_140095970(ExtraDataList *apExtraList);
extern "C" bool FUN_1400c6f80(NiAVObject *apObject);
void FUN_1403f7790(TESObjectREFR *apRef, void *apData);
void FUN_140095be0(ExtraDataList *apExtraList, TESObjectREFR *apRef);
BGSMaterialSwap *FUN_14009ab80(ExtraDataList *apExtraList);
void FUN_140053080(NiAVObject *ap3D, const BGSModelMaterialSwap *apModel, const BGSMaterialSwap *apSwap,
                   TBO_InstanceData *apInstanceData, void *apUnk);
void FUN_14068cec0(NiAVObject *ap3D);
void FUN_1407571c0(NavMeshObstacleManager *apManager, TESObjectREFR *apRef);
void *FUN_140080680(BaseExtraList *apBaseExtraList, unsigned char aucType);
void FUN_14281ccc0(NiAVObject *ap3D, unsigned char aucValue);
bool FUN_141ba4810(NiAVObject *apObject);
bool FUN_1404082e0(TESObjectREFR *apRef);
void *FUN_14006b2a0();
void FUN_140d3c8b0(TESObjectREFR *apRef);
bool FUN_140374f70(TESObjectREFR *apRef);
bool FUN_140375030(TESObjectREFR *apRef);
void FUN_1401626d0(TESObjectREFR *apRef, NiAVObject *ap3D, bool abUnk);
TESObjectLAND *FUN_1403b1530(TESObjectCELL *apCell);
void FUN_141d8d020(NiAVObject *ap3D);
bool FUN_14047c9a0(TESObjectREFR *apRef);
bool FUN_140316910(TESBoundObject *apObject);
void FUN_140411610(TESObjectREFR *apRef, bool abAttach, float afRadius);

struct BSAutoReadLock
{
    BSReadWriteLock *pLock;
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
};

// GetCached3D is our name for selecting the background or loaded object.
// Q14: use a single result and return it at the end.
inline NiAVObject *GetCached3D(TESObjectREFR *apRef)
{
    NiAVObject *p3D = nullptr;
    if (apRef == DAT_146a8c720)
        p3D = DAT_146a8c718;
    else if (apRef->pLoadedData != nullptr)
        p3D = apRef->pLoadedData->m_spData3D;
    return p3D;
}

// LoadedNode and Replace are our names.
// Q14: keep the current pointer separate from its owner. Releasing the old
// object can call DeleteThis, so read the owner again on that path.
class LoadedNode : public NiPointer<NiAVObject>
{
  public:
    LoadedNode(NiAVObject *apObject) : NiPointer<NiAVObject>(apObject) {}
    using NiPointer<NiAVObject>::operator=;

    NiAVObject *Replace(NiAVObject *apObject)
    {
        NiAVObject *pCurrent = m_pObject;
        if (pCurrent != apObject)
        {
            NiAVObject *pOldObject = pCurrent;
            m_pObject = Acquire(apObject);
            pCurrent = apObject;
            if (pOldObject)
            {
                pOldObject->DecRefCount();
                pCurrent = m_pObject;
            }
        }
        return pCurrent;
    }
};

// src: PC_PDB_2019 0x140403470
NiAVObject *TESObjectREFR::Load3D(bool abBackgroundLoading)
{
    if (TestFormFlag(5) || TestFormFlag(11))
        return nullptr;

    if (vf049())
        FUN_1400fec90(DAT_145aa4288);

    FUN_140412130(this);

    NiPointer<TBO_InstanceData> spInstanceData(FUN_14008a430(spExtraList));
    LoadedNode sp3D(GetCached3D(this));

    if (sp3D == nullptr || FUN_140093a10(spExtraList) != nullptr)
    {
        TESBoundObject *pObjectReference = data.pObjectReference;
        if (pObjectReference != nullptr)
        {
            // Q14: carry the borrowed pointer through addon setup. Refresh it
            // after calls and writes that can change the loaded object.
            // Q14: pCurrent3D is our variable, chosen to match the bytes. It copies sp3D and is refreshed from it where the
            // original reloads the pointer. Reading sp3D directly throughout leaves two instructions in a different order.
            NiAVObject *pCurrent3D;
            if (FUN_140093a10(spExtraList) != nullptr)
            {
                pCurrent3D = sp3D.Replace(new BSFadeNode);
                if (DAT_1436ea138 == 0)
                {
                    FUN_14281a880(pCurrent3D, 0.0f, false);
                    pCurrent3D = sp3D;
                }
                if (data.pObjectReference != (TESBoundObject *)DAT_1459d6f10 && pCurrent3D != nullptr)
                {
                    pCurrent3D->SetAppCulled(true);
                    pCurrent3D = sp3D;
                }
                if (pLoadedData != nullptr)
                {
                    pLoadedData->iFlags |= 4;
                    pCurrent3D = sp3D;
                }
            }
            else
            {
                TESBoundObject *pBoundObj = data.pObjectReference;
                if (pBoundObj != nullptr && pBoundObj->cFormType == 0x35)
                {
                    sp3D = new BSFadeNode;
                    if (!FUN_1401f2e00(this))
                    {
                        GenerationParams params;
                        FUN_14040b230(this, &params);

                        BGSBendableSpline *pSpline = static_cast<BGSBendableSpline *>(pBoundObj);
                        void *pTexture = pSpline->pTextureSet ? FUN_1404c3690(pSpline->pTextureSet) : nullptr;
                        FUN_141cd9200(sp3D->IsNode(), &params, pTexture, 0, false);
                    }
                    else
                    {
                        FUN_1401f4250(this, sp3D);
                    }
                }
                else
                {
                    pObjectReference->Create3D(this, sp3D);
                }
                pCurrent3D = sp3D;
            }

            if (!abBackgroundLoading)
            {
                if (pCurrent3D != nullptr)
                {
                    FUN_140405810(this, pCurrent3D, true);
                    pCurrent3D = sp3D;
                }
            }
            else
            {
                DAT_146a8c720 = this;
                DAT_146a8c718 = pCurrent3D;
                if (pCurrent3D != nullptr)
                {
                    pCurrent3D->IncRefCount();
                    pCurrent3D = sp3D;
                }
            }

            bool bHasAddons = false;
            if (pCurrent3D != nullptr)
            {
                bHasAddons = FUN_1403f6880(pCurrent3D->IsNode());
                if (pLoadedData != nullptr)
                {
                    if (bHasAddons)
                        pLoadedData->iFlags |= 2;
                    else
                        pLoadedData->iFlags &= ~2;
                }
                pCurrent3D = sp3D;
            }

            if (TestFormFlag(27) && pCurrent3D != nullptr)
            {
                if (pCurrent3D->TestNiFlag(14))
                {
                    BSFadeNode *pFadeRoot = pCurrent3D->IsFadeNode();
                    if (pFadeRoot != nullptr)
                    {
                        pFadeRoot->fPreviousMaxA = 1.0f;
                        pFadeRoot->fCurrentDecalFade = 1.0f;
                        pFadeRoot->fCurrentFade = 1.0f;
                        pFadeRoot->m_uiFlags.Set(0x2000000000ULL);
                    }
                    // Q14: refresh only on the path that queried the fade node.
                    pCurrent3D = sp3D;
                }
                iFormFlags.value &= ~0x8000000u;
            }

            if (TestFormFlag(24))
            {
                if (pCurrent3D != nullptr)
                {
                    void *pDestructionForm = FUN_14013a360(data.pObjectReference);
                    if (FUN_140096af0(spExtraList) != 0.0f && pDestructionForm)
                        FUN_14013c950(pDestructionForm, data.pObjectReference);
                    if (TestFormFlag(13) && FUN_14013c6d0(sp3D))
                        FUN_140095e90(spExtraList);
                    if (pDestructionForm != nullptr)
                        FUN_14013c030(pDestructionForm, this, false);
                    pCurrent3D = sp3D;
                }
            }

            if (pCurrent3D != nullptr)
            {
                {
                    Actor *pActor = (cFormType == 0x41) ? (Actor *)this : nullptr;
                    if (pActor != nullptr)
                    {
                        FUN_141cdd9c0(pCurrent3D);
                        pCurrent3D = sp3D;
                    }
                }

                if (bHasAddons)
                {
                    if (!TestFormFlag(7))
                        FUN_1403f5fa0(pCurrent3D);
                    else
                        FUN_1403f6520(pCurrent3D);
                }

                if (data.pObjectReference->cFormType == 0x22)
                {
                    BSFixedString *pTextureName =
                        &static_cast<TESObjectLIGH *>(data.pObjectReference)->kGoboTexture.TextureName;
                    if (FUN_141b42170(pTextureName) != 0)
                    {
                        NiPointer<NiTexture> spgobo;
                        FUN_1427d61f0(FUN_141b41fe0(pTextureName), false, &spgobo, false, false, false);
                        if (spgobo != nullptr)
                        {
                            unsigned int uiGuard = DAT_1459d7568;
                            spgobo->uiFlags &= ~0x40u;
                            if ((uiGuard & 1) == 0)
                            {
                                DAT_1459d7568 = uiGuard | 1;
                                FUN_141b41d40(&DAT_1459d7560, "GOBO");
                                FUN_142936bcc(FUN_142b69ac0);
                            }
                            void *pMemory = FUN_1400030d0(0x20);
                            NiExtraData *pExtra =
                                pMemory ? (NiExtraData *)FUN_1404256f0(pMemory, spgobo) : nullptr;
                            FUN_141b966c0(pExtra, &DAT_1459d7560);
                            FUN_141b978c0(sp3D, pExtra);
                        }
                    }
                }

                if (vf028())
                {
                    float fAmount = (float)(FUN_141b12c80(0xFFFFFFFF) % 0x3E8) * 0.01f;
                    FUN_1403f68b0(sp3D->IsNode(), fAmount);
                }

                if (pObjectReference->cFormType == 0x2B)
                    FUN_1401ceb20(sp3D);

                if (sp3D != nullptr && pObjectReference->cFormType == 0x33)
                {
                    NiNode *pQuiver = (NiNode *)FUN_141c93980(sp3D, (BSFixedString *)DAT_1458d4f18, true, true);
                    if (pQuiver != nullptr)
                        pQuiver->SetAppCulled(true);
                }

                sp3D->m_kLocal.m_Translate = data.Location;

                NiMatrix3 rot;
                // Q14: the rows are copied in a loop through a named root and source
                NiAVObject *pRoot3D = sp3D;
                const NiMatrix3 *pRotate = FUN_140408790(this, &rot);
                for (int iRow = 0; iRow < 3; ++iRow)
                    pRoot3D->m_kLocal.m_Rotate.m_pEntry[iRow] = pRotate->m_pEntry[iRow];
                NiAVObject *p3DScale = sp3D; // Q14: root read before the scale call
                p3DScale->m_kLocal.m_fScale = fabsf(FUN_1403f8540(this));

                FUN_140482a30(this);

                {
                    Actor *pActor = (cFormType == 0x41) ? (Actor *)this : nullptr;
                    if (pActor == nullptr && (iFormFlags.value & 0x100000) != 0)
                    {
                        FUN_141d70fb0(sp3D, false, true, true);
                        NiUpdateData UpdateData;
                        FUN_141ba3be0(sp3D, &UpdateData);
                        FUN_141d70fb0(sp3D, true, true, true);
                        if (sp3D->m_kWorldBound.m_fRadius != 0.0f)
                        {
                            // Q14: the offset is built as an unnamed plain NiPoint3
                            data.Location += NiPoint3(data.Location - sp3D->m_kWorldBound.m_kCenter);
                            sp3D->m_kLocal.m_Translate = data.Location;
                        }
                        pActor = (cFormType == 0x41) ? (Actor *)this : nullptr;
                        if (pActor == nullptr)
                            iFormFlags.value &= ~0x100000u;
                    }
                }

                FUN_141d81150(sp3D, true);

                BSFadeNode *pFadeNode = nullptr;
                if (sp3D->TestNiFlag(14))
                {
                    pFadeNode = sp3D->IsFadeNode();
                    if (pFadeNode != nullptr)
                    {
                        FUN_1427d1d50(pFadeNode, DAT_145aa4358->spCamera);
                        pFadeNode->m_uiUserData = (uint64)this;
                        FUN_1403f5910(this, pFadeNode);
                    }
                }

                if (pObjectReference == (TESBoundObject *)DAT_1459d6ee8 ||
                    pObjectReference == (TESBoundObject *)DAT_1459d6f38)
                    sp3D->SetAppCulled(true);

                if (FUN_14047fc20(this) != nullptr)
                {
                    if (FUN_1400dffb0(FUN_14047fc20(this)) != nullptr)
                        FUN_1403af540(FUN_1400dffb0(FUN_14047fc20(this)), true);
                }

                if (pFadeNode != nullptr)
                {
                    if (data.pObjectReference == nullptr || !data.pObjectReference->IsMarker())
                    {
                        bool bForceHiResLOD = data.pObjectReference->iFormID == 0x5C;
                        BSAutoReadLock autoLock(&spExtraList->ExtraRWLock);
                        void *pInstanceExtra = FUN_1400436a0(spExtraList, 0x35);
                        if (pInstanceExtra != nullptr)
                        {
                            BSModelDBArgs args;
                            args.eLODFadeMult = 0;
                            args.uiLoadLevel = 0;
                            args.bPrepareAfterLoad = true;
                            args.bFaceGenModel = false;
                            args.bUseErrorMarker = true;
                            args.bPerformProcess = true;
                            args.bCreateFadeNode = false;
                            args.bLoadTextures = true;
                            FUN_14003bc90(pInstanceExtra, pFadeNode, &args, this, pLoadedData, bForceHiResLOD,
                                          nullptr, bForceHiResLOD);
                        }
                    }
                    FUN_140404410(this, sp3D);
                    TBO_InstanceData *pInstance = FUN_14008a430(spExtraList);
                    if (pInstance != nullptr)
                        pInstance->AttachObjectData(pFadeNode, this);
                }

                FUN_140430ae0(this);

                {
                    Actor *pActor = (cFormType == 0x41) ? (Actor *)this : nullptr;
                    if (pActor != nullptr)
                    {
                        FUN_140d70870(pActor, sp3D);
                        // Q14: the actor cast is repeated for the flag test
                        if (!Actor::HasActorFlag(pActor, 9))
                            FUN_1427bc790(sp3D, 0x1C, true, false, 0x36);
                        if (pActor->pCurrentProcess != nullptr)
                        {
                            if (FUN_140db8920(pActor) == 0)
                                FUN_140e6fb60(pActor->pCurrentProcess);
                            if (FUN_140e44ad0(pActor->pCurrentProcess) == 3)
                            {
                                sp3D->m_uiFlags.value &= ~0x2000000000ULL;

                                if (sp3D->TestNiFlag(14))
                                {
                                    BSFadeNode *pFade = sp3D->IsFadeNode();
                                    if (pFade != nullptr)
                                        pFade->fPreviousMaxA = 0.0f;
                                }
                            }
                        }
                    }
                }

                if (FUN_14063bdc0(this, sp3D) && FUN_140095970(spExtraList) == nullptr && !FUN_1400c6f80(sp3D))
                    FUN_1403f7790(this, nullptr);

                FUN_140095be0(spExtraList, this);

                if (pFadeNode != nullptr)
                {
                    BGSModelMaterialSwap *pModel = GetTESModel() ? GetTESModel()->GetMaterialSwap() : nullptr;
                    FUN_140053080(sp3D, pModel, FUN_14009ab80(spExtraList), spInstanceData, nullptr);
                }
            }
        }
    }

    if (data.pObjectReference != nullptr && data.pObjectReference->cFormType != 0x2D)
    {
        if (keywordForm.HasKeyword((BGSKeyword *)DAT_1459dadd0, false))
            FUN_14068cec0(sp3D);
    }

    if (vf034())
        FUN_1407571c0((NavMeshObstacleManager *)DAT_1458d0af8, this);

    if (!vf036())
        FUN_1427bc790(sp3D, 0x32, true, false, 0x40);

    if (abBackgroundLoading)
    {
        DAT_146a8c720 = nullptr;
        DAT_146a8c718 = nullptr;
    }

    {
        BSExtraDataByte *pExtra;
        {
            ExtraDataList *pExtraList = spExtraList;
            BSAutoReadLock autoLock(&pExtraList->ExtraRWLock);
            pExtra = (BSExtraDataByte *)FUN_140080680(&pExtraList->ExtraData, 0x9A);
        }
        if (pExtra != nullptr)
            FUN_14281ccc0(sp3D, pExtra->ucValue);
    }

    if (sp3D != nullptr)
    {
        if (sp3D->TestNiFlag(14))
        {
            BSFadeNode *pFade = sp3D->IsFadeNode();
            if (pFade != nullptr && (FUN_141ba4810(pFade) || FUN_1404082e0(this)))
                pFade->m_uiFlags.value |= 0x10000000ULL;
        }
        TESBoundObject *pCollisionObj = data.pObjectReference;
        if (reinterpret_cast<TESForm *>(pCollisionObj) ==
            ((BGSDefaultObjectManager *)FUN_14006b2a0())->pObjectArray[BGSDefaultObjectManager::kCollisionMarker])
            FUN_140d3c8b0(this);
    }
    if (sp3D != nullptr && FUN_140374f70(this))
    {
        if (!FUN_140375030(this))
            sp3D->SetAppCulled(true);
    }

    FUN_1401626d0(this, sp3D, false);

    // Q14: repeat the land lookup and check the data address. GetLandData is our name.
    if (TestFormFlag(4) && pParentCell != nullptr && FUN_1403b1530(pParentCell) != nullptr &&
        FUN_1403b1530(pParentCell)->GetLandData() != nullptr &&
        (FUN_1403b1530(pParentCell)->GetLandData()->iFlags & 0x20) != 0)
        FUN_141d8d020(sp3D);

    if (FUN_14047c9a0(this))
    {
        TESBoundObject *pObject = data.pObjectReference;
        if (pObject != nullptr && pObject->cFormType == 0x2A && FUN_140316910(pObject))
        {
            NiPoint3 kDiff(vf148() - vf147());
            float fExtent = kDiff.x;
            {
                float fExtentY = kDiff.y;
                if (fExtent <= fExtentY)
                    fExtent = fExtentY;
            }
            float fRadius = fExtent * 0.5f * FUN_1403f8540(this);
            FUN_140411610(this, true, fRadius);
        }
    }

    if (eModelState == 0)
        eModelState = 2;

    return sp3D;
}
