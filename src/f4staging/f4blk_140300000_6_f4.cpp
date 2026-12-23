// src/f4staging/f4blk_140300000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403060d0
namespace f4m_1403060d0 {
class Actor;
class AIProcess;
class BGSDialogueBranch;
class BGSKeyword;
class BGSStoryTeller;
class TESObjectREFR;
class TESBoundObject;
class BGSVoiceType;
struct TESQuest {
    char questData[0xf6];
    unsigned char priority;
};
class TESTopic {
public:
    char topicData[0x40];
    TESQuest* pOwnerQuest;
};
class TESTopicInfo {
public:
    char formData[0x20];
    TESTopic* pParentTopic;
};
struct RefHandle {
    unsigned handle;
    RefHandle() {}
    RefHandle(const RefHandle& other) : handle(other.handle) {}
};
struct ReferenceOps {
    void (*formOperations[0x52])();
    bool (*SetDialogueWithPlayer)(TESObjectREFR*, bool, bool, TESTopicInfo*);
    void (*dialogueOperations[14])();
    void (*StopCurrentDialogue)(TESObjectREFR*, bool);
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    ReferenceOps* ops;
    char formData[0x18];
    BSHandleRefObject handleRef;
    RefHandle FUN_140411410();
};
class Actor : public TESObjectREFR {
public:
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    char actorData[0x2d0];
    AIProcess* pCurrentProcess;
    char combatData[0x74];
    RefHandle hDialogueItemTarget;
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xa80];
    unsigned char dialogueFlags;
};
class MenuTopicManager {
public:
    char menuData[0x56];
    bool b3rdPersonCameraReady;
};
template<class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRefCount(); }
};

extern float FUN_140e3ce70(AIProcess const *self);
extern bool FUN_140023870(void * aHandle, void * spSmartPointerOut);
extern class TESTopicInfo * FUN_1407fa8e0(BGSStoryTeller *self, int aeType, int aeSubtype, class TESObjectREFR * apActor, class TESObjectREFR * apTarget, class TESTopic * apPrevTopic, class BGSDialogueBranch * apBranch, class BGSKeyword * apKeyword);
extern void FUN_140e3ce90(AIProcess* self, float greetingTimer);
extern bool FUN_140e3a4d0(AIProcess *self, class Actor * apActor, int aeType, int aeSubtype, class TESObjectREFR * apTarget, class BGSDialogueBranch * apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);

extern void FUN_140e2a2a0(AIProcess* self, Actor* apActor, RefHandle ahRef);
extern PlayerCharacter* DAT_145aa4388;
extern TESObjectREFR* DAT_1459d6fd0;
extern BGSStoryTeller* DAT_1458d0778;
extern MenuTopicManager* DAT_1458ceb30;
extern unsigned DAT_1438cce04;

class BGSTalkingActivator {
public:
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    char activatorData[0x140];
    TESObjectREFR* pTempRef;
    BGSVoiceType* pVoiceType;
};

// src: PC_PDB_2019 0x1403060d0
bool BGSTalkingActivator::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject*, int)
{
    bool activated = false;
    if (apItemActivated && !(FUN_140e3ce70(DAT_145aa4388->GetCurrentProcess()) > 0.0f)) {
        apItemActivated->ops->StopCurrentDialogue(apItemActivated, false);
        unsigned handle = DAT_1438cce04;
        NiPointer<Actor> spactor;
        FUN_140023870(&handle, &spactor);
        int subtype = 0x58;
        TESTopicInfo* playerInfo = FUN_1407fa8e0(DAT_1458d0778, 7, 0x76, DAT_145aa4388, apItemActivated, 0, 0, 0);
        if (playerInfo) {
            subtype = 0x76;
            TESTopicInfo* itemInfo = FUN_1407fa8e0(DAT_1458d0778, 7, 0x76, apItemActivated, DAT_145aa4388, 0, 0, 0);
            if (itemInfo && itemInfo->pParentTopic->pOwnerQuest->priority > playerInfo->pParentTopic->pOwnerQuest->priority)
                subtype = 0x58;
        }
        AIProcess* process = DAT_145aa4388->GetCurrentProcess();
        PlayerCharacter* player = DAT_145aa4388;
        FUN_140e2a2a0(process, player, apItemActivated->FUN_140411410());
        FUN_140e3ce90(DAT_145aa4388->GetCurrentProcess(), 2.0f);
        DAT_1458ceb30->b3rdPersonCameraReady = true;
        if (apActionRef && apActionRef == DAT_1459d6fd0 && !FUN_140e3a4d0(DAT_145aa4388->GetCurrentProcess(), DAT_145aa4388, 7, subtype, apItemActivated, 0, false, false, false, false)) {
            apItemActivated->ops->SetDialogueWithPlayer(apItemActivated, true, false, 0);
            activated = true;
        } else {
            PlayerCharacter* speaker = DAT_145aa4388;
            speaker->hDialogueItemTarget = apItemActivated->FUN_140411410();
            apItemActivated->ops->StopCurrentDialogue(apItemActivated, false);
            DAT_145aa4388->dialogueFlags |= 0x40;
        }
    }
    return activated;
}
}   // namespace f4m_1403060d0

// @f4 0x1403068c0
namespace f4m_1403068c0 {
// The constructor of ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 28 (0x1c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSTalkingActivator;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1403068c0 {
public:
    IFormFactory_1403068c0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1403068c0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1403068c0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1403068c0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1403068c0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSTalkingActivator, 28, 33, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1403068c0

// @f4 0x140306930
namespace f4m_140306930 {
// The destructor of ConcreteFormFactory<BGSTalkingActivator, 28>: clears the factory slot of form type 28 (0x1c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140306930 {
public:
    virtual ~FormFactoryBase_140306930() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSTalkingActivator;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140306930 {
public:
    void FUN_140306930();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140306930()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSTalkingActivator, 28>::FUN_140306930();
}   // namespace f4m_140306930

// @f4 0x140306f60
namespace f4m_140306f60 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 stSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BSFixedStringCS
{
public:
    BSFixedStringCS(const BSFixedStringCS& arString);

    void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    void operator delete(void* pMemory);

    const char* pString;
};

class BGSLocalizedString : public BSFixedStringCS
{
public:
    BGSLocalizedString(const BGSLocalizedString& arString) : BSFixedStringCS(arString) {}
};

class TESForm;
class TESTexture;
class BGSTerminal;

class TESCondition
{
public:
    TESCondition();
    void Copy(const TESCondition* apSource, TESForm* apOwner);

    void* pHead;
};

class BGSTerminal
{
public:
    class MenuItem
    {
    public:
        enum
        {
            SUBMENU = 4,
            DISPLAY_TEXT = 8,
            DISPLAY_IMAGE = 16,
            FORM = 32,
            RESULT_MASK = SUBMENU | DISPLAY_TEXT | DISPLAY_IMAGE | FORM
        };

        union USelectionResult
        {
            BGSTerminal* pSubmenu;
            BGSLocalizedString* pDisplayText;
            TESTexture* pDisplayImage;
            TESForm* pForm;
        };

        MenuItem(const MenuItem& arSourceItem);

        void ClearExistingResult();
        void SetDisplayResult(const TESTexture* apTexture);

        void SetSubmenu(BGSTerminal* apSubmenu)
        {
            ClearExistingResult();
            ucFlags = (unsigned char)((ucFlags & ~RESULT_MASK) | SUBMENU);
            unSelectionResult.pSubmenu = apSubmenu;
        }

        void SetForm(TESForm* apForm)
        {
            ClearExistingResult();
            ucFlags = (unsigned char)((ucFlags & ~RESULT_MASK) | FORM);
            unSelectionResult.pForm = apForm;
        }

        BGSLocalizedString ItemText;
        BGSLocalizedString ResponseText;
        USelectionResult unSelectionResult;
        TESCondition Conditions;
        unsigned short usID;
        unsigned char ucFlags;
    };
};

// src: PC_PDB_2019 0x140306f60
BGSTerminal::MenuItem::MenuItem(const MenuItem& arSourceItem) :
    ItemText(arSourceItem.ItemText),
    ResponseText(arSourceItem.ResponseText),
    usID(arSourceItem.usID),
    ucFlags(0)
{
    Conditions.Copy(&arSourceItem.Conditions, 0);

    if (arSourceItem.ucFlags & SUBMENU)
    {
        SetSubmenu(arSourceItem.unSelectionResult.pSubmenu);
    }
    else if (arSourceItem.ucFlags & DISPLAY_TEXT)
    {
        if (arSourceItem.unSelectionResult.pDisplayText)
            unSelectionResult.pDisplayText = new BGSLocalizedString(*arSourceItem.unSelectionResult.pDisplayText);
        else
            unSelectionResult.pDisplayText = 0;
    }
    else if (arSourceItem.ucFlags & DISPLAY_IMAGE)
    {
        SetDisplayResult(arSourceItem.unSelectionResult.pDisplayImage);
    }
    else if (arSourceItem.ucFlags & FORM)
    {
        SetForm(arSourceItem.unSelectionResult.pForm);
    }

    ucFlags = arSourceItem.ucFlags;
}
}   // namespace f4m_140306f60
