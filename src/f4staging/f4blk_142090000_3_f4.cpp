// src/f4staging/f4blk_142090000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <intrin.h>

// @f4 0x1420933d0
namespace f4m_1420933d0 {
// src: PC_PDB_2019 0x1420933d0

extern "C" {
    int __cdecl FUN_142936c92(const char* s1, const char* s2, size_t n);
}

namespace Scaleform {

class MemoryHeap;

extern "C" {
    extern MemoryHeap* DAT_146577eb0;
    extern const char DAT_142c4bb83[];
}

class StringBuffer {
public:
    StringBuffer(MemoryHeap* pheap) throw();
    ~StringBuffer() throw();

    const char* ToCStr() const { return pData ? pData : DAT_142c4bb83; }
    size_t GetSize() const { return Size; }

    char* pData;
    size_t Size;
    char pad10[0x20];
};

namespace GFx {

class ASString {};

namespace AS3 {

class VM;
template <class T> class SPtr { public: T* pObject; };
namespace ClassTraits { namespace fl { class XML; class XMLList; } }

class CheckResult {
public:
    explicit CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value {
public:
    struct Extra {};
    struct VU {};

    CheckResult Convert2String(StringBuffer& result) const throw();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl {

class Object {
public:
    virtual ~Object() {}
    char pad08[0x38];
};

class XML : public Object {
public:
    virtual void vfunc01() {}
    virtual void vfunc02() {}
    virtual void vfunc03() {}
    virtual void vfunc04() {}
    virtual void vfunc05() {}
    virtual void vfunc06() {}
    virtual void vfunc07() {}
    virtual void vfunc08() {}
    virtual void vfunc09() {}
    virtual void vfunc10() {}
    virtual void vfunc11() {}
    virtual void vfunc12() {}
    virtual void vfunc13() {}
    virtual void vfunc14() {}
    virtual void vfunc15() {}
    virtual void vfunc16() {}
    virtual void vfunc17() {}
    virtual void vfunc18() {}
    virtual void vfunc19() {}
    virtual void vfunc20() {}
    virtual void vfunc21() {}
    virtual void vfunc22() {}
    virtual void vfunc23() {}
    virtual void ToString(StringBuffer& buf, unsigned int flags) throw() {}
    virtual void vfunc25() {}
    virtual void vfunc26() {}
    virtual void vfunc27() {}
    virtual bool HasSimpleContent() throw() { return false; }

    ASString Text;
    SPtr<XML> Parent;
};

} } // namespace Instances::fl

class XMLSupport {
public:
    virtual ~XMLSupport() {}
    virtual CheckResult EqualsXML(bool& stop, bool& result, Instances::fl::XML& l, Value const& r) const = 0;

    char pad08[0x28];
};

class XMLSupportImpl : public XMLSupport {
public:
    virtual CheckResult EqualsXML(bool& stop, bool& result, Instances::fl::XML& l, Value const& r) const;

    VM& VMRef;
    SPtr<ClassTraits::fl::XML> TraitsXML;
    SPtr<ClassTraits::fl::XMLList> TraitsXMLList;
};

CheckResult XMLSupportImpl::EqualsXML(bool& stop, bool& result, Instances::fl::XML& l, Value const& r) const {
    stop = false;
    if (l.HasSimpleContent()) {
        StringBuffer l_buf(DAT_146577eb0);
        StringBuffer r_buf(DAT_146577eb0);
        l.ToString(l_buf, 0);
        if (!r.Convert2String(r_buf).Result) {
            return CheckResult(false);
        }

        result = (l_buf.GetSize() == r_buf.GetSize() &&
                  FUN_142936c92(l_buf.ToCStr(), r_buf.ToCStr(), r_buf.GetSize()) == 0);
        stop = true;
    }
    return CheckResult(true);
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1420933d0

// @f4 0x1420936a0
namespace f4m_1420936a0 {
// src: PDB 1.10.155 (function name, parameter name and the locals _this and result)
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
        Mask_Unloaded = 0x10,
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
    bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }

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

    enum FlagMasks
    {
        Mask_ExecutionAborted = 0x20
    };

    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    void SetExecutionAborted() { Flags |= Mask_ExecutionAborted; }

    unsigned char unknown070[0x18];
    unsigned short Flags;
    unsigned char unknown08a[6];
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

    void OutputAndIgnoreException();

    unsigned char unknown000[0xa8];
    bool HandleException;
    unsigned char unknown0a9[0x227];

private:
    friend class MovieRoot;
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc,
                               const Value* argv, bool result_on_stack);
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

// A value holding an object, with a reference taken (the library defines it in its .cpp file)
Value::Value(Object* v) : Flags(kObject), value(v)
{
    if (v)
        v->AddRef();
}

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
        void Execute(MovieRoot* proot) const;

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
    void FireEvent(const EventId& id);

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

// src: PDB 1.10.155 (ToAvmDisplayObj and its parameter); the library forces it inline and defines it
// after the class
__forceinline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
{
    if (!po)
        return 0;

    return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}

// src: PDB 1.10.155 (function name, parameter name and the locals _this and result)
// written after the Scaleform GFx 4.3 source
// The queued action runs: an event is fired on the character, a function is executed on its script object
// (an exception is output and the character marked execution-aborted), or the C function is called with
// this entry; an unloaded character runs nothing
void MovieRoot::ActionEntry::Execute(MovieRoot* proot) const
{
    if (pCharacter && !pCharacter->IsUnloaded())
    {
        switch (Type)
        {
        case Entry_Event:
            ToAvmDisplayObj(pCharacter)->FireEvent(mEventId);
            break;

        case Entry_Function:
            {
                Value _this(ToAvmDisplayObj(pCharacter)->GetAS3Obj());
                Value result;

                proot->GetAVM()->ExecuteInternalUnsafe(Function, _this, result, 0, 0, false);

                if (proot->GetAVM()->IsException())
                {
                    proot->GetAVM()->OutputAndIgnoreException();
                    pCharacter->SetExecutionAborted();
                }
            }
            break;

        case Entry_CFunction:
            if (CFunction)
                CFunction(*this);
            break;
        }
    }
}
}
}
}
}   // namespace f4m_1420936a0

// @f4 0x1420938f0
#pragma push_macro("SF_INLINE")
namespace f4m_1420938f0 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt FUN_1421b8720() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr FUN_1421b8660() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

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
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;
            class Value;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

            private:
                void Execute(const Value& func, const Value& _this, unsigned argc, const Value* argv, bool discard_result);
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);

            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = Bonus.pWeakProxy;
                            if (--p->RefCount == 0)
                                DAT_146577eb0->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++(Bonus.pWeakProxy)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
void __cdecl FUN_142c01110();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&DAT_146577d08) Value();
                    atexit(FUN_142c01110);
                }
                return DAT_146577d08;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

            }

            // src: PC_PDB_2019 0x1420938f0
            void VM::Execute(const Value& func, const Value& _this, unsigned argc, const Value* argv, bool discard_result)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, !discard_result);
            }

            namespace TR
            {

            }
        }
    }
}
}   // namespace f4m_1420938f0
#pragma pop_macro("SF_INLINE")

// @f4 0x142093a50
namespace f4m_142093a50 {
// src: PC_PDB_2019 0x142093a50 (function name, parameter names, the locals fileName, vmAbc and pAbcFile)
// src: PDB 1.10.155 (class, struct, enumeration, member, method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    AllocInfo(unsigned int id, const char*, unsigned int) : StatId(id) {}

    unsigned int StatId;
};

// src: PDB 1.10.155 (class and its first slots); the destructor is protected, as in the library
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();

public:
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

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (Free, AllocInHeap)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }

    static void* AllocInHeap(MemoryHeap* heap, size_t size) { return heap->Alloc(size, 0); }
};

// src: PDB 1.10.155 (class template, the placement of an object in a heap, with and without a statistics id, the
// delete operators)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t bytes, MemoryHeap* target) { return Memory::AllocInHeap(target, bytes); }
    static void* operator new(size_t bytes, MemoryHeap* target, int) { return Memory::AllocInHeap(target, bytes); }

    static void operator delete(void* ptr, MemoryHeap*) { Memory::Free(ptr); }
    static void operator delete(void* ptr, MemoryHeap*, int) { Memory::Free(ptr); }
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructor from an object, the copy constructor, the
// destructor, operator*, operator->, the conversion to a pointer); every member carries __forceinline because the
// library forces it inline; pObject is protected, as in the library
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr(Elem& r) : pObject(&r) {}
    __forceinline Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }

    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    __forceinline Elem& operator*() const { return *pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

protected:
    Elem* pObject;
};

// src: PDB 1.10.155 (class template, members pObject and Owner, the constructor from a pointer, the destructor,
// operator*, operator->, Release, Reset)
template <class Elem>
class AutoPtr
{
public:
    AutoPtr(Elem* object = 0) : pObject(object), Owner(true) {}
    ~AutoPtr() { Reset(); }

    Elem& operator*() const { return *pObject; }
    Elem* operator->() const { return pObject; }

    Elem* Release()
    {
        Owner = false;
        return pObject;
    }

    void Reset(Elem* object = 0, bool owns = true)
    {
        if (pObject != object)
        {
            if (pObject && Owner)
                delete Release();
            pObject = object;
        }
        Owner = object != 0 && owns;
    }

private:
    Elem* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (enumeration)
enum PickType
{
    PickValue
};

// src: PDB 1.10.155 (class template, member pV, the constructor from a pointer, GetPtr)
template <class Pointee>
class Pickable
{
public:
    explicit Pickable(Pointee* object) : pV(object) {}

    Pointee* GetPtr() const { return pV; }

private:
    Pointee* pV;
};

// src: PDB 1.10.155 (function template); __forceinline because the library forces it inline
template <class Pointee>
__forceinline Pickable<Pointee> MakePickable(Pointee* object)
{
    return Pickable<Pointee>(object);
}

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the construction of an element by copy)
template <class Item>
class ConstructorMov
{
public:
    static void Construct(void* where, const Item& value) { ::new (where) Item(value); }
};

// src: PDB 1.10.155 (class template, the local-heap array allocator; its members are not used here)
template <int StatTag>
class AllocatorBaseLH
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Item, int StatTag>
struct AllocatorLH : public AllocatorBaseLH<StatTag>, public ConstructorMov<Item>
{
};

// src: PDB 1.10.155 (class template, the construction of a plain element; its members are not used here)
template <class Item>
class ConstructorPOD
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Item, int StatTag>
struct AllocatorLH_POD : public AllocatorBaseLH<StatTag>, public ConstructorPOD<Item>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
template <class Item, class AllocType, class PolicyType>
struct ArrayDataBase
{
    typedef Item ValueType;

    ArrayDataBase() : Data(0), Size(0) {}

    void ResizeNoConstruct(const void*, size_t);

    Item* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base, PushBack)
template <class Item, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Item, AllocType, PolicyType>
{
    void Resize(size_t);

    void PushBack(const Item& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        AllocType::Construct(this->Data + this->Size - 1, val);
    }
};

// src: PDB 1.10.155 (class template, member Data, PushBack)
template <class DataType>
class ArrayBase
{
public:
    typedef typename DataType::ValueType ValueType;

    void Resize(size_t count) { Data.Resize(count); }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    size_t GetSize() const { return Data.Size; }
    const ValueType& operator[](size_t pos) const { return Data.Data[pos]; }

protected:
    DataType Data;
};

// src: PDB 1.10.155 (class template, base)
template <class Item, int StatTag, class Policy>
class ArrayLH : public ArrayBase<ArrayData<Item, AllocatorLH<Item, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class template, base)
template <class Item, int StatTag, class Policy>
class ArrayLH_POD : public ArrayBase<ArrayData<Item, AllocatorLH_POD<Item, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (struct templates; only their names are used here)
template <class Element>
struct FixedSizeHash;

template <class Element, class HashFunc>
class HashsetCachedEntry;

template <class NodeKind, class HashFunc>
class HashsetCachedNodeEntry;

// src: PDB 1.10.155 (struct template, the nested hash function types)
template <class Element, class Val, class HashFunc>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;
};

// src: PDB 1.10.155 (class template, member pTable, the constructor)
template <class Element, class HashFunc, class AltHashFunc, class Alloc, class EntryType>
class HashSetBase
{
public:
    HashSetBase() : pTable(0) {}

private:
    struct TableType;
    TableType* pTable;
};

// src: PDB 1.10.155 (class template, base)
template <class Element, class HashFunc, class AltHashFunc, class Alloc, class EntryType>
class HashSet : public HashSetBase<Element, HashFunc, AltHashFunc, Alloc, EntryType>
{
};

// src: PDB 1.10.155 (class template, base)
template <class Element, class HashFunc, class AltHashFunc, int StatTag, class EntryType>
class HashSetLH : public HashSet<Element, HashFunc, AltHashFunc, AllocatorLH<Element, StatTag>, EntryType>
{
};

// src: PDB 1.10.155 (class template, member mHash, the container type with its default)
template <class Element, class Val, class HashFunc, class Alloc, class NodeKind, class EntryType,
          class Storage = HashSet<NodeKind, typename NodeKind::NodeHashF, typename NodeKind::NodeAltHashF, Alloc, EntryType> >
class Hash
{
public:
    Storage mHash;
};

// src: PDB 1.10.155 (class template, base)
template <class Element, class Val, class HashFunc, int StatTag, class NodeKind, class EntryType>
class HashLH : public Hash<Element, Val, HashFunc, AllocatorLH<Element, StatTag>, NodeKind, EntryType>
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

// src: PDB 1.10.155 (class, base, Release)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base, the delete operator)
template <class Counted, int Id>
class RefCountBaseStatImpl : public Counted
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (class template, base)
template <class Self, int Id>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Id>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (function, parameters dest and src)
inline int SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}

// src: PDB 1.10.155 (class, struct DataDesc with Size, RefCount and Data, its GetSize and length flag bit, the data
// pointer with the heap-type bits, the data union, the copy constructor, the destructor, the conversion to a
// pointer, ToCStr, GetSize, IsEmpty, AppendString, the assignment, the append and the comparison operators); the
// access labels are the library's
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];

        static size_t GetLengthFlagBit() { return static_cast<size_t>(1) << (sizeof(size_t) * 8 - 1); }
        size_t GetSize() const { return Size & ~GetLengthFlagBit(); }

        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String(const String&);
    ~String() { GetData()->Release(); }

    operator const char*() const { return GetData()->Data; }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->GetSize(); }
    bool IsEmpty() const { return GetSize() == 0; }

    void AppendString(const char* text, __int64 length = -1);

    void operator=(const String&);
    void operator+=(const String&);
    void operator+=(const char* text) { AppendString(text); }
    bool operator==(const char* text) const { return SFstrcmp(GetData()->Data, text) == 0; }
};

// src: PDB 1.10.155 (class, base)
class StringLH : public String
{
};

// src: PDB 1.10.155 (struct template, the list links)
template <class Linked>
struct ListNode
{
    union
    {
        Linked* pPrev;
        void* pVoidPrev;
    };

    union
    {
        Linked* pNext;
        void* pVoidNext;
    };
};

class AmpStats;

namespace GFx
{
class MovieDefImpl;
class ASSupport;
class LoadQueueEntry;
class MovieDefRootNode;
class DisplayObjContainer;

namespace AS3
{
class VMAppDomain;
class MemoryContextImpl;
class AvmDisplayObjContainer;

namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal, SetHasFinalize,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000, the has-finalize flag 0x2000000 (literals, the PDB lacks the enumerators); the collector links before it are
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

    void SetHasFinalize() const { RefCount |= 0x2000000u; }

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

// src: PDB 1.10.155 (class, base)
class VMAppDomain : public GASRefCountBase
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, Set, the assignment, GetPtr,
// operator*, operator->, the conversion to a pointer, AddRef, Release); a pointer with its low bit set holds no
// reference; the access and friend lines are the library's
template <class Pointee>
class SPtr
{
public:
    friend class Value;
    template <class Other>
    friend class APtr;

    SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
    SPtr(const SPtr<Pointee>& source) : pObject(source.pObject) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr(Pickable<Pointee> picked) : pObject(picked.GetPtr()) {}

    SPtr& operator=(const SPtr<Pointee>& other) { return Set(other); }

    SPtr& Set(const SPtr<Pointee>& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();

            pObject = other.pObject;
        }

        return *this;
    }

    Pointee* operator->() const { return pObject; }
    Pointee& operator*() const { return *pObject; }
    Pointee* GetPtr() const { return pObject; }
    operator Pointee*() const { return pObject; }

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
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    mutable Pointee* pObject;
};

namespace Abc
{
class MethodBodyInfo;

// src: PDB 1.10.155 (class, base, member Info, GetSize)
class MethodBodyTable : public NewOverrideBase<338>
{
public:
    size_t GetSize() const { return Info.GetSize(); }

private:
    ArrayLH_POD<MethodBodyInfo*, 338, ArrayDefaultPolicy> Info;
};

// src: PDB 1.10.155 (class, bases, members DataSize, Source and the version numbers, SetDataSize, SetSource); the
// tables after the versions are one gap
class File : public NewOverrideBase<338>, public RefCountImpl
{
public:
    File();
    virtual ~File();

    void SetDataSize(unsigned long size) { DataSize = size; }
    void SetSource(const String& source) { Source = source; }
    const String& GetName() const { return Source; }
    const MethodBodyTable& GetMethodBodyTable() const { return MethodBodies; }

private:
    unsigned long DataSize;
    String Source;
    unsigned short MinorVersion;
    unsigned short MajorVersion;
    unsigned char unknown024[4];
    unsigned char unknown028[0x130];
    MethodBodyTable MethodBodies;
};

// src: PDB 1.10.155 (class, base, members Size and CP, the constructor, Read of a file)
class Reader : public NewOverrideBase<338>
{
public:
    Reader(const unsigned char* bytes, size_t length) : Size(length), CP(bytes) {}

    bool Read(File&);

private:
    const size_t Size;
    const unsigned char* CP;
};
}

// src: PDB 1.10.155 (class, base, members Name, DataSize, Flags, FileName and Data)
class AbcDataBuffer : public RefCountBase<AbcDataBuffer, 263>
{
public:
    String Name;
    unsigned int DataSize;
    unsigned char Flags;
    StringLH FileName;
    unsigned char Data[1];
};

class VM;

struct MethodInfo;

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(bool value) : Result(value) {}
    CheckResult(const CheckResult& source) : Result(source.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

namespace Instances
{
namespace fl
{
class GlobalObjectScript;
}
}

namespace InstanceTraits
{
class Function;
}

// src: PDB 1.10.155 (class, base, members VMRef and AppDomain, the constructor, the destructor, GetAppDomain); the
// members after AppDomain are one gap
class VMFile : public GASRefCountBase
{
public:
    VMFile(VM&, VMAppDomain&);
    virtual ~VMFile();

    VMAppDomain& GetAppDomain() const { return *AppDomain; }

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x60];
};

// src: PDB 1.10.155 (class, base, members File, AbsObjects, GlobalObjects, Children, FunctionTraitsCache and
// MethodInfoArray, the constructor, the destructor, Load, GetAbcFile)
class VMAbcFile : public VMFile
{
    friend class VM;

public:
    VMAbcFile(VM& vm, const Ptr<Abc::File>& file, VMAppDomain& appDomain);
    virtual ~VMAbcFile();

    const Abc::File& GetAbcFile() const { return *File; }

private:
    virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

    bool RegisterUserDefinedClassTraits();
    bool RegisterScrips(bool to_execute);
    CheckResult Load(bool to_execute);

    Ptr<Abc::File> File;
    HashSetLH<SPtr<GASRefCountBase>, FixedSizeHash<SPtr<GASRefCountBase> >, FixedSizeHash<SPtr<GASRefCountBase> >, 2,
              HashsetCachedEntry<SPtr<GASRefCountBase>, FixedSizeHash<SPtr<GASRefCountBase> > > > AbsObjects;
    HashSetLH<SPtr<Instances::fl::GlobalObjectScript>, FixedSizeHash<SPtr<Instances::fl::GlobalObjectScript> >,
              FixedSizeHash<SPtr<Instances::fl::GlobalObjectScript> >, 2,
              HashsetCachedEntry<SPtr<Instances::fl::GlobalObjectScript>,
                                 FixedSizeHash<SPtr<Instances::fl::GlobalObjectScript> > > > GlobalObjects;
    ArrayLH<SPtr<VMAbcFile>, 340, ArrayDefaultPolicy> Children;
    HashLH<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long>, 340,
           HashNode<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long> >,
           HashsetCachedNodeEntry<HashNode<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long> >,
                                  HashNode<unsigned long, SPtr<InstanceTraits::Function>,
                                           FixedSizeHash<unsigned long> >::NodeHashF> > FunctionTraitsCache;
    ArrayLH<MethodInfo, 340, ArrayDefaultPolicy> MethodInfoArray;
};

// src: PDB 1.10.155 (class, base, members Initialized, InDestructor, LoadingAbcFile and HandleException, FindVMAbcFileWeak,
// LoadFile, GetMemoryHeap, IsException, OutputAndIgnoreException); the members between are gaps; the data is
// private, as in the library
class VM : public NewOverrideBase<329>
{
public:
    virtual ~VM();

    SPtr<VMAbcFile> FindVMAbcFileWeak(const char* name, VMAppDomain& appDomain) const;
    SPtr<VMAbcFile> LoadFile(const Ptr<Abc::File>& file, VMAppDomain& appDomain, bool to_execute = false);
    void AddVMAbcFileWeak(VMAbcFile* pfile);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool IsException() const { return HandleException; }

    void OutputAndIgnoreException();

private:
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    unsigned char unknown00b[5];
    unsigned char unknown010[0x20];
    MemoryHeap* const MHeap;
    unsigned char unknown038[0x70];
    bool HandleException;
    unsigned char unknown0a9[7];
    unsigned char unknown0b0[0x208];
    ArrayLH_POD<VMAbcFile*, 329, ArrayDefaultPolicy> VMAbcFilesWeak;
};

// src: PDB 1.10.155 (class, base, the class of a file with the definition it came from)
class ASVM : public VM
{
public:
    // src: PDB 1.10.155 (class, base, members pDefImpl and pAbcData, the constructor)
    class AbcFileWithMovieDef : public Abc::File
    {
    public:
        AbcFileWithMovieDef(MovieDefImpl*, AbcDataBuffer*);
        virtual ~AbcFileWithMovieDef();

        Ptr<MovieDefImpl> pDefImpl;
        Ptr<AbcDataBuffer> pAbcData;
    };
};


}

// src: PDB 1.10.155 (class, base, the links of the list, the destructor)
class MovieDefRootNode : public ListNode<MovieDefRootNode>, public NewOverrideBase<327>
{
public:
    virtual ~MovieDefRootNode();

    unsigned int SpriteRefCount;
    MovieDefImpl* pDefImpl;
    unsigned int LoadingFrame;
    unsigned long BytesLoaded;
    bool ImportFlag;
    unsigned char unknown038[8];
};

namespace AS3
{
// src: PDB 1.10.155 (class, base, member AbcFiles)
class MovieDefRootNode : public GFx::MovieDefRootNode
{
public:
    ArrayLH<SPtr<VMAbcFile>, 2, ArrayDefaultPolicy> AbcFiles;
};
}

class DisplayObjectBase;
class DisplayList;
class AvmDisplayObjBase;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

// src: PDB 1.10.155 (class, members Flags, BlendMode and AvmObjOffset, the slots, GetAvmObjImpl); the members
// before Flags are one gap; the access labels are the library's
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void unknownVirtual008();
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

    AvmDisplayObjBase* GetAvmObjImpl();

protected:
    unsigned char unknown008[0x62];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

// src: PDB 1.10.155 (class, base)
class DisplayObject : public DisplayObjectBase
{
};

// src: PDB 1.10.155 (class, base, the slot GetResourceMovieDef); its members are one gap
class InteractiveObject : public DisplayObject
{
public:
    virtual MovieDefImpl* GetResourceMovieDef() const;

private:
    unsigned char unknown070[0x68];
};

// src: PDB 1.10.155 (class); its members are one gap
class DisplayList
{
private:
    unsigned char unknown000[0x30];
};

// src: PDB 1.10.155 (class, base, members mDisplayList and pRootNode, FindRootNode); the access labels are the
// library's
class DisplayObjContainer : public InteractiveObject
{
public:
    MovieDefRootNode* FindRootNode() const;

protected:
    DisplayList mDisplayList;
    MovieDefRootNode* pRootNode;
};

// src: PDB 1.10.155 (class, vfptr, the slots up to ToAvmDispContainerBase)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
    virtual AvmButtonBase* ToAvmButttonBase() = 0;
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
};

// src: PDB 1.10.155 (function name); defined after the classes and __forceinline, as the library's header does
// the object of the script engine, found by its offset (counted in words) from this object
__forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

// src: PDB 1.10.155 (class, base)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
};

// src: PDB 1.10.155 (class, base, the destructor)
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3
{
// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and Flags,
// GetAppDomain); the access labels are the library's
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    VMAppDomain& GetAppDomain() const { return *AppDomain; }

private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases, members MouseOverCnt and Flags)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
};

// src: PDB 1.10.155 (function, parameter name); __forceinline because the library forces it inline
__forceinline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po)
{
    if (!po)
        return 0;

    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}
}

// src: PDB 1.10.155 (class)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, vfptr)
class StateBag : public FileTypeConstants
{
public:
    virtual ~StateBag();
};

// src: PDB 1.10.155 (class, bases); its member is one gap
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    unsigned char unknown018[8];
};

// src: PDB 1.10.155 (class, the nested class ObjectInterface, the friend MovieImpl); the access and friend lines are
// the library's
class Value
{
    friend class MovieImpl;

protected:
    class ObjectInterface;
};

// src: PDB 1.10.155 (class, base, members pHeap and the ones before it, GetMovieHeap)
class MovieImpl : public Movie
{
public:
    MemoryHeap* GetMovieHeap() const { return pHeap; }

    LoadQueueEntry* pLoadQueueHead;
    unsigned long LastLoadQueueEntryCnt;
    unsigned char unknown02c[4];
    Ptr<AmpStats> AdvanceStats;
    Value::ObjectInterface* pObjectInterface;
    MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class, base, members pMovieImpl, pASSupport and AVMVersion, the first slots up to CheckAvm)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual void SetMovie(MovieImpl*);
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
    virtual bool CheckAvm() = 0;

protected:
    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};

// src: PDB 1.10.155 (class, base, the nested class IListener)
class KeyboardState : public RefCountBase<KeyboardState, 2>
{
public:
    // src: PDB 1.10.155 (class, vfptr)
    class IListener
    {
    public:
        virtual void unknown000();
    };
};

namespace AS3
{
// src: PDB 1.10.155 (class, vfptr, members State and NeedToCheck)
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

    virtual void unknown000();

    StateType State;
    bool NeedToCheck;
};

// src: PDB 1.10.155 (class, bases, members MemContext and pAVM, the slots up to CheckAvm, ExecuteAbc, GetMovieHeap); the members after pAVM are one gap; the access labels
// are the library's; GetMovieHeap is __forceinline because the library forces it inline
class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener
{
protected:
    struct MemContextPtr : public Ptr<MemoryContextImpl>
    {
    };

public:
    virtual void AdvanceFrame(bool);
    virtual void ChangeMouseCursorType(unsigned int, unsigned int);
    virtual bool CheckAvm();

    bool ExecuteAbc(AbcDataBuffer* pabc, DisplayObjContainer* m);

    __forceinline MemoryHeap* GetMovieHeap() const { return pMovieImpl->GetMovieHeap(); }

protected:
    MemContextPtr MemContext;
    AutoPtr<ASVM> pAVM;
    unsigned char unknown058[0x450];
};

// src: PC_PDB_2019 0x142093a50 (function name, parameter names, the locals)
// written after the Scaleform GFx 4.3 source
bool MovieRoot::ExecuteAbc(AbcDataBuffer* pabc, DisplayObjContainer* m)
{
    bool succeeded = false;
    MovieDefImpl* movieDef = m->GetResourceMovieDef();

    String fileName(pabc->FileName);
    if (!pabc->Name.IsEmpty())
    {
        fileName += "[";
        fileName += pabc->Name;
        fileName += "]";
    }

    // an application domain that already holds the file is reused
    VMAppDomain& domain = ToAvmDisplayObjContainer(m)->GetAppDomain();
    SPtr<VMAbcFile> vmAbc = pAVM->FindVMAbcFileWeak(fileName, domain);

    if (!vmAbc)
    {
        AutoPtr<Abc::Reader> reader = new(GetMovieHeap()) Abc::Reader(pabc->Data, pabc->DataSize);
        Ptr<Abc::File> pAbcFile = *new(GetMovieHeap()) ASVM::AbcFileWithMovieDef(movieDef, pabc);

        pAbcFile->SetSource(fileName);
        pAbcFile->SetDataSize(pabc->DataSize);

        succeeded = reader->Read(*pAbcFile);
        if (succeeded)
        {
            MovieRoot::CheckAvm();

            vmAbc = pAVM->LoadFile(pAbcFile, domain);
            if (pAVM->IsException())
            {
                pAVM->OutputAndIgnoreException();
                succeeded = false;
            }
        }
    }
    else
        succeeded = true;

    // the file is remembered by the root node of the movie
    if (vmAbc)
    {
        MovieDefRootNode* node = static_cast<MovieDefRootNode*>(m->FindRootNode());
        node->AbcFiles.PushBack(vmAbc);
    }

    return succeeded;
}

// src: PC_PDB_2019 0x1420655d0 (function name, parameter names)
// @f4-second-body 0x1420655d0
VMAbcFile::VMAbcFile(VM& vm, const Ptr<Abc::File>& file, VMAppDomain& appDomain)
    : VMFile(vm, appDomain)
    , File(file)
{
    SetHasFinalize();

    // the method array is sized before the file loads: its elements are referred to while it loads
    const size_t bodyCount = file->GetMethodBodyTable().GetSize();
    MethodInfoArray.Resize(bodyCount);

    vm.AddVMAbcFileWeak(this);
}

// src: PC_PDB_2019 0x1420b6430 (function name, parameter name)
// @f4-second-body 0x1420b6430
CheckResult VMAbcFile::Load(bool to_execute)
{
    // the class traits first, then the scripts
    return RegisterUserDefinedClassTraits() && RegisterScrips(to_execute);
}

// src: PC_PDB_2019 0x14209c760 (function name, parameter names)
// @f4-second-body 0x14209c760
SPtr<VMAbcFile> VM::FindVMAbcFileWeak(const char* name, VMAppDomain& appDomain) const
{
    for (size_t idx = 0, count = VMAbcFilesWeak.GetSize(); idx < count; ++idx)
    {
        VMAbcFile* candidate = VMAbcFilesWeak[idx];
        if (candidate->GetAbcFile().GetName() == name && &candidate->GetAppDomain() == &appDomain)
            return SPtr<VMAbcFile>(VMAbcFilesWeak[idx]);
    }

    return SPtr<VMAbcFile>(0);
}

// src: PC_PDB_2019 0x1420b6490 (function name, parameter names)
// @f4-second-body 0x1420b6490
SPtr<VMAbcFile> VM::LoadFile(const Ptr<Abc::File>& file, VMAppDomain& appDomain, bool to_execute)
{
    LoadingAbcFile = true;
    {
        // 340: the statistics id of a script file's memory
        SPtr<VMAbcFile> loaded(MakePickable(new(GetMemoryHeap(), 340) VMAbcFile(*this, file, appDomain)));

        if (loaded->Load(to_execute))
        {
            LoadingAbcFile = false;
            return loaded;
        }
    }

    LoadingAbcFile = false;
    return 0;
}
}
}
}
}   // namespace f4m_142093a50

// @f4 0x142093d60
namespace f4m_142093d60 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class MovieRoot
            {
            public:
                enum ActionLevel
                {
                    AL_Highest,
                    AL_High,
                    AL_ControllerEvents,
                    AL_Manual,
                    AL_Frame,
                    AL_EnterFrame
                };

                struct ActionEntry
                {
                    void Execute(MovieRoot* proot) const;
                };

                struct ActionEntryList
                {
                    ActionEntry* pActionRoot;
                    ActionEntry* pInsertEntry;
                    ActionEntry* pLastEntry;
                };

                class ActionQueueType
                {
                public:
                    void AddToFreeList(ActionEntry* pentry);

                    ActionEntryList Entries[6];
                };

                class ActionQueueIterator
                {
                public:
                    ActionQueueIterator(ActionQueueType* pactionQueue, ActionLevel lvl)
                        : Level(lvl)
                    {
                        ModId = 0;
                        pLastEntry = 0;
                        pPrevEntry = 0;
                        pActionQueue = pactionQueue;
                        pActionEntry = pActionQueue->Entries[Level].pActionRoot;
                    }
                    ~ActionQueueIterator()
                    {
                        if (pLastEntry)
                            pActionQueue->AddToFreeList(pLastEntry);
                    }

                    __declspec(noalias) const ActionEntry* getNext();

                    int ModId;
                    ActionQueueType* pActionQueue;
                    ActionEntry* pActionEntry;
                    ActionEntry* pPrevEntry;
                    ActionEntry* pLastEntry;
                    ActionLevel Level;
                };

                void ExecuteActionQueue(ActionLevel lvl);

                char unk00[0x88];
                ActionQueueType ActionQueue;
            };

            // src: PC_PDB_2019 0x142093d60
            void MovieRoot::ExecuteActionQueue(ActionLevel lvl)
            {
                ActionQueueIterator iter(&ActionQueue, lvl);
                while (const ActionEntry* pentry = iter.getNext())
                    pentry->Execute(this);
            }
        }
    }
}
}   // namespace f4m_142093d60

// @f4 0x142093df0
namespace f4m_142093df0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class MovieRoot
            {
            public:
                enum ActionLevel
                {
                    AL_Highest,
                    AL_High,
                    AL_ControllerEvents,
                    AL_Manual,
                    AL_Frame,
                    AL_EnterFrame
                };

                struct ActionEntry
                {
                    void Execute(MovieRoot* proot) const;

                    ActionEntry* pNextEntry;
                };

                struct ActionEntryList
                {
                    ActionEntry* pActionRoot;
                    ActionEntry* pInsertEntry;
                    ActionEntry* pLastEntry;
                };

                class ActionQueueType
                {
                public:
                    void AddToFreeList(ActionEntry* pentry);

                    ActionEntryList Entries[6];
                };

                class ActionQueueIterator
                {
                public:
                    ActionQueueIterator(ActionQueueType* pactionQueue, ActionLevel lvl, ActionEntry* pentry)
                        : Level(lvl)
                    {
                        ModId = 0;
                        pLastEntry = 0;
                        pInsertEntry = pentry;
                        pActionQueue = pactionQueue;
                        pActionEntry = pentry ? pentry->pNextEntry : pActionQueue->Entries[Level].pActionRoot;
                    }
                    ~ActionQueueIterator()
                    {
                        if (pLastEntry)
                            pActionQueue->AddToFreeList(pLastEntry);
                    }

                    __declspec(noalias) const ActionEntry* getNext();

                    int ModId;
                    ActionQueueType* pActionQueue;
                    ActionEntry* pActionEntry;
                    ActionEntry* pInsertEntry;
                    ActionEntry* pLastEntry;
                    ActionLevel Level;
                };

                void ExecuteActionQueue(ActionLevel lvl, void* insertionPoint);

                char unk00[0x88];
                ActionQueueType ActionQueue;
            };

            // src: PC_PDB_2019 0x142093df0
            void MovieRoot::ExecuteActionQueue(ActionLevel lvl, void* insertionPoint)
            {
                ActionQueueIterator iter(&ActionQueue, lvl, (ActionEntry*)insertionPoint);
                while (const ActionEntry* pentry = iter.getNext())
                    pentry->Execute(this);
            }
        }
    }
}
}   // namespace f4m_142093df0
