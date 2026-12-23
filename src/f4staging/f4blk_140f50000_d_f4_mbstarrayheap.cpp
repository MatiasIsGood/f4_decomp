// src/f4staging/f4blk_140f50000_d_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140f5dbc0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140f5dbc0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140f5dbc0 (function name, the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

class Actor;
class ActorKnowledge;
class DetectionListener;
class DetectionState;
class DetectionManager;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3,
    FIGHT_REACTION_COUNT = 4
};

// src: PDB 1.10.155 (member, the floating-point constructor): a private stand-in because the shared header
// declares the layout only, with no constructor (flag-only under Q5)
class AITimeStamp
{
public:
    AITimeStamp(float afValue) : fTimeStamp(afValue) {}

    float fTimeStamp;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, base, the assignment, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // BSTArray::begin and end build the protected pointer constructor (src: PDB 1.10.155)
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, GetIndex with its
// parameter, RemoveAt with its parameter, RemoveFast, Remove and the member template ConditionalRemove with
// its parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

private:
    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<T*>(this->QBuffer()));
    }

public:
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void RemoveFast(unsigned int, unsigned int);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T>);
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast)
    {
        BSTArrayIterator<T> curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (curr != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*curr, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 2 to 4)
class DetectionListener : public NiRefObject
{
public:
    virtual ~DetectionListener();
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge) = 0;
    virtual void DetectionListenerAdded(ActorKnowledge* apKnowledge);
    virtual void DetectionListenerRemoved(ActorKnowledge* apKnowledge);
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.
// ListenerArray.ConditionalRemove([&](const NiPointer<DetectionListener>& splistener, bool& abRemove) {
// The function is ActorKnowledge::UpdateDetectionListeners.
class lambda_9a28fc3d2bfe9d49e552d8df59f24232
{
public:
    NiPointer<ActorKnowledge>& spthis;
    bool& binvalid;
    ActorKnowledge* __this;
    DETECTION_PRIORITY& ehighestPriority;

    lambda_9a28fc3d2bfe9d49e552d8df59f24232(NiPointer<ActorKnowledge>& aspthis, bool& abinvalid, ActorKnowledge* athis,
                                            DETECTION_PRIORITY& aehighestPriority)
        : spthis(aspthis), binvalid(abinvalid), __this(athis), ehighestPriority(aehighestPriority)
    {
    }

    BSContainer::ForEachResult operator()(const NiPointer<DetectionListener>& splistener, bool& abRemove) const
    {
        DETECTION_PRIORITY ePriority = splistener->DetectionUpdated(spthis);
        if (ePriority == DETECTION_PRIORITY_NONE || binvalid)
        {
            splistener->DetectionListenerRemoved(spthis);
            abRemove = true;
        }
        else if (ePriority > ehighestPriority)
        {
            ehighestPriority = ePriority;
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (class, base, QFlag with its parameter, the nested enumeration FLAGS and its enumerators,
// the members, the size, 0x58)
class ActorKnowledge : public NiRefObject
{
public:
    enum FLAGS
    {
        INVALID = 1,
        STANDARD_LISTENER = 2,
        SHOULD_ATTACK_TARGET = 4
    };

    bool QFlag(FLAGS aeFlag) const { return (iFlags & aeFlag) != 0; }

protected:
    void UpdateDetectionListeners();

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    FIGHT_REACTION eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    uint8_t unknown024[0x4];
    NiPointer<DetectionState> spDetectionState;  // 28
    BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> ListenerArray;  // 30
    int iFlags;  // 48
    AITimeStamp fDetectionQueuedTimeStamp;
    BSSpinLock Lock;  // 50
};

// src: PDB 1.10.155 (class, QueueDetectionRequest with its parameters)
class DetectionManager
{
public:
    friend class ActorKnowledge;

protected:
    void QueueDetectionRequest(ActorKnowledge* apActorKnowledge, AITimeStamp afTimeStamp);
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator set here)
enum MEM_CONTEXT
{
    MC_AI_PROCESS = 0x70
};

// etMemContextS (src: PDB 1.10.155): the thread-local memory context at TLS offset 0x9c0, which the shared
// map does not name here
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (AutoMemContext: saving and restoring the thread's memory context, with their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = memContext;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

extern float DAT_145ac7a08;

// The per-priority threshold pair read at the priority's index: a global with no name in the shared map, its
// extent the priority count
struct PriorityThresholds
{
    float fMinThreshold;
    float fMaxThreshold;
};

extern PriorityThresholds DAT_14379b4b0[DETECTION_PRIORITY_COUNT];
extern DetectionManager* DAT_145ad4930;

// src: PC_PDB_2019 0x140f5dbc0
void ActorKnowledge::UpdateDetectionListeners()
{
    bool binvalid = false;

    if (ListenerArray.size == 0) return;

    AutoMemContext memContext(MC_AI_PROCESS, false, __FILE__, __LINE__);
    DETECTION_PRIORITY ehighestPriority = DETECTION_PRIORITY_NONE;
    NiPointer<ActorKnowledge> spthis(this);
    binvalid = QFlag(INVALID);
    BSAutoLock<BSSpinLock> lock(Lock);
    ListenerArray.ConditionalRemove(lambda_9a28fc3d2bfe9d49e552d8df59f24232(spthis, binvalid, this, ehighestPriority), false);

    if (ehighestPriority != DETECTION_PRIORITY_NONE)
    {
        DAT_145ad4930->QueueDetectionRequest(this, AITimeStamp(DAT_145ac7a08 + DAT_14379b4b0[ehighestPriority].fMinThreshold));
    }
}
}   // namespace f4m_140f5dbc0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
