// src/f4staging/f4blk_141360000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include <new>

// @f4 0x1413680e0
namespace f4m_1413680e0 {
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

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable FUN_14135ca90(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSKeyword>
BSScript::Variable FUN_14135ccc0(BGSKeyword* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* FUN_1407ec720(unsigned int auiIndex) const;   // unnamed keyword query (8 bytes; no name in the shared symbol map)
};

namespace GameScript
{
    namespace
    {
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

        class KeywordStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = FUN_14135ccc0(arEvent.FUN_1407ec720(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class UIntStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        // StoryEventArguments<Keyword, Location, Ref, Ref, UInt, UInt>
        class StoryEventArguments_1413680e0
        {
        public:
            bool FUN_1413680e0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            KeywordStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            RefStoryEventArgConverter kArg3;   // 08
            RefStoryEventArgConverter kArg4;   // 0C
            UIntStoryEventArgConverter kArg5;   // 10
            UIntStoryEventArgConverter kArg6;   // 14
            const BGSStoryEvent& rEvent;   // 18
            BSScript::IVirtualMachine& rVM;   // 20
            unsigned int uiNumArgs;   // 28
        };

        // src: PC_PDB_2019 0x1413680e0 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_1413680e0::FUN_1413680e0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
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
}   // namespace f4m_1413680e0

// @f4 0x141368280
namespace f4m_141368280 {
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
    // before the noneVar address (rdx) at the inlined Assign calls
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

        // StoryEventArguments<Location, Empty, Empty, Empty, Empty, Empty>
        class StoryEventArguments_141368280
        {
        public:
            bool FUN_141368280(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            EmptyStoryEventArgConverter kArg2;      // 04
            EmptyStoryEventArgConverter kArg3;      // 05
            EmptyStoryEventArgConverter kArg4;      // 06
            EmptyStoryEventArgConverter kArg5;      // 07
            EmptyStoryEventArgConverter kArg6;      // 08
            const BGSStoryEvent& rEvent;            // 10
            BSScript::IVirtualMachine& rVM;         // 18
            unsigned int uiNumArgs;                 // 20
        };

        // src: PC_PDB_2019 0x141368280 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141368280::FUN_141368280(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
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
}   // namespace f4m_141368280

// @f4 0x1413684d0
namespace f4m_1413684d0 {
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

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable FUN_14135ca90(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable FUN_14135c860(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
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

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = FUN_14135c860(arEvent.QKeyword(uiIndex), arVM);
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

        // StoryEventArguments<Location, Form, Empty, Empty, Empty, Empty>
        class StoryEventArguments_1413684d0
        {
        public:
            bool FUN_1413684d0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            FormStoryEventArgConverter kArg2;   // 04
            EmptyStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 09
            EmptyStoryEventArgConverter kArg5;   // 0A
            EmptyStoryEventArgConverter kArg6;   // 0B
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x1413684d0 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_1413684d0::FUN_1413684d0(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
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
}   // namespace f4m_1413684d0

// @f4 0x141368730
namespace f4m_141368730 {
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

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable FUN_14135ca90(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable FUN_14135c860(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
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

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = FUN_14135c860(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class UIntStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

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

        // StoryEventArguments<Location, Form, UInt, UInt, Empty, Empty>
        class StoryEventArguments_141368730
        {
        public:
            bool FUN_141368730(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            FormStoryEventArgConverter kArg2;   // 04
            UIntStoryEventArgConverter kArg3;   // 08
            UIntStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 10
            EmptyStoryEventArgConverter kArg6;   // 11
            const BGSStoryEvent& rEvent;   // 18
            BSScript::IVirtualMachine& rVM;   // 20
            unsigned int uiNumArgs;   // 28
        };

        // src: PC_PDB_2019 0x141368730 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141368730::FUN_141368730(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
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
}   // namespace f4m_141368730

// @f4 0x141368930
namespace f4m_141368930 {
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

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable FUN_14135ca90(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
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

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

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

        // StoryEventArguments<Location, Ref, Ref, Empty, Empty, Empty>
        class StoryEventArguments_141368930
        {
        public:
            bool FUN_141368930(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            RefStoryEventArgConverter kArg2;   // 04
            RefStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x141368930 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141368930::FUN_141368930(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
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
}   // namespace f4m_141368930

// @f4 0x141368b20
namespace f4m_141368b20 {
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

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable FUN_14135ca90(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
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

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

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

        // StoryEventArguments<Location, Ref, Empty, Empty, Empty, Empty>
        class StoryEventArguments_141368b20
        {
        public:
            bool FUN_141368b20(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            RefStoryEventArgConverter kArg2;   // 04
            EmptyStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 09
            EmptyStoryEventArgConverter kArg5;   // 0A
            EmptyStoryEventArgConverter kArg6;   // 0B
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x141368b20 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141368b20::FUN_141368b20(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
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
}   // namespace f4m_141368b20
