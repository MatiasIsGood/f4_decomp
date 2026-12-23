// src/f4staging/f4blk_140b10000_8_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include <memory>
#include "NiPointer.h"

// @f4 0x140b181b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b181b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b181b0 (function name, parameter and the locals cleanedNameBuf, nameBuf, info, currentText,
// itemArray, requiredItems, lambda, uicount, tagResult, args, selectedIndex, resetRotation, reshow, isCookingMenu, cmenuName)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace Scaleform
{
    // src: PDB 1.10.155 (class template Ptr and its member)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        // Q14: the two setters below (operator=(bool) and SetInt) carry __forceinline because the Scaleform SDK declares
        // them SF_INLINE, which expands to __forceinline under MSVC (to be confirmed against the SDK header); with plain
        // inline they stay calls. Every other member is plain inline and gives the same bytes.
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
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
                bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                unsigned int GetArraySize(void* apData) const;
                bool GetElement(void* apData, unsigned int auiIndex, Value* apValue) const;
                bool GotoAndPlay(void* apData, const char* apFrame, bool abStop);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Boolean = 0x02,
                VT_Int = 0x03,
                VT_String = 0x06,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }

            Value(const Value& arSource) : pObjectInterface(0), Type(arSource.Type)
            {
                mValue = arSource.mValue;
                DataAux = arSource.DataAux;
                if (arSource.IsManagedValue()) AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            const Value& operator=(const Value& arSource);

            __forceinline const Value& operator=(bool abValue)
            {
                ChangeType(VT_Boolean);
                mValue.BValue = abValue;
                return *this;
            }

            inline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            inline bool IsArray() const { return GetType() == VT_Array; }
            inline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            inline bool IsString() const { return GetType() == VT_String; }
            inline bool GetBool() const { return mValue.BValue; }
            inline long GetInt() const { return mValue.IValue; }
            inline const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

            __forceinline void SetInt(long aiValue)
            {
                ChangeType(VT_Int);
                mValue.IValue = aiValue;
            }

            inline bool GetMember(const char* apName, Value* apValue) const
            {
                return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
            }

            inline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            inline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            inline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

            inline unsigned int GetArraySize() const
            {
                return pObjectInterface->GetArraySize(mValue.pData);
            }

            inline bool GetElement(unsigned int auiIndex, Value* apValue) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIndex, apValue);
            }

            inline bool GotoAndPlay(const char* apFrame)
            {
                return pObjectInterface->GotoAndPlay(mValue.pData, apFrame, false);
            }

            inline bool GotoAndStop(const char* apFrame)
            {
                return pObjectInterface->GotoAndPlay(mValue.pData, apFrame, true);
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

            inline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            inline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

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

// src: PDB 1.10.155 (enumeration HUDColorTypes, the enumerators up to the one the code passes)
enum HUDColorTypes
{
    NO_COLOR_MULTIPLIER = 0,
    MENU_NO_COLOR_BACKGROUND = 1,
    GAMEPLAY_HUD_COLOR = 2
};

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArrayIterator: the base, the constructor, operator* and operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    T* operator->() const { return const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin, end, AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    unsigned int Add(T&& amValue)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        new (static_cast<T*>(QBuffer()) + uiNewIndex) T(amValue);
        return uiNewIndex;
    }

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template BSScrapArray over the scrap-heap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members, the copy constructor)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (member, the conversion)
class TESObjectREFR;
class BGSKeyword;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41fe0 (QString); src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x14204c330
namespace InterfaceStrings
{
    const BSFixedString& QSoundMenuCancel();
}

// src: PC_PDB_2019 0x141b42a90 (class BSFixedStringCS and QLength); src: PDB 1.10.155 (its member)
class BSFixedStringCS
{
public:
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (base, size)
class TESBoundObject : public TESForm
{
public:
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060;
};

// src: PDB 1.10.155 (the form components before the keyword form in TESObjectMISC: bases and sizes)
class TESFullName : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class BGSModelMaterialSwap : public BaseFormComponent { public: uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; };
// src: PDB 1.10.155 (class, base, size)
class TESIcon : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class TESValueForm : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class TESWeightForm : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class BGSDestructibleObjectForm : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class BGSMessageIcon : public BaseFormComponent { public: uint64_t unk008; uint64_t unk010; };
// src: PDB 1.10.155 (class, base, size)
class BGSPickupPutdownSounds : public BaseFormComponent { public: uint64_t unk008; uint64_t unk010; };
// src: PDB 1.10.155 (class, base, size)
class TESDescription : public BaseFormComponent { public: uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; };

class TBO_InstanceData;

// src: PDB 1.10.155 (virtual slots 0 and 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases, members, the override of HasKeyword)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class BGSMessage;

// src: PC_PDB_2019 0x140049c00 (GetFeaturedItemMessage); src: PDB 1.10.155 (base, size)
class BGSFeaturedItemMessage : public BaseFormComponent
{
public:
    static BGSMessage* GetFeaturedItemMessage(TESForm* apForm);

    uint64_t unk008;
};

// src: PDB 1.10.155 (bases, members up to the keyword form)
class TESObjectMISC : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon,
                      public TESValueForm, public TESWeightForm, public BGSDestructibleObjectForm, public BGSMessageIcon,
                      public BGSPickupPutdownSounds, public BGSKeywordForm, public BGSFeaturedItemMessage
{
public:
    uint64_t unk158; uint64_t unk160;
};

// src: PDB 1.10.155 (bases, member)
class BGSMessage : public TESForm, public TESFullName, public TESDescription
{
public:
    BSFixedStringCS SWFFile;  // 68
    uint64_t unk070; uint64_t unk078;
};

// src: PDB 1.10.155 (base)
class BGSKeyword : public TESForm
{
};

// src: PDB 1.10.155 (base, members, QForm)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* QForm() const { return pForm; }

    TESForm* pForm;
    unsigned char eType;
    BSFixedString cFormEditorID;
};

// A default object (its form is the keyword the scrap check tests); the shared map does not name it
extern BGSDefaultObject DAT_1459dc7d8;

// src: PDB 1.10.155 (members; GetInstanceData and GetDisplayFullName)
class BGSInventoryItem
{
public:
    TBO_InstanceData* GetInstanceData(unsigned int auiStackID) const;
    const char* GetDisplayFullName(unsigned int auiStackID) const;

    TESBoundObject* pObject;
    uint64_t unk008;
};

// src: PC_PDB_2019 (the shared map's names for the three settings)
extern SettingT<INISettingCollection> fInspect3DScreenPositionX;
extern SettingT<INISettingCollection> fInspect3DScreenPositionY;
extern SettingT<INISettingCollection> fInspectItemScreenScale;

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundName);
}

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* apText, const char* apSubText, bool abWarning, bool abDoSubText);
}

// src: PDB 1.10.155 (base, size, the virtual destructor)
class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();

    uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
};

// src: PC_PDB_2019 0x1420f1d90 (CreateAndSetFiltersToHUD); src: PDB 1.10.155 (base, size, the virtual destructor)
class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    virtual ~BSGFxShaderFXTarget();

    void CreateAndSetFiltersToHUD(HUDColorTypes aeColorType, float afBrightness);

    uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint64_t unk008;
};

// src: PC_PDB_2019 0x14128b630 (SetModelScreenPosition), 0x14128b3d0 (Zoom); src: PDB 1.10.155 (base, size, the zoom members)
class Inventory3DManager : public BSInputEventUser
{
public:
    void SetModelScreenPosition(const NiPoint3& arPosition, bool abImmediate);
    void StoreModelPosition();
    void Zoom(float afZoom);

    uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    float fStoredXRotation;  // 120
    float fZoomDirection;    // 124
    float fZoomProgress;     // 128
    float MinZoomModifier;   // 12c
    float MaxZoomModifier;   // 130
    uint32_t unk134; uint64_t unk138;
};

class InventoryInterface
{
public:
    // src: PC_PDB_2019 0x1401a34e0 (operator=); src: PDB 1.10.155 (the member)
    class Handle
    {
    public:
        Handle& operator=(const unsigned int& arID);
        operator const unsigned int&() const { return uiID; }

        unsigned int uiID;
    };
};

// src: PDB 1.10.155 (class template BSTSmallArray over the small-array allocator: the buffer union and the size)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T& operator[](unsigned int auiIndex)
    {
        T* pBuffer = (uiAllocSize & 0x80000000) ? inlineBuffer : pData;
        return pBuffer[auiIndex];
    }

    unsigned int uiAllocSize;  // 0: the high bit marks a heap block
    union
    {
        T inlineBuffer[N];  // 8
        T* pData;
    };
};

// src: PDB 1.10.155 (members; GetFilterFlag)
class InventoryUserUIInterfaceEntry
{
public:
    int GetFilterFlag() const;

    InventoryInterface::Handle hInvHandle;  // 0
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 8
    uint64_t unk018;  // 18
};

// src: PC_PDB_2019 (the address); src: PDB 1.10.155 (the invalid entry the interface returns)
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;

// src: PC_PDB_2019 0x140aed200, 0x140aed280 (SetInventoryRef, UpdateInventory_Full); src: PDB 1.10.155 (members, ForEachEntry)
class InventoryUserUIInterface
{
public:
    void SetInventoryRef(BSPointerHandle<TESObjectREFR> ahInventoryRef);
    void UpdateInventory_Full();

    InventoryUserUIInterfaceEntry& GetEntry(int aiIndex)
    {
        if (!bEntriesInvalid && aiIndex >= 0 && (unsigned int)aiIndex < StackedEntriesA.size)
            return StackedEntriesA[aiIndex];
        return DAT_145a66bb0;
    }

    template <class TFunc>
    void ForEachEntry(const TFunc& arForEachFunc)
    {
        for (BSTArrayIterator<InventoryUserUIInterfaceEntry> iter = StackedEntriesA.begin(), iterEnd = StackedEntriesA.end();
             iter != iterEnd && !bEntriesInvalid; ++iter)
        {
            if (arForEachFunc(*iter) == BSContainer::Stop)
                break;
        }
    }

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050;
    BSPointerHandle<TESObjectREFR> hInventoryRef;  // 58
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 60
    bool bEntriesInvalid;  // 78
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

// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);
    virtual void MapCodeObjectFunctions();

    uint64_t unk008;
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
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;  // 40
    uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068;
};

struct UIShaderFXInfo;
// src: PDB 1.10.155 (struct template, its nested allocator class)
template <unsigned int Alignment> struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

// src: PC_PDB_2019 0x140b326d0 (SetUpButtonBar); src: PDB 1.10.155 (base, members, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& aColorFXInfos,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& aBackgroundFXInfos) const;

protected:
    void SetUpButtonBar(BSGFxShaderFXTarget& arParent, const char* apInstanceName, HUDColorTypes aeColorType);

public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 70
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;  // 88
    uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
};

// src: PDB 1.10.155 (class template BSTTuple and its members)
template <class T0, class T1>
struct BSTTuple
{
    T0 First;
    T1 Second;
};

// src: PDB 1.10.155 (the nested union SharedVal)
// src: PC_PDB_2019 (namespace BGSTypedFormValuePair: the union SharedVal and the function template ForEachPair, whose
// kept copies take the functor by const reference and a const array pointer, e.g. 0x140b2d930)
namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };

    template <class TFunctor>
    void ForEachPair(const TFunctor& arFunctor, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apArray)
    {
        if (apArray)
        {
            for (BSTArrayConstIterator<BSTTuple<TESForm*, SharedVal> > iter = apArray->begin(), iterEnd = apArray->end();
                 iter != iterEnd; ++iter)
            {
                if (arFunctor(iter->First, iter->Second.i) == BSContainer::Stop)
                    break;
            }
        }
    }
}

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class BGSPerk;
class TBO_InstanceData;

// src: PDB 1.10.155 (size)
class BGSInventoryList
{
public:
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
};

// src: PDB 1.10.155 (base, the required-item array member)
class BGSConstructibleObject : public TESForm
{
public:
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;  // 50
    uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080;
};

// src: PC_PDB_2019 (RequestInventoryItem); src: PDB 1.10.155 (the method)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& auiID) const;

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8;
};

// src: PC_PDB_2019 0x140bebe50 (GetInventoryFilterFlag); src: PDB 1.10.155 (base, members, virtual slots 20 to 27)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    struct ModChoiceData
    {
        union
        {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;
        unsigned char cRank;
        unsigned char Index;
        uint16_t unk032; uint32_t unk034;
    };

protected:
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();

public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& arParams);
    virtual void BuildConfirmed(bool abIsBuildingNewItem) = 0;

protected:
    virtual bool GetWorkbenchHasInventory() const;
    virtual const ModChoiceData* QCurrentModChoiceData() const;
    virtual void ShowBuildFailureMessage();
    virtual bool TryCreate() = 0;

    int GetInventoryFilterFlag() const;

public:
    void ShutdownMenu();
    bool GenerateBestRecipe(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRecipeArray,
                            const BGSInventoryList& arInventory,
                            BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arRequiredItems);

    uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108;
    Inventory3DManager _3DModelManager;  // 110
    BGSInventoryList OptimizedAutoBuildInv;  // 250
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;  // 2D0
    unsigned int uiModChoiceIndex;      // 2E8
    unsigned int uiLastModChoiceIndex;  // 2EC
    bool bRepairing;                    // 2F0
    bool bQueueHide;                    // 2F1
    bool bHiding;                       // 2F2
    bool VATSWasEnabled;                // 2F3
    uint32_t unk2F4;
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 2F8
    uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328;
    uint32_t unk330; uint8_t unk334;
    bool bInitialized;                  // 335
    bool bSoundsQueued;                 // 336
    uint8_t unk337; uint64_t unk338;
};

enum EQUIP_TYPE
{
    ET_NONE = 0,
    ET_EQUIPPED = 1,
    ET_LEFT_HAND_EQUIP = 2,
    ET_RIGHT_HAND_EQUIP = 3,
    ET_BOTH_HAND_EQUIP = 4,
    ET_WILL_EQUIP_AGAIN = 5
};
class TESBoundObject;
class BGSObjectInstanceExtra;
class ExtraDataList;
class NiAVObject;

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (the CreateArray method; size)
        class Movie
        {
        public:
            void CreateArray(Value* apValue);

            uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
        };
    }
}

// src: PDB 1.10.155 (enumeration UI_MESSAGE_TYPE, the enumerators the code passes)
enum UI_MESSAGE_TYPE
{
    UIMT_UPDATE = 0,
    UIMT_SHOW = 1,
    UIMT_RESHOW = 2,
    UIMT_HIDE = 3,
    UIMT_FORCE_HIDE = 4
};

// src: PDB 1.10.155 (enumeration WARNING_TYPES, the enumerators up to the one the code passes)
enum WARNING_TYPES
{
    WARN_DEFAULT = 0,
    WARN_INGAME_MESSAGE = 0x1a,
};

class IMessageBoxCallback;

// src: PC_PDB_2019 0x1412ada10 (CreateOKMessage); src: PDB 1.10.155 (the method)
class MessageMenuManager
{
public:
    void CreateOKMessage(const char* apMessage, const char* apTitle, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                         bool abShowCancel);

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
};

// src: PDB 1.10.155 (the virtual slots)
class IMessageBoxCallback
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char acButtonIndex) = 0;
};

// src: PC_PDB_2019 0x141b28970 (SetTextEntryMode); src: PDB 1.10.155 (the method)
class ControlMap
{
public:
    void SetTextEntryMode(bool abEnabled);

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140;
};

// src: PC_PDB_2019 0x14204cb90 (AddMessage); src: PDB 1.10.155 (the method)
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
};

class BSInputDeviceManager;
class BSVirtualKeyboardDevice;

// src: PC_PDB_2019 0x141b2c000 (QVkeyboard); src: PDB 1.10.155 (the method)
class BSInputDeviceManager
{
public:
    BSVirtualKeyboardDevice* QVkeyboard();

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
};

// src: PDB 1.10.155 (the kbInfo struct, the members; the virtual slots the code uses)
class BSVirtualKeyboardDevice
{
public:
    struct kbInfo
    {
        const char* pDefault;                        // 0
        void (*pfCbDone)(void*, const char*);        // 8
        void (*pfCbUserCancel)(void*, const char*);  // 10
        void* pCbData;                              // 18
        unsigned int maxLen;                        // 20
        unsigned int vOffset;                       // 24
        bool LengthIndicatorVisibility;             // 28
        bool IsPasswordField;                       // 29
    };

    virtual void Initialize();
    virtual void Poll(float afTimeDelta);
    virtual void Shutdown();
    virtual bool IsConnected() const;
    virtual ~BSVirtualKeyboardDevice();
    virtual void ClearInputState();
    virtual void Start(const kbInfo* apInfo);
    virtual void Stop();
    virtual void UserCancelled();
};

class ExamineMenu;

// src: PDB 1.10.155 (class, nested types, the virtual slots)
class ExamineConfirmMenu
{
public:
    enum CONFIRM_TYPE
    {
    };

    struct InitData
    {
        virtual ~InitData();

        InitData(const char* apConfirmQuestion, const char* apButtonLabel, bool abHasCancelButton);

        BSFixedString ConfirmQuestion;   // 8
        BSFixedStringCS ButtonLabel;     // 10
        CONFIRM_TYPE ConfirmType;        // 18
        bool HasCancelButton;            // 1c
    };

    struct InitDataScrap : InitData
    {
        InitDataScrap(const char* apConfirmQuestion, const char* apButtonLabel, const char* apScrapSourceName,
                      const BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator>& arScrapResults);

        BSFixedStringCS ScrapSourceName;  // 20
        BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator> ScrapResultsA;  // 28
    };

    class ICallback
    {
    public:
        // Q14: the menu pointer is set by the base constructor, so it is stored before the derived vtable pointer
        ICallback(ExamineMenu* apMenu) : pThisMenu(apMenu) {}
        virtual ~ICallback();
        virtual void OnAccept() = 0;

        ExamineMenu* pThisMenu;  // 8
    };
};

// src: PDB 1.10.155 (the lambda type of this function: its captures and call operator)
class lambda_5ebabcdff3c73801d9e6f0f7cf481b40
{
public:
    int operator()(TESForm* apForm, unsigned int auiIndex) const;

    ExamineMenu* pThis;                // 0
    Scaleform::GFx::Value* pItemArray;  // 8
    unsigned int* pUICount;             // 10
    unsigned int* pTagResult;           // 18
};

// src: PC_PDB_2019 0x140b181b0, 0x140b1f9e0 and the callees' addresses; src: PDB 1.10.155 (base, members, enumeration,
// nested class, virtual slots 1 and 28 to 63)
class ExamineMenu : public WorkbenchMenuBase
{
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& arParams);
    enum INSPECT_MODE_STATE
    {
        IMS_MOD_SLOT_SELECT = 0,
        IMS_SELECT_NEW_MOD = 1,
        IMS_INV_COMPONENT_SELECT = 2,
        IMS_ITEM_SELECT = 3,
        IMS_CONFIRM = 4
    };

    // src: PC_PDB_2019 0x140b21c70, 0x140b22470; src: PDB 1.10.155 (base, size)
    class FXExamineMenu : public BSGFxShaderFXTarget
    {
    public:
        FXExamineMenu(const Scaleform::GFx::Value& arMenuBase);

        void ShowFeaturedItemVaultBoy(const BSFixedStringCS& arSWFFile);

        uint64_t unk0B0; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8; uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8; uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8; uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6A0; uint64_t unk6A8; uint64_t unk6B0; uint64_t unk6B8; uint64_t unk6C0; uint64_t unk6C8; uint64_t unk6D0; uint64_t unk6D8; uint64_t unk6E0; uint64_t unk6E8; uint64_t unk6F0; uint64_t unk6F8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7A0; uint64_t unk7A8; uint64_t unk7B0; uint64_t unk7B8; uint64_t unk7C0; uint64_t unk7C8; uint64_t unk7D0; uint64_t unk7D8; uint64_t unk7E0; uint64_t unk7E8; uint64_t unk7F0; uint64_t unk7F8; uint64_t unk800; uint64_t unk808; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898; uint64_t unk8A0; uint64_t unk8A8; uint64_t unk8B0; uint64_t unk8B8; uint64_t unk8C0; uint64_t unk8C8; uint64_t unk8D0; uint64_t unk8D8; uint64_t unk8E0; uint64_t unk8E8; uint64_t unk8F0; uint64_t unk8F8; uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928;
    };

    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const;

protected:
    virtual void ShowCurrent3D();
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject* apObject, Scaleform::GFx::Value& arList);
    virtual void BuildPossibleModList(TESBoundObject* apObject);
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value& arList);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool abForce);
    virtual BGSObjectInstanceExtra* GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();
    virtual const ExtraDataList* GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char* GetCurrentName();
    virtual void RenameCurrent(const char* apName);
    virtual void UpdateItemCard(bool abCompare);
    virtual void UpdateItemList(int aiIndexToSelect);
    virtual const char* GetBuildConfirmButtonLabel() const;
    virtual void GetBuildConfirmQuestion(char* apBuffer, unsigned int auiBufferSize) const;
    virtual bool GetCanRepairSelectedItem();
    virtual NiAVObject* GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
    virtual const char* GetMenuName() const;
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR> ahRef, const InventoryUserUIInterfaceEntry& arEntry,
                                          Scaleform::GFx::Value& arObject);
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation(bool abRotation);
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();
    virtual void UpdateModChoiceList();

    void SetInspectModeState(INSPECT_MODE_STATE aeState);
    void UpdateItemSelectList();
    void ItemSelect(const Scaleform::GFx::FunctionHandler::Params& arParams);
    int GetSelectedIndex() const;
    bool CheckRequirements(const ModChoiceData& arModChoice, bool abCheckRank);
    void ShowConfirmMenu(ExamineConfirmMenu::InitData* apInitData, ExamineConfirmMenu::ICallback* apCallback);
    BGSInventoryItem* GetModdedInventoryItem();
    void BuildWeaponScrappingArray();
    void VerifyComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);
    unsigned int ShouldShowTagForSearchButton();

public:
    void UpdateRequiredPartsList();
    static void VirtualKeyboardDone(void* apData, const char* apText);

    uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360;
    INSPECT_MODE_STATE eInspectModeState;  // 368
    BSPointerHandle<TESObjectREFR> InventorySource;  // 36C
    InventoryUserUIInterface InvInterface;  // 370
    InventoryInterface::Handle hModItem;  // 3F0
    unsigned int ModStack;  // 3F4
    uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420;
    BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator> ScrappingArrayA;  // 428
    uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460;
    Scaleform::GFx::Value ButtonAnimBase;  // 468
    Scaleform::GFx::Value ItemList;  // 488
    Scaleform::GFx::Value ItemNameTextField;  // 4A8
    Scaleform::GFx::Value ItemInfoList;  // 4C8
    Scaleform::GFx::Value ModChoiceList;  // 4E8
    Scaleform::GFx::Value ModSlotList;  // 508
    Scaleform::GFx::Value CurrentModsList;  // 528
    BGSInventoryItem ModdedInventoryItem;  // 548
    bool bQueueItemHighlight;  // 558
    uint8_t unk559; uint16_t unk55A;
    float ZoomDistance;  // 55C
    uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590;
    const BGSMod::Attachment::Mod* pNullMod;  // 598
    Scaleform::GFx::Value RequirementsList;  // 5A0
    Scaleform::GFx::Value ItemSelectList;  // 5C0
    const BGSKeyword* pKeyword;  // 5E0
    bool bQueueChangeCameraPosition;  // 5E8
    bool bReturnToInspect;  // 5E9
    bool bHighlightStoredItem;  // 5EA
    bool bTextEntry;  // 5EB
    bool bVirtualKeyboardPendingEvt;  // 5EC
    bool InspectMode;  // 5ED
    bool InspectingSingleItem;  // 5EE
    bool InspectingFeaturedItem;  // 5EF
    bool ShowFeaturedItemMessage;  // 5F0
    char renameItemTo[260];  // 5F1
    char renameItemCancelState[260];  // 6F5
    uint8_t unk7F9; uint16_t unk7FA; uint32_t unk7FC; uint64_t unk800; uint64_t unk808;
};
namespace
{
    // src: PDB 1.10.155 (class ExitCallback: the callback of the exit confirmation)
    class ExitCallback : public ExamineConfirmMenu::ICallback
    {
    public:
        ExitCallback(ExamineMenu* apMenu) : ICallback(apMenu) {}

        virtual void OnAccept();
    };

    // src: PDB 1.10.155 (class ScrapItemCallback: the callback of the scrap confirmation)
    class ScrapItemCallback : public ExamineConfirmMenu::ICallback
    {
    public:
        ScrapItemCallback(ExamineMenu* apMenu, int aiSelectedIndex) : ICallback(apMenu)
        {
            iSelectedIndex = aiSelectedIndex;
        }

        virtual void OnAccept();

        int iSelectedIndex;  // 10
    };
}

// src: PC_PDB_2019 (the addresses); src: PDB 1.10.155 (what each holds; the shared map names none of them)
extern BGSInventoryInterface* DAT_1458d4980;
extern ControlMap* DAT_1459da210;
extern UIMessageQueue* DAT_1458d0ac8;
extern BSInputDeviceManager* DAT_145a5f668;
// Q14: the string value of a game setting, read through an accessor (the shared Setting.h has only Float()); the call
// form decides that the value is read before the other arguments' calls
inline const char* SettingString(const Setting& arSetting) { return arSetting.uValue.str; }
extern SettingT<GameSettingCollection> sExitWorkbenchMenu;
extern SettingT<GameSettingCollection> sScrapItem;
extern SettingT<GameSettingCollection> sModMenuCannotBuild;
extern const char DAT_142c4bb83[];
extern SettingT<GameSettingCollection> sCannotScrap;
extern MessageMenuManager* DAT_1458d0ae8;
extern void DAT_140b19a70(void*, const char*);  // ExamineMenu::VirtualKeyboardUserCancelled
extern float DAT_14377d6d0;
extern float DAT_145b5b6d0;
extern float DAT_14377d748;
extern float DAT_14377d700;
extern float DAT_14377d6e8;

// src: PC_PDB_2019 0x140b181b0
void ExamineMenu::Call(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    switch ((int)(intptr_t)arParams.pUserData)
    {
    case 0:
        if (arParams.ArgCount == 12)
        {
            if (InspectMode)
                MenuObj.Invoke("StartInspectMode");
            RegisterMenuComponents(arParams);
            return;
        }
        break;
    case 12:
    {
        Scaleform::GFx::Value resetRotation;
        Scaleform::GFx::Value reshow;
        Scaleform::GFx::Value isCookingMenu;
        MenuObj.GetMember("resetItemRotation", &resetRotation);
        MenuObj.GetMember("shouldReshow", &reshow);
        MenuObj.GetMember("isCookingMenu", &isCookingMenu);
        if (!resetRotation.GetBool() && !isCookingMenu.GetBool())
            _3DModelManager.StoreModelPosition();
        if (reshow.GetBool())
            ShowCurrent3D();
        UpdateItemCard(true);
        return;
    }
    case 13:
        UpdateModChoiceList();
        return;
    case 14:
        if (arParams.ArgCount == 2)
        {
            SwitchMod(arParams.pArgs[0].GetInt(), arParams.pArgs[1]);
            UpdateRequiredPartsList();
            UpdateItemCard(true);
            return;
        }
        break;
    case 15:
        if (arParams.ArgCount == 5)
            ItemSelect(arParams);
        return;
    case 16:
    {
        Scaleform::GFx::Value args[1];
        Scaleform::GFx::Value selectedIndex;
        RequirementsList.GetMember("selectedIndex", &selectedIndex);
        args[0].SetInt(selectedIndex.GetInt() >= 0 ? selectedIndex.GetInt() : 0);
        ItemSelectList.Invoke("SetFilter", 0, args, 1);
        return;
    }
    case 17:
        SetInspectModeState(IMS_ITEM_SELECT);
        return;
    case 10:
        UpdateItemSelectList();
        return;
    case 19:
        RevertToInventoryItem();
        ShowCurrent3D();
        return;
    case 20:
        if (QCurrentModChoiceData())
            *arParams.pRetVal = CheckRequirements(*QCurrentModChoiceData(), arParams.pArgs[0].GetBool());
        return;
    case 21:
        *arParams.pRetVal =  pNullMod != 0 ;
        return;
    case 22:
        UpdateRequiredPartsList();
        return;
    case 23:
    {
        bool bShowScrapButton = true;
         const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(InvInterface.GetEntry(GetSelectedIndex()).hInvHandle);
        if (pItem)
            bShowScrapButton = pItem->pObject && pItem->pObject->GetPlayable(0);
        MenuObj.SetMember("showScrapButton", bShowScrapButton);
        CreateModdedInventoryItem();
        ShowCurrent3D();
        OnSwitchBaseItem();
        return;
    }
    case 6:
        if (!bInitialized)
            break;
        if (InspectMode)
        {
            ShutdownMenu();
            BSFixedString cmenuName(GetMenuName());
            DAT_1458d0ac8->AddMessage(cmenuName, UIMT_HIDE);
            return;
        }
        if (bQueueHide || bHiding)
            return;
        ShowConfirmMenu(new ExamineConfirmMenu::InitData(SettingString(sExitWorkbenchMenu), "$EXIT", true), new ExitCallback(this));
        return;
    case 24:
    {
        unsigned int tagResult = ShouldShowTagForSearchButton();
        if (tagResult && QCurrentModChoiceData() && QCurrentModChoiceData()->pRecipe &&
            QCurrentModChoiceData()->pRecipe->pRequiredItemA)
        {
            if (uiModChoiceIndex < ModChoiceArray.size && ModChoiceArray[uiModChoiceIndex].pRecipe)
            {
                BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > requiredItems;
                GenerateBestRecipe(ModChoiceArray[uiModChoiceIndex].pRequiredItems, OptimizedAutoBuildInv, requiredItems);
                // Q14: the counter is declared before the array value (its zero is stored first)
                unsigned int uicount = 0;
                Scaleform::GFx::Value itemArray;
                pUIMovie->CreateArray(&itemArray);
                lambda_5ebabcdff3c73801d9e6f0f7cf481b40 lambda = { this, &itemArray, &uicount, &tagResult };
                BGSTypedFormValuePair::ForEachPair(lambda, ModChoiceArray[uiModChoiceIndex].pRequiredItems);
            }
            *arParams.pRetVal = true;
            UpdateRequiredPartsList();
        }
        else
        {
            *arParams.pRetVal = false;
        }
         break;
    }
    case 25:
        *arParams.pRetVal = ShouldShowTagForSearchButton() != 0;
        break;
    case 18:
        if (!InspectMode && !bQueueHide && !bHiding)
        {
            InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
            if (bTextEntry)
            {
                // Q14: the argument string is tested through one read (null test and first character)
                const char* pNewName;
                if (arParams.ArgCount > 0 && arParams.pArgs[0].IsString() && (pNewName = arParams.pArgs[0].GetString()) != 0 && *pNewName)
                {
                    const size_t uiLength = strlen(arParams.pArgs[0].GetString());
                    MemoryManager::AutoScrapBuffer cleanedNameBuf(uiLength + 1, 8);
                    char* pSource = static_cast<char*>(cleanedNameBuf.pPtr);
                    strcpy_s(pSource, uiLength + 1, arParams.pArgs[0].GetString());
                    MemoryManager::AutoScrapBuffer nameBuf(uiLength + 1, 8);
                    // Q14: the cleaned text is written back into the first buffer, as the game does
                    char* pDest = static_cast<char*>(cleanedNameBuf.pPtr);
                     bool bInTag = false;
                    unsigned int uiDest = 0;
                    for (unsigned int i = 0; i < uiLength; ++i)
                    {
                        if (bInTag)
                        {
                            if (pSource[i] == '>')
                                bInTag = false;
                        }
                        else if (pSource[i] == '<')
                        {
                            bInTag = true;
                        }
                        else
                        {
                            pDest[uiDest] = pSource[i];
                            ++uiDest;
                        }
                    }
                    pDest[uiDest] = 0;
                    if (pDest && *pDest)
                        RenameCurrent(pDest);
                }
                bTextEntry = false;
                DAT_1459da210->SetTextEntryMode(false);
                hModItem = entry.hInvHandle.uiID;
                ModStack = entry.usStackIndexA[0];
                UpdateItemList(0);
                break;
            }
            bTextEntry = true;
            DAT_1459da210->SetTextEntryMode(true);
            memset(renameItemCancelState, 0, sizeof(renameItemCancelState));
            Scaleform::GFx::Value currentText;
            ItemNameTextField.GetMember("text", &currentText);
            strcpy_s(renameItemCancelState, sizeof(renameItemCancelState), currentText.GetString());
            BSVirtualKeyboardDevice::kbInfo info;
            info.pDefault = 0;
            info.pfCbDone = 0;
            info.pfCbUserCancel = 0;
            info.maxLen = 0x40;
            info.vOffset = 0;
            info.LengthIndicatorVisibility = false;
            info.IsPasswordField = false;
            // Q14: the callback data is assigned after the flags, as the game stores it
            info.pCbData = this;
            info.pDefault = GetCurrentName();
            info.LengthIndicatorVisibility = true;
            info.pfCbDone = VirtualKeyboardDone;
            info.pfCbUserCancel = DAT_140b19a70;
            DAT_145a5f668->QVkeyboard()->Start(&info);
            break;
        }
        break;
    case 26:
        ToggleItemEquipped();
        break;
    case 27:
        RepairSelectedItem();
        break;
    case 28:
        *arParams.pRetVal = GetCanRepairSelectedItem();
        break;
    case 29:
    {
        InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
        *arParams.pRetVal = GetInventoryEntryEquipState(entry) == ET_EQUIPPED;
        break;
    }
    case 30:
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(ModdedInventoryItem.pObject);
        if (pKeywordForm && pKeywordForm->HasKeyword(static_cast<BGSKeyword*>(DAT_1459dc7d8.QForm()), ModdedInventoryItem.GetInstanceData(0)))
        {
            SendHUDMessage::ShowHUDMessage(SettingString(sCannotScrap), 0, true, true);
            break;
        }
        if (GetModdedInventoryItem())
        {
            BuildWeaponScrappingArray();
            ScrapItemCallback* pCallback = new ScrapItemCallback(this, GetSelectedIndex());
            ExamineConfirmMenu::InitDataScrap* pInitData =
                new ExamineConfirmMenu::InitDataScrap(SettingString(sScrapItem), "$SCRAP", GetModdedInventoryItem()->GetDisplayFullName(0), ScrappingArrayA);
            ShowConfirmMenu(pInitData, pCallback);
        }
        break;
    }
    case 31:
        VerifyComponents(arParams);
        break;
    case 32:
        DAT_1458d0ae8->CreateOKMessage(DAT_142c4bb83, SettingString(sModMenuCannotBuild), 0, WARN_INGAME_MESSAGE, false);
        UIUtils::PlayMenuSound("UIMenuCancel");
        break;
    case 33:
        SetMouseRotation(true);
        break;
    case 34:
        SetMouseRotation(false);
        break;
    case 35:
        ResetHighlight();
        break;
    case 36:
    {
        float fZoom = ZoomDistance - DAT_145b5b6d0 * DAT_14377d6d0 * DAT_14377d748;
        float fMin = DAT_14377d700 * _3DModelManager.MaxZoomModifier;
         fZoom = fZoom > fMin ? fZoom : fMin;
        _3DModelManager.Zoom(fZoom - ZoomDistance);
        ZoomDistance = fZoom;
        break;
    }
    case 37:
    {
        float fZoom = ZoomDistance + DAT_145b5b6d0 * DAT_14377d6d0 * DAT_14377d748;
        float fMax = -(DAT_14377d6e8 * _3DModelManager.MinZoomModifier);
         fZoom = fZoom >= fMax ? fMax : fZoom;
        _3DModelManager.Zoom(fZoom - ZoomDistance);
        ZoomDistance = fZoom;
        break;
    }
    }

    WorkbenchMenuBase::Call(arParams);
}
}   // namespace f4m_140b181b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
