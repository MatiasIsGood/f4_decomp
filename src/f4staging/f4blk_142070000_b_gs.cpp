// src/f4staging/f4blk_142070000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14207b1e0
namespace f4m_14207b1e0 {
// src: PC_PDB_2019 0x14207b1e0 (function name, parameter names, the local r)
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

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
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
    size_t GetSize() const { return Data.Size; }

    ArrayDataT Data;
};

// src: PDB 1.10.155 (class template, the local-heap array)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

namespace Render
{
// src: PDB 1.10.155 (class template, the four corner members)
template <class T>
class RectData
{
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

// src: PDB 1.10.155 (class template, base, the copy constructor and the SetRect it goes through)
template <class T>
class Rect : public RectData<T>
{
public:
    Rect(const Rect<T>& source) { SetRect(source); }

    void SetRect(const Rect<T>& source) { SetRect(source.x1, source.y1, source.x2, source.y2); }
    void SetRect(T left, T top, T right, T bottom)
    {
        this->x1 = left;
        this->y1 = top;
        this->x2 = right;
        this->y2 = bottom;
    }
};
}

namespace GFx
{
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class MovieDefRootNode;
class AvmDisplayObjBase;

class ASMovieRootBase;
class DisplayObjectBase;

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
        Mask_Unloaded = 0x10,
        Mask_InteractiveObject = 0x80,
        Mask_ScriptableObject = 0x100,
        Mask_Unloading = 0x1000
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

    InteractiveObject* GetParent() const { return pParent; }
    void SetParent(InteractiveObject* parent) { pParent = parent; }
    void SetDepth(int newDepth) { Depth = newDepth; }

    void SetUnloaded(bool on = true)
    {
        if (!on)
            SetUnloading(false);
        (on) ? (Flags |= Mask_Unloaded) : (Flags &= (~Mask_Unloaded));
    }
    void SetUnloading(bool on = true) { (on) ? (Flags |= Mask_Unloading) : (Flags &= (~Mask_Unloading)); }

    bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
    InteractiveObject* CharToInteractiveObject_Unsafe();
    bool IsScriptableObject() const { return (Flags & Mask_ScriptableObject) != 0; }
    DisplayObject* CharToScriptableObject();
    DisplayObjContainer* CharToDisplayObjContainer_Unsafe();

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

// src: PDB 1.10.155 (class, base, members pScrollRect and Flags, the slots after the base's, the scroll rectangle
// accessors); the members before them are gaps
class DisplayObject : public DisplayObjectBase
{
public:
    virtual void SetAcceptAnimMoves(bool);
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();

    void SetScrollRect(const Render::Rect<double>*);

    const Render::Rect<double>* GetScrollRect() const { return pScrollRect ? &pScrollRect->Rectangle : 0; }

protected:
    // src: PDB 1.10.155 (struct, base, member Rectangle); the members after it are one gap
    struct ScrollRectInfo : public NewOverrideBase<322>
    {
        Render::Rect<double> Rectangle;
        unsigned char unknown020[0x50];
    };

    unsigned char unknown070[0x10];
    ScrollRectInfo* pScrollRect;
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

// src: PDB 1.10.155 (CharToInteractiveObject_Unsafe); defined after the classes
InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
{
    return static_cast<InteractiveObject*>(this);
}

// src: PDB 1.10.155 (CharToScriptableObject); defined after the classes
DisplayObject* DisplayObjectBase::CharToScriptableObject()
{
    return IsScriptableObject() ? static_cast<DisplayObject*>(this) : 0;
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

    size_t GetCount() const { return DisplayObjectArray.GetSize(); }

    void AddEntryAtIndex(DisplayObjectBase*, unsigned __int64, DisplayObjectBase*);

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
    unsigned int GetNumChildren() const { return (unsigned)mDisplayList.GetCount(); }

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

// src: PDB 1.10.155 (CharToDisplayObjContainer_Unsafe); defined after the classes
DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer_Unsafe()
{
    return static_cast<DisplayObjContainer*>(this);
}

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
// The static member Enabled of the application domain class has no name in the shared map: its address is read through
// this placeholder, inside IsEnabled.
extern bool DAT_143866608;

// src: PDB 1.10.155 (class, the static IsEnabled); the members are one gap
class VMAppDomain
{
public:
    static bool IsEnabled() { return DAT_143866608; }

    unsigned char unknown000[0x58];
};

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

    void SetAppDomain(VMAppDomain& appDomain);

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

// src: PDB 1.10.155 (class, bases, the container accessors, the methods this code calls)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    const DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<const DisplayObjContainer*>(GetDispObj()); }
    DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(GetDispObj()); }
    DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }
    unsigned int GetNumChildren() const { return GetDisplayObjContainer()->GetNumChildren(); }

    bool SetChildIndex(DisplayObjectBase*, unsigned int);
    DisplayObjectBase* RemoveChild(DisplayObjectBase*);
    void AddChildAt(DisplayObjectBase* ch, unsigned int index);
};

// src: PDB 1.10.155 (ToAvmDisplayObjContainer, kept copy 0x1420d8a00); defined after the class
AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
{
    if (!po)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}

// src: PC_PDB_2019 0x14207b1e0 (function name, parameter names, the local r)
// Written after the Scaleform GFx 4.2 source
void AvmDisplayObjContainer::AddChildAt(DisplayObjectBase* ch, unsigned int index)
{
    if (index > GetNumChildren())
        index = GetNumChildren();
    DisplayList& children = GetDisplayList();

    // a child that already has a parent is taken from it first
    if (ch->GetParent())
    {
        // the same parent: the child only moves
        if (ch->GetParent() == GetDisplayObjContainer())
        {
            SetChildIndex(ch, index);
            return;
        }
        ToAvmDisplayObjContainer(ch->GetParent()->CharToDisplayObjContainer_Unsafe())->RemoveChild(ch);
    }
    children.AddEntryAtIndex(GetDispObj(), index, ch);
    ch->SetParent(GetIntObj());
    ch->SetDepth(-1);
    ch->SetUnloaded(false);
    if (ch->IsInteractiveObject())
    {
        InteractiveObject* interactive = ch->CharToInteractiveObject_Unsafe();
        if (interactive->IsInPlayList())
            ToAvmInteractiveObj(interactive)->MoveBranchInPlayList();
    }
    DisplayObject* scriptable = ch->CharToScriptableObject();
    AvmDisplayObj* added = ToAvmDisplayObj(scriptable);
    added->SetAppDomain(*AppDomain);
    added->OnAdded(false);

    // the scroll rectangle, if it was set, is applied again
    const Render::Rect<double>* scrollRect = scriptable->GetScrollRect();
    if (scrollRect)
    {
        Render::Rect<double> r = *scrollRect;
        scriptable->SetScrollRect(&r);
    }
}

// src: PC_PDB_2019 0x1420ce570 (function name, parameter name)
// @f4-second-body 0x1420ce570
void AvmDisplayObj::SetAppDomain(VMAppDomain& appDomain)
{
    if (VMAppDomain::IsEnabled())
    {
        AppDomain = &appDomain;
    }
}
}
}
}
}   // namespace f4m_14207b1e0
