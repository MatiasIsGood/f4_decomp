// src/f4staging/f4blk_140b00000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140b0c110
namespace f4m_140b0c110 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESContainer;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }

    char cTESForm[0x1a];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};

class TESObjectMISC;

enum
{
    FORM_TYPE_MISC = 35,   // 'MISC'
};

// src: PC_PDB_2019 (TESObjectMISC: its component list at 0x158)
class TESObjectMISC : public TESBoundObject
{
public:
    enum { kFormType = FORM_TYPE_MISC };

    struct ComponentList
    {
        void* pData;
        unsigned int uiCapacity;
        unsigned int uiPad0C;
        unsigned int uiSize;
    };

    char cOBJ_MISC[0x158 - sizeof(TESBoundObject)];
    ComponentList* pComponents;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

class PlayerCharacter : public TESObjectREFR
{
};

extern PlayerCharacter* DAT_145aa4388;   // the player
extern const char DAT_142d1b800[];

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace Scaleform
{
    namespace GFx
    {
        // src: Scaleform GFx 4 SDK (GFx::Value, 0x18 bytes)
        class Value
        {
        public:
            enum ValueType
            {
                VT_Boolean = 0x02,
                VT_DisplayObject = 0x0a,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f,
            };

            class ObjectInterface
            {
            public:
                bool SetMember(void* pData, const char* pName, const Value& value, bool isDObj);
                void ObjectRelease(Value* pVal, void* pObj);
            };

            Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
            }

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
            void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }

            union ValueUnion
            {
                bool BValue;
                void* pData;
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
        };
    }
}

// src: PC_PDB_2019 (ContainerMenuBase: its IMenu's menuObj at 0x20)
class ContainerMenuBase
{
public:
    void UpdatePlayerHasJunk();

    void* pVTable;
    char cIMenu[0x18];
    Scaleform::GFx::Value menuObj;
};

// The inner lambda: checks one stack of the item.
class StackHasJunkFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.spExtra->HasQuestObjectAlias())
        {
            TESBoundObject* pObject = rItem.pObject;
            TESObjectMISC* pMisc = (pObject && pObject->cFormType == TESObjectMISC::kFormType) ? pObject->As<TESObjectMISC>() : 0;
            if (pMisc && pMisc->pComponents && pMisc->pComponents->uiSize != 0)
                rbHasJunk = true;
        }
        return rbHasJunk ? BSContainer::Stop : BSContainer::Continue;
    }

    const BGSInventoryItem& rItem;
    bool& rbHasJunk;
};

// The lambda in ContainerMenuBase.cpp: an item that is not a quest item and is a misc object made of components is junk.
class PlayerHasJunkFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const StackHasJunkFunctor kStackFunctor = { arItem, rbHasJunk };
        arItem.ForEachStack(kStackFunctor);
        return rbHasJunk ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbHasJunk;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    const PlayerHasJunkFunctor& rFunctor;
};

void FUN_140b0ef60(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// Tells the menu whether the player carries junk (misc items made of components).
// src: PC_PDB_2019 0x140b0c110
void ContainerMenuBase::UpdatePlayerHasJunk()
{
    bool hasJunk = false;
    const PlayerHasJunkFunctor func = { hasJunk };
    PlayerCharacter* pPlayer = DAT_145aa4388;
    BGSInventoryList* pList = pPlayer->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = FUN_1404011f0(pPlayer);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            FUN_140b0ef60(pContainer, kVisitor);
        }
    }
    menuObj.SetMember(DAT_142d1b800, Scaleform::GFx::Value(hasJunk));
}
}   // namespace f4m_140b0c110

// @f4 0x140b0c430
#pragma push_macro("SF_INLINE")
namespace f4m_140b0c430 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct ApplyColorUpdateEvent;

// The Scaleform callbacks an object takes.  src: PC_PDB_2019 (class name)
class UsesBSGFXFunctionHandler {
public:
    uint8_t pad00[0x18];
};
// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;   // +40
    uint8_t InitialState[8];                    // +48
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();
    // src: PC_PDB_2019 (bound names)
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& modes);
    // HUDComponentBase::DisableWidgetDisplay  // src: modding community (Buffout 4 PDB) 0x140a22ce0
    void FUN_140a22ce0();

    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The base of the container menus.  src: PC_PDB_2019 (class name)
class ContainerMenuBase {
public:
    class FXQuantityMenu;
};
// The quantity box of a container menu.  src: PC_PDB_2019 (class name, base and field names)
class ContainerMenuBase::FXQuantityMenu : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    FXQuantityMenu(const BSGFxDisplayObject& arFlashObject, const char* pMemberName);
    virtual ~FXQuantityMenu();

    BSGFxShaderFXTarget Label_tf;                   // +B0
    BSGFxShaderFXTarget Value_tf;                   // +160
    BSGFxShaderFXTarget QuantityBracketHolder_mc;   // +210
};

// Builds a container menu's quantity box: the label, the value and the shaded bracket.
// src: PC_PDB_2019 0x140b0c430
ContainerMenuBase::FXQuantityMenu::FXQuantityMenu(const BSGFxDisplayObject& arFlashObject, const char* pMemberName)
    : BSGFxShaderFXTarget(arFlashObject, pMemberName),
      Label_tf(GetMember("Label_tf")),
      Value_tf(GetMember("Value_tf")),
      QuantityBracketHolder_mc(GetMember("QuantityBracketHolder_mc"))
{
    QuantityBracketHolder_mc.EnableShadedBackground(kBackgroundColor_HUD, DAT_142c48d60);
    ShaderFXObjectsA.push_back(&Label_tf);
    ShaderFXObjectsA.push_back(&Value_tf);
    ShaderFXObjectsA.push_back(&QuantityBracketHolder_mc);
}
}   // namespace f4m_140b0c430
#pragma pop_macro("SF_INLINE")

// @f4 0x140b0ca50
namespace f4m_140b0ca50 {
// src: PC_PDB_2019 0x140b0ca50

struct TESForm0600;
struct BGSInventoryItemStack0600;

struct TBO_InstanceData0600 {
    virtual void Release(uint32_t flags) = 0;
    uint32_t refCount;
};

struct BGSInventoryItem0600 {
    TESForm0600* form;
};

extern "C" float FUN_14016a290(const void* form, const void* data);
extern "C" TBO_InstanceData0600* FUN_1401a61f0(const void* self, uint32_t index);
extern "C" const void* FUN_1401a7c70(const void* self, uint32_t index);
extern "C" void FUN_1402f7b50(void* obj, const void* form, const void* data);

struct BGSObjectInstance0600 {
    BGSObjectInstance0600(const TESForm0600* form, const TBO_InstanceData0600* data) {
        FUN_1402f7b50(this, form, data);
    }
    ~BGSObjectInstance0600() {
        TBO_InstanceData0600* released = data;
        if (released && _InterlockedDecrement(reinterpret_cast<long*>(&released->refCount)) == 0)
            released->Release(1);
    }
    TESForm0600* form;
    TBO_InstanceData0600* data;
};

struct WeightHandler_140b0ca50 {
    virtual void unk00() = 0;       virtual void unk08() = 0;
    virtual void unk10() = 0;       virtual void unk18() = 0;
    virtual void unk20() = 0;       virtual void unk28() = 0;
    virtual void unk30() = 0;       virtual void unk38() = 0;
    virtual void unk40() = 0;       virtual void unk48() = 0;
    virtual void unk50() = 0;       virtual void unk58() = 0;
    virtual void unk60() = 0;       virtual void unk68() = 0;
    virtual void unk70() = 0;       virtual void unk78() = 0;
    virtual void unk80() = 0;       virtual void unk88() = 0;
    virtual void unk90() = 0;       virtual void unk98() = 0;
    virtual void unka0() = 0;       virtual void unka8() = 0;
    virtual void unkb0() = 0;       virtual void unkb8() = 0;
    virtual void unkc0() = 0;       virtual void unkc8() = 0;
    virtual void unkd0() = 0;       virtual void unkd8() = 0;
    virtual void unke0() = 0;       virtual void unke8() = 0;
    virtual void unkf0() = 0;       virtual void unkf8() = 0;
    virtual void unk100() = 0;      virtual void unk108() = 0;
    virtual void unk110() = 0;      virtual void unk118() = 0;
    virtual void unk120() = 0;      virtual void unk128() = 0;
    virtual void unk130() = 0;      virtual void unk138() = 0;
    virtual void unk140() = 0;      virtual void unk148() = 0;
    virtual void unk150() = 0;      virtual void unk158() = 0;
    virtual void unk160() = 0;      virtual void unk168() = 0;
    virtual void unk170() = 0;      virtual void unk178() = 0;
    virtual void unk180() = 0;      virtual void unk188() = 0;
    virtual void unk190() = 0;      virtual void unk198() = 0;
    virtual void unk1a0() = 0;      virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;      virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;      virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;      virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;      virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;      virtual void unk1f8() = 0;
    virtual void unk200() = 0;      virtual void unk208() = 0;
    virtual void unk210() = 0;      virtual void unk218() = 0;
    virtual void unk220() = 0;      virtual void unk228() = 0;
    virtual void unk230() = 0;      virtual void unk238() = 0;
    virtual void unk240() = 0;      virtual void unk248() = 0;
    virtual void unk250() = 0;      virtual void unk258() = 0;
    virtual void unk260() = 0;      virtual void unk268() = 0;
    virtual void unk270() = 0;      virtual void unk278() = 0;
    virtual void unk280() = 0;      virtual void unk288() = 0;
    virtual void unk290() = 0;      virtual void unk298() = 0;
    virtual void unk2a0() = 0;      virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;      virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;      virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;      virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;      virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;      virtual void unk2f8() = 0;
    virtual void unk300() = 0;      virtual void unk308() = 0;
    virtual void unk310() = 0;      virtual void unk318() = 0;
    virtual void unk320() = 0;      virtual void unk328() = 0;
    virtual void unk330() = 0;      virtual void unk338() = 0;
    virtual void unk340() = 0;      virtual void unk348() = 0;
    virtual void unk350() = 0;      virtual void unk358() = 0;
    virtual void unk360() = 0;      virtual void unk368() = 0;
    virtual void unk370() = 0;      virtual void unk378() = 0;
    virtual void unk380() = 0;      virtual void unk388() = 0;
    virtual void unk390() = 0;      virtual void unk398() = 0;
    virtual void unk3a0() = 0;      virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;      virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual float unk3c8(const TESForm0600* form, const BGSInventoryItemStack0600* stack,
                         float weight, void* extra) = 0;
};

extern WeightHandler_140b0ca50* DAT_145aa4388;

int32_t FUN_140b0ca50(void* context, BGSInventoryItem0600* item1, uint32_t index1,
                      BGSInventoryItem0600* item2, uint32_t index2)
{
    int32_t result = 0;
    {
        TESForm0600* form = item1->form;
        TBO_InstanceData0600* data1 = FUN_1401a61f0(item1, index1);
        BGSObjectInstance0600 itemInstance1(form, data1);

        form = item2->form;
        TBO_InstanceData0600* data2 = FUN_1401a61f0(item2, index2);
        BGSObjectInstance0600 itemInstance2(form, data2);

        float weight1 = FUN_14016a290(item1->form, itemInstance1.data);
        weight1 = (0.0f < weight1) ? weight1 : 0.0f;

        float weight2 = FUN_14016a290(item2->form, itemInstance2.data);
        weight2 = (0.0f < weight2) ? weight2 : 0.0f;

        if (item1->form && FUN_1401a7c70(item1, index1))
            {
                WeightHandler_140b0ca50* h = DAT_145aa4388;
                TESForm0600* f1 = item1->form;
                weight1 = h->unk3c8(f1, static_cast<const BGSInventoryItemStack0600*>(FUN_1401a7c70(item1, index1)), weight1, 0);
            }

        if (item1->form && FUN_1401a7c70(item1, index2))
            {
                WeightHandler_140b0ca50* h = DAT_145aa4388;
                TESForm0600* f2 = item2->form;
                weight2 = h->unk3c8(f2, static_cast<const BGSInventoryItemStack0600*>(FUN_1401a7c70(item2, index2)), weight2, 0);
            }

        if (weight2 > weight1) result = 1; else result = (weight1 > weight2) ? -1 : 0;
    }
    return result;
}
}   // namespace f4m_140b0ca50
