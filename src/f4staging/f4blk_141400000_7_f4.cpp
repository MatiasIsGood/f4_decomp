// src/f4staging/f4blk_141400000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x1414070f0
namespace f4m_1414070f0 {
void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiItemSize);

// The thread scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        FUN_141b10d50(this, kFunctor, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->pBuffer)
        {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->uiBufferSize, sizeof(T));
        if (uiIndex != 0xffffffff)
        {
            T* pItem = static_cast<T*>(this->pBuffer) + uiIndex;
            if (pItem)
                *pItem = arItem;
        }
    }
};

class BGSLocationRefType;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    const BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>* GetLocRefTypeArray() const;
    BGSLocationRefType* GetBaseLocationRefType() const;
};

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    TypeInfo() : uiData(0) {}
    TypeInfo(const TypeInfo& arType) : uiData(arType.uiData) {}

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable() : varType()
    {
        varType.eRawType = 0;
        value.p = 0;
    }

    void ChangeType(const TypeInfo& arType)
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        kOld.value = value;
        value.p = 0;
        kOld.Cleanup();
    }

    TypeInfo varType;
    union
    {
        int i;
        void* p;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) { kWrappedVar.ChangeType(QTypeInfo(arVM)); }

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
    template <class Allocator> void ReplaceArray(const BSTArray<T, Allocator>& arArray, IVirtualMachine& arVM);

    Variable kWrappedVar;
};
} // namespace BSScript

namespace GameScript
{
// src: PC_PDB_2019 0x1414070f0
BSScript::ArrayWrapper<BGSLocationRefType*> mem_ObjectReference_GetLocRefTypes(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf)
{
    BSScript::ArrayWrapper<BGSLocationRefType*> kResult(*apVM);
    const BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator>* pArray = apSelf->GetLocRefTypeArray();
    if (pArray)
    {
        kResult.ReplaceArray(*pArray, *apVM);
    }
    else
    {
        BGSLocationRefType* pBaseType = apSelf->GetBaseLocationRefType();
        if (pBaseType)
        {
            BSTArray<BGSLocationRefType*, BSScrapArrayAllocator> tempA(1);
            tempA.push_back(pBaseType);
            kResult.ReplaceArray(tempA, *apVM);
        }
    }
    return kResult;
}
} // namespace GameScript
}   // namespace f4m_1414070f0

// @f4 0x141407dd0
namespace f4m_141407dd0 {
class ActorValueInfo;
class BGSInventoryList;
class BGSKeyword;
class ExtraDataList;
class ScrapHeap;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
struct LOADED_REF_DATA;

void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);

// src: reasoned name from the scrap heap allocator layout
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// src: PC_PDB_2019 0x14141ff50
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    unsigned int refCount;
};

// src: PC_PDB_2019 0x141407dd0
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community
template <class Event>
class BSTEventSource {
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    BSSpinLock lock;
    bool notifying;
};

// src: modding community
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 0x141407dd0
struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

// src: PC_PDB_2019 0x141407dd0
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript {

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual const BSFixedString& GetErrorMessage() const = 0;
};

namespace Internal {

// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) : message(message) {}
    virtual const BSFixedString& GetErrorMessage() const;

private:
    Message message;
    BSFixedString cachedMessage;
};

}  // namespace Internal

// src: PC_PDB_2019 0x14273fc70
class ErrorLogger {
public:
    enum Severity {
        kWarning = 2
    };
};

// src: PC_PDB_2019 0x141407dd0
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void UnidentifiedVirtual01() = 0;
    virtual void UnidentifiedVirtual02() = 0;
    virtual void UnidentifiedVirtual03() = 0;
    virtual void UnidentifiedVirtual04() = 0;
    virtual void UnidentifiedVirtual05() = 0;
    virtual void UnidentifiedVirtual06() = 0;
    virtual void UnidentifiedVirtual07() = 0;
    virtual void UnidentifiedVirtual08() = 0;
    virtual void UnidentifiedVirtual09() = 0;
    virtual void UnidentifiedVirtual0A() = 0;
    virtual void UnidentifiedVirtual0B() = 0;
    virtual void UnidentifiedVirtual0C() = 0;
    virtual void UnidentifiedVirtual0D() = 0;
    virtual void UnidentifiedVirtual0E() = 0;
    virtual void UnidentifiedVirtual0F() = 0;
    virtual void UnidentifiedVirtual10() = 0;
    virtual void UnidentifiedVirtual11() = 0;
    virtual void UnidentifiedVirtual12() = 0;
    virtual void UnidentifiedVirtual13() = 0;
    virtual void UnidentifiedVirtual14() = 0;
    virtual void UnidentifiedVirtual15() = 0;
    virtual void UnidentifiedVirtual16() = 0;
    virtual void UnidentifiedVirtual17() = 0;
    virtual void UnidentifiedVirtual18() = 0;
    virtual void UnidentifiedVirtual19() = 0;
    virtual void UnidentifiedVirtual1A() = 0;
    virtual void UnidentifiedVirtual1B() = 0;
    virtual void UnidentifiedVirtual1C() = 0;
    virtual void UnidentifiedVirtual1D() = 0;
    virtual void UnidentifiedVirtual1E() = 0;
    virtual void UnidentifiedVirtual1F() = 0;
    virtual void UnidentifiedVirtual20() = 0;
    virtual void UnidentifiedVirtual21() = 0;
    virtual void UnidentifiedVirtual22() = 0;
    virtual void UnidentifiedVirtual23() = 0;
    virtual void UnidentifiedVirtual24() = 0;
    virtual void UnidentifiedVirtual25() = 0;
    virtual void UnidentifiedVirtual26() = 0;
    virtual void UnidentifiedVirtual27() = 0;
    virtual void UnidentifiedVirtual28() = 0;
    virtual void UnidentifiedVirtual29() = 0;
    virtual void UnidentifiedVirtual2A() = 0;
    virtual void UnidentifiedVirtual2B() = 0;
    virtual void UnidentifiedVirtual2C() = 0;
    virtual void UnidentifiedVirtual2D() = 0;
    virtual void UnidentifiedVirtual2E() = 0;
    virtual void UnidentifiedVirtual2F() = 0;
    virtual void UnidentifiedVirtual30() = 0;
    virtual void UnidentifiedVirtual31() = 0;
    virtual void UnidentifiedVirtual32() = 0;
    virtual void UnidentifiedVirtual33() = 0;
    virtual void UnidentifiedVirtual34() = 0;
    virtual void UnidentifiedVirtual35() = 0;
    virtual void UnidentifiedVirtual36() = 0;
    virtual void UnidentifiedVirtual37() = 0;
    virtual void UnidentifiedVirtual38() = 0;
    virtual void UnidentifiedVirtual39() = 0;
    virtual void UnidentifiedVirtual3A() = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, unsigned int, ErrorLogger::Severity) const = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, ErrorLogger::Severity) const = 0;
};

// src: PC_PDB_2019 0x141444030
class TypeInfo {
public:
    enum RawType { kNone };

    TypeInfo() : bits(0) {}
    void SetRawType(RawType type) { rawType = type; }

private:
    union {
        uintptr_t bits;
        RawType rawType;
    };
};

// src: PC_PDB_2019 0x1426f0960
class Variable {
public:
    Variable() { type.SetRawType(TypeInfo::kNone); value = 0; }
    ~Variable() { Cleanup(); }

    void SetType(const TypeInfo& newType)
    {
        Variable replacement(newType);
        Swap(replacement);
    }

private:
    explicit Variable(const TypeInfo& initialType) : type(initialType), value(0) {}

    void Swap(Variable& other)
    {
        TypeInfo previousType = type;
        type = other.type;
        other.type = previousType;

        uintptr_t previousValue = value;
        value = other.value;
        other.value = previousValue;
    }

    void Cleanup();

    TypeInfo type;
    uintptr_t value;
};

// src: PC_PDB_2019 0x141444030
template <class T>
class ArrayWrapper {
public:
    explicit ArrayWrapper(IVirtualMachine& vm) { array.SetType(QTypeInfo(vm)); }
    static TypeInfo QTypeInfo(IVirtualMachine& vm);

    template <class Allocator>
    void ReplaceArray(const BSTArray<T, Allocator>& values, IVirtualMachine& vm);

private:
    Variable array;
};

}  // namespace BSScript

// src: PC_PDB_2019 0x1401f2ce0
namespace Workshop {
bool IsWorkshopActi(const TESObjectREFR&);
BGSKeyword* GetWorkshopLinkedRefKeyword();
}

extern const char DAT_142da8598[];

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x14141e140
struct GetWorkshopResourceObjectsLinkedRefChildVisitor {
    BSTArray<TESObjectREFR*, BSScrapArrayAllocator>* objects;
    const ActorValueInfo* resource;
    unsigned int count;
};

}  // namespace
}  // namespace GameScript

void FUN_14141e140(ExtraDataList*, GameScript::GetWorkshopResourceObjectsLinkedRefChildVisitor&, BGSKeyword*);

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141407dd0
BSScript::ArrayWrapper<TESObjectREFR*> mem_ObjectReference_GetWorkshopResourceObjects(
    BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
    const ActorValueInfo* arg1, unsigned int arg2)
{
    BSScript::ArrayWrapper<TESObjectREFR*> result(*apVM);
    if (Workshop::IsWorkshopActi(*apSelf)) {
        BSTArray<TESObjectREFR*, BSScrapArrayAllocator> temparray;
        ExtraDataList* extraList = apSelf->spExtraList;
        GetWorkshopResourceObjectsLinkedRefChildVisitor visitor = { &temparray, arg1, arg2 };
        FUN_14141e140(extraList, visitor, Workshop::GetWorkshopLinkedRefKeyword());
        result.ReplaceArray(temparray, *apVM);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message(DAT_142da8598);
        apVM->PostCachedErrorToLogger(message, auiStackID, BSScript::ErrorLogger::kWarning);
    }
    return result;
}

}  // namespace
}  // namespace GameScript
}   // namespace f4m_141407dd0
