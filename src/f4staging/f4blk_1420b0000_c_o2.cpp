// src/f4staging/f4blk_1420b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420bc340
namespace f4m_1420bc340 {
// Empty stub: returns immediately without touching any state.
void FUN_1420bc340() {
}
}   // namespace f4m_1420bc340

// @f4 0x1420bc350
namespace f4m_1420bc350 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420bc350()
{
    return true;
}
}   // namespace f4m_1420bc350

// @f4 0x1420bc360
namespace f4m_1420bc360 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420bc360()
{
    return true;
}
}   // namespace f4m_1420bc360

// @f4 0x1420bc370
namespace f4m_1420bc370 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420bc370()
{
    return true;
}
}   // namespace f4m_1420bc370

// @f4 0x1420bc380
namespace f4m_1420bc380 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420bc380()
{
    return true;
}
}   // namespace f4m_1420bc380

// @f4 0x1420bc3a0
namespace f4m_1420bc3a0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420bc3a0()
{
    return true;
}
}   // namespace f4m_1420bc3a0

// @f4 0x1420bc3b0
namespace f4m_1420bc3b0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420bc3b0()
{
    return true;
}
}   // namespace f4m_1420bc3b0

// @f4 0x1420bc3c0
namespace f4m_1420bc3c0 {
struct Event {
    uint32_t id, key, character, mouseIndex, modifiers;
};
struct DisplayObject;
struct Dispatcher {
    void FUN_142220130(const Event&, DisplayObject*);
};
struct AvmBase {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual bool OnEvent(const Event&);
    Dispatcher* fallback;
    Dispatcher* object;
    DisplayObject* display;
    char state[0x28];
};
struct ButtonInterface {
    virtual void update();
    virtual bool OnMouseEvent(const Event&) = 0;
};
namespace Scaleform { namespace GFx { namespace AS3 {
struct AvmButton : AvmBase, ButtonInterface { virtual bool OnMouseEvent(const Event&); };
}}}

// src: PC_PDB_2019 0x1420bc3c0
bool Scaleform::GFx::AS3::AvmButton::OnMouseEvent(const Event& event) {
    if (event.id == 0x400) {
        if (object || fallback) {
            Event forwarded = event;
            forwarded.id = 0x100000c;
            Dispatcher* target = object ? object : fallback;
            if (reinterpret_cast<uintptr_t>(target) & 1)
                target = reinterpret_cast<Dispatcher*>(reinterpret_cast<uintptr_t>(target) - 1);
            target->FUN_142220130(forwarded, display);
        }
        return true;
    }
    return OnEvent(event);
}
}   // namespace f4m_1420bc3c0

// @f4 0x1420bc820
namespace f4m_1420bc820 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void FUN_1420bc820(Object* apArg1)
{
    apArg1->vf72();
}
}   // namespace f4m_1420bc820

// @f4 0x1420bc830
namespace f4m_1420bc830 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420bc830()
{
    return false;
}
}   // namespace f4m_1420bc830

// @f4 0x1420bc840
namespace f4m_1420bc840 {
// src: PC_PDB_2019 0x1420bc840
// Scaleform::GFx::AS3::MovieRoot::OnMovieFocus

extern "C" void FUN_14208fc00(void* chains, int code);

namespace Scaleform { namespace GFx { namespace AS3 {

class EventChains
{
public:
    unsigned char m_state[1];
};

class MovieRoot
{
public:
    virtual void reservedSlot();
    virtual void OnMovieFocus(bool set);

private:
    unsigned char m_state[0x148];
    EventChains mEventChains;       // 0x150
};

void MovieRoot::OnMovieFocus(bool set)
{
    if (set)
        FUN_14208fc00(&mEventChains, 0x1000011);
    else
        FUN_14208fc00(&mEventChains, 0x1000012);
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1420bc840

// @f4 0x1420bc860
namespace f4m_1420bc860 {
struct Object;

struct Object
{
    uint8_t pad0[0x150];
    unsigned char m150; // +0x150
};

void FUN_1420c32c0(void*, int);

void FUN_1420bc860(Object* apArg1)
{
    FUN_1420c32c0(&apArg1->m150, 2);
}
}   // namespace f4m_1420bc860

// @f4 0x1420bc880
namespace f4m_1420bc880 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420bc880()
{
    return false;
}
}   // namespace f4m_1420bc880

// @f4 0x1420bc890
namespace f4m_1420bc890 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420bc890()
{
    return false;
}
}   // namespace f4m_1420bc890

// @f4 0x1420bc8a0
namespace f4m_1420bc8a0 {
// src: PC_PDB_2019 0x1420bc8a0

struct LocalObject_1420bc8a0 {
    uint8_t unk00[0x20];
    uint32_t refCount;
    uint8_t unk24[0x2c];
    uint8_t unk50;
};
struct HandleObject_1420bc8a0 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};
struct Info_1420bc8a0 {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
    uint8_t unkA9[0x2ff];
    void* handler;
};
struct Session_1420bc8a0 {
    virtual void unk00(); virtual void unk08(); virtual void unk10();
    virtual void unk18(); virtual void refresh();
    uint8_t padding08[0x40];
    Info_1420bc8a0* info;
    uint8_t unk50[0x208];
    uint8_t arg258;
    uint8_t unk259[7];
    uint8_t arg260;
};
struct Context_1420bc8a0 {
    uint8_t unk00[0x20];
    Session_1420bc8a0* session;
};
namespace Scaleform { namespace GFx { namespace AS3 {
class AvmDisplayObj {
    virtual void unk00(); virtual void unk08(); virtual void unk10();
    virtual void unk18(); virtual void unk20(); virtual void unk28();
    virtual void unk30(); virtual void unk38(); virtual void unk40();
    virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70();
    virtual void unk78(); virtual void unk80(); virtual void unk88();
    virtual void handleLocal(LocalObject_1420bc8a0*, bool);
    uintptr_t currentHandle;
    uintptr_t nextHandle;
    Context_1420bc8a0* context;
public:
    virtual void OnRemoved(bool flag);
};
}}}

void FUN_14221f1a0(HandleObject_1420bc8a0*, LocalObject_1420bc8a0**, uint8_t*, bool, bool);
void FUN_1420d1b30(void*, HandleObject_1420bc8a0*);
void FUN_142220b70(HandleObject_1420bc8a0*, LocalObject_1420bc8a0*, Context_1420bc8a0*);
bool FUN_1420b5440(Scaleform::GFx::AS3::AvmDisplayObj*);
void FUN_14221f0a0(void*, LocalObject_1420bc8a0**, uint8_t*, bool, bool);
void FUN_1420c6790();

static inline void ReleaseLocal_1420bc8a0(LocalObject_1420bc8a0* object)
{
    if (!object) return;
    if ((uintptr_t)object & 1) return;
    uint32_t count = object->refCount;
    if (count & 0x3fffff) { --object->refCount; FUN_1420c6790(); }
}
static inline void ReleaseHandle_1420bc8a0(HandleObject_1420bc8a0* object)
{
    uint32_t count = object->refCount;
    if (count & 0x3fffff) { --object->refCount; FUN_1420c6790(); }
}

void Scaleform::GFx::AS3::AvmDisplayObj::OnRemoved(bool flag)
{
    AvmDisplayObj* owner = this;
    // Handle before name buffer: matches target's rbx-handle / rdi-this allocation.
    struct HV { uintptr_t v; } h = { owner->nextHandle };
    uint8_t* firstBuffer = &owner->context->session->arg258;
    bool useFlag = flag;

    if (!h.v) h.v = owner->currentHandle;
    if (h.v & 1) --h.v;

    if (h.v) {
        HandleObject_1420bc8a0* target = reinterpret_cast<HandleObject_1420bc8a0*>(h.v);
        LocalObject_1420bc8a0* local;
        FUN_14221f1a0(target, &local, firstBuffer, true, false);
        FUN_1420d1b30(&local->unk50, target);
        FUN_142220b70(target, local, owner->context);
        ReleaseLocal_1420bc8a0(local);
    }

    if (FUN_1420b5440(owner)) {
        owner->context->session->refresh();
        Session_1420bc8a0* active = owner->context->session;
        if (active->info->flagA8 == 0) {
            active->refresh();
            LocalObject_1420bc8a0* local;
            FUN_14221f0a0(active->info->handler, &local, &active->arg260, false, false);
            owner->handleLocal(local, !useFlag);
            ReleaseLocal_1420bc8a0(local);
        }
    }

    owner->nextHandle = h.v;
    uintptr_t* pCurrent = &owner->currentHandle;
    uintptr_t old = *pCurrent;
    if (old) {
        if (old & 1) { *pCurrent = old - 1; }
        else { ReleaseHandle_1420bc8a0(reinterpret_cast<HandleObject_1420bc8a0*>(old)); }
        *pCurrent = 0;
    }
}
}   // namespace f4m_1420bc8a0

// @f4 0x1420bca40
namespace f4m_1420bca40 {
namespace Scaleform
{
namespace GFx
{

class ASString
{
public:
    void* node;
};

class DisplayObject
{
public:
    uint64_t vtable;
    uint64_t refCount;
    uint64_t parent;
    uint64_t flags;
    uint8_t* asRoot;
};

namespace AS3
{

template <int Stat>
class RefCountBaseGC
{
private:
    void ReleaseInternal() const;

public:
    void Release() const
    {
        uint32_t rc = refCount;
        if (rc & 0x3fffff)
        {
            const_cast<RefCountBaseGC*>(this)->refCount = rc - 1;
            ReleaseInternal();
        }
    }

    uint64_t vtable;
    uint64_t next;
    uint64_t prev;
    uint64_t rcc;
    uint32_t refCount;
    uint32_t gcFlags;
};

template <typename T>
class SPtr
{
public:
    SPtr& SetPtr(T* ptr);

    T* pObject;
};

namespace Instances
{
namespace fl
{
class Object : public RefCountBaseGC<328>
{
public:
    uint64_t traits;
    uint64_t dynamicAttrs;
};
}

namespace fl_events
{
class Event : public fl::Object
{
public:
    uint64_t eventType;
    uint64_t currentTarget;
    uint64_t phase;
    SPtr<fl::Object> target;
};

class EventDispatcher : public fl::Object
{
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    SPtr<Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);
    bool Dispatch(Event* evt, DisplayObject* dispObj);
};
}
}

class AvmTextField
{
public:
    virtual void OnScroll();
};

// src: PC_PDB_2019 0x1420bca40
void AvmTextField::OnScroll()
{
    uint8_t* asRoot = (*(DisplayObject**)((uint8_t*)this - 0x30))->asRoot;
    const ASString& scrollName = *(const ASString*)(asRoot + 0x360);
    Instances::fl_events::EventDispatcher* dispatcher =
        *(Instances::fl_events::EventDispatcher**)((uint8_t*)this - 0x38);

    if (!dispatcher)
        dispatcher = *(Instances::fl_events::EventDispatcher**)((uint8_t*)this - 0x40);
    if ((uintptr_t)dispatcher & 1)
        dispatcher = (Instances::fl_events::EventDispatcher*)((uintptr_t)dispatcher - 1);
    if (!dispatcher)
        return;

    if (!dispatcher->HasEventHandler(scrollName, false))
        return;

    SPtr<Instances::fl_events::Event> evt = dispatcher->CreateEventObject(scrollName, true, false);
    evt.pObject->target.SetPtr(dispatcher);
    dispatcher->Dispatch(evt.pObject, *(DisplayObject**)((uint8_t*)this - 0x30));

    Instances::fl_events::Event* eventObj = evt.pObject;
    if (eventObj && !((uintptr_t)eventObj & 1))
        eventObj->Release();
}

}
}
}
}   // namespace f4m_1420bca40

// @f4 0x1420bcb00
namespace f4m_1420bcb00 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420bcb00()
{
    return true;
}
}   // namespace f4m_1420bcb00

// @f4 0x1420bcb20
namespace f4m_1420bcb20 {
// src: PDB 1.10.155 (function name and parameter name)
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

// src: PDB 1.10.155 (class, member pASMovieRoot, GetStringManager); the members before it are one gap
class MovieImpl
{
public:
    ASStringManager* GetStringManager() { return pASMovieRoot->GetStringManager(); }

private:
    unsigned char unknown000[0x18];
    ASMovieRootBase* pASMovieRoot;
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
    char ControllerIndex;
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

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, the Hint enumeration, GetKind, IsString, IsObject, IsPrimitive, GetObjectA, AsString, operator=, Assign,
// AssignUnsafe, Swap, the
// weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
// AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef)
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

    Value() : Flags(0), Bonus() {}
    explicit Value(Object* v);
    Value(const ASString& v) : Flags(kString), value(v.GetNode())
    {
        if (v.IsNull())
        {
            value = static_cast<ASStringNode*>(0);
            SetKind(kObject);
        }
        else
            AddRefString();
    }
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }

    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }

    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

    void SetUndefined()
    {
        Release();
        SetKind(kUndefined);
    }
    void SetNull();

    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value); }

    enum Hint
    {
        hintNone = 0,
        hintNumber = 1,
        hintString = 2
    };

    static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
    bool IsPrimitive() const { return IsPrimitive(GetKind()); }

    // exchanges every field of two values; no reference is taken or let go
    void Swap(Value& other)
    {
        const unsigned long savedFlags = other.Flags;
        const Extra savedBonus = other.Bonus;
        const VU savedValue = other.value;

        other.Flags = Flags;
        other.Bonus = Bonus;
        other.value = value;

        Flags = savedFlags;
        Bonus = savedBonus;
        value = savedValue;
    }

    Value& operator=(const ASString& v)
    {
        Assign(v);
        return *this;
    }

    void Assign(const ASString& v);
    void Assign(const Value& other);
    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }
    void AssignUnsafe(Object* v);
    void AssignUnsafe(const Value& other);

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
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }

        operator ASStringNode*() const { return VS._1.VStr; }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }
    void ReleaseInternal();

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();

        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;

        SetWeakRef(false);
        SetKind(kUndefined);
    }

    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    // the library forces Release inline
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

// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go: a string's node, or the object of an object or a closure value (an
// object pointer with its low bit set holds no reference: only the bit is cleared)
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* held = value.VS._1.VNs;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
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

// src: PDB 1.10.155 (class, base, virtual slots OpenEventCallback to LoadEventCallback)
class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, 2>
{
public:
    virtual void OpenEventCallback() = 0;
    virtual void InitEventCallback() = 0;
    virtual void ErrorEventCallback() = 0;
    virtual void LoadEventCallback() = 0;
};

// src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr, GetAVM, CreateEventObject); the
// members between are gaps
class MovieRoot : public ASMovieRootBase
{
public:
    const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);

    // src: PDB 1.10.155 (enumeration ActionLevel and its enumerators)
    enum ActionLevel
    {
        AL_Highest = 0,
        AL_High = 1,
        AL_EnterFrame = 2
    };

    // src: PDB 1.10.155 (struct, members pNextEntry, Type, pCharacter, pAS3Obj, mEventId, Function,
    // CFunction and pNLoadInitCL, the enumeration EntryType and its enumerators, SetAction)
    struct ActionEntry
    {
        enum EntryType
        {
            Entry_None = 0,
            Entry_Event = 1,
            Entry_Function = 2,
            Entry_CFunction = 3
        };

        void SetAction(GFx::DisplayObject* pcharacter, const EventId& id);

        ActionEntry* pNextEntry;
        EntryType Type;
        Ptr<GFx::DisplayObject> pCharacter;
        SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
        EventId mEventId;
        Value Function;
        void (*CFunction)(const ActionEntry&);
        Ptr<NotifyLoadInitC> pNLoadInitCL;
    };

    ActionEntry* InsertEmptyAction(ActionLevel lvl);

private:
    unsigned char unknown028[0x20];
    AutoPtr<ASVM> pAVM;
    unsigned char unknown058[0x108];
    StringManager BuiltinsMgr;
};

// src: PDB 1.10.155 (SetAction); the library forces it inline and defines it after the class
__forceinline void MovieRoot::ActionEntry::SetAction(GFx::DisplayObject* pcharacter, const EventId& id)
{
    Type = Entry_Event;
    pCharacter = pcharacter;
    mEventId = id;
    CFunction = 0;
    pAS3Obj = 0;
    Function.SetUndefined();
    pNLoadInitCL = 0;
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

// src: PDB 1.10.155 (function name and parameter name)
// written after the Scaleform GFx 4.3 source
// When a removed or removed-from-stage handler is installed, the removed event is queued, the object is
// marked unloading, and while the stage is still reachable the removed-from-stage flag is set; the flag
// passed in is returned either way
bool AvmDisplayObj::OnUnloading(bool m)
{
    Instances::fl_display::DisplayObject* obj = GetAS3Obj();

    if (obj && (obj->HasEventHandler(GetAS3Root()->GetBuiltinsMgr().GetBuiltin(AS3Builtin_removed), false) ||
                obj->HasEventHandler(GetAS3Root()->GetBuiltinsMgr().GetBuiltin(AS3Builtin_removedFromStage), false)))
    {
        GetAS3Root()->InsertEmptyAction(MovieRoot::AL_EnterFrame)->SetAction(pDispObj, EventId::Event_Removed);

        pDispObj->SetDepth(-2);

        if (IsStageAccessible())
            Flags |= 1; // the removed-from-stage flag (a literal, the PDB lacks the enumerator)
    }

    return m;
}
}
}
}
}   // namespace f4m_1420bcb20

// @f4 0x1420bccd0
namespace f4m_1420bccd0 {
void FUN_1420bcb20();

void FUN_1420bccd0(void)
{
    FUN_1420bcb20();
    return;
}
}   // namespace f4m_1420bccd0

// @f4 0x1420bccf0
namespace f4m_1420bccf0 {
void FUN_1420bcb20();

void FUN_1420bccf0(void)
{
    FUN_1420bcb20();
    return;
}
}   // namespace f4m_1420bccf0

// @f4 0x1420bcd10
namespace f4m_1420bcd10 {
void FUN_1420bcb20();

void FUN_1420bcd10(void)
{
    FUN_1420bcb20();
    return;
}
}   // namespace f4m_1420bcd10

// @f4 0x1420bcd40
namespace f4m_1420bcd40 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1420bcd40()
{
    return true;
}
}   // namespace f4m_1420bcd40

// @f4 0x1420bcd60
namespace f4m_1420bcd60 {
extern const char DAT_142c57b00[];

namespace Scaleform {

class LogMessageId {
public:
    LogMessageId(uint32_t value) : m_value(value) {}
    LogMessageId(const LogMessageId& other) : m_value(other.m_value) {}

    uint32_t m_value;
};

class Log {
public:
    void LogMessageById(LogMessageId id, const char* fmt, ...);
};

namespace GFx {

class MovieImpl {
public:
    Log* GetCachedLog() const;
};

namespace AS3 {

class FlashUI {
public:
    enum OutputMessageType {
        OutputMessageTypeNormal = 0,
        OutputMessageTypeWarning = 1,
        OutputMessageTypeError = 2,
        OutputMessageTypeDebug = 3
    };
};

class MovieRoot : public FlashUI {
public:
    virtual void Output(FlashUI::OutputMessageType type, const char* msg);
};

// src: PC_PDB_2019 0x1420bcd60
void MovieRoot::Output(FlashUI::OutputMessageType type, const char* msg)
{
    MovieImpl* movie = *reinterpret_cast<MovieImpl**>(reinterpret_cast<char*>(this) - 0x18);
    Log* log = movie->GetCachedLog();
    if (log == nullptr) {
        return;
    }
    uint32_t flags;
    switch (type) {
    case OutputMessageTypeWarning:
        flags = 0x34000;
        break;
    case OutputMessageTypeError:
        flags = 0x24000;
        break;
    case OutputMessageTypeDebug:
        flags = 0x6000;
        break;
    default:
        flags = 0x1000;
        break;
    }
    log->LogMessageById(LogMessageId(flags), DAT_142c57b00, msg);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420bcd60

// @f4 0x1420bcdd0
namespace f4m_1420bcdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x20];
    Object5* m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
};


void FUN_1420bcdd0(Object* apArg1)
{
    apArg1->m20->m28->m28->m20->vf1();
}
}   // namespace f4m_1420bcdd0

// @f4 0x1420bcdf0
namespace f4m_1420bcdf0 {
// src: PC_PDB_2019 0x1420bcdf0

class ReleaseInterface {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Release(void* data) = 0;
};
extern "C" ReleaseInterface* DAT_146577eb0;
extern "C" void FUN_1420c6890(void* val);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    unsigned __int64 val[2];

    __forceinline void ReleaseWeakRef() {
        long* rdx = (long*)Bonus;
        if (--*rdx == 0) {
            DAT_146577eb0->Release(rdx);
        }
        Bonus = 0;
        Flags &= 0xfffffde0;
        val[0] = 0;
        val[1] = 0;
    }

    __forceinline void SetUndefined() {
        if ((int)(Flags & 0x1f) > 9) {
            if ((unsigned char)(Flags >> 9) & 1) {
                ReleaseWeakRef();
                return;
            }
            FUN_1420c6890(this);
        }
        Flags &= 0xffffffe0;
    }
};

class VM {
public:
    char pad[0xa8];
    bool HandleException;
    char pad_a9[7];
    Value ExceptionObj;

    void OutputError(const Value&);
    void OutputAndIgnoreException();
};

void VM::OutputAndIgnoreException()
{
    HandleException = false;
    OutputError(ExceptionObj);
    ExceptionObj.SetUndefined();
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420bcdf0
