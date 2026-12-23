// src/f4staging/f4blk_142100000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14210e8e0
namespace f4m_14210e8e0 {
// src: PC_PDB_2019 0x14210e8e0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apCriticalSection);

namespace Scaleform {

// A critical section.
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    // Holds the lock for the lifetime of the scope.
    class Locker {
    public:
        Locker(Lock* apLock) : pLock(apLock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
        Lock* pLock;
    };

    uint64_t cs[5];
};

class MemoryHeap {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual bool dumpMemoryLeaks();

    bool DumpMemoryLeaks();

    uint8_t unk008[0x98 - 0x008];
    Lock HeapLock;
};

// Reports the heap's leaks under the heap lock.
bool MemoryHeap::DumpMemoryLeaks()
{
    Lock::Locker kLock(&HeapLock);
    return dumpMemoryLeaks();
}

}
}   // namespace f4m_14210e8e0

// @f4 0x14210e990
namespace f4m_14210e990 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

namespace Scaleform
{

struct Lock
{
    unsigned char cs[40];

    struct Locker
    {
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(pLock->cs); }
        ~Locker() { LeaveCriticalSection(pLock->cs); }
    };
};

class MemoryHeap
{
public:
    struct HeapVisitor
    {
        virtual ~HeapVisitor();
        virtual void Visit(MemoryHeap* heap, MemoryHeap* owner);
    };

    void LockAndVisit(HeapVisitor* visitor);

private:
    unsigned char pad[0x98];
    Lock HeapLock;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14210e990
void Scaleform::MemoryHeap::LockAndVisit(HeapVisitor* visitor)
{
    Scaleform::Lock::Locker locker(&HeapLock);
    visitor->Visit(nullptr, this);
}
}   // namespace f4m_14210e990

// @f4 0x14210ea30
namespace f4m_14210ea30 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class LockSafe
{
public:
    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }
    char cs[0x28];

    struct Locker
    {
        explicit Locker(LockSafe* pLock) throw() : pLock(pLock) { pLock->DoLock(); }
        ~Locker() throw() { pLock->Unlock(); }
        LockSafe* pLock;
    };
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    ListNode<B> Root;
    T* GetFirst() const { return (T*)Root.pNext; }
    T* GetNext(const T* p) const { return (T*)p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapVisitor
    {
        virtual void v00();
        virtual void Visit(MemoryHeap* parent, MemoryHeap* child);
    };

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

    char pad18[0x88 - 0x18];
    List<MemoryHeap> ChildHeaps;    // 0x88
    LockSafe HeapLock;                  // 0x98

    void VisitChildHeaps(HeapVisitor* visitor);
};

// src: PC_PDB_2019 0x14210ea30
void MemoryHeap::VisitChildHeaps(HeapVisitor* visitor)
{
    LockSafe::Locker lock(&HeapLock);
    for (MemoryHeap* child = ChildHeaps.GetFirst(); !ChildHeaps.IsNull(child); child = ChildHeaps.GetNext(child))
        visitor->Visit(this, child);
}

}
}   // namespace f4m_14210ea30

// @f4 0x14210ecf0
namespace f4m_14210ecf0 {
namespace Scaleform {
// The reference count of Scaleform objects.  src: PC_PDB_2019 (class name); layout src: modding community
// (Scaleform SDK: RefCount is volatile)
class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
    volatile int RefCount;
};
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    T* pObject;
};
namespace GFx {
class Movie;
// A function a movie calls in the game.  src: PC_PDB_2019 (class name)
class FunctionHandler : public RefCountImplCore {
public:
    virtual ~FunctionHandler();
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    Value() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};

// How deep a menu is drawn.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_DEPTH_PRIORITY {
    kDepth_StandardMenu = 6,
};
// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
    enum INPUT_CONTEXT_ID {
        kContext_None = 34,
    };
}

// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    IMenu();
    virtual ~IMenu();

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                                // +58
    unsigned int AdvanceWithoutRenderCount;                    // +5C
    bool bPassesTopMenuTest;                              // +60
    bool bMenuCanBeVisible;                               // +61
    bool bHasQuadsForCumstomRenderer;                      // +62
    bool bHasDoneFirstAdvanceMovie;                       // +63
    unsigned char ucDepthPriority;                               // +64
    UserEvents::INPUT_CONTEXT_ID eInputContext;           // +68
};

// Sets a menu up with no movie, no flags, standard depth and no input context.
// src: PC_PDB_2019 0x14210ecf0
IMenu::IMenu()
    : uiMenuFlags(0), AdvanceWithoutRenderCount(0), bPassesTopMenuTest(true), bMenuCanBeVisible(true),
      bHasQuadsForCumstomRenderer(false), bHasDoneFirstAdvanceMovie(false), ucDepthPriority(kDepth_StandardMenu),
      eInputContext(UserEvents::kContext_None)
{
}
}   // namespace f4m_14210ecf0

// @f4 0x14210ef40
namespace f4m_14210ef40 {
namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
private:
    long RefCount;
};
template<class T> class Ptr { T* pObject; };

namespace GFx {
class Movie;
class Value {
public:
    // Type codes and bits used here; names are plain descriptions.
    enum ValueType { kUndefined, kBoolean = 2, kUInt = 4, kDisplayObject = 10,
                     kManagedBit = 0x40, kTypeMask = 0x8f };
    class ObjectInterface {
    public:
        bool HasMember(void*, const char*, bool) const;
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool);
        void ObjectRelease(Value*, void*);
    };
    Value() : pObjectInterface(0), Type(kUndefined) {}
    ~Value() { SetUndefined(); }

    bool IsManagedValue() const { return (Type & kManagedBit) != 0; }
    void SetUndefined()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = kUndefined;
    }
    void SetUInt(unsigned int n) { SetUndefined(); Type = kUInt; mValue.uiValue = n; }
    void SetBoolean(bool b) { SetUndefined(); Type = kBoolean; mValue.bValue = b; }
    bool IsUndefined() const { return (Type & kTypeMask) == kUndefined; }
    bool IsDisplayObject() const { return (Type & kTypeMask) == kDisplayObject; }

    bool HasMember(const char* name) const
    {
        return pObjectInterface->HasMember(mValue.pData, name, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, size_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }

private:
    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion { void* pData; unsigned int uiValue; bool bValue; } mValue;
    unsigned __int64 DataAux;
};
}
}

class SWFToCodeFunctionHandler : public Scaleform::RefCountVImpl {};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
private:
    bool bUnknown08;   // meaning unknown
};
namespace InterfaceStrings { const BSFixedString& QCursorMenu(); }
class UI { public: bool GetMenuOpen(const BSFixedString&); };
enum UI_MESSAGE_TYPE { kUpdate, kShow, kHide = 3 };
class UIMessageQueue { public: void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE); };
class BSInputDeviceManager;
bool FUN_141b2bf40(BSInputDeviceManager*); // BSInputDeviceManager::IsGamepadConnected
extern BSInputDeviceManager* DAT_145a5f668;
extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    void RefreshPlatform();
private:
    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
};

// src: PC_PDB_2019 0x14210ef40
void IMenu::RefreshPlatform()
{
    bool gamepad = FUN_141b2bf40(DAT_145a5f668);
    Scaleform::GFx::Value platformInfo[2];
    if (gamepad)
        platformInfo[0].SetUInt(1);
    else
        platformInfo[0].SetUInt(0);
    platformInfo[1].SetBoolean(false);

    if (!MenuObj.IsUndefined() && MenuObj.HasMember("SetPlatform"))
        MenuObj.Invoke("SetPlatform", 0, platformInfo, 2);

    if ((uiMenuFlags & 0x400) > 0) {
        if (gamepad) {
            uiMenuFlags &= ~4u;
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QCursorMenu(), kHide);
        } else {
            uiMenuFlags |= 4u;
            UI* ui = DAT_1458d0898;
            bool cursorOpen = ui->GetMenuOpen(InterfaceStrings::QCursorMenu());
            UIMessageQueue* queue = DAT_1458d0ac8;
            if (cursorOpen)
                queue->AddMessage(InterfaceStrings::QCursorMenu(), kUpdate);
            else
                queue->AddMessage(InterfaceStrings::QCursorMenu(), kShow);
        }
    }
}
}   // namespace f4m_14210ef40
