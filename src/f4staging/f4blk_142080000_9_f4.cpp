// src/f4staging/f4blk_142080000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142089030
namespace f4m_142089030 {
// src: PC_PDB_2019 0x142089030 (function name, local names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo*) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
template <class Owned>
class AutoPtr
{
public:
    Owned* GetPtr() const { return pObject; }

private:
    Owned* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer)
template <class Held>
class Ptr
{
public:
    __forceinline const Ptr<Held>& operator=(Held* source)
    {
        if (source)
            source->AddRef();
        if (pObject)
            pObject->Release();
        pObject = source;
        return *this;
    }

private:
    Held* pObject;
};

// src: PDB 1.10.155 (the atomic operation templates: the raw base, the four-byte implementation, the default
// implementation over it, the raw operations by width and the typed operations with their union)
struct AtomicOpsRawBase
{
};

struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef long T;
    typedef volatile T* InterlockTPtr;

    static T ExchangeAdd_NoSync(volatile T* target, T amount) { return _InterlockedExchangeAdd(static_cast<InterlockTPtr>(target), amount); }
};

template <class Impl>
struct AtomicOpsRaw_DefImpl : public Impl
{
};

template <int Width>
struct AtomicOpsRaw : public AtomicOpsRawBase
{
};

template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> Raw;
    typedef typename Raw::T T;
    typedef volatile T* RawPtr;

    union C2T_union
    {
        Elem c;
        T t;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        C2T_union bits;
        bits.c = amount;
        bits.t = Raw::ExchangeAdd_NoSync(reinterpret_cast<RawPtr>(target), bits.t);
        return bits.c;
    }
};

// src: PDB 1.10.155 (class, struct DataDesc with Release, GetLengthFlagBit and GetSize, the heap type enumeration,
// the member union, the constructor, the destructor, GetData, ToCStr, GetSize); the length flag is the top bit of the
// size (a literal shift, the PDB lacks the enumerator)
class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }

        static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
        unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };

    enum HeapType
    {
        HT_Global = 0,
        HT_Local = 1,
        HT_Dynamic = 2,
        HT_Mask = 3
    };

    String();
    ~String() { GetData()->Release(); }

    const char* ToCStr() const { return GetData()->Data; }
    unsigned __int64 GetSize() const { return GetData()->GetSize(); }

private:
    typedef union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    } DataDescUnion;

    // the descriptor with the heap type bits cleared
    DataDesc* GetData() const
    {
        DataDescUnion plain;
        plain.pData = pData;
        plain.HeapTypeBits = (plain.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
        return plain.pData;
    }

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

// src: PDB 1.10.155 (class, members pStr and Size, the constructor from a string)
class StringDataPtr
{
public:
    explicit StringDataPtr(const String& text) : pStr(text.ToCStr()), Size(text.GetSize()) {}

private:
    const char* pStr;
    unsigned __int64 Size;
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

protected:
    mutable int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    __forceinline void AddRef() const { RefCount++; }
    void Release() const;
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

protected:
    WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, Release, ReleaseNode)
struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base)
class ASConstString : protected ASStringNodeHolder
{
};

// src: PDB 1.10.155 (class, base, the destructor)
class ASString : public ASConstString
{
public:
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (class, vfptr)
class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
};

// src: PDB 1.10.155 (class template, base of the display object)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
};

// src: PDB 1.10.155 (class, bases, member pASRoot, GetASMovieRoot); the members after it are one gap
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[0x48];
};

// src: PDB 1.10.155 (class, base, member Flags, SetExecutionAborted); the execution-aborted flag is 0x20 (a literal,
// the PDB lacks the enumerator); the members before Flags are one gap
class DisplayObject : public DisplayObjectBase
{
public:
    void SetExecutionAborted() { Flags |= 0x20; }

protected:
    unsigned char unknown070[0x18];
    unsigned short Flags;
};

// src: PDB 1.10.155 (class, the virtual destructor and the slots after it, named by offset)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
};

namespace AS3
{
template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;
class VMAppDomain;
struct TypeInfo;

extern const TypeInfo DAT_142ebdb48;   // fl::ReferenceErrorTI (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(bool success) : Result(success) {}
    CheckResult(const CheckResult& source) : Result(source.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;

public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name)
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructor, the destructor, the assignment from a pointer,
// SetPtr, GetPtr, the dereference, AddRef, Release)
template <class Pointee>
class SPtr
{
public:
    SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr<Pointee>& operator=(Pointee* object)
    {
        return SetPtr(object);
    }

    SPtr<Pointee>& SetPtr(Pointee* object);

    Pointee& operator*() const { return *pObject; }
    Pointee* GetPtr() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }

    // a pointer with its low bit set holds no reference: only that bit is cleared
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

class Traits;

// src: PDB 1.10.155 (class, base, member pTraits, GetTraits, InitInstance; the slots before it are named by offset,
// the members after pTraits are one gap)
class Object : public GASRefCountBase
{
public:
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void InitInstance(bool);

    Traits& GetTraits() { return *pTraits; }

private:
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

namespace InstanceTraits
{
    class Traits;
}

namespace ClassTraits
{
    class Traits;
}

// src: PDB 1.10.155 (class, base, PreInit, GetClassTraits, GetInstanceTraits; the slots before PreInit are named by
// offset)
class Class : public Object
{
public:
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual CheckResult PreInit(const Value&) const;

    ClassTraits::Traits& GetClassTraits();
    InstanceTraits::Traits& GetInstanceTraits();
};

// src: PDB 1.10.155 (class, base); its members are one gap
class Traits : public GASRefCountBase
{
    unsigned char unknown028[0x40];
};

namespace InstanceTraits
{
    // src: PDB 1.10.155 (class, base, MakeObject; the slots before it are named by offset)
    class Traits : public AS3::Traits
    {
    public:
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void MakeObject(Value&, Traits&);
    };
}

namespace ClassTraits
{
    // src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits); the members before it are one gap
    class Traits : public AS3::Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

    private:
        unsigned char unknown068[0x60];
        SPtr<InstanceTraits::Traits> ITraits;
    };
}

// src: PDB 1.10.155 (GetClassTraits, the library's header definition outside the class)
inline ClassTraits::Traits& Class::GetClassTraits()
{
    return static_cast<ClassTraits::Traits&>(GetTraits());
}

// src: PC_PDB_2019 0x1420a7340 (function name); the library's header definition outside the class
inline InstanceTraits::Traits& Class::GetInstanceTraits()
{
    return GetClassTraits().GetInstanceTraits();
}

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

namespace Instances
{
namespace fl
{
    // src: PDB 1.10.155 (class, base)
    class Object : public Instance
    {
    };

    // src: PDB 1.10.155 (class, base); its members are one gap
    class Namespace : public GASRefCountBase
    {
        unsigned char unknown028[0x40];
    };
}

namespace fl_events
{
    // src: PDB 1.10.155 (class, base); its members are one gap
    class EventDispatcher : public fl::Object
    {
        unsigned char unknown040[0x18];
    };
}

namespace fl_display
{
    // src: PDB 1.10.155 (class, base, member pDispObj); the members around it are gaps
    class DisplayObject : public fl_events::EventDispatcher
    {
    public:
        unsigned char unknown058[0x8];
        Ptr<GFx::DisplayObject> pDispObj;
        unsigned char unknown068[0x8];
    };
}
}

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor, the destructor, the kind enumerators,
// GetKind, IsRefCounted, IsWeakRef, GetObjectA, AsClass, AssignUnsafe, Release, ReleaseInternal, ReleaseWeakRef,
// SetKind, SetWeakRef)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    __forceinline Value() : Flags(kUndefined) {}

    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    Object* GetObjectA() const { return value.VS._1.VObj; }
    Class& AsClass() { return *value.VS._1.VClass; }

    static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void AssignUnsafe(Class* cls);

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::fl::Namespace* VNs;
    };

    union V2U
    {
        Object* VObj;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}
        VU(Class* cls) { VS._1.VClass = cls; }

        double VNumber;
        VStruct VS;
    };

    __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }
    __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

    void ReleaseInternal();
    void ReleaseWeakRef();

    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class, members HandleException, the ErrorID enumerator the function uses, the nested class Error
// with ID, Message and its constructor, IsException, OutputAndIgnoreException, GetClass, GetClassUnsafe,
// ThrowReferenceError, ThrowErrorInternal); the members between are gaps
class VM
{
public:
    enum ErrorID
    {
        eUndefinedVarError = 1065
    };

    class Error
    {
    public:
        Error(ErrorID, VM&);

    private:
        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }
    void OutputAndIgnoreException();

    Class* GetClass(const StringDataPtr&, VMAppDomain&);
    bool GetClassUnsafe(const StringDataPtr& gname, VMAppDomain& appDomain, Value& result);

    void ThrowReferenceError(const Error& e);

private:
    void ThrowErrorInternal(const Error&, const TypeInfo&);

    unsigned char unknown000[0xa8];
    bool HandleException;
    unsigned char unknown0a9[0x227];
};

// src: PC_PDB_2019 0x1420d87d0 (function name, parameter name)
// @f4-second-body 0x1420d87d0
// A reference error thrown
void VM::ThrowReferenceError(const Error& e)
{
    ThrowErrorInternal(e, DAT_142ebdb48);
}

// The value takes the class and a reference on it; the value held nothing counted before (the library's .cpp body)
void Value::AssignUnsafe(Class* cls)
{
    SetKind(kClass);
    value = cls;
    if (cls)
        cls->AddRef();
}

// src: PC_PDB_2019 0x1420a3840 (function name, parameter names)
// @f4-second-body 0x1420a3840
// The class of that name in the domain into result; a missing class throws a reference error unless an exception is
// already pending
bool VM::GetClassUnsafe(const StringDataPtr& gname, VMAppDomain& appDomain, Value& result)
{
    Class* found = GetClass(gname, appDomain);

    if (found)
    {
        result.AssignUnsafe(found);
        return true;
    }

    if (IsException())
        return false;

    ThrowReferenceError(VM::Error(VM::eUndefinedVarError, *this));

    return false;
}

// src: PDB 1.10.155 (class, base)
class ASVM : public VM
{
};

// src: PDB 1.10.155 (class, base, member pAVM, GetAVM); the members before it are one gap
class MovieRoot : public ASMovieRootBase
{
public:
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

private:
    unsigned char unknown008[0x40];
    AutoPtr<ASVM> pAVM;
};

// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, the virtual slots after the base's (GetASClassName; the others named by offset), CreateASInstanceNoCtor,
// SetAS3ObjCollectible, GetDispObj, GetAS3Root, HasAS3Obj)
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;

private:
    void SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p)
    {
        pAS3CollectiblePtr = p;
        pAS3RawPtr = 0;
    }

public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual String& GetASClassName(String*) const;

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }
    MovieRoot* GetAS3Root() const;

    bool CreateASInstanceNoCtor();

    bool HasAS3Obj() const
    {
        return pAS3RawPtr || pAS3CollectiblePtr.GetPtr();
    }
};

// src: PC_PDB_2019 0x1420a0940 (function name)
// @f4-second-body 0x1420a0940
MovieRoot* AvmDisplayObj::GetAS3Root() const
{
    return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
}

// src: PC_PDB_2019 0x142089030 (function name, the locals _this, className and value)
// Written after the Scaleform GFx 4.3 source: the script object of a display object made without running its
// constructor. Nothing is done when the display object already has a script object or the movie has no virtual
// machine; otherwise the class named for the display object is looked up in its application domain, an instance is
// made through the class's instance traits, linked both ways with the display object (as the collectible pointer)
// and pre-initialized, then initialized; a missing class or a failed pre-initialization writes out and drops a
// pending exception, marks the display object's execution aborted and returns false.
bool AvmDisplayObj::CreateASInstanceNoCtor()
{
    if (HasAS3Obj())
        return false;

    MovieRoot* root = GetAS3Root();
    VM* machine = root->GetAVM();

    if (!machine)
    {
        return false;
    }

    if (machine)
    {
        String className;
        GetASClassName(&className);

        Value _this;
        Value value;

        if (!machine->GetClassUnsafe(StringDataPtr(className), *AppDomain, value))
        {
            if (machine->IsException())
            {
                machine->OutputAndIgnoreException();
                GetDispObj()->SetExecutionAborted();
            }
            return false;
        }

        Class& cls = value.AsClass();

        InstanceTraits::Traits& instanceTraits = cls.GetInstanceTraits();
        instanceTraits.MakeObject(_this, instanceTraits);

        Instances::fl_display::DisplayObject& scriptObj = static_cast<Instances::fl_display::DisplayObject&>(*_this.GetObjectA());
        scriptObj.pDispObj = pDispObj;
        SetAS3ObjCollectible(&scriptObj);

        if (!cls.PreInit(_this))
        {
            if (machine->IsException())
            {
                machine->OutputAndIgnoreException();
                pDispObj->SetExecutionAborted();
            }
            return false;
        }

        _this.GetObjectA()->InitInstance(true);
        return true;
    }

    return false;
}

// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go, by its kind; an object word with its low bit set holds no reference: only
// that bit is cleared
void Value::ReleaseInternal()
{
    const Value::KindType valueKind = GetKind();
    switch (valueKind)
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* space = value.VS._1.VNs;

            if (reinterpret_cast<unsigned __int64>(space) & 1)
                value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(space) - 1);
            else if (space)
                space->Release();
        }

        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
        {
            Object* held = value.VS._1.VObj;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }

        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* held = value.VS._2.VObj;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }

        break;
    default:
        break;
    }
}

// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak proxy let go and the value cleared to undefined
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}
}
}
}
}   // namespace f4m_142089030
