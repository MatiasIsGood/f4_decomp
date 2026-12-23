// src/f4staging/f4blk_1424e0000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include "IMovementState.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"

// @f4 0x1424ed550
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424ed550 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1424ed550 (function name, parameter name)
// src: PDB 1.10.155 (class, member and local names, layouts, prototypes)


namespace BSContainer {
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

template <class TFirstElement, class TSecondElement>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& other) : First(other.First), Second(other.Second) {}
    BSTTuple& operator=(const BSTTuple& other)
    {
        First = other.First;
        Second = other.Second;
        return *this;
    }

    TFirstElement First;
    TSecondElement Second;
};

// src: PDB 1.10.155 (class template: the pointer, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    const T* pCurrent;
};

// A private stand-in for the scrap array until include/ has the full template; the base and allocator are the shared ones.
template <class ElementType, class AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int count)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, count, sizeof(ElementType));
    }
    ~BSTArray()
    {
        if (AllocatorType::QBuffer())
        {
            AllocatorType::Deallocate();
            BSTArrayBase::size = 0;
        }
    }

    unsigned int QSize() const { return BSTArrayBase::size; }
    unsigned int QAllocSize() const { return AllocatorType::QAllocSize(); }
    bool InitialReserve(unsigned int count)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<AllocatorType>(this), count, sizeof(ElementType));
    }
    bool SetAllocSize(unsigned int newCapacity)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<AllocatorType>(this), QAllocSize(), newCapacity, sizeof(ElementType));
    }
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(ElementType));
    }
    unsigned int Add(const ElementType& item)
    {
        unsigned int index = AddUninitialized();
        if (index != -1)
        {
            ElementType* destinationItem = &(*this)[index];
            if (destinationItem)
                *destinationItem = item;
        }
        return index;
    }
     template <class OtherElementType, class OtherAllocatorType>
    bool AppendTo(BSTArray<OtherElementType, OtherAllocatorType>& destination) const; 
    BSTArrayConstIterator<ElementType> begin() const { return BSTArrayConstIterator<ElementType>(QSize() == 0 ? 0 : (const ElementType*)AllocatorType::data); }
    BSTArrayConstIterator<ElementType> end() const { return BSTArrayConstIterator<ElementType>(QSize() == 0 ? 0 : (const ElementType*)AllocatorType::data + QSize()); }
    ElementType& operator[](unsigned int index) { return ((ElementType*)AllocatorType::QBuffer())[index]; }
    const ElementType& operator[](unsigned int index) const { return ((const ElementType*)AllocatorType::data)[index]; }
};

template <class ElementType>
class BSScrapArray : public BSTArray<ElementType, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int count) : BSTArray<ElementType, BSScrapArrayAllocator>(count) {}
};

// A private stand-in for the small-array heap block until include/ has its accessors; layouts from the PDB member offsets.
// src: PDB 1.10.155 (member offsets)
template <int ByteCount>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return isLocal ? (void*)inlineBuffer : heapBuffer; }
    const void* QBuffer() const { return isLocal ? (const void*)inlineBuffer : (const void*)heapBuffer; }

    unsigned int allocSize : 31; // the capacity and the in-place flag share the first word (the flag is its top bit)
    unsigned int isLocal : 1;
    unsigned int unknown004;
    union
    {
        unsigned char inlineBuffer[ByteCount];
        void* heapBuffer;
    };
};

template <class ElementType, unsigned int ElementCount>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>, public BSTArrayBase
{
public:
    BSTSmallArray() {}
    unsigned int QSize() const { return BSTArrayBase::size; }
    ElementType& operator[](unsigned int index) { return ((ElementType*)BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>::QBuffer())[index]; }
    const ElementType& operator[](unsigned int index) const { return ((const ElementType*)BSTSmallArrayHeapAllocator<ElementCount * sizeof(ElementType)>::QBuffer())[index]; }
};

class IMovementControllerRegisterInterface;
class MovementControllerAI;

// A private stand-in until include/ has it; the buffer, cursor and size are read from the description elements in the game copy.
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead() {}
};

class BSPathingStreamSimpleBufferRead : public BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamSimpleBufferRead() {}
    BSPathingStreamSimpleBufferRead(const void* buffer, unsigned int size) : pBuffer(buffer), pCurrent(buffer), uiSize(size) {}

    const void* pBuffer;
    const void* pCurrent;
    unsigned int uiSize;
    unsigned int unknown01c;
};

// The description of one arbiter or agent in the set to activate; layout from the offsets this function touches, otherwise unproven.
struct MovementControllerActiveSetDescription
{
    struct Description
    {
        BSFixedString name;
        BSFixedString interfaceName;
        const void* buffer;
        unsigned int size;
        unsigned int unknown01c;
    };

    BSTSmallArray<Description, 8> Arbiters;
    BSTSmallArray<Description, 32> Agents;
};

class MovementArbiter;
class MovementAgent;

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
};

class IMovementControllerDataTracker;

// src: PC_PDB_2019 (bases and member offsets)
class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted
{
public:
    class ActiveArbiterSmartPtr
    {
    public:
        ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& other);
        ~ActiveArbiterSmartPtr();
        MovementArbiter* operator->();

        MovementArbiter* pPtr;
    };

    class ActiveAgentSmartPtr
    {
    public:
        ActiveAgentSmartPtr(const ActiveAgentSmartPtr& other);
        ~ActiveAgentSmartPtr();
        MovementAgent* operator->();

        MovementAgent* pPtr;
    };

    struct KillAgentFunctor
    {
        KillAgentFunctor(MovementControllerAI& movementController, const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersActiveInDescription)
            : rMovementController(movementController), rArbitersActiveInDescription(arbitersActiveInDescription)
        {
        }
        BSContainer::ForEachResult operator()(ActiveAgentSmartPtr& agent);

        MovementControllerAI& rMovementController;
        const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& rArbitersActiveInDescription;
    };

    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString& name, IMovementInterface& movementInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& name);
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;

private:
    bool BuildDescriptionDeltas(const MovementControllerActiveSetDescription& setDescription, BSScrapArray<unsigned int>& arbitersActiveNotInDescription, BSScrapArray<unsigned int>& agentsActiveNotInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersActiveInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& agentsActiveInDescription, BSScrapArray<unsigned int>& arbitersNotActiveNotInDescription, BSScrapArray<unsigned int>& agentsNotActiveNotInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& arbitersNotActiveInDescription, BSScrapArray<BSTTuple<unsigned int, unsigned int>>& agentsNotActiveInDescription);
    static BSContainer::ForEachResult KillArbiter(ActiveArbiterSmartPtr& arbiter);

public:
    bool ActivateSet(const MovementControllerActiveSetDescription& arSetDescription);

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;                          // 0x10
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;                              // 0x30
    BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface*>, 11> Interfaces;   // 0x48
    BSReadWriteLock InterfacesLock;                                               // 0x108
    unsigned int MyID;                                                            // 0x110
    IMovementControllerDataTracker* pDataTracker;                                 // 0x118
};

// A private stand-in until include/ has it; only the slots this function calls and the fields it touches are declared.
class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual void unknown008();
    virtual const BSFixedString& GetArbiterType() const;
    virtual void unknown018();
    virtual void RegisterWithController(IMovementControllerRegisterInterface& movementController);
    virtual void unknown028();
    virtual void unknown030();
    virtual void Init(BSPathingStreamRead& initStream);
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void AddAgent(MovementControllerAI::ActiveAgentSmartPtr& agent);

    long refCount;
    unsigned int unknown00c;
    const IMovementState* pMovementState;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual void unknown010();
    virtual void unknown018();
    virtual void RegisterWithController(IMovementControllerRegisterInterface& movementController);
    virtual void unknown028();
    virtual void unknown030();
    virtual void Init(BSPathingStreamRead& initStream);

    long refCount;
    unsigned int unknown00c;
    const IMovementState* pMovementState;
};

MovementControllerAI::ActiveArbiterSmartPtr::ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& other)
{
    pPtr = (MovementArbiter*)((unsigned __int64)other.pPtr & ~(unsigned __int64)1);
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
}

MovementControllerAI::ActiveArbiterSmartPtr::~ActiveArbiterSmartPtr()
{
    MovementArbiter* pObject = pPtr; // Q14: the pointer read once, so the release tests it once
    if (pObject)
    {
        if (_InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
}

MovementArbiter* MovementControllerAI::ActiveArbiterSmartPtr::operator->()
{
    return (MovementArbiter*)((unsigned __int64)pPtr & ~(unsigned __int64)1);
}

MovementControllerAI::ActiveAgentSmartPtr::ActiveAgentSmartPtr(const ActiveAgentSmartPtr& other)
{
    pPtr = (MovementAgent*)((unsigned __int64)other.pPtr & ~(unsigned __int64)1);
    if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
}

MovementControllerAI::ActiveAgentSmartPtr::~ActiveAgentSmartPtr()
{
    MovementAgent* pObject = pPtr; // Q14: the pointer read once, so the release tests it once
    if (pObject)
    {
        if (_InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
}

MovementAgent* MovementControllerAI::ActiveAgentSmartPtr::operator->()
{
    return (MovementAgent*)((unsigned __int64)pPtr & ~(unsigned __int64)1);
}

unsigned int FUN_1424f2190(unsigned int index); // `anonymous namespace'::ArrayIndexMapping (src: PDB 1.10.155)
unsigned int FUN_1424f3200(const BSTTuple<unsigned int, unsigned int>& tuple); // `anonymous namespace'::TupleFirstIndexMapping (src: PDB 1.10.155)
BSContainer::ForEachResult FUN_1424ef2b0(MovementControllerAI::ActiveArbiterSmartPtr& arbiter); // MovementControllerAI::Activate<MovementControllerAI::ActiveArbiterSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult FUN_1424ef290(MovementControllerAI::ActiveAgentSmartPtr& agent); // MovementControllerAI::Activate<MovementControllerAI::ActiveAgentSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult FUN_1424f02a0(MovementControllerAI::ActiveArbiterSmartPtr& arbiter); // MovementControllerAI::SetActive<MovementControllerAI::ActiveArbiterSmartPtr> (src: PDB 1.10.155)
BSContainer::ForEachResult FUN_1424f0290(MovementControllerAI::ActiveAgentSmartPtr& agent); // MovementControllerAI::SetActive<MovementControllerAI::ActiveAgentSmartPtr> (src: PDB 1.10.155)

extern char DAT_142ca0304[];
extern char DAT_142c55330[];

// src: PC_PDB_2019 0x1424ed550
bool MovementControllerAI::ActivateSet(const MovementControllerActiveSetDescription& arSetDescription)
{
    unsigned int i; // the loop index shared by the function's loops (measured against per-loop indices: same length, fewer differing instructions)
    BSScrapArray<unsigned int> arbitersActiveNotInDescription(spArbitersA.QSize());
    BSScrapArray<unsigned int> agentsActiveNotInDescription(spAgentsA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> arbitersActiveInDescription(spArbitersA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> agentsActiveInDescription(spAgentsA.QSize());
    BSScrapArray<unsigned int> arbitersNotActiveNotInDescription(spArbitersA.QSize());
    BSScrapArray<unsigned int> agentsNotActiveNotInDescription(spAgentsA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> arbitersNotActiveInDescription(spArbitersA.QSize());
    BSScrapArray<BSTTuple<unsigned int, unsigned int>> agentsNotActiveInDescription(spAgentsA.QSize());

    bool result = BuildDescriptionDeltas(arSetDescription, arbitersActiveNotInDescription, agentsActiveNotInDescription, arbitersActiveInDescription, agentsActiveInDescription, arbitersNotActiveNotInDescription, agentsNotActiveNotInDescription, arbitersNotActiveInDescription, agentsNotActiveInDescription); // Q14: the delta-build result, kept for the bytes (the PDB lists no such local)
    if (result)
    {
        {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersActiveNotInDescription.QSize() && r == BSContainer::Continue)
            {
                r = KillArbiter(spArbitersA[FUN_1424f2190(arbitersActiveNotInDescription[i])]);
                ++i;
            }
        }

        KillAgentFunctor killAgents(*this, arbitersActiveInDescription);
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsActiveNotInDescription.QSize() && r == BSContainer::Continue)
            {
                r = killAgents(spAgentsA[FUN_1424f2190(agentsActiveNotInDescription[i])]);
                ++i;
            }
        }  

        for (i = 0; i < arbitersNotActiveInDescription.QSize(); ++i)
            spArbitersA[FUN_1424f3200(arbitersNotActiveInDescription[i])]->RegisterWithController(*this); 
        {
            const BSScrapArray<BSTTuple<unsigned int, unsigned int>>& rNA = agentsNotActiveInDescription;
            for (i = 0; i < rNA.QSize(); ++i)
                spAgentsA[FUN_1424f3200(rNA[i])]->RegisterWithController(*this);
        }

        BSScrapArray<BSTTuple<unsigned int, unsigned int>> allArbitersInDescription(arSetDescription.Arbiters.QSize());
        arbitersNotActiveInDescription.AppendTo(allArbitersInDescription);
        arbitersActiveInDescription.AppendTo(allArbitersInDescription);  
        for (i = 0; i < allArbitersInDescription.QSize(); ++i)
        {
            // Q14: the element read through the buffer member (the offset is the first address operand)
            if (IMovementInterface* interface = GetInterface(arSetDescription.Arbiters[static_cast<BSTTuple<unsigned int, unsigned int>*>(allArbitersInDescription.data)[i].Second].interfaceName))
                spArbitersA[static_cast<BSTTuple<unsigned int, unsigned int>*>(allArbitersInDescription.data)[i].First]->pMovementState = static_cast<const IMovementState*>(interface);  
        }

        BSScrapArray<BSTTuple<unsigned int, unsigned int>> allAgentsInDescription(arSetDescription.Agents.QSize());
        // Q14: the agents' two appends are the array's append written out in place (the game inlines them here and
        // calls the out-of-line AppendTo for the arbiters above).
         {
            unsigned int needed = allAgentsInDescription.QSize() + agentsNotActiveInDescription.QSize();
            if (!(allAgentsInDescription.QAllocSize() < needed && !allAgentsInDescription.SetAllocSize(needed)))
            {
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> item = agentsNotActiveInDescription.begin();
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> last = agentsNotActiveInDescription.end();
                for (; item != last; ++item)
                    allAgentsInDescription.Add(*item);
            }
        }
        {
            unsigned int needed = agentsActiveInDescription.QSize() + allAgentsInDescription.QSize();
            if (!(allAgentsInDescription.QAllocSize() < needed && !allAgentsInDescription.SetAllocSize(needed)))
            {
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> item = agentsActiveInDescription.begin();
                BSTArrayConstIterator<BSTTuple<unsigned int, unsigned int>> last = agentsActiveInDescription.end();
                for (; item != last; ++item)
                    allAgentsInDescription.Add(*item);
            }
        }
        for (i = 0; i < allAgentsInDescription.QSize(); ++i)
        {
            if (IMovementInterface* interface = GetInterface(arSetDescription.Agents[allAgentsInDescription[i].Second].interfaceName))
                spAgentsA[allAgentsInDescription[i].First]->pMovementState = static_cast<const IMovementState*>(interface);  
        }

 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = FUN_1424ef2b0(spArbitersA[FUN_1424f3200(arbitersNotActiveInDescription[i])]);
                ++i;
            }
        }  
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = FUN_1424ef290(spAgentsA[FUN_1424f3200(agentsNotActiveInDescription[i])]);
                ++i;
            }
        }  

        for (i = 0; i < agentsActiveInDescription.QSize(); ++i)
        {
            unsigned int idx = FUN_1424f3200(agentsActiveInDescription[i]);
            BSTSmallArray<ActiveAgentSmartPtr, 1>* pA; if (idx & 1) pA = &spAgentsA; else pA = &spAgentsA;
            ActiveAgentSmartPtr agent((*pA)[idx]);
            for (unsigned int j = 0; j < arbitersNotActiveInDescription.QSize(); ++j)
                spArbitersA[FUN_1424f3200(arbitersNotActiveInDescription[j])]->AddAgent(agent);
        }

        for (i = 0; i < agentsNotActiveInDescription.QSize(); ++i)
        {
            unsigned int idx = FUN_1424f3200(agentsNotActiveInDescription[i]);
            BSTSmallArray<ActiveAgentSmartPtr, 1>* pA; if (idx & 1) pA = &spAgentsA; else pA = &spAgentsA;
            ActiveAgentSmartPtr agent((*pA)[idx]);
            for (unsigned int j = 0; j < allArbitersInDescription.QSize(); ++j)
                spArbitersA[FUN_1424f3200(allArbitersInDescription[j])]->AddAgent(agent);
        }

        for (i = 0; i < allArbitersInDescription.QSize(); ++i)
        {
            BSPathingStreamSimpleBufferRead initStream(arSetDescription.Arbiters[allArbitersInDescription[i].Second].buffer, arSetDescription.Arbiters[allArbitersInDescription[i].Second].size);
            spArbitersA[allArbitersInDescription[i].First]->Init(initStream);
        }
        for (i = 0; i < allAgentsInDescription.QSize(); ++i)
        {
            BSPathingStreamSimpleBufferRead initStream(arSetDescription.Agents[allAgentsInDescription[i].Second].buffer, arSetDescription.Agents[allAgentsInDescription[i].Second].size);
            spAgentsA[allAgentsInDescription[i].First]->Init(initStream);
        }

 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < arbitersNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = FUN_1424f02a0(spArbitersA[FUN_1424f3200(arbitersNotActiveInDescription[i])]);
                ++i;
            }
        }  
 {
            BSContainer::ForEachResult r = BSContainer::Continue;
            i = 0;
            while (i < agentsNotActiveInDescription.QSize() && r == BSContainer::Continue)
            {
                r = FUN_1424f0290(spAgentsA[FUN_1424f3200(agentsNotActiveInDescription[i])]);
                ++i;
            }
        }  
    }
    else
    {
        char loadedList[260];
        loadedList[0] = '\0';
        for (i = 0; i < spArbitersA.QSize(); ++i)
        {
            strcat_s(loadedList, sizeof(loadedList), DAT_142ca0304);
            strcat_s(loadedList, sizeof(loadedList), spArbitersA[i]->GetArbiterType().QString());
            strcat_s(loadedList, sizeof(loadedList), DAT_142c55330);
        }
        for (i = 0; i < spAgentsA.QSize(); ++i)
        {
            strcat_s(loadedList, sizeof(loadedList), DAT_142ca0304);
            strcat_s(loadedList, sizeof(loadedList), spAgentsA[i]->GetAgentType().QString());
            strcat_s(loadedList, sizeof(loadedList), DAT_142c55330);
        }

        char setDescriptionList[260];
        setDescriptionList[0] = '\0';
        for (i = 0; i < arSetDescription.Arbiters.QSize(); ++i)
        {
            strcat_s(setDescriptionList, sizeof(setDescriptionList), DAT_142ca0304);
            strcat_s(setDescriptionList, sizeof(setDescriptionList), arSetDescription.Arbiters[i].name.QString());
            strcat_s(setDescriptionList, sizeof(setDescriptionList), DAT_142c55330);
        }
        for (i = 0; i < arSetDescription.Agents.QSize(); ++i)
        {
            strcat_s(setDescriptionList, sizeof(setDescriptionList), DAT_142ca0304);
            strcat_s(setDescriptionList, sizeof(setDescriptionList), arSetDescription.Agents[i].name.QString());
            strcat_s(setDescriptionList, sizeof(setDescriptionList), DAT_142c55330);
        }
    }
    return result;
}
}   // namespace f4m_1424ed550
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
