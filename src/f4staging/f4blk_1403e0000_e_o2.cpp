// src/f4staging/f4blk_1403e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1403ee040
namespace f4m_1403ee040 {
class ExtraDataList; class BSExtraData;
BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* list);
struct Info { uint8_t unk00[0x51]; bool flag; };
struct Ref { uint8_t unk00[0x100]; ExtraDataList* extraList; };
bool FUN_1403ee040(Ref* self)
{
    Info* info = (Info*)GetSayToTopicInfoExtraData(self->extraList);
    bool r = false;
    if (info) r = !info->flag;
    return r;
}
}   // namespace f4m_1403ee040

// @f4 0x1403ee070
namespace f4m_1403ee070 {
struct Object {
    uint8_t unknown000[0x100];
    void* unknown100;
};

void FUN_1400904a0(void* object);

void FUN_1403ee070(Object* object)
{
    FUN_1400904a0(object->unknown100);
}
}   // namespace f4m_1403ee070

// @f4 0x1403ee090
namespace f4m_1403ee090 {
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  char data[0x10 - 0x8];
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

class TESWorldSpace : public TESForm {
public:
  TESObjectCELL *GetCellFromWorldCoord(const NiPoint3 &aCoord) const;
  void RemoveFromSky(TESObjectREFR *apRef);
};

class TESObjectCELL : public TESForm {
public:
  char data2[0x40 - 0x20];
  unsigned char cCellFlags;
  bool IsInterior() const { return (cCellFlags & 1) != 0; }
};

class Actor;
class TESObjectREFR : public TESForm {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual bool GetEditorLocation(NiPoint3 &arLocation, NiPoint3 &arAngle, TESForm *&arpLocationForm, TESForm *apIgnore);
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void Update3DPosition(bool abWarp);
  char referenceData[0xb8 - 0x20];
  TESObjectCELL *pParentCell;
  TESWorldSpace *GetWorldspace();
  void SetLocationOnReference(const NiPoint3 &arPoint);
  void SetAngleOnReference(const NiPoint3 &arPoint);
  static void MoveRefToNewSpace(TESObjectREFR *apRef, TESObjectCELL *apInterior,
                                TESWorldSpace *apWorld);
  bool MoveToEditorLocation(TESForm *apLocationForm, bool abAllowUnloadedMove);
};

class Actor : public TESObjectREFR {};
inline Actor *AsActor(TESForm *apForm) {
  return apForm->cFormType == 0x41 ? static_cast<Actor *>(apForm) : 0;
}

class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
};
extern TES *DAT_145aa4288;

extern bool GetLocationCellOrWorld(TESForm *apLocation, TESObjectCELL *&arpCell,
                                   TESWorldSpace *&arpWorld);

// src: PC_PDB_2019 0x1403ee090
bool TESObjectREFR::MoveToEditorLocation(TESForm *apLocationForm,
                                         bool abAllowUnloadedMove) {
  NiPoint3 editorLoc;
  NiPoint3 editorAngle;
  TESForm *peditorLocationForm = 0;
  if (GetEditorLocation(editorLoc, editorAngle, peditorLocationForm,
                        apLocationForm)) {
    TESObjectCELL *pcell = 0;
    TESWorldSpace *pworld = 0;
    GetLocationCellOrWorld(peditorLocationForm, pcell, pworld);
    if (pworld)
      pcell = pworld->GetCellFromWorldCoord(editorLoc);
    if (abAllowUnloadedMove || GetFormFlag(10) ||
        (pcell && DAT_145aa4288->IsCellLoaded(pcell, false))) {
      SetLocationOnReference(editorLoc);
      SetAngleOnReference(editorAngle);
      if (pParentCell ? pParentCell->GetFormFlag(13) : false) {
        Actor *pActor = AsActor(this);
        if (pActor) {
          TESWorldSpace *pCurrentWorld = GetWorldspace();
          if (pCurrentWorld)
            pCurrentWorld->RemoveFromSky(this);
        }
      }
      if (pcell && pcell->IsInterior())
        MoveRefToNewSpace(this, pcell, 0);
      else
        MoveRefToNewSpace(this, 0, pworld);
      Update3DPosition(true);
      return true;
    }
  }
  return false;
}
}   // namespace f4m_1403ee090

// @f4 0x1403ee210
namespace f4m_1403ee210 {
class NiAVObject;
class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  char objectData[0x30];
  NiTransform m_kLocal;
};
struct NiUpdateData {
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : fTime(t), pCamera(0), uiFlags(f), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
};
extern void ProcessForwardableRequest(void *, void *);
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
};
class ExtraDataList;
class TESWaterSystem;
class TESObjectREFR;
extern bool FUN_141d70f30(NiAVObject *apObject, bool abRecurse, bool abForce);
extern void FUN_1407df190(TESWaterSystem *self, NiAVObject *apScene);
extern bool FUN_14008b4a0(const ExtraDataList *self, BSSoundHandle &arResult);
extern bool FUN_141ac81f0(const BSSoundHandle *self);
extern bool FUN_141ac8680(BSSoundHandle *self, const NiPoint3 &arPos);
extern TESWaterSystem *DAT_1458d0ab0;
extern bool FUN_140153cc0(const TESObjectREFR *self);
struct GameSettingsFlags {
  char other[0x360];
  unsigned uiFlags;
  bool StoreAttachPos() const { return (uiFlags >> 1) & 1; }
};
extern GameSettingsFlags *DAT_145a73360;
struct LOADED_REF_DATA {
  void *handleList;
  NiAVObject *data3D;
};
struct OBJ_REFR {
  NiPoint3 angle;
  float pad;
  NiPoint3 location;
};
extern __declspec(thread) TESObjectREFR *DAT_146a8c720;
extern __declspec(thread) NiAVObject *DAT_146a8c718;
class TESObjectREFR {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual bool IsInWater();
  char formData[0xb8];
  OBJ_REFR data;
  char pad2[0x14];
  LOADED_REF_DATA *pLoadedData;
  void *pInventoryList;
  ExtraDataList *spExtraList;
  NiAVObject *Get3D() const {
    if (this == DAT_146a8c720)
      return DAT_146a8c718;
    return pLoadedData ? pLoadedData->data3D : 0;
  }
  void DetachFromParentRef3D();
  void AttachToParentRef3D();
  void StoreRefAttachNodeInitialPosition();
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
  virtual void Update3DPosition(bool abWarp);
};
// src: PC_PDB_2019 0x1403ee210
void TESObjectREFR::Update3DPosition(bool abWarp) {
  NiAVObject *obj = Get3D();
  if (obj) {
    DetachFromParentRef3D();
    obj->m_kLocal.m_Translate = data.location;
    NiMatrix3 rot;
    obj->m_kLocal.m_Rotate = GetOrientation(rot);
    if (abWarp)
      FUN_141d70f30(obj, true, false);
    NiUpdateData UpdateData(0.0f, abWarp ? 0 : 0x100);
    ProcessForwardableRequest(obj, &UpdateData);
    if (IsInWater())
      FUN_1407df190(DAT_1458d0ab0, obj);
    BSSoundHandle handle;
    if (FUN_14008b4a0(spExtraList, handle) && FUN_141ac81f0(&handle))
      FUN_141ac8680(&handle, data.location);
    if (FUN_140153cc0(this) && DAT_145a73360->StoreAttachPos())
      StoreRefAttachNodeInitialPosition();
    AttachToParentRef3D();
  }
}
}   // namespace f4m_1403ee210

// @f4 0x1403ee420
namespace f4m_1403ee420 {
extern "C" void* FUN_140098be0(void* self);
extern "C" void* FUN_14009be00(void* self);

struct FUN_1403ee420_Struct {
    uint8_t unk00[0xe0];
    void* unkE0;
    uint8_t unkE8[0x18];
    void* unk100;
};

extern "C" void FUN_1403ee420(FUN_1403ee420_Struct* self)
{
    if (FUN_140098be0(self->unk100) != nullptr) {
        return;
    }
    if (FUN_14009be00(self->unk100) != nullptr) {
        return;
    }
    void* obj = self->unkE0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*);
    Func func = reinterpret_cast<Func>(vtable[0x2e0 / 8]);
    func(obj);
}
}   // namespace f4m_1403ee420

// @f4 0x1403ee9f0
namespace f4m_1403ee9f0 {
class TESTopicInfo;
class BGSDialogueBranch;
class BGSKeyword;
class DialogueItem;
class TESObjectREFR;

enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_MISC = 7,
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_PLAYER_GREETING = 0x58,   // names assumed
    DIALOGUE_SUBTYPE_GREETING = 0x76,
};

// src: PC_PDB_2019 (BSSimpleList<T>)
template <class T>
class BSSimpleList
{
public:
    T item;
    BSSimpleList* pNext;
};

// src: PC_PDB_2019 (TESQuest: its priority at 0xf6)
class TESQuest
{
public:
    char cQuestData[0xf6];
    unsigned char ucPriority;   // 0xf6
};

// src: PC_PDB_2019 (TESTopic: the owning quest at 0x40)
class TESTopic
{
public:
    TESTopicInfo* GetMatchingInfo(bool& arbFound, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, bool abForce, TESTopic* apParentTopic, BSSimpleList<DialogueItem*>* apItems, TESTopicInfo* apPrevious) const throw();

    char cTopicData[0x40];
    TESQuest* pOwnerQuest;   // 0x40
};

// src: PC_PDB_2019 (TESTopicInfo: its topic at 0x20)
class TESTopicInfo
{
public:
    char cInfoData[0x20];
    TESTopic* pParentTopic;   // 0x20
};

// src: PC_PDB_2019 (BGSStoryTeller)
class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword) throw();
};

extern BGSStoryTeller* DAT_1458d0778;   // the story teller

// The greeting override the reference holds (type and name assumed): its topic at 0x30.
struct GreetingOverride
{
    char cData[0x30];
    TESTopic* pTopic;   // 0x30
};

// src: PC_PDB_2019 (TESObjectREFR: the greeting override in vtable slot 95)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual GreetingOverride* GetGreetingOverride();   // slot 95 (+0x2f8)

    TESTopicInfo* GetTopicInfoForPlayerGreeting();
};

class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;   // the player

// The topic info the reference greets the player with: from its greeting override's topic, else from the running
// quests (its greeting, or the player's greeting of it when that quest has priority), else the player-greeting subtype.
// src: PC_PDB_2019 0x1403ee9f0
TESTopicInfo* TESObjectREFR::GetTopicInfoForPlayerGreeting()
{
    TESTopicInfo* pInfo = 0;
    GreetingOverride* pOverride = GetGreetingOverride();
    if (!pOverride)
    {
        TESTopicInfo* pGreeting = DAT_1458d0778->GetRunningQuestTopicInfo(DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_GREETING, this, reinterpret_cast<TESObjectREFR*>(DAT_145aa4388), 0, 0, 0);
        TESTopicInfo* pPlayerGreeting = DAT_1458d0778->GetRunningQuestTopicInfo(DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_GREETING, reinterpret_cast<TESObjectREFR*>(DAT_145aa4388), this, 0, 0, 0);
        if (pGreeting && (!pPlayerGreeting || pPlayerGreeting->pParentTopic->pOwnerQuest->ucPriority <= pGreeting->pParentTopic->pOwnerQuest->ucPriority))
            pInfo = pGreeting;
        else
            pInfo = DAT_1458d0778->GetRunningQuestTopicInfo(DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_PLAYER_GREETING, this, reinterpret_cast<TESObjectREFR*>(DAT_145aa4388), 0, 0, 0);
    }
    else
    {
        TESTopic* pTopic = pOverride->pTopic;
        bool bFound = false;
        if (pTopic)
            pInfo = pTopic->GetMatchingInfo(bFound, this, reinterpret_cast<TESObjectREFR*>(DAT_145aa4388), false, 0, 0, 0);
    }
    return pInfo;
}
}   // namespace f4m_1403ee9f0

// @f4 0x1403eeb50
namespace f4m_1403eeb50 {
extern "C" void* FUN_140152c90(void* self);
extern "C" void* FUN_14008f5c0(void* list);
extern "C" float DAT_14372fb00;

struct Cls_1403eeb50 {
    uint8_t unk00[0x48];
    float f48;
    uint8_t unk4c[0x05];
    uint8_t b51;
};

extern "C" void FUN_1403eeb50(void* self, uint8_t flag)
{
    void* a = FUN_140152c90(self);
    if (a == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(a);
    typedef void* (*Fn)(void*);
    void* b = reinterpret_cast<Fn>(vtbl[0x198 / 8])(a);
    if (b == nullptr) {
        return;
    }
    void* c = FUN_14008f5c0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x100));
    if (c == nullptr) {
        return;
    }
    Cls_1403eeb50* p = static_cast<Cls_1403eeb50*>(c);
    if (flag != 0) {
        p->b51 = 1;
    } else {
        p->f48 = DAT_14372fb00;
    }
}
}   // namespace f4m_1403eeb50

// @f4 0x1403eef00
namespace f4m_1403eef00 {
// Does nothing (an empty override or callback).
void FUN_1403eef00()
{
}
}   // namespace f4m_1403eef00

// @f4 0x1403eef10
namespace f4m_1403eef10 {
class TESObjectREFR;
class TESTopic;
struct TESTopicInfo_1403eef10;
struct AIProcess_1403eef10;
struct DialogueItem_1403eef10;
struct BSFixedStringCS_1403eef10;
struct SubtitleManager_1403eef10;
struct Subobject_1403eef10;
struct LocalArg_1403eef10;

extern TESObjectREFR* DAT_145aa4388;
extern int DAT_145aa4390;
extern SubtitleManager_1403eef10* DAT_1458d0ae0;

void FUN_140153b00(TESObjectREFR* reference, bool flag);
void FUN_140ca07d0(DialogueItem_1403eef10* item);
void FUN_140ca0a90(DialogueItem_1403eef10* item);
bool FUN_140ca0ba0(DialogueItem_1403eef10* item);
void FUN_140ca0c40(DialogueItem_1403eef10* item, int result, bool flag);
bool FUN_14061a310(TESTopic* topic, DialogueItem_1403eef10& item,
                   TESObjectREFR* speaker, TESObjectREFR* listener,
                   TESTopicInfo_1403eef10* info, TESTopic* topicPtr, void* list);
bool FUN_140e3b300(AIProcess_1403eef10* process);
void FUN_140d892e0(TESObjectREFR* actor, bool flag);
void FUN_140e39650(AIProcess_1403eef10* process, TESObjectREFR* actor, bool first, bool second);
bool FUN_140e2aaa0(AIProcess_1403eef10* process, TESObjectREFR* actor,
                   TESTopic* topic, TESTopicInfo_1403eef10* info,
                   bool a, bool b, bool c, bool d);
const BSFixedStringCS_1403eef10& FUN_140e3a0f0(AIProcess_1403eef10* process);
void FUN_1412b2f70(SubtitleManager_1403eef10* manager, TESObjectREFR* actor,
                   const BSFixedStringCS_1403eef10& subtitle, TESTopicInfo_1403eef10* info, bool flag);
void FUN_14047f6e0(TESObjectREFR* reference, TESTopic* topic);
DialogueItem_1403eef10* FUN_14061a200(TESTopic* topic, TESObjectREFR* reference,
                                      TESObjectREFR* speaker, TESTopicInfo_1403eef10* info,
                                      TESTopic* topicPtr, void* list);
void FUN_14047f6b0(TESObjectREFR* reference, DialogueItem_1403eef10* dialogue,
                   TESObjectREFR* speaker, TESTopicInfo_1403eef10* info);
void FUN_1403ee470(TESObjectREFR* reference, LocalArg_1403eef10* arg,
                   TESTopic* topic, TESObjectREFR* player, void* a, void* b);

struct Subobject_1403eef10 {
    virtual void unk000() {}
    virtual void unk008() {}
    virtual void unk010() {}
    virtual void unk018() {}
    virtual void unk020() {}
    virtual void unk028() {}
    virtual void unk030() {}
    virtual void unk038() {}
    virtual void unk040() {}
    virtual void unk048() {}
    virtual void unk050() {}
    virtual void unk058() {}
    virtual void unk060() {}
    virtual void unk068() {}
    virtual void unk070() {}
    virtual void unk078() {}
    virtual void unk080() {}
    virtual void unk088() {}
    virtual void unk090() {}
    virtual void unk098() {}
    virtual void unk0a0() {}
    virtual void unk0a8() {}
    virtual void unk0b0() {}
    virtual void unk0b8() {}
    virtual void unk0c0() {}
    virtual void unk0c8() {}
    virtual void unk0d0() {}
    virtual void unk0d8() {}
    virtual void unk0e0() {}
    virtual void unk0e8() {}
    virtual void unk0f0() {}
    virtual void unk0f8() {}
    virtual void unk100() {}
    virtual void unk108() {}
    virtual void unk110() {}
    virtual void unk118() {}
    virtual uint32_t unk120() { return 0; }
};

class TESObjectREFR {
public:
    virtual void unk000() {}
    virtual void unk008() {}
    virtual void unk010() {}
    virtual void unk018() {}
    virtual void unk020() {}
    virtual void unk028() {}
    virtual void unk030() {}
    virtual void unk038() {}
    virtual void unk040() {}
    virtual void unk048() {}
    virtual void unk050() {}
    virtual void unk058() {}
    virtual void unk060() {}
    virtual void unk068() {}
    virtual void unk070() {}
    virtual void unk078() {}
    virtual void unk080() {}
    virtual void unk088() {}
    virtual void unk090() {}
    virtual void unk098() {}
    virtual void unk0a0() {}
    virtual void unk0a8() {}
    virtual void unk0b0() {}
    virtual void unk0b8() {}
    virtual void unk0c0() {}
    virtual void unk0c8() {}
    virtual void unk0d0() {}
    virtual void unk0d8() {}
    virtual void unk0e0() {}
    virtual void unk0e8() {}
    virtual void unk0f0() {}
    virtual void unk0f8() {}
    virtual void unk100() {}
    virtual void unk108() {}
    virtual void unk110() {}
    virtual void unk118() {}
    virtual void unk120() {}
    virtual void unk128() {}
    virtual void unk130() {}
    virtual void unk138() {}
    virtual void unk140() {}
    virtual void unk148() {}
    virtual void unk150() {}
    virtual void unk158() {}
    virtual void unk160() {}
    virtual void unk168() {}
    virtual void unk170() {}
    virtual void unk178() {}
    virtual void unk180() {}
    virtual void unk188() {}
    virtual void unk190() {}
    virtual void unk198() {}
    virtual void unk1a0() {}
    virtual void unk1a8() {}
    virtual void unk1b0() {}
    virtual void unk1b8() {}
    virtual void unk1c0() {}
    virtual void unk1c8() {}
    virtual void unk1d0() {}
    virtual void unk1d8() {}
    virtual void unk1e0() {}
    virtual void unk1e8() {}
    virtual void unk1f0() {}
    virtual void unk1f8() {}
    virtual void unk200() {}
    virtual void unk208() {}
    virtual void unk210() {}
    virtual void unk218() {}
    virtual void unk220() {}
    virtual void unk228() {}
    virtual void unk230() {}
    virtual void unk238() {}
    virtual void unk240() {}
    virtual void unk248() {}
    virtual void unk250() {}
    virtual void unk258() {}
    virtual void unk260() {}
    virtual void unk268() {}
    virtual void unk270() {}
    virtual void unk278() {}
    virtual void unk280() {}
    virtual void unk288() {}
    virtual void unk290() {}
    virtual void unk298() {}
    virtual void unk2a0() {}
    virtual void unk2a8() {}
    virtual void unk2b0() {}
    virtual void unk2b8() {}
    virtual void unk2c0() {}
    virtual void unk2c8() {}
    virtual void unk2d0() {}
    virtual void unk2d8() {}
    virtual void unk2e0() {}
    virtual void unk2e8() {}
    virtual void unk2f0() {}
    virtual void unk2f8() {}
    virtual void unk300() {}
    virtual void unk308() {}
    virtual void unk310() {}
    virtual void unk318() {}
    virtual void unk320() {}
    virtual void unk328() {}
    virtual void unk330() {}
    virtual void unk338() {}
    virtual void unk340() {}
    virtual void unk348() {}
    virtual void unk350() {}
    virtual void unk358() {}
    virtual void unk360() {}
    virtual void unk368() {}
    virtual void unk370() {}
    virtual void unk378() {}
    virtual void unk380() {}
    virtual void unk388() {}
    virtual void unk390() {}
    virtual void unk398() {}
    virtual void unk3a0() {}
    virtual void unk3a8() {}
    virtual void unk3b0() {}
    virtual void unk3b8() {}
    virtual void unk3c0() {}
    virtual void unk3c8() {}
    virtual void unk3d0() {}
    virtual void unk3d8() {}
    virtual void unk3e0() {}
    virtual void unk3e8() {}
    virtual void unk3f0() {}
    virtual void unk3f8() {}
    virtual void unk400() {}
    virtual void unk408() {}
    virtual void unk410() {}
    virtual void unk418() {}
    virtual void unk420() {}
    virtual void unk428() {}
    virtual void unk430() {}
    virtual void unk438() {}
    virtual void unk440() {}
    virtual void unk448() {}
    virtual void unk450() {}
    virtual void unk458() {}
    virtual uint64_t unk460() { return 0; }
    virtual void unk468() {}
    virtual void unk470() {}
    virtual void unk478() {}
    virtual void unk480() {}
    virtual void unk488() {}
    virtual void unk490() {}
    virtual void unk498() {}
    virtual void unk4a0() {}
    virtual void unk4a8() {}
    virtual void unk4b0() {}
    virtual void unk4b8() {}
    virtual void unk4c0() {}
    virtual void unk4c8() {}
    virtual void unk4d0() {}
    virtual void unk4d8() {}
    virtual void unk4e0() {}
    virtual void unk4e8() {}
    virtual void unk4f0() {}
    virtual void unk4f8() {}
    virtual void unk500() {}
    virtual void unk508() {}
    virtual void unk510() {}
    virtual void unk518() {}
    virtual void unk520() {}
    virtual void unk528() {}
    virtual void unk530() {}
    virtual void unk538() {}
    virtual void unk540() {}
    virtual void unk548() {}
    virtual void unk550() {}
    virtual void unk558() {}
    virtual void unk560() {}
    virtual void unk568() {}
    virtual void unk570() {}
    virtual void unk578() {}
    virtual void unk580() {}
    virtual void unk588() {}
    virtual void unk590() {}
    virtual void unk598() {}
    virtual void unk5a0() {}
    virtual void unk5a8() {}
    virtual void unk5b0() {}
    virtual void unk5b8() {}
    virtual void unk5c0() {}
    virtual void unk5c8() {}
    virtual void unk5d0() {}
    virtual void unk5d8() {}
    virtual void unk5e0() {}
    virtual void unk5e8() {}
    virtual void unk5f0() {}
    virtual void unk5f8() {}
    virtual bool unk600(int arg) { return false; }

    uint8_t unk08[0x12];                    
    uint8_t formType;                       
    uint8_t unk1b[0x10d];                   
    Subobject_1403eef10 subobject;          
    uint8_t pad130[0x1a0];                  
    uint32_t flags;                         
    uint8_t unk2d4[0x2c];                   
    AIProcess_1403eef10* aiProcess;         
    uint8_t pad308[0x74];                   
    int unk37c;                             
    // src: PC_PDB_2019 0x1403eef10
    void SayForceGoodbyeGreetingToPlayer(TESTopic*, bool, bool);
};

struct DialogueItem_1403eef10 {
    uint8_t unk00[0x18];                    
    TESTopicInfo_1403eef10* unk18;
    uint8_t pad[0x18];
};

struct LocalArg_1403eef10 {
    int32_t unk00;                          
    uint16_t unk04;                         
};

void TESObjectREFR::SayForceGoodbyeGreetingToPlayer(TESTopic* topic, bool arg3, bool arg4) // src: PC_PDB_2019 0x1403eef10
{
    TESObjectREFR* actor = (this->formType == 0x41) ? this : 0;
    if (actor != 0)
    {
        if (actor->aiProcess != 0 && !actor->unk600(0))
        {
            DialogueItem_1403eef10 item;
            FUN_140ca07d0(&item);
            bool queued = FUN_14061a310(topic, item, actor, DAT_145aa4388, 0, 0, 0);
            actor->flags |= 0x80;
            actor->unk37c = DAT_145aa4390;
            if (actor->subobject.unk120() == 0 && FUN_140e3b300(actor->aiProcess))
            {
                FUN_140d892e0(actor, false);
                FUN_140e39650(actor->aiProcess, actor, true, false);
            }
            if (queued)
            {
                FUN_140e2aaa0(actor->aiProcess, actor, topic, item.unk18, arg3, true, true, false);
                FUN_140ca0ba0(&item);
                FUN_140ca0c40(&item, 0, false);
                FUN_140ca0c40(&item, 1, false);
            }
            if (FUN_140e3b300(actor->aiProcess))
            {
                SubtitleManager_1403eef10* manager = DAT_1458d0ae0;
                const BSFixedStringCS_1403eef10& subtitle = FUN_140e3a0f0(actor->aiProcess);
                FUN_1412b2f70(manager, actor, subtitle, 0, true);
            }
            FUN_140ca0a90(&item);
        }
    }
    else
    {
        uint64_t virtualResult = this->unk460();
        TESObjectREFR* actor2 = (this->formType == 0x41) ? this : 0;
        if (actor2 != 0 && virtualResult != 0)
        {
            FUN_14047f6e0(this, topic);
            DialogueItem_1403eef10* dialogue = FUN_14061a200(topic, this, 0, 0, 0, 0);
            if (dialogue != 0)
                FUN_14047f6b0(this, dialogue, 0, 0);
            LocalArg_1403eef10 local;
            local.unk00 = -1;
            local.unk04 = 0;
            FUN_1403ee470(this, &local, topic, DAT_145aa4388, 0, 0);
        }
    }
    FUN_140153b00(this, true);
}
}   // namespace f4m_1403eef10
