// src/f4staging/f4blk_141400000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x141403b10
namespace f4m_141403b10 {
class TESObjectREFR;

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

namespace BGSMod
{
namespace Attachment
{
class Mod;
} // namespace Attachment
} // namespace BGSMod

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    static bool AttachModToReference(TESObjectREFR& arRef, BGSMod::Attachment::Mod& arMod, unsigned int auiAttachIndex, unsigned int auiRank);
};

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::RefrOrInventoryObj)
struct RefrOrInventoryObj
{
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    unsigned short usUniqueID;
};
} // namespace GameScript

// GameScript::`anonymous namespace'::ModifyInventoryItemMod (inventory item overload)
bool FUN_141403a70(TESObjectREFR* apContainer, unsigned short ausUniqueID, BGSMod::Attachment::Mod* apMod, unsigned char acRank, bool abAttach);

// GameScript::`anonymous namespace'::mem_ObjectReference_AttachMod
// src: PC_PDB_2019 0x141403b10
bool FUN_141403b10(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, GameScript::RefrOrInventoryObj* apSelf, BGSMod::Attachment::Mod* arg1, unsigned int arg2)
{
    bool bResult = false;
    if (arg1)
    {
        if (apSelf->pRef)
            bResult = BGSObjectInstanceExtra::AttachModToReference(*apSelf->pRef, *arg1, arg2, 1);
        else
            bResult = FUN_141403a70(apSelf->pContainer, apSelf->usUniqueID, arg1, (unsigned char)arg2, true);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot attach None mod"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_141403b10

// @f4 0x141403c20
#pragma push_macro("VF_PAD")
#pragma push_macro("VF_PAD10")
namespace f4m_141403c20 {
// src: PC_PDB_2019 0x141403c20

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    Handle handle;
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char type) const;
    void* unk00;
    void* unk08;
};

class ExtraDataList {
public:
    char unk00[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;

    void SetAttachRef(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
    void AddAttachRefChild(BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle);
};

class TESForm {
public:
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68(int arg);
#define VF_PAD(n) virtual void p##n()
#define VF_PAD10(p) VF_PAD(p##0); VF_PAD(p##1); VF_PAD(p##2); VF_PAD(p##3); VF_PAD(p##4); VF_PAD(p##5); VF_PAD(p##6); VF_PAD(p##7); VF_PAD(p##8); VF_PAD(p##9)
    VF_PAD10(a); VF_PAD10(b); VF_PAD10(c); VF_PAD10(d); VF_PAD10(e); VF_PAD10(f);
    VF_PAD10(g); VF_PAD10(h); VF_PAD10(i); VF_PAD10(j); VF_PAD10(k); VF_PAD10(l);
    VF_PAD(m0); VF_PAD(m1); VF_PAD(m2); VF_PAD(m3); VF_PAD(m4); VF_PAD(m5);
    virtual void* vf460();

    bool IsCreated() const;
    void SetInGameFormFlags(unsigned short flags, bool set);
};

class TESObjectREFR : public TESForm {
public:
    char unk08[0xf8];
    ExtraDataList* extraList;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    void StoreRefAttachNodeInitialPosition();
    void UnregisterFromPrecomputedVisibility() const;
    void AttachToParentRef3D();
};

extern unsigned char DAT_1436d9990;

void AttachRefHelper(TESObjectREFR* parent, TESObjectREFR* child) {
    if (!child->IsCreated()) {
        return;
    }

    child->vf68(0x40000000);
    ExtraDataList* childExtra = child->extraList;
    childExtra->SetAttachRef(parent->GetHandle());
    child->SetInGameFormFlags(4, true);
    parent->SetInGameFormFlags(4, true);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > childHandle = child->GetHandle();
    do {
        if (parent->vf460()) {
            bool has = false;
            {
                ExtraDataList* extra = parent->extraList;
                BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extra->lock);
                has = extra->list.HasExtra(0xad);
            }
            if (!has) {
                parent->extraList->AddAttachRefChild(childHandle);
                parent->StoreRefAttachNodeInitialPosition();
                break;
            }
        }
        parent->extraList->AddAttachRefChild(childHandle);
    } while (false);

    if (child->vf460()) {
        if (!DAT_1436d9990) {
            child->UnregisterFromPrecomputedVisibility();
        }
        child->AttachToParentRef3D();
    }
}
}   // namespace f4m_141403c20
#pragma pop_macro("VF_PAD")
#pragma pop_macro("VF_PAD10")

// @f4 0x141403e00
namespace f4m_141403e00 {
enum EXTRA_FLAGS_ENUM
{
    kExtraFlag_BlockActivate = 1,
    kExtraFlag_BlockActivatePlayerOnly = 8
};

class ExtraDataList
{
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
};

template <class T>
class BSTSmartPointer
{
public:
    T* ptr;
};

struct PickRefStateChangedEvent
{
    bool bFlag0;
    bool bFlag1;
};

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& aEvent);
};

class BSTGlobalEvent
{
public:
    template <class T>
    class EventSource
    {
    public:
        EventSource(void* apSource);
        uint64_t unk00;
        uint64_t unk08;
        BSTEventSource<T> source;
    };
};

namespace BSScript
{
class IVirtualMachine;
}

class TESForm
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void SetChanged(uint32_t auiFlags);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESForm
{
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    void* pParentCell;
    uint64_t data0;
    uint64_t data1;
    uint64_t data2;
    uint64_t data3;
    uint64_t data4;
    uint64_t data5;
    void* pLoadedData;
    void* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* DAT_1458d42c0;
extern uint8_t* DAT_1458cec18;
extern uint8_t DAT_1458d42d0[];

namespace GameScript
{
namespace
{
// src: PC_PDB_2019 0x141403e00
void mem_ObjectReference_BlockActivation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, bool arg1, bool arg2)
{
    apSelf->SetChanged(0x80000000u);
    apSelf->spExtraList.ptr->SetExtraFlag(kExtraFlag_BlockActivate, arg1);
    apSelf->spExtraList.ptr->SetExtraFlag(kExtraFlag_BlockActivatePlayerOnly, arg2);
    PickRefStateChangedEvent event;
    event.bFlag0 = true;
    event.bFlag1 = true;
    BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* source = DAT_1458d42c0;
    if (!source)
    {
        source = new (DAT_1458d42d0) BSTGlobalEvent::EventSource<PickRefStateChangedEvent>(DAT_1458cec18 + 0x10);
        DAT_1458d42c0 = source;
    }
    source->source.Notify(event);
}
}
}
}   // namespace f4m_141403e00
