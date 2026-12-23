// src/f4staging/f4blk_1420b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420b9cf0
namespace f4m_1420b9cf0 {
// src: PC_PDB_2019 0x1420b9cf0 (function name, parameter name, the local evt)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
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

class String;

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base)
class RefCountNTSImpl : public RefCountNTSImplCore
{
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

namespace GFx
{
struct ASStringNode;

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base)
class ASConstString : protected ASStringNodeHolder
{
};

// src: PDB 1.10.155 (class, base)
class ASString : public ASConstString
{
};

class ASStringManager;

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
// GetBuiltin)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

    // a built-in node holder read as the string it holds
    const ASString& GetBuiltin(Builtin type) const
    {
        return (const ASString&)GetBuiltinNodeHolder(type);
    }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

// src: PDB 1.10.155 (function template and its parameter value)
// one flag of a flag word, the flag given as the template argument
template <unsigned long flagMask>
inline bool G_IsFlagSet(unsigned long value)
{
    return (value & flagMask) != 0;
}

// src: PDB 1.10.155 (class, member Flags, the enumerator of the no-invisible-advance flag,
// IsNoInvisibleAdvanceFlagSet); the members before Flags are one gap
class MovieImpl
{
public:
    enum FlagsType
    {
        Flag_NoInvisibleAdvanceFlag = 0x800
    };

    bool IsNoInvisibleAdvanceFlagSet() const { return G_IsFlagSet<Flag_NoInvisibleAdvanceFlag>(Flags); }

    unsigned char unknown000[0x2f80];
    unsigned long Flags;
};

class InteractiveObject;
class EventId;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

// src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, CheckAvm, GetMovieImpl); the members
// after it are one gap; the library forces GetMovieImpl inline
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*);
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
    virtual bool CheckAvm() = 0;

    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

protected:
    MovieImpl* pMovieImpl;
    unsigned char unknown018[0x10];
};

// src: PDB 1.10.155 (class template, slot 0)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (class, bases, members pASRoot, pParent and Flags, the interactive-object flag mask, the slot
// GetVisible, GetParent, GetASMovieRoot, IsInteractiveObject, CharToInteractiveObject); the other members are gaps
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
protected:
    enum FlagMasks
    {
        Mask_InteractiveObject = 0x80
    };

public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknownVirtual040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual bool GetVisible() const;
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();

    InteractiveObject* GetParent() const { return pParent; }

    bool IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }
    InteractiveObject* CharToInteractiveObject();

    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[4];
    int Depth;
    unsigned char unknown030[8];
    InteractiveObject* pParent;
    unsigned char unknown040[0x2a];
    unsigned short Flags;
    unsigned char unknown06c[4];
};

// src: PDB 1.10.155 (class, base, its slots, GetMovieImpl); the members are one gap
class DisplayObject : public DisplayObjectBase
{
public:
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();

    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    unsigned char unknown070[0x20];
};

// src: PDB 1.10.155 (class, base, member Flags, slots, CheckAdvanceStatus, PropagateNoAdvanceGlobalFlag, the
// enumerators of the advance and play-list flags, their accessors, AddToOptimizedPlayList, ModifyOptimizedPlayList);
// the other members are gaps
class InteractiveObject : public DisplayObject
{
public:
    enum FlagMasks
    {
        Mask_NoAdvanceGlobal = 8,
        Mask_OptAdvList = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000
    };

    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual int CheckAdvanceStatus(bool);
    virtual void PropagateNoAdvanceGlobalFlag();

    void SetNoAdvanceGlobalFlag(bool v = true) { (v) ? Flags |= Mask_NoAdvanceGlobal : Flags &= (~Mask_NoAdvanceGlobal); }
    bool IsNoAdvanceGlobalFlagSet() const { return (Flags & Mask_NoAdvanceGlobal) != 0; }

    bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
    void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
    bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }

    // the object enters or leaves the optimized play list as its advance status says
    void ModifyOptimizedPlayList()
    {
        switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
        {
        case 1:
            AddToOptimizedPlayList();
            break;
        case -1:
            MarkToRemoveFromOptimizedPlayList();
            break;
        }
    }

    void AddToOptimizedPlayList();

protected:
    unsigned char unknown090[0x28];
    unsigned long Flags;
    unsigned char unknown0bc[0x1c];
};

// src: PDB 1.10.155 (CharToInteractiveObject); the library forces it inline and defines it after InteractiveObject
__forceinline InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}

// src: PDB 1.10.155 (class, the first twelve slots)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
    virtual AvmButtonBase* ToAvmButttonBase() = 0;
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual const char* GetAbsolutePath(String*) const = 0;
    virtual bool HasEventHandler(const EventId&) const = 0;
    virtual bool OnEvent(const EventId&) = 0;
    virtual void OnEventLoad() = 0;
    virtual void OnEventUnload() = 0;
    virtual bool OnUnloading(bool) = 0;
};

namespace AS3
{
class VMAppDomain;

template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap; the access and friend lines are the library's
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
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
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

// src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a pointer,
// operator*, operator->, GetPtr, SetPtr, the destructor); a pointer with its low bit set holds no reference
template <class Pointee>
class SPtr
{
public:
    ~SPtr() { Release(); }

    SPtr& operator=(Pointee* newObject)
    {
        return SetPtr(newObject);
    }

    Pointee& operator*() const { return *pObject; }
    Pointee* operator->() const { return pObject; }
    operator Pointee*() const { return pObject; }
    Pointee* GetPtr() const { return pObject; }

    SPtr& SetPtr(Pointee* newPtr)
    {
        if (newPtr != pObject)
        {
            if (newPtr)
                newPtr->AddRef();
            Release();
            pObject = newPtr;
        }
        return *this;
    }

private:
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

// src: PDB 1.10.155 (class, base); the members are one gap
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (enumeration and the enumerators of the event names this text uses)
enum BuiltinType
{
    AS3Builtin_added = 29,
    AS3Builtin_addedToStage = 30
};

// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, member HandleException, IsException); the members around it are gaps
class VM
{
public:
    bool IsException() const { return HandleException; }

    unsigned char unknown000[0xa8];
    bool HandleException;
    unsigned char unknown0a9[0x227];
};

// src: PDB 1.10.155 (class, base)
class Class : public Object
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public AS3::Object
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
class Event : public fl::Object
{
public:
    ASString Type;
    SPtr<fl::Object> CurrentTarget;
    SPtr<fl::Object> Target;
    unsigned int Phase;
};

// src: PDB 1.10.155 (class, base, CreateEventObject, Dispatch); the members are one gap
class EventDispatcher : public fl::Object
{
public:
    SPtr<Event> CreateEventObject(const ASString&, bool, bool);

    bool Dispatch(Event*, GFx::DisplayObject*);

    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base); the members are one gap
class DisplayObject : public fl_events::EventDispatcher
{
public:
    unsigned char unknown058[0x18];
};
}
}

namespace Classes
{
namespace fl_events
{
// src: PDB 1.10.155 (class, base, CreateEventObject)
class EventDispatcher : public Class
{
public:
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString&, bool, bool);
};
}
}

// src: PDB 1.10.155 (class, base, member EventDispatcherClass); the members around it are gaps
class ASVM : public VM
{
public:
    unsigned char unknown2d0[0xd8];
    SPtr<Class> EventDispatcherClass;
    unsigned char unknown3b0[0x18];
};

// src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr, GetAVM, CreateEventObject); the
// members between are gaps
class MovieRoot : public ASMovieRootBase
{
public:
    const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);

private:
    unsigned char unknown028[0x20];
    AutoPtr<ASVM> pAVM;
    unsigned char unknown058[0x108];
    StringManager BuiltinsMgr;
};

// src: PC_PDB_2019 0x14208a340 (function name, parameter names)
// @f4-second-body 0x14208a340
// The machine is checked first; the event class of the movie's virtual machine then makes the event
SPtr<Instances::fl_events::Event> MovieRoot::CreateEventObject(const ASString& type, bool bubbles, bool cancelable)
{
    CheckAvm();
    Classes::fl_events::EventDispatcher& dispatcherClass =
        static_cast<Classes::fl_events::EventDispatcher&>(*GetAVM()->EventDispatcherClass.GetPtr());
    return dispatcherClass.CreateEventObject(type, bubbles, cancelable);
}

// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, the slots PropagateEvent and OnAdded, GetDispObj, GetAS3Root, GetAS3Obj, GetAVM, IsStageAccessible,
// SetAS3ObjCollectible); the slots before PropagateEvent are unnamed
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void PropagateEvent(const Instances::fl_events::Event&, bool = true);
    virtual void OnAdded(bool byTimeline);

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }
    MovieRoot* GetAS3Root() const;

    // the script object of the display object; a pointer with its low bit set is read without it
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;

    ASVM* GetAVM();
    bool IsStageAccessible() const;

private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;

private:
    // the script object is held strongly from now on
    void SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p)
    {
        pAS3CollectiblePtr = p;
        pAS3RawPtr = 0;
    }
};

// src: PC_PDB_2019 0x1420a0940 (function name)
// @f4-second-body 0x1420a0940
MovieRoot* AvmDisplayObj::GetAS3Root() const
{
    return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
}

// src: PC_PDB_2019 0x1420a1790 (function name)
// @f4-second-body 0x1420a1790
// The movie root checks its virtual machine first; the machine is then read from the root again
ASVM* AvmDisplayObj::GetAVM()
{
    GetAS3Root()->CheckAvm();
    return GetAS3Root()->GetAVM();
}

// src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 bits;
        Instances::fl_display::DisplayObject* ptr;
    } holder;

    holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();

    if (holder.bits & 1)
        holder.bits -= 1;

    return holder.ptr;
}

// src: PC_PDB_2019 0x1420b9cf0 (function name, parameter name, the local evt)
// written after the Scaleform GFx 4.3 source
// The object was added to the stage: when the movie stops advancing invisible objects, the added branch takes over
// whether it is shown; then the added event goes to the script object and, on the stage, the stage event to it and
// to its children
void AvmDisplayObj::OnAdded(bool byTimeline)
{
    MovieImpl* movie = pDispObj->GetMovieImpl();
    if (movie->IsNoInvisibleAdvanceFlagSet())
    {
        // the branch is shown only when no object on the way up is hidden
        bool isShown = pDispObj->GetVisible();
        if (isShown)
        {
            DisplayObject* ancestor = pDispObj;
            for (; ancestor; ancestor = ancestor->GetParent())
            {
                if (!ancestor->GetVisible())
                {
                    isShown = false;
                    break;
                }
            }
        }
        // a hidden branch stops advancing, a shown one advances again
        InteractiveObject* interactiveObj = pDispObj->CharToInteractiveObject();
        if (interactiveObj)
        {
            bool stopAdvance = !isShown && movie->IsNoInvisibleAdvanceFlagSet();
            if (stopAdvance != interactiveObj->IsNoAdvanceGlobalFlagSet())
            {
                interactiveObj->SetNoAdvanceGlobalFlag(stopAdvance);
                interactiveObj->ModifyOptimizedPlayList();
                interactiveObj->PropagateNoAdvanceGlobalFlag();
            }
        }
    }

    const ASString& typeName = GetAS3Root()->GetBuiltinsMgr().GetBuiltin(AS3Builtin_added);
    Instances::fl_display::DisplayObject* dispatcher = GetAS3Obj();
    SetAS3ObjCollectible(dispatcher);
    if (dispatcher)
    {
        SPtr<Instances::fl_events::Event> evt = dispatcher->CreateEventObject(typeName, true, false);
        evt->Target = dispatcher;
        dispatcher->Dispatch(evt, GetDispObj());
    }
    // once the object is on the stage, the stage event goes to it and to its children
    if (IsStageAccessible() && !GetAVM()->IsException())
    {
        SPtr<Instances::fl_events::Event> evt = GetAS3Root()->CreateEventObject(
            GetAS3Root()->GetBuiltinsMgr().GetBuiltin(AS3Builtin_addedToStage), false, false);
        PropagateEvent(*evt, !byTimeline);
    }
}
}
}
}
}   // namespace f4m_1420b9cf0
