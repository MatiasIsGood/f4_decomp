// src/f4staging/f4blk_142700000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>

// @f4 0x142709140
namespace f4m_142709140 {
extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 00
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
        {
            __assume(apObject != 0);   // project rules: __assume (drops the redundant null test of delete)
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pold = pObject;
            pObject = apObject;
            if (apObject)
                RefManager::Acquire(apObject);
            if (pold)
                RefManager::Release(pold);
        }
        return *this;
    }

    T* pObject;
};

// stand-in for BSTSmallArray<T, N> (heap allocator with an in-place buffer; the high capacity bit marks local storage)
template <class T, unsigned int N>
class BSTSmallArray_142709140
{
public:
    T* GetData() { return bLocal ? reinterpret_cast<T*>(kLocal) : pHeap; }
    const T* GetData() const { return bLocal ? reinterpret_cast<const T*>(kLocal) : pHeap; }
    const T& operator[](unsigned int auiIndex) const { return GetData()[auiIndex]; }
    unsigned int size() const { return uiSize; }

    unsigned int uiCapacity : 31;   // 00
    unsigned int bLocal : 1;
    union
    {
        T* pHeap;
        char kLocal[N * sizeof(T)];
    };                              // 08
    unsigned int uiSize;            // 08 + N * sizeof(T)
};

namespace BSScript
{
    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable();

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
    };

    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ObjectTypeInfo();
    };

    class Stack;

    class StackFrame
    {
    public:
        void Clear();

        Stack& rkParent;                                   // 00
        StackFrame* pPreviousFrame;                        // 08
        BSTSmartPointer<IFunction> pOwningFunction;        // 10
        BSTSmartPointer<ObjectTypeInfo> pOwningObjectType; // 18
        unsigned int uiIP;                                 // 20
        Variable kSelf;                                    // 28
        unsigned int uiSize;                               // 38
        bool bInstructionsValid;                           // 3C
    };

    namespace Internal
    {
        class MemoryPage
        {
        public:
            unsigned int uiPageSize;   // 00
            char cMemory[4];           // 04
        };
    }

    struct StackMemoryPageData
    {
        Internal::MemoryPage* pPage;          // 00
        unsigned int uiAvailableMemoryInBytes; // 08
    };

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const
        {
            unsigned int uiPage = 0;
            bool bFound = false;
            while (uiPage < kStackMemoryPages.size() && !bFound)
            {
                const Internal::MemoryPage* ppage = kStackMemoryPages[uiPage].pPage;
                if (reinterpret_cast<const char*>(apFrame) >= ppage->cMemory && reinterpret_cast<const char*>(apFrame) < ppage->cMemory + ppage->uiPageSize)
                    bFound = true;
                else
                {
                    bFound = false;
                    ++uiPage;
                }
            }
            return uiPage;
        }

        __forceinline void CalculateVariablePosition(const StackFrame* apFrame, unsigned int auiIndex, unsigned int& aruiPage, unsigned int& aruiOffset) const
        {
            const Internal::MemoryPage* ppage;
            if (aruiPage >= kStackMemoryPages.size() || reinterpret_cast<const char*>(apFrame) < (ppage = kStackMemoryPages[aruiPage].pPage)->cMemory || reinterpret_cast<const char*>(apFrame) >= ppage->cMemory + ppage->uiPageSize)
                aruiPage = GetPageForFrame(apFrame);
            aruiOffset = static_cast<unsigned int>(reinterpret_cast<const char*>(apFrame + 1) + auiIndex * sizeof(Variable) - kStackMemoryPages[aruiPage].pPage->cMemory);
            while (aruiOffset + sizeof(Variable) > kStackMemoryPages[aruiPage].pPage->uiPageSize)
            {
                unsigned int uiPageSize = kStackMemoryPages[aruiPage].pPage->uiPageSize;
                aruiOffset += kStackMemoryPages[aruiPage].uiAvailableMemoryInBytes - uiPageSize;
                ++aruiPage;
            }
        }

        __forceinline Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint)
        {
            unsigned int uiOffset = 0;
            CalculateVariablePosition(apFrame, auiIndex, auiPageHint, uiOffset);
            return *reinterpret_cast<Variable*>(kStackMemoryPages[auiPageHint].pPage->cMemory + uiOffset);
        }

        uint8_t pad00[0x18];
        BSTSmallArray_142709140<StackMemoryPageData, 3> kStackMemoryPages;   // 18
    };
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// the inline accessor around the shared `static BSScript::Variable noneVar;`
inline const BSScript::Variable& NoneVar_142709140()
{
    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}

// src: PC_PDB_2019 0x142709140
void BSScript::StackFrame::Clear()
{
    AutoMemContext kContext(0x12);
    pOwningFunction = 0;
    pOwningObjectType = 0;
    kSelf = NoneVar_142709140();
    unsigned int uiPage = rkParent.GetPageForFrame(this);
    for (unsigned int i = 0; i < uiSize; ++i)
        rkParent.GetStackFrameVariable(this, i, uiPage) = NoneVar_142709140();
}
}   // namespace f4m_142709140
