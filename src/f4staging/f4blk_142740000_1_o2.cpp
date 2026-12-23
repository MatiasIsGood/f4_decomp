// src/f4staging/f4blk_142740000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <windows.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x142741600
namespace f4m_142741600 {
struct MemoryContextMarker
{
    uint32_t savedContext;
    explicit MemoryContextMarker(uint32_t context) : savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
};

struct SpinCounter
{
    uint32_t spins;
};

struct ObjectCleanupFunctor
{
};

struct DetachedScriptArray
{
    BSTArrayBase base;
    void *data;
};

bool FUN_142755ee0(float budget, DetachedScriptArray *scripts, unsigned int *nextToClean, ObjectCleanupFunctor *functor, const char *name, void *vm);

namespace BSScript {
namespace Internal {

class VirtualMachine
{
public:
    void ForceFullGarbageCollection();

private:
    bool ProcessArrayCleanup(float budget);
    bool ProcessStructCleanup(float budget);
    bool ProcessUnneededObjectCleanup(float budget);

    char reserved0[0xbdf8];
    BSSpinLock kAttachedScriptsLock;
    char reserved1[0x30];
    unsigned int uiNextObjectToClean;
    char reserved2[8];
    DetachedScriptArray kDetachedScripts;
};

// src: PC_PDB_2019 0x142741600
void VirtualMachine::ForceFullGarbageCollection()
{
    bool more = true;
    while (more) {
        bool objectsLeft = ProcessUnneededObjectCleanup(0.0f);
        MemoryContextMarker context(20);
        DWORD threadId = GetCurrentThreadId();
        if (kAttachedScriptsLock.owningThread == threadId) {
            _InterlockedIncrement((long *)&kAttachedScriptsLock.lockCount);
        } else {
            SpinCounter counter;
            counter.spins = 0;
            while (_InterlockedCompareExchange((long *)&kAttachedScriptsLock.lockCount, 1, 0) != 0) {
                if (counter.spins < 10000) {
                    ++counter.spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            kAttachedScriptsLock.owningThread = threadId;
            _mm_mfence();
        }
        ObjectCleanupFunctor functor;
        bool cleaned = FUN_142755ee0(0.0f, &kDetachedScripts, &uiNextObjectToClean, &functor, "Object", this);
        kAttachedScriptsLock.Unlock();
        DAT_146a8c9c0 = context.savedContext;
        more = cleaned || objectsLeft;
        more = ProcessArrayCleanup(0.0f) || more;
        more = ProcessStructCleanup(0.0f) || more;
    }
}

}
}
}   // namespace f4m_142741600

// @f4 0x142741790
namespace f4m_142741790 {
namespace BSScript {
class Stack;
namespace Internal { class VirtualMachine; }
class Object {
    friend class Internal::VirtualMachine;
private:
    bool TryLockForRunning(Stack* apStack);
    void UnlockForRunning(Stack* apStack);
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
};

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    bool AdjustLocks(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apSelfToLock, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apSelfToUnlock, BSScript::Stack* apStack, bool& abSelfWasLocked) const;
};

// src: PC_PDB_2019 0x142741790
bool VirtualMachine::AdjustLocks(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apSelfToLock, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apSelfToUnlock, BSScript::Stack* apStack, bool& abSelfWasLocked) const
{
    bool result = true;
    abSelfWasLocked = false;
    if (apSelfToLock.get() != apSelfToUnlock.get()) {
        if (apSelfToUnlock.get())
            apSelfToUnlock.get()->UnlockForRunning(apStack);
        if (apSelfToLock.get()) {
            if (apSelfToLock.get()->TryLockForRunning(apStack))
                abSelfWasLocked = true;
            else
                result = false;
        }
    }
    return result;
}
}}
}   // namespace f4m_142741790

// @f4 0x142741810
namespace f4m_142741810 {
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned __int64, unsigned int); }
bool FUN_142741810(uint8_t *self,uint8_t *a1, uint8_t *a2);

bool FUN_142752690(uint8_t *, uint8_t *, uint32_t, uint8_t *, uint8_t *);

struct StateHolder40 {
    uint8_t pad[0x40];
    volatile uint32_t flags;
};
inline uint32_t GetState40(int64_t p) { return ((StateHolder40 *)p)->flags & 3; }
inline bool IsState2Or3(int64_t p) { return GetState40(p) - 2 <= 1; }
inline bool IsState3(int64_t p) { return GetState40(p) == 3; }

bool FUN_142741810(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    int *v1;
    uint64_t *v2;
    bool v3;
    char v4;
    uint32_t home_8;
    uint32_t home_18;

    v2 = *(uint64_t **)a2;
    if (v2 != (uint64_t *)0x0) {
        *(uint64_t *)a2 = 0;
        v1 = (int *)(v2 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(void (**)(uint64_t *, uint64_t))*v2)(v2,1);
        }
    }
    BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), *(uint64_t *)a1, 0);
    v3 = FUN_142752690 ((uint8_t *)(self + 0x170), *(uint8_t **)(self + 400),home_8,a1,a2);
    bool result = false;
    if (((!v3) || (*(int64_t *)a2 == 0)) || (!IsState2Or3(*(int64_t *)a2))) {
        *(bool *)(self + 0xf0) = false;
        v4 = (*(char (**)(uint8_t *, uint8_t *))(*(int64_t *)(self + 200) + 0x18))(self + 200,a1);
        if (v4 == '\0') goto LAB_1427418fe;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), *(uint64_t *)a1, 0);
        FUN_142752690 ((uint8_t *)(self + 0x170), *(uint8_t **)(self + 400),home_18,a1,a2);
    }
    {
        int64_t task = *(int64_t *)a2;
        if (IsState2Or3(task) && IsState3(task)) {
            result = true;
        }
    }
LAB_1427418fe:
    if (!result) {
        v2 = *(uint64_t **)a2;
        if (v2 != (uint64_t *)0x0) {
            *(uint64_t *)a2 = 0;
            v1 = (int *)(v2 + 1);
            if (_InterlockedDecrement((long *)&*v1) == 0) {
                (*(void (**)(uint64_t *, uint64_t))*v2)(v2,1);
            }
        }
}
    return result;
}
}   // namespace f4m_142741810

// @f4 0x142741a90
namespace f4m_142741a90 {
// BSScript::Internal::VirtualMachine::GetStructTypeImpl (0x142741a90): looks the struct type of a name up and links
// the name first when the map does not hold a linked type for it yet.

// BSCRC32::GenerateCRC  // src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
    class StructTypeInfo;

    // BSTSmartPointer<T, RefCountPolicy>: the intrusive pointer to a script type.  // src: PC_PDB_2019
    template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
    class BSTSmartPointer
    {
    public:
        // Drops the reference and deletes the object with the last one.
        void Clear()
        {
            T* pOld = pPtr;
            if (pOld)
            {
                pPtr = 0;
                if (!_InterlockedDecrement(&pOld->uiRefCount))
                    delete pOld;
            }
        }

        T* pPtr;    // 0x00
    };

    // How far the linking of a script type has come.  // src: PDB 1.10.155
    enum LinkValidState
    {
        kNotLinked = 0,
        kCurrentlyLinking = 1,
        kLinkedInvalid = 2,
        kLinkedValid = 3
    };

    // The type information of a script struct.  // src: PDB 1.10.155
    class StructTypeInfo
    {
    public:
        virtual ~StructTypeInfo();

        // Linked, and so usable by a script.
        bool IsLinked() const { return eLinkedValid == kLinkedInvalid || eLinkedValid == kLinkedValid; }

        volatile long uiRefCount;         // 0x08
        char cPad0C[0x5C];                // 0x0c
        LinkValidState eLinkedValid;      // 0x68
    };

    class ILoader;

    // Loads and links the script types a name needs.  // src: PDB 1.10.155
    class LinkerProcessor
    {
    public:
        virtual ~LinkerProcessor();
        virtual LinkerProcessor* Clone();                      // 0x08
        virtual void SetLoader(ILoader* apLoader);             // 0x10
        virtual bool Process(const BSFixedString& asName);     // 0x18

        char cPad08[0x20];      // 0x08
        bool bForceReload;      // 0x28
        char cPad29[0x07];      // 0x29
    };

    namespace Internal
    {
        typedef BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> StructTypePtr;

        struct ScatterTableKernel;

        // BSTScatterTableKernel<...>::GetAt<StructTypePtr>, which the kernel hands its own table to.
        // src: PC_PDB_2019 0x142752880
        extern bool FUN_142752880(ScatterTableKernel* apKernel, void* apEntries, unsigned int auiHash,
                                  const BSFixedString& arKey, StructTypePtr& arValue);

        // The entry table a BSTHashMap searches.  // src: PDB 1.10.155
        struct ScatterTableKernel
        {
            // Hands back the value stored under a hash and a name; false when the table holds no such name.
            bool GetAt(unsigned int auiHash, const BSFixedString& arKey, StructTypePtr& arValue)
            {
                return FUN_142752880(this, pEntries, auiHash, arKey, arValue);
            }

            char cPad00[0x20];    // 0x00
            void* pEntries;       // 0x20
        };

        // BSTHashMap<BSFixedString, StructTypePtr, BSTDefaultScatterTable>: the struct types by name.
        // src: PDB 1.10.155
        struct StructTypeMap
        {
            char cPad00[0x08];          // 0x00
            ScatterTableKernel kKernel; // 0x08
        };

        // The script virtual machine.  // src: PDB 1.10.155
        class VirtualMachine
        {
        private:
            bool GetStructTypeImpl(const BSFixedString& asName, StructTypePtr& arStructType);

            char cPad000[0xC8];             // 0x000
            LinkerProcessor kLinker;        // 0x0c8
            char cPad0F8[0xA0];             // 0x0f8
            StructTypeMap kStructTypeMap;   // 0x198
        };
    }
}

// src: PC_PDB_2019 0x142741a90
bool BSScript::Internal::VirtualMachine::GetStructTypeImpl(const BSFixedString& asName,
                                                          BSScript::Internal::StructTypePtr& arStructType)
{
    bool bResult = true;
    arStructType.Clear();

    unsigned int uiNameHash;
    BSCRC32::GenerateCRC(uiNameHash, reinterpret_cast<unsigned __int64>(asName.pData), 0);

    if (!kStructTypeMap.kKernel.GetAt(uiNameHash, asName, arStructType) || arStructType.pPtr == nullptr
        || !arStructType.pPtr->IsLinked())
    {
        kLinker.bForceReload = false;
        bResult = false;
        if (kLinker.Process(asName))
        {
            // Q14: the 16-byte alignment puts this hash in the argument home slot the original uses for it.
            __declspec(align(16)) unsigned int uiLinkedHash;
            BSCRC32::GenerateCRC(uiLinkedHash, reinterpret_cast<unsigned __int64>(asName.pData), 0);
            kStructTypeMap.kKernel.GetAt(uiLinkedHash, asName, arStructType);

            if (arStructType.pPtr != nullptr && arStructType.pPtr->IsLinked()
                && arStructType.pPtr->eLinkedValid == kLinkedValid)
                bResult = true;
        }

        if (!bResult)
            arStructType.Clear();
    }

    return bResult;
}
}   // namespace f4m_142741a90

// @f4 0x142741bc0
namespace f4m_142741bc0 {
// src: PC_PDB_2019 0x142741bc0 BSScript::Internal::VirtualMachine::AttemptStackThaw

extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {  // src: reasoned
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RC = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };

extern const char DAT_14307eb30[];

namespace BSScript {
class Stack;
class Object {
private:
    bool TryLockForRunning(Stack* apStack) throw();
    friend class Internal_VMFriend;
public:
    bool TryLock(Stack* s) { return TryLockForRunning(s); }
};
class Variable {
public:
    const BSTSmartPointer<Object>& AsObjectReference() const throw();
    void* type; void* value;
};
struct StackFrame { char pad[0x28]; Variable kSelf; };  // src: reasoned
namespace Internal { class CodeTasklet { public: char pad[0x28]; int eResumeReason; }; }  // src: reasoned
class Stack {
public:
    char pad[0x60];
    StackFrame* pTop;           // 0x60
    int eState;                 // 0x68
    int eFreezeState;           // 0x6c
    char pad2[0x18];
    Internal::CodeTasklet* spOwningTasklet; // 0x88
};
class ICachedErrorMessage;
namespace Internal { class VirtualMachine; }
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
    friend class Internal::VirtualMachine;
};
void FormatError(Stack* apStack, const char* apFormat, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize) throw();
class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T m) throw() : msg(m) {}
    virtual void GetErrorMsg(BSFixedString& out) const;
    T msg;
    BSFixedString str;
};
}
namespace Internal {
class VirtualMachine {
public:
    bool AttemptStackThaw(Stack* apStack);
    void PushTask(CodeTasklet* apTask) throw();
    char pad[0x80];
    ErrorLogger* rkErrorLogger;  // 0x80
};

bool VirtualMachine::AttemptStackThaw(Stack* apStack)
{
    if (apStack->pTop) {
        const BSTSmartPointer<Object>& spObj = apStack->pTop->kSelf.AsObjectReference();
        MemoryContextScope scope(0x13);
        if (!spObj.pPtr || spObj.pPtr->TryLock(apStack)) {
            CodeTasklet* pTask = apStack->spOwningTasklet;
            if (pTask) {
                pTask->eResumeReason = 4;
                PushTask(pTask);
                apStack->eFreezeState = 0;
            } else {
                char buffer[1024];
                FormatError(apStack, DAT_14307eb30, ErrorLogger::kError, buffer, 1024);
                ErrorLogger* pLogger = rkErrorLogger;
                pLogger->PostCachedError(CachedErrorMessageImpl<char*>(buffer), ErrorLogger::kError);
            }
        }
        scope.Restore();
    }
    return true;
}
}
}
}   // namespace f4m_142741bc0
