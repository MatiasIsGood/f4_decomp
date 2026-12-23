// src/f4staging/f4blk_141b20000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141b22690
namespace f4m_141b22690 {
// src: PC_PDB_2019 0x141b22690
// Lambda in BSDevices/BSInputEnableManager.cpp mapping a user-event flag to its name.

class BSFixedString
{
public:
	BSFixedString(const char* apString);
	~BSFixedString();
	BSFixedString& operator=(const BSFixedString& arString);
	BSFixedString& operator=(const char* apString);

	const char* pData;
};

struct FlagReferenceC
{
	unsigned int uiFlag;
	const char*  pName;
};

extern const FlagReferenceC DAT_142e0b550[11];   // kFlagReferenceMapC
extern BSFixedString DAT_145b5bda8;                // sUnknownFlagC, runtime-initialized
extern unsigned int DAT_145b5bdb0;                 // its init guard, runtime-initialized
void __cdecl FUN_142bfd410();                      // destroys sUnknownFlagC

struct FUN_141b22690
{
	bool operator()(unsigned int auiFlag, BSFixedString& arName) const;
};

bool FUN_141b22690::operator()(unsigned int auiFlag, BSFixedString& arName) const
{
	if (!(DAT_145b5bdb0 & 1)) {
		DAT_145b5bdb0 |= 1;
		new (&DAT_145b5bda8) BSFixedString("<UNKNOWN>");
		atexit(FUN_142bfd410);
	}
	arName = DAT_145b5bda8;
	bool bFound = false;
	unsigned int i = 0;
	do {
		if (i >= 11)
			break;
		bFound = DAT_142e0b550[i].uiFlag == auiFlag;
		if (bFound)
			arName = DAT_142e0b550[i].pName;
		++i;
	} while (!bFound);
	return bFound;
}
}   // namespace f4m_141b22690

// @f4 0x141b22df0
namespace f4m_141b22df0 {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };   // src: PC_PDB_2019 BSContainer::ForEachResult (enumerator names src: reasoned; 1 keeps going)
}

class BSInputEnableLayer;

template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSInputEnableManager (layout not needed here)
class BSInputEnableManager
{
private:
    void LayerFreed(unsigned int auiLayerID);   // src: PC_PDB_2019 BSInputEnableManager::LayerFreed (private; parameter name src: reasoned)

    friend struct BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer>;
};

// BSTSingletonSDM<BSInputEnableManager> instance pointer (pinstanceS)
extern BSInputEnableManager* DAT_1458d0780;

// src: PC_PDB_2019 BSInputEnableLayer
class BSInputEnableLayer
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiLayerID;    // 0x0
    unsigned int uiRefCount;   // 0x4
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount (bodies from the disassembly)
template <>
struct BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer>
{
    static __forceinline void Acquire(BSInputEnableLayer* apObject) { _InterlockedIncrement((long*)&apObject->uiRefCount); }   // Q14: inlined in the game
    static __forceinline void Release(BSInputEnableLayer* apObject)   // Q14: inlined in the game, too big for the default inliner here
    {
        const long lCount = _InterlockedDecrement((long*)&apObject->uiRefCount);   // src: reasoned (local name)
        if (lCount == 1)
            DAT_1458d0780->LayerFreed(apObject->uiLayerID);
        else if (lCount == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 BSTSmartPointer (members src: reasoned)
template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // Q14: inlined in the game
    {
        if (arRHS.pObject != pObject) {   // Q14: the test before the old pointer is read keeps the functor in rdi and the end in rsi
            T0* pOld = pObject;           // src: reasoned (local name)
            T0* pNew = arRHS.pObject;     // src: reasoned (local name)
            if (pNew)
                T1<T0>::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                T1<T0>::Release(pOld);
        }
        return *this;
    }
    T0* get() const { return pObject; }
    T0* operator->() const { return pObject; }

    T0* pObject;
};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> BSInputEnableLayerPtr;   // src: reasoned (typedef name)

// the lambda in BSInputEnableManager.cpp that picks the first layer wrapper no one else holds
struct lambda_141b22df0   // src: reasoned (stands for <lambda_0f518b3e0ef6b254e04ff3be5fd23ae1>)
{
    BSInputEnableLayerPtr& rspLayer;   // src: reasoned (captured by reference)

    __forceinline BSContainer::ForEachResult operator()(const BSInputEnableLayerPtr& arspLayer) const   // Q14: the game inlines the lambda body
    {
        if (arspLayer->uiRefCount <= 1)
            rspLayer = arspLayer;
        return rspLayer.get() == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: reasoned (iterator base with a destructor: the game keeps the range-for begin iterator on the stack, PDB local $S12)
class BSTArrayIteratorBase
{
public:
    ~BSTArrayIteratorBase() {}   // Q14: the destructor keeps the begin iterator in memory, as in the game
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase   // src: reasoned
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;   // src: reasoned
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x141b22df0
template <class T, class A>
template <class F>
BSContainer::ForEachResult BSTArray<T, A>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;   // src: reasoned (local name)
    for (T& rElement : *this)   // src: reasoned (local name)
    {
        eResult = functor(rElement);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSInputEnableLayerPtr, BSTArrayHeapAllocator>::ForEach<lambda_141b22df0>(const lambda_141b22df0&);
}   // namespace f4m_141b22df0
