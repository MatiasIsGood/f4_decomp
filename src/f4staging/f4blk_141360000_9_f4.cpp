// src/f4staging/f4blk_141360000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <new>
#include "Setting.h"

// @f4 0x141369430
namespace f4m_141369430 {
extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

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
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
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
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable FUN_14135ca90(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = FUN_14135ca90(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                arVar = DAT_145a69250;
            }
        };

        // StoryEventArguments<Ref, Ref, Location, Empty, Empty, Empty>
        class StoryEventArguments_141369430
        {
        public:
            bool FUN_141369430(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;        // 00
            RefStoryEventArgConverter kArg2;        // 04
            LocationStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;      // 0C
            EmptyStoryEventArgConverter kArg5;      // 0D
            EmptyStoryEventArgConverter kArg6;      // 0E
            const BGSStoryEvent& rEvent;            // 10
            BSScript::IVirtualMachine& rVM;         // 18
            unsigned int uiNumArgs;                 // 20
        };

        // src: PC_PDB_2019 0x141369430 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141369430::FUN_141369430(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace f4m_141369430

// @f4 0x141369d20
namespace f4m_141369d20 {
// Sets the thread's memory context for its scope and restores the previous one (name is a guess).
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BGSStoryEvent;

namespace BSScript
{
    class IVirtualMachine;

    // The type of a script value; the low word holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool
        };

        TypeInfo(RawType eType) : uiRawType(0) { *reinterpret_cast<RawType*>(&uiRawType) = eType; }

        uint64_t uiRawType;
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arRhs)
        {
            Assign(arRhs);
            return *this;
        }

        TypeInfo kType;
        union
        {
            int64_t i;
            bool b;
        } kValue;

    private:
        void Assign(const Variable& arRhs);
        void Cleanup();
    };
}

class BSScrapArrayAllocator;

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }

    uint64_t uiUnknown00;   // meaning unknown (allocator)
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t uiUnknown18;   // meaning unknown
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

extern "C" uint64_t DAT_145a69250;
extern "C" uint64_t DAT_145a69258;
extern "C" uint32_t DAT_145a69260;
extern "C" uint8_t DAT_142bd23c0;
void FUN_142936bcc(void* arg);
void FUN_1426f0fb0(BSScript::Variable* target, const BSScript::Variable* source);

// The engine keeps a shared None value and registers its cleanup once, on first use.
static inline void EnsureNoneVariable_141369d20()
{
    uint32_t flags = DAT_145a69260;
    if (!(flags & 1))
    {
        DAT_145a69250 = 0;
        *reinterpret_cast<uint32_t*>(&DAT_145a69250) = 0;
        DAT_145a69258 = 0;
        flags |= 1;
        DAT_145a69260 = flags;
        FUN_142936bcc(&DAT_142bd23c0);
    }
}

namespace GameScript
{
    namespace
    {
        // Each converter fills one script argument from the story event; uiIndex selects the event's value.
        struct RefStoryEventArgConverter
        {
            uint32_t uiIndex;
        };

        struct UIntStoryEventArgConverter
        {
            uint32_t uiIndex;
        };

        // Fills its argument with the None value.
        struct EmptyStoryEventArgConverter
        {
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                EnsureNoneVariable_141369d20();
                FUN_1426f0fb0(&arVar, reinterpret_cast<const BSScript::Variable*>(&DAT_145a69250));
            }
        };

        template <class A0, class A1, class A2, class A3, class A4, class A5>
        class StoryEventArguments
        {
        public:
            bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

            A0 kArg0;
            A1 kArg1;
            A2 kArg2;
            A3 kArg3;
            A4 kArg4;
            A5 kArg5;
            const BGSStoryEvent* pEvent;
            BSScript::IVirtualMachine* pVM;   // the type is a guess: the converters make virtual calls on it
            uint32_t uiArgCount;
        };
    }
}

// The converters' out-of-line bodies (not bound in the symbol map).
void FUN_14136bf10(const GameScript::RefStoryEventArgConverter* apConverter, const BGSStoryEvent& arEvent,
                   BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar);
void FUN_14136bfc0(const GameScript::UIntStoryEventArgConverter* apConverter, const BGSStoryEvent& arEvent,
                   BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar);

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x141369d20
        template <>
        bool StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter,
                                 UIntStoryEventArgConverter, EmptyStoryEventArgConverter,
                                 EmptyStoryEventArgConverter>::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
        {
            MemoryContextScope kContext(0x12);

            arArgs.SetSize(uiArgCount);
            FUN_14136bf10(&kArg0, *pEvent, *pVM, arArgs[0]);
            if (uiArgCount > 1)
                FUN_14136bf10(&kArg1, *pEvent, *pVM, arArgs[1]);
            if (uiArgCount > 2)
                FUN_14136bfc0(&kArg2, *pEvent, *pVM, arArgs[2]);
            if (uiArgCount > 3)
                FUN_14136bfc0(&kArg3, *pEvent, *pVM, arArgs[3]);
            if (uiArgCount > 4)
            {
                BSScript::Variable* vars = arArgs.pData;
                EnsureNoneVariable_141369d20();
                FUN_1426f0fb0(&vars[4], reinterpret_cast<const BSScript::Variable*>(&DAT_145a69250));
            }
            if (uiArgCount > 5)
            {
                BSScript::Variable* vars = arArgs.pData;
                EnsureNoneVariable_141369d20();
                FUN_1426f0fb0(&vars[5], reinterpret_cast<const BSScript::Variable*>(&DAT_145a69250));
            }
            return true;
        }
    }
}
}   // namespace f4m_141369d20
