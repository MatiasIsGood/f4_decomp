// src/f4staging/f4blk_1424e0000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>

// @f4 0x1424ec480
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424ec480 {
#define BSTARRAY_SPECIAL_MEMBERS

class MovementAgent;
class MovementArbiter;
struct IMovementInterface;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerOutputDataLargeDelta;
struct MovementTweenerOutputData;

// src: PC_PDB_2019, controller base layout
struct BSIntrusiveRefCounted {
protected:
    BSIntrusiveRefCounted() : refCount(0) {}

private:
    unsigned int refCount;  // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019, controller base and registration methods
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface() {}
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const = 0;
    virtual void UnregisterInterface(const BSFixedString& name) = 0;
};

// src: PC_PDB_2019, inline-capacity controller arrays
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
protected:
    BSTSmallArrayHeapAllocator() : capacity(kInlineStorage) {}

private:
    enum { kInlineStorage = 1u << 31 };

    unsigned int capacity;  // src: reasoned name for capacity with the inline-storage flag
    union {
        void* heapStorage;
        typename std::aligned_storage<InlineBytes, __alignof(void*)>::type inlineStorage;
    };
};

template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase {};

template <class T, unsigned int Capacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};

// src: PC_PDB_2019, controller interface table
template <class Key, class Value>
struct BSTTuple {
    Key first;
    Value second;
};

// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    volatile uint64_t lockState;  // src: reasoned name for the packed lock state
};

// src: PC_PDB_2019, controller data tracker field and singleton
class IMovementControllerDataTracker {
public:
    virtual ~IMovementControllerDataTracker();
};

class MovementControllerNullDataTracker : public IMovementControllerDataTracker {};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();  // src: PC_PDB_2019 0x1424f2bd0
};

// src: PC_PDB_2019, controller layout and virtual methods
class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted {
public:
    MovementControllerAI(unsigned int aMyID);
    virtual ~MovementControllerAI();
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;
    virtual void UnregisterInterface(const BSFixedString& name);
    virtual void UpdateSmallDelta(float delta, MovementHandlerOutputDataSmallDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);
    virtual void UpdateLargeDelta(float delta, MovementHandlerOutputDataLargeDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);

private:
    class ActiveArbiterSmartPtr {
        MovementArbiter* arbiter;
    };

    class ActiveAgentSmartPtr {
        MovementAgent* agent;
    };

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
    BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface*>, 11> Interfaces;
    BSReadWriteLock InterfacesLock;
    unsigned int MyID;
    IMovementControllerDataTracker* pDataTracker;
};

// src: PC_PDB_2019 0x1424ec480
MovementControllerAI::MovementControllerAI(unsigned int aMyID)
    : InterfacesLock(BSReadWriteLock()),
      MyID(aMyID),
      pDataTracker(&BSTSingletonImplicit<MovementControllerNullDataTracker>::QInstance())
{
}
}   // namespace f4m_1424ec480
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
