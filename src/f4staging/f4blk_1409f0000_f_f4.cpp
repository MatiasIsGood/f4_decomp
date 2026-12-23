// src/f4staging/f4blk_1409f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1409ffbe0
namespace f4m_1409ffbe0 {
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
            DeleteThis();
    }
};
template <class T> class NiPointer {
public:
    T* pObject;
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pold = pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
};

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
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class TESForm {
public:
    virtual ~TESForm();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void Virtual013();
    virtual void Virtual014();
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Virtual019();
    virtual void Virtual020();
    virtual void Virtual021();
    virtual void Virtual022();
    virtual void Virtual023();
    virtual void Virtual024();
    virtual void Virtual025();
    virtual void Virtual026();
    virtual void Virtual027();
    virtual void Virtual028();
    virtual void Virtual029();
    virtual void Virtual030();
    virtual void Virtual031();
    virtual void Virtual032();
    virtual void Virtual033();
    virtual void Virtual034();
    virtual void Virtual035();
    virtual void Virtual036();
    virtual void Virtual037();
    virtual void Virtual038();
    virtual void Virtual039();
    virtual void Virtual040();
    virtual void Virtual041();
    virtual void Virtual042();
    virtual void Virtual043();
    virtual void Virtual044();
    virtual void Virtual045();
    virtual void Virtual046();
    virtual void Virtual047();
    virtual void Virtual048();
    virtual void Virtual049();
    virtual void Virtual050();
    virtual void Virtual051();
    virtual void Virtual052();
    virtual void Virtual053();
    virtual void Virtual054();
    virtual void Virtual055();
    virtual void Virtual056();
    virtual void Virtual057();
    virtual void Virtual058();
    virtual void Virtual059();
    virtual void Virtual060();
    virtual void Virtual061();
    virtual void Virtual062();
    virtual void Virtual063();
    virtual void Virtual064();
    virtual void Virtual065();
    virtual void Virtual066();
    virtual void Virtual067();
    virtual void Virtual068();
    virtual void Virtual069();
    virtual void Virtual070();
    virtual void Virtual071();
    virtual void Virtual072();
    virtual void Virtual073();
    virtual void Virtual074();
    virtual void Virtual075();
    virtual void Virtual076();
    virtual void Virtual077();
    virtual bool Virtual078();
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor;
class BGSDialogueBranch;
class TESTopic;
class TESPackage;
enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
enum ContainerMenuMode {};

class AIProcess {
public:
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
    TESPackage* GetCommandPackage() const;
    void QueueDialogueToSay(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESTopic* apTopic, TESObjectREFR* apTarget);
};

class Actor : public TESObjectREFR {
public:
    void SetCommandState(bool abFlag, bool abWorkShopCommandMode);
    char pad30[0x300 - 0x30];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {
public:
    void SetActorDoingPlayerCommand(Actor* apActor);
    bool ActivatePickRef();
};

class ContainerMenu {
public:
    static void OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
};

class MultiActivateManager {
public:
    enum BUTTON_INDEX {};
};

class IMultiActivateUser {
public:
    virtual ~IMultiActivateUser();
    virtual void OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex) = 0;
    void* pad08;
};

class CompanionListener : public IMultiActivateUser {
public:
    virtual void OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex);
    const char* pCommandText;
    char _IsEnabled[0x18];
};

extern BSPointerHandle<TESObjectREFR> DAT_145a6004c;
extern PlayerCharacter* DAT_145aa4388;

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->formType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// src: PC_PDB_2019 0x1409ffbe0
void CompanionListener::OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_145a6004c, spref);
    if (spref) {
        switch (aIndex) {
        case 3: {
            DAT_145aa4388->SetActorDoingPlayerCommand(0);
            Actor* pactor = AsActor(spref);
            if (pactor)
                pactor->SetCommandState(false, false);
        }
        // fall through
        case 0:
            DAT_145aa4388->ActivatePickRef();
            break;
        case 1: {
            Actor* pactor = AsActor(spref);
            if (pactor) {
                pactor->SetCommandState(false, false);
                if (pactor->currentProcess && !pactor->currentProcess->GetCommandPackage())
                    DAT_145aa4388->currentProcess->QueueDialogueToSay(DAT_145aa4388, (DIALOGUE_TYPE)1, (DIALOGUE_SUBTYPE)11, 0, pactor);
            }
            break;
        }
        case 2: {
            Actor* pactor = AsActor(spref);
            DAT_145aa4388->SetActorDoingPlayerCommand(0);
            if (pactor) {
                pactor->SetCommandState(false, false);
                if (!pactor->Virtual078() && pactor->currentProcess->ProcessGreet(pactor, (DIALOGUE_TYPE)4, (DIALOGUE_SUBTYPE)23, DAT_145aa4388, 0, false, false, false, false))
                    break;
            }
            ContainerMenu::OpenContainerMenu(*spref, (ContainerMenuMode)3, false);
            break;
        }
        }
    }
}
}   // namespace f4m_1409ffbe0
