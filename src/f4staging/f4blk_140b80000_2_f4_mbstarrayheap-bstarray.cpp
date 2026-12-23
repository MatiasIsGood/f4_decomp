// src/f4staging/f4blk_140b80000_2_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <new>

// @f4 0x140b828a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b828a0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140b828a0 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Int = 0x03,
                VT_UInt = 0x04,
                VT_Number = 0x05,
                VT_String = 0x06,
                VT_DisplayObject = 0x0a
            };

            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsInt() const { return GetType() == VT_Int; }
            __forceinline bool IsUInt() const { return GetType() == VT_UInt; }
            __forceinline bool IsNumber() const { return GetType() == VT_Number; }
            __forceinline bool IsString() const { return GetType() == VT_String; }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            __forceinline long GetInt() const { return mValue.IValue; }
            __forceinline unsigned long GetUInt() const { return mValue.UIValue; }
            __forceinline double GetNumber() const { return mValue.NValue; }
            __forceinline const char* GetString() const
            {
                return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60, 0x141b41ed0, 0x141b41fe0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);

    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0; src: PDB 1.10.155 (its members)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

struct HolotapeCallVisit;

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: QSize, operator[], AddUninitialized, Add and the
// member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QSize in the PDB, which the shared header does not declare
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const;

    // BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach over the closure of HolotapeMenu::Call's lambda (src: PDB 1.10.155): the
    // one instance this unit calls; the shared map has no name for it.
    BSContainer::ForEachResult FUN_140b83e30(const HolotapeCallVisit& arFunctor) const;
};

// src: PDB 1.10.155 (members, the constructor); Play, Pause and Stop
class BSISoundOutputModel;

class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    // src: PC_PDB_2019 0x141ac8040
    bool Play();
    // BSSoundHandle::Pause (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_141ac80d0();
    // BSSoundHandle::Stop (src: PDB 1.10.155): the shared map has no name at this address.
    bool FUN_141ac8110();
    // src: PC_PDB_2019 0x141ac8360
    void SetOutputModel(const BSISoundOutputModel* apOutputModel);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PDB 1.10.155 (the sound descriptor interface, its nested resolution data)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: PDB 1.10.155 (the output model interface)
class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
};

// src: PDB 1.10.155 (bases)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// src: PDB 1.10.155 (bases)
class BGSSoundOutput : public TESForm, public BSISoundOutputModel
{
};

// src: PC_PDB_2019 0x141aca5d0 (GetSoundHandle)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& FUN_141ac9a70();

    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afVolume, unsigned int auiFlags,
                        BSISoundDescriptor::ExtraResolutionData* apExtraData);
};

namespace BGSAudio
{
    // src: PC_PDB_2019 0x14082f700
    BGSSoundDescriptorForm* GetSoundDescriptor(const char* apName);
    // BGSAudio::QUIOutputModel (src: PDB 1.10.155): the shared map has no name at this address.
    const BGSSoundOutput* FUN_14082ff20();
}

// src: PDB 1.10.155 (base, size)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base)
class BGSNote : public TESBoundObject
{
};

// src: PDB 1.10.155 (members, the copy constructor)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

// src: PDB 1.10.155 (the handle manager's interface: GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    static bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);
};

class HandleManager;

// src: PDB 1.10.155 (class, referenced only by the stack data)
class ExtraDataList
{
};

// src: PDB 1.10.155 (member, the dereference)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 0x1401a5f80 (GetScratchItem); src: PDB 1.10.155 (members, the nested stack data class with its members)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        unsigned int uiRefCount;
        uint8_t unknown00C[4];
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class ContainerItemExtra;

// src: PDB 1.10.155 (members)
class ContainerObject
{
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

// The closure of TESObjectREFR::ForEachInventoryItem's lambda, named as the shared map names the game's lambda type for the
// ForEachContainerObject instance below (the PDB's lambda is local to ForEachInventoryItem); its call operator is declared only.
struct lambda_34c92a667274eb1602739241884cb969
{
    BGSInventoryItem& rScratchItem;
    const HolotapeCallVisit& arFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const;
};

// src: PDB 1.10.155 (the member template ForEachContainerObject)
class TESContainer
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc);
};

// src: PDB 1.10.155 (members, the member template ForEach)
class BGSInventoryList
{
public:
    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.FUN_140b83e30(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    float fCachedWeight;  // 70
    BSPointerHandle<TESObjectREFR> hOwner;  // 74
    mutable BSReadWriteLock RWLock;  // 78
};

// src: PDB 1.10.155 (bases, the member, HasContainer and the member template ForEachInventoryItem)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* FUN_1404011f0() const;

    template <class TFunctor>
    void ForEachInventoryItem(const TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = FUN_1404011f0();
            if (pContainer)
            {
                BGSInventoryItem& rScratchItem = BGSInventoryItem::GetScratchItem();
                const lambda_34c92a667274eb1602739241884cb969 itemVisit = { rScratchItem, arFunctor };
                pContainer->ForEachContainerObject(itemVisit);
            }
        }
    }

    uint8_t unknown030[0xc8];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (base, member)
class PlayerCharacter : public TESObjectREFR
{
public:
    uint8_t unknown110[0x930];
    BGSNote* pCurrHolotape;  // a40
};

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x1404362d0
    void SendHolotapeChatter(const NiPointer<TESObjectREFR>& arspSpeaker, const NiPointer<TESObjectREFR>& arspTape,
                             unsigned int auiBaseID, unsigned short ausUniqueID, const char* apTopic, float afDelay);
}

// src: PC_PDB_2019 0x14125b4a0
class Console
{
public:
    static void ExecuteCommand(const char* apCommand);
};

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundName);
}

namespace MiscStatManager
{
    // src: PDB 1.10.155 (enumeration, the enumerator the code passes)
    enum MISC_STAT_TYPE
    {
        MST_MINIGAME = 7
    };

    // src: PC_PDB_2019 0x1401e1440
    bool QueryStat(const BSFixedString& arStatName, int& ariValue);
    // MiscStatManager::SetStat (src: PDB 1.10.155): the shared map has no name at this address.
    void FUN_1401e14d0(MISC_STAT_TYPE aeType, const BSFixedString& arStatName, const char* apDisplayName, int aiValue,
                       bool abSendEvent);
    // src: PC_PDB_2019 0x1401e13e0
    void SendStatUpdateEvent(const BSFixedString& arStatName);
}

// src: PDB 1.10.155 (members)
struct HolotapeSaveData
{
    BSFixedString strKey;
    BSFixedString strValue;
};

// src: PC_PDB_2019 0x140b81e30, 0x140b81e90; src: PDB 1.10.155 (the virtual destructor, member)
class HolotapeDataManager
{
public:
    virtual ~HolotapeDataManager();

    bool QueryHolotapeData(const BSFixedString& astrKey, BSFixedString& val);
    void SetHolotapeData(const BSFixedString& astrKey, BSFixedString& astrValue);

    uint8_t unknown008[0x8];
    BSTArray<HolotapeSaveData, BSTArrayHeapAllocator> HolotapesDataA;  // 10
};

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT: the enumerators the code passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_PIPBOY_TAB = 0x82,
    DO_ACTION_PIPBOY_TAB_PREVIOUS = 0x83,
    DO_ACTION_PIPBOY_SELECT = 0x84
};

namespace ActionInput
{
    // src: PDB 1.10.155 (enumeration)
    enum ACTIONPRIORITY
    {
        AP_IMPERATIVE = 0,
        AP_QUEUE = 1,
        AP_TRY = 2
    };
}

// src: PC_PDB_2019 0x140f42fe0
class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class ButtonEvent;
class UIMessage;
template <class T> class NiRect;
enum MENU_RENDER_CONTEXT
{
};
enum UI_MESSAGE_RESULTS
{
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT eContext, const BSFixedString& aText) const;
    virtual void SetIsTopButtonBar(bool abIsTop);
    virtual void OnMenuStackChanged(const BSFixedString& aTopMenuName, bool abPassesTopMenuTest);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent* apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString& aEventName);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString& aRendererName);
    virtual void SetViewportRect(const NiRect<float>& aViewportRect);

    Scaleform::GFx::Value MenuObj;  // 20
    uint8_t unknown040[0x30];
};

// src: PDB 1.10.155 (base, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void unknown098();

public:
    uint8_t unknown070[0x70];
};

struct MenuOpenCloseEvent;

// src: PDB 1.10.155 (the event sink: the virtual destructor and the event slot)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual void unknown008();
};

// src: PC_PDB_2019 0x140b828a0, 0x140b835d0, 0x140b83650; src: PDB 1.10.155 (bases, members, virtual slots 20 and 21)
class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual void ProcessCancel() = 0;
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& aParams) const;

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

protected:
    void GetTextReplaceFormID(const char* apText, Scaleform::GFx::Value* apResult);
    void GetTextReplaceValue(const char* apText, Scaleform::GFx::Value* apResult);

public:
    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> RegisteredSoundsA;  // e8
    bool bUseOwnCursor;
    bool bIsMinigame;
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// The two singletons' instance pointers, each read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr, one per
// instance (src: PDB 1.10.155), which the game reads where the code calls QInstance().
extern HolotapeDataManager* DAT_145a67e60;  // HolotapeDataManager's pinstanceS (src: PDB 1.10.155)
extern PlayerControls* DAT_1459da218;       // PlayerControls's pinstanceS (src: PDB 1.10.155)

// src: PC_PDB_2019 0x140b81e30
// @f4-second-body 0x140b81e30
bool HolotapeDataManager::QueryHolotapeData(const BSFixedString& astrKey, BSFixedString& val)
{
    for (unsigned int uiIndex = 0; uiIndex < HolotapesDataA.QSize(); ++uiIndex)
    {
        if (HolotapesDataA[uiIndex].strKey.pData == astrKey.pData)
        {
            val = HolotapesDataA[uiIndex].strValue;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x140b828a0
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders. The closure of HolotapeMenu::Call's lambda (its captures in the compiler's order and kind), at namespace scope. Its call operator is
// declared only: it runs only inside the declared-only FUN_140b83e30 instance (it reads the held tape's extra data and looks up
// the original reference's smart pointer), so it is not part of this function's bytes.
struct HolotapeCallVisit
{
    unsigned short& ustapeuniqueID;
    unsigned int& uitapebaseID;
    NiPointer<TESObjectREFR>& sptaperef;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
};

void HolotapeMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch ((int)params.pUserData)
    {
    case 0:  // run a console command
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
            Console::ExecuteCommand(params.pArgs[0].GetString());
        break;

    case 1:  // the holotape's chatter
        if (params.ArgCount >= 1 && params.pArgs[0].IsString())
        {
            NiPointer<TESObjectREFR> sptaperef;
            unsigned int uitapebaseID = 0;
            unsigned short ustapeuniqueID = 0;
            if (DAT_145aa4388->pCurrHolotape)
            {
                const HolotapeCallVisit itemVisit = { ustapeuniqueID, uitapebaseID, sptaperef };
                DAT_145aa4388->ForEachInventoryItem(itemVisit, false);
            }

            if (params.ArgCount == 1)
            {
                TESObjectREFR_Events::SendHolotapeChatter(static_cast<TESObjectREFR*>(DAT_145aa4388), sptaperef, uitapebaseID,
                                                          ustapeuniqueID, params.pArgs[0].GetString(), 0.0f);
            }
            else if (params.ArgCount == 2 && params.pArgs[1].IsNumber())
            {
                TESObjectREFR_Events::SendHolotapeChatter(static_cast<TESObjectREFR*>(DAT_145aa4388), sptaperef, uitapebaseID,
                                                          ustapeuniqueID, params.pArgs[0].GetString(),
                                                          (float)params.pArgs[1].GetNumber());
            }
        }
        ProcessChatterImpl(params);
        break;

    case 2:  // cancel
        ProcessCancel();
        break;

    case 3:  // play a menu sound
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        break;

    case 4:  // register a sound
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
        {
            BGSSoundDescriptorForm* pDescriptor = BGSAudio::GetSoundDescriptor(params.pArgs[0].GetString());
            if (pDescriptor)
            {
                BSSoundHandle sndHandle;
                BSAudioManager::FUN_141ac9a70().GetSoundHandle(sndHandle, *pDescriptor, 0.0f, 0, 0);
                sndHandle.SetOutputModel(BGSAudio::FUN_14082ff20());
                RegisteredSoundsA.Add(sndHandle);
            }
        }
        break;

    case 5:  // play a registered sound
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < RegisteredSoundsA.QSize())
            RegisteredSoundsA[params.pArgs[0].GetUInt()].Play();
        break;

    case 6:  // pause a registered sound
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < RegisteredSoundsA.QSize())
            RegisteredSoundsA[params.pArgs[0].GetUInt()].FUN_141ac80d0();
        break;

    case 7:  // stop a registered sound
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < RegisteredSoundsA.QSize())
            RegisteredSoundsA[params.pArgs[0].GetUInt()].FUN_141ac8110();
        break;

    case 8:  // a text replacement's form ID
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
            GetTextReplaceFormID(params.pArgs[0].GetString(), params.pRetVal);
        break;

    case 9:  // a text replacement's value
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
            GetTextReplaceValue(params.pArgs[0].GetString(), params.pRetVal);
        break;

    case 10:  // send the stored high score to the movie
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
        {
            int highscoreValue = 0;
            MiscStatManager::QueryStat(BSFixedString(params.pArgs[0].GetString()), highscoreValue);
            Scaleform::GFx::Value highscoreScaleformValue((unsigned long)highscoreValue);
            MenuObj.Invoke("SetHighscore", 0, &highscoreScaleformValue, 1);
        }
        break;

    case 11:  // store a new high score
        if (params.ArgCount == 2 && params.pArgs[0].IsString() && params.pArgs[1].IsInt())
        {
            const int iNewScore = params.pArgs[1].GetInt();
            int oldScore = 0;
            MiscStatManager::QueryStat(BSFixedString(params.pArgs[0].GetString()), oldScore);
            if (iNewScore > oldScore)
            {
                BSFixedString statID(params.pArgs[0].GetString());
                MiscStatManager::FUN_1401e14d0(MiscStatManager::MST_MINIGAME, statID, statID.QString(), iNewScore, true);
                MiscStatManager::SendStatUpdateEvent(statID);
            }
        }
        break;

    case 12:  // send the saved data to the movie
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
        {
            BSFixedString saveDataValue;
            BSFixedString saveDataKey(params.pArgs[0].GetString());
            Scaleform::GFx::Value saveDataScaleformValue(
                DAT_145a67e60->QueryHolotapeData(saveDataKey, saveDataValue) ? saveDataValue.QString() : "");
            MenuObj.Invoke("SetSaveData", 0, &saveDataScaleformValue, 1);
        }
        break;

    case 13:  // save data
        if (params.ArgCount == 2 && params.pArgs[0].IsString() && params.pArgs[1].IsString())
        {
            BSFixedString saveDataKey(params.pArgs[0].GetString());
            BSFixedString saveDataValue(params.pArgs[1].GetString());
            DAT_145a67e60->SetHolotapeData(saveDataKey, saveDataValue);
        }
        break;

    case 14:
        DAT_1459da218->DoAction(DO_ACTION_PIPBOY_SELECT, ActionInput::AP_TRY);
        break;

    case 15:
        DAT_1459da218->DoAction(DO_ACTION_PIPBOY_TAB_PREVIOUS, ActionInput::AP_TRY);
        break;

    case 16:
        DAT_1459da218->DoAction(DO_ACTION_PIPBOY_TAB, ActionInput::AP_TRY);
        break;
    }
}
}   // namespace f4m_140b828a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
