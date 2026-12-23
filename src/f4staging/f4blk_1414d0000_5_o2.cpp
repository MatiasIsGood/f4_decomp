// src/f4staging/f4blk_1414d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1414d5440
namespace f4m_1414d5440 {
class hknpWorld;
class hknpActionManager;
class hkSlot;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

class hknpAction : public hkReferencedObject
{
public:
    enum Result
    {
        RESULT_OK
    };

    virtual Result applyAction(hknpWorld* world, float deltaTime) = 0;   // 20
    virtual void removeBody(hknpBodyId bodyId);                          // 28
    virtual void Unk30() = 0;                                            // 30: pure, name not known
    virtual void onActionAdded(hknpActionManager* manager);              // 38
    virtual void onActionRemoved(hknpActionManager* manager);            // 40
};

class hkSignal
{
protected:
    hkSlot* m_slots;   // 00
};

template <typename P0>
class hkSignal1 : public hkSignal
{
public:
    void fire(P0 p0);
};

class hknpActionManager : public hkReferencedObject
{
public:
    struct Signals
    {
        hkSignal1<hknpAction*> m_actionAdded;     // 40  src: reasoned name
        hkSignal1<hknpAction*> m_actionRemoved;   // 48  src: reasoned name
    };

    hkResult removeAction(hknpAction* action);

    hknpWorld* m_world;                                               // 10
    hkArray<hkRefPtr<hknpAction>, hkContainerHeapAllocator> m_actions;   // 18
    hkUint64 unk28;                                                   // 28: m_bodies (hkBitField), not used here
    hkUint64 unk30;                                                   // 30
    hkUint64 unk38;                                                   // 38
    Signals m_signals;                                                // 40
};

// src: PC_PDB_2019 0x1414d5440
hkResult hknpActionManager::removeAction(hknpAction* action)
{
    // indexOf compares against a temporary hkRefPtr, which takes and drops a reference around the search.
    int index = m_actions.indexOf(action);
    if (index != -1)
    {
        m_signals.m_actionRemoved.fire(action);
        m_actions[index]->onActionRemoved(this);
        m_actions.removeAt(index);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1414d5440

// @f4 0x1414d55c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414d55c0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?isActionAdded@hknpActionManager@@QEBA_NPEAVhknpAction@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/Actions/hknpActionManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpAction *> : public hkSignal
{
};
class hknpActionManager : public hkReferencedObject
{
public:
	struct ActionAddedSignal;
	struct ActionRemovedSignal;
	struct Signals;
	struct ActionAddedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct ActionRemovedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct Signals
	{
		hknpActionManager::ActionAddedSignal m_actionAdded;
		hknpActionManager::ActionRemovedSignal m_actionRemoved;
	};
	bool isActionAdded(hknpAction * action) const;
	hknpWorld* m_world;
	hkArray<hkRefPtr<hknpAction>,hkContainerHeapAllocator> m_actions;
	hkBitField m_bodies;
	hknpActionManager::Signals m_signals;
};
class hknpAction : public hkReferencedObject
{
public:
	unsigned __int64 m_userData;
};
bool hknpActionManager::isActionAdded(hknpAction* action) const
{
    return m_actions.indexOf(action) != -1;
}
}   // namespace f4m_1414d55c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414d5680
namespace f4m_1414d5680 {
extern unsigned long DAT_145b02f18;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* tag;
        hkUint32 time;
    };

    // Field names inferred from buffer allocation and timer writes.
    char* start;
    char* current;
    char* end;
    char* limit;

    void recordTimer(const char* tag)
    {
        if (current < limit)
        {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(current);
            entry->tag = tag;
            entry->time = static_cast<hkUint32>(__rdtsc());
            current = reinterpret_cast<char*>(entry + 1);
        }
    }
};

class hknpActionManager;
class hknpWorld;
struct hknpBodyId;

class hknpAction : public hkReferencedObject
{
public:
    enum Result { Remove = 1 }; // enumerator name inferred
    virtual void getBodies(const hknpBodyId*&, int&) const = 0;
    virtual void removeBody(hknpBodyId);
    virtual Result applyAction(hknpWorld*, float) = 0;
    virtual void onActionAdded(hknpActionManager*);
    virtual void onActionRemoved(hknpActionManager*);
};

template<class T>
class hkSignal1
{
    hkUlong taggedHead; // inferred from signal traversal
public:
    void fire(T);
};

class hkBitField
{
    hkArray<hkUint32> words;
    int bitCount; // inferred: count after the word array
};

class hknpActionManager : public hkReferencedObject
{
public:
    void applyActions(float deltaTime);

private:
    struct Signals
    {
        hkSignal1<hknpAction*> actionAdded;
        hkSignal1<hknpAction*> actionRemoved;
    };

    hknpWorld* m_world;
    hkArray<hkRefPtr<hknpAction> > m_actions;
    hkBitField m_bodies;
    Signals m_signals;
};

// src: PC_PDB_2019 0x1414d5680
void hknpActionManager::applyActions(float deltaTime)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    stream->recordTimer("TtApplyActions");
    if (m_world)
    {
        for (int i = 0; i < m_actions.getSize(); ++i)
        {
            if (m_actions[i]->applyAction(m_world, deltaTime) == hknpAction::Remove)
            {
                m_signals.actionRemoved.fire(m_actions[i]);
                m_actions[i]->onActionRemoved(this);
                m_actions.removeAtAndCopy(i);
                --i;
            }
        }
    }
    stream->recordTimer("Et");
}
}   // namespace f4m_1414d5680

// @f4 0x1414d5830
namespace f4m_1414d5830 {
// src: PC_PDB_2019 0x1414d5830

struct hkSlot;

struct hkSignal {
    void* m_slots;  // hkPtrAndInt<hkSlot, unsigned int, 3>
    void unsubscribeAll(void* listener);  // src: PC_PDB_2019 0x1416a5250
};

struct hkSignal1 : hkSignal {};
struct hkSignal2 : hkSignal {};

struct hknpWorldSignals {
    hkSignal1 m_worldDestroyed;   // +0x00
    hkSignal2 m_worldShifted;     // +0x08
    char pad_010[0x38 - 0x10];
    hkSignal2 m_bodyDestroyed;    // +0x38
    char pad_040[0xc8 - 0x40];
    hkSignal2 m_preCollide;       // +0xc8
};

struct hknpWorld {
    char pad_000[0x4b0];
    hknpWorldSignals m_signals;   // +0x4b0
};

struct hkBaseObject {
    virtual ~hkBaseObject();
};

struct hkReferencedObject : hkBaseObject {
    unsigned int m_memSizeAndRefCount;  // +0x08
};

struct hknpActionManager : hkReferencedObject {
    hknpWorld* m_world;  // +0x10
};

namespace {

class hknpActionManagerEx : public hknpActionManager {
public:
    void unsubscribeFromWorld();  // src: PC_PDB_2019 0x1414d5830
};

void hknpActionManagerEx::unsubscribeFromWorld() {
    hknpWorld* world = m_world;
    if (world) {
        hknpWorldSignals* signals = &world->m_signals;
        signals->m_preCollide.unsubscribeAll(this);
        signals->m_bodyDestroyed.unsubscribeAll(this);
        signals->m_worldDestroyed.unsubscribeAll(this);
        signals->m_worldShifted.unsubscribeAll(this);
        m_world = nullptr;
    }
}

}  // namespace
}   // namespace f4m_1414d5830

// @f4 0x1414d58a0
namespace f4m_1414d58a0 {
class hknpActionManager { public: void applyActions(float); };

void FUN_1414d58a0(hknpActionManager* manager, void*, const float* step)
{
    manager->applyActions(*step);
}
}   // namespace f4m_1414d58a0

// @f4 0x1414d58b0
namespace f4m_1414d58b0 {
struct hknpWorld
{
};

struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpAction
{
    void* m_vtable;
};

struct hknpActionManagerEx
{
    char pad00[0x18];
    hknpAction** m_actions;
    int m_actionCount;
    char pad24[4];
    uint32_t* m_bits;
    char pad30[8];
    uint32_t m_capacity;

    void onBodyDestroyed(hknpWorld* world, hknpBodyId bodyId);
};

extern void FUN_1414d58b0_ActionCallback(hknpAction* action, uint32_t bodyId);

// src: PC_PDB_2019 0x1414d58b0
void hknpActionManagerEx::onBodyDestroyed(hknpWorld* world, hknpBodyId bodyId)
{
    if (bodyId.m_value >= m_capacity)
        return;

    uint32_t* wordPtr = m_bits + (static_cast<int>(bodyId.m_value) >> 5);
    uint32_t bitIndex = bodyId.m_value & 0x1f;
    if (((*wordPtr >> bitIndex) & 0xff & 1) == 0)
        return;

    for (int index = 0; index < m_actionCount; index++)
    {
        hknpAction* action = m_actions[index];
        void** vtbl = (void**)action->m_vtable;
        ((void (*)(hknpAction*, uint32_t))vtbl[5])(action, bodyId.m_value);
    }

    uint32_t* clearPtr = m_bits + (static_cast<int>(bodyId.m_value) >> 5);
    uint32_t clearBit = bodyId.m_value & 0x1f;
    *clearPtr &= ~(1u << clearBit);
}
}   // namespace f4m_1414d58b0

// @f4 0x1414d5950
namespace f4m_1414d5950 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1414d5830();

void FUN_1414d5950(void)
{
    FUN_1414d5830();
    return;
}
}   // namespace f4m_1414d5950

// @f4 0x1414d5960
namespace f4m_1414d5960 {
struct ChildVisitor_1414d5960 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(void* arg);
};

struct ChildNode_1414d5960 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ChildVisitor_1414d5960** children;
    int childCount;
};

struct ChildOwner_1414d5960 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ChildNode_1414d5960* node;
};

void FUN_1414d5960(ChildNode_1414d5960* node, uint64_t unused, void* arg)
{
    for (int i = 0; i < node->childCount; ++i) {
        ChildVisitor_1414d5960* child = node->children[i];
        child->unk48(arg);
    }
}
}   // namespace f4m_1414d5960

// @f4 0x1414d5b30
namespace f4m_1414d5b30 {
// FUN_1414d5b30: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_1414d5b30(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_1414d5b30<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_1414d5b30

// @f4 0x1414d5c30
namespace f4m_1414d5c30 {
// src: reasoned; a one-byte functor passed by value (like an STL predicate)
struct Predicate_1414d5c30 {
    bool flag;
};

void FUN_1414d5c50(void* items, int low, int high, Predicate_1414d5c30 predicate);

// src: reasoned; runs FUN_1414d5c50 over [0, count - 1] when there are at least two items (a sort entry point). Name unknown.
void FUN_1414d5c30(void* items, int count, Predicate_1414d5c30 predicate)
{
    if (count > 1) {
        FUN_1414d5c50(items, 0, count - 1, predicate);
    }
}
}   // namespace f4m_1414d5c30

// @f4 0x1414d5c50
namespace f4m_1414d5c50 {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1414d5c50
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<unsigned int, less<unsigned int> >(unsigned int* pArr, int d, int h, less<unsigned int> cmpLess);
}
}   // namespace f4m_1414d5c50

// @f4 0x1414d5d20
namespace f4m_1414d5d20 {
// weak twin of 0x1414c7710 (L0207): only the derived MemberSlot vftable differs. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dbb958[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* FUN_1414d5d20(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dbb958);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_1414d5d20

// @f4 0x1414d5db0
namespace f4m_1414d5db0 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld *,hknpStepInput const &>::subscribe<`anonymous namespace'::hknpActionManagerEx, void (__cdecl hknpActionManagerEx::*)(hknpWorld *,hknpStepInput const &)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142dbb8f8[]; // member slot `vftable'
extern unsigned DAT_145b02960;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* FUN_1414d5db0(Signal* signal, void* observer, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = observer;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142dbb8f8;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_1414d5db0

// @f4 0x1414d5e40
namespace f4m_1414d5e40 {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char DAT_142c86ac8[]; // hkSlot base-class vftable
extern unsigned char DAT_142dbb998[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* FUN_1414d5e40(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(DAT_145b02960)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(DAT_142c86ac8);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(DAT_142dbb998);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace f4m_1414d5e40

// @f4 0x1414d5ed0
namespace f4m_1414d5ed0 {
// src: PC_PDB_2019 0x1414d5ed0
// hkSignal2<hknpWorld * __ptr64,hknpBodyId>::subscribe<`anonymous namespace'::hknpActionManagerEx,void (__cdecl A0xf0a6284e::hknpActionManagerEx::*)(hknpWorld * __ptr64,hknpBodyId) __ptr64>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142dbb918[]; // member slot `vftable'
extern unsigned DAT_145b02960;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* FUN_1414d5ed0(Signal* signal, void* observer, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = observer;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142dbb918;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_1414d5ed0
