// src/f4staging/f4blk_140020000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140027a80
namespace f4m_140027a80 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 (bound name)
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
// A BSTArray on the heap with room reserved for some items.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct ReservedArray {
    explicit ReservedArray(uint32_t reserve)
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, reserve, sizeof(T));
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A request for a path.  src: PC_PDB_2019 (class name)
class BSPathingRequest;
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer();
    T* pointer;
};

// The running state of one procedure in an actor's package tree.  src: PC_PDB_2019 (class name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
// Names the concrete type of an item.  src: PC_PDB_2019 (class name)
template <class T, class Base>
class BGSTypedItem : public Base {
};

// The state of a stay-away procedure: the distances to keep and the references to avoid.  src: PC_PDB_2019 (class
// name, field names)
class BGSProcedureStayAwayExecState : public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProcedureStayAwayExecState();
    virtual ~BGSProcedureStayAwayExecState();
    BSTSmartPointer<BSPathingRequest> spRequest;
    float fStayAwayDist;
    float fDestinationRadius;
    float fAvoidNodeRadius;
    // Handles (BSPointerHandle<TESObjectREFR>) of the references to avoid.  src: PC_PDB_2019 (field name)
    ReservedArray<uint32_t> AvoidRefsA;
    bool bQuiet;
    bool bFaceTarget;
};

BGSProcedureStayAwayExecState::BGSProcedureStayAwayExecState()
    : fStayAwayDist(512.0f), fDestinationRadius(256.0f), fAvoidNodeRadius(256.0f), AvoidRefsA(4), bQuiet(false),
      bFaceTarget(false)
{
}
}   // namespace f4m_140027a80

// @f4 0x140027b20
namespace f4m_140027b20 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        Clear();
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void Clear()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pObject;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pObject;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() {}
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

struct ObjectRefHandle;

class BGSProcedureStayAwayExecState : public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureStayAwayExecState();

    BSTSmartPointer<BSPathingRequest> spRequest;
    float fStayAwayDist;
    float fDestinationRadius;
    float fAvoidNodeRadius;
    BSTArray<ObjectRefHandle> AvoidRefsA;
    bool bQuiet;
    bool bFaceTarget;
};

// src: PC_PDB_2019 0x140027b20
BGSProcedureStayAwayExecState::~BGSProcedureStayAwayExecState()
{
    AvoidRefsA.Clear();
}
}   // namespace f4m_140027b20
