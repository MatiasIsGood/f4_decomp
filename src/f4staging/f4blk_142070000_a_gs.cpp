// src/f4staging/f4blk_142070000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14207afc0
namespace f4m_14207afc0 {
namespace Scaleform {

namespace Render {

class TreeNode;

// src: PC_PDB_2019 (Render::Rect<double>, the scroll rectangle; copied member by member)
template <class T>
class Rect
{
public:
    void SetRect(const Rect<T>& r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

}  // namespace Render

// src: PC_PDB_2019 (Ptr<C>: one pointer)
template <class C>
class Ptr
{
public:
    C* pObject;
};

// src: PC_PDB_2019 (RefCountBaseWeakSupport<C,Stat>: vtable, count, weak proxy; 0x18 bytes)
class RefCountWeakSupportImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

    int RefCount;
    void* pWeakProxy;
};

template <class C, int Stat>
class RefCountBaseWeakSupport : public RefCountWeakSupportImpl
{
};

namespace GFx {

class ASMovieRootBase;
class InteractiveObject;
class DisplayObject;
class AvmDisplayObjBase;

// src: PC_PDB_2019 (LogBase<C>: vtable only)
template <class C>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PC_PDB_2019 (GFx::ResourceId, 4 bytes)
class ResourceId
{
public:
    unsigned Id;
};

// src: PC_PDB_2019 (GFx::DisplayObjectBase, 0x70 bytes; mask names reasoned from this function)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
    enum FlagMasks
    {
        Mask_Unloaded = 0x10,
        Mask_InteractiveObject = 0x80,
        Mask_ScriptableObject = 0x100,
        Mask_JustLoaded = 0x1000
    };

    static bool IsInteractiveObjectFlag(unsigned short flags) { return (flags & Mask_InteractiveObject) != 0; }
    bool IsScriptableObject() const { return (Flags & Mask_ScriptableObject) != 0; }
    DisplayObjectBase* GetParent() const { return pParentChar; }

    // The AVM half of the object lives AvmObjOffset * 4 bytes into it.
    AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<size_t>(this) + (static_cast<size_t>(AvmObjOffset) << 2));
    }

    inline DisplayObject* CharToScriptableObject();
    inline InteractiveObject* CharToInteractiveObject_Unsafe();

    ASMovieRootBase* pASRoot;                  // 0x20
    ResourceId Id;                             // 0x28
    int Depth;                                 // 0x2c
    unsigned CreateFrame;                      // 0x30
    union
    {
        InteractiveObject* pParent;            // 0x38
        DisplayObjectBase* pParentChar;
    };
    float LastHitTestX;                        // 0x40
    float LastHitTestY;                        // 0x44
    Ptr<Render::TreeNode> pRenNode;            // 0x48
    void* pGeomData;                           // 0x50
    void* pPerspectiveData;                    // 0x58
    void* pIndXFormData;                       // 0x60
    unsigned short ClipDepth;                  // 0x68
    unsigned short Flags;                      // 0x6a
    unsigned char BlendMode;                   // 0x6c
    unsigned char AvmObjOffset;                // 0x6d
};

// src: PC_PDB_2019 (GFx::DisplayObject; the scroll rectangle pointer at 0x80, name reasoned)
class DisplayObject : public DisplayObjectBase
{
public:
    const Render::Rect<double>* GetScrollRect() const { return pScrollRect; }
    void SetScrollRect(const Render::Rect<double>* prect);

    void* pUnknown70;                          // 0x70
    void* pUnknown78;                          // 0x78
    Render::Rect<double>* pScrollRect;         // 0x80
};

// src: PC_PDB_2019 (GFx::InteractiveObject)
class InteractiveObject : public DisplayObject
{
public:
    bool IsInPlayList() const;
};

inline DisplayObject* DisplayObjectBase::CharToScriptableObject()
{
    return IsScriptableObject() ? static_cast<DisplayObject*>(this) : 0;
}

inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
{
    return static_cast<InteractiveObject*>(this);
}

// src: PC_PDB_2019 (GFx::DisplayList: the entry count at +8, the change flags at +0x2a)
class DisplayList
{
public:
    unsigned long long GetCount() const { return Count; }
    void SetFlags(unsigned char flags) { Flags |= flags; }
    void AddEntryAtIndex(DisplayObjectBase* powner, unsigned long long index, DisplayObjectBase* ch);

    void* pEntries;                            // 0x00
    unsigned long long Count;                  // 0x08
    char Unknown10[0x2a - 0x10];
    unsigned char Flags;                       // 0x2a
};

// src: PC_PDB_2019 (GFx::DisplayObjContainer: the display list at 0xd8)
class DisplayObjContainer : public InteractiveObject
{
public:
    DisplayList& GetDisplayList() { return mDisplayList; }

    char Unknown88[0xd8 - 0x88];
    DisplayList mDisplayList;                  // 0xd8
};

class AvmInteractiveObjBase;
class AvmDisplayObjContainerBase;

// src: PC_PDB_2019 (GFx::AvmDisplayObjBase vtable: slot 1 ToAvmInteractiveObjBase, slot 5 ToAvmDispContainerBase,
// slot 19 takes a bool, name reasoned)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual void* ToAvmSpriteBase();
    virtual void* ToAvmButtonBase();
    virtual void* ToAvmTextFieldBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void OnAdded(bool byTimeline);
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

// The application domain copy is gated by this global flag (meaning unknown).
extern bool DAT_143866608;

namespace AS3 {

// src: PC_PDB_2019 (AS3::AvmDisplayObj, 0x38 bytes: the display object at 0x18, a pointer at 0x28 shared with children)
class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<DisplayObjContainer*>(pDispObj); }

    void* pUnknown08;                          // 0x08
    void* pUnknown10;                          // 0x10
    DisplayObject* pDispObj;                   // 0x18
    void* pUnknown20;                          // 0x20
    void* pAppDomain;                          // 0x28 name reasoned
    void* pUnknown30;                          // 0x30
};

// src: PC_PDB_2019 (AS3::AvmInteractiveObj, 0x48 bytes: AvmInteractiveObjBase at 0x38)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    void MoveBranchInPlayList();

    void* pUnknown40;                          // 0x40
};

// src: PC_PDB_2019 (AS3::AvmDisplayObjContainer, 0x50 bytes: AvmDisplayObjContainerBase at 0x48)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    void AddChild(DisplayObjectBase* ch);
    DisplayObjectBase* RemoveChild(DisplayObjectBase* ch);
    bool SetChildIndex(DisplayObjectBase* ch, unsigned index);
};

inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjectBase* po)
{
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}

inline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
}

inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
{
    return po ? static_cast<AvmDisplayObj*>(po->GetAvmObjImpl()) : 0;
}

// src: PC_PDB_2019 0x14207afc0
void AvmDisplayObjContainer::AddChild(DisplayObjectBase* ch)
{
    DisplayList& dl = GetDisplayObjContainer()->GetDisplayList();
    unsigned long long index = dl.GetCount();
    if (ch->GetParent())
    {
        if (ch->GetParent() == GetDisplayObjContainer())
        {
            SetChildIndex(ch, static_cast<unsigned>(index - 1));
            return;
        }
        ToAvmDisplayObjContainer(ch->GetParent())->RemoveChild(ch);
    }

    // Q14: the 64-bit count is passed truncated to 32 bits (the game loads it whole and passes r8d).
    dl.AddEntryAtIndex(GetDisplayObjContainer(), static_cast<unsigned>(index), ch);
    dl.SetFlags(3);
    ch->pParentChar = GetDisplayObjContainer();

    // Q14: the flags go through a local (read before the depth store, stored, then tested from the local);
    // written on the member the clear becomes a read-modify-write and the test re-reads it.
    unsigned flags = ch->Flags;
    ch->Depth = -1;
    // Q14: the mask is narrowed to 16 bits (and eax, 0xefef rather than 0xffffefef).
    flags &= static_cast<unsigned short>(~(DisplayObjectBase::Mask_Unloaded | DisplayObjectBase::Mask_JustLoaded));
    ch->Flags = static_cast<unsigned short>(flags);
    if (DisplayObjectBase::IsInteractiveObjectFlag(flags))
    {
        InteractiveObject* pio = ch->CharToInteractiveObject_Unsafe();
        if (pio->IsInPlayList())
            ToAvmInteractiveObj(pio)->MoveBranchInPlayList();
    }

    DisplayObject* pdispObj = ch->CharToScriptableObject();
    AvmDisplayObj* pavmObj = ToAvmDisplayObj(pdispObj);
    if (DAT_143866608)
        pavmObj->pAppDomain = pAppDomain;
    pavmObj->OnAdded(false);

    const Render::Rect<double>* pscrollRect = pdispObj->GetScrollRect();
    if (pscrollRect)
    {
        Render::Rect<double> r;
        r.SetRect(*pscrollRect);
        pdispObj->SetScrollRect(&r);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14207afc0
