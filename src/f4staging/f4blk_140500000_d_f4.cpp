// src/f4staging/f4blk_140500000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"

// @f4 0x14050d5d0
namespace f4m_14050d5d0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

class BGSArtObject;
class ModelReferenceEffect;
class NiAVObject;
class ScriptLocals;
class ShaderReferenceEffect;
class TESEffectShader;
class TESObjectCELL;
class TESObjectREFR;
struct SCRIPT_PARAMETER;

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
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual void v79();
  virtual void v80();
  virtual void v81();
  virtual void v82();
  virtual void v83();
  virtual void v84();
  virtual void v85();
  virtual void v86();
  virtual void v87();
  virtual void v88();
  virtual void v89();
  virtual void v90();
  virtual void v91();
  virtual void v92();
  virtual void v93();
  virtual void v94();
  virtual void v95();
  virtual void v96();
  virtual void v97();
  virtual void v98();
  virtual void v99();
  virtual void v100();
  virtual void v101();
  virtual void v102();
  virtual void v103();
  virtual void v104();
  virtual void v105();
  virtual void v106();
  virtual void v107();
  virtual void v108();
  virtual void v109();
  virtual void v110();
  virtual void v111();
  virtual void v112();
  virtual void v113();
  virtual void v114();
  virtual void v115();
  virtual void v116();
  virtual void v117();
  virtual void v118();
  virtual void v119();
  virtual void v120();
  virtual void v121();
  virtual void v122();
  virtual void v123();
  virtual void v124();
  virtual void v125();
  virtual void v126();
  virtual void v127();
  virtual void v128();
  virtual void v129();
  virtual void v130();
  virtual void v131();
  virtual void v132();
  virtual void v133();
  virtual void v134();
  virtual void v135();
  virtual void v136();
  virtual void v137();
  virtual void v138();
  virtual void v139();
  virtual NiAVObject *Get3D() const;
  char refData[0xb8 - 8];
  TESObjectCELL *parentCell;
};

class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered);
};

class BGSReferenceEffect {
public:
  char formData[0x20];
  BGSArtObject *pArtObject;
  TESEffectShader *pEffectShader;
  unsigned uiFlags;
};

class ReferenceEffect {
public:
  template <class TArt, class TEffect>
  static TEffect *InstantiateTransientHitEffect(TESObjectREFR *apRefObject, TArt *apArt, float afTime,
                                                TESObjectREFR *apFacingTarget, bool abAttachToCamera,
                                                bool abInheritRotation, NiAVObject *ap3D, bool abInterfaceEffect);
};

extern TES *DAT_145aa4288;
extern TESObjectREFR *DAT_145aa4388;
extern float DAT_142c4b1f0;

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *params, const char *compiled, unsigned &offset,
                              TESObjectREFR *reference, TESObjectREFR *container, Script *script,
                              ScriptLocals *locals, ...);
  static bool PlayReferenceEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset);
};

// src: PC_PDB_2019 0x14050d5d0
bool Script::PlayReferenceEffect(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned &auiOffset) {
  BGSReferenceEffect *peffect = 0;
  float ftime = DAT_142c4b1f0;
  TESObjectREFR *pfacingTarget = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &peffect, &ftime, &pfacingTarget))
    return false;
  if (!apRefObject)
    apRefObject = DAT_145aa4388;
  if (DAT_145aa4288->IsCellLoaded(apRefObject->parentCell, false) && apRefObject->Get3D() && peffect) {
    MemoryContextScope context(0x5c);
    if (pfacingTarget && !(peffect->uiFlags & 1))
      pfacingTarget = 0;
    BGSArtObject *part = peffect->pArtObject;
    TESEffectShader *pshader = peffect->pEffectShader;
    if (part)
      ReferenceEffect::InstantiateTransientHitEffect<BGSArtObject, ModelReferenceEffect>(
          apRefObject, part, ftime, pfacingTarget, (peffect->uiFlags >> 1) & 1, (peffect->uiFlags >> 2) & 1, 0, false);
    if (pshader)
      ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(
          apRefObject, pshader, ftime, pfacingTarget, false, false, 0, false);
  }
  return true;
}
}   // namespace f4m_14050d5d0

// @f4 0x14050de40
namespace f4m_14050de40 {
struct FORM;
struct FORM_GROUP;
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESFile;
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; }; // member name inferred
class BaseFormComponent;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
struct BSTDefaultScatterTable;
template<class K, class V, class Table> class BSTHashMap;

class TESForm
{
public:
    // Unknown virtuals retain their offsets in the primary table.
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual TESFile* GetFile(int index);
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual bool IsFlagged() const;
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void SetOnLocalMap(bool visible);
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual bool IsWater() const;
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void CreateGroupData(FORM*, FORM_GROUP*);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
};
class TESQuest;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
namespace BGSMod { namespace Template { class Item; } }

struct ConditionCheckParams {
    explicit ConditionCheckParams(TESObjectREFR*);
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5]; // Additional forms used by the condition.
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

class BSStringPool { public: class Entry; };
class BSFixedString {
public:
    explicit BSFixedString(const char*);
    ~BSFixedString();
private:
    BSStringPool::Entry* pData;
};

class ConsoleLog {
public:
    void PrintLine(const char*, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&, TESObjectREFR*,
                                TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool GetGraphVariableIntConditionFunction(ConditionCheckParams&, void*, void*, float&);
    static bool GetGraphVariableIntFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*,
                                           TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned int&);
};

// src: PC_PDB_2019 0x14050de40
bool Script::GetGraphVariableIntFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& arReturnValue, unsigned int& arOffset)
{
    char pstring[260]; // Parsed graph variable name.
    bool result = true;
    if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer,
                         apScript, apScriptLocals, pstring)) {

        if (apRefObject) {
            ConditionCheckParams kdata(apRefObject);
            BSFixedString param(pstring);
            result = GetGraphVariableIntConditionFunction(kdata, &param, nullptr, arReturnValue);
        }
        if (DAT_146a8c830 && result) {
            DAT_1458e0ae0->PrintLine("GetGraphVariableInt >> %0.2f", arReturnValue);
            return result;
        } else if (DAT_146a8c830)
            DAT_1458e0ae0->PrintLine("GetGraphVariableInt: Variable '%s' was not found for ref %s %08X",
                pstring, apRefObject ? apRefObject->GetFormEditorID() : "None",
                apRefObject ? apRefObject->iFormID : 0);
        return result;
    }
    return false;
}
}   // namespace f4m_14050de40

// @f4 0x14050dfb0
namespace f4m_14050dfb0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
struct ConditionCheckParams;

class TESObjectREFR
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0a();
    virtual void Slot0b();
    virtual void Slot0c();
    virtual void Slot0d();
    virtual void Slot0e();
    virtual void Slot0f();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1a();
    virtual void Slot1b();
    virtual void Slot1c();
    virtual void Slot1d();
    virtual void Slot1e();
    virtual void Slot1f();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2a();
    virtual void Slot2b();
    virtual void Slot2c();
    virtual void Slot2d();
    virtual void Slot2e();
    virtual void Slot2f();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual const char* GetFormEditorID() const;

    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
};

struct ConditionCheckParams
{
    void* data[13];
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

private:
    const char* data;
};

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& arOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool GetGraphVariableFloatConditionFunction(ConditionCheckParams& arParams, void* apParam1,
                                                       void* apParam2, float& arResult);
    static bool GetGraphVariableFloatFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                              Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue,
                                              unsigned int& arOffset);
};

ConditionCheckParams* FUN_14072a7d0(ConditionCheckParams* params, TESObjectREFR* subject);

extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9b970[];
extern __declspec(thread) bool DAT_146a8c830;

// src: PC_PDB_2019 0x14050dfb0
bool Script::GetGraphVariableFloatFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                           TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                           Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue,
                                           unsigned int& arOffset)
{
    bool bResult = true;
    char pstring[260];
    if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript,
                        apScriptLocals, pstring))
    {
        if (apRefObject)
        {
            ConditionCheckParams param;
            FUN_14072a7d0(&param, apRefObject);
            BSFixedString kdata(pstring);
            bResult = GetGraphVariableFloatConditionFunction(param, &kdata, 0, arReturnValue);
        }

        if (DAT_146a8c830 && bResult)
            DAT_1458e0ae0->PrintLine("GetGraphVariableFloat >> %0.2f", arReturnValue);
        else if (DAT_146a8c830)
            DAT_1458e0ae0->PrintLine(DAT_142c9b970, pstring, apRefObject ? apRefObject->GetFormEditorID() : "None",
                                     apRefObject ? apRefObject->formID : 0);
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
}   // namespace f4m_14050dfb0
