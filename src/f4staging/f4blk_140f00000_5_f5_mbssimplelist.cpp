// src/f4staging/f4blk_140f00000_5_f5_mbssimplelist.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSSimpleList.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <new>

// @f4 0x140f058c0
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
namespace f4m_140f058c0 {
#define BSSIMPLELIST_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            handle.iBits = 0;
            out = 0;
        }
    } else
        out = 0;
    return out != 0;
}

typedef BSSimpleList<Actor *> ActorNode;
struct ActorLink : ActorNode {
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    explicit ActorLink(Actor *p) : ActorNode(p) {}
};
// The node destructor detaches each successor before releasing it.
// @f4-second-body 0x140f186a0
void FUN_140f186a0(ActorNode *head) {
    while (head->m_pkNext) {
        ActorNode *next = head->m_pkNext->m_pkNext;
        head->m_pkNext->m_pkNext = 0;
        ActorNode *node = head->m_pkNext;
        if (node) {
            FUN_140f186a0(node);
            MemoryManager::Instance().Deallocate(node, false);
        }
        head->m_pkNext = next;
    }
    head->m_item = 0;
}

class ActorList : public ActorNode {
  public:
    ActorList() : ActorNode(0) {}
    __forceinline void Clear() {
        while (m_pkNext) {
            ActorNode *node = m_pkNext;
            ActorNode *next = node->m_pkNext;
            node->m_pkNext = 0;
            FUN_140f186a0(node);
            MemoryManager::Instance().Deallocate(node, false);
            m_pkNext = next;
        }
        m_item = 0;
    }

    __forceinline void Append(Actor *p) {
        ActorNode *last = this;
        if (m_pkNext) {
            do {
                last = last->m_pkNext;
            } while (last->m_pkNext);
        }
        if (last->m_item) {
            last->m_pkNext = new ActorLink(p);
        } else
            last->m_item = p;
    }
};

class TESNPC {
  public:
    char header[0x70];
    unsigned actorFlags;
    char data[0x210 - 0x74];
    class BGSTerminal *pTerminal;
};
// The process level and fade state are both tested as full integers.
extern int FUN_140db8920(const Actor *);
extern int FUN_140e44ad0(const AIProcess *);
extern bool FUN_1403f5d50(const TESObjectREFR *);
extern bool FUN_1403f5d70(const TESObjectREFR *);
extern TESNPC *FUN_140da4320(const Actor *);
extern bool FUN_140023f30(const ExtraDataList *, unsigned char);
extern bool FUN_1403f3ae0(const TESObjectREFR *);
extern float FUN_140e3ce70(const AIProcess *);
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
extern BSSimpleList<ReferenceHandle> *FUN_140482070(TESObjectREFR *);
extern void FUN_1401547a0(TESForm *, unsigned short, bool);
extern void FUN_140e44bf0(AIProcess *, Actor *);
extern unsigned DAT_145aa4258, DAT_14372bc10, DAT_14372bc28, DAT_14372bc58, DAT_14372bc70;
extern const float DAT_142c48d68;
extern float DAT_14372bbf8, DAT_14372bc40;
// The iterator survives the actor lookup in its own stack slot.
struct IteratorBase {
    ~IteratorBase() {}
};
template <class T> struct ArrayIterator : IteratorBase {
    T *current;
    ArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    ArrayIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const ArrayIterator &it) const { return current != it.current; }
};
template <class T> class HandleArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    __forceinline ArrayIterator<T> begin() const {
        T *p = 0;
        if (size)
            p = static_cast<T *>(data);
        return p;
    }
    __forceinline ArrayIterator<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};

class ProcessLists {
  public:
    char backgroundState[0x1c];
    float fRemoveExcessDeadTimer;
    char processSettings[0x40 - 0x20];
    HandleArray<ActorHandle> HighActorHandleArray;
    void DisableExcessDeadActors(float);
};
static inline bool HasFlag(unsigned flags, unsigned bit) { return (flags >> bit) & 1; }

static inline bool HasChildren(Actor *actor) {
    if (!FUN_140482070(actor))
        return false;
    BSSimpleList<ReferenceHandle> *children = FUN_140482070(actor);
    return !(children->m_pkNext == 0 && children->m_item.iBits == 0);
}

static inline void Disable(Actor *actor) {
    FUN_1401547a0(actor, 8, true);
    FUN_140e44bf0(actor->pCurrentProcess, actor);
}

static __forceinline void DisableSelectedActors(unsigned numDead, ActorList &deadActors, bool aggressive,
                                                unsigned maxDead) {
    if (aggressive) {
        for (ActorNode *n = &deadActors; n && (n->m_pkNext || n->m_item) && numDead >= maxDead;
             n = n->m_pkNext) {
            if (n->m_item) {
                Disable(n->m_item);
                --numDead;
            }
        }
    } else {
        Actor *oldest = 0;
        float minTimer = DAT_142c48d68;
        for (ActorNode *n = &deadActors; n && (n->m_pkNext || n->m_item); n = n->m_pkNext) {
            Actor *actor = n->m_item;
            if (actor && (!oldest || FUN_140e3ce70(actor->pCurrentProcess) < minTimer)) {
                oldest = actor;
                minTimer = FUN_140e3ce70(actor->pCurrentProcess);
            }
        }
        if (oldest)
            Disable(oldest);
    }
}

// src: PC_PDB_2019 0x140f058c0
void ProcessLists::DisableExcessDeadActors(float afDeltaTime) {
    fRemoveExcessDeadTimer -= afDeltaTime;
    if (fRemoveExcessDeadTimer > 0)
        return;
    unsigned numDead = 0, numActors = 0;
    ActorList deadActors;

    for (auto hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        FUN_140023740(hactor, spactor);
        Actor *actor = spactor;

        if (actor && !HasFlag(actor->iFormFlags, 21)) {
            ++numActors;
            if (actor->nLifeState == 2) {
                AIProcess *process = actor->pCurrentProcess;
                if (process && FUN_140db8920(actor) == 0 && FUN_140e44ad0(process) == 0 &&
                    !FUN_1403f5d50(actor) && !FUN_1403f5d70(actor) &&
                    !HasFlag(FUN_140da4320(actor)->actorFlags, 5) &&
                    !FUN_140023f30(actor->spExtraList.pPtr, 0x88) && !FUN_1403f3ae0(actor) &&
                    FUN_140e3ce70(process) < 0 && !FUN_140da4320(actor)->pTerminal && !HasChildren(actor)) {
                    ++numDead;
                    deadActors.Append(actor);
                }
            }
        }
    }
    bool aggressive = DAT_145aa4258 != 0;
    if (numActors < 25)
        aggressive = false;
    fRemoveExcessDeadTimer = aggressive ? DAT_14372bc40 : DAT_14372bbf8;
    unsigned maxDead = aggressive ? DAT_14372bc58 : DAT_14372bc10;
    unsigned maxActors = DAT_14372bc28;
    if (aggressive)
        maxActors = DAT_14372bc70;
    // Both exits clear the chain before destroying the head.
    if (numDead < maxDead || numActors < maxActors) {
        deadActors.Clear();
        FUN_140f186a0(&deadActors);
        return;
    }
    DisableSelectedActors(numDead, deadActors, aggressive, maxDead);
    deadActors.Clear();
    FUN_140f186a0(&deadActors);
}
}   // namespace f4m_140f058c0
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
