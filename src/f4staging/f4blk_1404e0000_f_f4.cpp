// src/f4staging/f4blk_1404e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1404ef090
namespace f4m_1404ef090 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR : public TESForm {
public:
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class BGSLocalizedString {
public:
  BSFixedString StringData;
  const char *QString() const;
};
class TESCondition {
public:
  void *head;
  bool IsTrue(TESObjectREFR *, TESObjectREFR *) const;
};
struct MESSAGEBOX_BUTTON {
  BGSLocalizedString text;
  TESCondition conditions;
};
class BSString {
public:
  char *pString;
  unsigned short usLength, usMaxLength;
  BSString() : pString(0), usLength(0), usMaxLength(0) {}
  ~BSString() {
    char *data = pString;
    if (data)
      MemoryManager::Instance().Deallocate(data, false);
  }
  const char *c_str() const { return pString ? pString : ""; }
  unsigned length() const {
    return usLength == 0xffff ? static_cast<unsigned>(strlen(pString))
                              : usLength;
  }
};
class TESFullName : public BaseFormComponent {
public:
  BGSLocalizedString strFullName;
};
class TESDescription : public BaseFormComponent {
public:
  unsigned uiFileOffset, uiChunkOffset, descriptionID;
  void Get(BSString *, TESForm *);
};
class BGSMessage : public TESForm, public TESFullName, public TESDescription {
public:
  void *pIcon;
  void *pOwnerQuest;
  BSSimpleList<MESSAGEBOX_BUTTON *> ButtonList;
  const char *SWFFile;
  const char *ShortName;
  unsigned Flags;
  static bool IsValidMessageText(const char *);
};
class IMessageBoxCallback {
public:
  virtual ~IMessageBoxCallback();
  unsigned refs;
  IMessageBoxCallback() : refs(0) {}
};
extern void FUN_1404ef080(unsigned);
class DefaultMessageBoxCallback : public IMessageBoxCallback {
public:
  virtual ~DefaultMessageBoxCallback();
  void (*callback)(unsigned);
  explicit DefaultMessageBoxCallback(void (*fn)(unsigned)) : callback(fn) {}
};
enum WARNING_TYPES { kScriptWarning = 26 };
class MessageMenuManager {
public:
  void Create(const char *, const char *, IMessageBoxCallback *, WARNING_TYPES,
              const char *, const char *, const char *, const char *, bool);
};
extern MessageMenuManager *DAT_1458d0ae8;
extern TESObjectREFR *DAT_145aa4388;
extern signed char DAT_1436f0bc9;
extern unsigned DAT_1459d9f40;
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool);
}

class Script : public TESForm {
public:
  static bool MessageFunction(const SCRIPT_PARAMETER *, const char *,
                              TESObjectREFR *, TESObjectREFR *, Script *,
                              ScriptLocals *, float &, unsigned &);
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *,
                              unsigned &, TESObjectREFR *, TESObjectREFR *,
                              Script *, ScriptLocals *, ...);
  static bool BuildMessageBoxStringFromParameters(const SCRIPT_PARAMETER *,
                                                  const char *, TESObjectREFR *,
                                                  TESObjectREFR *, Script *,
                                                  ScriptLocals *, float &,
                                                  unsigned &, const char *,
                                                  char *, unsigned __int64);
};

// src: PC_PDB_2019 0x1404ef090
bool Script::MessageFunction(const SCRIPT_PARAMETER *apParameters,
                             const char *apCompiledParams,
                             TESObjectREFR *apRefObject,
                             TESObjectREFR *apContainer, Script *apScript,
                             ScriptLocals *apScriptLocals, float &afReturnValue,
                             unsigned &auiOffset) {
  BGSMessage *pmessage = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                       apContainer, apScript, apScriptLocals, &pmessage))
    return false;
  if (!pmessage)
    return false;
  BSString messtext;
  pmessage->Get(&messtext, 0);
  BGSMessage::IsValidMessageText(messtext.c_str());
  unsigned length = messtext.length() * 3 / 2;
  length = length > 1024 ? length : 1024;
  MemoryManager::AutoScrapBuffer messageBoxStringBuffer(length + 1, 8);
  char *msgtext = static_cast<char *>(messageBoxStringBuffer.pPtr);
  if (!BuildMessageBoxStringFromParameters(
          apParameters, apCompiledParams, apRefObject, apContainer, apScript,
          apScriptLocals, afReturnValue, auiOffset, messtext.c_str(), msgtext,
          length))
    return false;
  DAT_1436f0bc9 = -1;
  DAT_1459d9f40 = 0;
  if (apRefObject && !apRefObject->HasFormFlag(14))
    DAT_1459d9f40 = apRefObject->iFormID;
  else if (apScript)
    DAT_1459d9f40 = apScript->iFormID;
  else
    return false;

  int count = 0;
  bool empty = true;
  const char *buttons[3] = {};
  for (BSSimpleList<MESSAGEBOX_BUTTON *> *entry = &pmessage->ButtonList;
       entry && entry->m_item && count < 3u; entry = entry->m_pkNext, ++count) {
    if (entry->m_item->conditions.IsTrue(DAT_145aa4388, 0)) {
      buttons[count] = entry->m_item->text.QString();
      empty = false;
    } else
      buttons[count] = " ";
  }
  if (empty)
    buttons[0] = "OK";
  if (pmessage->Flags & 1) {
    IMessageBoxCallback *callback =
        new DefaultMessageBoxCallback(FUN_1404ef080);
    DAT_1458d0ae8->Create("", msgtext, callback, kScriptWarning, buttons[0],
                          buttons[1], buttons[2], 0, false);
  } else if (msgtext && *msgtext)
    SendHUDMessage::ShowHUDMessage(msgtext, 0, true, true);
  return true;
}
}   // namespace f4m_1404ef090

// @f4 0x1404ef7c0
namespace f4m_1404ef7c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1404ef7c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1404ef7c0Functor& functor, uint32_t count, uint32_t itemSize);

class TESForm;
class TESBoundObject;
class BGSKeyword;

// A BSScrapArray of trivially destroyed items.
template <class T>
class Unknown1404ef7c0ScrapArray {
public:
    Unknown1404ef7c0ScrapArray() { FUN_141b10d00(&base); }
    ~Unknown1404ef7c0ScrapArray()
    {
        if (allocator.pBuffer) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTTuple<BGSKeyword*, unsigned int>.
struct Unknown1404ef7c0KeywordChance {
    BGSKeyword* pKeyword;
    uint32_t uiChance;
};

// The owner and health of an item in a container.  src: PC_PDB_2019 ContainerItemExtra, f4decomp_symbols.json
class ContainerItemExtra {
public:
    ContainerItemExtra();
    ~ContainerItemExtra();

    TESForm* pOwnerForm;
    void* pUnion;
    float fHealthMult;
};

// Limits on the instances a leveled list makes.  src: PC_PDB_2019 INSTANCE_FILTER
struct INSTANCE_FILTER {
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    Unknown1404ef7c0ScrapArray<Unknown1404ef7c0KeywordChance> KeywordChanceA;
};

// One object a leveled list picked, with its count.  src: PC_PDB_2019 CALCED_OBJECT, f4decomp_symbols.json
struct CALCED_OBJECT {
    CALCED_OBJECT() : pObject(nullptr), pOverrideName(nullptr), iCount(0) {}
    CALCED_OBJECT(const CALCED_OBJECT& arObject) { *this = arObject; }
    const CALCED_OBJECT& operator=(const CALCED_OBJECT& arObject);

    TESBoundObject* pObject;
    const char* pOverrideName;
    int32_t iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

template <class T>
class BSScrapArray;

// A BSScrapArray<CALCED_OBJECT>.  src: PC_PDB_2019 BSScrapArray
template <>
class BSScrapArray<CALCED_OBJECT> {
public:
    explicit BSScrapArray(uint32_t auiReserve)
    {
        FUN_141b10d00(&base);
        Unknown1404ef7c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, auiReserve, sizeof(CALCED_OBJECT));
    }
    ~BSScrapArray()
    {
        if (allocator.pBuffer) {
            CALCED_OBJECT* item = static_cast<CALCED_OBJECT*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~CALCED_OBJECT();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    CALCED_OBJECT* begin()
    {
        CALCED_OBJECT* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<CALCED_OBJECT*>(allocator.pBuffer);
        }
        return first;
    }
    CALCED_OBJECT* end()
    {
        CALCED_OBJECT* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<CALCED_OBJECT*>(allocator.pBuffer) + base.size;
        }
        return last;
    }

    void Add(const CALCED_OBJECT& arObject)
    {
        Unknown1404ef7c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(CALCED_OBJECT));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            CALCED_OBJECT* slot = static_cast<CALCED_OBJECT*>(allocator.pBuffer) + index;
            if (slot) {
                new (slot) CALCED_OBJECT(arObject);
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The form types this function tests.  src: PC_PDB_2019 ENUM_FORM_ID
enum ENUM_FORM_ID {
    LVLI_ID = 0x38,
    FLST_ID = 0x5e
};

// src: PC_PDB_2019 TESForm (the members this function reads)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool IsBoundObject() const;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {
};

enum LeveledListAllBelowForce {
    LEVELED_LIST_DEFAULT = 0
};

// src: PC_PDB_2019 TESLeveledList, f4decomp_symbols.json
class TESLeveledList {
public:
    void CalculateCurrentFormList(uint16_t ausLevel, uint16_t ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedObjects, LeveledListAllBelowForce aeForce, bool abUseChanceNone, INSTANCE_FILTER* apFilter, const char* apOverrideName);
};

// A leveled item; its leveled list at 0x68.  src: PC_PDB_2019 TESLevItem
class TESLevItem : public TESBoundObject {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESLeveledList LeveledList;
};

// Adds every form of a form list to an array of calced objects.  src: PC_PDB_2019 `anonymous namespace'::AddToContainerFunctor
struct Unknown1404ef7c0AddToContainerFunctor {
    BSScrapArray<CALCED_OBJECT>* pCalcedObjects;
    int32_t iCount;
};

// A form list.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    // BGSListForm::ForEachInList<`anonymous namespace'::AddToContainerFunctor>.  src: PC_PDB_2019 0x140514950
    void FUN_140514950(Unknown1404ef7c0AddToContainerFunctor& arFunc);
};

// The untyped part of a pointer handle.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> Unknown1404ef7c0Handle;

class Actor;

// src: PC_PDB_2019 TESObjectREFR, f4decomp_symbols.json
class TESObjectREFR : public TESForm {
public:
    int16_t GetCalcLevel() const;
    void AddCalcedObjectsToInventory(const BSScrapArray<CALCED_OBJECT>& arCalcedObjects, bool abSilent, TESForm* apAddedFrom);
    Unknown1404ef7c0Handle GetHandle();

    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // Actor::ReDressIfNeeded.  src: PC_PDB_2019 0x140db7d90
    void FUN_140db7d90(bool abForce);
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

namespace ActorUtils {
// src: f4decomp_symbols.json
bool ShouldRedressForObject(const Actor& arActor, const TESBoundObject& arObject);
}

namespace SendUIMessage {
// src: f4decomp_symbols.json
void SendInventoryUpdateMessage(const Unknown1404ef7c0Handle& arRef, const TESBoundObject* apObject);
}

extern TESObjectREFR* DAT_145aa4388;

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool AddItemFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

enum Unknown1404ef7c0ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

// src: PC_PDB_2019 0x1404ef7c0
bool Script::AddItemFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* pform = nullptr;
    int32_t iCount = 1;
    int32_t iSilent = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform, &iCount, &iSilent)) {
        return false;
    }
    if (!apRefObject) {
        apRefObject = DAT_145aa4388;
    }
    if (apRefObject && pform) {
        uint16_t usLevel = apRefObject->GetCalcLevel();
        BSScrapArray<CALCED_OBJECT> calcobjA(16);
        TESForm* pAddedFrom = nullptr;
        switch (pform->GetFormType()) {
        case LVLI_ID:
            pAddedFrom = pform;
            static_cast<TESLevItem*>(pform)->LeveledList.CalculateCurrentFormList(usLevel, static_cast<uint16_t>(iCount), calcobjA, LEVELED_LIST_DEFAULT, true, nullptr, nullptr);
            break;
        case FLST_ID:
            if (iCount) {
                Unknown1404ef7c0AddToContainerFunctor func;
                func.pCalcedObjects = &calcobjA;
                func.iCount = iCount;
                static_cast<BGSListForm*>(pform)->FUN_140514950(func);
            }
            break;
        default:
            if (pform->IsBoundObject()) {
                TESBoundObject* pObject = static_cast<TESBoundObject*>(pform);
                if (pObject && iCount) {
                    CALCED_OBJECT temp;
                    temp.pObject = pObject;
                    temp.iCount = iCount;
                    calcobjA.Add(temp);
                }
            }
            break;
        }
        apRefObject->AddCalcedObjectsToInventory(calcobjA, iSilent == 1, pAddedFrom);
        if (apRefObject->AsActor() && apRefObject != DAT_145aa4388) {
            Actor* pActor = static_cast<Actor*>(apRefObject);
            Unknown1404ef7c0ForEachResult result = FOR_EACH_CONTINUE;
            for (CALCED_OBJECT* it = calcobjA.begin(), *last = calcobjA.end(); it != last; ++it) {
                result = ActorUtils::ShouldRedressForObject(*pActor, *it->pObject) ? FOR_EACH_STOP : FOR_EACH_CONTINUE;
                if (result != FOR_EACH_CONTINUE) {
                    break;
                }
            }
            if (result == FOR_EACH_STOP) {
                pActor->FUN_140db7d90(false);
            }
        }
        SendUIMessage::SendInventoryUpdateMessage(apRefObject->GetHandle(), nullptr);
    }
    return true;
}
}   // namespace f4m_1404ef7c0
