// src/f4staging/f4blk_142790000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427902a0
namespace f4m_1427902a0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

class ScrapHeap;

// The scrap-heap block of a BSTArray: its heap, then the data and capacity.  src: PC_PDB_2019 (class and member names)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase::~BSTArrayBase (shared code, called by placeholder as BSTArray.h says)
void FUN_141b10fc0(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class and member names)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace BSScript {
    namespace UnlinkedTypes {
        // src: PC_PDB_2019 (class name).  Reasoned fields: object, state and function names, then the line numbers.
        struct FunctionDebugInfo {
            static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

            unsigned int uiType;
            BSFixedString sObjectName;
            BSFixedString sStateName;
            BSFixedString sFunctionName;
            BSScrapArray<unsigned short> kLineNumbers;
        };
    }
}

// src: PC_PDB_2019 0x1427902a0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSScript::UnlinkedTypes::FunctionDebugInfo*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSScript::UnlinkedTypes::FunctionDebugInfo>&);
}   // namespace f4m_1427902a0

// @f4 0x142790b80
namespace f4m_142790b80 {
// Reports a script error through a temporary cached error message built from a lambda capture.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase;

void FUN_14270a120(CachedErrorMessageBase* message) throw();
void FUN_14270a140(CachedErrorMessageBase* message) throw();
void FUN_141b41ca0(BSFixedString* text) throw();
void FUN_14270ab20(void* owner, CachedErrorMessageBase* message, void* context, unsigned int severity);

extern const void* DAT_143082780[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { FUN_14270a120(this); }
    ~CachedErrorMessageBase() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageLambda : CachedErrorMessageBase
{
    CachedErrorMessageLambda(void* source) : capture(source)
    {
        vtable = DAT_143082780;
        FUN_141b41ca0(&cachedText);
    }

    void* capture;
    BSFixedString cachedText;
};

void FUN_142790b80(void* owner, void* source, void* context, unsigned int severity)
{
    CachedErrorMessageLambda message(source);
    FUN_14270ab20(owner, &message, context, severity);
}
}   // namespace f4m_142790b80
