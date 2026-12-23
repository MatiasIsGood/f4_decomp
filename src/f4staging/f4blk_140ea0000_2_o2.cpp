// src/f4staging/f4blk_140ea0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140ea2000
namespace f4m_140ea2000 {
extern "C" __declspec(thread) uint32_t DAT_146a8c8d4;
extern "C" void FUN_140d79120(void* self, char c);

void FUN_140ea2000(void* self, char c)
{
    ++DAT_146a8c8d4;
    FUN_140d79120(self, c);
    --DAT_146a8c8d4;
}
}   // namespace f4m_140ea2000

// @f4 0x140ea2040
namespace f4m_140ea2040 {
class Actor;
class TESBoundObject;

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3ff) == 0) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xe0 - 0x30];
    TESBoundObject* pObjectReference;
};
extern unsigned int DAT_1438cce04;
template<class T> class NiPointer;
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : iBits(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& rhs) throw() : m_pObject(rhs.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) throw()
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
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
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


class Actor;
class AIProcess;
class PackageTarget;
typedef BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > RefHandle;
struct PACKAGE_DATA {
    unsigned iPackFlags;
    unsigned char cPackType;
};
class TESPackage : public TESForm {
public:
    PACKAGE_DATA PackData;
    char packageState[0x40-0x28];
    PackageTarget* pPackTarg;
};
struct ActorPackage {
    char state[0x18];
    RefHandle hTarget;
};
class AIProcess {
public:
    char processLevels[0x18];
    ActorPackage CurrentPackage;
    bool GetEndAlarm() const throw();
    bool CheckforNewPackage(Actor*, bool) throw();
};
extern bool FUN_140e3b270(const AIProcess* self) throw();
extern TESPackage* FUN_140e2a710(AIProcess* self) throw();
extern TESPackage* FUN_140e72bb0(AIProcess* self) throw();
extern TESBoundObject* FUN_140729530(const PackageTarget* self) throw();
struct ReferenceMethods {
    void* preceding[192];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x130-0xe8];
    unsigned movementState;
    char actorValues[0x2d0-0x134];
    unsigned m_uFlags;
    char processState[0x300-0x2d4];
    AIProcess* pCurrentProcess;
    bool IsDead(bool abNotEssential) const {
        return (*reinterpret_cast<ReferenceMethods* const*>(this))->IsDead(this,abNotEssential);
    }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    bool TestActorFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
    bool IsFollowing(Actor*) throw();
    bool IsEscortingPlayer() throw();
    void EndInterruptPackage(bool) throw();
    TESPackage* GetPackageSetAsPcurrent() throw();
};
class PlayerCharacter : public Actor {
public:
    bool IsActorFollowingEscortingPlayer(Actor* apActor);
};
extern PlayerCharacter* DAT_145aa4388;
extern RefHandle DAT_145aa4390;
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
public:
    unsigned previous;
    explicit MemoryContext(unsigned context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
// src: PC_PDB_2019 0x140ea2040
bool PlayerCharacter::IsActorFollowingEscortingPlayer(Actor* apActor)
{
    bool follows = false;
    if (!apActor->IsDead(false) && !apActor->IsDisabled() && !apActor->TestActorFlag(31) &&
        (apActor->movementState & 0x1e0000) != 0xc0000) {
        if (pCurrentProcess->GetEndAlarm() && !FUN_140e3b270(apActor->pCurrentProcess))
            apActor->EndInterruptPackage(false);
        TESPackage* running = FUN_140e2a710(apActor->pCurrentProcess);
        TESPackage* runOnce = FUN_140e72bb0(apActor->pCurrentProcess);
        if ((!runOnce || runOnce->PackData.cPackType != 32) && (!running || running->PackData.cPackType != 1))
            apActor->pCurrentProcess->CheckforNewPackage(apActor, true);
        TESPackage* current = apActor->GetPackageSetAsPcurrent();
        if (current) {
            MemoryContext scope(112);
            if (current->PackData.cPackType == 1 || current->PackData.cPackType == 7) {
                if (current->pPackTarg) {
                    NiPointer<TESObjectREFR> spref;
                    const RefHandle target = apActor->pCurrentProcess->CurrentPackage.hTarget;
                    RefManager::GetSmartPointer(target, spref);
                    if (!spref) {
                        TESBoundObject* object = FUN_140729530(current->pPackTarg);
                        if (object && object == DAT_145aa4388->pObjectReference) {
                            const RefHandle player = DAT_145aa4390;
                            RefManager::GetSmartPointer(player, spref);
                        }
                    }
                    if (spref == DAT_145aa4388) follows = !(current->PackData.iPackFlags & 0x10000);
                }
            } else {
                follows = apActor->IsFollowing(DAT_145aa4388) || apActor->IsEscortingPlayer();
            }
        }
    }
    return follows;
}
}   // namespace f4m_140ea2040

// @f4 0x140ea2270
namespace f4m_140ea2270 {
class Reference_140ea2270
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool Query600(int flag);
    char pad[0x10 - 8];
    uint32_t flags10;
    char pad14[0x130 - 0x14];
    uint32_t flags130;
    char pad134[0x2d0 - 0x134];
    uint32_t flags2d0;
    char pad2d4[0x300 - 0x2d4];
    void* process;

    bool IsFlag10() const { return (flags10 >> 11) & 1; }
    bool IsFlag2d0() const { return (flags2d0 >> 31) & 1; }
};

extern uint32_t DAT_145aa4390;

bool FUN_140d72820(Reference_140ea2270* ref);
uint32_t* FUN_140e2a270(void* process, uint32_t* out);

struct Checker_140ea2270
{
    bool FUN_140ea2270(Reference_140ea2270* ref);
};

bool Checker_140ea2270::FUN_140ea2270(Reference_140ea2270* ref)
{
    bool result = false;
    if (!FUN_140d72820(ref) && !ref->Query600(0)
        && !ref->IsFlag10()
        && !ref->IsFlag2d0()
        && (ref->flags130 & 0x1e0000) != 0xc0000) {
        uint32_t tmp;
        if (*FUN_140e2a270(ref->process, &tmp) == DAT_145aa4390) {
            if (!FUN_140d72820(ref))
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140ea2270

// @f4 0x140ea2320
namespace f4m_140ea2320 {
// FUN_140ea2320: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner_140ea2320 {
    uint64_t unk00;  // 00

    void FUN_140e398e0();
};

struct Object_140ea2320 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner_140ea2320* inner;  // 300

    void FUN_140ea2320();
};

void Object_140ea2320::FUN_140ea2320()
{
    inner->FUN_140e398e0();
}
}   // namespace f4m_140ea2320

// @f4 0x140ea2340
namespace f4m_140ea2340 {
// FUN_140ea2340: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner_140ea2340 {
    uint64_t unk00;  // 00

    void FUN_140e398c0();
};

struct Object_140ea2340 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner_140ea2340* inner;  // 300

    void FUN_140ea2340();
};

void Object_140ea2340::FUN_140ea2340()
{
    inner->FUN_140e398c0();
}
}   // namespace f4m_140ea2340
