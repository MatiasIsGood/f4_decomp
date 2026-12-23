// src/f4staging/f4blk_1402c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1402c6050
#pragma push_macro("BGSDialogueBranch_1402c6050")
#pragma push_macro("BGSKeyword_1402c6050")
#pragma push_macro("BGSSceneActionPlayerDialogue_1402c6050")
#pragma push_macro("BGSScene_1402c6050")
#pragma push_macro("BGSStoryTeller_1402c6050")
#pragma push_macro("BSHandleRefObject_1402c6050")
#pragma push_macro("FUN_1402c6050")
#pragma push_macro("SmartPtr_14000ac90_1402c6050")
#pragma push_macro("TESObjectREFR_1402c6050")
#pragma push_macro("TESQuest_1402c6050")
#pragma push_macro("TESTopicInfo_1402c6050")
#pragma push_macro("TESTopic_1402c6050")
namespace f4m_1402c6050 {
// addr: 0x1402c6050
// src: Fallout 4 PC_PDB_2019 0x1402c6050

#define SmartPtr_14000ac90_1402c6050 SmartPtr_14000ac90
#define BSHandleRefObject_1402c6050 BSHandleRefObject
#define TESObjectREFR_1402c6050 TESObjectREFR
#define TESQuest_1402c6050 TESQuest
#define BGSScene_1402c6050 BGSScene
#define TESTopic_1402c6050 TESTopic
#define TESTopicInfo_1402c6050 TESTopicInfo
#define BGSKeyword_1402c6050 BGSKeyword
#define BGSDialogueBranch_1402c6050 BGSDialogueBranch
#define BGSStoryTeller_1402c6050 BGSStoryTeller
#define BGSSceneActionPlayerDialogue_1402c6050 BGSSceneActionPlayerDialogue

struct TESTopic_1402c6050;
struct BGSKeyword_1402c6050;
struct BGSDialogueBranch_1402c6050;
struct BGSStoryTeller_1402c6050;

#define FUN_1402c6050 ReleaseHandleRef
struct BSHandleRefObject_1402c6050
{
    void** vtable;
    volatile long refCount;
    void FUN_1402c6050()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            ((void(__stdcall*)(BSHandleRefObject_1402c6050*))vtable[1])(this);
    }
};
#undef FUN_1402c6050

struct TESObjectREFR_1402c6050
{
    char pad00[0x20];
    BSHandleRefObject_1402c6050 handleRef;
};

struct SmartPtr_14000ac90_1402c6050
{
    TESObjectREFR_1402c6050* ptr;
};

struct ObjectRefHandle_1402c6050
{
    unsigned int value;
};

unsigned __int64 FUN_1405dcf60(void* quest, unsigned int* out, unsigned int alias);
bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90_1402c6050& out);

struct TESQuest_1402c6050
{
    char pad00[0xa8];
};

struct BGSScene_1402c6050
{
    char pad00[0xa8];
    TESQuest_1402c6050* quest;
};

struct TESTopicInfo_1402c6050
{
    char pad00[0x20];
    TESTopic_1402c6050* topic;
};

TESTopicInfo_1402c6050* FUN_1407fa8e0(void* storyTeller, int type, int subtype,
    TESObjectREFR_1402c6050* speaker, TESObjectREFR_1402c6050* target,
    TESTopic_1402c6050* topic, BGSDialogueBranch_1402c6050* branch, BGSKeyword_1402c6050* keyword);

extern void* DAT_145aa4388;
extern unsigned int DAT_1436e0238[];
extern void* DAT_1458d0778;

struct BGSSceneActionPlayerDialogue_1402c6050
{
    char pad00[8];
    unsigned int alias;
    unsigned int pad0c;
    unsigned int flags;
    char pad14[0x20 - 0x14];
    TESTopic_1402c6050* topics20[4];
    BGSKeyword_1402c6050* keywords40[4];
    char pad60[0x98 - 0x60];
    TESTopic_1402c6050* topics98[4];
    BGSKeyword_1402c6050* keywordsB8[4];
    char padD8[8];
    int responseType;
};

TESTopic_1402c6050* FUN_1402c6050(const BGSSceneActionPlayerDialogue_1402c6050* self,
    const BGSScene_1402c6050* scene, TESObjectREFR_1402c6050* target)
{
    TESTopic_1402c6050* result = 0;
    unsigned int handle;
    unsigned __int64 handleValue = FUN_1405dcf60(scene->quest, &handle, self->alias);
    SmartPtr_14000ac90_1402c6050 smart;
    smart.ptr = 0;
    ResolveHandle_14000ac90((const unsigned int*)handleValue, smart);

    int response = self->responseType;
    if (response != 4)
    {
        if (target != (TESObjectREFR_1402c6050*)DAT_145aa4388)
        {
            if ((self->flags & DAT_1436e0238[response]) != 0)
            {
                BGSKeyword_1402c6050* keyword = self->keywords40[response];
                int subtype = keyword ? 0 : 2;
                TESTopicInfo_1402c6050* info = FUN_1407fa8e0(DAT_1458d0778, 0, subtype,
                    (TESObjectREFR_1402c6050*)DAT_145aa4388, target, 0, 0, keyword);
                if (info)
                    result = info->topic;
            }
            else
                result = self->topics20[response];
        }
        else
        {
            if ((self->flags & DAT_1436e0238[response + 4]) != 0)
            {
                int subtype = self->keywordsB8[response] ? 0 : 2;
                TESTopicInfo_1402c6050* info = FUN_1407fa8e0(DAT_1458d0778, 0, subtype,
                    (TESObjectREFR_1402c6050*)DAT_145aa4388, target, 0, 0, 0);
                if (info)
                    result = info->topic;
            }
            else
                result = self->topics98[response];
        }
    }
    if (smart.ptr)
        smart.ptr->handleRef.ReleaseHandleRef();
    return result;
}
}   // namespace f4m_1402c6050
#pragma pop_macro("BGSDialogueBranch_1402c6050")
#pragma pop_macro("BGSKeyword_1402c6050")
#pragma pop_macro("BGSSceneActionPlayerDialogue_1402c6050")
#pragma pop_macro("BGSScene_1402c6050")
#pragma pop_macro("BGSStoryTeller_1402c6050")
#pragma pop_macro("BSHandleRefObject_1402c6050")
#pragma pop_macro("FUN_1402c6050")
#pragma pop_macro("SmartPtr_14000ac90_1402c6050")
#pragma pop_macro("TESObjectREFR_1402c6050")
#pragma pop_macro("TESQuest_1402c6050")
#pragma pop_macro("TESTopicInfo_1402c6050")
#pragma pop_macro("TESTopic_1402c6050")

// @f4 0x1402c63c0
namespace f4m_1402c63c0 {
// src: PC_PDB_2019 0x1402c63c0 (declaration types; members are read and written at byte offsets)

extern float DAT_142c4b7a8;
extern uint64_t DAT_145aa4388;
bool FUN_140ca0c00(uint8_t*);
float FUN_140d7a4e0(uint8_t*);
uint8_t* FUN_140e3ab30(uint8_t*);

float FUN_1402c63c0(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    bool r3;
    uint64_t t4;
    if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0xe) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0x19) & (uint8_t)0x1) != (uint8_t)0x0)) {
            t0 = DAT_145aa4388;
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x300);
            r2 = FUN_140e3ab30((uint8_t*)t1);
            if (((uint64_t)r2 != (uint64_t)0)) {
                r3 = FUN_140ca0c00(r2);
                if (((uint8_t)r3 == (uint8_t)0x0)) {
                    t4 = DAT_145aa4388;
                    return FUN_140d7a4e0((uint8_t*)t4);
                } else {
                    return 0.0f;
                }
            } else {
                return DAT_142c4b7a8;
            }
        } else {
            return 0.0f;
        }
    } else {
        return DAT_142c4b7a8;
    }
}
}   // namespace f4m_1402c63c0

// @f4 0x1402c6430
namespace f4m_1402c6430 {
void FUN_14061aaf0(void*, void*);

int FUN_1402c6430(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14061aaf0(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_1402c6430

// @f4 0x1402c6460
namespace f4m_1402c6460 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1402c6460(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402c6460

// @f4 0x1402c6490
namespace f4m_1402c6490 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1402c6490(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402c6490

// @f4 0x1402c64d0
namespace f4m_1402c64d0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402c64d0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1402c64d0

// @f4 0x1402c6500
namespace f4m_1402c6500 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402c6500(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1402c6500

// @f4 0x1402c6520
namespace f4m_1402c6520 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();

class DynamicMemoryManagementPol {};
template <class Char, int Max, class Policy> class BSStringT : public Policy {
public:
  BSStringT() throw() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() throw() {
    Char *mem = pString;
    if (mem) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      FUN_141b0f2e0(&DAT_1438cc980, mem, false);
    }
  }
  Char *pString;
  unsigned short sLen, sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
extern bool FUN_140044040(BSString *self, char const *apString, unsigned __int64 auiMaxLen) throw();

extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) throw() : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return pObject; }
  T *operator->() const throw() { return pObject; }
};

class TESObjectREFR;
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}
template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class ExtraDataList;
class AIProcess;
class DialogueItem {
public:
  char data[0x18];
  class TESTopicInfo *pInfo;
};
class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Refr0();
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
class MenuTopicManager {
public:
  char data[0x14];
  BSPointerHandle<TESObjectREFR> hSpeaker;
};
extern MenuTopicManager *DAT_1458ceb30;

class TESTopicInfo : public TESForm {
public:
  char infoData[0x44 - 0x20];
  unsigned short wFlags;
  bool GetSaid() const throw() { return (wFlags >> 14) & 1; }
};
class TESQuest : public TESForm {
public:
  char questData[0x50 - 0x20];
  unsigned uiInstanceID;
};

extern bool FUN_140622120(TESTopicInfo const *self) throw();
extern char const *FUN_140621f00(TESTopicInfo const *self) throw();
extern int FUN_140621cb0(TESTopicInfo const *self) throw();
extern int FUN_140621a60(TESTopicInfo const *self) throw();
extern DialogueItem *FUN_140e3ab30(AIProcess *self) throw();
extern DialogueItem *FUN_140094080(ExtraDataList *self) throw();
extern void FUN_140575430(BSString &aInOutText, TESQuest const *apQuest, unsigned int auiInstanceID) throw();
extern void FUN_1412b9fe0(unsigned char byButtonID, BSString &astrButtonText, unsigned char abyChallengeValue, bool abAlreadySaid) throw();

extern Setting DAT_143730e48, DAT_143730e60, DAT_143730e78, DAT_143730e90;

// src: PC_PDB_2019 0x1402c6520
void EvaluateSpeechChallengeText(TESTopicInfo *apInfo, unsigned char byActionType, TESTopicInfo *apResponse, TESQuest *apParentQuest) {
  BSString strInfoText;
  unsigned int challenge = 0;
  if (apInfo) {
    if (FUN_140622120(apInfo)) {
      FUN_140044040(&strInfoText, FUN_140621f00(apInfo), 0);
    } else {
      switch (byActionType) {
      case 0:
        FUN_140044040(&strInfoText, DAT_143730e48.uValue.str, 0);
        break;
      case 1:
        FUN_140044040(&strInfoText, DAT_143730e60.uValue.str, 0);
        break;
      case 2:
        FUN_140044040(&strInfoText, DAT_143730e78.uValue.str, 0);
        break;
      case 3:
        FUN_140044040(&strInfoText, DAT_143730e90.uValue.str, 0);
        break;
      }
    }
    if (FUN_140621cb0(apInfo) == -1)
      challenge = FUN_140621a60(apInfo);
  }
  bool said = false;
  if (apInfo)
    said = apInfo->GetSaid();
  if (apResponse && said)
    said = apResponse->GetSaid();
  if (!said) {
    BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(DAT_1458ceb30->hSpeaker);
    if (spspeaker) {
      Actor *actor = spspeaker->AsActor();
      DialogueItem *item = actor ? FUN_140e3ab30(actor->pCurrentProcess) : FUN_140094080(spspeaker->spExtraList);
      if (item && item->pInfo == apResponse)
        said = true;
    }
  }
  if (apParentQuest)
    FUN_140575430(strInfoText, apParentQuest, apParentQuest->uiInstanceID);
  FUN_1412b9fe0(byActionType, strInfoText, challenge, said);
}
}   // namespace f4m_1402c6520

// @f4 0x1402c6720
namespace f4m_1402c6720 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c6720(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c6720

// @f4 0x1402c67a0
namespace f4m_1402c67a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c67a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c67a0

// @f4 0x1402c6830
namespace f4m_1402c6830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c6830(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402c6830

// @f4 0x1402c6880
namespace f4m_1402c6880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c6880(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402c6880

// @f4 0x1402c6900
namespace f4m_1402c6900 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402c6900(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c6900

// @f4 0x1402c6920
namespace f4m_1402c6920 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1402c6920(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c6920

// @f4 0x1402c6990
namespace f4m_1402c6990 {
class TESForm;
class FormEntryArray;

struct FormEntry1402c6990 {
    TESForm* form;
};

struct FormTypeCollector1402c6990 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1402c6990* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402c6990(FormTypeCollector1402c6990* collector, const FormEntry1402c6990& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1402c6990

// @f4 0x1402c69d0
namespace f4m_1402c69d0 {
void FUN_1400115b0(void* apArg1);

int FUN_1402c69d0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1402c69d0

// @f4 0x1402c6a10
namespace f4m_1402c6a10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1402c6a10(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1402c6a10

// @f4 0x1402c6a40
namespace f4m_1402c6a40 {
void FUN_14061aaf0(void* obj);

struct Owner_1402c6a40
{
    char pad[0x20];
    void* items[4];     // 0x20

    int FUN_1402c6a40();
};

int Owner_1402c6a40::FUN_1402c6a40()
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= 4)
            done = true;
        else
        {
            if (items[i])
                FUN_14061aaf0(items[i]);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_1402c6a40

// @f4 0x1402c6a90
namespace f4m_1402c6a90 {
extern "C" void* DAT_142c6b658[];
extern "C" void FUN_141b10fc0(void* p);
extern "C" void FUN_141b11250(void* p);

struct _1402c6a90_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _1402c6a90_ExtraObj {
    void* vtbl;
    uint64_t pad08[12];
    _1402c6a90_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_1402c6a90_ExtraObj();
};

_1402c6a90_ExtraObj::~_1402c6a90_ExtraObj() {
    arr.Clear();
    FUN_141b10fc0(&arr.base);
    FUN_141b11250(&arr.alloc);
    vtbl = DAT_142c6b658;
}
}   // namespace f4m_1402c6a90

// @f4 0x1402c6ae0
namespace f4m_1402c6ae0 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& FUN_1402c6ae0(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_1402c6ae0

// @f4 0x1402c6b30
namespace f4m_1402c6b30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6b658[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*, int);
void* FUN_141b11250(void*);

Object* FUN_1402c6b30(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        FUN_141b111f0(&apArg1->m68, apArg2);
        apArg1->m78 = 0;
    }
    FUN_141b10fc0(&apArg1->m78);
    FUN_141b11250(&apArg1->m68);
    apArg1->m0 = DAT_142c6b658;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1402c6b30

// @f4 0x1402c6be0
namespace f4m_1402c6be0 {
// FUN_1402c6be0: the pointer at +0x88 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_1402c6be0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    void*    value;  // 88
};

Inner_1402c6be0* FUN_14006b1f0();

void* FUN_1402c6be0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_1402c6be0

// @f4 0x1402c6f60
namespace f4m_1402c6f60 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c6f60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c6f60

// @f4 0x1402c6fb0
namespace f4m_1402c6fb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c6fb0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402c6fb0
