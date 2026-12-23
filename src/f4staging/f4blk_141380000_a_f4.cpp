// src/f4staging/f4blk_141380000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x14138a100
namespace f4m_14138a100 {
class Actor : public TESObjectREFR {
public:
    unsigned int SetPathfindingGoalWithEvent(TESObjectREFR& arTarget, float afSpeed);
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() {}
    TypeInfo(RawType aType) {
        raw = 0;
        type = aType;
    }

    RawType GetRawType() const;

    union {
        uint64_t raw;
        RawType type;
    };
};

class Variable {
public:
    Variable(TypeInfo aType) : varType(aType), uValue(0) {}
    ~Variable() {
        Cleanup();
    }

    void SetBool(bool abValue) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            uValue = abValue ? 1 : 0;
        }
    }

private:
    void Cleanup();

    TypeInfo varType;
    uint64_t uValue;
};

class IVirtualMachine {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arReturnValue);
};

} // namespace BSScript

namespace GameScript {

class PathingCallbackMgr {
public:
    bool AddLatent(unsigned int auiReqID, BSScript::IVirtualMachine* apVM, unsigned int auiStackID);
};

void LogFormError(const TESForm* apForm, const char* apMessage,
                  BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                  BSScript::ErrorLogger::Severity aeSeverity);

} // namespace GameScript

extern GameScript::PathingCallbackMgr* DAT_145adcf30;

bool FUN_14138a100(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                   Actor* apSelf, TESObjectREFR* arg1, float arg2) {
    if (arg1) {
        unsigned int uiReqID = apSelf->SetPathfindingGoalWithEvent(*arg1, arg2);
        if (uiReqID != 0xFFFFFFFF && DAT_145adcf30->AddLatent(uiReqID, apVM, auiStackID)) {
            return true;
        }
        GameScript::LogFormError(apSelf, "Could not build path",
                                 apVM, auiStackID, BSScript::ErrorLogger::kError);
    } else {
        GameScript::LogFormError(apSelf, "Destination is none, cannot path to none",
                                 apVM, auiStackID, BSScript::ErrorLogger::kError);
    }

    BSScript::Variable ret(BSScript::TypeInfo::kBool);
    ret.SetBool(false);
    apVM->ReturnFromLatent(auiStackID, ret);
    return true;
}
}   // namespace f4m_14138a100

// @f4 0x14138a330
namespace f4m_14138a330 {
class BSExtraData;
class ExtraDataList;
class TESFaction;

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list);

// src: symbol (?GetUsesLeveledTemplate@TESActorBaseData@@QEBA_NI@Z)
class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(unsigned int depth) const;

    bool IsFlag5() const { return (flags >> 5) & 1; }

    void* vtable;
    uint32_t flags;
};

struct TESNPC_FUN_14138a330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESActorBaseData actorData;
};

struct FactionSource_FUN_14138a330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unkB8;
};

class Actor_FUN_14138a330
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D(uint32_t flags);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

// The block of a small array: a flag in the capacity says the items sit in the local buffer.
struct FactionSmallAllocator
{
    // The top bit of the capacity says the items sit in the local buffer.
    TESFaction** Items() { return ((capacity & 0x80000000) != 0) ? local : data; }
    bool IsLocal() const { return (int32_t)capacity < 0; }

    uint32_t capacity;
    union {
        TESFaction** data;
        TESFaction* local[128];
    };
};

void FUN_141b11be0(FactionSmallAllocator* allocator);

struct FactionSmallArray
{
    FactionSmallArray()
    {
        // Capacity 0, items in the local buffer.
        allocator.capacity &= 0x80000000;
        allocator.capacity |= 0x80000000;
        FUN_141b10d00(&base);
    }
    ~FactionSmallArray()
    {
        TESFaction** items = allocator.IsLocal() ? allocator.local : allocator.data;
        if (items) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    TESFaction** begin()
    {
        return base.size <= 0 ? 0 : allocator.Items();
    }
    TESFaction** end()
    {
        return base.size <= 0 ? 0 : allocator.Items() + base.size;
    }

    FactionSmallAllocator allocator;
    BSTArrayBase base;
};

TESNPC_FUN_14138a330* FUN_140da4320(Actor_FUN_14138a330* actor);
FactionSource_FUN_14138a330* FUN_140d702a0(Actor_FUN_14138a330* actor);
void FUN_140148010(FactionSmallArray* array, uint64_t* source);
void FUN_140149ad0(TESActorBaseData* data, TESFaction* faction, int8_t rank);
void FUN_140096c10(ExtraDataList* list);
void FUN_1400bd740(BSExtraData* extra, FactionSource_FUN_14138a330* source);
void FUN_140da3740(Actor_FUN_14138a330* actor);

void FUN_14138a330(void* unused1, void* unused2, Actor_FUN_14138a330* actor)
{
    actor->Unk0D(0x80000000);
    TESNPC_FUN_14138a330* npc = FUN_140da4320(actor);
    if (npc && npc->actorData.IsFlag5() && !npc->actorData.GetUsesLeveledTemplate(0xffffffff)) {
        FactionSource_FUN_14138a330* source = FUN_140d702a0(actor);
        FactionSmallArray factions;
        FUN_140148010(&factions, &source->unkB8);
        TESFaction** it = factions.begin();
        TESFaction** end = factions.end();
        for (; it != end; ++it)
            FUN_140149ad0(&npc->actorData, *it, -1);
    } else {
        BSExtraData* extra = GetFactionChangesExtraData(actor->extraList);
        if (!extra) {
            FUN_140096c10(actor->extraList);
            extra = GetFactionChangesExtraData(actor->extraList);
        }
        FUN_1400bd740(extra, FUN_140d702a0(actor));
    }
    return FUN_140da3740(actor);
}
}   // namespace f4m_14138a330

// @f4 0x14138a4e0
namespace f4m_14138a4e0 {
// Built on the 2026-11-30 best attempt (another contributor; its code bytes were already identical) with the hand-written
// noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub DAT_142bd23c0), the error literal as DAT_142d946a0
// and the shared MemoryManager.h in place of a private copy.


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};


class TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    bool GetEditorDead() const;
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace BSScript
{
    namespace ErrorLogger
    {
        // Only the value this function uses is named; the name is a guess.
        enum Severity
        {
            kError = 2
        };
    }

    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;   // the whole word; the complex types keep a pointer here
        };
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;   // the value union; only the integer view is used here

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM,
                      unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    // A script call run later on the main thread. Field names are guesses.
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();

        unsigned int uiStackID;
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arFunctor);
};

extern GameVM* DAT_1458d3308;   // the GameVM singleton

extern const char DAT_142d946a0[];
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        // Brings an actor back to life on the main thread. Field names are guesses.
        class ResurrectFunctor : public DelayFunctor
        {
        public:
            ResurrectFunctor(const BSPointerHandle<Actor>& ahActor, BSScript::IVirtualMachine* apVM,
                             unsigned int auiStackID)
                : DelayFunctor(auiStackID), hActor(ahActor), spVM(apVM)
            {
            }

            static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

            BSPointerHandle<Actor> hActor;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };

        // src: PC_PDB_2019 0x14138a4e0
        bool latentMem_Actor_Resurrect(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf)
        {
            bool bResult = true;
            if (apSelf->GetEditorDead())
            {
                LogFormError(apSelf,
                             DAT_142d946a0, apVM, auiStackID,
                             BSScript::ErrorLogger::kError);
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            else
            {
                BSTSmartPointer<DelayFunctor> spFunctor(new ResurrectFunctor(apSelf->GetActorHandle(), apVM, auiStackID));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_14138a4e0

// @f4 0x14138a6e0
namespace f4m_14138a6e0 {
extern "C" {
extern void* DAT_142d8dce0[];
extern const char DAT_142d946d8[];
void __fastcall FUN_14270a120(void* p);
void __fastcall FUN_141b41ca0(void* dst);
void __fastcall FUN_141b41e60(void* s);
void __fastcall FUN_14270a140(void* p);
void __fastcall FUN_140d84a60(void* arg, void* self, void* sub, uint32_t neg1);
}

struct Str_14138a6e0 {
    void* ptr;
    __forceinline void Init() { FUN_141b41ca0(this); }
    __forceinline ~Str_14138a6e0() { FUN_141b41e60(this); }
};

struct BaseMsg_14138a6e0 {
    const void* vtbl;
    __forceinline BaseMsg_14138a6e0() { FUN_14270a120(this); }
    __forceinline ~BaseMsg_14138a6e0() { FUN_14270a140(this); }
};

struct Packet_14138a6e0 {
    BaseMsg_14138a6e0 base;
    const char* msg;
    Str_14138a6e0 name;
    __forceinline Packet_14138a6e0(const char* s) {
        base.vtbl = DAT_142d8dce0;
        msg = s;
        name.Init();
    }
};

struct VM_14138a6e0 {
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
    virtual void ReportError(Packet_14138a6e0* pkt, uint32_t stackId, uint32_t severity) = 0;
};

// Validates the Papyrus script argument, dispatching to the engine helper or logging an error on null.
// src: PC_PDB_2019 0x14138a6e0
void PapyrusDispatch_14138a6e0(VM_14138a6e0* vm, uint32_t stackId, void* self, void* arg) {
    if (arg) {
        FUN_140d84a60(arg, self, *reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0xe0), 0xffffffffu); return;
    } else {
        Packet_14138a6e0 pkt(DAT_142d946d8);
        vm->ReportError(&pkt, stackId, 2);
    }
}
}   // namespace f4m_14138a6e0

// @f4 0x14138aa40
namespace f4m_14138aa40 {
// Papyrus: swaps the texture set used by an actor's eye geometry.

class BSFixedString
{
public:
    BSFixedString();                       // src: PC_PDB_2019 0x141b41ca0
    BSFixedString(const char* a_string);   // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                      // src: PC_PDB_2019 0x141b41e60

    const char* data;
};

class BSGeometry;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual BSGeometry* IsGeometry();   // src: reasoned name
};

class BSUtilities
{
public:
    // src: PC_PDB_2019 0x141c93980
    static NiAVObject* GetObjectByName(NiAVObject* a_root, const BSFixedString& a_name, bool a_arg3, bool a_arg4);
};

class TESForm
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetFormEditorID() const;   // src: reasoned name
};

class BGSHeadPart : public TESForm
{
public:
    enum HeadPartType
    {
        kMisc,   // src: modding community
        kFace,   // src: modding community
        kEyes    // src: modding community
    };
};

class BGSTextureSet;

class TESNPC
{
public:
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType a_type);   // src: PC_PDB_2019 0x1405b5730
};

class Actor : public TESForm
{
public:
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual NiAVObject* Get3D() const;   // src: reasoned name

    TESNPC* GetNPC() const;   // src: PC_PDB_2019 0x140da4320
};

class TaskQueueInterface
{
public:
    void QueueSwapTextures(BSGeometry* a_geometry, BGSTextureSet* a_textureSet);   // src: PC_PDB_2019 0x140d5df60
};

extern TaskQueueInterface* DAT_145ac64f0;
extern const char DAT_142d94790[];
extern const char DAT_142d947f0[];
extern const char DAT_142d94838[];

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };

    // src: RTTI
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();            // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();   // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& a_message) const = 0;   // src: reasoned name
    };

    namespace Internal
    {
        // src: RTTI
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T a_source) : source(a_source) {}

            virtual void GetErrorMsg(BSFixedString& a_message) const;

            T source;
            BSFixedString cachedMessage;
        };
    }

    class IVirtualMachine
    {
    public:
        virtual void Unk00() = 0;
        virtual void Unk01() = 0;
        virtual void Unk02() = 0;
        virtual void Unk03() = 0;
        virtual void Unk04() = 0;
        virtual void Unk05() = 0;
        virtual void Unk06() = 0;
        virtual void Unk07() = 0;
        virtual void Unk08() = 0;
        virtual void Unk09() = 0;
        virtual void Unk0A() = 0;
        virtual void Unk0B() = 0;
        virtual void Unk0C() = 0;
        virtual void Unk0D() = 0;
        virtual void Unk0E() = 0;
        virtual void Unk0F() = 0;
        virtual void Unk10() = 0;
        virtual void Unk11() = 0;
        virtual void Unk12() = 0;
        virtual void Unk13() = 0;
        virtual void Unk14() = 0;
        virtual void Unk15() = 0;
        virtual void Unk16() = 0;
        virtual void Unk17() = 0;
        virtual void Unk18() = 0;
        virtual void Unk19() = 0;
        virtual void Unk1A() = 0;
        virtual void Unk1B() = 0;
        virtual void Unk1C() = 0;
        virtual void Unk1D() = 0;
        virtual void Unk1E() = 0;
        virtual void Unk1F() = 0;
        virtual void Unk20() = 0;
        virtual void Unk21() = 0;
        virtual void Unk22() = 0;
        virtual void Unk23() = 0;
        virtual void Unk24() = 0;
        virtual void Unk25() = 0;
        virtual void Unk26() = 0;
        virtual void Unk27() = 0;
        virtual void Unk28() = 0;
        virtual void Unk29() = 0;
        virtual void Unk2A() = 0;
        virtual void Unk2B() = 0;
        virtual void Unk2C() = 0;
        virtual void Unk2D() = 0;
        virtual void Unk2E() = 0;
        virtual void Unk2F() = 0;
        virtual void Unk30() = 0;
        virtual void Unk31() = 0;
        virtual void Unk32() = 0;
        virtual void Unk33() = 0;
        virtual void Unk34() = 0;
        virtual void Unk35() = 0;
        virtual void Unk36() = 0;
        virtual void Unk37() = 0;
        virtual void Unk38() = 0;
        virtual void Unk39() = 0;
        virtual void Unk3A() = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, uint32_t a_stackID, ErrorLogger::Severity a_severity) const = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, ErrorLogger::Severity a_severity) const = 0;
    };
}

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* a_form, const char* a_error, BSScript::IVirtualMachine* a_vm, uint32_t a_stackID, BSScript::ErrorLogger::Severity a_severity);
}

void FUN_14138aa40(BSScript::IVirtualMachine* a_vm, uint32_t a_stackID, Actor* a_actor, BGSTextureSet* a_textureSet)
{
    if (a_textureSet) {
        if (a_actor->Get3D()) {
            BGSHeadPart* eyes = a_actor->GetNPC()->GetHeadPart(BGSHeadPart::kEyes);
            if (eyes) {
                NiAVObject* eyesObject = BSUtilities::GetObjectByName(a_actor->Get3D(), BSFixedString(eyes->GetFormEditorID()), true, true);
                BSGeometry* eyesGeometry = eyesObject ? eyesObject->IsGeometry() : 0;
                if (eyesGeometry) {
                    DAT_145ac64f0->QueueSwapTextures(eyesGeometry, a_textureSet);
                } else {
                    GameScript::LogFormError(a_actor, DAT_142d94790, a_vm, a_stackID, BSScript::ErrorLogger::kError);
                }
            } else {
                GameScript::LogFormError(a_actor, DAT_142d947f0, a_vm, a_stackID, BSScript::ErrorLogger::kError);
            }
        } else {
            GameScript::LogFormError(a_actor, DAT_142d94838, a_vm, a_stackID, BSScript::ErrorLogger::kError);
        }
    } else {
        a_vm->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("nullptr TextureSet passed to SetEyeTexture"), a_stackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace f4m_14138aa40
