// src/f4staging/f4blk_141250000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14125b230
namespace f4m_14125b230 {
namespace BSStringPool
{
    class Entry;
}

// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    bool operator==(const BSFixedString& a_other) const
    {
        return pData == a_other.pData;
    }

    BSStringPool::Entry* pData;     // 0x00
};

// The thread's memory context.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Sets the thread's memory context for a scope and restores the old one at the end of it.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int a_context)
        : m_oldContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = a_context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = m_oldContext;
    }

private:
    unsigned int m_oldContext;
};

class TESObjectREFR;

// An untyped reference handle: an index and an age packed into 32 bits.
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;            // 0x00
};

// A typed reference handle. It is passed and returned through memory, so it has a copy constructor.
template <class T, class HandleType>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& a_other)
        : handle(a_other.handle)
    {
    }

    HandleType handle;              // 0x00
};

// The engine's dynamic array, on the shared base types.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int a_index)
    {
        return static_cast<T*>(this->data)[a_index];
    }
};

// The user events of the game, as interned strings.
namespace UserEvents
{
    const BSFixedString& QPickPrevious();
}

// The developer console.
class Console
{
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

    void SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> a_pick);

    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    void* unk020;                   // 0x020
    void* unk028;                   // 0x028
    void* unk030;                   // 0x030
    void* unk038;                   // 0x038
    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    void* unk060;                   // 0x060
    void* unk068;                   // 0x068
    void* unk070;                   // 0x070
    void* unk078;                   // 0x078
    void* unk080;                   // 0x080
    void* unk088;                   // 0x088
    void* unk090;                   // 0x090
    void* unk098;                   // 0x098
    void* unk0A0;                   // 0x0A0
    void* unk0A8;                   // 0x0A8
    void* unk0B0;                   // 0x0B0
    void* unk0B8;                   // 0x0B8
    void* unk0C0;                   // 0x0C0
    void* unk0C8;                   // 0x0C8
    void* unk0D0;                   // 0x0D0
    void* unk0D8;                   // 0x0D8
    void* pRumbleLock;              // 0x0E0  Rumble::AutoRumblePause*
    bool bMinimized;                // 0x0E8
};

extern unsigned int DAT_145adb4f8;      // guard of PickNextStr
extern BSFixedString DAT_145adb4f0;     // PickNextStr
extern void FUN_142bf0bf0();            // destructor of PickNextStr

// The references the console steps through with PickNext and PickPrevious, the one picked now, and the player's
// handle, which stands in when none is.
extern BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> DAT_145adb488;
extern int DAT_145adb428;               // -1 when none is picked
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> DAT_1438cce04;

// src: PC_PDB_2019 0x14125b230
bool Console::OnButtonEventRelease(const BSFixedString& arEventName)
{
    ScopedMemoryContext memoryContext(0x42);

    if (bMinimized)
    {
        return false;
    }

    // Q14: initialisation of the local static PickNextStr, written out.
    unsigned int flags = DAT_145adb4f8;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_145adb4f8 = flags;
        new (&DAT_145adb4f0) BSFixedString("PickNext");
        atexit(FUN_142bf0bf0);
    }

    if (arEventName == DAT_145adb4f0)
    {
        // Q14: the size is unsigned; the cast keeps the comparison unsigned.
        if (static_cast<unsigned int>(DAT_145adb428 + 1) < DAT_145adb488.size)
        {
            ++DAT_145adb428;
        }
        else
        {
            DAT_145adb428 = -1;
        }
    }
    else if (arEventName == UserEvents::QPickPrevious())
    {
        // Q14: compared with -1 itself, as the game does, not as a sign test.
        if (DAT_145adb428 <= -1)
        {
            DAT_145adb428 = DAT_145adb488.size - 1;
        }
        else
        {
            --DAT_145adb428;
        }
    }
    else
    {
        return false;
    }

    // Q14: the size is unsigned; the cast keeps the comparison unsigned.
    if (DAT_145adb428 >= 0 && static_cast<unsigned int>(DAT_145adb428) < DAT_145adb488.size)
    {
        SetCurrentPickREFR(DAT_145adb488[DAT_145adb428]);
    }
    else
    {
        SetCurrentPickREFR(DAT_1438cce04);
    }
    return true;
}
}   // namespace f4m_14125b230

// @f4 0x14125b3b0
namespace f4m_14125b3b0 {
// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

class BSFixedString;

namespace Scaleform
{
    namespace GFx
    {
        class Movie;

        // src: Scaleform GFx 4 SDK (GFx::Value, 0x18 bytes)
        class Value
        {
        public:
            enum ValueType
            {
                VT_String = 6,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsString() const { return GetType() == VT_String; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

            void* pObjectInterface;   // 0x00
            ValueType Type;           // 0x08
            union ValueUnion
            {
                const char* pString;
                const char** pStringManaged;
                void* pData;
            } mValue;                 // 0x10
        };

        // src: Scaleform GFx 4 SDK (GFx::FunctionHandler)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;          // 0x00
                Movie* pMovie;           // 0x08
                Value* pThis;            // 0x10
                Value* pArgsWithThis;    // 0x18
                Value* pArgs;            // 0x20
                unsigned int ArgCount;   // 0x28
                void* pUserData;         // 0x30
            };

            virtual ~FunctionHandler();
            virtual void Call(const Params& params) = 0;
        };
    }
}

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

// src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings
{
    const BSFixedString& QConsole();
}

extern UIMessageQueue* DAT_1458d0ac8;   // the UI message queue singleton

// src: PC_PDB_2019 (Console: the console menu, its ActionScript callbacks)
class Console : public Scaleform::GFx::FunctionHandler
{
public:
    enum CallbackType
    {
        CALLBACK_EXECUTE_COMMAND = 0,
        CALLBACK_HIDE = 1
    };

    virtual void Call(const Params& params);

    static void ExecuteCommand(const char* apCommand);
};

// The console menu's ActionScript callbacks: runs an entered command, or closes the menu.
// src: PC_PDB_2019 0x14125b3b0
void Console::Call(const Params& params)
{
    switch (static_cast<CallbackType>(reinterpret_cast<uint64_t>(params.pUserData)))
    {
    case CALLBACK_EXECUTE_COMMAND:
        if (params.ArgCount == 1 && params.pArgs[0].IsString() && strlen(params.pArgs[0].GetString()) > 0)
            ExecuteCommand(params.pArgs[0].GetString());
        break;
    case CALLBACK_HIDE:
    {
        ScopedMemoryContext kContext(0x42);
        UIMessageQueue* pQueue = DAT_1458d0ac8;
        pQueue->AddMessage(InterfaceStrings::QConsole(), UI_MESSAGE_HIDE);
        break;
    }
    }
}
}   // namespace f4m_14125b3b0

// @f4 0x14125bd40
namespace f4m_14125bd40 {
class BSFixedString;

enum UI_MESSAGE_TYPE {
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings {
const BSFixedString& QConsole();
}

// The UI and UIMessageQueue singleton instances.
extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class Console {
public:
    static void ToggleOpenConsole();
};

// src: PC_PDB_2019 0x14125bd40
void Console::ToggleOpenConsole() {
    ScopedMemoryContext context(0x42);
    UI* pUI = DAT_1458d0898;
    bool bOpen = pUI->GetMenuOpen(InterfaceStrings::QConsole());
    UI_MESSAGE_TYPE eType = bOpen ? UI_MESSAGE_HIDE : UI_MESSAGE_SHOW;
    UIMessageQueue* pQueue = DAT_1458d0ac8;
    pQueue->AddMessage(InterfaceStrings::QConsole(), eType);
}
}   // namespace f4m_14125bd40

// @f4 0x14125bfc0
namespace f4m_14125bfc0 {
class BSFixedString;

extern const char *FUN_141b41fe0(const BSFixedString *);
class BSFixedString {
public:
  BSFixedString(const char *);
  ~BSFixedString();
  const char *data;
  const char *DisplayName() const {
    const char *p = FUN_141b41fe0(this);
    return p && *p ? FUN_141b41fe0(this) : "UNNAMED";
  }
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long refCount;
  BSFixedString name;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
struct ScenePointer {
  NiAVObject *ptr;
  void operator=(NiAVObject *p) {
    NiAVObject *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
class NiPick {
public:
  NiPick(unsigned, unsigned);
  ~NiPick();
  int m_ePickType, m_eSortType, m_eIntersectType, m_eCoordinateType;
  bool m_bFrontOnly;
  bool m_bObserveAppCullFlag;
  ScenePointer m_spRoot;
  struct Record {
    NiAVObject *object;
  };
  struct Results {
    void *allocator;
    Record **data;
    unsigned storageState[2];
    unsigned m_uiValidResults;
  } m_pickResults;
  Record *m_pLastAddedRecord;
  bool m_bReturnTexture, m_bReturnNormal, m_bReturnSmoothNormal, m_bReturnColor;
};
class NiCamera;
class BSSceneGraph {
public:
  char state[0x140];
  NiCamera *camera;
};
class SceneRoot {
public:
  char state[0x20];
  NiAVObject *root;
};
class UI;
class ConsoleLog;
class BSPortalGraph;
class TESObjectREFR;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() : H() {}
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
  operator unsigned() const { return value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESForm {
public:
  virtual ~TESForm();
  char form[0x18];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  RefHandle GetHandle();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
struct Cursor {
  char state[0x24];
  long x, y;
};
struct CameraSettings {
  char viewState[0x168];
  float fov;
};
struct World {
  char worldState[0x128];
  NiAVObject **children;
  unsigned short capacity, limit;
  char graphState[0x238 - 0x134];
  BSPortalGraph *graph;
};
extern World *DAT_146721b70;
extern Cursor *DAT_145a67210;
extern UI *DAT_1458d0898;
extern SceneRoot *DAT_145aa4288;
extern CameraSettings *DAT_1458ceb28;
extern BSSceneGraph *DAT_145aa4358;
extern unsigned DAT_146541f68, DAT_146541f6c, DAT_145adb428;
extern ConsoleLog *DAT_1458e0ae0;
extern ScenePointer DAT_145adb4a0;
extern const BSFixedString &FUN_14204aad0();
extern bool FUN_142042160(UI *, const BSFixedString &);
extern void FUN_1428201f0(BSSceneGraph *, float, bool, NiCamera *, bool);
extern bool FUN_141bacba0(const NiCamera *, long, long, NiPoint3 &, NiPoint3 &,
                          float, float);
extern bool FUN_141bdb900(NiPick *, const NiPoint3 &, const NiPoint3 &, bool);
extern unsigned FUN_141cbcd50(const BSPortalGraph *);
extern NiAVObject *FUN_141cbcd30(const BSPortalGraph *, unsigned);
extern TESObjectREFR *FUN_140408580(NiAVObject *);
extern NiAVObject *FUN_1427d2570(NiAVObject *);

extern void FUN_141262e90(ConsoleLog *, const char *, ...);
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);
extern bool FUN_141b10e10(BSTArrayBase *, void *, void *, unsigned, unsigned,
                          unsigned);
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
struct HandleAllocatorFunctor {
  const void **vtable;
  BSTArrayHeapAllocator *allocator;
  HandleAllocatorFunctor(BSTArrayHeapAllocator *p)
      : vtable(DAT_142c4a948), allocator(p) {}
  ~HandleAllocatorFunctor() throw() { vtable = DAT_142c496c8; }
};

class HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  HandleArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  ~HandleArray() {
    Clear();
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void Append(const RefHandle &handle) {
    unsigned index;
    {
      HandleAllocatorFunctor f(this);
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                               capacity, sizeof(handle));
    }
    if (index != -1)
      new (static_cast<RefHandle *>(data) + index) RefHandle(handle);
  }
  bool Find(const RefHandle &key, int &index) const {
    index = -1;
    bool found = false;
    if (!size)
      index = 0;
    else {
      int lo = 0, hi = size - 1;
      while (lo <= hi && index == -1) {
        unsigned middle = lo + ((hi - lo) >> 1);
        const RefHandle &value = static_cast<RefHandle *>(data)[middle];
        if (key <= value) {
          if (value > key)
            hi = middle - 1;
          else {
            index = middle;
            found = true;
          }
        } else
          lo = middle + 1;
      }
      if (index == -1)
        index = lo;
    }
    return found;
  }
  int FindIndex(const RefHandle &key) const {
    int index;
    return Find(key, index) ? index : -1;
  }
  void InsertSorted(const RefHandle &key) {
    int index;
    Find(key, index);
    if (index != -1) {
      bool ok;
      {
        HandleAllocatorFunctor f(this);
        ok = FUN_141b10e10(this, &f, data, capacity, index, 4);
      }
      if (ok)
        new (static_cast<RefHandle *>(data) + (unsigned)index) RefHandle(key);
    }
  }
};
extern HandleArray DAT_145adb488;
class Console {
public:
  static void CalculateConsolePickRefs();
};
// src: PC_PDB_2019 0x14125bfc0
void Console::CalculateConsolePickRefs() {

  if (!DAT_145aa4288)
    return;
  NiPick activatePick(0, 8);
  activatePick.m_bObserveAppCullFlag = true;
  activatePick.m_spRoot = DAT_145aa4288->root;
  activatePick.m_eSortType = 0;
  UI *ui = DAT_1458d0898;
  bool open = FUN_142042160(ui, FUN_14204aad0());
  FUN_1428201f0(DAT_145aa4358, DAT_1458ceb28->fov, false, 0, false);
  unsigned height = DAT_146541f6c, width = DAT_146541f68;
  NiPoint3 origin, dir;
  long x, y;
  if (open) {
    x = DAT_145a67210->x;
    y = DAT_145a67210->y;
  } else {
    x = width / 2;
    y = height / 2;
  }
  FUN_141bacba0(DAT_145aa4358->camera, x, y, origin, dir, (float)width,
                (float)height);
  DAT_145adb488.Clear();
  DAT_145adb428 = 0;
  DAT_145adb4a0 = 0;
  HandleArray addedPicks;
  FUN_141bdb900(&activatePick, origin, dir, false);
  if (DAT_146721b70->graph) {
    NiAVObject *old = activatePick.m_spRoot.ptr;
    unsigned count = FUN_141cbcd50(DAT_146721b70->graph);
    World *world = DAT_146721b70;
    for (unsigned i = 0; i < count; ++i) {
      activatePick.m_spRoot = FUN_141cbcd30(world->graph, i);
      FUN_141bdb900(&activatePick, origin, dir, true);
    }
    for (unsigned i = 0; i < world->limit; ++i) {
      NiAVObject *object = world->children[i];
      if (object &&
          (object->name.data == BSFixedString("MultiBoundNode Node").data ||
           object->name.data == BSFixedString("Portal-shared Node").data)) {
        activatePick.m_spRoot = object;
        FUN_141bdb900(&activatePick, origin, dir, true);
      }
    }
    activatePick.m_spRoot = old;
  }
  if (activatePick.m_pickResults.m_uiValidResults) {
    for (unsigned i = 0; i < activatePick.m_pickResults.m_uiValidResults; ++i) {
      NiAVObject *object = activatePick.m_pickResults.data[i]->object;
      if (!object)
        continue;
      if (TESObjectREFR *found = FUN_140408580(object)) {
        NiPointer<TESObjectREFR> ref(found);

        RefHandle hrefr = ref->GetHandle();
        if (hrefr && addedPicks.FindIndex(hrefr) == -1) {
          DAT_145adb488.Append(hrefr);
          addedPicks.InsertSorted(hrefr);
        }

      } else if (!i) {
        NiAVObject *fade = FUN_1427d2570(object);
        if (fade) {
          FUN_141262e90(DAT_1458e0ae0,
                        "Picked Non Ref AV Object: '%s' under fade node '%s'",
                        object->name.DisplayName(), fade->name.DisplayName());
        } else {
          const char *name = FUN_141b41fe0(&object->name);
          FUN_141262e90(DAT_1458e0ae0, "Picked Non Ref AV Object: '%s'",
                        name && *name ? "UNNAMED"
                                      : FUN_141b41fe0(&object->name));
        }
        DAT_145adb4a0 = fade ? fade : object;
      }
    }
  }
}
}   // namespace f4m_14125bfc0
