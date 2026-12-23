// src/f4staging/f4blk_141380000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14138c440
namespace f4m_14138c440 {
class BGSKeyword;

// src: PC_PDB_2019 0x140400050
class TESObjectREFR
{
public:
    bool WornHasKeyword(BGSKeyword* keyword) const;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2
    };
};

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& text) const = 0;
};

namespace Internal
{
// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Message text) : message(text), cachedMessage() {}

    void GetErrorMsg(BSFixedString& text) const override;

private:
    Message message;
    mutable BSFixedString cachedMessage;
};
}

// src: RTTI
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

private:
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void UnidentifiedSlot45();
    virtual void UnidentifiedSlot46();
    virtual void UnidentifiedSlot47();
    virtual void UnidentifiedSlot48();
    virtual void UnidentifiedSlot49();
    virtual void UnidentifiedSlot50();
    virtual void UnidentifiedSlot51();
    virtual void UnidentifiedSlot52();
    virtual void UnidentifiedSlot53();
    virtual void UnidentifiedSlot54();
    virtual void UnidentifiedSlot55();
    virtual void UnidentifiedSlot56();
    virtual void UnidentifiedSlot57();
    virtual void UnidentifiedSlot58();
    virtual void UnidentifiedSlot59();

    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        ErrorLogger::Severity severity) const;

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        unsigned int stackID, ErrorLogger::Severity severity) const;
};
}

// src: reasoned name from the null keyword check
extern const char DAT_142d94e60[];

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x14138c440
bool mem_Actor_WornHasKeyword(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
    TESObjectREFR* apSelf, BGSKeyword* arg1)
{
    bool hasKeyword = false;
    if (arg1)
        hasKeyword = apSelf->WornHasKeyword(arg1);
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error(DAT_142d94e60);
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::kError);
    }
    return hasKeyword;
}
}
}
}   // namespace f4m_14138c440

// @f4 0x14138c4e0
namespace f4m_14138c4e0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class Actor;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    bool IsAnOwner(const Actor* apActor, bool abUseFaction, bool abRequiresOwner) const;
};

// GameScript::`anonymous namespace'::mem_Actor_WouldBeStealing
// src: PC_PDB_2019 0x14138c4e0
bool FUN_14138c4e0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESObjectREFR* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        bResult = !arg1->IsAnOwner(apSelf, true, false);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check stealing on a none ref"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_14138c4e0

// @f4 0x14138c720
namespace f4m_14138c720 {
enum ENUM_FORM_ID {
    kFormType_None = 0
};

// src: PC_PDB_2019 (class name)
class NiAVObject {};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {};

// src: PC_PDB_2019 (template name)
template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class TBO_InstanceData;
class BGSKeyword;

// src: PC_PDB_2019 (class and member name)
class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (class name; reasoned vtable slot)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm;
class TESObjectREFR;

// src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (class and member name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// src: PC_PDB_2019 (class name; reasoned layout for the slots and member used here)
class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual bool IsBoundObject() const; // slot 46
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual TESObjectREFR* AsReference(); // slot 51

    char pad08[0x1a - 0x08];
    uint8_t eFormType;
};

// src: PC_PDB_2019 (class and member name)
class TESObject : public TESForm {
public:
    const char* GetModelFileName(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (class name)
class TESBoundObject : public TESObject {
};

// src: PC_PDB_2019 (class name; reasoned layout for the slot and members used here)
class TESObjectREFR : public TESForm {
public:
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual void VirtualFunction3C();
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void VirtualFunction4E();
    virtual void VirtualFunction4F();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction5A();
    virtual void VirtualFunction5B();
    virtual void VirtualFunction5C();
    virtual void VirtualFunction5D();
    virtual void VirtualFunction5E();
    virtual void VirtualFunction5F();
    virtual void VirtualFunction60();
    virtual void VirtualFunction61();
    virtual void VirtualFunction62();
    virtual void VirtualFunction63();
    virtual void VirtualFunction64();
    virtual void VirtualFunction65();
    virtual void VirtualFunction66();
    virtual void VirtualFunction67();
    virtual void VirtualFunction68();
    virtual void VirtualFunction69();
    virtual void VirtualFunction6A();
    virtual void VirtualFunction6B();
    virtual void VirtualFunction6C();
    virtual void VirtualFunction6D();
    virtual void VirtualFunction6E();
    virtual void VirtualFunction6F();
    virtual void VirtualFunction70();
    virtual void VirtualFunction71();
    virtual void VirtualFunction72();
    virtual void VirtualFunction73();
    virtual void VirtualFunction74();
    virtual void VirtualFunction75();
    virtual void VirtualFunction76();
    virtual void VirtualFunction77();
    virtual void VirtualFunction78();
    virtual void VirtualFunction79();
    virtual void VirtualFunction7A();
    virtual void VirtualFunction7B();
    virtual void VirtualFunction7C();
    virtual void VirtualFunction7D();
    virtual void VirtualFunction7E();
    virtual void VirtualFunction7F();
    virtual void VirtualFunction80();
    virtual void VirtualFunction81();
    virtual void VirtualFunction82();
    virtual void VirtualFunction83();
    virtual void VirtualFunction84();
    virtual void VirtualFunction85();
    virtual void VirtualFunction86();
    virtual void VirtualFunction87();
    virtual void VirtualFunction88();
    virtual void VirtualFunction89();
    virtual void VirtualFunction8A();
    virtual void VirtualFunction8B();
    virtual NiAVObject* Get3D(); // slot 140

    char pad1b[0x50 - 0x20];
    IKeywordFormBase kKeywordForm;
    char pad58[0xe0 - 0x58];
    TESBoundObject* pBaseObject;
    char pade8[0x100 - 0xe8];
    ExtraDataList* pExtraList;
};

// src: PC_PDB_2019 (class and member name)
class Actor : public TESObjectREFR {
public:
    void QueueAttachDogObject(ENUM_FORM_ID aeFormType, NiAVObject* apObject, TESBoundObject* apBaseObject);
};

namespace BSModelDB {
    // src: PC_PDB_2019 (struct name; reasoned layout for demand arguments)
    struct DBTraits {
        // src: PC_PDB_2019 (struct name; reasoned fields)
        struct ArgsType {
            ArgsType()
                : uiLODFadeMult(7)
                , uiUnk04(0)
                , bBit0(true)
                , bBit1(false)
                , bBit2(true)
                , bBit3(true)
                , bBit4(false)
                , bBit5(true)
            {}
            ~ArgsType() {}

            uint32_t uiLODFadeMult;
            uint32_t uiUnk04;
            bool bBit0 : 1;
            bool bBit1 : 1;
            bool bBit2 : 1;
            bool bBit3 : 1;
            bool bBit4 : 1;
            bool bBit5 : 1;
        };
    };
}

namespace BSResource {
    enum ErrorCode {
        kErrorCode_None = 0
    };

    // src: PC_PDB_2019 (struct name; reasoned layout)
    struct EntryBase {
        char opaque[0x20];
    };

    // src: PC_PDB_2019 (class and member name)
    class EntryDBBaseUtil {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits>
    class EntryDB;

    // src: PC_PDB_2019 (template name)
    template <class Traits, class Database>
    struct EntryDBTraits {
        struct CArgs;
    };

    // src: PC_PDB_2019 (template name; reasoned layout)
    template <class T, class Args>
    class Entry : public EntryBase {
    public:
        T data;
    };

    // src: PC_PDB_2019 (template and member name; reasoned layout)
    template <class T>
    class EntryQueue {
    public:
        void Push(T* apEntry);

        uint32_t lock;
        T* head;
        T** tail;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB> ModelDBTraits;
typedef BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs> ModelEntry;

namespace BSResource {
    // src: PC_PDB_2019 (template specialization; reasoned layout)
    template <>
    class EntryDB<BSModelDB::DBTraits> {
    public:
        EntryQueue<ModelEntry>& GetQueue(unsigned int auiIndex)
        {
            return releaseQueues[auiIndex & 511];
        }

        void Release(ModelEntry* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
                GetQueue(releaseIndex + 511).Push(apEntry);
            }
        }

        char prefix[0x88700];
        EntryQueue<ModelEntry> releaseQueues[512];
        volatile unsigned int releaseIndex;
    };
}

extern ModelDB* DAT_1458cd0a0;

namespace BSResource {
    // src: PC_PDB_2019 (template name; reasoned layout)
    template <class T, class Database>
    class RHandleType {
    public:
        RHandleType() : entry(nullptr) {}
        ~RHandleType()
        {
            if (entry) {
                DAT_1458cd0a0->Release(entry);
            }
        }

        T* entry;
    };
}

typedef BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;

namespace BSModelDB {
    bool GetCached(const char* apName, ModelHandle& arHandle);
    BSResource::ErrorCode Demand(const char* apName, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs);
}

extern BGSKeyword* DAT_1459d7190;
extern BGSKeyword* DAT_1459d71c8;

namespace BSScript {
    class IVirtualMachine;
}

namespace GameScript {
namespace {
    // src: PC_PDB_2019 0x14138c720
    void mem_Actor_DogPlaceInMouth(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apActor, TESForm* apForm)
    {
        if (!apForm) {
            return;
        }

        TESObjectREFR* pRef = apForm->AsReference();
        TESBoundObject* pObj = nullptr;
        if (pRef) {
            pObj = pRef->pBaseObject;
        } else if (apForm->IsBoundObject()) {
            pObj = static_cast<TESBoundObject*>(apForm);
        }

        if (!pObj) {
            return;
        }

        BGSKeyword* pDogKw = DAT_1459d7190;
        if (!pDogKw) {
            return;
        }
        TBO_InstanceData* pActorInst = apActor->pExtraList->GetInstanceData();
        if (!apActor->kKeywordForm.HasKeyword(pDogKw, pActorInst)) {
            return;
        }

        BGSKeyword* pNoDogKw = DAT_1459d71c8;
        BGSKeywordForm* pKwForm = BGSKeywordForm::GetFormAsKeywordForm(pObj);
        if (pNoDogKw && pKwForm) {
            TBO_InstanceData* pInst = pRef ? pRef->pExtraList->GetInstanceData() : nullptr;
            if (pKwForm->HasKeyword(pNoDogKw, pInst)) {
                return;
            }
        }

        ModelHandle kHandle;
        NiAVObject* p3D = pRef ? pRef->Get3D() : nullptr;
        if (!p3D) {
            if ((!BSModelDB::GetCached(pObj->GetModelFileName(nullptr), kHandle) || !(p3D = kHandle.entry->data.m_pObject))
                && BSModelDB::Demand(pObj->GetModelFileName(nullptr), kHandle, BSModelDB::DBTraits::ArgsType()) == BSResource::kErrorCode_None
                && kHandle.entry) {
                p3D = kHandle.entry->data.m_pObject;
            }
        }

        if (p3D) {
            apActor->QueueAttachDogObject(static_cast<ENUM_FORM_ID>(pObj->eFormType), p3D, pObj);
        }
    }
}

} // namespace GameScript
}   // namespace f4m_14138c720
