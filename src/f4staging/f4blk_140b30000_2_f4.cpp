// src/f4staging/f4blk_140b30000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include "Setting.h"

// @f4 0x140b32230
namespace f4m_140b32230 {
class TESBoundObject;
class TBO_InstanceData;
class BGSAttachParentArray;

namespace BGSMod { namespace Attachment {
class Mod {
public:
    static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject&, const Mod&);
};
} }

extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t, unsigned int, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    explicit BSExtraData(unsigned char type) : pNext(0), uiUnknown10(0), cType(type) {}
    // Field names below are guesses (only their offsets are known).
    BSExtraData* pNext;
    unsigned short uiUnknown10; // meaning unknown
    unsigned char cType;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    virtual ~BGSObjectInstanceExtra();
    BGSObjectInstanceExtra() : BSExtraData(0x35), pModData(0) {}
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    unsigned RemoveMod(const BGSMod::Attachment::Mod*, unsigned char);
    void AddMod(const BGSMod::Attachment::Mod&, unsigned char, unsigned char, bool);
    unsigned RemoveInvalidMods(const BGSAttachParentArray*);

    void* pModData; // inferred from mod operations
    unsigned short usItemIndex; // inferred from GetItem
};

class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData*);
    bool RemoveExtra(unsigned char);
    // Field names below are guesses (only their offsets are known).
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    void RemoveExtra(unsigned char type) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(lock);
        list.RemoveExtra(type);
    }
    void AddExtra(BSExtraData* extra) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(lock);
        list.AddExtra(extra);
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject*, bool);
    void SetFavorite(char);
    BaseExtraList list;
    BSReadWriteLock lock;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
        bool HasFlag5() const { return (usFlags >> 5) & 1; }
    };
    class StackDataWriteFunctor {
    public:
        virtual void WriteDataImpl(TESBoundObject&, Stack&) = 0;
        unsigned short uiUnknown08; // meaning unknown
    };
};

// TESForm::GetFormComponent
BGSAttachParentArray* FUN_140154b60(TESBoundObject*, unsigned int);

namespace {
class ApplyChangesFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    virtual void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack);
    // Field roles inferred from the constructor and WriteDataImpl.
    BGSObjectInstanceExtra* pInstanceExtra;
    TESBoundObject* pObject;
    const BGSMod::Attachment::Mod* pMod;
    unsigned char cRank;
    bool bRemoveMod;
    bool bCheckStackFlags;
    char cFavorite;
};
}

// src: PC_PDB_2019 0x140b32230
void ApplyChangesFunctor::WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack)
{
    if (bCheckStackFlags && arStack.HasFlag5())
        return;

    ExtraDataList* extra = arStack.spExtra.ptr;
    extra->RemoveExtra(0x35);
    extra->RemoveExtra(0xBA);

    if (!pInstanceExtra)
        pInstanceExtra = new BGSObjectInstanceExtra;
    if (pMod) {
        unsigned char rank = cRank;
        if (!rank)
            rank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*pObject, *pMod);
        if (bRemoveMod)
            pInstanceExtra->RemoveMod(pMod, 0xFF);
        else
            pInstanceExtra->AddMod(*pMod, 0, rank, true);
    }

    pInstanceExtra->RemoveInvalidMods(FUN_140154b60(pObject, 'APPA'));
    extra->AddExtra(pInstanceExtra);
    extra->CreateInstanceData(pObject, true);
    if (cFavorite != -2)
        extra->SetFavorite(cFavorite);
}
}   // namespace f4m_140b32230

// @f4 0x140b32870
namespace f4m_140b32870 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    long iLock;
};

// Holds a write lock for its scope.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Empties the array, keeping its buffer.
    void clear()
    {
        if (Allocator::data)
            size = 0;
    }
};

struct UIShaderFXInfo;

// The game's arrays use a 16-byte aligned heap allocator with the same layout as the shared heap allocator.
typedef BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> UIShaderFXInfoArray;

// src: PC_PDB_2019 (GameMenuBase: its shader effect quads at 0x98 and 0xb0, their lock at 0xc8)
class GameMenuBase
{
public:
    virtual ~GameMenuBase();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();

private:
    virtual void AppendShaderFXInfos(UIShaderFXInfoArray& arQuads, UIShaderFXInfoArray& arBackgroundQuads) const;   // slot 19 (+0x98)

protected:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();

    char cData08[0x98 - 8];
    UIShaderFXInfoArray kShaderFXQuads;             // 0x98
    UIShaderFXInfoArray kShaderFXBackgroundQuads;   // 0xb0
    BSReadWriteLock kShaderFXLock;                  // 0xc8
};

// Gathers the menu's shader effect quads for the renderer; true when there are any.
// src: PC_PDB_2019 0x140b32870
bool GameMenuBase::CacheShaderFXQuadsForRenderer_Impl()
{
    BSAutoWriteLock kLock(&kShaderFXLock);
    kShaderFXQuads.clear();
    kShaderFXBackgroundQuads.clear();
    AppendShaderFXInfos(kShaderFXQuads, kShaderFXBackgroundQuads);
    return kShaderFXQuads.size != 0 || kShaderFXBackgroundQuads.size != 0;
}
}   // namespace f4m_140b32870

// @f4 0x140b32c00
namespace f4m_140b32c00 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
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

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& first, B& second);

    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD's button hints.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    ButtonHintBar(const Scaleform::GFx::Value& value, const char* name);

    uint8_t padB0[0x28];
};

// src: PC_PDB_2019 0x140b32c00
template <>
void BSGFxObject::make_unique_ptr<ButtonHintBar, BSGFxShaderFXTarget, char*>(std::unique_ptr<ButtonHintBar>& pointer,
                                                                           BSGFxShaderFXTarget& first, char*& second)
{
    pointer = std::unique_ptr<ButtonHintBar>(new ButtonHintBar(first, second));
}
}   // namespace f4m_140b32c00
