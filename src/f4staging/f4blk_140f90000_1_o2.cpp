// src/f4staging/f4blk_140f90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f915c0
namespace f4m_140f915c0 {
#pragma warning(disable : 4700)

extern "C" {
    bool FUN_14009b4b0(void* pExtraDataList, void* pOutArray);
    void FUN_14009b4f0(void* pExtraDataList);
    void FUN_140f95e90(void* pManager, void* pFunctor);
    void FUN_141b10d00(void* pBase);
    void FUN_141b10fc0(void* pBase);
    void FUN_141b11be0(void* pCore);
}

struct BSAnimationGraphManager {
    void** vtable;  // +0
    volatile long refCount;  // +8
};

struct AnimationGraphManagerHolder {
    void* vtable;  // +0
};

struct Actor {
    unsigned char pad0[0x48];
    AnimationGraphManagerHolder IAnimationGraphManagerHolder;  // +0x48
    unsigned char pad1[0xb0];  // +0x50..0xff
    void* spExtraList_pPtr;  // +0x100
};

struct BSTSmallArrayHeapAllocatorCore {
    unsigned int uiAllocSize : 31;  // +0
    unsigned int uiUsingInternalBuffer : 1;  // +0, bit 31
    union {
        void* pExternal;  // +8
        unsigned char inlineBuffer[16];
    } Buffer;
};

struct BSTSmallArray {
    BSTSmallArrayHeapAllocatorCore ExtendedBuffer;  // +0
    BSTArrayBase base;  // +0x18
};

struct SubBehaviorReleaseFunctor {
    BSTSmallArray* savedArray;  // +0
    Actor* actor;               // +8
    unsigned char flag;         // +0x10
};

struct VisithkbGraphFunctor {
    SubBehaviorReleaseFunctor* rFunctor;  // +0
};

typedef bool (*GetGraphMgrImplFn)(AnimationGraphManagerHolder* self, BSAnimationGraphManager** out);
typedef void (*ManagerDtorFn)(BSAnimationGraphManager* self, int flags);

namespace BGSAnimationSystemUtils {

void ReleaseUnrecoverableSubgraphsForLoadedActor(Actor& arActor)  // src: PC_PDB_2019 0x140f915c0
{
    BSTSmallArray savedArray;
    BSTSmallArrayHeapAllocatorCore* core = &savedArray.ExtendedBuffer;
    core->uiAllocSize = 0;
    core->uiUsingInternalBuffer = 1;
    FUN_141b10d00(&savedArray.base);
    if (FUN_14009b4b0(arActor.spExtraList_pPtr, &savedArray))
    {
        BSAnimationGraphManager* graphManager = nullptr;
        BSAnimationGraphManager* v2 = graphManager;
        if (savedArray.base.size != 0)
        {
            bool gotManager = ((GetGraphMgrImplFn*)arActor.IAnimationGraphManagerHolder.vtable)[4](
                &arActor.IAnimationGraphManagerHolder, &graphManager);
            v2 = graphManager;
            if (gotManager)
            {
                SubBehaviorReleaseFunctor releaseFunctor;
                VisithkbGraphFunctor visitFunctor;
                releaseFunctor.actor = &arActor;
                releaseFunctor.savedArray = &savedArray;
                releaseFunctor.flag = 1;
                visitFunctor.rFunctor = &releaseFunctor;
                FUN_140f95e90(graphManager, &visitFunctor);
                v2 = graphManager;
            }
        }
        BSAnimationGraphManager* finalManager = graphManager;
        if (finalManager != nullptr && _InterlockedDecrement(&finalManager->refCount) == 0)
            ((ManagerDtorFn*)finalManager->vtable)[0](finalManager, 1);
        FUN_14009b4f0(arActor.spExtraList_pPtr);
    }
    if (savedArray.ExtendedBuffer.uiUsingInternalBuffer != 0 || savedArray.ExtendedBuffer.Buffer.pExternal != nullptr)
    {
        FUN_141b11be0(&savedArray.ExtendedBuffer);
        savedArray.base.size = 0;
    }
    FUN_141b10fc0(&savedArray.base);
}

}  // namespace BGSAnimationSystemUtils
}   // namespace f4m_140f915c0

// @f4 0x140f916b0
namespace f4m_140f916b0 {
class Actor;                           // src: PDB 1.10.155
class IKeywordFormBase;                // src: PDB 1.10.155
class ScrapHeap;                       // src: PDB 1.10.155

struct SubgraphHandle {                // src: PDB 1.10.155
    char pad[16];
};

struct BSTSmallArray_SubgraphHandle_2; // src: PDB 1.10.155

enum class BGSAnimationSubGraphDataSingleton_Role : int8_t {};  // src: PDB 1.10.155
enum class IO_TASK_PRIORITY : int8_t {};                         // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // +0x00
    void* pBuffer;           // +0x08
    uint32_t uiAllocSize;    // +0x10
};

// BSScrapArray<IKeywordFormBase const*>  // src: PDB 1.10.155
struct BSScrapArray_IKeywordFormBase {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;
};

extern "C" const unsigned char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

extern "C" void FUN_141b10d00(BSTArrayBase* base);                       // BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
extern "C" void FUN_141b10d50(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);  // BSTArrayBase::InitialReserve  // src: PDB 1.10.155
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* base, ScrapAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
extern "C" void FUN_141b10fc0(BSTArrayBase* base);                       // BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void FUN_141b114b0(BSScrapArrayAllocator* allocator);         // BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155

// BGSAnimationSystemUtils::RequestAnimationSubGraph (overload)  // src: PDB 1.10.155
extern "C" bool FUN_140f917c0(
    const Actor* arActorC,
    const BGSAnimationSubGraphDataSingleton_Role* areRole,
    BSScrapArray_IKeywordFormBase* arTargetA,
    const IO_TASK_PRIORITY* arePriorityC,
    BSTSmallArray_SubgraphHandle_2* arSubGraphHandleA);

// BGSAnimationSystemUtils::RequestAnimationSubGraph  // src: PC_PDB_2019 0x140f916b0
bool FUN_140f916b0(
    const Actor* arActorC,
    const BGSAnimationSubGraphDataSingleton_Role* areRole,
    const IKeywordFormBase* arTarget,
    const IO_TASK_PRIORITY* arePriorityC,
    BSTSmallArray_SubgraphHandle_2* arSubGraphHandleA)
{
    BSScrapArray_IKeywordFormBase targetA;
    targetA.allocator.pScrapHeap = nullptr;
    targetA.allocator.pBuffer = nullptr;
    targetA.allocator.uiAllocSize = 0;
    FUN_141b10d00(&targetA.base);

    ScrapAllocatorFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.pAllocator = &targetA.allocator;
    FUN_141b10d50(&targetA.base, &functor, 1u, 8u);

    functor.pAllocator = &targetA.allocator;
    functor.vftable = DAT_142c49db8;
    uint32_t index = FUN_141b10d80(&targetA.base, &functor, targetA.allocator.uiAllocSize, 8u);

    IKeywordFormBase const** pSlot =
        reinterpret_cast<IKeywordFormBase const**>(targetA.allocator.pBuffer) + index;
    if (pSlot != nullptr) {
        *pSlot = arTarget;
    }

    bool result = FUN_140f917c0(arActorC, areRole, &targetA, arePriorityC, arSubGraphHandleA);

    if (targetA.allocator.pBuffer != nullptr) {
        FUN_141b114b0(&targetA.allocator);
        targetA.base.size = 0;
    }
    FUN_141b10fc0(&targetA.base);
    return result;
}
}   // namespace f4m_140f916b0

// @f4 0x140f91b80
namespace f4m_140f91b80 {
// src: reasoned 0x140f91b80
class TESRace;
class IKeywordFormBase;
class BSFixedString;
struct SubgraphHandle;
struct SubgraphIdentifier;
enum IO_TASK_PRIORITY { IO_DUMMY };
class BSAnimationGraphManager;
template <class T> class BSScrapArray;
template <int N, class T> class BSTSmallArrayX;
template <class T, int N> class BSTSmallArray;
template <class A, class B> struct BSTTuple;
struct BSTObjectArenaHeapAlloc;
template <class T, class A, int N> class BSTObjectArena;
struct BGSAnimationSubGraphDataSingleton { enum Role { R_DUMMY }; };
class Actor {
public:
    TESRace* GetRace() const { return ((TESRace*(*)(const Actor*))(*(void***)this)[0x488 / 8])(this); }
};
typedef BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> Arena;
namespace BGSAnimationSystemUtils {
    bool RequestAnimationSubGraph(const Actor&, const TESRace&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&, const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&, Arena*);
    bool RequestAnimationSubGraph(const Actor&, const BSAnimationGraphManager&, const BGSAnimationSubGraphDataSingleton::Role&, const BSScrapArray<const IKeywordFormBase*>&, const IO_TASK_PRIORITY&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&);
}
bool BGSAnimationSystemUtils::RequestAnimationSubGraph(const Actor& a, const BSAnimationGraphManager& m, const BGSAnimationSubGraphDataSingleton::Role& r, const BSScrapArray<const IKeywordFormBase*>& t, const IO_TASK_PRIORITY& p, BSTSmallArray<SubgraphHandle, 2>& h, BSTSmallArray<SubgraphIdentifier, 2>& i) {
    TESRace* race = a.GetRace();
    if (!race) return false;
    return RequestAnimationSubGraph(a, *race, m, r, t, p, h, i, 0);
}
}   // namespace f4m_140f91b80

// @f4 0x140f91c10
namespace f4m_140f91c10 {
struct ChunkQueue_140f96e60 {
    void* head;
    ~ChunkQueue_140f96e60() throw();
};

struct Owner_140f91c10 {
    char pad[0x300];
    void* fallback;
};

struct Pending_140f91c10 {
    void* a;
    void* self;
    void* c;
    void* d[2];
    void* e;
    unsigned int f;
    void init() { a = 0; self = &a; c = 0; d[0] = 0; d[1] = 0; e = 0; f = 0; }
};

struct Context_140f91c10 {
    ChunkQueue_140f96e60* queue;
    void* p1;
    unsigned int v1;
    Owner_140f91c10* owner;
    void* p2;
    unsigned int v2;
    void* p3;
    void* p4;
    bool flag;
    bool result;
};

struct Frame_140f91c10 {
    ChunkQueue_140f96e60 queue;
    Pending_140f91c10 pend;
    Context_140f91c10 ctx;
};

void FUN_141b13830(ChunkQueue_140f96e60* q) throw();
void FUN_140f95d70(void* a, Context_140f91c10** f) throw();
void FUN_140f951a0(ChunkQueue_140f96e60* q, void* p) throw();
void FUN_140f950b0(ChunkQueue_140f96e60* q, void* p) throw();

bool FUN_140f91c10(Owner_140f91c10* self, void* p1, void* target, unsigned int* v1,
                   Context_140f91c10* p2, unsigned int* v2, void* p3, void* p4, void* extra)
{
    Frame_140f91c10 fr;
    ChunkQueue_140f96e60& queue = fr.queue;
    Context_140f91c10& ctx = fr.ctx;
    FUN_141b13830(&queue);
    fr.pend.d[0] = 0;
    fr.pend.d[1] = 0;
    fr.pend.self = &fr.pend.a;
    fr.pend.a = 0;
    ctx.queue = &queue;
    ctx.p1 = p1;
    fr.pend.c = 0;
    ctx.v1 = *v1;
    fr.pend.e = 0;
    ctx.p2 = p2;
    fr.pend.f = 0;
    ctx.v2 = *v2;
    ctx.p3 = p3;
    ctx.p4 = p4;
    ctx.owner = self;
    ctx.flag = true;
    ctx.result = false;
    p2 = &ctx;
    FUN_140f95d70(target, &p2);
    bool ok = ctx.result;
    if (ok) {
        if (extra)
            FUN_140f951a0(&queue, extra);
        else if (self->fallback)
            FUN_140f950b0(&queue, self->fallback);
    }
    return ok;
}
}   // namespace f4m_140f91c10
