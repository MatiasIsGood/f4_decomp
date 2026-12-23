// src/f4staging/f4blk_1420b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1420ba050
namespace f4m_1420ba050 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420ba050()
{
    return false;
}
}   // namespace f4m_1420ba050

// @f4 0x1420ba060
namespace f4m_1420ba060 {
struct RefCounted_1420ba060
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;              
    uint32_t unk24;
};

struct Handle_1420ba060
{
    uint64_t unk00;
    RefCounted_1420ba060* ptr;
    RefCounted_1420ba060* cached;
};

void FUN_1420c6790(RefCounted_1420ba060* object);

void FUN_1420ba060(Handle_1420ba060* handle)
{
    uintptr_t cached = (uintptr_t)handle->cached;
    if (cached == 0)
        cached = (uintptr_t)handle->ptr;

    if (cached & 1)
        --cached;
    handle->cached = (RefCounted_1420ba060*)cached;

    RefCounted_1420ba060* ptr = handle->ptr;
    if (ptr == 0)
        return;

    uintptr_t raw = (uintptr_t)ptr;
    if (raw & 1)
    {
        handle->ptr = (RefCounted_1420ba060*)(raw - 1);
    }
    else
    {
        uint32_t flags = ptr->flags;
        if ((flags & 0x3fffff) != 0)
        {
            ptr->flags = flags - 1;
            FUN_1420c6790(ptr);
        }
    }
    handle->ptr = 0;
}
}   // namespace f4m_1420ba060

// @f4 0x1420ba0d0
namespace f4m_1420ba0d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1420ba0d0() {
}
}   // namespace f4m_1420ba0d0

// @f4 0x1420ba330
namespace f4m_1420ba330 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420ba330()
{
    return true;
}
}   // namespace f4m_1420ba330

// @f4 0x1420ba340
namespace f4m_1420ba340 {
void FUN_1420ba650();

void FUN_1420ba340(void)
{
    FUN_1420ba650();
    return;
}
}   // namespace f4m_1420ba340

// @f4 0x1420ba360
namespace f4m_1420ba360 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct WeakProxy {
  unsigned count;
  void release();
};
struct ASStringNode {
  char links[24];
  unsigned count;
};
extern void FUN_1420c6790(void *);
struct GCObject {
  void release() {
    if (count & 0x3fffff) {
      --count;
      FUN_1420c6790(this);
    }
  }
  char state[32];
  unsigned count;
};
struct Value;
extern void FUN_1420c6890(Value *);
struct MemoryHeap;
struct HeapOps {
  void *operations[12];
  void (*Free)(MemoryHeap *, void *);
};
struct MemoryHeap {
  HeapOps *ops;
};
extern MemoryHeap *DAT_146577eb0;
inline void WeakProxy::release() {
  if (!--count)
    DAT_146577eb0->ops->Free(DAT_146577eb0, this);
}
struct Value {
  unsigned flags;
  WeakProxy *weak;
  union {
    GCObject *object;
    ASStringNode *text;
  };
  GCObject *closure;
  void resetWeakFields() {
    weak = 0;
    object = 0;
    closure = 0;
    flags &= ~0x21fu;
  }
  enum Kind {
    Undefined,
    LastPrimitive = 9,
    String = 10,
    LastObject = 15,
    LastClosure = 17
  };
};
struct MovieRoot;
struct DisplayObject {
  void addRef() { ++refCount; }
  void *vtable;
  int refCount;
  char displayState[0x14];
  MovieRoot *root;
};
struct EventId {
  unsigned id, keyCode, asciiCode;
  unsigned char wcharCode;
  unsigned char keyStorage[3];
  unsigned char keyboardIndex, mouseIndex, button, rollover;
  EventId &operator=(const EventId &s) {
    id = s.id;
    keyCode = s.keyCode;
    asciiCode = s.asciiCode;
    wcharCode = s.wcharCode;
    keyboardIndex = s.keyboardIndex;
    mouseIndex = s.mouseIndex;
    button = s.button;
    rollover = s.rollover;
    return *this;
  }
};
extern void FUN_14210ecb0(void *);
extern void FUN_1420c6790(void *);
extern void FUN_14210ec90(void *);
struct ActionEntry {
  ActionEntry *next;
  int type;
  DisplayObject *target;
  GCObject *action;
  EventId event;
  Value function;
  void *callback, *notification;
  void setEvent(const EventId &id) {
    event = id;
    void *&function = callback;
    function = 0;
  }
};
extern ActionEntry *FUN_1420b1530(MovieRoot *, int);
struct EventHandler {
  void *vtable, *listener, *eventTarget;
  DisplayObject *display;
  char handlerState[0x10];
  unsigned char flags;
  bool hasHandlers() const { return eventTarget || listener; }

  bool FUN_1420ba360(const EventId &);
};
bool EventHandler::FUN_1420ba360(const EventId &id) {

  switch (id.id) {
  case 0x1000015:
  case 0x1000016:
    if (hasHandlers()) {
      DisplayObject *object = display;
      ActionEntry *entry = FUN_1420b1530(display->root, 3);

      entry->type = 1;
      if (object)
        object->addRef();
      if (entry->target)
        FUN_14210ecb0(entry->target);
      entry->target = object;
      entry->setEvent(id);
      if (entry->action) {
        if (size_t(entry->action) & 1)
          entry->action =
              reinterpret_cast<GCObject *>(size_t(entry->action) - 1);
        else
          entry->action->release();
        entry->action = 0;
      }
      {
        Value &value = entry->function;
        unsigned flags = value.flags;
        if (static_cast<Value::Kind>(flags & 31) > Value::LastPrimitive) {
          if (static_cast<unsigned char>(flags >> 9) & 1) {
            value.weak->release();
            value.resetWeakFields();
          } else
            FUN_1420c6890(&value);
        }
        value.flags &= ~31u;
      }
      if (entry->notification)
        FUN_14210ec90(entry->notification);
      entry->notification = 0;
    }
    break;
  case 0x1000013:
    if (hasHandlers()) {
      DisplayObject *object = display;
      ActionEntry *entry = FUN_1420b1530(display->root, 5);

      entry->type = 1;
      if (object)
        object->addRef();
      if (entry->target)
        FUN_14210ecb0(entry->target);
      entry->target = object;
      entry->setEvent(id);
      if (entry->action) {
        if (size_t(entry->action) & 1)
          entry->action =
              reinterpret_cast<GCObject *>(size_t(entry->action) - 1);
        else
          entry->action->release();
        entry->action = 0;
      }
      {
        Value &value = entry->function;
        unsigned flags = value.flags;
        if (static_cast<Value::Kind>(flags & 31) > Value::LastPrimitive) {
          if (static_cast<unsigned char>(flags >> 9) & 1) {
            value.weak->release();
            value.resetWeakFields();
          } else
            FUN_1420c6890(&value);
        }
        value.flags &= ~31u;
      }
      if (entry->notification)
        FUN_14210ec90(entry->notification);
      entry->notification = 0;
    }
    break;
  case 2:
    if (hasHandlers() && (flags & 2)) {
      DisplayObject *object = display;
      ActionEntry *entry = FUN_1420b1530(display->root, 2);

      entry->type = 1;
      if (object)
        object->addRef();
      if (entry->target)
        FUN_14210ecb0(entry->target);
      entry->target = object;
      entry->setEvent(id);
      if (entry->action) {
        if (size_t(entry->action) & 1)
          entry->action =
              reinterpret_cast<GCObject *>(size_t(entry->action) - 1);
        else
          entry->action->release();
        entry->action = 0;
      }
      {
        Value &value = entry->function;
        unsigned flags = value.flags;
        if (static_cast<Value::Kind>(flags & 31) > Value::LastPrimitive) {
          if (static_cast<unsigned char>(flags >> 9) & 1) {
            value.weak->release();
            value.resetWeakFields();
          } else
            FUN_1420c6890(&value);
        }
        value.flags &= ~31u;
      }
      if (entry->notification)
        FUN_14210ec90(entry->notification);
      entry->notification = 0;
    }
    flags |= 2;
    break;
  default:
    return false;
  }
  return true;
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ba360

// @f4 0x1420ba630
namespace f4m_1420ba630 {
void FUN_1420ba650();

void FUN_1420ba630(void)
{
    FUN_1420ba650();
    return;
}
}   // namespace f4m_1420ba630

// @f4 0x1420ba650
namespace f4m_1420ba650 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;
typedef unsigned char UByte;

class MemoryHeap
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* p);
};

extern MemoryHeap* DAT_146577eb0;

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    volatile int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    C* pObject;
};

namespace GFx {

class KeyModifiers
{
public:
    UByte States;
};

class EventId
{
public:
    enum IdCode
    {
        Event_MouseMove = 0x8,
        Event_MouseDown = 0x10,
        Event_MouseUp = 0x20,
        Event_KeyDown = 0x2000,
        Event_KeyUp = 0x4000,
        Event_Rollover = 0x100000a,
        Event_Rollout = 0x100000e,
        Event_TextInput = 0x1000014
    };

    EventId& operator=(const EventId& other)
    {
        Id = other.Id;
        WcharCode = other.WcharCode;
        KeyCode = other.KeyCode;
        AsciiCode = other.AsciiCode;
        RollOverCnt = other.RollOverCnt;
        ControllerIndex = other.ControllerIndex;
        KeysState = other.KeysState;
        MouseWheelDelta = other.MouseWheelDelta;
        return *this;
    }

    UInt32 Id;
    UInt32 WcharCode;
    UInt32 KeyCode;
    union
    {
        UByte AsciiCode;
        UByte ButtonId;
        unsigned int TouchID;
    };
    UByte RollOverCnt;
    union
    {
        char ControllerIndex;
        char MouseIndex;
        char KeyboardIndex;
    };
    KeyModifiers KeysState;
    char MouseWheelDelta;
};

class ASMovieRootBase
{
};

class DisplayObject : public RefCountNTSImpl
{
public:
    void* pRenderNode;
    void* pDisplayCallback;
    ASMovieRootBase* pASRoot;
};

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual bool OnEvent(const EventId& id) = 0;
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

namespace AS3 {

class NotifyLoadInitC : public RefCountVImpl
{
};

template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    void* pRCCNext;
    void* pRCCPrev;
    void* pTraits;
    void* pVM;

protected:
    mutable UInt32 RefCount;
};

template <class T>
class SPtr
{
public:
    T* GetPtr() const
    {
        if ((UPInt)pObject & 1)
            return (T*)((UPInt)pObject - 1);
        return pObject;
    }

    SPtr& operator=(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            if (pObject)
            {
                if ((UPInt)pObject & 1)
                    pObject = (T*)((UPInt)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = p;
        }
        return *this;
    }

    operator bool() const { return pObject != 0; }

    T* pObject;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunkFunction = 9,
        kKindMask = 0x1f
    };

    struct WeakProxy
    {
        void Release()
        {
            if (--RefCount == 0)
                DAT_146577eb0->Free(this);
        }

        int RefCount;
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((UByte)(Flags >> 9) & 1) != 0; }

    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
            {
                Bonus.pWeakProxy->Release();
                Flags &= ~(0x200 | kKindMask);
                Bonus.pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
            {
                ReleaseInternal();
            }
        }
    }

    __forceinline void SetUndefined()
    {
        Release();
        Flags &= ~kKindMask;
    }

private:
    void ReleaseInternal();

    UInt32 Flags;
    union
    {
        WeakProxy* pWeakProxy;
    } Bonus;
    union
    {
        struct
        {
            void* _1;
            void* _2;
        } VS;
    } value;
};

namespace Instances {
namespace fl_events {
class EventDispatcher : public RefCountBaseGC<328>
{
public:
    bool Dispatch(const EventId& evtId, GFx::DisplayObject* target);
};
}
namespace fl_display {
class DisplayObject : public fl_events::EventDispatcher
{
};
}
}

typedef void (*CFunctionType)();

class MovieRoot : public ASMovieRootBase
{
public:
    enum ActionLevel
    {
        AL_Highest,
        AL_High,
        AL_Frame,
        AL_EnterFrame,
        AL_Manual
    };

    struct ActionEntry
    {
        enum EntryType
        {
            Entry_None,
            Entry_Event
        };

        __forceinline void SetAction(DisplayObject* pchar, const EventId& id)
        {
            Type = Entry_Event;
            pCharacter = pchar;
            mEventId = id;
            CFunction = 0;
            pAS3Obj = 0;
            Function.SetUndefined();
            pNLoadInitCL = 0;
        }

        ActionEntry* pNextEntry;
        EntryType Type;
        Ptr<DisplayObject> pCharacter;
        SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
        EventId mEventId;
        Value Function;
        CFunctionType CFunction;
        Ptr<NotifyLoadInitC> pNLoadInitCL;
    };

    ActionEntry* InsertEmptyAction(ActionLevel lvl);
};

class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    virtual bool OnEvent(const EventId& id);
    bool FUN_1420ba360(const EventId& id);

    MovieRoot* GetAS3Root() const { return static_cast<MovieRoot*>(pDispObj->pASRoot); }
    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr; }
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        UPInt obj = (UPInt)(pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject);
        if (obj & 1)
            --obj;
        return (Instances::fl_display::DisplayObject*)obj;
    }

protected:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    DisplayObject* pDispObj;
    const char* pClassName;
    void* AppDomain;
    UByte Flags;
};

class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    virtual bool OnEvent(const EventId& id);

    UByte MouseOverCnt;
    UByte Flags;
};

// src: PC_PDB_2019 0x1420ba650
bool AvmInteractiveObj::OnEvent(const EventId& id)
{
    switch (id.Id)
    {
    case EventId::Event_TextInput:
    {
        DisplayObject* pdispObj = pDispObj;
        MovieRoot::ActionEntry* pe = GetAS3Root()->InsertEmptyAction(MovieRoot::AL_Manual);
        pe->SetAction(pdispObj, id);
        return true;
    }

    case EventId::Event_MouseMove:
    case EventId::Event_MouseDown:
    case EventId::Event_MouseUp:
    case EventId::Event_KeyDown:
    case EventId::Event_KeyUp:
    case 0x100000b:
    case 0x100000c:
    case 0x100000d:
    case EventId::Event_Rollover:
    case EventId::Event_Rollout:
        if (HasAS3Obj())
        {
            DisplayObject* pdispObj = pDispObj;
            GetAS3Obj()->Dispatch(id, pdispObj);
        }
        return true;

    default:
        return FUN_1420ba360(id);
    }
}

}
}
}
}   // namespace f4m_1420ba650

// @f4 0x1420ba810
namespace f4m_1420ba810 {
// src: PDB 1.10.155 (function name, parameter name and the local e)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct)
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

// src: PDB 1.10.155 (Alloc, AllocInHeap, Free)
class Memory
{
public:
    static void* Alloc(size_t size, size_t alignment) { return DAT_146577eb0->Alloc(size, alignment, 0); }
    static void* AllocInHeap(MemoryHeap* heap, size_t size, size_t alignment) { return heap->Alloc(size, alignment, 0); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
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

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments,
// operator->, the conversion to a pointer, GetPtr)
template <class Held>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(Held* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    const Ptr& operator=(Held* psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }

    Held* operator->() const { return pObject; }
    operator Held*() const { return pObject; }
    Held* GetPtr() const { return pObject; }

protected:
    Held* pObject;
};

class String;

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class, member States, the constructor from a byte, IsShiftPressed); the shift bit is
// 1 (a literal, the PDB lacks the enumerator)
class KeyModifiers
{
public:
    KeyModifiers() : States(0) {}
    // the initialized bit is 0x80 (a literal, the PDB lacks the enumerator)
    KeyModifiers(unsigned char st) : States(static_cast<unsigned char>(st | 0x80)) {}

    bool IsShiftPressed() const { return (States & 1) != 0; }

    unsigned char States;
};

// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { ++RefCount; }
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

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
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
class ASStringManager;
class ASString;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);
    ASStringNode* CreateStringNode(const char* pstr, size_t length);
    inline ASString CreateConstString(const char* pstr);
    inline ASString CreateString(const char* pstr, size_t length);

    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

class ASString;

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
    unsigned int GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    char operator[](unsigned int index) const { return pNode->pData[index]; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }

    ASStringNode* SubstringNode(int start, int end) const;
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};

// the manager's creators, once the string class is complete
// src: PC_PDB_2019 0x14208a080 (function name)
inline ASString ASStringManager::CreateConstString(const char* pstr)
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}

// src: PDB 1.10.155 (CreateString and its parameters)
inline ASString ASStringManager::CreateString(const char* pstr, size_t length)
{
    return ASString(CreateStringNode(pstr, length));
}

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

class MovieImpl;

// src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, slot 60 GetStringManager, CheckAvm,
// GetMovieImpl); the members after pMovieImpl are one gap; the library forces GetMovieImpl inline; the slots
// this function does not call are named by their vtable offsets
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*);
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
    virtual bool CheckAvm() = 0;
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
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
    virtual void unknown1d8();
    virtual ASStringManager* GetStringManager() const = 0;

    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

protected:
    MovieImpl* pMovieImpl;
    unsigned char unknown018[0x10];
};

class TimelineDef;

// src: PDB 1.10.155 (class, members CurButtonsState and PrevButtonsState, GetButtonsState,
// GetPrevButtonsState); the members before them are one gap
class MouseState
{
public:
    unsigned int GetButtonsState() const { return CurButtonsState; }
    unsigned int GetPrevButtonsState() const { return PrevButtonsState; }

    unsigned char unknown000[0x30];
    unsigned int CurButtonsState;
    unsigned int PrevButtonsState;
    unsigned char unknown038[0x18];
};

// src: PDB 1.10.155 (class, member pASMovieRoot, GetStringManager, member mMouseState, GetMouseState);
// the members before pASMovieRoot and between it and the mouse states are gaps; with more mice than the
// one supported (a literal, the PDB lacks the enumerator) there is no state
class MovieImpl
{
public:
    ASStringManager* GetStringManager() { return pASMovieRoot->GetStringManager(); }

    MouseState* GetMouseState(unsigned int mouseIndex)
    {
        if (mouseIndex >= 1)
            return 0;
        return &mMouseState[mouseIndex];
    }

private:
    unsigned char unknown000[0x18];
    ASMovieRootBase* pASMovieRoot;
    unsigned char unknown020[0x21b0];
    MouseState mMouseState[1];
};

class InteractiveObject;
class AvmDisplayObjBase;
class EventId;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

// src: PDB 1.10.155 (class template, slot 0)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (enumeration and its enumerators)
enum FocusMovedType
{
    GFx_FocusMovedByKeyboard = 2
};

// src: PDB 1.10.155 (struct, members PrevKeyCode, KeyCode, KeyboardIndex, KeysState, ManualFocus,
// InclFocusEnabled and Initialized); the members before them are one gap
struct ProcessFocusKeyInfo
{
    unsigned char unknown000[0x30];
    unsigned long PrevKeyCode;
    unsigned long KeyCode;
    unsigned char KeyboardIndex;
    unsigned char KeysState;
    bool ManualFocus;
    bool InclFocusEnabled;
    bool Initialized;
    unsigned char unknown03d[3];
};

// src: PDB 1.10.155 (class, enumerators IdCode, members Id, WcharCode, KeyCode, TouchID, RollOverCnt,
// ControllerIndex, KeysState and MouseWheelDelta, the constructors and the assignment)
class EventId
{
public:
    enum IdCode
    {
        Event_MouseDown = 0x10,
        Event_MouseUp = 0x20,
        Event_Press = 0x400,
        Event_Release = 0x800,
        Event_ReleaseOutside = 0x1000,
        Event_RollOver = 0x2000,
        Event_RollOut = 0x4000,
        Event_DragOver = 0x8000,
        Event_DragOut = 0x10000,
        Event_Click = 0x100000c,
        Event_Removed = 0x1000010
    };

    EventId() : Id(0), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0) { ControllerIndex = -1; }
    EventId(unsigned long id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }

    EventId& operator=(const EventId& o)
    {
        Id = o.Id;
        WcharCode = o.WcharCode;
        KeyCode = o.KeyCode;
        AsciiCode = o.AsciiCode;
        RollOverCnt = o.RollOverCnt;
        ControllerIndex = o.ControllerIndex;
        KeysState = o.KeysState;
        MouseWheelDelta = o.MouseWheelDelta;
        return *this;
    }

    unsigned long Id;
    unsigned long WcharCode;
    unsigned long KeyCode;
    union
    {
        unsigned char AsciiCode;
        unsigned int TouchID;
    };
    unsigned char RollOverCnt;
    union
    {
        char ControllerIndex;
        char MouseIndex;
    };
    KeyModifiers KeysState;
    char MouseWheelDelta;
};

// src: PDB 1.10.155 (class, bases, members pASRoot, pParent and Flags, the interactive-object flag mask, the slot
// GetVisible, GetParent, GetASMovieRoot, IsInteractiveObject); the other members are gaps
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

    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
    void SetDepth(int d) { Depth = d; }

    // the Avm object sits AvmObjOffset 32-bit words into the display object
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
    }

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[4];
    int Depth;
    unsigned char unknown030[8];
    InteractiveObject* pParent;
    unsigned char unknown040[0x2a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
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

// src: PDB 1.10.155 (class, member Flags, HasSpecialFrames, HasFrame_up, HasFrame_down and HasFrame_over);
// the members before Flags and after it are gaps; the frame bits are the literals 1, 2 and 4, the PDB lacks
// the enumerators
class SpriteDef
{
public:
    bool HasSpecialFrames() const { return (Flags & 7) != 0; }
    bool HasFrame_up() const { return (Flags & 1) != 0; }
    bool HasFrame_down() const { return (Flags & 2) != 0; }
    bool HasFrame_over() const { return (Flags & 4) != 0; }

    unsigned char unknown000[0x58];
    unsigned char Flags;
    unsigned char unknown059[7];
};

// src: PDB 1.10.155 (class, base, members pDef and Flags, GotoLabeledFrame, GetDef); the members between
// are gaps; the sprite flag is the literal 0x40, the PDB lacks the enumerator
class Sprite : public DisplayObject
{
public:
    bool GotoLabeledFrame(const char* label, int offset);

    TimelineDef* GetDef() const { return pDef.GetPtr(); }
    // the sprite-def flag is the literal 0x40, the PDB lacks the enumerator
    SpriteDef* GetSpriteDef() { return (Flags & 0x40) != 0 ? reinterpret_cast<SpriteDef*>(pDef.GetPtr()) : 0; }

    unsigned char unknown090[0x80];
    Ptr<TimelineDef> pDef;
    unsigned char unknown118[0x20];
    unsigned char Flags;
    unsigned char unknown139[7];
};

// src: PDB 1.10.155 (class, base, member Flags, slots, CheckAdvanceStatus, PropagateNoAdvanceGlobalFlag, the
// enumerators of the advance and play-list flags, their accessors, AddToOptimizedPlayList, ModifyOptimizedPlayList);
// the other members are gaps
class InteractiveObject : public DisplayObject
{
public:
    // src: PDB 1.10.155 (enumeration FocusEventType and its enumerators)
    enum FocusEventType
    {
        KillFocus = 0,
        SetFocus = 1
    };

    enum FlagMasks
    {
        Mask_NoAdvanceGlobal = 8,
        Mask_OptAdvList = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000,
        Mask_TrackAsMenu = 0x4000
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
    bool IsTrackAsMenuFlagSet() const { return ((Flags >> 14) & 1) != 0; }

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

// src: PDB 1.10.155 (class, base, virtual slots ActsAsButton to IsTabable); the slots this function does not
// call are named by their vtable offsets
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmDisplayObjContainerBase : public AvmDisplayObjBase
{
};

// src: PDB 1.10.155 (class, base)
class AvmSpriteBase : public AvmDisplayObjContainerBase
{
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

class Traits;

class Object;

namespace Instances
{
namespace fl
{
class Namespace;
}
}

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
    AS3Builtin_addedToStage = 30,
    AS3Builtin_removed = 0x1f,
    AS3Builtin_removedFromStage = 0x20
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

// src: PDB 1.10.155 (class, base); the members are one gap
class Namespace : public AS3::GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}

namespace fl_display
{
class DisplayObject;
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
    bool Bubbles : 1;
    bool Cancelable : 1;
    bool DefaultPrevented : 1;
    bool PropagationStopped : 1;
    bool ImmPropagationStopped : 1;
    bool WasDispatched : 1;
    unsigned char unknown05d[3];

    bool IsDefaultPrevented() const { return DefaultPrevented; }
};

class FocusEvent;

// src: PDB 1.10.155 (class, base, CreateEventObject, Dispatch); the members are one gap
class EventDispatcher : public fl::Object
{
public:
    SPtr<Event> CreateEventObject(const ASString&, bool, bool);
    SPtr<FocusEvent> CreateFocusEventObject(const ASString& type, fl_display::DisplayObject* relatedObj,
                                            unsigned int controllerIdx, bool shiftKey = false,
                                            unsigned int keyCode = 0);

    bool Dispatch(Event*, GFx::DisplayObject*);
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    bool Dispatch(const GFx::EventId& evtId, GFx::DisplayObject* dispObject);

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

// src: PDB 1.10.155 (class, base)
class InteractiveObject : public DisplayObject
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members ShiftKey, KeyCode and RelatedObj)
class FocusEvent : public Event
{
public:
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;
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
    virtual bool OnUnloading(bool m);

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }
    MovieRoot* GetAS3Root() const;

    // the script object of the display object; a pointer with its low bit set is read without it
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
    Instances::fl_display::DisplayObject* GetAS3ObjSafe() const { return GetAS3Obj(); }

    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }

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

// src: PDB 1.10.155 (GetAS3Obj); the library defines it force-inlined after the class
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

// src: PDB 1.10.155 (class, bases, members MouseOverCnt and Flags, GetIntObj, GetMovieImpl, OnEvent)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
    MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

    virtual bool OnEvent(const EventId& id);

    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
};

// src: PDB 1.10.155 (class, bases, members InitActionsExecuted and Flags, GetSprite, GetSpriteDef,
// IsButtonMode, OnEvent)
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
public:
    Sprite* GetSprite() const { return static_cast<Sprite*>(pDispObj); }
    SpriteDef* GetSpriteDef() const { return GetSprite()->GetSpriteDef(); }
    bool IsButtonMode() const { return (Flags & 1) != 0; }

    virtual bool OnEvent(const EventId& id);

    unsigned char unknown058[0x10];
    unsigned char Flags;
};

// src: PDB 1.10.155 (function name, parameter name and the local e)
// written after the Scaleform GFx 4.3 source
// In button mode a sprite with special frames goes to its up, down or over frame for the button events
// (a roll-over follows the menu tracking and the previous button state), a press also simulates a click
// on the script object, and every other event goes to the interactive object's handler
bool AvmSprite::OnEvent(const EventId& id)
{
    if (IsButtonMode())
    {
        SpriteDef* sp = GetSpriteDef();

        if (sp && sp->HasSpecialFrames())
        {
            switch (id.Id)
            {
            case EventId::Event_MouseUp:
            case EventId::Event_Release:
                if (sp->HasFrame_over())
                    GetSprite()->GotoLabeledFrame("_over", 0);
                break;

            case EventId::Event_RollOver:
                if (sp->HasFrame_over())
                {
                    MouseState& ms = *GetMovieImpl()->GetMouseState(id.MouseIndex);

                    if (GetIntObj()->IsTrackAsMenuFlagSet() && (ms.GetPrevButtonsState() & 1) != 0)
                        GetSprite()->GotoLabeledFrame("_down", 0);
                    else if ((ms.GetButtonsState() & 1) == 0)
                        GetSprite()->GotoLabeledFrame("_over", 0);
                }
                break;

            case EventId::Event_DragOut:
                if (GetIntObj()->IsTrackAsMenuFlagSet())
                {
                    if (sp->HasFrame_up())
                        GetSprite()->GotoLabeledFrame("_up", 0);
                }
                else if (sp->HasFrame_over())
                    GetSprite()->GotoLabeledFrame("_over", 0);
                break;

            case EventId::Event_MouseDown:
            case EventId::Event_DragOver:
                if (sp->HasFrame_down())
                    GetSprite()->GotoLabeledFrame("_down", 0);
                break;

            case EventId::Event_RollOut:
            case EventId::Event_ReleaseOutside:
                if (sp->HasFrame_up())
                    GetSprite()->GotoLabeledFrame("_up", 0);
                break;

            default:
                break;
            }
        }

        if (id.Id == EventId::Event_Press)
        {
            if (HasAS3Obj())
            {
                EventId e(id);
                e.Id = EventId::Event_Click;
                GetAS3Obj()->Dispatch(e, pDispObj);
            }

            return true;
        }
    }

    return AvmInteractiveObj::OnEvent(id);
}
}
}
}
}   // namespace f4m_1420ba810

// @f4 0x1420baa10
namespace f4m_1420baa10 {
namespace Scaleform { namespace GFx {
class EventId { public: unsigned long Id; };
class DisplayObject;
namespace AS3 { namespace Instances { namespace fl_events {
class EventDispatcher { public: bool Dispatch(const EventId& id, DisplayObject* target); };
}}}
namespace AS3 {
class AvmStage
{
public:
    virtual void v0();
    unsigned long long unk08;
    unsigned long long pObj;
    DisplayObject* pTarget;
    bool FUN_1420baa10(const EventId& id);
};
bool FUN_1420ba650(AvmStage*, const EventId&);
// src: PC_PDB_2019 0x1420baa10
bool AvmStage::FUN_1420baa10(const EventId& id)
{
    if (id.Id != 0x1000023)
        return FUN_1420ba650(this, id);
    unsigned long long p = pObj;
    if (p || unk08)
    {
        DisplayObject* t = pTarget;
        unsigned long long q = p ? p : unk08;
        if (q & 1) --q;
        ((Instances::fl_events::EventDispatcher*)q)->Dispatch(id, t);
    }
    return true;
}
}}}
}   // namespace f4m_1420baa10

// @f4 0x1420baa70
namespace f4m_1420baa70 {
void FUN_1420ba360();

void FUN_1420baa70(void)
{
    FUN_1420ba360();
    return;
}
}   // namespace f4m_1420baa70

// @f4 0x1420baa90
namespace f4m_1420baa90 {
void FUN_1420d18b0(void* data, uint64_t size);

struct Object_1420baa90
{
    uint64_t unk00;
    uint64_t data;      
    uint64_t size;      
};

void FUN_1420baa90(Object_1420baa90* buffer)
{
    uint64_t size = buffer->size;
    if (size == 0)
        size = buffer->data;
    if (size & 1)
        --size;
    FUN_1420d18b0(&buffer->data, size);
    buffer->size = 0;
}
}   // namespace f4m_1420baa90

// @f4 0x1420baae0
namespace f4m_1420baae0 {
extern void FUN_1420d18b0(uint64_t, uint64_t);

void FUN_1420baae0(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x10);
  if (value1 == 0) {
    value1 = *(uint64_t *)(argument1 + 8);
  }
  if ((value1 & 1) != 0) {
    value1 = value1 - 1;
  }
  FUN_1420d18b0((uint64_t)(argument1 + 8), (uint64_t)(value1));
  *(uint64_t *)(argument1 + 0x10) = 0;
  return;
}
}   // namespace f4m_1420baae0

// @f4 0x1420bab20
namespace f4m_1420bab20 {
extern void FUN_1420d18b0(uint64_t, uint64_t);

void FUN_1420bab20(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x10);
  if (value1 == 0) {
    value1 = *(uint64_t *)(argument1 + 8);
  }
  if ((value1 & 1) != 0) {
    value1 = value1 - 1;
  }
  FUN_1420d18b0((uint64_t)(argument1 + 8), (uint64_t)(value1));
  *(uint64_t *)(argument1 + 0x10) = 0;
  return;
}
}   // namespace f4m_1420bab20

// @f4 0x1420bab70
namespace f4m_1420bab70 {
extern void FUN_1420d18b0(uint64_t, uint64_t);

void FUN_1420bab70(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x10);
  if (value1 == 0) {
    value1 = *(uint64_t *)(argument1 + 8);
  }
  if ((value1 & 1) != 0) {
    value1 = value1 - 1;
  }
  FUN_1420d18b0((uint64_t)(argument1 + 8), (uint64_t)(value1));
  *(uint64_t *)(argument1 + 0x10) = 0;
  return;
}
}   // namespace f4m_1420bab70

// @f4 0x1420babc0
namespace f4m_1420babc0 {
extern void FUN_1420d18b0(uint64_t, uint64_t);

void FUN_1420babc0(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x10);
  if (value1 == 0) {
    value1 = *(uint64_t *)(argument1 + 8);
  }
  if ((value1 & 1) != 0) {
    value1 = value1 - 1;
  }
  FUN_1420d18b0((uint64_t)(argument1 + 8), (uint64_t)(value1));
  *(uint64_t *)(argument1 + 0x10) = 0;
  return;
}
}   // namespace f4m_1420babc0

// @f4 0x1420bac20
namespace f4m_1420bac20 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bac20() {
}
}   // namespace f4m_1420bac20

// @f4 0x1420bac40
namespace f4m_1420bac40 {
namespace Scaleform { namespace GFx {

struct AvmDisplayObjBase
{
    virtual void v00();
    virtual uint8_t* GetAvmObjImpl();
};

struct DisplayObjContainer
{
    uint32_t unkSlots[0x1a];
    uint8_t unk68;
    uint8_t unk69;
    uint8_t unk6a;
    uint8_t unk6b;
    uint8_t unk6c;
    uint8_t avmOffset;
};

struct InteractiveObject
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual InteractiveObject* FindInsertToPlayList(InteractiveObject* obj);
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual int CheckAdvanceStatus(bool playingNow);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    DisplayObjContainer* pParent;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    union
    {
        uint32_t uiFlags;
        struct
        {
            uint32_t uiFlagsLow : 21;
            uint32_t bBit21 : 1;
            uint32_t bBit22 : 1;
        };
    };
};

struct AvmTextFieldBase
{
    uint64_t unk00;
};

namespace AS3 {

struct AvmInteractiveObj
{
    virtual ~AvmInteractiveObj();
    uint64_t pAS3Obj;
    uint64_t pAS3RawPtr;
    InteractiveObject* pDispObj;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct AvmTextField : AvmInteractiveObj, AvmTextFieldBase
{
    virtual void OnEventLoad();
};

}
}}

extern void FUN_1422046a0(Scaleform::GFx::InteractiveObject* obj, Scaleform::GFx::InteractiveObject* after);
extern void FUN_1422040a0(Scaleform::GFx::InteractiveObject* obj);
extern void FUN_142203f40(Scaleform::GFx::InteractiveObject* obj);
extern void FUN_1420d18b0(uint64_t* slot, uint64_t ptr);

static inline Scaleform::GFx::InteractiveObject* GetParentObj(Scaleform::GFx::DisplayObjContainer* parent)
{
    if (parent != 0)
    {
        Scaleform::GFx::AvmDisplayObjBase* avmBase = (Scaleform::GFx::AvmDisplayObjBase*)&parent->unkSlots[parent->avmOffset];
        uint8_t* impl = avmBase->GetAvmObjImpl();
        if (impl != 0)
            return (Scaleform::GFx::InteractiveObject*)(impl - 0x38);
    }
    return 0;
}

// src: PC_PDB_2019 0x1420bac40
void Scaleform::GFx::AS3::AvmTextField::OnEventLoad()
{
    Scaleform::GFx::InteractiveObject* dispObj = pDispObj;
    Scaleform::GFx::InteractiveObject* after = GetParentObj(dispObj->pParent)->FindInsertToPlayList(dispObj);
    if (after != 0)
        FUN_1422046a0(dispObj, after);
    else
        FUN_1422040a0(dispObj);

    dispObj = pDispObj;
    uint32_t flags = dispObj->uiFlags;
    switch (dispObj->CheckAdvanceStatus(((uint8_t)(flags >> 21) & 1) != 0 && ((uint8_t)(flags >> 22) & 1) == 0))
    {
    case 1:
        FUN_142203f40(dispObj);
        break;
    case -1:
        dispObj->uiFlags |= 0x400000;
        break;
    }

    uint64_t ptr = pAS3RawPtr;
    if (ptr == 0)
        ptr = pAS3Obj;
    if ((ptr & 1) != 0)
        --ptr;
    FUN_1420d18b0(&pAS3Obj, ptr);
    pAS3RawPtr = 0;
}
}   // namespace f4m_1420bac40

// @f4 0x1420bad30
namespace f4m_1420bad30 {
void FUN_1420bad50();

void FUN_1420bad30(void)
{
    FUN_1420bad50();
    return;
}
}   // namespace f4m_1420bad30
