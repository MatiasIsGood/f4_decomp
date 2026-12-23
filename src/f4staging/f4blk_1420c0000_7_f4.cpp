// src/f4staging/f4blk_1420c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420c70e0
namespace f4m_1420c70e0 {
// src: PC_PDB_2019 0x1420c70e0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts and template arguments of the stand-in types;
// the gaps and the unnamed virtual slots are named by offset)
namespace Scaleform
{
// src: PDB 1.10.155 (class template, base)
template <int Tag>
class NewOverrideBase
{
};

// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base, AddRef inline, Release out of line)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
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

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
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
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, the conversion to
// a pointer, GetPtr, operator->)
template <class Pointee>
class Ptr
{
public:
    Ptr(Pointee* pointee)
    {
        if (pointee)
            pointee->AddRef();
        pObject = pointee;
    }

    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Pointee* GetPtr() const { return pObject; }
    Pointee* operator->() const { return pObject; }
    operator Pointee*() const { return pObject; }

    Pointee* pObject;
};

// src: PDB 1.10.155 (struct, the array policy: the capacity member)
struct ArrayDefaultPolicy
{
private:
    size_t Capacity;
};

// src: PDB 1.10.155 (struct template, the local-heap allocator of movable objects)
template <class ElemT, int Tag>
struct AllocatorLH
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the general array data)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
};

// src: PDB 1.10.155 (class template, the resizable array over its data, GetSize)
template <class ArrayDataT>
class ArrayBase
{
public:
    ArrayDataT Data;
};

// src: PDB 1.10.155 (class template, the local-heap array)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

namespace GFx
{
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class MovieImpl;
class MovieDefRootNode;
class AvmDisplayObjBase;

// src: PDB 1.10.155 (class, base, member pMovieImpl, the first four slots, GetMovieImpl); the members around it are gaps
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*);
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;

    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

protected:
    MovieImpl* pMovieImpl;
    unsigned char unknown018[0x10];
};

class DisplayObjectBase;

// src: PDB 1.10.155 (class, RemoveTopmostLevelCharacter); the members are one gap
class MovieImpl
{
public:
    void RemoveTopmostLevelCharacter(DisplayObjectBase*);

    unsigned char unknown000[0x3140];
};

// src: PDB 1.10.155 (class template, slot 0 and the verbose-errors slot)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
};

// src: PDB 1.10.155 (class, bases, the members and the 82 virtual slots; the flag masks this code tests, the accessors
// and cast helpers it calls); the unnamed slots are named by offset
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
protected:
    enum FlagMasks
    {
        Mask_InteractiveObject = 0x80,
        Mask_ScriptableObject = 0x100,
        Mask_IndirectTransform = 0x8000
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
    virtual void SetAcceptAnimMoves(bool);
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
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

    AvmDisplayObjBase* GetAvmObjImpl();

    void SetParent(InteractiveObject* parent) { pParent = parent; }
    void SetDepth(int newDepth) { Depth = newDepth; }
    void SetCreateFrame(unsigned int newFrame) { CreateFrame = newFrame; }

    bool HasIndirectTransform() const { return (Flags & Mask_IndirectTransform) != 0; }
    bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
    InteractiveObject* CharToInteractiveObject();
    bool IsScriptableObject() const { return (Flags & Mask_ScriptableObject) != 0; }
    DisplayObject* CharToScriptableObject();
    DisplayObject* CharToScriptableObject_Unsafe();

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[4];
    int Depth;
    unsigned int CreateFrame;
    unsigned char unknown034[4];
    InteractiveObject* pParent;
    unsigned char unknown040[0x28];
    unsigned short ClipDepth;
    mutable unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// src: PDB 1.10.155 (class, base, members pScrollRect and Flags, the slots after the base's, the timeline flag accessors,
// SetMask, GetMovieImpl); the members before them are gaps
class DisplayObject : public DisplayObjectBase
{
protected:
    enum FlagMasks
    {
        Mask_TimelineObject = 0x01
    };

public:
    virtual void SetAcceptAnimMoves(bool);
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();

    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    void SetMask(DisplayObject*);

    void SetTimelineObjectFlag(bool on)
    {
        (on) ? Flags |= Mask_TimelineObject : Flags &= (~Mask_TimelineObject);
    }
    bool IsTimelineObjectFlagSet() const { return (Flags & Mask_TimelineObject) != 0; }

protected:
    unsigned char unknown070[0x10];
    void* pScrollRect;
    unsigned short Flags;
};

// src: PDB 1.10.155 (class, base, the play-list test)
class InteractiveObject : public DisplayObject
{
public:
    bool IsInPlayList() const;

protected:
    unsigned char unknown090[0x48];
};

// src: PDB 1.10.155 (CharToInteractiveObject); defined after the classes
InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}

// src: PDB 1.10.155 (CharToScriptableObject); defined after the classes
DisplayObject* DisplayObjectBase::CharToScriptableObject()
{
    return IsScriptableObject() ? static_cast<DisplayObject*>(this) : 0;
}

// src: PDB 1.10.155 (CharToScriptableObject_Unsafe); defined after the classes
DisplayObject* DisplayObjectBase::CharToScriptableObject_Unsafe()
{
    return static_cast<DisplayObject*>(this);
}

// src: PDB 1.10.155 (class, the display list of a container: the entry array, the depth map, the cached child, the
// modification id and the flags)
class DisplayList : public NewOverrideBase<322>
{
public:
    struct DepthToIndexContainer;

    // src: PDB 1.10.155 (class, one display list entry: 16 bytes)
    class DisplayEntry
    {
    public:
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    __int64 FindDisplayIndex(const DisplayObjectBase*) const;
    void RemoveEntryAtIndex(DisplayObjectBase*, unsigned __int64);

    // the two bits of the flag byte this code sets are 0x1 and 0x2 (literals: the PDB lacks the enumerators)
    void InvalidateDepthMappings() { Flags |= (0x1 | 0x2); }

private:

    ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
    DepthToIndexContainer* DepthToIndexMap;
    DisplayObject* pCachedChar;
    unsigned short ModId;
    mutable unsigned char Flags;
};

// src: PDB 1.10.155 (class, base, members mDisplayList and pRootNode, GetDisplayList)
class DisplayObjContainer : public InteractiveObject
{
public:
    DisplayList& GetDisplayList() { return mDisplayList; }

private:
    DisplayList mDisplayList;
    MovieDefRootNode* pRootNode;
};


class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;
class EventId;
class String;

// src: PDB 1.10.155 (class, vfptr and the first twelve slots)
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

// src: PDB 1.10.155 (GetAvmObjImpl); defined after the classes: the object sits a count of four-byte units
// after the display object
AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

// src: PDB 1.10.155 (class, base, slot 0; the slots after the first twelve are not written)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

// src: PDB 1.10.155 (class, base, slot 0; the slots after the first twelve are not written)
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3
{
class VMAppDomain;

namespace Instances
{
namespace fl_events
{
class Event;
}
}

// src: PDB 1.10.155 (class, bases, the members pDispObj, pClassName, AppDomain and Flags, the slots OnRemoved,
// PropagateEvent and OnAdded, GetDispObj, OnDetachFromTimeline); the members before pDispObj are one gap and the unnamed
// slots are named by offset
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void OnRemoved(bool);
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void PropagateEvent(const Instances::fl_events::Event&, bool);
    virtual void OnAdded(bool byTimeline);

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }

    void OnDetachFromTimeline();

protected:
    unsigned char unknown008[0x10];
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x1420d89e0 (function name; kept copy); defined after the class
AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}

// src: PDB 1.10.155 (class, bases, the members MouseOverCnt and Flags, MoveBranchInPlayList)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
    MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

    void MoveBranchInPlayList();

protected:
    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (ToAvmInteractiveObj, kept copy 0x1420d8a30); defined after the class
AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    if (!po)
        return 0;
    return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}

// src: PDB 1.10.155 (class, bases, the container accessors, RemoveChild)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(GetDispObj()); }
    DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }

    DisplayObjectBase* RemoveChild(DisplayObjectBase* ch);
};

// src: PC_PDB_2019 0x1420c70e0 (function name, parameter names)
// Written after the Scaleform GFx 4.3 source (the game's body keeps the 4.2 mask clearing)
DisplayObjectBase* AvmDisplayObjContainer::RemoveChild(DisplayObjectBase* ch)
{
    Ptr<DisplayObjectBase> held = ch;

    // the script side hears about the removal before anything changes
    ToAvmDisplayObj(held->CharToScriptableObject())->OnRemoved(false);

    if (ch->IsScriptableObject())
    {
        DisplayObject* scriptable = ch->CharToScriptableObject_Unsafe();
        scriptable->SetMask(0);
    }
    if (ch->HasIndirectTransform())
        GetMovieImpl()->RemoveTopmostLevelCharacter(ch);

    DisplayList& children = GetDisplayList();
    __int64 slot = children.FindDisplayIndex(ch);
    if (slot >= 0)
        children.RemoveEntryAtIndex(GetDispObj(), slot);
    else
        return 0;
    children.InvalidateDepthMappings();
    InteractiveObject* interactive = held->CharToInteractiveObject();
    held->SetParent(0);

    if (interactive && interactive->IsInPlayList())
    {
        ToAvmInteractiveObj(interactive)->MoveBranchInPlayList();
    }
    DisplayObject* leaving = static_cast<DisplayObject*>(held.GetPtr());
    if (leaving->IsTimelineObjectFlagSet())
    {
        leaving->SetTimelineObjectFlag(false);
        leaving->SetAcceptAnimMoves(false);
        leaving->SetCreateFrame(0);
        leaving->SetDepth(-1);

        ToAvmDisplayObj(leaving)->OnDetachFromTimeline();
    }

    return held;
}
}
}
}
}   // namespace f4m_1420c70e0

// @f4 0x1420c7a40
namespace f4m_1420c7a40 {
// src: PC_PDB_2019 0x1420c7a40 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template and its (empty) first base of the queue entries)
    template <int Tag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() { ++RefCount; }
        void Release() const;

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count of the thread-safe objects, AddRef, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void AddRef();
        void Release();

    protected:
        int RefCount;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class OwnerT, int StatsId>
    class RefCountBase : public RefCountImpl
    {
    };

    // src: PDB 1.10.155 (class template, member pObject, the assignment from another pointer)
    template <class T>
    class Ptr
    {
    public:
        const Ptr<T>& operator=(const Ptr<T>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        T* pObject;
    };

    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        unsigned char States;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, base)
        class DisplayObject : public RefCountNTSImpl
        {
        };

        // src: PDB 1.10.155 (class, members, the assignment operator)
        class EventId
        {
        public:
            EventId& operator=(const EventId& src)
            {
                Id = src.Id;
                WcharCode = src.WcharCode;
                KeyCode = src.KeyCode;
                AsciiCode = src.AsciiCode;
                RollOverCnt = src.RollOverCnt;
                ControllerIndex = src.ControllerIndex;
                KeysState = src.KeysState;
                MouseWheelDelta = src.MouseWheelDelta;
                return *this;
            }

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22
            // bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks the
            // enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(0);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(unsigned long state) const { RefCount = (RefCount & ~(7u << 28)) | ((state & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the copy assignment, AddRef, Release); a pointer with
            // its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr& operator=(const SPtr& other)
                {
                    return Set(other);
                }

                SPtr& Set(const SPtr& other)
                {
                    if (&other != this)
                    {
                        other.AddRef();
                        Release();

                        pObject = other.pObject;
                    }

                    return *this;
                }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base: the display object of the AS3 instances)
            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject : public GASRefCountBase
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base)
            class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, 2>
            {
            };

            // src: PDB 1.10.155 (class, the members up to the action queue; the nested types of the action queue)
            class MovieRoot
            {
            public:
                // src: PDB 1.10.155 (enumeration and enumerators)
                enum ActionLevel
                {
                    AL_Highest = 0,
                    AL_High = 1,
                    AL_EnterFrame = 2,
                    AL_Frame = 3,
                    AL_ControllerEvents = 4,
                    AL_Render = 5,
                    AL_Count_ = 6,
                    AL_Lowest = 5,
                    AL_Manual = 6,
                    AL_Total = 7
                };

                // src: PDB 1.10.155 (struct, members, the assignment operator)
                struct ActionEntry : public NewOverrideBase<323>
                {
                    enum EntryType
                    {
                        Entry_None = 0,
                        Entry_Event = 1,
                        Entry_Function = 2,
                        Entry_CFunction = 3
                    };
                    typedef void (*CFunctionPtr)(const ActionEntry&);

                    // pNextEntry is not copied; the library declares the assignment force-inlined (SF_INLINE)
                    __forceinline const ActionEntry& operator=(const ActionEntry& src)
                    {
                        Type = src.Type;
                        pCharacter = src.pCharacter;
                        pAS3Obj = src.pAS3Obj;
                        mEventId = src.mEventId;
                        CFunction = src.CFunction;
                        pNLoadInitCL = src.pNLoadInitCL;
                        return *this;
                    }

                    ActionEntry* pNextEntry;
                    EntryType Type;
                    Ptr<DisplayObject> pCharacter;
                    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
                    EventId mEventId;
                    unsigned char unknown038[0x20];
                    CFunctionPtr CFunction;
                    Ptr<NotifyLoadInitC> pNLoadInitCL;
                };

                // src: PDB 1.10.155 (struct, members)
                struct ActionQueueEntry
                {
                    ActionEntry* pActionRoot;
                    ActionEntry* pInsertEntry;
                    ActionEntry* pLastEntry;
                };

                // src: PDB 1.10.155 (struct, members, GetNewEntry, InsertEntry, AddToFreeList, HasEntries)
                struct ActionQueueType
                {
                    ActionEntry* GetNewEntry();
                    void AddToFreeList(ActionEntry* entry);

                    // a new entry placed after the insertion point of the level, which then points at it
                    ActionEntry* InsertEntry(ActionLevel lvl)
                    {
                        ActionEntry* p = GetNewEntry();

                        ActionQueueEntry& actionQueueEntry = Entries[lvl];

                        if (actionQueueEntry.pInsertEntry == 0)
                        {
                            p->pNextEntry = actionQueueEntry.pActionRoot;
                            actionQueueEntry.pActionRoot = p;
                        }
                        else
                        {
                            p->pNextEntry = actionQueueEntry.pInsertEntry->pNextEntry;
                            actionQueueEntry.pInsertEntry->pNextEntry = p;
                        }
                        actionQueueEntry.pInsertEntry = p;
                        if (p->pNextEntry == 0)
                            actionQueueEntry.pLastEntry = p;
                        ++ModId;

                        return p;
                    }

                    bool HasEntries(ActionLevel lvl) const { return Entries[lvl].pActionRoot != 0; }

                    ActionQueueEntry Entries[AL_Total];
                    int ModId;
                    ActionEntry* pFreeEntry;
                    unsigned int FreeEntriesCount;
                    void* pHeap;
                };

                // src: PDB 1.10.155 (struct, members, the constructor, the destructor, getNext)
                struct ActionQueueIterator
                {
                    int ModId;
                    ActionQueueType* pActionQueue;
                    ActionEntry* pCurEntry;
                    ActionEntry* pRootEntry;
                    ActionEntry* pLastEntry;
                    ActionLevel Level;

                    ActionQueueIterator(ActionLevel lvl, ActionQueueType* pactionQueue, ActionEntry* rootEntry = 0)
                    {
                        pActionQueue = pactionQueue;
                        ModId = 0;
                        Level = lvl;
                        pLastEntry = 0;
                        pRootEntry = rootEntry;
                        pCurEntry = (pRootEntry) ? pRootEntry->pNextEntry : pActionQueue->Entries[Level].pActionRoot;
                    }

                    // the last entry handed out goes back to the free list
                    ~ActionQueueIterator()
                    {
                        if (pLastEntry)
                            pActionQueue->AddToFreeList(pLastEntry);
                    }

                    const ActionEntry* getNext();
                };

                ActionEntry* InsertEmptyAction(ActionLevel lvl)
                {
                    return ActionQueue.InsertEntry(lvl);
                }

                void RequeueActionQueue(ActionLevel srclvl, ActionLevel dstlvl);

                unsigned char unknown000[0x88];
                ActionQueueType ActionQueue;
            };

            // src: PC_PDB_2019 0x1420c7a40 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void MovieRoot::RequeueActionQueue(ActionLevel srclvl, ActionLevel dstlvl)
            {
                if (ActionQueue.HasEntries(srclvl))
                {
                    ActionQueueIterator iter(srclvl, &ActionQueue);
                    const ActionEntry* paction;

                    while ((paction = iter.getNext()) != 0)
                    {
                        *InsertEmptyAction(dstlvl) = *paction;
                    }
                }
            }

            // src: PC_PDB_2019 0x1420ee4c0 (function name)
            // @f4-second-body 0x1420ee4c0
            // the next entry of the level, taken off the queue; the entry handed out before goes back to the free list
            const MovieRoot::ActionEntry* MovieRoot::ActionQueueIterator::getNext()
            {
                if (pActionQueue->ModId != ModId)
                {
                    ModId = pActionQueue->ModId;
                    pCurEntry = (pRootEntry) ? pRootEntry->pNextEntry : pActionQueue->Entries[Level].pActionRoot;
                }

                ActionEntry* pentry = pCurEntry;
                if (pCurEntry)
                {
                    if (pCurEntry == pActionQueue->Entries[Level].pInsertEntry)
                    {
                        if (pCurEntry->pNextEntry)
                            pActionQueue->Entries[Level].pInsertEntry = pCurEntry->pNextEntry;
                        else
                            pActionQueue->Entries[Level].pInsertEntry = pRootEntry;
                    }
                    if (pCurEntry == pActionQueue->Entries[Level].pActionRoot)
                        pActionQueue->Entries[Level].pActionRoot = pCurEntry->pNextEntry;
                    else if (pRootEntry)
                        pRootEntry->pNextEntry = pCurEntry->pNextEntry;
                    pCurEntry = pCurEntry->pNextEntry;
                }
                if (pActionQueue->Entries[Level].pActionRoot == 0)
                {
                    pActionQueue->Entries[Level].pInsertEntry = 0;
                    pActionQueue->Entries[Level].pLastEntry = 0;
                }
                if (pLastEntry)
                {
                    pLastEntry->pNextEntry = 0;
                    pActionQueue->AddToFreeList(pLastEntry);
                    ++pActionQueue->ModId;
                    ModId = pActionQueue->ModId;
                }
                pLastEntry = pentry;
                return pentry;
            }
        }
    }
}
}   // namespace f4m_1420c7a40
