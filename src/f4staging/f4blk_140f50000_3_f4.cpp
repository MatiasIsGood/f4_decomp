// src/f4staging/f4blk_140f50000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140f53660
namespace f4m_140f53660 {
class Actor;
class MemoryManager;
class TESBoundObject;
class TESObjectREFR;
extern bool FUN_140023740(void * aHandle, void * spSmartPointerOut);
extern bool FUN_140da6f10(Actor *self, class Actor * apLeader);
extern void FUN_140f1b910(void *self, void * apDeallocateFn, void * apArg);
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void * apMem, bool abAlignmentRequired);
extern bool FUN_140023870(const void * aHandle, void * spSmartPointerOut);
extern bool FUN_14040b440(TESObjectREFR *self, class TESBoundObject * apObj);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        long remaining = _InterlockedDecrement(&refCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    char formHeader[16];
    unsigned int iFormFlags;
    char formTail[12];
    BSHandleRefObject handleRef;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};
class Actor : public TESObjectREFR {};
template<class T> struct NiPointer {
    T* ptr;
    explicit NiPointer(T* actor) : ptr(actor) {}
    ~NiPointer() { if (ptr) ptr->handleRef.DecRefCount(); }
};
struct ActorHandle {
    unsigned int value;
    ActorHandle(const ActorHandle& rhs) : value(rhs.value) {}
};
static inline Actor* Resolve(ActorHandle& handle) {
    Actor* actor = 0;
    FUN_140023740(&handle, &actor);
    return actor;
}
static inline Actor* Resolve(const ActorHandle& handle) {
    Actor* actor = 0;
    FUN_140023870(&handle, &actor);
    return actor;
}
typedef BSSimpleList<ActorHandle> ActorList;
static inline void DestroyNode(ActorList* node) {
    node->m_pkNext = 0;
    FUN_140f1b910(node, 0, 0);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), node, false);
}
class TESPackage;
class TESEscortPackageData;
class EscortActorPackageData {
    void* vtable;
    ActorHandle hActor;
    TESPackage* pPackage;
    const TESEscortPackageData* pPackageData;
    ActorList EscortedActors;
public:
    int GetNumEscortedActorsOfType(Actor* apEscorter, TESBoundObject* apType);
};

// src: PC_PDB_2019 0x140f53660
int EscortActorPackageData::GetNumEscortedActorsOfType(Actor* apEscorter, TESBoundObject* apType)
{
    ActorList* const head = &EscortedActors;
    ActorList* node = head;
    while (node) {
        ActorHandle currentHandle = node->m_item;
        node = node->m_pkNext;
        ActorHandle hactor(currentHandle);
        NiPointer<Actor> spActor(Resolve(hactor));
        if (spActor.ptr && (spActor.ptr->IsDeleted() || !FUN_140da6f10(spActor.ptr, apEscorter))) {
            if (hactor.value) {
                ActorList* next = head->m_pkNext;
                if (next || head->m_item.value) {
                    ActorList* current = &EscortedActors;
                    ActorList* previous = current;
                    for (; current; current = current->m_pkNext) {
                        if (current->m_item.value == hactor.value) {
                            if (current == head) {
                                if (next) {
                                    head->m_pkNext = next->m_pkNext;
                                    head->m_item = next->m_item;
                                    DestroyNode(next);
                                } else {
                                    head->m_item.value = 0;
                                }
                            } else {
                                previous->m_pkNext = current->m_pkNext;
                                DestroyNode(current);
                            }
                            break;
                        }
                        previous = current;
                    }
                }
            }
            if (head->m_pkNext || head->m_item.value)
                node = head;
        }
    }
    int count = 0;
    for (node = head; node; node = node->m_pkNext) {
        NiPointer<Actor> spactor(Resolve(static_cast<const ActorHandle&>(node->m_item)));
        if (spactor.ptr && FUN_14040b440(spactor.ptr, apType))
            ++count;
    }
    return count;
}
}   // namespace f4m_140f53660

// @f4 0x140f53e90
namespace f4m_140f53e90 {
// FUN_140f53e90: 116 bytes.
// Real name (PC_PDB_2019): FleePackage::~FleePackage
// Declaration: virtual FleePackage::~FleePackage()
// Decorated: ??1FleePackage@@UEAA@XZ
// Original source file: Game/Ai/CustomPackages/FleePackage.cpp
// Tag it: // src: PC_PDB_2019 0x140f53e90   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x140f53e90` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


void FUN_141b10fc0(BSTArrayBase* apBase);                     // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);       // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        Clear();
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class TESObjectREFR;

template <class T>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

class TESPackage
{
public:
    virtual ~TESPackage();

    char unk08[0xC8 - 0x08];
};

class FleePackage : public TESPackage
{
public:
    virtual ~FleePackage();

    BSTArray<BSPointerHandle<TESObjectREFR> > AvoidRefsA;   // C8
    NiPoint3 pFleePoint;                                      // E0
    float fFleeTimer;                                         // EC
    BSPointerHandle<TESObjectREFR> hTeleportDoor;             // F0
    BSPointerHandle<TESObjectREFR> hRefFleeTo;                // F4
    bool bEvaluatePoint;                                      // F8
    bool bCombatMode;                                         // F9
    bool bFleeSucceeded;                                      // FA
    bool bknowstarget;                                        // FB
    bool busehorse;                                           // FC
};

// src: PC_PDB_2019 0x140f53e90
FleePackage::~FleePackage()
{
    AvoidRefsA.Clear();
    hTeleportDoor.uiHandle = 0;
    hRefFleeTo.uiHandle = 0;
}
}   // namespace f4m_140f53e90
