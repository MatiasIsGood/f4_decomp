// src/f4staging/f4blk_141410000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>

// @f4 0x141410580
namespace f4m_141410580 {
class TESObjectCELL;
class TESObjectREFR;
class HandleManager {};

template <class T, class Handle>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int Bits1, int Bits2>
class BSUntypedPointerHandle {};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiThreadID;
    volatile uint32_t uiLockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : m_pLock(&arLock) { m_pLock->LockForRead(); }
    ~BSAutoReadLock() { if (m_pLock) m_pLock->UnlockRead(); }
    BSReadWriteLock* m_pLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : m_pLock(&arLock) { m_pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (m_pLock) m_pLock->UnlockWrite(); }
    BSReadWriteLock* m_pLock;
};

class BaseExtraList {
public:
    bool HasExtra(uint8_t aType) const;
    bool RemoveExtra(uint8_t aType);
};

class ExtraDataList {
public:
    uint8_t pad00[0x08];
    BaseExtraList m_ExtraData;
    uint8_t pad09[0x17];
    BSReadWriteLock m_Lock;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool HasExtra(uint8_t aType) const {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoReadLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.HasExtra(aType);
    }
    bool RemoveExtra(uint8_t aType) {
        ExtraDataList* pkExtra = spExtraList;
        BSAutoWriteLock lock(pkExtra->m_Lock);
        return pkExtra->m_ExtraData.RemoveExtra(aType);
    }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint8_t pad30[0x88];
    TESObjectCELL* pParentCell;
    uint8_t padC0[0x40];
    ExtraDataList* spExtraList;
};

class TESObjectCELL {
public:
    static void QueueMovingRefOperation(TESObjectREFR* apRef, bool abAdd);
};

namespace TESObjectREFRTranslationEvent {
enum REFR_TRANSLATION_EVENT_TYPE {
    EVENT_STOP = 0
};
}

namespace TESObjectREFR_Events {
void SendTranslationEvent(const NiPointer<TESObjectREFR>& arRef, TESObjectREFRTranslationEvent::REFR_TRANSLATION_EVENT_TYPE aeType);
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

extern const char DAT_142da9780[];

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(const T& arData) : m_Data(arData) {}

    T m_Data;
    BSFixedString m_Text;
};
}

class IVirtualMachine {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60(const ICachedErrorMessage* apMessage, unsigned int auiStackID, unsigned int aeSeverity);
};
}

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141410580
void mem_ObjectReference_StopTranslation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf) {
    if (apSelf->pParentCell) {
        if (apSelf->HasExtra(0xA1)) {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hself = apSelf->GetHandle();
            NiPointer<TESObjectREFR> spself;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hself, spself);
            apSelf->RemoveExtra(0xA1);
            TESObjectCELL::QueueMovingRefOperation(apSelf, false);
            TESObjectREFR_Events::SendTranslationEvent(spself, TESObjectREFRTranslationEvent::EVENT_STOP);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg(DAT_142da9780);
        apVM->VFunc60(&msg, auiStackID, 2);
    }
}

}
}
}   // namespace f4m_141410580

// @f4 0x141410c90
#pragma push_macro("VSLOT")
namespace f4m_141410c90 {
#define VSLOT(n) virtual void VirtualSlot##n();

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

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1; }

    unsigned int uiRefCount;   // 00
};

namespace BSScript
{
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
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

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

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48)
        virtual bool ReturnFromLatent(unsigned int auiStackID, const Variable& arReturnValue);   // +0x188
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}


class BSHandleRefObject : public NiRefObject
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace Workshop
{
    bool IsWorkshopActi(const TESObjectREFR& arRef);
    bool IsRecalculateResourcesQueued(TESObjectREFR& arWorkshop);
    bool IsRecalculateResourcesProcessing(TESObjectREFR& arWorkshop);
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
        {
            __assume(apObject != 0);
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pObject;
};

namespace GameScript
{
    class __declspec(novtable) DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        unsigned int uiStackID;   // 0C
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arspFunctor);
};

extern GameVM* DAT_1458d3308;   // GameVM::pinstanceS (BSTSingletonSDM storage, not in the shared symbol map)

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    namespace
    {
        class WaitForResourceRecalcFunctor : public DelayFunctor
        {
        public:
            WaitForResourceRecalcFunctor(TESObjectREFR* apRef, BSScript::IVirtualMachine* apVM, unsigned int auiStackID) :
                DelayFunctor(auiStackID),
                hRef(apRef->GetHandle()),
                spVM(apVM),
                bDone(false)
            {
            }
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hRef;               // 10
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 18
            bool bDone;                                        // 20
        };
    }
}

// the error text "is not a workshop, so cannot wait on resource recalculation." (its literal is not bound in the shared symbol map)
extern const char DAT_142da9960[];

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x141410c90
        bool latentMem_ObjectReference_WaitForWorkshopResourceRecalc(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf)
        {
            bool bReturnNone = true;
            if (Workshop::IsWorkshopActi(*apSelf))
            {
                if (Workshop::IsRecalculateResourcesQueued(*apSelf) || Workshop::IsRecalculateResourcesProcessing(*apSelf))
                {
                    BSTSmartPointer<DelayFunctor> spFunctor(new WaitForResourceRecalcFunctor(apSelf, apVM, auiStackID));
                    bReturnNone = !DAT_1458d3308->QueuePostRenderCall(spFunctor);
                }
            }
            else
            {
                LogFormError(apSelf, DAT_142da9960, apVM, auiStackID, BSScript::ErrorLogger::kError);
            }

            if (bReturnNone)
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            return true;
        }
    }
}
}   // namespace f4m_141410c90
#pragma pop_macro("VSLOT")

// @f4 0x141410e40
namespace f4m_141410e40 {
class TESObjectREFR;
class TESForm;
class BGSComponent;

namespace GameScript
{
class RefrOrInventoryObj;
class FormOrInventoryObj;
}

// A pooled string handle.
class BSFixedString
{
public:
    const void* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }

    T* ptr;
};

// The id of the memory pool the current thread allocates from.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's memory pool for the lifetime of the object.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* buffer, uint32_t* initFence);
MemoryManager& FUN_1400048a0();
void* AllocateDefaultAlignedBytes(size_t size);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// Allocates through the manager's out-of-line accessor.
inline void* AllocateFromInstance(size_t size)
{
    MemoryManager& manager = FUN_1400048a0();
    return manager.Allocate(size, 0, false);
}

namespace BSScript
{
class IVirtualMachine;

struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() {}
    TypeInfo(RawType type)
    {
        data.complexTypeInfo = 0;
        data.rawType = type;
    }

    TypeInfo& operator=(const TypeInfo& rhs)
    {
        data.complexTypeInfo = rhs.data.complexTypeInfo;
        return *this;
    }

    union
    {
        RawType rawType;
        void* complexTypeInfo;
    } data;
};

template <class T>
struct RawTypeOf;
template <>
struct RawTypeOf<void>
{
    static TypeInfo::RawType Get() { return TypeInfo::kNone; }
};
template <>
struct RawTypeOf<int>
{
    static TypeInfo::RawType Get() { return TypeInfo::kInt; }
};
template <>
struct RawTypeOf<unsigned>
{
    static TypeInfo::RawType Get() { return TypeInfo::kInt; }
};
template <>
struct RawTypeOf<float>
{
    static TypeInfo::RawType Get() { return TypeInfo::kFloat; }
};
template <>
struct RawTypeOf<bool>
{
    static TypeInfo::RawType Get() { return TypeInfo::kBool; }
};

class __declspec(novtable) IFunction
{
public:
    virtual const BSFixedString& GetName() const;

    uint32_t refCount;
};

struct ParamInfo
{
    BSFixedString name;
    TypeInfo type;
};

struct ParamTable
{
    ParamInfo* entries;
    uint16_t paramCount;
    uint16_t totalEntries;
};

typedef void NativeCallback();

// The out-of-line constructor of the shared base.
void FUN_14270da50(void* function, const char* name, const char* className, bool isStatic, uint32_t paramCount);

namespace NF_util
{
class NativeFunctionBase;
}
typedef NF_util::NativeFunctionBase* NativeConstructor(void* function, const char* name, const char* className, NativeCallback* callback,
                                                       const BSTSmartPointer<IVirtualMachine>& vm);

namespace NF_util
{
class __declspec(novtable) NativeFunctionBase : public IFunction
{
public:
    NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t paramCount)
    {
        FUN_14270da50(this, name, className, isStatic, paramCount);
    }
    // For the instantiations whose own constructor is out of line.
    NativeFunctionBase(NativeConstructor& construct, const char* name, const char* className, NativeCallback* callback,
                       const BSTSmartPointer<IVirtualMachine>& vm)
    {
        construct(this, name, className, callback, vm);
    }

    BSFixedString name;
    BSFixedString objName;
    BSFixedString stateName;
    TypeInfo retType;
    ParamTable descTable;
    bool isStatic;
    bool isCallableFromTasklet;
    bool isLatent;
    uint32_t userFlags;
    BSFixedString docString;
};
}

template <class Base, class R>
class NativeFunction0 : public NF_util::NativeFunctionBase
{
public:
    NativeFunction0(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(name, className, false, 0), callback(function)
    {
        MemoryContextScope scope(0x12);
        retType = TypeInfo(RawTypeOf<R>::Get());
    }
    NativeFunction0(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                    const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(construct, name, className, function, vm)
    {
    }

    virtual bool MarshallAndDispatch() const;

    NativeCallback* callback;
};

template <class Base, class R, class A1>
class NativeFunction1 : public NF_util::NativeFunctionBase
{
public:
    NativeFunction1(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(name, className, false, 1), callback(function)
    {
        MemoryContextScope scope(0x12);
        retType = TypeInfo(RawTypeOf<R>::Get());
        descTable.entries[0].type = TypeInfo(RawTypeOf<A1>::Get());
    }
    NativeFunction1(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                    const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(construct, name, className, function, vm)
    {
    }

    virtual bool MarshallAndDispatch() const;

    NativeCallback* callback;
};

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase
{
public:
    NativeFunction2(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(name, className, false, 2), callback(function)
    {
        MemoryContextScope scope(0x12);
        retType = TypeInfo(RawTypeOf<R>::Get());
        descTable.entries[0].type = TypeInfo(RawTypeOf<A1>::Get());
        descTable.entries[1].type = TypeInfo(RawTypeOf<A2>::Get());
    }
    NativeFunction2(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                    const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(construct, name, className, function, vm)
    {
    }

    virtual bool MarshallAndDispatch() const;

    NativeCallback* callback;
};

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NF_util::NativeFunctionBase
{
public:
    NativeFunction3(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(name, className, false, 3), callback(function)
    {
        MemoryContextScope scope(0x12);
        retType = TypeInfo(RawTypeOf<R>::Get());
        descTable.entries[0].type = TypeInfo(RawTypeOf<A1>::Get());
        descTable.entries[1].type = TypeInfo(RawTypeOf<A2>::Get());
        descTable.entries[2].type = TypeInfo(RawTypeOf<A3>::Get());
    }
    NativeFunction3(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                    const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(construct, name, className, function, vm)
    {
    }

    virtual bool MarshallAndDispatch() const;

    NativeCallback* callback;
};

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 : public NF_util::NativeFunctionBase
{
public:
    NativeFunction4(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(name, className, false, 4), callback(function)
    {
        MemoryContextScope scope(0x12);
        retType = TypeInfo(RawTypeOf<R>::Get());
        descTable.entries[0].type = TypeInfo(RawTypeOf<A1>::Get());
        descTable.entries[1].type = TypeInfo(RawTypeOf<A2>::Get());
        descTable.entries[2].type = TypeInfo(RawTypeOf<A3>::Get());
        descTable.entries[3].type = TypeInfo(RawTypeOf<A4>::Get());
    }
    NativeFunction4(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                    const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(construct, name, className, function, vm)
    {
    }

    virtual bool MarshallAndDispatch() const;

    NativeCallback* callback;
};

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase
{
public:
    NativeFunction5(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(name, className, false, 5), callback(function)
    {
        MemoryContextScope scope(0x12);
        retType = TypeInfo(RawTypeOf<R>::Get());
        descTable.entries[0].type = TypeInfo(RawTypeOf<A1>::Get());
        descTable.entries[1].type = TypeInfo(RawTypeOf<A2>::Get());
        descTable.entries[2].type = TypeInfo(RawTypeOf<A3>::Get());
        descTable.entries[3].type = TypeInfo(RawTypeOf<A4>::Get());
        descTable.entries[4].type = TypeInfo(RawTypeOf<A5>::Get());
    }
    NativeFunction5(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                    const BSTSmartPointer<IVirtualMachine>& vm) :
        NF_util::NativeFunctionBase(construct, name, className, function, vm)
    {
    }

    virtual bool MarshallAndDispatch() const;

    NativeCallback* callback;
};

template <class Base, class R>
class NativeLatentFunction0 : public NativeFunction0<Base, bool>
{
public:
    NativeLatentFunction0(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction0<Base, bool>(name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }
    NativeLatentFunction0(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                          const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction0<Base, bool>(construct, name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }

    virtual bool MarshallAndDispatch() const;
};

template <class Base, class R, class A1>
class NativeLatentFunction1 : public NativeFunction1<Base, bool, A1>
{
public:
    NativeLatentFunction1(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction1<Base, bool, A1>(name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }
    NativeLatentFunction1(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                          const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction1<Base, bool, A1>(construct, name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }

    virtual bool MarshallAndDispatch() const;
};

template <class Base, class R, class A1, class A2>
class NativeLatentFunction2 : public NativeFunction2<Base, bool, A1, A2>
{
public:
    NativeLatentFunction2(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction2<Base, bool, A1, A2>(name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }
    NativeLatentFunction2(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                          const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction2<Base, bool, A1, A2>(construct, name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }

    virtual bool MarshallAndDispatch() const;
};

template <class Base, class R, class A1, class A2, class A3>
class NativeLatentFunction3 : public NativeFunction3<Base, bool, A1, A2, A3>
{
public:
    NativeLatentFunction3(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction3<Base, bool, A1, A2, A3>(name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }
    NativeLatentFunction3(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                          const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction3<Base, bool, A1, A2, A3>(construct, name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }

    virtual bool MarshallAndDispatch() const;
};

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeLatentFunction4 : public NativeFunction4<Base, bool, A1, A2, A3, A4>
{
public:
    NativeLatentFunction4(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction4<Base, bool, A1, A2, A3, A4>(name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }
    NativeLatentFunction4(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                          const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction4<Base, bool, A1, A2, A3, A4>(construct, name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }

    virtual bool MarshallAndDispatch() const;
};

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeLatentFunction5 : public NativeFunction5<Base, bool, A1, A2, A3, A4, A5>
{
public:
    NativeLatentFunction5(const char* name, const char* className, NativeCallback* function, const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction5<Base, bool, A1, A2, A3, A4, A5>(name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }
    NativeLatentFunction5(NativeConstructor& construct, const char* name, const char* className, NativeCallback* function,
                          const BSTSmartPointer<IVirtualMachine>& vm) :
        NativeFunction5<Base, bool, A1, A2, A3, A4, A5>(construct, name, className, function, vm)
    {
        retType = TypeInfo(RawTypeOf<R>::Get());
        isLatent = true;
    }

    virtual bool MarshallAndDispatch() const;
};

class IVirtualMachine
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void BindNativeMethod(IFunction* function);
    virtual void Unknown28();
    virtual void SetCallableFromTasklets(const char* className, const char* functionName, bool callable);
};
}

namespace GameScript
{
// The scatter table of the animation callback manager.
struct AnimCallbackMap
{
    AnimCallbackMap();

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    const void* sentinel;
    uint64_t allocPad;
    void* entries;
};

struct AnimCallbackLock
{
    AnimCallbackLock() : owningThread(0), lockCount(0) {}

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

class AnimCallbackMgr
{
public:
    uint32_t pad00;
    AnimCallbackLock lock;
    uint32_t pad0C;
    AnimCallbackMap callbacks;
};
}

extern char DAT_14381d210[];
extern GameScript::AnimCallbackMgr* DAT_145adc8f8;
extern char DAT_145adee20[];

inline GameScript::AnimCallbackMap::AnimCallbackMap() : capacity(0), free(0), good(0), sentinel(DAT_14381d210), entries(0) {}

BSScript::NativeConstructor FUN_141422190;
BSScript::NativeConstructor FUN_141422270;
BSScript::NativeConstructor FUN_141422350;
BSScript::NativeConstructor FUN_141422430;
BSScript::NativeConstructor FUN_141422510;
BSScript::NativeConstructor FUN_1414225f0;
BSScript::NativeConstructor FUN_141422670;
BSScript::NativeConstructor FUN_141422770;
BSScript::NativeConstructor FUN_1414227f0;
BSScript::NativeConstructor FUN_141422870;
BSScript::NativeConstructor FUN_141422950;
BSScript::NativeConstructor FUN_141422a30;
BSScript::NativeConstructor FUN_141422b10;
BSScript::NativeConstructor FUN_141422bf0;
BSScript::NativeConstructor FUN_141422cd0;
BSScript::NativeConstructor FUN_141422db0;
BSScript::NativeConstructor FUN_141422e90;
BSScript::NativeConstructor FUN_141422f20;
BSScript::NativeConstructor FUN_141422fa0;
BSScript::NativeConstructor FUN_141423020;
BSScript::NativeConstructor FUN_141423620;
BSScript::NativeConstructor FUN_141423810;
BSScript::NativeConstructor FUN_141423910;
BSScript::NativeConstructor FUN_141423a10;
BSScript::NativeConstructor FUN_141423ab0;
BSScript::NativeConstructor FUN_141423bb0;
BSScript::NativeConstructor FUN_141423cb0;
BSScript::NativeConstructor FUN_141423d50;
BSScript::NativeConstructor FUN_141423e90;
BSScript::NativeConstructor FUN_141423f90;
BSScript::NativeConstructor FUN_141424030;
BSScript::NativeConstructor FUN_141424130;
BSScript::NativeConstructor FUN_141424230;
BSScript::NativeConstructor FUN_1414243b0;
BSScript::NativeConstructor FUN_1414244b0;
BSScript::NativeConstructor FUN_1414245b0;
BSScript::NativeConstructor FUN_141424650;
BSScript::NativeConstructor FUN_1414246f0;
BSScript::NativeConstructor FUN_1414247f0;
BSScript::NativeConstructor FUN_1414248f0;
BSScript::NativeConstructor FUN_1414249f0;
BSScript::NativeConstructor FUN_141424af0;
BSScript::NativeConstructor FUN_141424bf0;
BSScript::NativeConstructor FUN_141424c90;
BSScript::NativeConstructor FUN_141424d30;
BSScript::NativeConstructor FUN_141424dd0;
BSScript::NativeConstructor FUN_141424ed0;
BSScript::NativeConstructor FUN_141424fd0;
BSScript::NativeConstructor FUN_1414250d0;
BSScript::NativeConstructor FUN_1414251d0;
BSScript::NativeConstructor FUN_141425270;
BSScript::NativeConstructor FUN_141425380;
BSScript::NativeConstructor FUN_1414254a0;
BSScript::NativeConstructor FUN_1414255c0;
BSScript::NativeConstructor FUN_1414256e0;
BSScript::NativeConstructor FUN_141425800;
BSScript::NativeConstructor FUN_141425930;
BSScript::NativeConstructor FUN_141425ac0;
BSScript::NativeConstructor FUN_141425be0;
BSScript::NativeConstructor FUN_141425d70;
BSScript::NativeConstructor FUN_141425e40;
BSScript::NativeConstructor FUN_141425fe0;
BSScript::NativeConstructor FUN_141426110;
BSScript::NativeConstructor FUN_1414262b0;
BSScript::NativeConstructor FUN_1414263d0;
BSScript::NativeConstructor FUN_141426500;
BSScript::NativeConstructor FUN_1414265b0;
BSScript::NativeConstructor FUN_141426660;
BSScript::NativeConstructor FUN_141426710;
BSScript::NativeConstructor FUN_1414267c0;
BSScript::NativeConstructor FUN_141426870;
BSScript::NativeConstructor FUN_141426a00;
BSScript::NativeConstructor FUN_141426b20;
BSScript::NativeConstructor FUN_141426c40;
BSScript::NativeConstructor FUN_141426d60;
BSScript::NativeConstructor FUN_141426ef0;
BSScript::NativeConstructor FUN_141427080;
BSScript::NativeConstructor FUN_1414271a0;
BSScript::NativeConstructor FUN_1414272c0;
BSScript::NativeConstructor FUN_141427370;
BSScript::NativeConstructor FUN_141427430;
BSScript::NativeConstructor FUN_1414274f0;
BSScript::NativeConstructor FUN_141427730;
BSScript::NativeConstructor FUN_1414278c0;
BSScript::NativeConstructor FUN_141427a80;
BSScript::NativeConstructor FUN_141427b50;
BSScript::NativeConstructor FUN_141427ca0;
BSScript::NativeConstructor FUN_141427d70;
BSScript::NativeConstructor FUN_141427ec0;
BSScript::NativeConstructor FUN_141427f90;
BSScript::NativeConstructor FUN_1414280e0;
BSScript::NativeConstructor FUN_1414283f0;
BSScript::NativeConstructor FUN_141428540;
BSScript::NativeConstructor FUN_1414286a0;
BSScript::NativeConstructor FUN_141428870;
BSScript::NativeConstructor FUN_141428a40;
BSScript::NativeConstructor FUN_141428b30;
BSScript::NativeConstructor FUN_141428cc0;
BSScript::NativeConstructor FUN_141428e50;
BSScript::NativeConstructor FUN_141428ff0;
BSScript::NativeConstructor FUN_141429180;
BSScript::NativeConstructor FUN_141429300;
BSScript::NativeConstructor FUN_141429480;
BSScript::NativeConstructor FUN_141429610;
BSScript::NativeConstructor FUN_141429730;
BSScript::NativeConstructor FUN_141429850;
BSScript::NativeConstructor FUN_141429a20;
BSScript::NativeConstructor FUN_141429b60;
BSScript::NativeConstructor FUN_141429cf0;
BSScript::NativeConstructor FUN_141429f40;
BSScript::NativeConstructor FUN_14142a030;
BSScript::NativeConstructor FUN_14142a210;
BSScript::NativeConstructor FUN_14142a3f0;

BSScript::NativeCallback FUN_141402950;
BSScript::NativeCallback FUN_141402a10;
BSScript::NativeCallback FUN_141402b40;
BSScript::NativeCallback FUN_141402d40;
BSScript::NativeCallback FUN_141402f40;
BSScript::NativeCallback FUN_1414031d0;
BSScript::NativeCallback FUN_141403640;
BSScript::NativeCallback FUN_141403320;
BSScript::NativeCallback FUN_1414035c0;
BSScript::NativeCallback FUN_141403630;
BSScript::NativeCallback FUN_141403610;
BSScript::NativeCallback FUN_141403b10;
BSScript::NativeCallback FUN_141403bf0;
BSScript::NativeCallback FUN_141403d70;
BSScript::NativeCallback FUN_141403e00;
BSScript::NativeCallback FUN_141403ea0;
BSScript::NativeCallback FUN_141403f20;
BSScript::NativeCallback FUN_141403f90;
BSScript::NativeCallback FUN_141403fa0;
BSScript::NativeCallback FUN_141404090;
BSScript::NativeCallback FUN_1414036a0;
BSScript::NativeCallback FUN_141404100;
BSScript::NativeCallback FUN_141404240;
BSScript::NativeCallback FUN_1414041b0;
BSScript::NativeCallback FUN_141404440;
BSScript::NativeCallback FUN_141404520;
BSScript::NativeCallback FUN_141404620;
BSScript::NativeCallback FUN_141404960;
BSScript::NativeCallback FUN_141404d40;
BSScript::NativeCallback FUN_141404d70;
BSScript::NativeCallback FUN_141404ed0;
BSScript::NativeCallback FUN_141404f00;
BSScript::NativeCallback FUN_141405240;
BSScript::NativeCallback FUN_1414052d0;
BSScript::NativeCallback FUN_141405500;
BSScript::NativeCallback FUN_141405530;
BSScript::NativeCallback FUN_1414055e0;
BSScript::NativeCallback FUN_141405740;
BSScript::NativeCallback FUN_141405770;
BSScript::NativeCallback FUN_141405b00;
BSScript::NativeCallback FUN_141405e70;
BSScript::NativeCallback FUN_141405f60;
BSScript::NativeCallback FUN_141406050;
BSScript::NativeCallback FUN_141406110;
BSScript::NativeCallback FUN_141406190;
BSScript::NativeCallback FUN_141406510;
BSScript::NativeCallback FUN_141406530;
BSScript::NativeCallback FUN_141406550;
BSScript::NativeCallback FUN_141406570;
BSScript::NativeCallback FUN_141406620;
BSScript::NativeCallback FUN_1414066d0;
BSScript::NativeCallback FUN_141406780;
BSScript::NativeCallback FUN_141406840;
BSScript::NativeCallback FUN_1414068e0;
BSScript::NativeCallback FUN_141416250;
BSScript::NativeCallback FUN_141416260;
BSScript::NativeCallback FUN_1414068f0;
BSScript::NativeCallback FUN_141416280;
BSScript::NativeCallback FUN_1414162a0;
BSScript::NativeCallback FUN_1414069a0;
BSScript::NativeCallback FUN_141406a60;
BSScript::NativeCallback FUN_141406bb0;
BSScript::NativeCallback FUN_1414162b0;
BSScript::NativeCallback FUN_141406c00;
BSScript::NativeCallback FUN_141406c30;
BSScript::NativeCallback FUN_141406c60;
BSScript::NativeCallback FUN_1414162c0;
BSScript::NativeCallback FUN_141406c70;
BSScript::NativeCallback FUN_141406ca0;
BSScript::NativeCallback FUN_1414162d0;
BSScript::NativeCallback FUN_141406cf0;
BSScript::NativeCallback FUN_141406f40;
BSScript::NativeCallback FUN_1414070b0;
BSScript::NativeCallback FUN_1414070f0;
BSScript::NativeCallback FUN_141407250;
BSScript::NativeCallback FUN_141407280;
BSScript::NativeCallback FUN_1414072f0;
BSScript::NativeCallback FUN_1414162f0;
BSScript::NativeCallback FUN_141407300;
BSScript::NativeCallback FUN_141407310;
BSScript::NativeCallback FUN_141407320;
BSScript::NativeCallback FUN_141407330;
BSScript::NativeCallback FUN_1414073d0;
BSScript::NativeCallback FUN_141406360;
BSScript::NativeCallback FUN_141407470;
BSScript::NativeCallback FUN_1414075f0;
BSScript::NativeCallback FUN_141407af0;
BSScript::NativeCallback FUN_141407a50;
BSScript::NativeCallback FUN_141407dd0;
BSScript::NativeCallback FUN_141416300;
BSScript::NativeCallback FUN_141416310;
BSScript::NativeCallback FUN_141407f30;
BSScript::NativeCallback FUN_141407fb0;
BSScript::NativeCallback FUN_141408030;
BSScript::NativeCallback FUN_141407880;
BSScript::NativeCallback FUN_141407970;
BSScript::NativeCallback FUN_141416320;
BSScript::NativeCallback FUN_141408110;
BSScript::NativeCallback FUN_141416330;
BSScript::NativeCallback FUN_141408160;
BSScript::NativeCallback FUN_1414081d0;
BSScript::NativeCallback FUN_141416340;
BSScript::NativeCallback FUN_1414085f0;
BSScript::NativeCallback FUN_141408740;
BSScript::NativeCallback FUN_1414088c0;
BSScript::NativeCallback FUN_141408990;
BSScript::NativeCallback FUN_141408a30;
BSScript::NativeCallback FUN_141408ad0;
BSScript::NativeCallback FUN_141408b00;
BSScript::NativeCallback FUN_141408b90;
BSScript::NativeCallback FUN_141408bc0;
BSScript::NativeCallback FUN_141408be0;
BSScript::NativeCallback FUN_1414036c0;
BSScript::NativeCallback FUN_141416360;
BSScript::NativeCallback FUN_141416370;
BSScript::NativeCallback FUN_141416380;
BSScript::NativeCallback FUN_141416390;
BSScript::NativeCallback FUN_141408ca0;
BSScript::NativeCallback FUN_141408d80;
BSScript::NativeCallback FUN_1414163a0;
BSScript::NativeCallback FUN_141408dd0;
BSScript::NativeCallback FUN_141408e40;
BSScript::NativeCallback FUN_141408e70;
BSScript::NativeCallback FUN_141408ea0;
BSScript::NativeCallback FUN_141408f10;
BSScript::NativeCallback FUN_141408f30;
BSScript::NativeCallback FUN_141408f40;
BSScript::NativeCallback FUN_141408fb0;
BSScript::NativeCallback FUN_141409050;
BSScript::NativeCallback FUN_141409120;
BSScript::NativeCallback FUN_1414093e0;
BSScript::NativeCallback FUN_1414094b0;
BSScript::NativeCallback FUN_1414094d0;
BSScript::NativeCallback FUN_1414163b0;
BSScript::NativeCallback FUN_141409580;
BSScript::NativeCallback FUN_141409690;
BSScript::NativeCallback FUN_1414097a0;
BSScript::NativeCallback FUN_141409a60;
BSScript::NativeCallback FUN_141409c50;
BSScript::NativeCallback FUN_141409e40;
BSScript::NativeCallback FUN_14140a380;
BSScript::NativeCallback FUN_14140a4f0;
BSScript::NativeCallback FUN_14140a6b0;
BSScript::NativeCallback FUN_1414163e0;
BSScript::NativeCallback FUN_141416400;
BSScript::NativeCallback FUN_14140b0e0;
BSScript::NativeCallback FUN_14140b360;
BSScript::NativeCallback FUN_14140b720;
BSScript::NativeCallback FUN_14140b960;
BSScript::NativeCallback FUN_14140bb10;
BSScript::NativeCallback FUN_14140bd60;
BSScript::NativeCallback FUN_14140bf30;
BSScript::NativeCallback FUN_14140c030;
BSScript::NativeCallback FUN_14140c1b0;
BSScript::NativeCallback FUN_14140c540;
BSScript::NativeCallback FUN_14140c6e0;
BSScript::NativeCallback FUN_14140c7c0;
BSScript::NativeCallback FUN_14140ca00;
BSScript::NativeCallback FUN_14140cba0;
BSScript::NativeCallback FUN_14140cde0;
BSScript::NativeCallback FUN_14140ce90;
BSScript::NativeCallback FUN_14140cf00;
BSScript::NativeCallback FUN_14140d0d0;
BSScript::NativeCallback FUN_14140d1f0;
BSScript::NativeCallback FUN_14140d410;
BSScript::NativeCallback FUN_14140d630;
BSScript::NativeCallback FUN_14140d900;
BSScript::NativeCallback FUN_14140d990;
BSScript::NativeCallback FUN_14140d9c0;
BSScript::NativeCallback FUN_14140db60;
BSScript::NativeCallback FUN_14140db90;
BSScript::NativeCallback FUN_14140dbb0;
BSScript::NativeCallback FUN_14140dce0;
BSScript::NativeCallback FUN_14140dee0;
BSScript::NativeCallback FUN_1414036d0;
BSScript::NativeCallback FUN_14140e300;
BSScript::NativeCallback FUN_14140e360;
BSScript::NativeCallback FUN_14140e410;
BSScript::NativeCallback FUN_14140e4f0;
BSScript::NativeCallback FUN_14140e530;
BSScript::NativeCallback FUN_14140e5b0;
BSScript::NativeCallback FUN_14140e750;
BSScript::NativeCallback FUN_14140e8e0;
BSScript::NativeCallback FUN_14140eb30;
BSScript::NativeCallback FUN_14140ebd0;
BSScript::NativeCallback FUN_14140ec70;
BSScript::NativeCallback FUN_14140ed10;
BSScript::NativeCallback FUN_1414036f0;
BSScript::NativeCallback FUN_141416420;
BSScript::NativeCallback FUN_14140ed50;
BSScript::NativeCallback FUN_14140ef10;
BSScript::NativeCallback FUN_14140f010;
BSScript::NativeCallback FUN_14140f1a0;
BSScript::NativeCallback FUN_141416440;
BSScript::NativeCallback FUN_14140f200;
BSScript::NativeCallback FUN_14140f280;
BSScript::NativeCallback FUN_14140f510;
BSScript::NativeCallback FUN_141416460;
BSScript::NativeCallback FUN_14140f760;
BSScript::NativeCallback FUN_14140f810;
BSScript::NativeCallback FUN_14140f8a0;
BSScript::NativeCallback FUN_14140fa40;
BSScript::NativeCallback FUN_14140fc70;
BSScript::NativeCallback FUN_14140fcf0;
BSScript::NativeCallback FUN_14140fd50;
BSScript::NativeCallback FUN_14140fdb0;
BSScript::NativeCallback FUN_14140ff30;
BSScript::NativeCallback FUN_1414101d0;
BSScript::NativeCallback FUN_1414104e0;
BSScript::NativeCallback FUN_141410580;
BSScript::NativeCallback FUN_1414106f0;
BSScript::NativeCallback FUN_1414107a0;
BSScript::NativeCallback FUN_141410b40;
BSScript::NativeCallback FUN_141410a30;
BSScript::NativeCallback FUN_141410c90;

namespace GameScript
{
using namespace BSScript;

// src: PC_PDB_2019 0x141410e40
void BindTESObjectREFRToScript(const BSTSmartPointer<IVirtualMachine>& apVM)
{
    MemoryContextScope scope(0x17);
    if (!DAT_145adc8f8) {
        DAT_145adc8f8 = reinterpret_cast<AnimCallbackMgr*>(DAT_145adee20);
        new (DAT_145adee20) AnimCallbackMgr;
        DAT_145adc8f8 = reinterpret_cast<AnimCallbackMgr*>(DAT_145adee20);
    }


    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_1414274f0(storage, "Activate", "ObjectReference", FUN_141402950, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424dd0(storage, "AddDependentAnimatedObjectReference", "ObjectReference", FUN_141402a10, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction3<TESObjectREFR, void, GameScript::FormOrInventoryObj, unsigned, bool>(FUN_1414283f0, "AddItem", "ObjectReference", FUN_141402b40, apVM));
    apVM->SetCallableFromTasklets("ObjectReference", "AddItem", true);
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141423910(storage, "AddKeyword", "ObjectReference", FUN_141402d40, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "AddKeyword", true);
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141425270(storage, "AddTextReplacementData", "ObjectReference", FUN_141402f40, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction1<TESObjectREFR, void, bool>("AddToMap", "ObjectReference", FUN_1414031d0, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141429730(storage, "ApplyConveyorBelt", "ObjectReference", FUN_141403640, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction4<TESObjectREFR, void, float, float, float, float>(FUN_141428a40, "ApplyHavokImpulse", "ObjectReference", FUN_141403320, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141429610(storage, "ApplyFanMotor", "ObjectReference", FUN_1414035c0, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, bool>("IsFanMotorOn", "ObjectReference", FUN_141403630, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction1<TESObjectREFR, void, bool>("FanMotorOn", "ObjectReference", FUN_141403610, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141425800(storage, "AttachMod", "ObjectReference", FUN_141403b10, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141427730(storage, "AttachModToInventoryItem", "ObjectReference", FUN_141403bf0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_1414246f0(storage, "AttachTo", "ObjectReference", FUN_141403d70, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction2<TESObjectREFR, void, bool, bool>("BlockActivation", "ObjectReference", FUN_141403e00, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction1<TESObjectREFR, unsigned, unsigned>("CalculateEncounterLevel", "ObjectReference", FUN_141403ea0, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, bool>("CanFastTravelToMarker", "ObjectReference", FUN_141403f20, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, bool>("CanProduceForWorkshop", "ObjectReference", FUN_141403f90, apVM));
    apVM->SetCallableFromTasklets("ObjectReference", "CanProduceForWorkshop", true);
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction0<TESObjectREFR, void>("ClearDestruction", "ObjectReference", FUN_141403fa0, apVM));
    apVM->SetCallableFromTasklets("ObjectReference", "ClearDestruction", true);
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, void>("ClearFromOldLocations", "ObjectReference", FUN_141404090, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction1<TESObjectREFR, void, bool>("ConveyorBeltOn", "ObjectReference", FUN_1414036a0, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141425930(storage, "CountActorsLinkedToMe", "ObjectReference", FUN_141404100, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141425ac0(storage, "CountLinkedRefChain", "ObjectReference", FUN_141404240, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141425930(storage, "CountRefsLinkedToMe", "ObjectReference", FUN_1414041b0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141426b20(storage, "CreateDetectionEvent", "ObjectReference", FUN_141404440, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction1<TESObjectREFR, void, float>("DamageObject", "ObjectReference", FUN_141404520, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141427080(storage, "DamageValue", "ObjectReference", FUN_141404620, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction0<TESObjectREFR, void>("Delete", "ObjectReference", FUN_141404960, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction1<TESObjectREFR, void, bool>("Disable", "ObjectReference", FUN_141404d40, apVM));
    apVM->SetCallableFromTasklets("ObjectReference", "Disable", true);
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141426c40(storage, "DisableLinkChain", "ObjectReference", FUN_141404d70, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "DisableNoWait", "ObjectReference", FUN_141404ed0, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "DisableNoWait", true);
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction1<GameScript::RefrOrInventoryObj, void, bool>(FUN_141423cb0, "Drop", "ObjectReference", FUN_141404f00, apVM));
    apVM->SetCallableFromTasklets("ObjectReference", "Drop", true);
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_14142a030(storage, "DropFirstObject", "ObjectReference", FUN_141405240, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_14142a210(storage, "DropObject", "ObjectReference", FUN_1414052d0, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction1<TESObjectREFR, void, bool>(FUN_1414251d0, "Enable", "ObjectReference", FUN_141405500, apVM));
    apVM->SetCallableFromTasklets("ObjectReference", "Enable", true);
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "EnableFastTravel", "ObjectReference", FUN_141405530, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141426c40(storage, "EnableLinkChain", "ObjectReference", FUN_1414055e0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "EnableNoWait", "ObjectReference", FUN_141405740, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "EnableNoWait", true);
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_1414262b0(storage, "FindAllReferencesOfType", "ObjectReference", FUN_141405770, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_1414262b0(storage, "FindAllReferencesWithKeyword", "ObjectReference", FUN_141405b00, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction0<TESObjectREFR, void>("ForceAddRagdollToWorld", "ObjectReference", FUN_141405e70, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeLatentFunction0<TESObjectREFR, void>("ForceRemoveRagdollFromWorld", "ObjectReference", FUN_141405f60, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422430(storage, "GetActorOwner", "ObjectReference", FUN_141406050, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422190(storage, "GetActorRefOwner", "ObjectReference", FUN_141406110, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "GetActorRefOwner", true);
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141425e40(storage, "GetActorsLinkedToMe", "ObjectReference", FUN_141406190, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, float>("GetAngleX", "ObjectReference", FUN_141406510, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, float>("GetAngleY", "ObjectReference", FUN_141406530, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, float>("GetAngleZ", "ObjectReference", FUN_141406550, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424c90(storage, "GetAnimationVariableBool", "ObjectReference", FUN_141406570, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141423d50(storage, "GetAnimationVariableInt", "ObjectReference", FUN_141406620, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141423f90(storage, "GetAnimationVariableFloat", "ObjectReference", FUN_1414066d0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422350(storage, "GetBaseObject", "ObjectReference", FUN_141406780, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424130(storage, "GetBaseValue", "ObjectReference", FUN_141406840, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "GetBaseValue", true);
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, int>("GetCurrentDestructionStage", "ObjectReference", FUN_1414068e0, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422950(storage, "GetCurrentLocation", "ObjectReference", FUN_141416250, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422a30(storage, "GetCurrentScene", "ObjectReference", FUN_141416260, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424030(storage, "GetDistance", "ObjectReference", FUN_1414068f0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422950(storage, "GetEditorLocation", "ObjectReference", FUN_141416280, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422870(storage, "GetEncounterZone", "ObjectReference", FUN_1414162a0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422270(storage, "GetFactionOwner", "ObjectReference", FUN_1414069a0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424030(storage, "GetHeadingAngle", "ObjectReference", FUN_141406a60, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, float>("GetHeight", "ObjectReference", FUN_141406bb0, apVM));
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, int>("GetInventoryValue", "ObjectReference", FUN_1414162b0, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141423e90(storage, "GetItemCount", "ObjectReference", FUN_141406c00, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141423e90(storage, "GetComponentCount", "ObjectReference", FUN_141406c30, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422510(storage, "GetContainer", "ObjectReference", FUN_141406c60, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "GetContainer", true);
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, float>("GetItemHealthPercent", "ObjectReference", FUN_1414162c0, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422bf0(storage, "GetKey", "ObjectReference", FUN_141406c70, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, float>("GetLength", "ObjectReference", FUN_141406ca0, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141424230(storage, "GetLinkedRef", "ObjectReference", FUN_1414162d0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141425fe0(storage, "GetLinkedRefChain", "ObjectReference", FUN_141406cf0, apVM) : 0);
    }
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_1414244b0(storage, "GetLinkedRefChildren", "ObjectReference", FUN_141406f40, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, int>("GetLockLevel", "ObjectReference", FUN_1414070b0, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141422e90(storage, "GetLocRefTypes", "ObjectReference", FUN_1414070f0, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, float>("GetMass", "ObjectReference", FUN_141407250, apVM));
    {
        void* storage = MemoryManager::Instance().Allocate(0x58, 0, false);
        apVM->BindNativeMethod(storage ? FUN_141425be0(storage, "GetNthLinkedRef", "ObjectReference", FUN_141407280, apVM) : 0);
    }
    apVM->BindNativeMethod(new (MemoryManager::Instance().Allocate(0x58, 0, false)) NativeFunction0<TESObjectREFR, unsigned>("GetOpenState", "ObjectReference", FUN_1414072f0, apVM));
    {
        void* storage = AllocateFromInstance(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422cd0(storage, "GetParentCell", "ObjectReference", FUN_1414162f0, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateFromInstance(0x58)) NativeFunction0<TESObjectREFR, float>("GetPositionX", "ObjectReference", FUN_141407300, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeFunction0<TESObjectREFR, float>("GetPositionY", "ObjectReference", FUN_141407310, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeFunction0<TESObjectREFR, float>("GetPositionZ", "ObjectReference", FUN_141407320, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414227f0(storage, "GetRadioFrequency", "ObjectReference", FUN_141407330, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "GetRadioFrequency", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414227f0(storage, "GetRadioVolume", "ObjectReference", FUN_1414073d0, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "GetRadioVolume", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426110(storage, "GetRefsLinkedToMe", "ObjectReference", FUN_141406360, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424130(storage, "GetResourceDamage", "ObjectReference", FUN_141407470, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141425d70(storage, "GetSafePosition", "ObjectReference", FUN_1414075f0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414243b0(storage, "GetWorkshopOwnedObjects", "ObjectReference", FUN_141407af0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424130(storage, "GetWorkshopResourceDamage", "ObjectReference", FUN_141407a50, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414263d0(storage, "GetWorkshopResourceObjects", "ObjectReference", FUN_141407dd0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414227f0(storage, "GetScale", "ObjectReference", FUN_141416300, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422770(storage, "GetTriggerObjectCount", "ObjectReference", FUN_141416310, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422cd0(storage, "GetTeleportCell", "ObjectReference", FUN_141407f30, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422cd0(storage, "GetTransitionCell", "ObjectReference", FUN_141407fb0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414227f0(storage, "GetTransmitterDistance", "ObjectReference", FUN_141408030, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424130(storage, "GetValue", "ObjectReference", FUN_141407880, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "GetValue", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424130(storage, "GetValuePercentage", "ObjectReference", FUN_141407970, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422b10(storage, "GetVoiceType", "ObjectReference", FUN_141416320, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414227f0(storage, "GetWidth", "ObjectReference", FUN_141408110, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422db0(storage, "GetWorldSpace", "ObjectReference", FUN_141416330, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422670(storage, "HasActorRefOwner", "ObjectReference", FUN_141408160, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141427f90(storage, "HasDirectLOS", "ObjectReference", FUN_1414081d0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424fd0(storage, "HasEffectKeyword", "ObjectReference", FUN_141416340, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141423ab0(storage, "HasKeyword", "ObjectReference", FUN_1414085f0, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "HasKeyword", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141423bb0(storage, "HasKeywordInFormList", "ObjectReference", FUN_141408740, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424c90(storage, "HasNode", "ObjectReference", FUN_1414088c0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414250d0(storage, "HasLocRefType", "ObjectReference", FUN_141408990, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424dd0(storage, "HasSharedPowerGrid", "ObjectReference", FUN_141408a30, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "IgnoreFriendlyHits", "ObjectReference", FUN_141408ad0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422f20(storage, "InterruptCast", "ObjectReference", FUN_141408b00, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422670(storage, "Is3DLoaded", "ObjectReference", FUN_141408b90, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424dd0(storage, "IsActivateChild", "ObjectReference", FUN_141408bc0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsActivationBlocked", "ObjectReference", FUN_141408be0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsConveyorBeltOn", "ObjectReference", FUN_1414036c0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsCreated", "ObjectReference", FUN_141416360, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeFunction0<TESObjectREFR, bool>("IsDeleted", "ObjectReference", FUN_141416370, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeFunction0<TESObjectREFR, bool>("IsDestroyed", "ObjectReference", FUN_141416380, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeFunction0<TESObjectREFR, bool>("IsDisabled", "ObjectReference", FUN_141416390, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414251d0(storage, "IsFurnitureInUse", "ObjectReference", FUN_141408ca0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141427430(storage, "IsFurnitureMarkerInUse", "ObjectReference", FUN_141408d80, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeFunction0<TESObjectREFR, bool>("IsIgnoringFriendlyHits", "ObjectReference", FUN_1414163a0, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsInDialogueWithPlayer", "ObjectReference", FUN_141408dd0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsLockBroken", "ObjectReference", FUN_141408e40, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsLocked", "ObjectReference", FUN_141408e70, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsMapMarkerVisible", "ObjectReference", FUN_141408ea0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424ed0(storage, "IsOwnedBy", "ObjectReference", FUN_141408f10, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsPowered", "ObjectReference", FUN_141408f30, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422670(storage, "IsQuestItem", "ObjectReference", FUN_141408f40, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsRadioOn", "ObjectReference", FUN_141408fb0, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "IsRadioOn", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424dd0(storage, "IsRefInTransitionCell", "ObjectReference", FUN_141409050, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422fa0(storage, "IsTeleportAreaLoaded", "ObjectReference", FUN_141409120, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424dd0(storage, "IsWithinBuildableArea", "ObjectReference", FUN_1414093e0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414267c0(storage, "KnockAreaEffect", "ObjectReference", FUN_1414094b0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414272c0(storage, "Lock", "ObjectReference", FUN_1414094d0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141429180(storage, "MakeRadioReceiver", "ObjectReference", FUN_1414163b0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141428540(storage, "MakeTransmitterRepeater", "ObjectReference", FUN_141409580, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141427080(storage, "ModValue", "ObjectReference", FUN_141409690, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction5<GameScript::RefrOrInventoryObj, void, GameScript::RefrOrInventoryObj, float, float, float, bool>(FUN_141428ff0, "MoveTo", "ObjectReference", FUN_1414097a0, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction0<GameScript::RefrOrInventoryObj, void>("MoveToMyEditorLocation", "ObjectReference", FUN_141409a60, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction0<GameScript::RefrOrInventoryObj, void>(FUN_141422670, "MoveToNearestNavmeshLocation", "ObjectReference", FUN_141409c50, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, TESObjectREFR*, const BSFixedString&, const BSFixedString&>(FUN_141427b50, "MoveToNode", "ObjectReference", FUN_141409e40, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_14142a3f0(storage, "OpenWorkshopSettlementMenu", "ObjectReference", FUN_14140a380, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141429f40(storage, "OpenWorkshopSettlementMenuEx", "ObjectReference", FUN_14140a4f0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141423020(storage, "RaidTargetsAvailable", "ObjectReference", FUN_14140a6b0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422f20(storage, "PauseAudio", "ObjectReference", FUN_1414163e0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422f20(storage, "ResumeAudio", "ObjectReference", FUN_141416400, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141428e50(storage, "PlaceAtMe", "ObjectReference", FUN_14140b0e0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414278c0(storage, "PlaceActorAtMe", "ObjectReference", FUN_14140b360, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141429850(storage, "PlaceAtNode", "ObjectReference", FUN_14140b720, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424c90(storage, "PlayAnimation", "ObjectReference", FUN_14140b960, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction2<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&>(FUN_141427370, "PlayAnimationAndWait", "ObjectReference", FUN_14140bb10, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141427ec0(storage, "PlayGamebryoAnimation", "ObjectReference", FUN_14140bd60, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141429b60(storage, "PlayImpactEffect", "ObjectReference", FUN_14140bf30, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141427d70(storage, "PlaySyncedAnimationSS", "ObjectReference", FUN_14140c030, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction5<TESObjectREFR, bool, const BSFixedString&, const BSFixedString&, TESObjectREFR*, const BSFixedString&, const BSFixedString&>(FUN_141429480, "PlaySyncedAnimationAndWaitSS", "ObjectReference", FUN_14140c1b0, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426500(storage, "PlayTerrainEffect", "ObjectReference", FUN_14140c540, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422f20(storage, "PreloadExteriorCell", "ObjectReference", FUN_14140c6e0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422f20(storage, "PreloadTargetArea", "ObjectReference", FUN_14140c7c0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141423620(storage, "ProcessTrapHit", "ObjectReference", FUN_14140ca00, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141425380(storage, "PushActorAway", "ObjectReference", FUN_14140cba0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422f20(storage, "RecalculateResources", "ObjectReference", FUN_14140cde0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426a00(storage, "RemoveAllItems", "ObjectReference", FUN_14140ce90, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction3<TESObjectREFR, void, BGSComponent*, unsigned, bool>(FUN_1414280e0, "RemoveComponents", "ObjectReference", FUN_14140cf00, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424dd0(storage, "RemoveDependentAnimatedObjectReference", "ObjectReference", FUN_14140d0d0, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction4<TESObjectREFR, void, GameScript::FormOrInventoryObj, int, bool, TESObjectREFR*>(FUN_141428cc0, "RemoveItem", "ObjectReference", FUN_14140d1f0, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction4<TESObjectREFR, void, TESForm*, unsigned, bool, TESObjectREFR*>(FUN_141428b30, "RemoveItemByComponent", "ObjectReference", FUN_14140d410, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141423910(storage, "RemoveKeyword", "ObjectReference", FUN_14140d630, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "RemoveKeyword", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414225f0(storage, "RemoveAllMods", "ObjectReference", FUN_14140d900, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424af0(storage, "RemoveAllModsFromInventoryItem", "ObjectReference", FUN_14140d990, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141423810(storage, "RemoveMod", "ObjectReference", FUN_14140d9c0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426ef0(storage, "RemoveModFromInventoryItem", "ObjectReference", FUN_14140db60, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422f20(storage, "Repair", "ObjectReference", FUN_14140db90, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction1<TESObjectREFR, void, TESObjectREFR*>(FUN_141424dd0, "Reset", "ObjectReference", FUN_14140dbb0, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141423910(storage, "ResetKeyword", "ObjectReference", FUN_14140dce0, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "ResetKeyword", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141427080(storage, "RestoreValue", "ObjectReference", FUN_14140dee0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "ReverseConveyorBelt", "ObjectReference", FUN_1414036d0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141428870(storage, "Say", "ObjectReference", FUN_14140e300, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414286a0(storage, "SayCustom", "ObjectReference", FUN_14140e360, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414247f0(storage, "SendStealAlarm", "ObjectReference", FUN_14140e410, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414249f0(storage, "SetActivateTextOverride", "ObjectReference", FUN_14140e4f0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414247f0(storage, "SetActorCause", "ObjectReference", FUN_14140e530, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414256e0(storage, "SetActorOwner", "ObjectReference", FUN_14140e5b0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414254a0(storage, "SetActorRefOwner", "ObjectReference", FUN_14140e750, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, float, float, float>(FUN_141427a80, "SetAngle", "ObjectReference", FUN_14140e8e0, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426710(storage, "SetAnimationVariableBool", "ObjectReference", FUN_14140eb30, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426660(storage, "SetAnimationVariableFloat", "ObjectReference", FUN_14140ebd0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414265b0(storage, "SetAnimationVariableInt", "ObjectReference", FUN_14140ec70, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426c40(storage, "SetAttractionActive", "ObjectReference", FUN_14140ed10, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141427ca0(storage, "SetConveyorBeltVelocity", "ObjectReference", FUN_1414036f0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "SetDestroyed", "ObjectReference", FUN_141416420, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414246f0(storage, "SetDirectAtTarget", "ObjectReference", FUN_14140ed50, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction1<TESObjectREFR, void, float>(FUN_141424d30, "SetScale", "ObjectReference", FUN_14140ef10, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414255c0(storage, "SetFactionOwner", "ObjectReference", FUN_14140f010, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "SetHarvested", "ObjectReference", FUN_14140f1a0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426870(storage, "SetLinkedRef", "ObjectReference", FUN_141416440, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414245b0(storage, "SetLockLevel", "ObjectReference", FUN_14140f200, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141426d60(storage, "SetLocRefType", "ObjectReference", FUN_14140f280, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction2<TESObjectREFR, void, unsigned, bool>(FUN_141427430, "SetMotionType", "ObjectReference", FUN_14140f510, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "SetNoFavorAllowed", "ObjectReference", FUN_141416460, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "SetOpen", "ObjectReference", FUN_14140f760, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414248f0(storage, "SetPersistLoc", "ObjectReference", FUN_14140f810, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141423a10(storage, "SetPlayerHasTaken", "ObjectReference", FUN_14140f8a0, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction3<GameScript::RefrOrInventoryObj, void, float, float, float>(FUN_141427a80, "SetPosition", "ObjectReference", FUN_14140fa40, apVM));
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "SetRadioOn", "ObjectReference", FUN_14140fc70, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "SetRadioOn", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424650(storage, "SetRadioFrequency", "ObjectReference", FUN_14140fcf0, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "SetRadioFrequency", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424650(storage, "SetRadioVolume", "ObjectReference", FUN_14140fd50, apVM) : 0);
    }
    apVM->SetCallableFromTasklets("ObjectReference", "SetRadioVolume", true);
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141427080(storage, "SetValue", "ObjectReference", FUN_14140fdb0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141429cf0(storage, "SplineTranslateTo", "ObjectReference", FUN_14140ff30, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141429300(storage, "SplineTranslateToRefNode", "ObjectReference", FUN_1414101d0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141424bf0(storage, "StartWorkshop", "ObjectReference", FUN_1414104e0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141422f20(storage, "StopTranslation", "ObjectReference", FUN_141410580, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_1414271a0(storage, "StoreInWorkshop", "ObjectReference", FUN_1414106f0, apVM) : 0);
    }
    {
        void* storage = AllocateDefaultAlignedBytes(0x58);
        apVM->BindNativeMethod(storage ? FUN_141429a20(storage, "TranslateTo", "ObjectReference", FUN_1414107a0, apVM) : 0);
    }
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction0<GameScript::RefrOrInventoryObj, bool>(FUN_141422670, "WaitFor3DLoad", "ObjectReference", FUN_141410b40, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction1<TESObjectREFR, bool, const BSFixedString&>(FUN_141424c90, "WaitForAnimationEvent", "ObjectReference", FUN_141410a30, apVM));
    apVM->BindNativeMethod(new (AllocateDefaultAlignedBytes(0x58)) NativeLatentFunction0<TESObjectREFR, void>(FUN_141422fa0, "WaitForWorkshopResourceRecalc", "ObjectReference", FUN_141410c90, apVM));
    apVM->SetCallableFromTasklets("ObjectReference", "WaitForWorkshopResourceRecalc", true);
}
}
}   // namespace f4m_141410e40
