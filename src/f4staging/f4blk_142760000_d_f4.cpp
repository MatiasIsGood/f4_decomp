// src/f4staging/f4blk_142760000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>

// @f4 0x14276d3d0
namespace f4m_14276d3d0 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void FUN_14276d3d0(uint8_t *self, uint8_t *a1);
class MemoryManager {
    friend void FUN_14276d3d0(uint8_t *self, uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_14307fc28;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141b41d70(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_14276d3d0(uint8_t *self, uint8_t *a1)
{
    int *v1;
    uint32_t v3;
    uint64_t *v4;
    struct { uint64_t v; } w_v5;
    uint64_t *v6;
    bool v8;

    v6 = *(uint64_t **)(self + 0x20);
    if (v6 != (uint64_t *)0x0) {
        v4 = *(uint64_t **)a1;
        if (v6 != v4) {
            _InterlockedIncrement((long *)&*(int *)(v6 + 1));
            *(uint64_t **)a1 = v6;
            if (v4 != (uint64_t *)0x0) {
                v1 = (int *)(v4 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {

                    (*(vfunc_t *)(*(vfunc_t **)*v4))(v4,1);
                    return;
                }
            }
        }
    }
    else {
        if (*(int *)(self + 0x30) != -1) {
            v8 = DAT_1438cce00 != 2;
            MemoryContextScope ctx0(0x12);
            if (v8) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v6 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x30, 0, false))));
            if (v6 != (uint64_t *)0x0) {
                w_v5.v = *(uint64_t *)(self + 0x10);
                v3 = *(uint32_t *)(self + 0x30);
                *(uint32_t *)(v6 + 1) = 0;
                *v6 = (uint64_t)(&DAT_14307fc28);
                FUN_141b41d70((uint8_t *)(v6 + 2),(uint8_t *)self);
                FUN_141b41d70((uint8_t *)(v6 + 3),(uint8_t *)(self + 8));
                v6[4] = w_v5.v;
                *(uint32_t *)(v6 + 5) = v3;
            }
            else {
                v6 = (uint64_t *)0x0;
            }
            v4 = *(uint64_t **)a1;
            if (v6 != v4) {
                if (v6 != (uint64_t *)0x0) {
                    _InterlockedIncrement((long *)&*(int *)(v6 + 1));
                }
                *(uint64_t **)a1 = v6;
                if (v4 != (uint64_t *)0x0) {
                    v1 = (int *)(v4 + 1);
                    if (_InterlockedDecrement((long *)&*v1) == 0) {
                        (*(void (**)(uint64_t *, uint64_t))*v4)(v4,1);
                    }
                }
            }
        }
    }
    return;
}
}   // namespace f4m_14276d3d0

// @f4 0x14276d540
namespace f4m_14276d540 {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void FUN_14276d540(uint8_t *self, uint8_t *a1);
class MemoryManager {
    friend void FUN_14276d540(uint8_t *self, uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_14307fcd8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141b41d70(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_14276d540(uint8_t *self, uint8_t *a1)
{
    int *v1;
    uint32_t v3;
    uint64_t *v4;
    struct { uint64_t v; } w_v5;
    uint64_t *v6;
    bool v8;

    v6 = *(uint64_t **)(self + 0x28);
    if (v6 != (uint64_t *)0x0) {
        v4 = *(uint64_t **)a1;
        if (v6 != v4) {
            _InterlockedIncrement((long *)&*(int *)(v6 + 1));
            *(uint64_t **)a1 = v6;
            if (v4 != (uint64_t *)0x0) {
                v1 = (int *)(v4 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {

                    (*(vfunc_t *)(*(vfunc_t **)*v4))(v4,1);
                    return;
                }
            }
        }
    }
    else {
        if (*(int *)(self + 0x30) != -1) {
            v8 = DAT_1438cce00 != 2;
            MemoryContextScope ctx0(0x12);
            if (v8) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v6 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x30, 0, false))));
            if (v6 != (uint64_t *)0x0) {
                w_v5.v = *(uint64_t *)(self + 0x10);
                v3 = *(uint32_t *)(self + 0x30);
                *(uint32_t *)(v6 + 1) = 0;
                *v6 = (uint64_t)(&DAT_14307fcd8);
                FUN_141b41d70((uint8_t *)(v6 + 2),(uint8_t *)self);
                FUN_141b41d70((uint8_t *)(v6 + 3),(uint8_t *)(self + 8));
                v6[4] = w_v5.v;
                *(uint32_t *)(v6 + 5) = v3;
            }
            else {
                v6 = (uint64_t *)0x0;
            }
            v4 = *(uint64_t **)a1;
            if (v6 != v4) {
                if (v6 != (uint64_t *)0x0) {
                    _InterlockedIncrement((long *)&*(int *)(v6 + 1));
                }
                *(uint64_t **)a1 = v6;
                if (v4 != (uint64_t *)0x0) {
                    v1 = (int *)(v4 + 1);
                    if (_InterlockedDecrement((long *)&*v1) == 0) {
                        (*(void (**)(uint64_t *, uint64_t))*v4)(v4,1);
                    }
                }
            }
        }
    }
    return;
}
}   // namespace f4m_14276d540

// @f4 0x14276d860
namespace f4m_14276d860 {
// AutoPropGetFunction::Call: ported from the AutoPropSetFunction::Call source (0x14276dcb0) with the hand-written
// noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub DAT_142bd23c0).

extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
    };

    class Stack;
    class StackFrame;
    class Object;

    namespace Internal
    {
        class VirtualMachine;
    }

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };

        void PostError(char* apError, Severity aeSeverity);

    private:
        void PostCachedError(const class ICachedErrorMessage& arError, Severity aeSeverity);
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    inline void ErrorLogger::PostError(char* apError, Severity aeSeverity)
    {
        PostCachedError(Internal::CachedErrorMessageImpl<char*>(apError), aeSeverity);
    }

    void FormatError(Stack* apStack, const char* apError, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool,
            kVar,
            kStruct
        };

        TypeInfo() : uiData(0) { eType = 0; }

        RawType GetRawType() const;
        bool IsArray() const { return (eType >= 11 && eType <= 17) || (eType >= 18 && (eType & 1)); }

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

        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

        TypeInfo::RawType GetRawType() const { return kType.GetRawType(); }
        bool IsNoneObject() const
        {
            TypeInfo::RawType eRawType = kType.GetRawType();
            return eRawType == TypeInfo::kNone || ((kType.IsArray() || eRawType == TypeInfo::kObject || eRawType == TypeInfo::kVar || eRawType == TypeInfo::kStruct) && !kValue.p);
        }

    private:
        void Assign(const Variable& arOther);

    public:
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

    template <class T>
    struct TypeTraits
    {
        static bool TypeMatches(const Variable& arVar, IVirtualMachine& arVM);
    };

    class Object
    {
    public:
        Variable& GetVariable(unsigned int auiIndex) { return reinterpret_cast<Variable*>(this + 1)[auiIndex]; }

        uint8_t pad00[0x30];
    };

    class StackFrame
    {
    public:
        Stack* pParent;      // 00
        uint8_t pad08[0x28 - 0x08];
        Variable kSelf;      // 28
    };

    class Stack
    {
    public:
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);

        uint8_t pad00[0x60];
        StackFrame* pTop;          // 60
        uint8_t pad68[0x70 - 0x68];
        Variable kReturnValue;     // 70
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    class IFunction
    {
    public:
        enum CallResult
        {
            kCompleted = 0,
            kSetupForVM,
            kInProgress,
            kFailedRetry,
            kFailedAbort
        };

        virtual ~IFunction();
    };

    namespace Internal
    {
        class AutoPropGetFunction : public IFunction
        {
        public:
            virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger, VirtualMachine& arkVM, bool abInScriptTasklet) const;

            uint32_t uiRefCount;     // 08
            BSFixedString sObjName;  // 10
            BSFixedString sPropName; // 18
            TypeInfo kRetType;       // 20
            unsigned int uiVarIndex; // 28
        };

        class VirtualMachine : public IVirtualMachine
        {
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x14276d860
BSScript::IFunction::CallResult BSScript::Internal::AutoPropGetFunction::Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger, VirtualMachine& arkVM, bool abInScriptTasklet) const
{
    StackFrame* pframe = apStack->pTop;
    bool bsuccess = false;
    if (TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::TypeMatches(pframe->kSelf, arkVM) && !pframe->kSelf.IsNoneObject())
    {
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spobject = pframe->kSelf.AsObjectReference();
        apStack->kReturnValue = spobject->GetVariable(uiVarIndex);
        bsuccess = true;
    }

    AutoMemContext kContext(0x12);
    if (!bsuccess)
    {
        if (!(DAT_145a69260 & 1))
        {
            DAT_145a69260 |= 1;
            ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
            atexit(DAT_142bd23c0);
        }
        apStack->kReturnValue = DAT_145a69250;

        char stemp[0x400];
        FormatTextBuffer(stemp, 0x400, "Missing object for getting property");
        char serrorText[0x400];
        FormatError(apStack.get(), stemp, ErrorLogger::kError, serrorText, 0x400);
        arkErrorLogger.PostError(serrorText, ErrorLogger::kError);
    }
    return kCompleted;
}
}   // namespace f4m_14276d860

// @f4 0x14276dcb0
namespace f4m_14276dcb0 {
extern __declspec(thread) int DAT_146a8c9c0;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
    };

    class Stack;
    class StackFrame;
    class Object;

    namespace Internal
    {
        class VirtualMachine;
    }

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };

        void PostError(char* apError, Severity aeSeverity);

    private:
        void PostCachedError(const class ICachedErrorMessage& arError, Severity aeSeverity);
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    inline void ErrorLogger::PostError(char* apError, Severity aeSeverity)
    {
        PostCachedError(Internal::CachedErrorMessageImpl<char*>(apError), aeSeverity);
    }

    void FormatError(Stack* apStack, const char* apError, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool,
            kVar,
            kStruct
        };

        TypeInfo() : uiData(0) { eType = 0; }

        RawType GetRawType() const;
        bool IsArray() const { return (eType >= 11 && eType <= 17) || (eType >= 18 && (eType & 1)); }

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

        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

        TypeInfo::RawType GetRawType() const { return kType.GetRawType(); }
        bool IsNoneObject() const
        {
            TypeInfo::RawType eRawType = kType.GetRawType();
            return eRawType == TypeInfo::kNone || ((kType.IsArray() || eRawType == TypeInfo::kObject || eRawType == TypeInfo::kVar || eRawType == TypeInfo::kStruct) && !kValue.p);
        }

    private:
        void Assign(const Variable& arOther);

    public:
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

    template <class T>
    struct TypeTraits
    {
        static bool TypeMatches(const Variable& arVar, IVirtualMachine& arVM);
    };

    class Object
    {
    public:
        Variable& GetVariable(unsigned int auiIndex) { return reinterpret_cast<Variable*>(this + 1)[auiIndex]; }

        uint8_t pad00[0x30];
    };

    class StackFrame
    {
    public:
        Stack* pParent;      // 00
        uint8_t pad08[0x28 - 0x08];
        Variable kSelf;      // 28
    };

    class Stack
    {
    public:
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);

        uint8_t pad00[0x60];
        StackFrame* pTop;          // 60
        uint8_t pad68[0x70 - 0x68];
        Variable kReturnValue;     // 70
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    class IFunction
    {
    public:
        enum CallResult
        {
            kCompleted = 0,
            kSetupForVM,
            kInProgress,
            kFailedRetry,
            kFailedAbort
        };

        virtual ~IFunction();
    };

    namespace Internal
    {
        class AutoPropSetFunction : public IFunction
        {
        public:
            virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger, VirtualMachine& arkVM, bool abInScriptTasklet) const;

            uint32_t uiRefCount;     // 08
            BSFixedString sObjName;  // 10
            BSFixedString sPropName; // 18
            TypeInfo kParamType;     // 20
            unsigned int uiVarIndex; // 28
        };

        class VirtualMachine : public IVirtualMachine
        {
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x14276dcb0
BSScript::IFunction::CallResult BSScript::Internal::AutoPropSetFunction::Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger, VirtualMachine& arkVM, bool abInScriptTasklet) const
{
    StackFrame* pframe = apStack->pTop;
    bool bsuccess = false;
    if (TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::TypeMatches(pframe->kSelf, arkVM) && !pframe->kSelf.IsNoneObject())
    {
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spobject = pframe->kSelf.AsObjectReference();
        const Variable& rvalue = pframe->pParent->GetStackFrameVariable(pframe, 0, 0);
        spobject->GetVariable(uiVarIndex) = rvalue;
        bsuccess = true;
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    apStack->kReturnValue = DAT_145a69250;

    AutoMemContext kContext(0x12);
    if (!bsuccess)
    {
        char stemp[0x400];
        FormatTextBuffer(stemp, 0x400, "Missing object for setting property");
        char serrorText[0x400];
        FormatError(apStack.get(), stemp, ErrorLogger::kError, serrorText, 0x400);
        arkErrorLogger.PostError(serrorText, ErrorLogger::kError);
    }
    return kCompleted;
}
}   // namespace f4m_14276dcb0
