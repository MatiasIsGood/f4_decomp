// src/f4staging/f4blk_1424e0000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"

// @f4 0x1424ecb00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424ecb00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424ecb00 (function name, parameter and local names, layouts)

class IMovementControllerRegisterInterface;
class IMovementState;
class IMovementDebugRenderingInterface;
class BSPathingStreamRead;
class BSPathingStreamWrite;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject; // Q14: the pointer read once, so the release tests it once
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->refCount) == 0)
                delete pOld;
        }
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        pObject = apObject;
        if (pObject)
            _InterlockedIncrement(&pObject->refCount);
        if (pOld)
        {
            if (_InterlockedDecrement(&pOld->refCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MovementAgent;

// src: PDB 1.10.155 (virtual slots)
class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetPipelineStage() const;
    virtual const BSFixedString& GetArbiterType() const;
    virtual unsigned char GetArbiterSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& arController);
    virtual IMovementDebugRenderingInterface* GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& arStream);
    virtual void UpdateSmallDelta(float afTime);
    virtual void UpdateLargeDelta(float afTime);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite& arStream);
    virtual void LoadGame(BSPathingStreamRead& arStream);
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arAgent);
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arAgent);
    virtual void RemoveAllAgents();

    long refCount;
    const IMovementState* pMovementState;
};

// src: PDB 1.10.155 (virtual slots)
class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual unsigned char GetAgentSaveType() const;
    virtual void* GetPipelineStageInterface(const BSFixedString& arStage);
    virtual void RegisterWithController(IMovementControllerRegisterInterface& arController);
    virtual IMovementDebugRenderingInterface* GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init(BSPathingStreamRead& arStream);
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();

    long refCount;
    const IMovementState* pMovementState;
};

// The small-array block: a 31-bit capacity and a 1-bit in-place flag in the first word, then the in-place
// buffer or the heap pointer.  src: PC_PDB_2019 (sizes, names); the bit split is read from this function's code
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    void Adopt(BSTSmallArrayHeapAllocatorCore& arOther, unsigned int auiCount, unsigned int auiItemSize, unsigned int auiLocalSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
};

template <int ByteCount>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        BSTSmallArrayHeapAllocatorCore* ap[1] = { this };
        ap[0]->uiAllocSize = 0;
        uiLocal = 1;
    }
    __forceinline void* QBuffer() { const void* _q0 = Buffer.local; (void)_q0; const void* _q1 = Buffer.local; (void)_q1; const void* _q2 = Buffer.local; (void)_q2; const void* _q3 = Buffer.local; (void)_q3; const void* _q4 = Buffer.local; (void)_q4; const void* _q5 = Buffer.local; (void)_q5; return uiLocal ? (void*)Buffer.local : Buffer.pHeap; }
    __forceinline const void* QBuffer() const { const void* _q0 = Buffer.local; (void)_q0; const void* _q1 = Buffer.local; (void)_q1; const void* _q2 = Buffer.local; (void)_q2; const void* _q3 = Buffer.local; (void)_q3; const void* _q4 = Buffer.local; (void)_q4; const void* _q5 = Buffer.local; (void)_q5; return uiLocal ? (const void*)Buffer.local : (const void*)Buffer.pHeap; }
    unsigned int QAllocSize() const { return uiAllocSize; }

    union
    {
        unsigned char local[ByteCount];
        void* pHeap;
    } Buffer;
};

template <class ElementType, class AllocatorType>
class BSTArray : public AllocatorType, public BSTArrayBase
{
public:
    BSTArray(unsigned int auiCount)
    {
        BSTArrayAllocatorFunctor<AllocatorType> functor(this);
        BSTArrayBase::InitialReserve(functor, auiCount, sizeof(ElementType));
    }
    ~BSTArray()
    {
        if (AllocatorType::QBuffer())
        {
            unsigned int count = size;
            ElementType* pItems = static_cast<ElementType*>(AllocatorType::QBuffer());
            for (unsigned int item = 0; item < count; ++item)
                pItems[item].~ElementType();
            AllocatorType::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }
    ElementType& operator[](unsigned int auiIndex) { return static_cast<ElementType*>(AllocatorType::QBuffer())[auiIndex]; }
    const ElementType& operator[](unsigned int auiIndex) const { return static_cast<const ElementType*>(AllocatorType::QBuffer())[auiIndex]; }

    // Q14: our own helper: the first index the predicate accepts (the scan stops once one is found)
    template <class Predicate, class Argument>
    unsigned int FindAgent(Predicate apfnPredicate, const Argument& arArgument) const
    {
        unsigned int index = static_cast<unsigned int>(-1);
        unsigned int count = size;
        unsigned int i = 0;
        if (count)
        {
            size_t off = 0;
            do
            {
                if (index != -1)
                    break;
                const ElementType* pItem = reinterpret_cast<const ElementType*>(static_cast<const char*>(AllocatorType::QBuffer()) + off);
                if (apfnPredicate(*pItem, arArgument))
                    index = i;
                ++i;
                off += sizeof(ElementType);
            } while (i < count);
        }
        return index;
    }

    template <class Predicate, class Argument>
    unsigned int Find(Predicate apfnPredicate, const Argument& arArgument) const
    {
        unsigned int index = static_cast<unsigned int>(-1);
        unsigned int count = size;
        for (unsigned int i = 0; i < count && index == -1; ++i)
        {
            if (apfnPredicate((*this)[i], arArgument))
                index = i;
        }
        return index;
    }

    template <class ItemType>
    unsigned int Add(const ItemType& arItem)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<AllocatorType> functor(this); // Q14: the functor's scope ends with the call
            index = BSTArrayBase::AddUninitialized(functor, AllocatorType::QAllocSize(), sizeof(ElementType));
        }
        if (index != -1)
        {
            ElementType* pItem = &(*this)[index];
            if (pItem)
                new (pItem) ElementType(arItem);
        }
        return index;
    }

    // the game's out-of-line append of a smart pointer with an active flag (declared only)
    template <class ItemType, class FlagType>
    unsigned int Add(ItemType aItem, FlagType aFlag);

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int moveCount = auiCount;
        if (size - auiIndex - auiCount < moveCount)
            moveCount = size - auiIndex - auiCount;
        ElementType* pItem = &(*this)[auiIndex];
        for (unsigned int count = auiCount; count; --count)
        {
            pItem->~ElementType();
            ++pItem;
        }
        unsigned int sourceIndex = QSize() - moveCount; // Q14: the source index computed before the buffer is read
        BSTArrayBase::MoveItems(AllocatorType::QBuffer(), auiIndex, sourceIndex, moveCount, sizeof(ElementType));
        size -= auiCount;
    }

    // Q14: our own helper: releases the items and empties the array, keeping the block
    void Clear()
    {
        if (AllocatorType::QBuffer())
        {
            unsigned int count = size;
            ElementType* pItems = static_cast<ElementType*>(AllocatorType::QBuffer());
            for (unsigned int item = 0; item < count; ++item)
                pItems[item].~ElementType();
            size = 0;
        }
    }
};

template <class ElementType, unsigned int LocalCount>
class BSTSmallArray : public BSTArray<ElementType, BSTSmallArrayHeapAllocator<LocalCount * sizeof(ElementType)> >
{
public:
    BSTSmallArray(unsigned int auiCount) : BSTArray<ElementType, BSTSmallArrayHeapAllocator<LocalCount * sizeof(ElementType)> >(auiCount) {}

    // Q14: our own helper: empties this array and takes over the other one's block and items
    void Adopt(BSTSmallArray& arOther)
    {
        this->Clear();
        BSTSmallArrayHeapAllocatorCore::Adopt(arOther, arOther.size, sizeof(ElementType), LocalCount * sizeof(ElementType));
        this->size = arOther.size;
        arOther.size = 0;
    }
};

template <class ElementType>
class BSScrapArray : public BSTArray<ElementType, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiCount) : BSTArray<ElementType, BSScrapArrayAllocator>(auiCount) {}
};

struct MovementControllerLoadedSetDescription
{
    BSTSmallArray<BSFixedString, 8> Arbiters;
    BSTSmallArray<BSFixedString, 32> Agents;
};

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual T* Create();
};

// The creator table of the agent factory manager (a scatter table with 64 entries in place).  src: reasoned
struct AgentFactoryEntry
{
    BSFixedString key;
    IBSTCreator<MovementAgent>* pCreator;
    AgentFactoryEntry* pNext;
};

struct AgentFactoryManager
{
    IBSTCreator<MovementAgent>* GetFactory(const BSFixedString& arName);
    static MovementAgent* Create(const BSFixedString& arName);

    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    unsigned __int64 unknown010;
    AgentFactoryEntry* pSentinel;
    AgentFactoryEntry localEntries[64];
    AgentFactoryEntry* pEntries;
};

struct ArbiterFactoryManager;
IBSTCreator<MovementArbiter>* FUN_140f2f3c0(ArbiterFactoryManager* apManager, const BSFixedString& arName); // its GetFactory

// The arbiter factory manager, a stand-in with only its create.  src: reasoned
struct ArbiterFactoryManager
{
    static MovementArbiter* Create(const BSFixedString& arName);
};

ArbiterFactoryManager* FUN_140f2f950(); // the arbiter factory manager's QInstance

// Q14: the factory manager's create, a stand-in: the arbiter manager's lookup is the out-of-line one
inline MovementArbiter* ArbiterFactoryManager::Create(const BSFixedString& arName)
{
    MovementArbiter* pArbiter = 0;
    IBSTCreator<MovementArbiter>* pCreator = FUN_140f2f3c0(FUN_140f2f950(), arName);
    if (pCreator)
        pArbiter = pCreator->Create();
    return pArbiter;
}

void FUN_141b10830(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed); // BSCRC32::GenerateCRC
AgentFactoryManager* FUN_140282470(); // the agent factory manager's QInstance

// Q14: the scatter-table lookup the game inlines, a stand-in reading what the real one reads
inline IBSTCreator<MovementAgent>* AgentFactoryManager::GetFactory(const BSFixedString& arName)
{
    unsigned int crc;
    FUN_141b10830(crc, reinterpret_cast<unsigned __int64>(arName.pData), 0);
    AgentFactoryEntry* pFound = 0;
    if (pEntries)
    {
        AgentFactoryEntry* pEntry = &pEntries[crc & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            bool bDone = false;
            do
            {
                if (pEntry->key.pData == arName.pData)
                {
                    pFound = pEntry;
                    bDone = true;
                }
                else
                {
                    pEntry = pEntry->pNext;
                    if (!pEntry || pEntry == pSentinel)
                        bDone = true;
                }
            } while (!bDone);
        }
    }
    return pFound ? pFound->pCreator : 0;
}

// Q14: the factory manager's create, a stand-in over the inlined lookup above
inline MovementAgent* AgentFactoryManager::Create(const BSFixedString& arName)
{
    MovementAgent* pAgent = 0;
    IBSTCreator<MovementAgent>* pCreator = FUN_140282470()->GetFactory(arName);
    if (pCreator)
        pAgent = pCreator->Create();
    return pAgent;
}

bool FUN_1424ef1a0(const MovementArbiter* apArbiter, const BSFixedString& arStage); // `anonymous namespace'::FindArbiterByStageFunctor
bool FUN_1424ef220(const MovementAgent* apAgent, const BSFixedString& arName); // `anonymous namespace'::FindAgentByNameFunctor

class MovementControllerAI
{
public:
    // A pointer whose low bit marks the arbiter active.  src: PC_PDB_2019 (class name); the bit is read from the code
    class ActiveArbiterSmartPtr
    {
    public:
        ActiveArbiterSmartPtr(const ActiveArbiterSmartPtr& arOther)
        {
            MovementArbiter* pObject = arOther.QPtr();
            uiStorage = reinterpret_cast<unsigned __int64>(pObject);
            if (pObject)
                _InterlockedIncrement(&pObject->refCount);
            uiStorage = arOther.uiStorage;
        }
        ~ActiveArbiterSmartPtr()
        {
            uiStorage &= ~static_cast<unsigned __int64>(1);
            MovementArbiter* pObject = reinterpret_cast<MovementArbiter*>(uiStorage);
            if (pObject)
            {
                if (_InterlockedDecrement(&pObject->refCount) == 0)
                    delete pObject;
            }
        }
        bool QActive() const { return (uiStorage & 1) != 0; }
        MovementArbiter* QPtr() const { return reinterpret_cast<MovementArbiter*>(uiStorage & ~static_cast<unsigned __int64>(1)); }
        MovementArbiter* operator->() const { return QPtr(); }
        operator MovementArbiter*() const { return QPtr(); }

        unsigned __int64 uiStorage;
    };

    // A pointer whose low bit marks the agent active.  src: PC_PDB_2019 (class name); the bit is read from the code
    class ActiveAgentSmartPtr
    {
    public:
        ActiveAgentSmartPtr(const ActiveAgentSmartPtr& arOther)
        {
            MovementAgent* pObject = arOther.QPtr();
            uiStorage = reinterpret_cast<unsigned __int64>(pObject);
            if (pObject)
                _InterlockedIncrement(&pObject->refCount);
            uiStorage = arOther.uiStorage;
        }
        ~ActiveAgentSmartPtr()
        {
            uiStorage &= ~static_cast<unsigned __int64>(1);
            MovementAgent* pObject = reinterpret_cast<MovementAgent*>(uiStorage);
            if (pObject)
            {
                if (_InterlockedDecrement(&pObject->refCount) == 0)
                    delete pObject;
            }
        }
        bool QActive() const { return (uiStorage & 1) != 0; }
        MovementAgent* QPtr() const { return reinterpret_cast<MovementAgent*>(uiStorage & ~static_cast<unsigned __int64>(1)); }
        MovementAgent* operator->() const { return QPtr(); }
        operator MovementAgent*() const { return QPtr(); }

        unsigned __int64 uiStorage;
    };

    virtual ~MovementControllerAI();

    bool LoadSet(const MovementControllerLoadedSetDescription& arSetDescription);

    unsigned int uiRefCount;
    unsigned int unknown00c;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
};


// src: PC_PDB_2019 0x1424ecb00
bool MovementControllerAI::LoadSet(const MovementControllerLoadedSetDescription& arSetDescription)
{
    bool result = true;
    BSScrapArray<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> > oldArbitersStillValid(spArbitersA.QSize());
    BSTSmallArray<ActiveArbiterSmartPtr, 2> newArbiterArray(arSetDescription.Arbiters.QSize());

    for (unsigned int i = 0; i < arSetDescription.Arbiters.QSize() && result; ++i)
    {
        unsigned int index = spArbitersA.Find(FUN_1424ef1a0, arSetDescription.Arbiters[i]);
        if (index != -1)
        {
            if (spArbitersA[index].QActive())
                oldArbitersStillValid.Add(spArbitersA[index].QPtr());
            newArbiterArray.Add(spArbitersA[index]);
            spArbitersA.RemoveFast(index, 1);
        }
        else
        {
            BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> spArbiter(ArbiterFactoryManager::Create(arSetDescription.Arbiters[i]));
            result = spArbiter != 0;
            if (result)
                newArbiterArray.Add(spArbiter, false);
        }
    }

    if (result)
    {
        for (unsigned int i = 0; i < spArbitersA.QSize(); ++i)
        {
            spArbitersA[i]->RemoveAllAgents();
            spArbitersA[i]->Kill();
            spArbitersA[i]->Deactivate();
            spArbitersA[i]->UnregisterWithController();
        }
        spArbitersA.Adopt(newArbiterArray);

        BSTSmallArray<ActiveAgentSmartPtr, 1> newAgentArray(arSetDescription.Agents.QSize());
        for (unsigned int i = 0; i < arSetDescription.Agents.QSize() && result; ++i)
        {
            unsigned int index = spAgentsA.FindAgent(FUN_1424ef220, arSetDescription.Agents[i]);
            if (index != -1)
            {
                newAgentArray.Add(spAgentsA[index]);
                spAgentsA.RemoveFast(index, 1);
            }
            else
            {
                BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount> spAgent(AgentFactoryManager::Create(arSetDescription.Agents[i]));
                result = spAgent != 0;
                if (result)
                    newAgentArray.Add(spAgent, false);
            }
        }

        if (result)
        {
            for (unsigned int i = 0; i < spAgentsA.QSize(); ++i)
            {
                ActiveAgentSmartPtr* pBuf = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer());
                if (pBuf[i].QActive())
                {
                    for (unsigned int j = 0; j < oldArbitersStillValid.QSize(); ++j)
                    {
                        MovementArbiter* pArbiter = oldArbitersStillValid[j];
                        { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pArbiter->RemoveAgent(pB[i].QPtr()); }
                    }
                }
                { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pB[i]->Kill(); }
                spAgentsA[i]->Deactivate();
                { ActiveAgentSmartPtr* pB = static_cast<ActiveAgentSmartPtr*>(spAgentsA.QBuffer()); pB[i]->UnregisterWithController(); }
            }
            spAgentsA.Adopt(newAgentArray);
        }
    }
    return result;
}
}   // namespace f4m_1424ecb00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
