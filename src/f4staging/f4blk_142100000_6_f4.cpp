// src/f4staging/f4blk_142100000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421060e0
namespace f4m_1421060e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::ProcessLoadQueue
// src: PC_PDB_2019 0x1421060e0

typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Scaleform {

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, void* info);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator C*() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    unsigned RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

namespace GFx {

class LoaderImpl;
class MovieDefBindStates;
class LoadQueueEntry;

class StateBag {
public:
    void* pData;
};

class StateBagImpl : public RefCountImplCore, public StateBag {
};

class LoadStates : public RefCountVImpl {
public:
    char pad[0x80];
    LoadStates(LoaderImpl* ploader, StateBag* pstates, MovieDefBindStates* pbindStates = 0);
    void* operator new(UPInt sz) throw() { return DAT_146577eb0->Alloc(sz, 0); }
};

class LoadQueueEntry {
    friend class MovieImpl;
    LoadQueueEntry* pNext;
public:
    int Type;
    int Method;
    void* URL;
    UInt32 EntryTime;
    bool QuietOpen;
    bool Canceled;
    virtual ~LoadQueueEntry();
};

class MovieImpl;

class LoadQueueEntryMT {
protected:
    friend class MovieImpl;
    LoadQueueEntryMT* pNext;
    LoadQueueEntryMT* pPrev;
    MovieImpl* pMovieImpl;
    LoadQueueEntry* pQueueEntry;
public:
    virtual ~LoadQueueEntryMT();
    virtual bool LoadFinished() = 0;
    virtual bool IsPreloadingFinished() { return true; }
};

class ASMovieRootBase {
public:
    virtual ~ASMovieRootBase();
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
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void ProcessLoadQueueEntry(LoadQueueEntry* entry, LoadStates* pls);
};

class MovieDefImpl {
public:
    char pad[0x28];
    LoaderImpl* pLoaderImpl;
};

class MovieImpl {
public:
    char pad0[0x18];
    ASMovieRootBase* pASMovieRoot;
    LoadQueueEntry* pLoadQueueHead;
    UInt32 LastLoadQueueEntryCnt;
    char pad1[0x48 - 0x2c];
    MovieDefImpl* pMainMovieDef;
    char pad2[0x80 - 0x50];
    Ptr<StateBagImpl> pStateBag;
    char pad3[0x2f90 - 0x88];
    LoadQueueEntryMT* pLoadQueueMTHead;

    LoaderImpl* GetLoaderImpl() const { return pMainMovieDef->pLoaderImpl; }
    void ProcessLoadQueue();
};

void MovieImpl::ProcessLoadQueue()
{
    UInt32 lastLoadQueueEntryCnt = LastLoadQueueEntryCnt;
    while (pLoadQueueHead != 0 && pLoadQueueHead->EntryTime <= lastLoadQueueEntryCnt)
    {
        LoadQueueEntry* pentry = pLoadQueueHead;
        pLoadQueueHead = pentry->pNext;

        Ptr<LoadStates> pls = *new LoadStates(GetLoaderImpl(), pStateBag);

        pASMovieRoot->ProcessLoadQueueEntry(pentry, pls);

        delete pentry;
    }

    LoadQueueEntryMT* pentry = pLoadQueueMTHead;
    while (pentry)
    {
        if (!pentry->IsPreloadingFinished())
            return;
        pentry = pentry->pNext;
    }
    pentry = pLoadQueueMTHead;
    while (pentry)
    {
        if (pentry->LoadFinished())
        {
            LoadQueueEntryMT* next = pentry->pNext;
            if (next)
                next->pPrev = pentry->pPrev;
            if (pentry->pPrev)
                pentry->pPrev->pNext = next;
            if (pLoadQueueMTHead == pentry)
                pLoadQueueMTHead = next;
            delete pentry;
            pentry = next;
        }
        else
        {
            pentry = pentry->pNext;
        }
    }
}

}}
}   // namespace f4m_1421060e0

// @f4 0x142106250
namespace f4m_142106250 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::ProcessMouse
// src: PC_PDB_2019 0x142106250

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0;

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned char  UInt8;
typedef signed char    SInt8;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    int  GetRefCount() const { return RefCount;  }
    void AddRef() const { RefCount++; }
    void Release() const;
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& r) : pObject(&r) {}
    Ptr(const Ptr<C>& p) : pObject(p.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    void Clear() { if (pObject) pObject->Release(); pObject = 0; }
};

class WeakPtrProxy
{
public:
    void AddRef() { RefCount++; }
    void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
    bool IsAlive() const { return (pObject != 0); }
    RefCountNTSImpl* GetObject() const { return pObject; }
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
    int              RefCount;
    RefCountNTSImpl* pObject;
};

template<class C>
class WeakPtr
{
public:
    inline operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    inline C* GetObjectThroughProxy() const
    {
        C* pobject = 0;

        if (pProxy)
        {
            if (pProxy->IsAlive())
            {
                pobject = (C*)pProxy->GetObject();
                if (pobject->GetRefCount() == 0)
                    pobject = 0;
            }
            else
            {
                pProxy.Clear();
            }
        }
        return pobject;
    }
    mutable Ptr<WeakPtrProxy> pProxy;
};

namespace Render {

template<class T>
class Point {
public:
    T x, y;
    Point() { }
    Point(T x1, T y1) : x(x1), y(y1) { }
};
typedef Point<float> PointF;

}

namespace GFx {

class InteractiveObject;
class Movie;
class MovieImpl;
class MouseState;
struct ProcessFocusKeyInfo;

template <unsigned mask>
inline bool G_IsFlagSet(unsigned value)
{
    return (value & mask) != 0;
}

template <unsigned shift>
inline int G_Get3WayFlag(unsigned value)
{
    unsigned v = ((value >> shift) & 3);
    return (v == 3) ? -1 : int(v);
}

template <unsigned shift>
inline bool G_Is3WayFlagTrue(unsigned value)
{
    return G_Get3WayFlag<shift>(value) == 1;
}

enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};

class KeyModifiers
{
public:
    UInt8 States;
    KeyModifiers() : States(0) { }
};

class EventId
{
public:
    enum IdCode
    {
        Event_Invalid,
        Event_MouseMove         = 0x000008,
        Event_MouseDown         = 0x000010,
        Event_MouseUp           = 0x000020
    };

    UInt32              Id;
    UInt32              WcharCode;
    UInt32              KeyCode;
    union
    {
        UByte           AsciiCode;
        UInt8           ButtonId;
        unsigned        TouchID;
    };
    UInt8               RollOverCnt;
    union
    {
        SInt8           ControllerIndex;
        SInt8           MouseIndex;
        SInt8           KeyboardIndex;
    };
    KeyModifiers        KeysState;
    SInt8               MouseWheelDelta;

    EventId(UInt32 id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0),
        RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }
};

class ButtonEventId : public EventId
{
public:
    ButtonEventId(UInt32 id, int mouseIndex = -1, unsigned rollOverCnt = 0, UInt8 buttonId = 0) :
      EventId(id)
      {
          ButtonId    = buttonId;
          MouseIndex  = (SInt8)mouseIndex;
          RollOverCnt = (UInt8)rollOverCnt;
      }
};

class InputEventsQueueEntry
{
public:
    typedef UInt16 ButtonsStateType;
    enum MouseButtonMask { MouseButton_Left = 1 };
    enum MouseButtonFlags
    {
        MouseButton_Released = 0x80,
        MouseButton_Move     = 0x40,
        MouseButton_Wheel    = 0x20
    };
    struct MouseEntry
    {
        float               PosX, PosY;
        ButtonsStateType    ButtonsState;
        SInt8               WheelScrollDelta;
        UInt8               Flags;
        UInt8               MouseIndex;

        Render::PointF GetPosition() const   { return Render::PointF(PosX, PosY); }
        bool IsButtonsStateChanged() const  { return ButtonsState != 0; }
        bool IsAnyButtonPressed() const
        {
            return !(Flags & (MouseButton_Move | MouseButton_Released)) &&
                ButtonsState != 0;
        }
        bool IsLeftButton() const     { return (ButtonsState & MouseButton_Left) != 0; }
        bool IsMouseWheel() const     { return (Flags & MouseButton_Wheel) != 0; }
    };
    int        t;
    int        pad;
    MouseEntry Mouse;
    const MouseEntry& GetMouseEntry() const { return Mouse; }
};

class MouseState
{
public:
    void UpdateState(const InputEventsQueueEntry&);
    void SetTopmostEntity(InteractiveObject* pch);
    bool IsMouseMoved() const  { return MouseMoved; }
    unsigned GetButtonsState() const { return CurButtonsState; }

    char        pad0[0x30];
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    Render::PointF LastPosition;
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
    bool        TopmostEntityIsNull           :1;
    bool        PrevTopmostEntityWasNull      :1;
    bool        MouseInsideEntityLast         :1;
    bool        MouseMoved                    :1;
    bool        Activated                     :1;
};

class InteractiveObject : public RefCountNTSImpl
{
public:
    virtual void i01(); virtual void i02(); virtual void i03(); virtual void i04(); virtual void i05(); virtual void i06(); virtual void i07(); virtual void i08(); virtual void i09(); virtual void i10(); virtual void i11(); virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15(); virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19(); virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23(); virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27(); virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31(); virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35(); virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39(); virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43(); virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47(); virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51(); virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55(); virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59(); virtual void i60(); virtual void i61(); virtual void i62(); virtual void i63(); virtual void i64(); virtual void i65(); virtual void i66(); virtual void i67(); virtual void i68(); virtual void i69(); virtual void i70(); virtual void i71(); virtual void i72(); virtual void i73(); virtual void i74(); virtual void i75(); virtual void i76(); virtual void i77(); virtual void i78(); virtual void i79(); virtual void i80(); virtual void i81(); virtual void i82(); virtual void i83(); virtual void i84(); virtual void i85(); virtual void i86(); virtual void i87(); virtual void i88(); virtual void i89(); virtual void i90(); virtual void i91(); virtual void i92(); virtual void i93(); virtual void i94(); virtual void i95(); virtual void i96(); virtual void i97();
    virtual void OnMouseWheelEvent(int delta);
    virtual void PropagateMouseEvent(const EventId& id);
    void DoMouseDrag(unsigned mouseIndex);
};

class IMEManagerBase : public RefCountVImpl
{
public:
    virtual void m01(); virtual void m02(); virtual void m03(); virtual void m04(); virtual void m05(); virtual void m06(); virtual void m07(); virtual void m08(); virtual void m09(); virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13(); virtual void m14(); virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19(); virtual void m20(); virtual void m21(); virtual void m22(); virtual void m23(); virtual void m24(); virtual void m25(); virtual void m26(); virtual void m27(); virtual void m28(); virtual void m29();
    virtual bool IsMovieActive(Movie* pmovie) const;
    void OnMouseDown(Movie* pmovie, int buttonsState, InteractiveObject* ptopmost);
    void FUN_1422e37f0(Movie* pmovie, int buttonsState, InteractiveObject* ptopmost);
};

class State : public RefCountVImpl
{
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, State* pstate);
    virtual State* GetStateAddRef(int state) const;
    Ptr<IMEManagerBase> GetIMEManager() const
    {
        return *(IMEManagerBase*) GetStateAddRef(0x1b);
    }
};

class Movie
{
public:
    virtual ~Movie();
    char pad[8];
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void a01(); virtual void a02(); virtual void a03(); virtual void a04(); virtual void a05(); virtual void a06(); virtual void a07(); virtual void a08(); virtual void a09(); virtual void a10(); virtual void a11(); virtual void a12();
    virtual void GenerateMouseEvents(unsigned mouseIndex);
    virtual void b14(); virtual void b15(); virtual void b16(); virtual void b17();
    virtual void NotifyMouseEvent(const InputEventsQueueEntry* qe, const MouseState& ms, int mi);
};

struct DragState
{
    InteractiveObject* pCharacter;
    InteractiveObject* pTopmostEntity;
    char               pad[0x30 - 0x10];
};

struct FocusGroupDescr
{
    mutable WeakPtr<InteractiveObject> LastFocused;
    char                               pad[0x60 - 8];
};

struct LevelInfo
{
    unsigned long long Id;
    InteractiveObject* pSprite;
};

class MovieImpl : public Movie, public StateBag
{
public:
    enum
    {
        Flag_DisableFocusAutoRelByClick = 0x010000,
        Shift_DisableFocusAutoRelease   = 22
    };

    void ProcessMouse(const InputEventsQueueEntry* qe, unsigned long* miceProceededMask, bool avm2);
    InteractiveObject* GetTopMostEntity(const Render::PointF& mousePos, unsigned mouseIndex, bool testAll, const InteractiveObject* ignoreMC = 0);
    void HideFocusRect(unsigned controllerIdx);
    bool QueueSetFocusTo(InteractiveObject* pNewFocus, InteractiveObject* pNewFocusCh, unsigned controllerIdx, FocusMovedType fmt, ProcessFocusKeyInfo* focusKeyInfo = 0);

    bool IsDisableFocusAutoRelease() const { return G_Is3WayFlagTrue<Shift_DisableFocusAutoRelease>(Flags); }
    bool IsDisableFocusAutoReleaseByMouseClick() const { return G_IsFlagSet<Flag_DisableFocusAutoRelByClick>(Flags); }
    InteractiveObject* GetDraggingCharacter(unsigned mouseIndex) { return CurrentDragStates[mouseIndex].pCharacter; }
    FocusGroupDescr& GetFocusGroup(unsigned controllerIdx) { return FocusGroups[FocusGroupIndexes[controllerIdx]]; }

    ASMovieRootBase* pASMovieRoot;
private:
    void CheckMouseCursorType(unsigned mouseIndex, InteractiveObject* ptopMouseCharacter);
public:
    char             pad0[0x58 - 0x20];
    LevelInfo*       MovieLevelsData;
    unsigned long long MovieLevelsSize;
    char             pad1[0x21d0 - 0x68];
    MouseState       mMouseState[1];
    char             pad2[0x28c8 - 0x2220];
    DragState        CurrentDragStates[1];
    char             pad3[0x2978 - 0x28f8];
    FocusGroupDescr  FocusGroups[1];
    char             pad4[0x2f54 - 0x29d8];
    UByte            FocusGroupIndexes[1];
    char             pad5[0x2f80 - 0x2f55];
    unsigned         Flags;
};

void MovieImpl::ProcessMouse(const InputEventsQueueEntry* qe, unsigned long* miceProceededMask, bool avm2)
{
    *miceProceededMask |= (1 << qe->GetMouseEntry().MouseIndex);

    unsigned mi = qe->GetMouseEntry().MouseIndex;
    mMouseState[mi].UpdateState(*qe);

    Ptr<InteractiveObject> ptopMouseCharacter =
        GetTopMostEntity(qe->GetMouseEntry().GetPosition(), mi, avm2);
    mMouseState[mi].SetTopmostEntity(ptopMouseCharacter);

    if (GetDraggingCharacter(mi))
    {
        GetDraggingCharacter(mi)->DoMouseDrag(mi);
    }

    unsigned buttonsState = mMouseState[mi].GetButtonsState();
    if (qe->GetMouseEntry().IsButtonsStateChanged())
    {
        Ptr<IMEManagerBase> pIMEManager = GetIMEManager();
        if (pIMEManager && pIMEManager->IsMovieActive(this))
        {
            if (qe->GetMouseEntry().IsAnyButtonPressed())
                pIMEManager->OnMouseDown(this, buttonsState, ptopMouseCharacter);
            else
                pIMEManager->FUN_1422e37f0(this, buttonsState, ptopMouseCharacter);
        }
    }

    EventId::IdCode buttonEvent = EventId::Event_Invalid;
    if (qe->GetMouseEntry().IsButtonsStateChanged() && qe->GetMouseEntry().IsLeftButton())
    {
        buttonEvent = (qe->GetMouseEntry().IsAnyButtonPressed()) ?
            EventId::Event_MouseDown : EventId::Event_MouseUp;
    }

    for (unsigned movieIndex = (unsigned)MovieLevelsSize; movieIndex > 0; movieIndex--)
    {
        InteractiveObject* pmovie = MovieLevelsData[movieIndex-1].pSprite;
        ButtonEventId evt(buttonEvent, mi);
        evt.MouseWheelDelta = qe->GetMouseEntry().WheelScrollDelta;

        if (buttonEvent != EventId::Event_Invalid)
            pmovie->PropagateMouseEvent(ButtonEventId(buttonEvent, mi));
        if (mMouseState[mi].IsMouseMoved())
        {
            pmovie->PropagateMouseEvent(ButtonEventId(EventId::Event_MouseMove, mi));
        }
    }
    if ((!IsDisableFocusAutoReleaseByMouseClick() && qe->GetMouseEntry().IsButtonsStateChanged()) ||
        (!IsDisableFocusAutoRelease() && mMouseState[mi].IsMouseMoved()))
    {
        HideFocusRect(mi);
    }

    if (qe->GetMouseEntry().IsMouseWheel())
    {
        if (ptopMouseCharacter)
            ptopMouseCharacter->OnMouseWheelEvent(qe->GetMouseEntry().WheelScrollDelta);
    }

    pASMovieRoot->NotifyMouseEvent(qe, mMouseState[mi], mi);

    CheckMouseCursorType(mi, ptopMouseCharacter);

    if (qe->GetMouseEntry().IsAnyButtonPressed() && qe->GetMouseEntry().IsLeftButton())
    {
        Ptr<InteractiveObject> curFocused = GetFocusGroup(mi).LastFocused;
        if (ptopMouseCharacter != curFocused)
        {
            QueueSetFocusTo(ptopMouseCharacter, ptopMouseCharacter, mi, GFx_FocusMovedByMouse);
        }
    }

    pASMovieRoot->GenerateMouseEvents(mi);
}

}}
}   // namespace f4m_142106250

// @f4 0x142106bd0
namespace f4m_142106bd0 {
// src: PC_PDB_2019 0x142106bd0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    // src: PDB 1.10.155 (members, GetRefCount)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int GetRefCount() const { return RefCount; }

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (members, IsAlive, Release)
    class WeakPtrProxy
    {
    public:
        bool IsAlive() const { return pObject != 0; }
        void Release()
        {
            if (--RefCount == 0)
            {
                DAT_146577eb0->Free(this);
            }
        }

        int RefCount;
        RefCountWeakSupportImpl* pObject;
    };

    template <class T> class Ptr;
    template <class T> class WeakPtr;

    template <>
    class Ptr<WeakPtrProxy>
    {
    public:
        operator WeakPtrProxy*() const { return pObject; }
        WeakPtrProxy* operator->() const { return pObject; }
        void Clear()
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = 0;
        }

        WeakPtrProxy* pObject;
    };

    namespace GFx
    {
        class Movie;
        class MovieImpl;
        class InteractiveObject;
        struct ProcessFocusKeyInfo;

        // src: PDB 1.10.155 (enum)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 0
        };

        // src: PDB 1.10.155 (members, State_IMEManager)
        class State : public RefCountImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 0x1b
            };

            StateType SType;
        };

        class ASIMEManager;
        class IMEManagerBase;
    }

    template <>
    class Ptr<GFx::ASIMEManager>
    {
    public:
        operator GFx::ASIMEManager*() const { return pObject; }
        GFx::ASIMEManager* operator->() const { return pObject; }

        GFx::ASIMEManager* pObject;
    };

    template <>
    class Ptr<GFx::IMEManagerBase>
    {
    public:
        Ptr(GFx::IMEManagerBase& obj) : pObject(&obj) {}
        ~Ptr();

        operator GFx::IMEManagerBase*() const { return pObject; }
        GFx::IMEManagerBase* operator->() const { return pObject; }

        GFx::IMEManagerBase* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots)
        class ASIMEManager : public RefCountImpl
        {
        public:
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
            virtual InteractiveObject* HandleFocus(Movie* movie, InteractiveObject* oldFocus,
                                                   InteractiveObject* newFocus, InteractiveObject* topMost);
        };

        // src: PDB 1.10.155 (base, member, HandleFocus)
        class IMEManagerBase : public State
        {
        public:
            InteractiveObject* HandleFocus(Movie* movie, InteractiveObject* oldFocus, InteractiveObject* newFocus,
                                           InteractiveObject* topMost)
            {
                if (pASIMEManager)
                {
                    return pASIMEManager->HandleFocus(movie, oldFocus, newFocus, topMost);
                }
                return newFocus;
            }

            Ptr<ASIMEManager> pASIMEManager;
        };
    }

    inline Ptr<GFx::IMEManagerBase>::~Ptr()
    {
        if (pObject)
        {
            pObject->FUN_14210ec90();
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (base, members, GetParent, slots)
        class InteractiveObject : public RefCountWeakSupportImpl
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknownVirtual018();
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
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual bool IsFocusEnabled(FocusMovedType fmt) const;
            virtual void unknown2d0();
            virtual void OnGettingKeyboardFocus(unsigned int controllerIdx, FocusMovedType fmt);
            virtual bool OnLosingKeyboardFocus(InteractiveObject* newFocus, unsigned int controllerIdx,
                                               FocusMovedType fmt);

            InteractiveObject* GetParent() const { return pParent; }

            uint8_t unknown018[0x20];
            InteractiveObject* pParent;
        };
    }

    template <>
    class Ptr<GFx::InteractiveObject>
    {
    public:
        Ptr(GFx::InteractiveObject* p)
        {
            if (p)
            {
                p->AddRef();
            }
            pObject = p;
        }
        Ptr(const Ptr& other) : pObject(other.pObject)
        {
            if (pObject)
            {
                pObject->AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        operator GFx::InteractiveObject*() const { return pObject; }
        GFx::InteractiveObject* operator->() const { return pObject; }

        GFx::InteractiveObject* pObject;
    };

    // src: PDB 1.10.155 (member, conversion to Ptr, GetObjectThroughProxy)
    template <>
    class WeakPtr<GFx::InteractiveObject>
    {
    public:
        operator Ptr<GFx::InteractiveObject>() const { return Ptr<GFx::InteractiveObject>(GetObjectThroughProxy()); }

    private:
        GFx::InteractiveObject* GetObjectThroughProxy() const
        {
            GFx::InteractiveObject* object = 0;
            if (pProxy)
            {
                if (pProxy->IsAlive())
                {
                    object = static_cast<GFx::InteractiveObject*>(pProxy->pObject);
                    if (object->GetRefCount() == 0)
                    {
                        object = 0;
                    }
                }
                else
                {
                    pProxy.Clear();
                }
            }
            return object;
        }

    public:
        mutable Ptr<WeakPtrProxy> pProxy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct FocusGroupDescr
        {
            uint8_t unknown000[0x28];
            WeakPtr<InteractiveObject> LastFocused;
            uint8_t unknown030[0x30];
        };

        // src: PDB 1.10.155 (slots)
        class ASMovieRootBase : public RefCountImpl
        {
        public:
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
            virtual void NotifyQueueSetFocus(InteractiveObject* ch, unsigned int controllerIdx, FocusMovedType fmt) = 0;
            virtual void unknown0a8() = 0;
            virtual bool NotifyOnFocusChange(InteractiveObject* oldFocus, InteractiveObject* newFocus,
                                             unsigned int controllerIdx, FocusMovedType fmt,
                                             ProcessFocusKeyInfo* pfocusKeyInfo) = 0;
        };
    }

    template <>
    class Ptr<GFx::ASMovieRootBase>
    {
    public:
        GFx::ASMovieRootBase* operator->() const { return pObject; }

        GFx::ASMovieRootBase* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, GetIMEManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<IMEManagerBase> GetIMEManager() const
            {
                return *static_cast<IMEManagerBase*>(GetStateAddRef(State::State_IMEManager));
            }
        };

        // src: PDB 1.10.155 (bases, member)
        class Movie : public RefCountImpl, public StateBag
        {
        public:
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (base, members, GetFocusGroup)
        class MovieImpl : public Movie
        {
        public:
            bool QueueSetFocusTo(InteractiveObject* ch, InteractiveObject* ptopMostCh, unsigned int controllerIdx,
                                 FocusMovedType fmt, ProcessFocusKeyInfo* pfocusKeyInfo);

            FocusGroupDescr& GetFocusGroup(unsigned int controllerIdx)
            {
                return FocusGroups[FocusGroupIndexes[controllerIdx]];
            }

            uint8_t unknown020[0x2930];
            FocusGroupDescr FocusGroups[16];
            unsigned int FocusGroupsCnt;
            unsigned char FocusGroupIndexes[16];
            bool FocusRectChanged;
        };

        bool MovieImpl::QueueSetFocusTo(InteractiveObject* ch, InteractiveObject* ptopMostCh, unsigned int controllerIdx,
                                        FocusMovedType fmt, ProcessFocusKeyInfo* pfocusKeyInfo)
        {
            FocusGroupDescr& group = GetFocusGroup(controllerIdx);
            Ptr<InteractiveObject> current = group.LastFocused;
            if (current == ch)
            {
                return false;
            }

            FocusRectChanged = true;

            Ptr<IMEManagerBase> imeManager = GetIMEManager();
            if (imeManager)
            {
                ch = imeManager->HandleFocus(this, current, ch, ptopMostCh);
                if (current == ch)
                {
                    return false;
                }
            }

            if (!pASMovieRoot->NotifyOnFocusChange(current, ch, controllerIdx, fmt, pfocusKeyInfo))
            {
                return false;
            }

            if (ch && !ch->IsFocusEnabled(fmt))
            {
                ch = 0;
            }

            if (current && current->GetParent())
            {
                if (!current->OnLosingKeyboardFocus(ch, controllerIdx, fmt))
                {
                    return false;
                }
            }

            if (ch)
            {
                ch->OnGettingKeyboardFocus(controllerIdx, fmt);
            }

            pASMovieRoot->NotifyQueueSetFocus(ch, controllerIdx, fmt);
            return true;
        }
    }
}
}   // namespace f4m_142106bd0

// @f4 0x142106e10
namespace f4m_142106e10 {
// src: PC_PDB_2019 0x142106e10 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, virtual slots, enum values, helper names)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class and its first slots)
    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath() = 0;
        virtual bool IsValid() = 0;
        virtual bool IsWritable() = 0;
        virtual int Tell() = 0;
        virtual __int64 LTell() = 0;
        virtual int GetLength() = 0;
        virtual __int64 LGetLength() = 0;
        virtual int GetErrorCode() = 0;
        virtual int Write(const unsigned char* source, int count) = 0;
        virtual int Read(unsigned char* target, int count) = 0;
    };

    // src: PDB 1.10.155 (members, HeapType, constructor, destructor, operator=, AppendString, GetData, ToCStr, GetSize)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    DAT_146577eb0->Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }
        void operator=(const String& src);

        void AppendString(const wchar_t* text, __int64 length);
        void AppendString(const char* text, __int64 length);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }
        const char* ToCStr() const { return GetData()->Data; }
        // the top bit of Size is a flag, not part of the length
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffff; }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        namespace ASUtils
        {
            void Unescape(const char* text, unsigned __int64 length, String* result);
        }

        // two-byte text units in this machine's byte order (a little-endian machine)
        inline unsigned short LittleEndianUnit(unsigned short unit)
        {
            return unit;
        }

        inline unsigned short BigEndianUnit(unsigned short unit)
        {
            return static_cast<unsigned short>((unit << 8) | (unit >> 8));
        }

        // src: PDB 1.10.155 (ReadTextData)
        class MovieImpl
        {
        public:
            static bool ReadTextData(String* pdata, File* pfile, int* pfileLen, bool urlEncoded);
        };

        bool MovieImpl::ReadTextData(String* pdata, File* pfile, int* pfileLen, bool urlEncoded)
        {
            if ((*pfileLen = pfile->GetLength()) == 0)
            {
                return false;
            }

            String str;
            unsigned char* bytes = static_cast<unsigned char*>(DAT_146577eb0->Alloc(*pfileLen));
            pfile->Read(bytes, *pfileLen);

            // a byte-order mark picks the encoding; wide text is turned into this machine's order in place
            int length = *pfileLen;
            unsigned short* wide = reinterpret_cast<unsigned short*>(bytes);
            if (wide[0] == 0xfeff)
            {
                wide++;
                length = (*pfileLen / 2) - 1;
                // little-endian text is already in this machine's order: each unit is kept as it is
                for (int i = 0; i < length; i++)
                {
                    wide[i] = LittleEndianUnit(wide[i]);
                }
                str.AppendString(reinterpret_cast<const wchar_t*>(wide), length);
            }
            else if (wide[0] == 0xfffe)
            {
                wide++;
                length = (*pfileLen / 2) - 1;
                // big-endian text: the two bytes of each unit change places
                for (int i = 0; i < length; i++)
                {
                    wide[i] = BigEndianUnit(wide[i]);
                }
                str.AppendString(reinterpret_cast<const wchar_t*>(wide), length);
            }
            else if (*pfileLen > 2 && bytes[0] == 0xef && bytes[1] == 0xbb && bytes[2] == 0xbf)
            {
                length -= 3;
                str.AppendString(reinterpret_cast<const char*>(bytes + 3), length);
            }
            else
            {
                str.AppendString(reinterpret_cast<const char*>(bytes), length);
            }

            if (urlEncoded)
            {
                ASUtils::Unescape(str.ToCStr(), str.GetSize(), pdata);
            }
            else
            {
                *pdata = str;
            }

            DAT_146577eb0->Free(bytes);
            return true;
        }
    }
}
}   // namespace f4m_142106e10

// @f4 0x142106fe0
namespace f4m_142106fe0 {
// RefCountImpl::Release.  src: traced callee 0x14210ec90
extern "C" void FUN_14210ec90(void* apObject);

namespace Scaleform {

// The accelerometer state interface.  src: reasoned from the v-table slots
// (slot 0 = deleting dtor, +0x08 Register, +0x10 Unregister, +0x18 ?, +0x20
// IsAccelerometerSupported)
class State {
public:
    virtual ~State();                                 // slot 0

    virtual bool RegisterAccelerometer(int aiId);     // v-table +0x08
    virtual bool UnregisterAccelerometer(int aiId);   // v-table +0x10
    virtual void Unk18();                             // v-table +0x18
    virtual bool IsAccelerometerSupported();          // v-table +0x20
};

// The intrusive smart pointer.  src: Scaleform::Ptr
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr(T* apObject = 0) : pObject(apObject) {}
    ~Ptr()
    {
        if (pObject)
            FUN_14210ec90(pObject);
    }

    T* operator->() const { return pObject; }
};

// src: reasoned from the v-table slot used here
class StateBag {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual State* GetState(int aeState);   // v-table +0x18
};

// src: PC_PDB_2019 (Scaleform::GFX::Movie)
class Movie {
public:
    virtual void Unk00();
    uint8_t m_pad008[8];   // to +0x10
};

// src: PC_PDB_2019 0x142106fe0 (Scaleform::GFX::MovieImpl)
class MovieImpl : public Movie, public StateBag {
public:
    bool RegisterAccelerometer(int accelerometerId);
};

}

// Registers an accelerometer with the movie's accelerometer state.
//
// The Ptr destructor makes this an /EHsc-less build (the target has no C++
// exception frame), so the checker takes its no-/EHsc pass.  The positive
// guard (`if (pState) return ...; return false;`) is what puts the false-return
// block after the epilogue — `if (!pState) return false;` inlines it and shifts
// every later target.
bool Scaleform::MovieImpl::RegisterAccelerometer(int accelerometerId)
{
    Ptr<State> pState = GetState(10);
    if (pState.pObject)
        return pState->RegisterAccelerometer(accelerometerId);

    return false;
}
}   // namespace f4m_142106fe0
