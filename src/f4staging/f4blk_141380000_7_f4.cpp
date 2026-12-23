// src/f4staging/f4blk_141380000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1413870f0
namespace f4m_1413870f0 {
// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


class BSStorage;

// Reference counting for objects shared by pointer.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

namespace GameScript {

// src: f4decomp_symbols.json (GameScript::WriteFormIDToSave)
bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

// A script call that waits for the game.  src: PC_PDB_2019 GameScript::DelayFunctor
class DelayFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~DelayFunctor();

protected:
    virtual bool SaveImpl(BSStorage& arStorage) const = 0;

public:
    unsigned int uiStackID;
};

namespace {

// Brings an actor back to life.  src: RTTI (GameScript::`anonymous namespace'::ResurrectFunctor)
class ResurrectFunctor : public DelayFunctor {
protected:
    virtual bool SaveImpl(BSStorage& arStorage) const;

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;
};

// Saves the form ID of the actor to bring back.
// src: PC_PDB_2019 0x1413870f0
bool ResurrectFunctor::SaveImpl(BSStorage& arStorage) const
{
    NiPointer<Actor> sptargetActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTargetActor, sptargetActor);
    return WriteFormIDToSave(arStorage, sptargetActor ? sptargetActor->iFormID : 0);
}

}

}
}   // namespace f4m_1413870f0

// @f4 0x141387360
namespace f4m_141387360 {
class BGSPerk;
class Actor
{
public:
    uint8_t GetPerkRank(const BGSPerk* perk);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* text;
};

namespace BSScript {

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {

template <class Source>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(Source message) : source(message) {}
    virtual void GetErrorMsg(BSFixedString& message) const;

private:
    Source source;
    BSFixedString cachedMessage;
};

}

class IVirtualMachine
{
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void PostError(const ICachedErrorMessage& message, unsigned int stackId, int severity);
};

}

namespace GameScript { namespace {

// src: PC_PDB_2019 0x141387360
bool mem_Actor_HasPerk(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSPerk* arg1)
{
    bool hasPerk = false;
    if (arg1) {
        hasPerk = apSelf->GetPerkRank(arg1) != 0;
    } else {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("HasPerk called with invalid Perk"), auiStackID, 2);
    }
    return hasPerk;
}

}

bool (*const FUN_141387360_ref)(BSScript::IVirtualMachine*, unsigned int, Actor*, BGSPerk*) = &mem_Actor_HasPerk;

}
}   // namespace f4m_141387360

// @f4 0x141387400
namespace f4m_141387400 {
extern "C" {
extern void* DAT_142d8dce0[];
extern const char DAT_142d93d18[];
void __fastcall FUN_14270a120(void* p);
void __fastcall FUN_141b41ca0(void* dst);
void __fastcall FUN_141b41e60(void* s);
void __fastcall FUN_14270a140(void* p);
void __fastcall FUN_140da6310(void* self, void* arg);
}

struct Str_141387400 {
    void* ptr;
    __forceinline void Init() { FUN_141b41ca0(this); }
    __forceinline ~Str_141387400() { FUN_141b41e60(this); }
};

struct BaseMsg_141387400 {
    const void* vtbl;
    __forceinline BaseMsg_141387400() { FUN_14270a120(this); }
    __forceinline ~BaseMsg_141387400() { FUN_14270a140(this); }
};

struct Packet_141387400 {
    BaseMsg_141387400 base;
    const char* msg;
    Str_141387400 name;
    __forceinline Packet_141387400(const char* s) {
        base.vtbl = DAT_142d8dce0;
        msg = s;
        name.Init();
    }
};

struct VM_141387400 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void ReportError(Packet_141387400* pkt, uint32_t stackId, uint32_t severity) = 0;
};

// Validates the Papyrus script argument, dispatching to the engine helper or logging an error on null.
// src: PC_PDB_2019 0x141387400
void PapyrusDispatch_141387400(VM_141387400* vm, uint32_t stackId, void* self, void* arg) {
    if (arg) {
        FUN_140da6310(self, arg); return;
    } else {
        Packet_141387400 pkt(DAT_142d93d18);
        vm->ReportError(&pkt, stackId, 2);
    }
}
}   // namespace f4m_141387400

// @f4 0x141387600
namespace f4m_141387600 {
class BGSKeyword;
class MagicItem;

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

// src: PC_PDB_2019 (MagicTarget)
class MagicTarget
{
public:
    bool HasEffectWithKeyword(const BGSKeyword* apKeyword, MagicItem** appItem);
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    char pad000[0x110];
    MagicTarget kMagicTarget;
};

extern const char DAT_142d93d70[];

// GameScript::`anonymous namespace'::mem_Actor_HasMagicEffectWithKeyword
// src: PC_PDB_2019 0x141387600
bool FUN_141387600(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, BGSKeyword* arg1)
{
    bool bResult = false;
    if (arg1)
    {
        bResult = apSelf->kMagicTarget.HasEffectWithKeyword(arg1, 0);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d93d70), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
}   // namespace f4m_141387600

// @f4 0x1413876a0
namespace f4m_1413876a0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual const char* GetFullName() const;
};

// src: PC_PDB_2019 (SpellItem)
class SpellItem
{
public:
    const TESFullName& GetFullNameComponent() const { return *(const TESFullName*)((const char*)this + 0x68); }
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    bool AddSpell(SpellItem* apSpell);
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    bool IsHUDMessageSuppressed() const { return (*((const unsigned char*)this + 0xcf2) & 4) != 0; }
};

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
} // namespace SendHUDMessage

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern const char* DAT_14372e7b0;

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



namespace GameScript
{
// src: PC_PDB_2019 0x1413876a0
bool mem_Actor_AddSpell(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, SpellItem* arg1, bool arg2)
{
    bool bResult = false;
    if (arg1)
    {
        bResult = apSelf->AddSpell(arg1);
        if (bResult && apSelf == DAT_1459d6fd0 && arg2 && !DAT_145aa4388->IsHUDMessageSuppressed())
        {
            char buffer[1024];
            FormatTextBuffer(buffer, sizeof(buffer), "%s %s", arg1->GetFullNameComponent().GetFullName(), DAT_14372e7b0);
            SendHUDMessage::ShowHUDMessage(buffer, 0, true, true);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot add a None spell to the actor"), auiStackID, BSScript::Severity_Error);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1413876a0

// @f4 0x1413877c0
namespace f4m_1413877c0 {
// src: RTTI
class SpellItem;

// src: PC_PDB_2019 TESForm
class TESForm
{
public:
    void* vtbl;
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019 0x140e146b0
class Actor
{
public:
    bool HasSpell(SpellItem* apSpell);
};

// src: PC_PDB_2019 BSFixedString
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pData;
};

namespace BSScript
{
    // src: PC_PDB_2019 BSScript::ErrorLogger
    class ErrorLogger
    {
    public:
        enum Severity
        {
            SEVERITY_INFO = 0,
            SEVERITY_WARNING = 1,
            SEVERITY_ERROR = 2,
            SEVERITY_FATAL = 3
        };
    };

    // src: PC_PDB_2019 BSScript::ICachedErrorMessage
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        // src: symbol map
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            T Message;
            BSFixedString CachedText;
        };
    }

    // src: PC_PDB_2019 BSScript::IVirtualMachine
    class IVirtualMachine
    {
    public:
        virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
        virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
        virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
        virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
        virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
        virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
        virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B();
        virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F();
        virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
        virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
        virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B();
        virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F();
        virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33();
        virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
        virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, unsigned int auiStackID,
                               ErrorLogger::Severity aeSeverity);
    };
}

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    namespace
    {
        // src: PC_PDB_2019 0x1413877c0
        bool mem_Actor_HasSpell(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1)
        {
            bool bResult = false;
            if (arg1) {
                if (arg1->cFormType != 0x19) {
                    LogFormError(arg1, "Invalid parameter passed to HasSpell", apVM, auiStackID,
                                 BSScript::ErrorLogger::SEVERITY_ERROR);
                } else {
                    bResult = apSelf->HasSpell(reinterpret_cast<SpellItem*>(arg1));
                }
            } else {
                BSScript::Internal::CachedErrorMessageImpl<const char*> message("No Spell passed to HasSpell");
                apVM->PostError(message, auiStackID, BSScript::ErrorLogger::SEVERITY_ERROR);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1413877c0
