// src/f4staging/f4blk_140f60000_1_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"

// @f4 0x140f61820
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140f61820 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no
// member names are gaps named by their offset)
class Actor;
class ActorKnowledge;
class DetectionListener;
class DetectionState;
enum FIGHT_REACTION;

// src: PDB 1.10.155 (the class template, from its instance BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator>
// (the parameter names are ours), base, members at their offsets, the size, 0x18)
template <class TElement, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int aiIndex) { return static_cast<TElement*>(QBuffer())[aiIndex]; }
    const TElement& operator[](unsigned int aiIndex) const { return static_cast<const TElement*>(QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<ActorKnowledge> (the parameter names are ours),
// members at their offsets, the size, 0x8)
template <class TElement>
class NiPointer
{
public:
    NiPointer(const NiPointer<TElement>& arPtr);
    NiPointer(TElement* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<TElement>& operator=(const NiPointer<TElement>& arPtr);

    TElement* operator->() const { return m_pObject; }

    TElement* m_pObject;
};

// src: PDB 1.10.155 (the class, operator float(), members at their offsets, the size, 0x4)
class AITimeStamp
{
public:
    operator float() const { return fTimeStamp; }

    float fTimeStamp;
};

// src: PDB 1.10.155 (base, the constructors, members at their offsets, static members, the size, 0x58)
class ActorKnowledge : public NiRefObject
{
public:
    ActorKnowledge(Actor* apOwner, Actor* apTarget);
    ActorKnowledge();
    AITimeStamp QDetectionQueuedTimeStamp();

    static BSSpinLock QueuedDetectionListenerLock;
    static BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> QueuedDetectionListenerArray;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    FIGHT_REACTION eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    NiPointer<DetectionState> spDetectionState;
    BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> ListenerArray;
    int iFlags;
    AITimeStamp fDetectionQueuedTimeStamp;
    BSSpinLock Lock;
};

// src: PDB 1.10.155
inline AITimeStamp ActorKnowledge::QDetectionQueuedTimeStamp()
{
    return fDetectionQueuedTimeStamp;
}

// src: PDB 1.10.155 (the class, operator(), parameter names, the size, 0x1)
class ActorKnowledgeCompare
{
public:
    bool operator()(const NiPointer<ActorKnowledge>& arElement1, const NiPointer<ActorKnowledge>& arElement2)
    {
        return arElement1->QDetectionQueuedTimeStamp() > arElement2->QDetectionQueuedTimeStamp();
    }
};

// src: PDB 1.10.155 (the class template, from its instance BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare,
// BSTArrayHeapAllocator> (the parameter names are ours), base, the destructor, the constructors, the copy assignment,
// parameter names, members at their offsets, the size, 0x18)
// src: PC_PDB_2019 0x140f61820 (function name, parameter and locals)
template <class TElement, class TCompare, class TAllocator>
class BSTBinaryHeap : private TCompare
{
public:
    BSTBinaryHeap(const BSTBinaryHeap<TElement, TCompare, TAllocator>&);
    BSTBinaryHeap(unsigned int aiReserveSize);
    ~BSTBinaryHeap();
    const BSTBinaryHeap<TElement, TCompare, TAllocator>& operator=(const BSTBinaryHeap<TElement, TCompare, TAllocator>&);

    BSTArray<TElement, TAllocator> HeapArray;

protected:
    unsigned int MoveDown(unsigned int aiIndex);
};

template <>
unsigned int BSTBinaryHeap<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTArrayHeapAllocator>::MoveDown(unsigned int aiIndex)
{
    if (aiIndex >= (HeapArray.size >> 1))
        return aiIndex;

    char tempBuffer[sizeof(NiPointer<ActorKnowledge>)];
    memcpy_s(tempBuffer, sizeof(tempBuffer), &HeapArray[aiIndex], sizeof(NiPointer<ActorKnowledge>));

    unsigned int uiOriginalIndex = aiIndex;
    while (aiIndex < (HeapArray.size >> 1))
    {
        unsigned int uiLeftChildIndex = (aiIndex << 1) + 1;
        unsigned int uiChildIndex = uiLeftChildIndex;
        if (uiLeftChildIndex < HeapArray.size - 1 && operator()(HeapArray[uiLeftChildIndex], HeapArray[uiLeftChildIndex + 1]))
            uiChildIndex = uiLeftChildIndex + 1;
        if (operator()(HeapArray[uiChildIndex], *reinterpret_cast<NiPointer<ActorKnowledge>*>(&tempBuffer)))
            break;
        memcpy_s(&HeapArray[aiIndex], sizeof(NiPointer<ActorKnowledge>), &HeapArray[uiChildIndex], sizeof(NiPointer<ActorKnowledge>));
        aiIndex = uiChildIndex;
    }
    if (aiIndex != uiOriginalIndex)
        memcpy_s(&HeapArray[aiIndex], sizeof(NiPointer<ActorKnowledge>), tempBuffer, sizeof(NiPointer<ActorKnowledge>));
    return aiIndex;
}
}   // namespace f4m_140f61820
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
