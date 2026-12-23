// src/f4staging/f4blk_140d80000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140d87950
namespace f4m_140d87950 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Inner100 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct EntryD87950 {
    uint8_t unk00[0x1c];
    uint8_t b1c;
};

struct ObjD87950 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void vfn68(uint32_t flags);
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual void v190(); virtual void v191();
    virtual bool vfn600(uint32_t a);
    uint8_t unk08[0xf8];
    Inner100* inner100;
};

extern bool FUN_140080710(void* sub, uint8_t key);
extern void* FUN_140097100(Inner100* inner);
extern EntryD87950* FUN_1400971c0(Inner100* inner);

// src: PC_PDB_2019 0x140d87950
void fn_140d87950(ObjD87950* self, uint8_t val) {
    if (!self->vfn600(0)) {
        return;
    }
    Inner100* inner = self->inner100;
    bool b;
    {
        ScopedReadLock guard(&inner->lock20);
        b = FUN_140080710(inner->sub8, 0x5c);
    }
    EntryD87950* e;
    if (!b) {
        e = (EntryD87950*)FUN_140097100(self->inner100);
        self->vfn68(0x20000);
    } else {
        e = FUN_1400971c0(self->inner100);
    }
    e->b1c = val;
}
}   // namespace f4m_140d87950

// @f4 0x140d87ca0
namespace f4m_140d87ca0 {
class Actor;
class AIProcess;
class ExtraDataList;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : handle(rhs.handle) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

class TESObjectREFR;

enum PTYPE
{
    PTYPE_CANNIBAL = 0x26,
};

enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0,
};

class PackageLocation
{
public:
    PackageLocation();
    virtual ~PackageLocation();

    void SetLocType(PACK_LOC_TYPE type);
    void SetLocReference(TESObjectREFR* reference);

    char pad08[0x20 - 0x08];
};

unsigned char* InitializeFields0And8And10(unsigned char* object);

class PackageTarget
{
public:
    ~PackageTarget();

    void SetTargType(PACK_TARG_TYPE type);
    void SetTargReference(TESObjectREFR* reference);
    void SetTargValue(int value);

    void* target;  // 00
    void* value;   // 08
    uint64_t type;  // 10
};

class TESPackage
{
public:
    static TESPackage* CreatePackage(PTYPE type);

    bool IsInterruptPackage();
    void SetPackageLocation(const PackageLocation* location);
    void SetPackageTarget(PackageTarget* target);

    char pad00[0x20];
    uint32_t packFlags;  // 20
    char pad24[0x40 - 0x24];
    PackageTarget* packTarget;  // 40
    char pad48[0xC0 - 0x48];
    uint32_t procedureType;  // C0
};

TESPackage* FUN_140e2a710(AIProcess* process);
bool FUN_140e2b830(const AIProcess* process);

class AIProcess
{
public:
    void SetRunOncePackage(TESPackage* package, Actor* actor);
    void ClearActionHeadTrackTarget(Actor* actor, bool keep);
    void ComputeLastTimeProcessed();
    bool IsPackageDoneOnce() const;
    bool GetCurrentActionComplete() const;
    int GetCurrentProcedureIndex() const;
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const;

    char pad00[0x20];
    TESPackage* currentPackage;  // 20
};

class ExtraDataList
{
public:
    void SetPackageExtra(TESPackage* package, int procedureIndex, BSPointerHandle<TESObjectREFR> target, bool actionComplete, bool doneOnce2, bool doneOnce);
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }

    T* ptr;
};

class TESObjectREFR
{
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction00A();
    virtual void VirtualFunction00B();
    virtual void VirtualFunction00C();
    virtual void VirtualFunction00D();
    virtual void VirtualFunction00E();
    virtual void VirtualFunction00F();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction01A();
    virtual void VirtualFunction01B();
    virtual void VirtualFunction01C();
    virtual void VirtualFunction01D();
    virtual void VirtualFunction01E();
    virtual void VirtualFunction01F();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction02A();
    virtual void VirtualFunction02B();
    virtual void VirtualFunction02C();
    virtual void VirtualFunction02D();
    virtual void VirtualFunction02E();
    virtual void VirtualFunction02F();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction03A();
    virtual void VirtualFunction03B();
    virtual void VirtualFunction03C();
    virtual void VirtualFunction03D();
    virtual void VirtualFunction03E();
    virtual void VirtualFunction03F();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction04A();
    virtual void VirtualFunction04B();
    virtual void VirtualFunction04C();
    virtual void VirtualFunction04D();
    virtual void VirtualFunction04E();
    virtual void VirtualFunction04F();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction05A();
    virtual void VirtualFunction05B();
    virtual void VirtualFunction05C();
    virtual void VirtualFunction05D();
    virtual void VirtualFunction05E();
    virtual void VirtualFunction05F();
    virtual void VirtualFunction060();
    virtual void VirtualFunction061();
    virtual void VirtualFunction062();
    virtual void VirtualFunction063();
    virtual void VirtualFunction064();
    virtual void VirtualFunction065();
    virtual void VirtualFunction066();
    virtual void VirtualFunction067();
    virtual void VirtualFunction068();
    virtual void VirtualFunction069();
    virtual void VirtualFunction06A();
    virtual void VirtualFunction06B();
    virtual void VirtualFunction06C();
    virtual void VirtualFunction06D();
    virtual void VirtualFunction06E();
    virtual void VirtualFunction06F();
    virtual void VirtualFunction070();
    virtual void VirtualFunction071();
    virtual void VirtualFunction072();
    virtual void VirtualFunction073();
    virtual void VirtualFunction074();
    virtual void VirtualFunction075();
    virtual void VirtualFunction076();
    virtual void VirtualFunction077();
    virtual void VirtualFunction078();
    virtual void VirtualFunction079();
    virtual void VirtualFunction07A();
    virtual void VirtualFunction07B();
    virtual void VirtualFunction07C();
    virtual void VirtualFunction07D();
    virtual void VirtualFunction07E();
    virtual void VirtualFunction07F();
    virtual void VirtualFunction080();
    virtual void VirtualFunction081();
    virtual void VirtualFunction082();
    virtual void VirtualFunction083();
    virtual void VirtualFunction084();
    virtual void VirtualFunction085();
    virtual void VirtualFunction086();
    virtual void VirtualFunction087();
    virtual void VirtualFunction088();
    virtual void VirtualFunction089();
    virtual void VirtualFunction08A();
    virtual void VirtualFunction08B();
    virtual void VirtualFunction08C();
    virtual void VirtualFunction08D();
    virtual void VirtualFunction08E();
    virtual void VirtualFunction08F();
    virtual void VirtualFunction090();
    virtual void VirtualFunction091();
    virtual void VirtualFunction092();
    virtual void VirtualFunction093();
    virtual void VirtualFunction094();
    virtual void VirtualFunction095();
    virtual void VirtualFunction096();
    virtual void VirtualFunction097();
    virtual void VirtualFunction098();
    virtual void VirtualFunction099();
    virtual void VirtualFunction09A();
    virtual void VirtualFunction09B();
    virtual void VirtualFunction09C();
    virtual void VirtualFunction09D();
    virtual void VirtualFunction09E();
    virtual void VirtualFunction09F();
    virtual void VirtualFunction0A0();
    virtual void VirtualFunction0A1();
    virtual void VirtualFunction0A2();
    virtual void VirtualFunction0A3();
    virtual void VirtualFunction0A4();
    virtual void VirtualFunction0A5();
    virtual void VirtualFunction0A6();
    virtual void VirtualFunction0A7();
    virtual void VirtualFunction0A8();
    virtual void VirtualFunction0A9();
    virtual void VirtualFunction0AA();
    virtual void VirtualFunction0AB();
    virtual void VirtualFunction0AC();
    virtual void VirtualFunction0AD();
    virtual void VirtualFunction0AE();
    virtual void VirtualFunction0AF();
    virtual void VirtualFunction0B0();
    virtual void VirtualFunction0B1();
    virtual void VirtualFunction0B2();
    virtual void VirtualFunction0B3();
    virtual void VirtualFunction0B4();
    virtual void VirtualFunction0B5();
    virtual void VirtualFunction0B6();
    virtual void VirtualFunction0B7();
    virtual void VirtualFunction0B8();
    virtual void VirtualFunction0B9();
    virtual void VirtualFunction0BA();
    virtual void VirtualFunction0BB();
    virtual void VirtualFunction0BC();
    virtual void VirtualFunction0BD();
    virtual void VirtualFunction0BE();
    virtual void VirtualFunction0BF();
    virtual void VirtualFunction0C0();
    virtual void VirtualFunction0C1();
    virtual void VirtualFunction0C2();
    virtual void VirtualFunction0C3();
    virtual void VirtualFunction0C4();
    virtual void VirtualFunction0C5();
    virtual void VirtualFunction0C6();
    virtual void VirtualFunction0C7();
    virtual void VirtualFunction0C8();
    virtual void VirtualFunction0C9();
    virtual void VirtualFunction0CA();
    virtual void VirtualFunction0CB();
    virtual void VirtualFunction0CC();
    virtual void VirtualFunction0CD();
    virtual void VirtualFunction0CE();
    virtual void VirtualFunction0CF();
    virtual void VirtualFunction0D0();
    virtual void VirtualFunction0D1();
    virtual void VirtualFunction0D2();
    virtual void VirtualFunction0D3();
    virtual void VirtualFunction0D4();
    virtual void VirtualFunction0D5();
    virtual void VirtualFunction0D6();
    virtual void VirtualFunction0D7();
    virtual void VirtualFunction0D8();
    virtual void VirtualFunction0D9();
    virtual void VirtualFunction0DA();
    virtual void VirtualFunction0DB();
    virtual void VirtualFunction0DC();
    virtual void VirtualFunction0DD();
    virtual void VirtualFunction0DE();
    virtual void VirtualFunction0DF();
    virtual void VirtualFunction0E0();
    virtual void VirtualFunction0E1();
    virtual void VirtualFunction0E2();
    virtual void VirtualFunction0E3();
    virtual void VirtualFunction0E4();
    virtual void VirtualFunction0E5();
    virtual void VirtualFunction0E6();
    virtual void VirtualFunction0E7();
    virtual void VirtualFunction0E8();
    virtual void VirtualFunction0E9();
    virtual void VirtualFunction0EA();
    virtual void VirtualFunction0EB();
    virtual void VirtualFunction0EC();
    virtual void VirtualFunction0ED();
    virtual void VirtualFunction0EE();
    virtual void VirtualFunction0EF();
    virtual void VirtualFunction0F0();
    virtual void VirtualFunction0F1();
    virtual void VirtualFunction0F2();
    virtual void VirtualFunction0F3();
    virtual void VirtualFunction0F4();
    virtual void VirtualFunction0F5();
    virtual void EndInterruptPackage();  // 7B0
    virtual void VirtualFunction0F7();
    virtual void VirtualFunction0F8();
    virtual void VirtualFunction0F9();
    virtual void PutCreatedPackage(TESPackage* package, bool tempPackage, bool createdPackage, bool allowFromFurniture);  // 7D0
    virtual void VirtualFunction0FB();
    virtual void VirtualFunction0FC();
    virtual void VirtualFunction0FD();
    virtual bool IsInCannibalBlockedState();  // 7F0
    char pad008[0x100 - 0x008];
    BSTSmartPointer<ExtraDataList> extraList;  // 100
};

class Actor : public TESObjectREFR
{
public:
    virtual void InitiateCannibalPackage(Actor* target);

    void InitiateDoNothingPackage();

    TESPackage* GetCurrentPackage()
    {
        TESPackage* package = nullptr;
        if (currentProcess) {
            package = FUN_140e2a710(currentProcess);
        }
        return package;
    }

    char pad108[0x300 - 0x108];
    AIProcess* currentProcess;  // 300
};

// src: PC_PDB_2019 0x140d87ca0
void Actor::InitiateCannibalPackage(Actor* target)
{
    if (IsInCannibalBlockedState()) {
        return;
    }
    currentProcess->SetRunOncePackage(nullptr, this);
    currentProcess->ClearActionHeadTrackTarget(this, false);
    if (GetCurrentPackage() && GetCurrentPackage()->IsInterruptPackage()) {
        EndInterruptPackage();
    }
    TESPackage* package = TESPackage::CreatePackage(PTYPE_CANNIBAL);
    package->packFlags |= 6;
    PackageLocation location;
    location.SetLocType(PACK_LOC_NEAR_REFERENCE);
    location.SetLocReference(this);
    package->SetPackageLocation(&location);
    PackageTarget packageTarget;
    InitializeFields0And8And10(reinterpret_cast<unsigned char*>(&packageTarget));
    package->SetPackageTarget(&packageTarget);
    package->procedureType = 0x2D;
    package->packTarget->SetTargType(PACK_TARG_REFERENCE);
    package->packTarget->SetTargReference(target);
    package->packTarget->SetTargValue(0);
    currentProcess->ComputeLastTimeProcessed();
    TESPackage* currentPackage = currentProcess->currentPackage;
    if (currentPackage) {
        extraList->SetPackageExtra(currentPackage, currentProcess->GetCurrentProcedureIndex(), currentProcess->FUN_140e2a230(), currentProcess->GetCurrentActionComplete(),
                                   FUN_140e2b830(currentProcess), currentProcess->IsPackageDoneOnce());
    }
    PutCreatedPackage(package, false, true, false);
    target->InitiateDoNothingPackage();
}
}   // namespace f4m_140d87ca0

// @f4 0x140d87ef0
namespace f4m_140d87ef0 {
class NiAVObject;
struct ExtraDataList;

struct ScrapAllocator;
void FUN_141b13830(ScrapAllocator* allocator);

// The allocator an arena takes its pages from; set up by the engine's own code.
struct ScrapAllocator {
    ScrapAllocator() { FUN_141b13830(this); }

    void* heap;
};

struct NodeArena;
void FUN_140de4000(NodeArena* arena);

// A position in an arena: a page and a place in it.
struct ArenaPosition {
    ArenaPosition() : page(0), item(0) {}

    void* page;
    void* item;
};

// A list of scene nodes kept in pages.
struct NodeArena {
    NodeArena() : head(0), tail(&head), free(0), position(), last(0), size(0) {}
    ~NodeArena() { FUN_140de4000(this); }

    ScrapAllocator allocator;
    void* head;
    void** tail;
    void* free;
    ArenaPosition position;
    void* last;
    uint32_t size;
};

// Collects nodes into an arena while a scene graph is walked.
struct CollectNodesFunctor {
    NodeArena* nodes;
};

void FUN_1400a1cb0(ExtraDataList* list, NodeArena* nodes);
void FUN_140dddb00(NiAVObject* root, CollectNodesFunctor* functor);

// What an actor has while its 3D is loaded.
struct LoadedData {
    bool HasPickNodes() const { return (flags >> 12) & 1; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t flags;
};

// src: RTTI
class Actor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D();

    void FUN_140d87ef0();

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
    LoadedData* loadedData;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

// Rebuilds the list of pick nodes kept in the extra data from the actor's 3D.
void Actor::FUN_140d87ef0()
{
    if (loadedData) {
        if (loadedData->HasPickNodes()) {
            FUN_1400a1cb0(extraList, 0);
            loadedData->flags &= ~0x1000;
        }
        NiAVObject* root = Get3D();
        NodeArena nodes;
        CollectNodesFunctor functor = { &nodes };
        FUN_140dddb00(root, &functor);
        if (nodes.size != 0) {
            FUN_1400a1cb0(extraList, &nodes);
            loadedData->flags |= 0x1000;
        }
    }
}
}   // namespace f4m_140d87ef0
