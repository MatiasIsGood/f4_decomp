// src/f4staging/f4blk_1412c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <functional>

// @f4 0x1412c8170
namespace f4m_1412c8170 {
struct _1412c8170_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412c8170_TypePtr {
    _1412c8170_TypeInfo* ptr;
    _1412c8170_TypePtr() : ptr(0) {}
    ~_1412c8170_TypePtr() {
        _1412c8170_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412c8170_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412c8170_TypeInfo** out);
};

struct _1412c8170_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1412c8170_VarType* FUN_1426fcb40(_1412c8170_VarType* out, _1412c8170_TypePtr* ptr, bool arr);

// Resolves script object type 0x93 with fallback to raw type 1.
// src: reasoned name
_1412c8170_VarType* ResolveScriptVarType_1412c8170(_1412c8170_VarType* out, _1412c8170_VM* vm) {
    _1412c8170_TypePtr tp;
    _1412c8170_VarType tmp;
    _1412c8170_VarType def;
    _1412c8170_VarType* p;
    if (vm->ResolveType(0x93, &tp.ptr)) {
        p = FUN_1426fcb40(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1412c8170

// @f4 0x1412c8320
namespace f4m_1412c8320 {
class MemoryManager
{
public:
    void* Allocate(size_t aSize, uint32_t aAlignment, bool aAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apFence);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// current memory context of this thread
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t aContext) : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiOld; }
    uint32_t uiOld;
};

class BGSSoundCategorySnapshot;

namespace BSScript
{
    class IFunction
    {
    public:
        virtual ~IFunction();
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5
        };

        TypeInfo(RawType aType) : data(0) { eRawType = aType; }
        // assignment takes its source by value
        TypeInfo& operator=(TypeInfo aType)
        {
            data = aType.data;
            return *this;
        }

        union
        {
            RawType eRawType;
            uintptr_t data;
        };
    };

    class IVirtualMachine
    {
    public:
        virtual void v00();
        virtual void v01();
        virtual void v02();
        virtual void v03();
        virtual void v04();
        virtual void v05();
        virtual void v06();
        virtual void v07();
        virtual void v08();
        virtual void v09();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual void v24();
        virtual void v25();
        virtual void v26();
        virtual void BindNativeMethod(IFunction* apFunction);
    };

    struct ParamEntry
    {
        const char* pName;
        TypeInfo kType;
    };

    namespace Internal
    {
        class VDescTable
        {
        public:
            ParamEntry* pEntries;     // +0x00
            uint16_t uiParamCount;    // +0x08
            uint16_t uiTotalEntries;  // +0x0a
        };
    }

    namespace NF_util
    {
        class NativeFunctionBase : public IFunction
        {
        public:
            static void* operator new(size_t aSize)
            {
                return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
            }
            static void operator delete(void* apMemory);

            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* apName, const char* apObjName, bool abIsStatic, uint32_t auiNumParams);

        public:
            void* pName;            // +0x08
            void* pObjName;         // +0x10
            void* pStateName;       // +0x18
            void* pUnk20;           // +0x20
            TypeInfo kRetType;      // +0x28
            Internal::VDescTable kDescTable;  // +0x30
            uint64_t uiUnk40;       // +0x40
            uint64_t uiUnk48;       // +0x48
        };
    }

    template <class Base, class R>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef R (*CallbackType)(Base*);

        NativeFunction0(const char* apName, const char* apObjName, CallbackType apCallback)
            : NF_util::NativeFunctionBase(apName, apObjName, false, 0), pCallback(apCallback)
        {
            MemoryContextScope scope(0x12);
            kRetType = TypeInfo(TypeInfo::kNone);
        }
        virtual ~NativeFunction0();

        CallbackType pCallback;  // +0x50
    };

    template <class Base, class R, class T1>
    class NativeFunction1 : public NF_util::NativeFunctionBase
    {
    public:
        typedef R (*CallbackType)(Base*, T1);

        NativeFunction1(const char* apName, const char* apObjName, CallbackType apCallback)
            : NF_util::NativeFunctionBase(apName, apObjName, false, 1), pCallback(apCallback)
        {
            MemoryContextScope scope(0x12);
            kRetType = TypeInfo(TypeInfo::kNone);
            kDescTable.pEntries[0].kType = TypeInfo(TypeInfo::kFloat);
        }
        virtual ~NativeFunction1();

        CallbackType pCallback;  // +0x50
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

void FUN_1412c82d0(BGSSoundCategorySnapshot* apSnapshot, float afTime);
void FUN_1412c82f0(BGSSoundCategorySnapshot* apSnapshot);

namespace GameScript
{
    // src: PC_PDB_2019 0x1412c8320
    void BindBGSSoundCategorySnapshotToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
    {
        MemoryContextScope scope(0x17);
        apVM->BindNativeMethod(new BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>(
            "Push", "SoundCategorySnapshot", FUN_1412c82d0));
        apVM->BindNativeMethod(new BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>(
            "Remove", "SoundCategorySnapshot", FUN_1412c82f0));
    }
}
}   // namespace f4m_1412c8320

// @f4 0x1412c8bb0
namespace f4m_1412c8bb0 {
namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        TypeInfo() throw() : raw(0) {}
        explicit TypeInfo(uint32_t rawType) throw() : raw(0) { type = rawType; }
        enum RawType { kNone = 0, kBool = 5 };
        RawType GetRawType() const throw();
    };

    struct Variable
    {
        explicit Variable(const TypeInfo& t) throw() : VarType(t), uiValue(0) {}
        ~Variable() throw() { Cleanup(); }

        void SetBool(bool b) throw()
        {
            if (VarType.GetRawType() == TypeInfo::kBool)
                uiValue = b ? 1 : 0;
        }

        TypeInfo VarType;
        uint64_t uiValue;
    private:
        void Cleanup() throw();
    };

    class IVirtualMachine
    {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
        virtual void v48();
        virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arRetVal);
    };
}

namespace GameScript { namespace Internal {

class LatentAnimationCallback
{
public:
    void Send(bool abSuccess);

    uint32_t uiRefCount;
    uint32_t uiRemainingEvents;
    uint32_t uiStackID;
    uint32_t pad0c;
    BSScript::IVirtualMachine* pVM;
};

// src: PC_PDB_2019 0x1412c8bb0
void LatentAnimationCallback::Send(bool abSuccess)
{
    if (uiRemainingEvents)
        --uiRemainingEvents;
    if (uiRemainingEvents == 0)
    {
        BSScript::IVirtualMachine* vm = pVM;
        BSScript::Variable var(BSScript::TypeInfo(5));
        var.SetBool(abSuccess);
        vm->ReturnFromLatent(uiStackID, var);
    }
}

} }
}   // namespace f4m_1412c8bb0

// @f4 0x1412c8c60
namespace f4m_1412c8c60 {
struct BSIntrusiveRefCounted {
    mutable long refCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(nullptr)
    {
        if (other.ptr) {
            ptr = other.ptr;
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

class GameVM {
public:
    typedef BSTSmartPointer<BSScript::IVirtualMachine> VMPtr;
    const VMPtr& GetVM() const { return pVM; }

private:
    unsigned char eventState[0xb0];
    VMPtr pVM;
};

extern GameVM* DAT_1458d3308;

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
enum SeekMode { kBegin, kCurrent, kEnd };

class StreamBuffer {
public:
    template <class T> void Write(const T& value)
    {
        memcpy(current, &value, sizeof(value));
        current += sizeof(value);
    }

private:
    size_t capacity;
    void* buffer;
    unsigned char* current;
};
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    bool UsesStreamBuffer() const { return useStreamBuffer && streamBuffer; }

    template <class T> bool WriteBuffered(const T& value)
    {
        if (PrepareStreamBuffer(sizeof(value)) != BSStorageDefs::kSuccess) {
            return false;
        }
        streamBuffer->Write(value);
        return true;
    }

    template <class T> bool WriteDirect(const T& value)
    {
        return Write(sizeof(value), reinterpret_cast<const unsigned char*>(&value)) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    BSStorageDefs::StreamBuffer* streamBuffer;
    bool useStreamBuffer;
};

namespace GameScript {
namespace Internal {
class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    bool Save(BSStorage& storage) const;

private:
    unsigned int pendingEvents;
    unsigned int stackID;
    GameVM::VMPtr pVM;
};

// src: PC_PDB_2019 0x1412c8c60
bool LatentAnimationCallback::Save(BSStorage& storage) const
{
    const GameVM::VMPtr vm = DAT_1458d3308->GetVM();
    if (pVM.get() != vm.get()) {
        return false;
    }

    const unsigned int events = pendingEvents;
    if (storage.UsesStreamBuffer()) {
        if (!storage.WriteBuffered(events)) {
            return false;
        }
    } else if (!storage.WriteDirect(events)) {
        return false;
    }

    const unsigned int id = stackID;
    if (storage.UsesStreamBuffer()) {
        if (!storage.WriteBuffered(id)) {
            return false;
        }
    } else if (!storage.WriteDirect(id)) {
        return false;
    }
    return true;
}
}
}
}   // namespace f4m_1412c8c60

// @f4 0x1412c8e20
namespace f4m_1412c8e20 {
extern unsigned __int64 DAT_1458d3308;
extern unsigned char DAT_145adc8e0[];
extern unsigned DAT_1467347b4;
extern __declspec(thread) int DAT_146a8c9c0;

class BSFixedString
{
public:
    const char* data;
    BSFixedString() : data(nullptr) {}
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
};

class IVirtualMachine_1412c8e20
{
public:
    void** vftable;
    volatile long refCount;
};

class GameVM_1412c8e20
{
public:
    uint8_t pad0[0xb0];
    IVirtualMachine_1412c8e20* pPtr;
};

class TESForm
{
public:
    void** vftable;
    static TESForm* GetFormByNumericID(unsigned int formID);
};

class TESObjectREFR
{
public:
    void** vftable;
};

class AnimationEventArguments_1412c8e20
{
public:
    TESObjectREFR* pSender;
    BSFixedString sEventName;
    IVirtualMachine_1412c8e20* rVM;
    AnimationEventArguments_1412c8e20(TESObjectREFR* sender, const BSFixedString& name, IVirtualMachine_1412c8e20* vm)
        : pSender(sender), sEventName(name), rVM(vm)
    {
    }
};

class StdFunctionResult_1412c8e20
{
public:
    uint8_t storage[0x18];
    void* impl;
};

class RefCountedCallback_1412c8e20
{
public:
    void** vftable;
    volatile long refCount;
};

class CallbackSmartPtr_1412c8e20
{
public:
    void* ptr;
};

struct VmScope_1412c8e20
{
    IVirtualMachine_1412c8e20* ptr;
};

struct TagScope_1412c8e20
{
    int saved;
};

extern "C" void FUN_1412cd6f0(StdFunctionResult_1412c8e20* result, AnimationEventArguments_1412c8e20* args);

namespace GameScript { namespace Internal {

// Animation event callback; sends the script event to the target object.  // src: PC_PDB_2019 0x1412c8e20
class AnimationEventCallback
{
public:
    uint32_t refCount;
    uint8_t pad0[4];
    void* pTargetObj;
    uint32_t uiSenderFormID;
    uint8_t pad1[4];
    BSFixedString sEventName;

    void Send() const;  // src: PC_PDB_2019 0x1412c8e20
};

void AnimationEventCallback::Send() const  // src: PC_PDB_2019 0x1412c8e20
{
    VmScope_1412c8e20 vm = { nullptr };
    IVirtualMachine_1412c8e20* ptr = ((GameVM_1412c8e20*)DAT_1458d3308)->pPtr;
    if (ptr != nullptr)
    {
        vm.ptr = ptr;
        _InterlockedIncrement(&ptr->refCount);
    }

    TESForm* form = TESForm::GetFormByNumericID(uiSenderFormID);
    if (form != nullptr)
    {
        TESObjectREFR* sender = ((TESObjectREFR* (__fastcall *)(TESForm*))form->vftable[0x198 / 8])(form);
        if (sender != nullptr)
        {
            TagScope_1412c8e20 tag = { DAT_146a8c9c0 };
            DAT_146a8c9c0 = 0x12;
            {
                AnimationEventArguments_1412c8e20 args(sender, sEventName, vm.ptr);
                StdFunctionResult_1412c8e20 result;
                FUN_1412cd6f0(&result, &args);

                CallbackSmartPtr_1412c8e20 callback = { nullptr };
                void** vt = vm.ptr->vftable;
                ((void (__fastcall *)(IVirtualMachine_1412c8e20*, void*, const void*, const StdFunctionResult_1412c8e20*, CallbackSmartPtr_1412c8e20*))vt[0x168 / 8])(
                    vm.ptr, (void*)&pTargetObj, (const void*)&DAT_145adc8e0, &result, &callback);

                RefCountedCallback_1412c8e20* callbackObj = (RefCountedCallback_1412c8e20*)callback.ptr;
                if (callbackObj != nullptr && _InterlockedDecrement(&callbackObj->refCount) == 0)
                    ((void (**)(void*, int))*(void***)callbackObj)[0](callbackObj, 1);

                void* impl = result.impl;
                if (impl != nullptr)
                {
                    ((void (**)(void*, bool))*(void***)impl)[0x20 / 8](impl, impl != &result);
                    result.impl = nullptr;
                }
            }
            DAT_146a8c9c0 = tag.saved;
        }
    }

    if (vm.ptr != nullptr && _InterlockedDecrement(&vm.ptr->refCount) == 0)
        ((void (**)(void*, int))*(void***)vm.ptr)[0](vm.ptr, 1);
}

}}
}   // namespace f4m_1412c8e20

// @f4 0x1412c8f90
namespace f4m_1412c8f90 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

private:
    void* pData;
};

// A reference count kept inside the object.
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(0)
    {
        T* pNew = arOther.pObject;
        if (pNew)
        {
            pObject = pNew;
            _InterlockedIncrement(&pNew->uiRefCount);
        }
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

private:
    T* pObject;
};

// A std::function whose callable lives on the thread's scrap heap.  src: PC_PDB_2019 (class name)
template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
};

template <class T>
class BSScrapArray;

class TESObjectREFR;

namespace BSScript
{
    class Object;
    class Variable;

    // Called when a queued script call returns.
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 44 are not used here.
        virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018();
        virtual void UnknownVirtual020(); virtual void UnknownVirtual028(); virtual void UnknownVirtual030();
        virtual void UnknownVirtual038(); virtual void UnknownVirtual040(); virtual void UnknownVirtual048();
        virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
        virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078();
        virtual void UnknownVirtual080(); virtual void UnknownVirtual088(); virtual void UnknownVirtual090();
        virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0(); virtual void UnknownVirtual0A8();
        virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
        virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8();
        virtual void UnknownVirtual0E0(); virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0();
        virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
        virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
        virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
        virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
        virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
        virtual bool DispatchMethodCall(const BSTSmartPointer<Object>& arObject, const BSFixedString& arFunctionName,
                                        const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs,
                                        const BSTSmartPointer<IStackCallbackFunctor>& arCallback);
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

struct InputEnableLayerDestroyedEvent;
struct PositionPlayerEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;

namespace BSScript
{
    struct StatsEvent;

    class IClientVM
    {
    public:
        virtual ~IClientVM();
    };

    class IStackCallbackSaveInterface
    {
    public:
        virtual ~IStackCallbackSaveInterface();
    };
}

namespace GameScript
{
    struct StatsEvent;
}

// The game's script VM front end. Only the field this function uses is declared.
class GameVM : public BSScript::IClientVM, public BSScript::IStackCallbackSaveInterface,
    public BSTEventSink<BSScript::StatsEvent>, public BSTEventSink<InputEnableLayerDestroyedEvent>,
    public BSTEventSink<PositionPlayerEvent>, public BSTEventSink<TESFormDeleteEvent>,
    public BSTEventSink<TESFormIDRemapEvent>, public BSTEventSink<TESInitScriptEvent>,
    public BSTEventSink<TESResolveNPCTemplatesEvent>, public BSTEventSink<TESUniqueIDChangeEvent>,
    public BSTSingletonSDM<GameVM, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<GameScript::StatsEvent>
{
public:
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;   // +0xB0
};

extern GameVM* DAT_1458d3308;   // GameVM::pinstanceS
extern BSFixedString DAT_145adc8e8;   // sOnAnimationEventUnregisteredC

class TESForm
{
public:
    // Unknown virtuals keep their offsets in the table.
    virtual ~TESForm();
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018();
    virtual void UnknownVirtual020(); virtual void UnknownVirtual028(); virtual void UnknownVirtual030();
    virtual void UnknownVirtual038(); virtual void UnknownVirtual040(); virtual void UnknownVirtual048();
    virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078();
    virtual void UnknownVirtual080(); virtual void UnknownVirtual088(); virtual void UnknownVirtual090();
    virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0(); virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0(); virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
    virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
    virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
    virtual void UnknownVirtual158(); virtual void UnknownVirtual160(); virtual void UnknownVirtual168();
    virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190();
    // Returns the form as a reference: null in TESForm, the object itself in TESObjectREFR.
    virtual TESObjectREFR* UnknownVirtual198();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace GameScript
{
    namespace
    {
        // The arguments of an animation event script call (a class in the game's RTTI). Field names are guesses.
        class AnimationEventArguments
        {
        public:
            TESObjectREFR* pSender;
            BSFixedString sEventName;
            BSScript::IVirtualMachine* pVM;
        };
    }

    namespace Internal
    {
        class AnimationEventCallback : public BSIntrusiveRefCounted
        {
        public:
            void SendGraphDead() const;

            BSTSmartPointer<BSScript::Object> pTargetObj;   // +0x08
            unsigned int uiSenderFormID;                    // +0x10
            BSFixedString sEventName;                       // +0x18
        };
    }
}

// BSCore::CreateThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&), GameScript::`anonymous namespace'::AnimationEventArguments>
BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> FUN_1412cd6f0(
    const GameScript::AnimationEventArguments& arFunctor);

// src: PC_PDB_2019 0x1412c8f90
void GameScript::Internal::AnimationEventCallback::SendGraphDead() const
{
    BSTSmartPointer<BSScript::IVirtualMachine> spVM(DAT_1458d3308->pImpl);
    TESForm* pForm = TESForm::GetFormByNumericID(uiSenderFormID);
    if (pForm)
    {
        TESObjectREFR* pRef = pForm->UnknownVirtual198();
        if (pRef)
        {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
            AnimationEventArguments kArgs = { pRef, sEventName, spVM.get() };
            BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kFunctor = FUN_1412cd6f0(kArgs);
            spVM->DispatchMethodCall(pTargetObj, DAT_145adc8e8, kFunctor, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
        }
    }
}
}   // namespace f4m_1412c8f90
