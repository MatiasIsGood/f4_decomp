// src/f4staging/f4blk_142090000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <math.h>

// @f4 0x14209ef90
namespace f4m_14209ef90 {
// src: PC_PDB_2019 0x14209ef90 (function name, parameter name, the locals st, evt and mouseUpEvt)
// src: PDB 1.10.155 (class, struct, enumeration, member, method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (class and its slots up to Free)
class MemoryHeap
{
public:
struct HeapDesc;
struct LimitHandler;

virtual ~MemoryHeap();
virtual void CreateArena(size_t, SysAllocPaged*) = 0;
virtual void DestroyArena(size_t) = 0;
virtual bool ArenaIsEmpty(size_t) = 0;
virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
virtual void SetLimitHandler(LimitHandler*) = 0;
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

// src: PDB 1.10.155 (class template, the delete operator)
template <int Tag>
class NewOverrideBase
{
public:
static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the accessors); the library declares every member SF_INLINE (forced inline), written here as the plain keyword
template <class Elem>
class Ptr
{
public:
__forceinline Ptr() : pObject(0) {}
__forceinline Ptr(Elem& r) : pObject(&r) {}
__forceinline Ptr(Elem* pobj)
{
    if (pobj)
        pobj->AddRef();
    pObject = pobj;
}
__forceinline Ptr(const Ptr& src)
{
    if (src.pObject)
        src.pObject->AddRef();
    pObject = src.pObject;
}

__forceinline ~Ptr()
{
    if (pObject)
        pObject->Release();
}

__forceinline bool operator==(const Ptr& other) const { return pObject == other.pObject; }
__forceinline bool operator!=(const Ptr& other) const { return pObject != other.pObject; }
__forceinline bool operator==(Elem* pother) const { return pObject == pother; }
__forceinline bool operator!=(Elem* pother) const { return pObject != pother; }

__forceinline const Ptr& operator=(const Ptr& src)
{
    if (src.pObject)
        src.pObject->AddRef();
    if (pObject)
        pObject->Release();
    pObject = src.pObject;
    return *this;
}

__forceinline const Ptr& operator=(Elem* psrc)
{
    if (psrc)
        psrc->AddRef();
    if (pObject)
        pObject->Release();
    pObject = psrc;
    return *this;
}

__forceinline const Ptr& operator=(Elem& src)
{
    if (pObject)
        pObject->Release();
    pObject = &src;
    return *this;
}

__forceinline void Clear()
{
    if (pObject)
        pObject->Release();
    pObject = 0;
}

__forceinline Elem* GetPtr() const { return pObject; }
__forceinline Elem& operator*() const { return *pObject; }
__forceinline Elem* operator->() const { return pObject; }
__forceinline operator Elem*() const { return pObject; }

private:
Elem* pObject;
};

// src: PDB 1.10.155 (class template, members pObject and Owner, the accessors)
template <class Elem>
class AutoPtr
{
public:
Elem* GetPtr() const { return pObject; }

private:
Elem* pObject;
bool Owner;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
ArrayDefaultPolicy() : Capacity(0) {}

size_t Capacity;
};

// src: PDB 1.10.155 (class template, the construction, the destruction and the moves of an element)
template <class T>
class ConstructorMov
{
public:
static void Construct(void* p) { ::new (p) T; }
static void Construct(void* p, const T& source) { ::new (p) T(source); }

static void ConstructArray(void* p, size_t count)
{
    unsigned char* pdata = static_cast<unsigned char*>(p);

    for (size_t i = 0; i < count; ++i, pdata += sizeof(T))
        Construct(pdata);
}

static void CopyArrayBackward(T* dst, const T* src, size_t count) { memmove(dst, src, count * sizeof(T)); }
};

// src: PDB 1.10.155 (class template, the local-heap array allocator; its members are not used here)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class T, int StatTag>
struct AllocatorLH : public AllocatorBaseLH<StatTag>, public ConstructorMov<T>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
template <class T, class AllocType, class PolicyType>
struct ArrayDataBase
{
typedef T ValueType;

ArrayDataBase() : Data(0), Size(0) {}

void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

T* Data;
size_t Size;
PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base, Resize)
template <class T, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<T, AllocType, PolicyType>
{
void Resize(size_t newSize)
{
    size_t oldSize = this->Size;

    this->ResizeNoConstruct(this, newSize);

    if (newSize > oldSize)
        AllocType::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
};

// src: PDB 1.10.155 (class template, member Data, GetSize, Clear, PopBack, InsertAt, operator[])
template <class DataType>
class ArrayBase
{
public:
typedef typename DataType::ValueType ValueType;
typedef ConstructorMov<ValueType> AllocatorType;

size_t GetSize() const { return Data.Size; }
void Clear() { Data.Resize(0); }
void PopBack(size_t count = 1) { Data.Resize(Data.Size - count); }

void InsertAt(size_t index, const ValueType& val)
{
    Data.Resize(Data.Size + 1);

    if (index < Data.Size - 1)
        AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);

    AllocatorType::Construct(Data.Data + index, val);
}

ValueType& operator[](size_t index) { return Data.Data[index]; }

protected:
DataType Data;
};

// src: PDB 1.10.155 (class template, base)
template <class T, int StatTag, class Policy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor; the non-thread-safe counter is released out of line)
class RefCountNTSImplCore
{
public:
virtual ~RefCountNTSImplCore();

int GetRefCount() const { return RefCount; }

protected:
int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
__forceinline void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
void Release() const;
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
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

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy, CreateWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
virtual ~RefCountWeakSupportImpl();

WeakPtrProxy* CreateWeakProxy() const;

protected:
WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class T, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release, the object accessors); the library declares the AddRef and Release SF_INLINE
class WeakPtrProxy : public NewOverrideBase<2>
{
public:
__forceinline bool IsAlive() const { return pObject != 0; }
RefCountWeakSupportImpl* GetObject() const { return pObject; }

__forceinline void AddRef() { RefCount++; }

__forceinline void Release()
{
    RefCount--;

    if (RefCount == 0)
        delete this;
}

private:
int RefCount;
RefCountWeakSupportImpl* pObject;
};

// src: PDB 1.10.155 (class template, member pProxy, the conversion to a strong pointer)
template <class Elem>
class WeakPtr
{
public:
WeakPtr() {}

__forceinline void operator=(Elem* ptr)
{
    if (ptr)
        pProxy = *ptr->CreateWeakProxy();
    else
        pProxy.Clear();
}

operator Ptr<Elem>() const { return Ptr<Elem>(GetObjectThroughProxy()); }

private:
__forceinline Elem* GetObjectThroughProxy() const
{
    Elem* pobject = 0;

    if (pProxy)
    {
        if (pProxy->IsAlive())
        {
            pobject = static_cast<Elem*>(pProxy->GetObject());

            if (pobject->GetRefCount() == 0)
                pobject = 0;
        }
        else
            pProxy.Clear();
    }

    return pobject;
}

mutable Ptr<WeakPtrProxy> pProxy;
};

// src: PDB 1.10.155 (class, member States, the constructors)
class KeyModifiers
{
public:
enum
{
    Initialized_Bit = 0x80
};

KeyModifiers() : States(0) {}
KeyModifiers(unsigned char st) : States(static_cast<unsigned char>(st | Initialized_Bit)) {}

unsigned char States;
};

// src: PDB 1.10.155 (class, the tick counter)
class Timer
{
public:
static unsigned __int64 GetTicks();
};

namespace Render
{
// src: PDB 1.10.155 (class template, members x and y)
template <class T>
class Point
{
public:
Point() : x(0), y(0) {}
Point(T v) : x(v), y(v) {}
Point(const Point& p) : x(p.x), y(p.y) {}

Point& operator=(const Point& p)
{
x = p.x;
y = p.y;
return *this;
}

T x, y;
};
}

namespace GFx
{
class InteractiveObject;
class AvmInteractiveObjBase;
class ASMovieRootBase;
class ASSupport;

// src: PDB 1.10.155 (class template, the logging base of a display object)
template <class T>
class LogBase
{
public:
virtual ~LogBase();
virtual bool IsVerboseActionErrors() const;
};

// src: PDB 1.10.155 (class, the event identifier with its mouse and keyboard members)
class EventId
{
public:
enum IdCode
{
Event_Invalid,
Event_MouseMove = 0x000008,
Event_MouseDown = 0x000010,
Event_MouseUp = 0x000020,
Event_ReleaseOutside = 0x001000,
Event_RollOver = 0x002000,
Event_RollOut = 0x004000,
Event_DragOver = 0x008000,
Event_DragOut = 0x010000,
Event_MouseOver = 0x100000A,
Event_MouseOut = 0x100000B,
Event_Click = 0x100000C,
Event_DoubleClick = 0x100000D,
Event_MouseWheel = 0x100000E
};

EventId(unsigned long id) : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
{
ControllerIndex = -1;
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

// src: PDB 1.10.155 (class, base, the constructor)
class ButtonEventId : public EventId
{
public:
ButtonEventId(unsigned long id, int mouseIndex = -1, unsigned rollOverCnt = 0, unsigned char buttonId = 0) : EventId(id)
{
ButtonId = buttonId;
MouseIndex = static_cast<char>(mouseIndex);
RollOverCnt = static_cast<unsigned char>(rollOverCnt);
}
};

// src: PDB 1.10.155 (class, base, the listener interface and its slots, the members pListener, KeyboardIndex, Keymap and Toggled; the key queue is a gap; the modifiers accessor is called out of line)
class KeyboardState : public RefCountBase<KeyboardState, 2>
{
public:
class IListener
{
public:
virtual ~IListener();
virtual void OnKeyDown(InteractiveObject* pmovie, const EventId& evt, int keyMask) = 0;
virtual void OnKeyUp(InteractiveObject* pmovie, const EventId& evt, int keyMask) = 0;
virtual void Update(const EventId& evt) = 0;
};

KeyModifiers GetKeyModifiers() const;

IListener* pListener;
unsigned char gap018[0x64c];
unsigned char KeyboardIndex;
unsigned char Keymap[29];
bool Toggled[3];
};

// src: PDB 1.10.155 (class, the mouse state with the members the events read)
class MouseState
{
public:
enum MouseButtonMask
{
MouseButton_Left = 1
};

Ptr<InteractiveObject> GetActiveEntity() const { return *const_cast<WeakPtr<InteractiveObject>*>(&ActiveEntity); }
Ptr<InteractiveObject> GetTopmostEntity() const { return *const_cast<WeakPtr<InteractiveObject>*>(&TopmostEntity); }
Ptr<InteractiveObject> GetMouseButtonDownEntity(unsigned buttonIdx) const;

void SetActiveEntity(InteractiveObject* pch) { ActiveEntity = pch; }
void SetMouseButtonDownEntity(unsigned buttonIdx, InteractiveObject* pch);

bool IsMouseMoved() const { return MouseMoved; }
void SetMouseInsideEntityLast(bool f) { MouseInsideEntityLast = f; }
bool IsMouseInsideEntityLast() const { return MouseInsideEntityLast; }
void ResetMouseMovedState()
{
MouseMoved = false;
WheelDelta = 0;
}

unsigned GetButtonsState() const { return CurButtonsState; }
unsigned GetPrevButtonsState() const { return PrevButtonsState; }
Render::Point<float> GetLastPosition() const { return LastPosition; }
int GetWheelDelta() const { return WheelDelta; }

WeakPtr<InteractiveObject> TopmostEntity;
WeakPtr<InteractiveObject> PrevTopmostEntity;
WeakPtr<InteractiveObject> ActiveEntity;
ArrayLH<WeakPtr<InteractiveObject>, 2, ArrayDefaultPolicy> MouseButtonDownEntities;
unsigned int CurButtonsState;
unsigned int PrevButtonsState;
Render::Point<float> LastPosition;
unsigned int mPresetCursorType;
unsigned int CursorType;
int WheelDelta;
bool TopmostEntityIsNull : 1;
bool PrevTopmostEntityWasNull : 1;
bool MouseInsideEntityLast : 1;
bool MouseMoved : 1;
bool Activated : 1;
};

// src: PDB 1.10.155 (class, vtable of the interface to the script machine)
class AvmDisplayObjBase
{
public:
virtual ~AvmDisplayObjBase();
virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
virtual void unknown010() = 0;
virtual void unknown018() = 0;
virtual void unknown020() = 0;
virtual void unknown028() = 0;
virtual void unknown030() = 0;
virtual void unknown038() = 0;
virtual void unknown040() = 0;
virtual void unknown048() = 0;
virtual void unknown050() = 0;
virtual void unknown058() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
virtual void unknown060() = 0;
virtual void unknown068() = 0;
virtual void unknown070() = 0;
virtual void unknown078() = 0;
virtual void unknown080() = 0;
virtual void unknown088() = 0;
virtual void unknown090() = 0;
virtual void unknown098() = 0;
virtual void unknown0a0() = 0;
virtual void unknown0a8() = 0;
};

// src: PDB 1.10.155 (class, bases, members, the slots up to GetType and the members the mouse events read)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
enum
{
Mask_Unloaded = 0x10
};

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
virtual int GetType() const;

bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }
bool IsAncestor(DisplayObjectBase* ch) const;
InteractiveObject* GetParent() const { return pParent; }

AvmDisplayObjBase* GetAvmObjImpl()
{
return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

ASMovieRootBase* pASRoot;
unsigned int Id;
int Depth;
unsigned int CreateFrame;
InteractiveObject* pParent;
unsigned char gap040[0x2a];
unsigned short Flags;
unsigned char BlendMode;
unsigned char AvmObjOffset;
unsigned char gap06e[2];
};

// src: PDB 1.10.155 (class, base, members)
class DisplayObject : public DisplayObjectBase
{
public:
virtual void unknown290();
virtual void unknown298();
virtual void unknown2a0();

unsigned char gap070[0x20];
};

// src: PDB 1.10.155 (class, base, the slots after GetType, the flags, the roll-over counter and the mouse event slots)
class InteractiveObject : public DisplayObject
{
public:
enum
{
Mask_MouseDisabled = 0x001000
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
virtual void PropagateMouseEvent(const EventId& id);
virtual bool OnMouseEvent(const EventId& id);

bool IsMouseDisabledFlagSet() const { return (Flags & Mask_MouseDisabled) != 0; }
unsigned IncrementRollOverCnt() { return RollOverCnt++; }
unsigned DecrementRollOverCnt() { return (RollOverCnt != 0) ? --RollOverCnt : ~0u; }

AvmInteractiveObjBase* GetAvmIntObj() { return GetAvmObjImpl()->ToAvmInteractiveObjBase(); }

unsigned char gap090[0x28];
unsigned long Flags;
unsigned char gap0bc[4];
unsigned char RollOverCnt;
unsigned char gap0c1[0x17];
};

class MovieImpl;
}
}

namespace Scaleform
{
namespace GFx
{
// src: PDB 1.10.155 (class, the empty constants base)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the state bag interface: its vtable, GetStateBagImpl and the virtual destructor named)
class StateBag : public FileTypeConstants
{
public:
virtual StateBag* GetStateBagImpl() const;
virtual ~StateBag();
virtual void unknown010() = 0;
virtual void unknown018() = 0;
virtual void unknown020() = 0;
};

// src: PDB 1.10.155 (class, bases, the member pASMovieRoot and the vtable slots 1 to 67, unused ones by offset)
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
virtual ~Movie();
virtual void unknown008() = 0;
virtual void unknown010() = 0;
virtual void unknown018() = 0;
virtual void unknown020() = 0;
virtual void unknown028() = 0;
virtual void unknown030() = 0;
virtual void unknown038() = 0;
virtual void unknown040() = 0;
virtual void unknown048() = 0;
virtual void unknown050() = 0;
virtual void unknown058() = 0;
virtual void unknown060() = 0;
virtual void unknown068() = 0;
virtual void unknown070() = 0;
virtual void unknown078() = 0;
virtual void unknown080() = 0;
virtual void unknown088() = 0;
virtual void unknown090() = 0;
virtual void unknown098() = 0;
virtual void unknown0a0() = 0;
virtual void unknown0a8() = 0;
virtual void unknown0b0() = 0;
virtual void unknown0b8() = 0;
virtual void unknown0c0() = 0;
virtual void unknown0c8() = 0;
virtual void unknown0d0() = 0;
virtual void unknown0d8() = 0;
virtual void unknown0e0() = 0;
virtual void unknown0e8() = 0;
virtual void unknown0f0() = 0;
virtual void unknown0f8() = 0;
virtual void unknown100() = 0;
virtual void unknown108() = 0;
virtual void unknown110() = 0;
virtual void unknown118() = 0;
virtual void unknown120() = 0;
virtual void unknown128() = 0;
virtual void unknown130() = 0;
virtual void unknown138() = 0;
virtual void unknown140() = 0;
virtual void unknown148() = 0;
virtual void unknown150() = 0;
virtual void unknown158() = 0;
virtual void unknown160() = 0;
virtual void unknown168() = 0;
virtual void unknown170() = 0;
virtual void unknown178() = 0;
virtual void unknown180() = 0;
virtual void unknown188() = 0;
virtual void unknown190() = 0;
virtual void unknown198() = 0;
virtual void unknown1a0() = 0;
virtual void unknown1a8() = 0;
virtual void unknown1b0() = 0;
virtual void unknown1b8() = 0;
virtual void unknown1c0() = 0;
virtual void unknown1c8() = 0;
virtual void unknown1d0() = 0;
virtual void unknown1d8() = 0;
virtual void unknown1e0() = 0;
virtual void unknown1e8() = 0;
virtual void unknown1f0() = 0;
virtual void unknown1f8() = 0;
virtual void unknown200() = 0;
virtual void unknown208() = 0;
virtual void unknown210() = 0;
virtual void unknown218() = 0;

Ptr<ASMovieRootBase> pASMovieRoot;
};

// src: PDB 1.10.155 (class, base, the members the mouse events read, GetMouseState and GetKeyboardState, the drag state)
class MovieImpl : public Movie
{
public:
// src: PDB 1.10.155 (class, the drag state with its constructor)
class DragState
{
public:
DragState() : pCharacter(0), pTopmostEntity(0), LockCenter(false), Bound(false), BoundLT(0.0f), BoundRB(0.0f), CenterDelta(0.0f), MouseIndex(~0u)
{
}

InteractiveObject* pCharacter;
InteractiveObject* pTopmostEntity;
bool LockCenter;
bool Bound;
Render::Point<float> BoundLT;
Render::Point<float> BoundRB;
Render::Point<float> CenterDelta;
unsigned int MouseIndex;
};

MouseState* GetMouseState(unsigned mouseIndex)
{
if (mouseIndex >= 1)
    return 0;

return &mMouseState[mouseIndex];
}

KeyboardState* GetKeyboardState(unsigned keyboardIndex)
{
if (keyboardIndex < 1)
    return &KeyboardStates[keyboardIndex];

return 0;
}

void GetDragState(unsigned mouseIndex, DragState* st);
void SetDragStateTopmostEntity(unsigned mouseIndex, InteractiveObject* topmostEntity);

unsigned char gap020[0x21b0];
MouseState mMouseState[1];
unsigned char gap2220[0x10];
KeyboardState KeyboardStates[1];
};
}
}

namespace Scaleform
{
namespace GFx
{
// src: PDB 1.10.155 (class, base, the slots up to SetMovie, the members pMovieImpl, pASSupport and AVMVersion)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
virtual ~ASMovieRootBase();
virtual void SetMovie(MovieImpl* pmovie);
virtual void unknown010() = 0;
virtual void unknown018() = 0;
virtual void unknown020() = 0;
virtual void unknown028() = 0;
virtual void unknown030() = 0;
virtual void unknown038() = 0;
virtual void unknown040() = 0;
virtual void unknown048() = 0;
virtual void unknown050() = 0;
virtual void unknown058() = 0;
virtual void unknown060() = 0;
virtual void GenerateMouseEvents(unsigned int mouseIndex) = 0;

MovieImpl* pMovieImpl;
Ptr<ASSupport> pASSupport;
unsigned char AVMVersion;
};

// src: PDB 1.10.155 (class, base)
class DisplayObjContainer : public InteractiveObject
{
public:
unsigned char gap0d8[0x38];
};

namespace AS3
{
// src: PDB 1.10.155 (class, the interface object of a display object; its stage test is called out of line)
class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
{
public:
bool IsStageAccessible() const;

unsigned char gap008[0x30];
};

// src: PDB 1.10.155 (class, bases, the double-click test)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
bool IsDoubleClickEnabled() const { return (Flags & 2) != 0; }
unsigned IncrementMouseOverCnt() { return MouseOverCnt++; }
unsigned DecrementMouseOverCnt() { return (MouseOverCnt != 0) ? --MouseOverCnt : ~0u; }

unsigned char MouseOverCnt;
unsigned char Flags;
};

// the library's conversion from an interactive object to its script interface (null stays null); the library declares it SF_INLINE (forced inline), written as the plain keyword
__forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
if (!po)
return 0;

return static_cast<AvmInteractiveObj*>(po->GetAvmIntObj());
}

// src: PDB 1.10.155 (class, base, the stage of the movie)
class Stage : public DisplayObjContainer
{
public:
unsigned char gap110[0x20];
};

// src: PDB 1.10.155 (class, base, the member that enables the extensions)
class VM
{
public:
unsigned char gap000[0x2d0];
};

// src: PDB 1.10.155 (class, base, the member that enables the extensions)
class ASVM : public VM
{
public:
unsigned char gap2d0[0xf0];
bool ExtensionsEnabled;
};

// src: PDB 1.10.155 (class, the interface of the interpreter to the user interface, the output and op-code hooks)
class FlashUI
{
public:
enum StateType
{
sError = 0,
sBreakpoint = 1,
sPreStep = 2,
sStep = 3
};

virtual ~FlashUI();
virtual void unknown008() = 0;
virtual bool OnOpCode(unsigned __int64 opCode) = 0;

StateType State;
bool NeedToCheck;
};

// src: PDB 1.10.155 (class, bases, the interpreter root with its mouse state and the mouse event generation)
class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener
{
public:
// src: PDB 1.10.155 (struct, the per-mouse roll-over stack, the last mouse-over object and the double-click table)
struct MouseState
{
// src: PDB 1.10.155 (struct, members PrevClickTime and PrevPosition)
struct DoubleClickInfo
{
unsigned long PrevClickTime;
Render::Point<float> PrevPosition;
};

DoubleClickInfo& GetDoubleClickInfo(unsigned buttonMask);

ArrayLH<Ptr<InteractiveObject>, 323, ArrayDefaultPolicy> RolloverStack;
Ptr<InteractiveObject> LastMouseOverObj;
DoubleClickInfo DblClick[16];
};

virtual ~MovieRoot();
virtual void GenerateMouseEvents(unsigned int mouseIndex);

// the library declares GetAVM, GetStage and GetMovieImpl SF_INLINE-less members: plain accessors
ASVM* GetAVM() const { return pAVM.GetPtr(); }
Stage* GetStage() const { return pStage.GetPtr(); }
GFx::MovieImpl* GetMovieImpl() const { return pMovieImpl; }

unsigned char gap040[8];
AutoPtr<ASVM> pAVM;
unsigned char gap058[0x100];
Ptr<Stage> pStage;
unsigned char gap160[0x220];
MouseState mMouseState[1];
};

inline float TwipsToPixels(float x) { return x * 0.05f; }

// @f4-second-body 0x1420a5930
// written after the Scaleform GFx 4.3 source (the library defines it in the interpreter root's source file)
MovieRoot::MouseState::DoubleClickInfo& MovieRoot::MouseState::GetDoubleClickInfo(unsigned buttonMask)
{
unsigned idx;

if (buttonMask > 4)
    idx = (unsigned)logf((float)buttonMask);
else
{
    static const unsigned ll[] = { 0, 1, 2, 0, 3 };

    idx = ll[buttonMask];
}

return DblClick[idx];
}

// src: PC_PDB_2019 0x14209ef90 (function name, parameter name, the locals st, evt and mouseUpEvt)
// written after the Scaleform GFx 4.3 source
void MovieRoot::GenerateMouseEvents(unsigned int mouseIndex)
{
GFx::MouseState& mouse = *pMovieImpl->GetMouseState(mouseIndex);
Ptr<InteractiveObject> activeObj = mouse.GetActiveEntity();
Ptr<InteractiveObject> topObj = mouse.GetTopmostEntity();

GFx::MovieImpl::DragState st;
pMovieImpl->GetDragState(mouseIndex, &st);

if (st.MouseIndex == mouseIndex)
{
if (st.pCharacter)
{
if (!st.pCharacter->IsMouseDisabledFlagSet())
{
    if (!st.pTopmostEntity || !ToAvmInteractiveObj(st.pTopmostEntity)->IsStageAccessible())
        pMovieImpl->SetDragStateTopmostEntity(mouseIndex, topObj);
    else
        topObj = st.pTopmostEntity;
}
}
}

if (activeObj && activeObj->IsUnloaded())
activeObj = 0;

if (topObj && topObj->IsUnloaded())
topObj = 0;

Ptr<InteractiveObject> prevActiveObj = activeObj;

KeyModifiers keyMods = 0;
KeyboardState* keyboard = GetMovieImpl()->GetKeyboardState(mouseIndex);
keyMods = keyboard->GetKeyModifiers();

unsigned char checkCount = GetAVM()->ExtensionsEnabled ? 16 : 1;
unsigned changeMask = mouse.GetPrevButtonsState() ^ mouse.GetButtonsState();

InteractiveObject* topSafe = topObj ? topObj.GetPtr() : static_cast<InteractiveObject*>(pStage.GetPtr());

if (mouse.GetPrevButtonsState() & GFx::MouseState::MouseButton_Left)
{
if (!mouse.IsMouseInsideEntityLast())
{
if (topObj == activeObj)
{
    if (activeObj)
    {
        ButtonEventId evt(EventId::Event_DragOver, mouseIndex, activeObj->IncrementRollOverCnt());
        evt.KeysState = keyMods;
        activeObj->OnMouseEvent(evt);
    }

    mouse.SetMouseInsideEntityLast(true);
}
}
else
{
if (topObj != activeObj)
{
    if (activeObj)
    {
        ButtonEventId evt(EventId::Event_DragOut, mouseIndex, activeObj->DecrementRollOverCnt());
        evt.KeysState = keyMods;
        activeObj->OnMouseEvent(evt);
    }

    mouse.SetMouseInsideEntityLast(false);
}
}
}

if (topObj != activeObj)
{
size_t stackSize = mMouseState[mouseIndex].RolloverStack.GetSize();
ptrdiff_t i;

for (i = static_cast<ptrdiff_t>(stackSize) - 1; i >= 0; --i)
{
if (!topObj || (mMouseState[mouseIndex].RolloverStack[i] != topObj && !mMouseState[mouseIndex].RolloverStack[i]->IsAncestor(topObj)))
{
    ButtonEventId evt(EventId::Event_RollOut, mouseIndex, mMouseState[mouseIndex].RolloverStack[i]->DecrementRollOverCnt());
    evt.KeysState = keyMods;
    mMouseState[mouseIndex].RolloverStack[i]->OnMouseEvent(evt);
}
else
    break;
}

mMouseState[mouseIndex].RolloverStack.PopBack(stackSize - i - 1);

if (activeObj)
{
mMouseState[mouseIndex].LastMouseOverObj = activeObj;
ButtonEventId evt(EventId::Event_MouseOut, mouseIndex, ToAvmInteractiveObj(activeObj)->DecrementMouseOverCnt());
evt.KeysState = keyMods;
activeObj->OnMouseEvent(evt);

mMouseState[mouseIndex].LastMouseOverObj = 0;
}
}

for (unsigned char buttonIdx = 0; buttonIdx < checkCount; ++buttonIdx)
{
unsigned buttonMask = 1 << buttonIdx;

if (((changeMask >> buttonIdx) & 0x1) != 0)
{
if (mouse.GetPrevButtonsState() & buttonMask)
{
    MovieRoot::MouseState::DoubleClickInfo& dci = mMouseState[mouseIndex].GetDoubleClickInfo(buttonIdx);

    if (mouse.GetMouseButtonDownEntity(buttonIdx))
    {
        ButtonEventId evt(EventId::Event_ReleaseOutside, mouseIndex, 0, buttonIdx);
        evt.KeysState = keyMods;
        mouse.GetMouseButtonDownEntity(buttonIdx)->OnMouseEvent(evt);
    }

    ButtonEventId mouseUpEvt(EventId::Event_MouseUp, mouseIndex, 0, buttonIdx);
    mouseUpEvt.KeysState = keyMods;
    topSafe->OnMouseEvent(mouseUpEvt);

    if (mouse.IsMouseInsideEntityLast())
    {
        bool dblClick = false;
        unsigned long tm = static_cast<unsigned long>(Timer::GetTicks() / 1000);

        if (dci.PrevClickTime != 0)
        {
            Render::Point<float> pt = mouse.GetLastPosition();
            int ax = static_cast<int>(TwipsToPixels(pt.x));
            int ay = static_cast<int>(TwipsToPixels(pt.y));

            if (tm <= dci.PrevClickTime + 300 && static_cast<int>(TwipsToPixels(dci.PrevPosition.x)) == ax && static_cast<int>(TwipsToPixels(dci.PrevPosition.y)) == ay)
                dblClick = true;
        }

        if (dblClick && ToAvmInteractiveObj(topSafe)->IsDoubleClickEnabled())
        {
            ButtonEventId evt(EventId::Event_DoubleClick, mouseIndex, 0, buttonIdx);
            evt.KeysState = keyMods;
            topSafe->OnMouseEvent(evt);
        }
        else if (topSafe == mouse.GetMouseButtonDownEntity(buttonIdx))
        {
            ButtonEventId evt(EventId::Event_Click, mouseIndex, 0, buttonIdx);
            evt.KeysState = keyMods;
            topSafe->OnMouseEvent(evt);
        }

        if (dblClick)
            dci.PrevClickTime = 0;
        else
            dci.PrevClickTime = tm;

        dci.PrevPosition = mouse.GetLastPosition();
    }

    mouse.SetMouseButtonDownEntity(buttonIdx, 0);
}
}
}

if (mouse.GetWheelDelta() != 0)
{
ButtonEventId evt(EventId::Event_MouseWheel, mouseIndex);
evt.KeysState = keyMods;
evt.MouseWheelDelta = static_cast<char>(mouse.GetWheelDelta());
topSafe->OnMouseEvent(evt);
}

if (mouse.IsMouseMoved())
{
ButtonEventId evt(EventId::Event_MouseMove, mouseIndex);
evt.KeysState = keyMods;
evt.MouseWheelDelta = static_cast<char>(mouse.GetWheelDelta());
topSafe->OnMouseEvent(evt);

if (mouse.GetMouseButtonDownEntity(0) && mouse.GetMouseButtonDownEntity(0) != topSafe)
{
if (mouse.GetMouseButtonDownEntity(0)->GetType() == 4)
{
    ButtonEventId evt(EventId::Event_MouseMove, mouseIndex, 0, 0);
    evt.KeysState = keyMods;
    mouse.GetMouseButtonDownEntity(0)->PropagateMouseEvent(evt);
}
}
}

if (topObj != activeObj)
{
activeObj = topObj;

if (activeObj)
{
bool fireRollover = true;
size_t stackSize = mMouseState[mouseIndex].RolloverStack.GetSize();

if (stackSize)
{
    for (ptrdiff_t i = static_cast<ptrdiff_t>(stackSize) - 1; i >= 0; --i)
    {
        if (mMouseState[mouseIndex].RolloverStack[i] == activeObj)
        {
            fireRollover = false;
            break;
        }
    }
}

if (fireRollover)
{
    Ptr<InteractiveObject> cur = activeObj;
    InteractiveObject* stage = GetStage();
    size_t idx = mMouseState[mouseIndex].RolloverStack.GetSize();

    for (; cur && cur != stage; cur = cur->GetParent())
    {
        if (idx != 0)
        {
            if (mMouseState[mouseIndex].RolloverStack[idx - 1] == cur)
                break;
        }

        ButtonEventId evt(EventId::Event_RollOver, mouseIndex, cur->IncrementRollOverCnt());
        evt.KeysState = keyMods;
        cur->OnMouseEvent(evt);
        mMouseState[mouseIndex].RolloverStack.InsertAt(idx, cur);
    }
}

ButtonEventId evt(EventId::Event_MouseOver, mouseIndex, ToAvmInteractiveObj(activeObj)->IncrementMouseOverCnt());
evt.KeysState = keyMods;
activeObj->OnMouseEvent(evt);
mMouseState[mouseIndex].LastMouseOverObj = 0;
}

mouse.SetMouseInsideEntityLast(true);
}
else if (!topObj)
{
mMouseState[mouseIndex].RolloverStack.Clear();
}

for (unsigned char buttonIdx = 0; buttonIdx < checkCount; ++buttonIdx)
{
unsigned buttonMask = 1 << buttonIdx;

if (((changeMask >> buttonIdx) & 0x1) != 0)
{
if ((mouse.GetPrevButtonsState() & buttonMask) == 0)
{
    ButtonEventId evt(EventId::Event_MouseDown, mouseIndex);
    evt.KeysState = keyMods;
    InteractiveObject* activeSafe = activeObj ? activeObj.GetPtr() : static_cast<InteractiveObject*>(pStage.GetPtr());
    evt.ButtonId = buttonIdx;
    activeSafe->OnMouseEvent(evt);
    mouse.SetMouseButtonDownEntity(buttonIdx, activeSafe);

    mouse.SetMouseInsideEntityLast(true);
}
}
}

mouse.SetActiveEntity(activeObj);
mouse.ResetMouseMovedState();
}
}
}
}
}   // namespace f4m_14209ef90
