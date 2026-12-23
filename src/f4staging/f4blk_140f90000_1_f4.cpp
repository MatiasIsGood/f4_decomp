// src/f4staging/f4blk_140f90000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140f91420
namespace f4m_140f91420 {
// Collects two entry lists from the owner's data, hands the second to the target and, when
// the first is not empty, runs a visitor that fills a third list; the owner's data then gets
// either that list or a reset.

struct PoolAllocator_FUN_141b13830 {
    PoolAllocator_FUN_141b13830() throw();
    void* unk00;
};
void FUN_141b13890(PoolAllocator_FUN_141b13830* allocator) throw();

struct EntryBlock_FUN_140f90e10;

struct EntryListBase_FUN_140f90e10 {
    PoolAllocator_FUN_141b13830 allocator;
    EntryBlock_FUN_140f90e10* head;
    EntryBlock_FUN_140f90e10** tail;
    EntryBlock_FUN_140f90e10* current;
    EntryBlock_FUN_140f90e10* freeBlocks;
    void* nextSlot;
    EntryBlock_FUN_140f90e10* first;
    uint32_t count;

    EntryListBase_FUN_140f90e10() : head(0), tail(&head), current(0), freeBlocks(0), nextSlot(0), first(0), count(0) {}
};

void FUN_1400b1ec0(EntryListBase_FUN_140f90e10* list, bool freeBlocks) throw();
void FUN_140f970b0(EntryListBase_FUN_140f90e10* list) throw();

struct EntryList_FUN_140f90e10 : EntryListBase_FUN_140f90e10 {
    ~EntryList_FUN_140f90e10()
    {
        FUN_1400b1ec0(this, true);
        FUN_141b13890(&allocator);
    }
};

struct EntryList3_FUN_140f95b30 : EntryListBase_FUN_140f90e10 {
    ~EntryList3_FUN_140f95b30() { FUN_140f970b0(this); }
};

struct VisitState_FUN_140f95b30 {
    EntryListBase_FUN_140f90e10* first;
    void* target;
    EntryListBase_FUN_140f90e10* third;
    uint32_t unk18;
    uint8_t unk1C;
    uint8_t found;
};

struct Visitor_FUN_140f95b30 {
    VisitState_FUN_140f95b30* state;
};

class Entity_FUN_140f95b30;
void FUN_140f95b30(Entity_FUN_140f95b30* arg, Visitor_FUN_140f95b30* visitor) throw();
bool FUN_14009b3f0(void* data, EntryListBase_FUN_140f90e10* first, EntryListBase_FUN_140f90e10* second) throw();
void FUN_140e71fe0(void* target, void* owner, Entity_FUN_140f95b30* arg, EntryListBase_FUN_140f90e10* second) throw();
void FUN_14009b470(void* data, EntryListBase_FUN_140f90e10* third) throw();
void FUN_14009b4f0(void* data) throw();

class Owner_FUN_140f91420 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void* V145() throw();
    void Update(Entity_FUN_140f95b30* arg);

    uint8_t unk008[0xF8];
    void* data;
    uint8_t unk108[0x1F8];
    void* target;
};

void Owner_FUN_140f91420::Update(Entity_FUN_140f95b30* arg)
{
    EntryList_FUN_140f90e10 first;
    EntryList_FUN_140f90e10 second;
    if (target) {
        if (FUN_14009b3f0(data, &first, &second)) {
            FUN_140e71fe0(target, this, arg, &second);
            EntryList3_FUN_140f95b30 third;
            bool found = false;
            if (V145() && first.count) {
                VisitState_FUN_140f95b30 state;
                state.first = &first;
                state.unk18 = 0;
                state.target = target;
                state.unk1C = 0;
                state.found = 0;
                state.third = &third;
                Visitor_FUN_140f95b30 visitor;
                visitor.state = &state;
                FUN_140f95b30(arg, &visitor);
                if (state.found)
                    found = true;
            }
            if (found)
                FUN_14009b470(data, &third);
            else
                FUN_14009b4f0(data);
        }
    }
}
}   // namespace f4m_140f91420

// @f4 0x140f917c0
namespace f4m_140f917c0 {
// BGSAnimationSystemUtils::RequestAnimationSubGraph: asks the actor's animation graph manager to visit its graphs
// and collects subgraph requests for the actor's current process.

class MiddleHighProcess;
struct ChunkIter;

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t unk04;
    union {
        void* heap;
        char buffer[N];
    };
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_141b13830(void* allocBase);

struct SubgraphHandle { uint64_t id; };
struct IKeywordFormBase;
struct SubgraphIdentifier { uint64_t id; };

template <class T>
struct BSTSmallArrayLocal {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    BSTSmallArrayLocal() {
        alloc.capacity = 0;
        alloc.isLocal = 1;
        FUN_141b10d00(&base);
    }
    ~BSTSmallArrayLocal() {
        if (alloc.isLocal || alloc.heap) {
            FUN_141b11be0(&alloc);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

template <class T> struct BSScrapArray { void* a; void* b; uint32_t c; };
typedef BSTSmallArrayLocal<SubgraphHandle> SubgraphHandleArray;

struct BSAnimationGraphManager {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct SpGraphManager {
    BSAnimationGraphManager* p;
    SpGraphManager() : p(0) {}
    ~SpGraphManager() {
        BSAnimationGraphManager* obj = p;
        if (obj && _InterlockedDecrement((long*)&obj->refCount) == 0)
            obj->DeleteThis(1);
    }
};

struct GraphHolder {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetAnimationGraphManager(SpGraphManager& out);
};

struct AIProcess;

struct ChunkIter {
    uint8_t allocBase[8];
    void* head;
    void** tail;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    ChunkIter() {
        FUN_141b13830(this);
        head = 0;
        tail = &head;
        unk18 = 0;
        unk20 = 0;
        unk28 = 0;
        unk30 = 0;
        unk38 = 0;
    }
};
void FUN_140f950b0(ChunkIter* iter, void* process);
void FUN_140f96e60(ChunkIter* iter);

struct ChunkQueue_140f96e60 : ChunkIter {
    ~ChunkQueue_140f96e60() { FUN_140f96e60(this); }
};

class Actor {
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
    virtual void Unk3A();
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
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual AIProcess* GetMiddleHighProcess();
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    GraphHolder graphHolder;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    AIProcess* pCurrentProcess;
};

struct VisitFunctor {
    ChunkIter* queue;
    AIProcess* process;
    uint32_t role;
    Actor* actor;
    const BSScrapArray<const IKeywordFormBase*>* targets;
    uint32_t priority;
    SubgraphHandleArray* handles;
    SubgraphHandleArray* ids;
    bool first;
    bool result;
};

struct VisitRef { VisitFunctor* f; };

void FUN_140f95d70(BSAnimationGraphManager* mgr, VisitRef* visitor);

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f917c0
bool RequestAnimationSubGraph(const Actor& arActorC, const uint32_t& areRole, const BSScrapArray<const IKeywordFormBase*>& arTargetA, const uint32_t& arePriorityC, SubgraphHandleArray& arSubGraphHandleA)
{
    SpGraphManager spgraphManager;
    SubgraphHandleArray subGraphIDA;
    Actor* actor = (Actor*)&arActorC;
    if (actor->graphHolder.GetAnimationGraphManager(spgraphManager)) {
        BSAnimationGraphManager* mgr = spgraphManager.p;
        AIProcess* process = actor->GetMiddleHighProcess();
        if (process) {
            bool r;
            {
                ChunkQueue_140f96e60 queue;
                VisitFunctor f;
                f.queue = &queue;
                f.process = process;
                f.role = areRole;
                f.actor = actor;
                f.targets = &arTargetA;
                f.priority = arePriorityC;
                f.handles = &arSubGraphHandleA;
                f.ids = &subGraphIDA;
                f.first = true;
                f.result = false;
                VisitRef ref;
                ref.f = &f;
                FUN_140f95d70(mgr, &ref);
                r = f.result;
                if (r && actor->pCurrentProcess)
                    FUN_140f950b0(&queue, actor->pCurrentProcess);
            }
            if (r)
                return true;
        }
    }
    return false;
}
}
}   // namespace f4m_140f917c0

// @f4 0x140f91980
namespace f4m_140f91980 {
class AIProcess;
class IKeywordFormBase;
class BSAnimationGraphManager;
struct SubgraphHandle { unsigned __int64 value; };
struct SubgraphIdentifier { unsigned __int64 value; };
enum IO_TASK_PRIORITY {};
namespace BGSAnimationSubGraphDataSingleton { enum Role {}; }

extern const void *DAT_142c49db8[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[16];
  };
};

struct ScrapFunctor { const void *const *vtable; void *allocator; };

extern void FUN_141b10d00(BSTArrayBase *self) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern bool FUN_141b10d50(BSTArrayBase *self, ScrapFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern unsigned int FUN_141b10d80(BSTArrayBase *self, ScrapFunctor &arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize) throw();
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator *self) throw();

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator a;
  BSTArrayBase b;
  BSScrapArray() throw() {
    a.heap = 0;
    a.data = 0;
    a.capacity = 0;
    FUN_141b10d00(&b);
    ScrapFunctor f;
    f.vtable = DAT_142c49db8;
    f.allocator = &a;
    FUN_141b10d50(&b, f, 1, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (a.data) {
      FUN_141b114b0(&a);
      b.size = 0;
    }
    FUN_141b10fc0(&b);
  }
  void push_back(const T &v) throw() {
    ScrapFunctor f;
    f.vtable = DAT_142c49db8;
    f.allocator = &a;
    T *p = &static_cast<T *>(a.data)[FUN_141b10d80(&b, f, a.capacity, sizeof(T))];
    if (p)
      *p = v;
  }
};

template <class T, unsigned N> struct BSTSmallArray {
  BSTSmallArrayHeapAllocatorCore a;
  BSTArrayBase b;
  BSTSmallArray() throw() {
    a.capacity = 0;
    a.local = 1;
    FUN_141b10d00(&b);
  }
  ~BSTSmallArray() throw() {
    if (a.local ? static_cast<void *>(a.buffer) : a.heap) {
      FUN_141b11be0(&a);
      b.size = 0;
    }
    FUN_141b10fc0(&b);
  }
};

template <class A, class B> struct BSTTuple { A first; B second; };

class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
class ChunkQueue_140f96e60 : private BSTObjectArenaScrapAllocBase {
public:
  typedef BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> Value;
  struct Page { Value entries[32]; Page *next; };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  ChunkQueue_140f96e60() throw()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
  ~ChunkQueue_140f96e60() throw();
};

class Actor;
struct ActorVtbl {
  void *pad[145];
  void *(*GetSubGraphOwner)(const Actor *);
};
class Actor {
public:
  ActorVtbl *vtbl;
  char pad[0x2f8];
  AIProcess *currentProcess;
};

struct SubBehaviorLoadingFunctor {
  ChunkQueue_140f96e60 *pIdleManagerRoots;
  void *pOwner;
  BGSAnimationSubGraphDataSingleton::Role eRole;
  const Actor *pActor;
  BSScrapArray<const IKeywordFormBase *> *pTargetA;
  IO_TASK_PRIORITY ePriority;
  BSTSmallArray<SubgraphHandle, 2> *pSubGraphHandleA;
  BSTSmallArray<SubgraphIdentifier, 2> *pSubGraphIDA;
  bool bFirst;
  bool bSuccess;
};
template <class F> struct VisithkbGraphFunctor { F *pFunctor; };

extern void FUN_140f95d70(const BSAnimationGraphManager *self, const VisithkbGraphFunctor<SubBehaviorLoadingFunctor> &arFunctorC) throw();
extern void FUN_140f950b0(ChunkQueue_140f96e60 &arIdleManagerRoots, AIProcess &arMiddleHighProcess) throw();

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f91980
bool RequestAnimationSubGraph(const Actor &arActorC, const BSAnimationGraphManager &arAnimationGraphManager,
                              const BGSAnimationSubGraphDataSingleton::Role &areRole, const IKeywordFormBase &arTarget,
                              const IO_TASK_PRIORITY &arePriorityC, BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleA) {
  BSScrapArray<const IKeywordFormBase *> targetA;
  targetA.push_back(&arTarget);
  BSTSmallArray<SubgraphIdentifier, 2> subGraphIDA;
  bool bResult = false;
  void *pOwner = arActorC.vtbl->GetSubGraphOwner(&arActorC);
  if (pOwner) {
    ChunkQueue_140f96e60 idleManagerRoots;
    SubBehaviorLoadingFunctor functor;
    functor.pIdleManagerRoots = &idleManagerRoots;
    functor.pOwner = pOwner;
    functor.eRole = areRole;
    functor.pActor = &arActorC;
    functor.pTargetA = &targetA;
    functor.ePriority = arePriorityC;
    functor.pSubGraphHandleA = &arSubGraphHandleA;
    functor.pSubGraphIDA = &subGraphIDA;
    functor.bFirst = true;
    functor.bSuccess = false;
    VisithkbGraphFunctor<SubBehaviorLoadingFunctor> visitor;
    visitor.pFunctor = &functor;
    FUN_140f95d70(&arAnimationGraphManager, visitor);
    bResult = functor.bSuccess;
    if (bResult && arActorC.currentProcess)
      FUN_140f950b0(idleManagerRoots, *arActorC.currentProcess);
  }
  return bResult;
}
} // namespace BGSAnimationSystemUtils
}   // namespace f4m_140f91980

// @f4 0x140f91d20
namespace f4m_140f91d20 {
class TESRace;
class IKeywordFormBase;
struct SubgraphIdentifier;
template <class T> class BSScrapArray;
template <class T, unsigned int Count> class BSTSmallArray;

class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* entry;
};

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

private:
    class ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena : public Allocator {
public:
    BSTObjectArena() : firstBlock(0), tailLink(&firstBlock), lastBlock(0), freeBlocks(0), write(0), read(0), size(0) {}
    ~BSTObjectArena();

private:
    struct Block;
    Block* firstBlock;
    Block** tailLink;
    Block* lastBlock;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned int size;
};

class BSAnimationGraphManager {
public:
    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            vtable->destroy(this, 1);
    }

private:
    struct VTable {
        void (*destroy)(BSAnimationGraphManager*, unsigned int);
    };
    const VTable* vtable;
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (T* pointer = pPtr)
            pointer->DecRefCount();
    }

    T* pPtr;
};

class IAnimationGraphManagerHolder {
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& manager) const {
        return vtable->getAnimationGraphManager(this, manager);
    }

private:
    struct VTable {
        void* precedingMethods[4];
        bool (*getAnimationGraphManager)(const IAnimationGraphManagerHolder*, BSTSmartPointer<BSAnimationGraphManager>&);
    };
    const VTable* vtable;
};

class Actor {
public:
    const TESRace* GetRace() const { return vtable->getRace(this); }
    const IAnimationGraphManagerHolder& GetGraphHolder() const { return graphHolder; }

private:
    struct VTable {
        void* precedingMethods[145];
        const TESRace* (*getRace)(const Actor*);
    };
    const VTable* vtable;
    unsigned char beforeGraphHolder[0x40];
    IAnimationGraphManagerHolder graphHolder;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> ProjectNames;
typedef BSTSmallArray<SubgraphIdentifier, 2> SubgraphIdentifiers;

struct GatherSubgraphRequest {
    const TESRace* const& race;
    const BGSAnimationSubGraphDataSingleton::Role& role;
    const Actor& actor;
    const BSScrapArray<const IKeywordFormBase*>& keywords;
    bool& matched;
    BSFixedString& projectName;
    ProjectNames& animationFiles;
    SubgraphIdentifiers& identifiers;
};

struct GatherSubgraphVisitor {
    const GatherSubgraphRequest& request;
};

extern "C" void FUN_140f960d0(const BSAnimationGraphManager* manager, const GatherSubgraphVisitor& visitor);

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f91d20
void GatherAnimationSubGraph(const Actor& actor, const BGSAnimationSubGraphDataSingleton::Role& role,
                             const BSScrapArray<const IKeywordFormBase*>& keywords, SubgraphIdentifiers& identifiers) {
    const TESRace* race = actor.GetRace();
    BSTSmartPointer<BSAnimationGraphManager> manager;
    if (race && actor.GetGraphHolder().GetAnimationGraphManager(manager)) {
        BSFixedString projectName;
        ProjectNames animationFiles;
        bool matched = false;
        const GatherSubgraphRequest request = {race, role, actor, keywords, matched, projectName, animationFiles, identifiers};
        const GatherSubgraphVisitor visitor = {request};
        FUN_140f960d0(manager.pPtr, visitor);
    }
}
}
}   // namespace f4m_140f91d20

// @f4 0x140f91e50
namespace f4m_140f91e50 {
enum IO_TASK_PRIORITY
{
};

struct SubgraphHandle;

// src: PC_PDB_2019 (BSTSmallArray<T,N>, reduced: inline storage for N elements, then the count)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocal;
    union
    {
        T* pHeap;
        char cLocal[16];
    };
    unsigned int uiSize;  // 18
};

// src: PC_PDB_2019 (BSAnimationGraphManager, reduced: intrusive reference count at +8)
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long iRefCount;  // 08
};

// The reference-count policy: the object keeps its own count and deletes itself at zero.
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,RefCountPolicy>, reduced)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder, reduced)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;  // slot 4
};

// src: PC_PDB_2019 (Actor, reduced: TESObjectREFR's IAnimationGraphManagerHolder base sits at +0x48)
class ActorBasePart
{
public:
    virtual ~ActorBasePart();

    char unk08[0x48 - 0x08];
};

class Actor : public ActorBasePart, public IAnimationGraphManagerHolder
{
};

namespace AnimationSystemUtils
{
    bool IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager>& arspManager,
        const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleAC, const IO_TASK_PRIORITY& arePriorityC);
}

namespace BGSAnimationSystemUtils
{
    bool IsAnimationSubGraphLoaded(const Actor& arActorC, const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleAC,
        const IO_TASK_PRIORITY& arePriorityC);

    // src: PC_PDB_2019 0x140f91e50
    bool IsAnimationSubGraphLoaded(const Actor& arActorC, const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleAC,
        const IO_TASK_PRIORITY& arePriorityC)
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        bool bLoaded = arSubGraphHandleAC.uiSize == 0;
        if (!bLoaded)
        {
            if (arActorC.GetAnimationGraphManagerImpl(spManager))
                bLoaded = AnimationSystemUtils::IsAnimationSubGraphLoaded(spManager, arSubGraphHandleAC, arePriorityC);
        }
        return bLoaded;
    }
}
}   // namespace f4m_140f91e50

// @f4 0x140f91ee0
namespace f4m_140f91ee0 {
inline long AtomicDecrement(volatile long* value)
{
    return _InterlockedDecrement(value);
}

struct Target_140f91ee0
{
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Provider_140f91ee0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool Get(Target_140f91ee0** out);
};

struct Arg_140f91ee0
{
    char pad00[0x18];
    uint32_t count;                 // 0x18
};

struct Owner_140f91ee0;

struct Visitor_140f91ee0
{
    Arg_140f91ee0* arg;
    Owner_140f91ee0* owner;
    bool flag;
};

struct Callback_140f91ee0
{
    Visitor_140f91ee0* visitor;
};

void FUN_140f95e90(Target_140f91ee0* target, Callback_140f91ee0* callback) throw();

struct Owner_140f91ee0
{
    char pad00[0x48];
    Provider_140f91ee0 provider;    // 0x48

    void FUN_140f91ee0(Arg_140f91ee0* arg, bool flag);
};

struct TargetPtr_140f91ee0
{
    TargetPtr_140f91ee0() throw() : object(0) {}
    ~TargetPtr_140f91ee0() throw()
    {
        Target_140f91ee0* held = object;
        if (held && AtomicDecrement(&held->refCount) == 0)
            held->Destroy(1);
    }

    Target_140f91ee0* object;
};

void Owner_140f91ee0::FUN_140f91ee0(Arg_140f91ee0* arg, bool flag)
{
    Callback_140f91ee0 callback;
    TargetPtr_140f91ee0 target;
    if (arg->count != 0 && provider.Get(&target.object))
    {
        Visitor_140f91ee0 visitor = { arg, this, flag };
        callback.visitor = &visitor;
        FUN_140f95e90(target.object, &callback);
    }
}
}   // namespace f4m_140f91ee0
