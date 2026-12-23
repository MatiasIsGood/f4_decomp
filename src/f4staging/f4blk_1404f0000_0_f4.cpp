// src/f4staging/f4blk_1404f0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1404f01a0
namespace f4m_1404f01a0 {
struct FORM;
struct BSTDefaultScatterTable;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class BGSLocation;
class DialogueResponse;
class ActorCause;
class TESBoundObject;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
template <class Key, class Value, class Table> class BSTHashMap;

template<class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {};

class BSHandleRefObject : public NiRefObject {
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle { public: uint32_t iBits; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool bNotifying;
};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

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
    virtual void UnknownVirtual050();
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
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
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
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void SetEquipStateLocked(TESBoundObject* object, bool locked);

    bool WearingObject(TESBoundObject* object, unsigned int* stackIndex) const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

enum ITEM_REMOVE_REASON { kRemoveMe = 4 }; // Enumerator name inferred.
extern "C" void FUN_141b10fc0(BSTArrayBase*);

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    unsigned int uiCapacity;
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeapBuffer;
        char cLocalBuffer[N]; // Inline storage for stack indices.
    };
};

template<class T, unsigned int N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > :
    public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    ~BSTArray() {
        if ((this->uiCapacity & 0x80000000u) || this->pHeapBuffer) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

struct TESObjectREFR::RemoveItemData {
    RemoveItemData(TESBoundObject*, int, ITEM_REMOVE_REASON, unsigned int, TESObjectREFR*,
                   const NiPoint3*, const NiPoint3*);
    // Member names inferred from constructor arguments.
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16> > stackIndices;
    TESBoundObject* object;
    int count;
    ITEM_REMOVE_REASON reason;
    TESObjectREFR* container;
    const NiPoint3* position;
    const NiPoint3* rotation;
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
    void CheckForQuestTargetUpdate(TESObjectREFR*);
};

extern "C" PlayerCharacter* DAT_145aa4388;

namespace SendUIMessage {
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>&, const TESBoundObject*);
}

struct SCRIPT_PARAMETER;
class ScriptLocals;
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&, TESObjectREFR*,
                                TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool RemoveMeFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                 Script*, ScriptLocals*, float&, unsigned int&);
};

// src: PC_PDB_2019 0x1404f01a0
bool Script::RemoveMeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESObjectREFR* pContainer = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                        apScript, apScriptLocals, &pContainer))
        return false;
    if (apRefObject && apContainer) {
        Actor* actor = dynamic_cast<Actor*>(apContainer);
        unsigned int uiequippedStackIdx = 0;
        if (actor && actor->WearingObject(apRefObject->data.pObjectReference, &uiequippedStackIdx))
            apContainer->SetEquipStateLocked(apRefObject->data.pObjectReference, false);

        TESObjectREFR::RemoveItemData data(apRefObject->data.pObjectReference, 1, kRemoveMe,
                                           uiequippedStackIdx, pContainer, 0, 0);
        apContainer->RemoveItem(data);
        DAT_145aa4388->CheckForQuestTargetUpdate(apRefObject);
        SendUIMessage::SendInventoryUpdateMessage(apRefObject->GetHandle(), 0);
        return false;
    }
    return true;
}
}   // namespace f4m_1404f01a0

// @f4 0x1404f0320
namespace f4m_1404f0320 {
void FUN_141b10d00(void* object);
void FUN_141b10fc0(void* object);

class TESForm;
class TESBoundObject;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
    void* heap;
    void* pad10;
};

struct ObjectRefHandle {
    ObjectRefHandle() : handle(0) {}
    uint32_t handle;
};

class TESObjectREFR;

struct RemoveItemData {
    RemoveItemData(TESBoundObject* obj, int cnt, int why)
    {
        stackData.capacity = 0;
        stackData.local = 1;
        FUN_141b10d00((char*)this + 0x18);
        object = obj;
        count = cnt;
        reason = why;
        otherContainer = 0;
        dropLoc = 0;
        rotate = 0;
    }
    ~RemoveItemData()
    {
        if (stackData.local || stackData.heap) {
            stackData.Deallocate();
            size = 0;
        }
        FUN_141b10fc0((char*)this + 0x18);
    }

    BSTSmallArrayHeapAllocatorCore stackData;
    uint32_t size;
    TESBoundObject* object;
    int count;
    int reason;
    TESObjectREFR* otherContainer;
    void* dropLoc;
    void* rotate;
};

class TESObjectREFR {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& data);

    char pad08[0xe0 - 8];
    TESBoundObject* objectReference;
};

class PlayerCharacter {
public:
    void CheckForQuestTargetUpdate(TESObjectREFR* ref);
};

extern PlayerCharacter* DAT_145aa4388;

class Script {
public:
    static bool DropMeFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404f0320
bool Script::DropMeFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    if (!apRefObject || !apContainer)
        return true;

    RemoveItemData data(apRefObject->objectReference, 1, 3);
    apContainer->RemoveItem(data);
    DAT_145aa4388->CheckForQuestTargetUpdate(apRefObject);
    return false;
}
}   // namespace f4m_1404f0320

// @f4 0x1404f09f0
namespace f4m_1404f09f0 {
class BSFixedString;
class Script;
class ScriptLocals;
class TESForm;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
extern bool FUN_1404e37d0(struct SCRIPT_PARAMETER const *arg0, char const *arg1,
                          unsigned int &arg2, class TESObjectREFR *arg3,
                          class TESObjectREFR *arg4, class Script *arg5,
                          class ScriptLocals *arg6, ...);
enum UI_MESSAGE_TYPE { UI_MESSAGE_UPDATE = 0 };
class UIMessageQueue;
extern UIMessageQueue *DAT_1458d0ac8;
class UIMessageQueue {
public:
  static UIMessageQueue *GetSingleton() { return DAT_1458d0ac8; }
  void AddMessage(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType);
};
namespace InterfaceStrings {
const BSFixedString &QMapMenu();
}
class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...);
};
extern UIMessageQueue *DAT_1458d0ac8;
extern ConsoleLog *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
template <class T> struct FormArray {
  T *data;
  uint32_t capacity;
  uint32_t pad;
  BSTArrayBase base;
  bool empty() const { return base.size == 0; }
  T *begin() const { return empty() ? 0 : data; }
  T *end() const { return empty() ? 0 : data + base.size; }
};
class TESDataHandler {
public:
  char pad[0x758];
  FormArray<TESForm *> mapMarkers;
};
extern TESDataHandler *DAT_1458cf080;
struct ScrapStorage {
  void *heap;
  void *data;
  unsigned capacity;
  ScrapStorage() : heap(0), data(0), capacity(0) {}
  void FUN_141b114b0();
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
template <class T> struct ScrapArray : ScrapStorage {
  BSTArrayBase array;
  ScrapArray() { FUN_141b10d00(&array); }
  ~ScrapArray() {
    if (data) {
      FUN_141b114b0();
      array.size = 0;
    }
    FUN_141b10fc0(&array);
  }
};
struct ModifyMapMarkerFunctor {
  ScrapArray<TESObjectREFR *> refs;
  int iShowAll;
  int iTurnOn;
  int iEnableTravel;
  ModifyMapMarkerFunctor(const int &aiTurnOn, const int &aiShowAll, const int &aiEnableTravel) {
    iTurnOn = aiTurnOn;
    iShowAll = aiShowAll;
    iEnableTravel = aiEnableTravel;
  }
  int FUN_140516490(TESForm *apForm);
};
class Script {
public:
  static bool ToggleMapMarkersFunction(const SCRIPT_PARAMETER *apParameters,
                                       const char *apCompiledParams,
                                       TESObjectREFR *apRefObject,
                                       TESObjectREFR *apContainer,
                                       Script *apScript,
                                       ScriptLocals *apScriptLocals,
                                       float &afReturnValue,
                                       unsigned &auiOffset);
};
// src: PC_PDB_2019 0x1404f09f0
bool Script::ToggleMapMarkersFunction(const SCRIPT_PARAMETER *apParameters,
                                      const char *apCompiledParams,
                                      TESObjectREFR *apRefObject,
                                      TESObjectREFR *apContainer,
                                      Script *apScript,
                                      ScriptLocals *apScriptLocals,
                                      float &afReturnValue, unsigned &auiOffset) {
  int iturnon = 1;
  int ienabletravel = 1;
  int ishowall = 1;
  if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &iturnon,
                     &ienabletravel, &ishowall))
    return false;
  ModifyMapMarkerFunctor func(iturnon, ishowall, ienabletravel);
  for (TESForm *form : DAT_1458cf080->mapMarkers) {
    if (form && !func.FUN_140516490(form))
      break;
  }
  UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QMapMenu(), UI_MESSAGE_UPDATE);
  if (DAT_146a8c830)
    DAT_1458e0ae0->PrintLine("All map markers %s",
                             iturnon > 0 ? "shown." : "hidden.");
  return true;
}
}   // namespace f4m_1404f09f0
