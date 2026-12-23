// src/f4staging/f4blk_142510000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x142519130
namespace f4m_142519130 {
struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

class IMovementParameters : public BSIntrusiveRefCounted
{
public:
    virtual ~IMovementParameters();
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = aRhs.pPtr;
            if (pNew)
                RefManager::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* pPtr;
};

template <class T>
struct WeightedModifier
{
    WeightedModifier() : fWeight(0.0f) {}
    float fWeight;   // name guessed
    T Modifier;      // name guessed
};

template <class T>
class WeightedModifierVisitor
{
public:
    virtual ~WeightedModifierVisitor();
    virtual bool GetFirst(WeightedModifier<T>& arModifier) = 0;
    virtual bool GetNext(WeightedModifier<T>& arModifier) = 0;
};

template <class T>
class MovementArbitrationScheme
{
};

template <class T>
class MovementArbitrationMaxWeight : public MovementArbitrationScheme<T>
{
public:
    static bool DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue);
};

// src: PC_PDB_2019 0x142519130
template <>
bool MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> >::DoArbitrate(
    WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> >& arVisitor,
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& arRetValue)
{
    bool bResult = false;
    WeightedModifier<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> > modifier;
    if (arVisitor.GetFirst(modifier)) {
        arRetValue = modifier.Modifier;
        float fMaxWeight = modifier.fWeight;
        while (arVisitor.GetNext(modifier)) {
            if (modifier.fWeight > fMaxWeight) {
                fMaxWeight = modifier.fWeight;
                arRetValue = modifier.Modifier;
            }
        }
        bResult = fMaxWeight > 0.0f;
    }
    return bResult;
}
}   // namespace f4m_142519130

// @f4 0x142519a90
namespace f4m_142519a90 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct ChildList;
void FUN_141b10fd0(ChildList* list);
void FUN_141b10d00(void* base);

// A heap-allocated BSTArray with a trailing counter.  src: modding community (BSTArray)
struct ChildList {
    ChildList() {
        FUN_141b10fd0(this);
        FUN_141b10d00(&size);
        count = 0;
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
    uint32_t count;
    uint32_t unk1c;
};

struct ChildOwner;
void FUN_142519b10(ChildOwner* owner, ChildList* list);

// Creates a child list and registers it with owner.
ChildList* FUN_142519a90(ChildOwner* owner) {
    void* memory = GetMemoryManager().Allocate(sizeof(ChildList), 0, false);
    ChildList* list = memory ? new (memory) ChildList() : 0;
    FUN_142519b10(owner, list);
    return list;
}
}   // namespace f4m_142519a90
