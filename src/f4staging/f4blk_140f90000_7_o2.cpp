// src/f4staging/f4blk_140f90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140f970b0
namespace f4m_140f970b0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140f970b0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140f970b0

// @f4 0x140f971d0
namespace f4m_140f971d0 {
extern "C" void FUN_140f96260(void* self, const void* param, uint8_t flag);
extern "C" void* DAT_142d51788;
extern "C" void* DAT_142d51778;
extern "C" void* DAT_140f99a60;
extern "C" uint64_t DAT_145ac6b68;

extern "C" void FUN_140f971d0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140f96260(p + 0x20, &DAT_140f99a60, 1);
    *reinterpret_cast<void**>(p + 8) = &DAT_142d51788;
    *reinterpret_cast<void**>(p) = &DAT_142d51778;
    DAT_145ac6b68 = 0;
}
}   // namespace f4m_140f971d0

// @f4 0x140f97220
namespace f4m_140f97220 {
struct HandlerFunctor;
struct CreatorFactory;

struct HandlerEntryTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    void* allocator;
    void* entries;
};

struct HandlerRegistry
{
    const void* const* missPolicyVtable;
    const void* const* initializationPolicyVtable;
    CreatorFactory* factory;
    void* policyContext;
    HandlerEntryTable entries;
};

typedef void (*EntryCleanup)(const char* const& name, HandlerFunctor*& handler);

extern const void* const DAT_142d51738[];
extern const void* const DAT_142d51748[];
extern HandlerRegistry* DAT_145ad6210;

void FUN_140f66d00(const char* const& name, HandlerFunctor*& handler);
void FUN_140f64b90(HandlerEntryTable* table, EntryCleanup cleanup, bool releaseStorage);

void FUN_140f97220(HandlerRegistry* registry)
{
    FUN_140f64b90(&registry->entries, FUN_140f66d00, true);
    registry->initializationPolicyVtable = DAT_142d51748;
    registry->missPolicyVtable = DAT_142d51738;
    DAT_145ad6210 = 0;
}
}   // namespace f4m_140f97220

// @f4 0x140f97290
namespace f4m_140f97290 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void FUN_140f97290(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_140f97290

// @f4 0x140f974b0
namespace f4m_140f974b0 {
class BSTObjectArenaScrapAllocBase {
public:
  void *pScrapHeap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage) throw()
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs) throw()
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const throw() { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const throw() {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() throw() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena() throw()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena() throw();

  void *FUN_140f99ff0() throw();
  void push(const T &value) {
    void *slot = FUN_140f99ff0();
    if (slot)
      new (slot) T(value);
  }
  const_iterator end() const throw() {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pPos) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const throw() {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
    FilenameArena;

struct SubgraphHandle {
  uint64_t ulHandle;
  SubgraphHandle() throw() { FUN_1414a5ba0(); }
  void FUN_1414a5ba0() throw();
};
struct SubgraphIdentifier {
  uint64_t ulIdentifier;
  SubgraphIdentifier() throw() { FUN_1414a5bd0(); }
  void FUN_1414a5bd0() throw();
};
class BGSKeyword;
template <class T>
struct SubGraphArray : BSTArray<T, BSTSmallArrayHeapAllocator<8>> {};
struct SubGraphData {
  SubgraphIdentifier Identifier;
  SubGraphArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SubGraphArray<BSFixedString> AnimationPathA;
  unsigned eRole;
  BSFixedString GraphName;
  unsigned uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};
typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>
    SubGraphArena;
class BShkbAnimationGraph {
public:
  char graphState[0x3a0];
  void *pSwapData;
};
class AIProcess {
public:
  bool AddSubGraphIdleManagerRoot(const BSFixedString &, bool,
                                  const SubgraphIdentifier &) throw();
};
enum IO_TASK_PRIORITY { priorityNormal };
class BSBehaviorGraphSwapSingleton {
public:
  bool InitializeSubGraph(BShkbAnimationGraph &, const BSFixedString &,
                          const FilenameArena &, const FilenameArena &,
                          const IO_TASK_PRIORITY &, SubgraphHandle &) throw();
};
extern BSBehaviorGraphSwapSingleton *DAT_145a58600;
namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle &,
                                   SubgraphIdentifier &) throw();
}
extern bool FUN_140f953e0(const SubGraphArray<BSFixedString> *,
                          FilenameArena &) throw();
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
template <class Arena> struct SubgraphDataLoadingFunctor {
  const SubGraphArena &subgraphs;
  AIProcess *process;
  Arena &handles;
  IO_TASK_PRIORITY priority;
  bool first, loaded;
  BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
};
// src: PC_PDB_2019 0x140f974b0
template <class Arena>
BSContainer::ForEachResult SubgraphDataLoadingFunctor<Arena>::operator()(
    BShkbAnimationGraph &arAnimGraph) {
  if (arAnimGraph.pSwapData) {
    for (const auto &graph : subgraphs) {
      SubgraphHandle subgraphHandle;
      FilenameArena unusedDynamicAnimationsToLoadA;
      if (graph.bFirst == first) {
        FilenameArena animationPathA;
        FUN_140f953e0(&graph.AnimationPathA, animationPathA);
        if (DAT_145a58600->InitializeSubGraph(
                arAnimGraph, graph.GraphName, animationPathA,
                unusedDynamicAnimationsToLoadA, priority, subgraphHandle)) {
          loaded = true;
          handles.push(subgraphHandle);
          if (process) {
            SubgraphIdentifier identifierForProcess;
            BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(
                subgraphHandle, identifierForProcess);
            process->AddSubGraphIdleManagerRoot(graph.GraphName, first,
                                                identifierForProcess);
          }
        }
      }
    }
  }
  first = true;
  return BSContainer::Continue;
}
template BSContainer::ForEachResult SubgraphDataLoadingFunctor<
    BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc,
                   32>>::operator()(BShkbAnimationGraph &);
} // namespace
}   // namespace f4m_140f974b0

// @f4 0x140f979b0
namespace f4m_140f979b0 {
struct UnkTyped_140f979b0
{
    void* type;  // 00
};

struct UnkOwner_140f979b0
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140f979b0* FUN_1416269a0(void* object);
int FUN_140f974b0(void* handler, void* object, UnkTyped_140f979b0* typed);
int FUN_140f979b0(UnkOwner_140f979b0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f979b0* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140f974b0(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f979b0

// @f4 0x140f97a10
namespace f4m_140f97a10 {
struct UnkTyped_140f97a10
{
    void* type;  // 00
};

struct UnkOwner_140f97a10
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140f97a10* FUN_1416269a0(void* object);
int FUN_140f97700(void* handler, void* object, UnkTyped_140f97a10* typed);
int FUN_140f97a10(UnkOwner_140f97a10* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97a10* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140f97700(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97a10

// @f4 0x140f97a70
namespace f4m_140f97a70 {
struct UnkTyped_140f97a70
{
    void* type;  // 00
};

struct UnkOwner_140f97a70
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140f97a70* FUN_1416269a0(void* object);
int FUN_140f97cc0(void* handler, void* object, UnkTyped_140f97a70* typed);
int FUN_140f97a70(UnkOwner_140f97a70* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97a70* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140f97cc0(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97a70

// @f4 0x140f97ad0
namespace f4m_140f97ad0 {
struct UnkTyped_140f97ad0
{
    void* type;  // 00
};

struct UnkOwner_140f97ad0
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140f97ad0* FUN_1416269a0(void* object);
int FUN_140f97fb0(void* handler, void* object, UnkTyped_140f97ad0* typed);
int FUN_140f97ad0(UnkOwner_140f97ad0* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97ad0* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140f97fb0(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97ad0

// @f4 0x140f97b30
namespace f4m_140f97b30 {
struct ActionString_140f93bf0;
struct Graph_140f97b30 {
    char pad[0x1c8];
    char character[8];
};
struct GraphPtr_140f97b30 {
    Graph_140f97b30* pPtr;
};

extern "C" void* FUN_1416269a0(Graph_140f97b30*);
extern "C" ActionString_140f93bf0* FUN_141620eb0(Graph_140f97b30*);
extern "C" bool FUN_14172f360(void*, void*);
extern "C" void FUN_141b41ed0(void*, ActionString_140f93bf0*);
extern void* DAT_145b02e50;

struct Captures_140f97b30 {
    void* name;
    void* idles;
};

struct Functor_140f97b30 {
    Captures_140f97b30* pCaptures;
    int operator()(const GraphPtr_140f97b30& aspGraph) const;
};

// src: PC_PDB_2019 0x140f97b30
int Functor_140f97b30::operator()(const GraphPtr_140f97b30& aspGraph) const
{
    int result = 1;
    if (aspGraph.pPtr) {
        void* r8 = FUN_1416269a0(aspGraph.pPtr);
        void* rax = DAT_145b02e50;
        if (*(void**)r8 == rax) {
            Graph_140f97b30* graph = aspGraph.pPtr;
            Captures_140f97b30* captures = pCaptures;
            FUN_141b41ed0(captures->name, FUN_141620eb0(graph));
            FUN_14172f360((char*)graph + 0x1c8, captures->idles);
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_140f97b30

// @f4 0x140f97bb0
namespace f4m_140f97bb0 {
extern "C" void* FUN_1416269a0(void* self);
extern "C" char FUN_1416fccd0(void* self);
extern "C" void* DAT_145b02e50;

extern "C" int FUN_140f97bb0(void** self, void** arg)
{
    void* p = *arg;
    if (p != nullptr) {
        void* r = FUN_1416269a0(p);
        if (*reinterpret_cast<void**>(r) == DAT_145b02e50) {
            void* a = *arg;
            void* b = *self;
            char result = FUN_1416fccd0(reinterpret_cast<uint8_t*>(a) + 0x1C8);
            *reinterpret_cast<char*>(*reinterpret_cast<void**>(b)) = result;
        }
    }
    return 1;
}
}   // namespace f4m_140f97bb0

// @f4 0x140f97c00
namespace f4m_140f97c00 {
struct UnkTyped_140f97c00
{
    void* type;  // 00
};

struct UnkOwner_140f97c00
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140f97c00* FUN_1416269a0(void* object);
int FUN_140f93680(void* handler, void* object, UnkTyped_140f97c00* typed);
int FUN_140f97c00(UnkOwner_140f97c00* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97c00* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140f93680(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97c00

// @f4 0x140f97c60
namespace f4m_140f97c60 {
struct UnkTyped_140f97c60
{
    void* type;  // 00
};

struct UnkOwner_140f97c60
{
    void* handler;  // 00
};

extern void* DAT_145b02e50;

UnkTyped_140f97c60* FUN_1416269a0(void* object);
int FUN_140f93d30(void* handler, void* object, UnkTyped_140f97c60* typed);
int FUN_140f97c60(UnkOwner_140f97c60* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped_140f97c60* typed = FUN_1416269a0(*object);
        if (typed->type == DAT_145b02e50)
        {
            result = FUN_140f93d30(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace f4m_140f97c60

// @f4 0x140f97fb0
namespace f4m_140f97fb0 {
// `anonymous namespace'::SubBehaviorReleaseFunctor::operator() (src: PC_PDB_2019 0x140f97fb0), bound by address
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SubgraphIdentifier
{
    void FUN_1414a5bd0(); // SubgraphIdentifier::SubgraphIdentifier
    unsigned __int64 uiIdentifier;
};
struct SubgraphHandle { unsigned __int64 uiHandle; };

class BShkbAnimationGraph;
class BSBehaviorGraphSwapSingleton
{
public:
    bool ReleaseSubGraph(BShkbAnimationGraph& arGraph, const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier, bool abFlag);
};
extern BSBehaviorGraphSwapSingleton* DAT_145a58600; // BSBehaviorGraphSwapSingleton::pinstance

class AIProcess
{
public:
    bool RemoveSubGraphIdleManagerRoot(const SubgraphIdentifier& arIdentifier);
};
class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;   // +0x300
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union { void* pHeap; char cBuffer[N]; };
};

template <class T, class A> class HandleArray_140f97fb0 : public A, public BSTArrayBase
{
public:
    T* Data() { return (T*)A::GetData(); }
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiRest = size - auiIndex - auiCount;
        unsigned int uiMove = auiCount;
        if (uiRest < uiMove)
            uiMove = uiRest;
        unsigned int uiSrc = size - uiMove;
        MoveItems(A::GetData(), auiIndex, uiSrc, uiMove, sizeof(T));
        size -= auiCount;
    }
};

struct SubBehaviorReleaseFunctor_140f97fb0
{
    BSContainer::ForEachResult FUN_140f97fb0(BShkbAnimationGraph& arAnimGraphC);
    HandleArray_140f97fb0<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >* pHandles;  // +0x00
    Actor* pActor;                                                                    // +0x08
    bool bFlag;                                                                       // +0x10
};

BSContainer::ForEachResult SubBehaviorReleaseFunctor_140f97fb0::FUN_140f97fb0(BShkbAnimationGraph& arAnimGraphC)
{
    SubgraphIdentifier identifier;
    identifier.FUN_1414a5bd0();
    unsigned int i = 0;
    while (i < pHandles->size && identifier.uiIdentifier == 0)
    {
        if (DAT_145a58600->ReleaseSubGraph(arAnimGraphC, pHandles->Data()[i], identifier, bFlag))
        {
            pHandles->RemoveFast(i, 1);
            if (pActor->pCurrentProcess)
                pActor->pCurrentProcess->RemoveSubGraphIdleManagerRoot(identifier);
        }
        else
            ++i;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f97fb0
