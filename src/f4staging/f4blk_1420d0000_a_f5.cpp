// src/f4staging/f4blk_1420d0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <new.h>

// @f4 0x1420da0c0
#pragma push_macro("GFX_MAX_MICE_SUPPORTED")
namespace f4m_1420da0c0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:4104, MovieRoot::UnloadMovie

namespace Scaleform {

typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef short               SInt16;
typedef __int64             SPInt;
typedef unsigned __int64    UPInt;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
};

class MemoryHeap
{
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
    virtual void* Alloc(UPInt size, const void* info = 0);
    virtual void* v11();
    virtual void  Free(void* ptr);
};

} // Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107
extern char DAT_142eb3f90; // src: local TextFormatVisitor vftable in MovieRoot::UnloadMovie, GFx/AS3/AS3_MovieRoot.cpp:4199

namespace Scaleform {

// src: Kernel/SF_Memory.h:165 (SF_MEMORY_REDEFINE_NEW_IMPL)
template<int Stat>
class NewOverrideBase
{
public:
    enum { StatType = Stat };
    void* operator new(UPInt sz) { return DAT_146577eb0->Alloc(sz, 0); }
    void operator delete(void* p) { DAT_146577eb0->Free(p); }
};

class String
{
    void* pData;
};

// src: Kernel/SF_RefCount.h:67
class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:143
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_RefCount.h:103
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:166
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

// src: Kernel/SF_RefCount.h:185 (RefCountBaseWeakSupport backing store)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};

// src: Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    bool operator == (C* pother) const { return pObject == pother; }
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

// src: Kernel/SF_RefCount.h:623
class WeakPtrProxy : public NewOverrideBase<Stat_Default_Mem>
{
public:
    WeakPtrProxy() : RefCount(1), pObject(0) { }
    bool IsAlive() const { return (pObject != 0); }
    RefCountWeakSupportImpl* GetObject() const { return pObject; }
    void AddRef() { RefCount++; }
    void Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
private:
    int                         RefCount;
    RefCountWeakSupportImpl*    pObject;
};

// src: Kernel/SF_RefCount.h:672
template<class C>
class WeakPtr
{
public:
    WeakPtr() { }
    operator Ptr<C>() const
    {
        return Ptr<C>(GetObjectThroughProxy());
    }
private:
    C* GetObjectThroughProxy() const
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

// src: Kernel/SF_AutoPtr.h:32
template<class T>
class AutoPtr
{
public:
    AutoPtr(T* p = 0) : pObject(p), Owner(true) { }
    ~AutoPtr() { }
    T* GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }
private:
    T*   pObject;
    bool Owner;
};

// src: Kernel/SF_Allocator.h:120 (AllocatorBaseLH)
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

// src: Kernel/SF_Allocator.h:300 (ConstructorMov)
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p) { new(p) T; }
    static void Construct(void* p, const T& source) { new(p) T(source); }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
    static bool IsMovable() { return true; }
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> { };

// src: Kernel/SF_Allocator.h:190 (AllocatorBaseGH)
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void Free(void* p) { if (p) DAT_146577eb0->Free(p); }
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T> { };

// src: Kernel/SF_Array.h:45 (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    UPInt Capacity;
    ArrayDefaultPolicy() : Capacity(0) { }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt c) { Capacity = c; }
    bool NeverShrinking() const { return false; }
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 1; }
};

// src: Kernel/SF_Array.h:78
template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;
    ArrayDataBase() : Data(0), Size(0), Policy() { }
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    T*     Data;
    UPInt  Size;
    SizePolicy Policy;
};

// src: Kernel/SF_Array.h:208
template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    ArrayData() : BaseType() { }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
        {
            T* p = this->Data + oldSize;
            for (UPInt i = oldSize; i < newSize; ++i, ++p)
                Allocator::Construct(p);
        }
    }
};

// src: Kernel/SF_Array.h:418
template<class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    ArrayBase() : Data() { }
    UPInt GetSize() const { return Data.Size; }
    void Clear() { Data.Resize(0); }
    ValueType& operator [] (UPInt index) { return Data.Data[index]; }
    const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            typedef typename ArrayData::AllocatorType AllocatorType;
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
protected:
    ArrayData Data;
};

// src: Kernel/SF_Array.h:790 (Array)
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > BaseType;
    Array() : BaseType() { }
};

// src: Kernel/SF_Array.h:861 (ArrayLH)
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > BaseType;
    ArrayLH() : BaseType() { }
};

} // Scaleform

namespace Scaleform { namespace GFx {

enum StatMovieView
{
    StatMV_Default           = 5 << 6,
    StatMV_Mem,
    StatMV_MovieClip_Mem,
    StatMV_ActionScript_Mem,
    StatMV_ASString_Mem,
    StatMV_Text_Mem,
    StatMV_XML_Mem,
    StatMV_Other_Mem,
    StatMV_VM,
};

class MovieDefImpl;
class MovieImpl;
class ASStringManager;
class AvmDisplayObjContainerBase;

// src: GFx/GFx_DisplayObject.h:59
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() { }
    virtual void* ToAvmInteractiveObjBase() = 0;
    virtual void* ToAvmSpriteBase() = 0;
    virtual void* ToAvmButttonBase() = 0;
    virtual void* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
};

// src: GFx/GFx_DisplayObjContainer.h:24
class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase() { }
};

class ResourceLibBase;
struct ResourceKey { };
class ResourceReport;

// src: GFx/GFx_Resource.h:357
class Resource
{
    int              RefCount;
    ResourceLibBase* pLib;
public:
    Resource() : RefCount(1), pLib(0) { }
    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned    GetResourceTypeCode() const;
    virtual ResourceReport* GetResourceReport();
    void AddRef();
    void Release();
};

// src: GFx/GFx_Player.h:177
class MovieDef : public Resource
{
};

// src: GFx/GFx_MovieDef.h:1159
class MovieDefImpl : public MovieDef
{
};

// src: GFx/GFx_ASString.h:48
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union
    {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    ASStringManager* GetManager() const { return pManager; }
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = NULL) : pNode(pnode) { }
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) { }
    ASStringNode* pNode;
};

// src: GFx/GFx_ASString.h:117 (ASConstString)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) { }
    ASConstString(const ASStringNodeHolder& holder) : ASStringNodeHolder(holder) { }
    ASConstString(const ASConstString& other) : ASStringNodeHolder(other) { }
    ASStringNode* GetNode() const { return pNode; }
};

// src: GFx/GFx_ASString.h:318 (ASString)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : ASConstString(src) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: GFx/GFx_ASString.h:793 (CreateConstString)
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0)
    {
        return ASString(CreateConstStringNode(pstr, length, stringFlags));
    }
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

// src: GFx/GFx_PlayerTasks.h:34
class LoadQueueEntry
{
    LoadQueueEntry* pNext;
public:
    virtual ~LoadQueueEntry() { }
    int    Type;
    int    Method;
    String URL;
    UInt32 EntryTime;
    bool   QuietOpen;
    bool   Canceled;
    LoadQueueEntry* GetNext() const { return pNext; }
};

// src: GFx/GFx_PlayerTasks.h:114
class LoadQueueEntryMT
{
public:
    virtual ~LoadQueueEntryMT();
    LoadQueueEntryMT* pNext;
    LoadQueueEntryMT* pPrev;
    MovieImpl*        pMovieImpl;
    LoadQueueEntry*   pQueueEntry;
    LoadQueueEntry* GetQueueEntry() const { return pQueueEntry; }
    LoadQueueEntryMT* GetNext() const { return pNext; }
};

class DisplayObject;
class DisplayObjContainer;

// src: GFx/GFx_DisplayObject.h:118 (DisplayObjectBase)
class DisplayObjectBase : public RefCountWeakSupportImpl
{
public:
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* v46();
    virtual void* v47();
    virtual void* v48();
    virtual void* v49();
    virtual void* v50();
    virtual void* v51();
    virtual void* v52();
    virtual void* v53();
    virtual void* v54();
    virtual void* v55();
    virtual void* v56();
    virtual void* v57();
    virtual void* v58();
    virtual void* v59();
    virtual void ForceShutdown() { }
    virtual void* v61();
    virtual void* v62();
    virtual void* v63();
    virtual void* v64();
    virtual void* v65();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void* v67();
    virtual void* v68();
    virtual void* v69();
    virtual void* v70();
    virtual void* v71();
    virtual void* v72();
    virtual void* v73();
    virtual void* v74();
    virtual void OnEventUnload();
    DisplayObject* CharToScriptableObject_Unsafe();
    DisplayObjContainer* CharToDisplayObjContainer_Unsafe();
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
    void SetDirtyFlag();
    char padToAvm[0x6d - 0x10];
    UInt8 AvmObjOffset;
};

// src: GFx/GFx_DisplayObject.h:814 (DisplayObject)
class DisplayObject : public DisplayObjectBase
{
};

// src: GFx/GFx_InteractiveObject.h:180 (InteractiveObject)
class InteractiveObject : public DisplayObject
{
};

// src: GFx/GFx_DisplayList.h:36
class DisplayList
{
public:
    class DisplayEntry
    {
        DisplayObjectBase* pCharacter;
    public:
        unsigned TreeIndex;
        unsigned MaskTreeIndex;
        DisplayEntry() : pCharacter(NULL), TreeIndex(~0u), MaskTreeIndex(~0u) { }
        ~DisplayEntry() { }
    };
    Array<DisplayEntry> DisplayObjectArray;
    UPInt GetCount() const { return DisplayObjectArray.GetSize(); }
    void Clear(DisplayObjectBase* pob);
};

inline DisplayObject* DisplayObjectBase::CharToScriptableObject_Unsafe()
{
    return static_cast<DisplayObject*>(this);
}

// src: GFx/GFx_DisplayObjContainer.h:37
class DisplayObjContainer : public InteractiveObject
{
    char padToList[0xd8 - 0x70];
public:
    DisplayList mDisplayList;
    void ClearDisplayList()
    {
        mDisplayList.Clear(this);
        SetDirtyFlag();
    }
    DisplayObjectBase* GetChildAt(unsigned index) const;
    unsigned GetNumChildren() const { return (unsigned)mDisplayList.GetCount(); }
};

inline DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer_Unsafe()
{
    return static_cast<DisplayObjContainer*>(this);
}

// src: GFx/GFx_PlayerImpl.h:670 (load queue heads)
class MovieImpl
{
public:
    char pad0[0x20];
    LoadQueueEntry*   pLoadQueueHead;
    char pad1[0x2f90 - 0x28];
    LoadQueueEntryMT* pLoadQueueMTHead;
    void ShutdownTimersForMovieDef(MovieDefImpl* defimpl);
    void UnregisterFonts(MovieDefImpl* defimpl);
};

// src: GFx/GFx_Player.h:2145 (GCFlags)
class Movie
{
public:
    enum GCFlags
    {
        GCF_Full = 2
    };
};

}} // Scaleform::GFx

namespace Scaleform { namespace Render {

struct PointF
{
    float x;
    float y;
};

namespace Text {

class TextFormat;

// src: Render/Text/Text_Core.h:85 (FontHandle base)
class FontHandle
{
public:
    virtual ~FontHandle() { }
};

// src: Render/Text/Text_Core.h:526 (Allocator)
class Allocator
{
public:
    struct TextFormatVisitor
    {
        virtual ~TextFormatVisitor() { }
        virtual bool Visit(const TextFormat& tf) = 0;
    };
    void VisitTextFormatCache(TextFormatVisitor& visitor);
};

// src: Render/Text/Text_Core.h:137 (TextFormat, font handle access)
class TextFormat
{
public:
    FontHandle* GetFontHandle() const;
};

}}} // Scaleform::Render::Text

namespace Scaleform { namespace GFx {

class FontHandle;

// src: GFx/GFx_FontManager.h:33 (FontHandle, source movie def)
class FontHandle : public Render::Text::FontHandle
{
public:
    Ptr<MovieDef> pSourceMovieDef;
};

}} // Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

// src: GFx/AS3/AS3_GC.h:66 (RefCountBaseGC)
template<int Stat>
class RefCountBaseGC
{
    template<typename T> friend class SPtr;
    enum OperationGC { Operation_Release };
    enum Generation { Gen_NewBorn = 0, Gen_Young = 1, Gen_Old = 2, Gen_Max = Gen_Old };
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        void*   _pRCC;
        UPInt   pRCCRaw;
    };
    union
    {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union
    {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32 RefCount;
    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }
protected:
    virtual ~RefCountBaseGC() { }
    virtual void Finalize_GC() { }
    virtual void ForEachChild_GC() const = 0;
};

typedef RefCountBaseGC<StatMV_VM> GASRefCountBaseType;

// src: GFx/AS3/AS3_GC.h:1432 (GASRefCountBase)
class GASRefCountBase : public GASRefCountBaseType
{
public:
    GASRefCountBase() : GASRefCountBaseType() { }
};

// src: GFx/AS3/Abc/AS3_Abc_Type.h:134 (SPtr)
template<typename T>
class SPtr
{
public:
    typedef T ObjType;
    SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
    SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator = (const SPtr& other) { return Set(other); }
    SPtr& operator = (ObjType* p) { return SetPtr(p); }
    SPtr& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p) p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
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
    ObjType* operator -> () const { return pObject; }
    ObjType& operator * () const { return *pObject; }
    ObjType* GetPtr() const { return pObject; }
    operator ObjType*() const { return pObject; }
private:
    void AddRef() const
    {
        if (pObject) pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
    mutable ObjType* pObject;
};

class Traits;
class VMAbcFile;
class ASVM;
class MovieRoot;

namespace Abc {
// src: GFx/AS3/Abc/AS3_Abc_File.h (Abc::File, size from pDefImpl offset in AbcFileWithMovieDef)
class File
{
    char pad[0x170];
};
} // Abc

// src: GFx/AS3/AS3_Object.h:700 (Object, traits pointer)
class Object : public GASRefCountBase
{
    SPtr<Traits> pTraits;
    char padTo60[0x60 - 0x30];
public:
    const Traits& GetTraits() const;
    Traits& GetTraits();
};

namespace Instances {
namespace fl_events {

class Event;

// src: GFx/AS3/Obj/Events/AS3_Obj_Events_Event.h (Event)
class Event : public Object
{
};

// src: GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.h:103
class EventDispatcher : public Object
{
public:
    SPtr<Event> CreateEventObject(const ASString& type, bool bubbles = false, bool cancellable = false);
    bool Dispatch(Event* evtObj, GFx::DisplayObject* dispObject);
    void RemoveListenersForMovieDef(MovieDefImpl* defimpl);
};

} // fl_events

namespace fl_display {

class Loader;
class LoaderInfo;

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_DisplayObject.h (DisplayObject)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    GFx::DisplayObject* pDispObj;
};

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_InteractiveObject.h (InteractiveObject)
class InteractiveObject : public DisplayObject
{
};

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_DisplayObjectContainer.h:83
class DisplayObjectContainer : public InteractiveObject
{
public:
    GFx::DisplayObjContainer* GetDisplayObjContainer() const
    {
        return pDispObj->CharToDisplayObjContainer_Unsafe();
    }
};

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_Loader.h:101
class Loader : public DisplayObjectContainer
{
public:
    LoaderInfo* GetContentLoaderInfo() const;
    void ResetContent();
};

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_LoaderInfo.h:104
class LoaderInfo : public fl_events::EventDispatcher
{
public:
    GFx::DisplayObject* GetContentDispObj() const;
    void VerifyAppDomain();
};

} // fl_display
} // Instances

// src: GFx/AS3/AS3_MovieRoot.h:112 (LoadQueueEntry, loader at +0x28)
class LoadQueueEntry : public GFx::LoadQueueEntry
{
public:
    SPtr<Instances::fl_display::Loader> mLoader;
};

// src: GFx/AS3/AS3_VM.h:440 (VMFile, VMAbcFile file pointer at +0x98)
class VMFile
{
    char pad[0x98];
};

class VMAbcFile : public VMFile
{
    Ptr<Abc::File> File;
public:
    const Abc::File& GetAbcFile() const { return *File; }
};

// src: GFx/AS3/AS3_Traits.h:333 (Traits)
class Traits : public GASRefCountBase
{
public:
    virtual bool IsGlobal() const;
    virtual void* GetName() const;
    virtual void* GetQualifiedName() const;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
};

inline const Traits& Object::GetTraits() const { return *pTraits; }
inline Traits& Object::GetTraits() { return *pTraits; }

// src: GFx/AS3/AS3_GC.h:1278 (ASRefCountCollector, scheduled flags at +0xe0)
class ASRefCountCollector
{
public:
    enum
    {
        Collect_UpgradeGens = 0x4,
        Collect_Quick       = 0x8
    };
    char pad[0xe0];
    unsigned CollectionScheduledFlags;
    void ScheduleCollect(unsigned flags)
    {
        CollectionScheduledFlags = (flags | Collect_Quick);
        CollectionScheduledFlags &= ~Collect_UpgradeGens;
    }
};

// src: GFx/AS3/AS3_MovieRoot.h:270 (ASVM, GC pointer at +0x18)
class ASVM
{
    char pad[0x18];
public:
    ASRefCountCollector* pGC;
    class AbcFileWithMovieDef : public Abc::File
    {
    public:
        Ptr<MovieDefImpl> pDefImpl;
    };
    ASRefCountCollector& GetGC() const { return *pGC; }
};

// src: GFx/AS3/AS3_StringManager.h:49 (BuiltinType)
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_outputProgress,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
    AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_update,
    AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};

// src: GFx/GFx_ASString.h:884 (ASStringBuiltinManagerT)
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager*   pStringManager;
    const char**       pStaticStrings;
public:
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
    ASStringManager* GetStringManager() const { return pStringManager; }
};

// src: GFx/AS3/AS3_StringManager.h:156 (StringManager)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};

// src: GFx/AS3/AS3_AvmDisplayObj.h:48 (AvmDisplayObj)
class AvmDisplayObj : public GFx::AvmDisplayObjBase
{
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject*       pAS3RawPtr;
protected:
    GFx::DisplayObject* pDispObj;
    const char*         pClassName;
    void*               AppDomain;
    UInt8               Flags;
    char padTo48[0x48 - 0x31];
public:
    enum AS3ObjPtrType { Raw, Collectible };
    Instances::fl_display::DisplayObject* GetAS3Obj() const;
    void SetAS3ObjRaw(Instances::fl_display::DisplayObject* p);
    void SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p);
    void SwitchAS3ObjPtrType(AS3ObjPtrType t);
    void OnDetachFromTimeline();
    bool DoesAbcBelongTo(MovieDefImpl* defImpl);
};

inline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        UPInt v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}

inline void AvmDisplayObj::SetAS3ObjRaw(Instances::fl_display::DisplayObject* p)
{
    pAS3RawPtr = p;
    pAS3CollectiblePtr = NULL;
}

inline void AvmDisplayObj::SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p)
{
    pAS3CollectiblePtr = p;
    pAS3RawPtr = NULL;
}

inline void AvmDisplayObj::SwitchAS3ObjPtrType(AS3ObjPtrType t)
{
    if (t == Collectible)
        SetAS3ObjCollectible(GetAS3Obj());
    else
        SetAS3ObjRaw(GetAS3Obj());
}

inline void AvmDisplayObj::OnDetachFromTimeline()
{
    SwitchAS3ObjPtrType(Raw);
}

inline bool AvmDisplayObj::DoesAbcBelongTo(MovieDefImpl* defImpl)
{
    Instances::fl_display::DisplayObject* as3 = GetAS3Obj();
    if (as3)
    {
        const VMAbcFile* abc = as3->GetTraits().GetFilePtr();
        if (abc)
        {
            if (static_cast<const ASVM::AbcFileWithMovieDef&>(abc->GetAbcFile()).pDefImpl == defImpl)
            {
                return true;
            }
        }
    }
    return false;
}

// src: GFx/AS3/AS3_AvmDisplayObjContainer.h:29 (AvmDisplayObjContainer, container base at +0x48)
class AvmDisplayObjContainer : public AvmDisplayObj, public GFx::AvmDisplayObjContainerBase
{
public:
    virtual GFx::AvmDisplayObjContainerBase* ToAvmDispContainerBase() { return this; }
};

// src: GFx/AS3/AS3_AvmDisplayObj.h:267
inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* po)
{
    if (!po)
        return NULL;
    return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}

// src: GFx/AS3/AS3_AvmDisplayObjContainer.h:195
inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(GFx::DisplayObjContainer* po)
{
    if (!po)
        return NULL;
    return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}

// src: GFx/AS3/AS3_AvmStage.h:48 (Stage)
class Stage : public GFx::DisplayObjContainer
{
};

// src: GFx/AS3/AS3_MovieRoot.h:222 (MemoryContextImpl, TextAllocator at +0x28)
class MemoryContextImpl
{
    char pad[0x10];
public:
    MemoryHeap*                     Heap;
    Ptr<ASStringManager>            StringMgr;
    Ptr<ASRefCountCollector>        ASGC;
    Ptr<Render::Text::Allocator>    TextAllocator;
};

// src: GFx/AS3/AS3_MovieRoot.h:374 (EventChains)
class EventChains
{
public:
    typedef ArrayLH<WeakPtr<GFx::DisplayObject> > Chain;
    struct ChainHash
    {
        struct Node
        {
            int First;
            AutoPtr<Chain> Second;
        };
        struct Entry
        {
            SPInt NextInChain;
            Node Value;
            bool IsEmpty() const { return NextInChain == -2; }
        };
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };
        TableType* pTable;
        Entry& E(UPInt index) const
        {
            return *(((Entry*)(pTable + 1)) + index);
        }
        struct Iterator
        {
            const ChainHash* pHash;
            SPInt Index;
            Iterator() : pHash(NULL), Index(0) { }
            Iterator(const ChainHash* h, SPInt index) : pHash(h), Index(index) { }
            Node* operator -> () const { return &pHash->E(Index).Value; }
            void operator ++ ()
            {
                if (Index <= (SPInt)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((UPInt)Index <= pHash->pTable->SizeMask &&
                        pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }
            bool IsEnd() const
            {
                return (pHash == NULL) ||
                    (pHash->pTable == NULL) ||
                    (Index > (SPInt)pHash->pTable->SizeMask);
            }
            bool operator == (const Iterator& it) const
            {
                if (IsEnd() && it.IsEnd())
                {
                    return true;
                }
                else
                {
                    return (pHash == it.pHash) && (Index == it.Index);
                }
            }
            bool operator != (const Iterator& it) const { return !(*this == it); }
        };
        Iterator Begin()
        {
            if (pTable == 0)
                return Iterator(NULL, 0);
            UPInt i0 = 0;
            while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            {
                i0++;
            }
            return Iterator(this, i0);
        }
        Iterator End() { return Iterator(NULL, 0); }
    };
    ChainHash Chains;
};

#define GFX_MAX_MICE_SUPPORTED 1

// src: GFx/AS3/AS3_MovieRoot.h:411 (MovieRoot)
class MovieRoot
{
    char pad0[0x10];
public:
    GFx::MovieImpl* pMovieImpl;
    char pad1[0x40 - 0x18];
    Ptr<MemoryContextImpl> MemContext;
    AutoPtr<ASVM> pAVM;
    char pad2[0x150 - 0x58];
    EventChains mEventChains;
    Ptr<Stage> pStage;
    StringManager BuiltinsMgr;
    unsigned ASFramesToExecute;
    // src: GFx/AS3/AS3_MovieRoot.h:450 (MouseState)
    struct MouseState
    {
        ArrayLH<Ptr<GFx::InteractiveObject>, StatMV_ActionScript_Mem> RolloverStack;
        Ptr<GFx::InteractiveObject> LastMouseOverObj;
        struct DoubleClickInfo
        {
            UInt32 PrevClickTime;
            Render::PointF PrevPosition;
            DoubleClickInfo() : PrevClickTime(0) { }
        } DblClick[3];
    };
    MouseState mMouseState[GFX_MAX_MICE_SUPPORTED];
    GFx::MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    StringManager* GetStringManager() { return &BuiltinsMgr; }
    Stage* GetStage() const { return pStage; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }
    bool RemoveLoadedMovieDef(MovieDefImpl* defImpl);
    bool CancelMovieLoading(Instances::fl_display::Loader* ploader);
    void UnloadMovie(Instances::fl_display::Loader* ploader, bool stop, bool gc);
};

inline bool MovieRoot::CancelMovieLoading(Instances::fl_display::Loader* ploader)
{
    bool rv = false;

    GFx::LoadQueueEntryMT* plentry = pMovieImpl->pLoadQueueMTHead;
    while (plentry)
    {
        LoadQueueEntry* plqentry = static_cast<LoadQueueEntry*>(plentry->GetQueueEntry());
        if (plqentry->mLoader == ploader)
        {
            plqentry->Canceled = true;
            rv = true;
        }
        plentry = plentry->GetNext();
    }

    LoadQueueEntry* plqentry2 = static_cast<LoadQueueEntry*>(pMovieImpl->pLoadQueueHead);
    while (plqentry2)
    {
        if (plqentry2->mLoader == ploader)
        {
            plqentry2->Canceled = true;
            rv = true;
        }
        plqentry2 = static_cast<LoadQueueEntry*>(plqentry2->GetNext());
    }

    return rv;
}

// src: GFx/AS3/AS3_MovieRoot.cpp:4104
void MovieRoot::UnloadMovie(Instances::fl_display::Loader* ploader, bool stop, bool gc)
{
    SPtr<Instances::fl_display::LoaderInfo> loaderInfo = ploader->GetContentLoaderInfo();

    SPtr<GFx::DisplayObject> contentDisplayObj;

    if (loaderInfo)
    {
        contentDisplayObj = loaderInfo->GetContentDispObj();

        SPtr<Instances::fl_events::Event> evt = loaderInfo->CreateEventObject
            (GetStringManager()->CreateConstString("unload"), false, false);
        loaderInfo->Dispatch(evt.GetPtr(), loaderInfo->GetContentDispObj());

        loaderInfo->VerifyAppDomain();
    }

    ploader->ResetContent();

    CancelMovieLoading(ploader);

    GFx::DisplayObjContainer* doc = ploader->GetDisplayObjContainer();

    if (!contentDisplayObj && doc && doc->GetNumChildren() > 0)
    {
        contentDisplayObj = doc->GetChildAt(0)->CharToScriptableObject_Unsafe();
    }
    if (contentDisplayObj)
    {
        contentDisplayObj->OnEventUnload();
        contentDisplayObj->ForceShutdown();

        Ptr<MovieDefImpl> defimpl = contentDisplayObj->GetResourceMovieDef();

        if (defimpl)
        {
            bool removed = RemoveLoadedMovieDef(defimpl);
            if (stop)
            {
                if (removed)
                {
                    EventChains::ChainHash::Iterator iter = mEventChains.Chains.Begin();
                    for (; iter != mEventChains.Chains.End(); ++iter)
                    {
                        EventChains::Chain* chain = iter->Second.GetPtr();
                        if (chain)
                        {
                            for (UPInt i = 0; i < chain->GetSize(); )
                            {
                                Ptr<GFx::DisplayObject> dob = (*chain)[i];
                                if (dob)
                                {
                                    if (dob->GetResourceMovieDef() == defimpl)
                                    {
                                        chain->RemoveAt(i);
                                        continue;
                                    }
                                }
                                ++i;
                            }
                        }
                    }
                    Instances::fl_display::DisplayObject* as3obj = ToAvmDisplayObjContainer(GetStage())->GetAS3Obj();
                    if (as3obj != NULL)
                    {
                        as3obj->RemoveListenersForMovieDef(defimpl);
                    }

                    GetMovieImpl()->ShutdownTimersForMovieDef(defimpl);

                    GetMovieImpl()->UnregisterFonts(defimpl);

                    if (MemContext->TextAllocator)
                    {
                        struct TextFormatVisitor : public Render::Text::Allocator::TextFormatVisitor
                        {
                            MovieDefImpl* pDefImpl;
                            TextFormatVisitor(MovieDefImpl* md) : pDefImpl(md)
                            {
                                *reinterpret_cast<char**>(this) = &DAT_142eb3f90;
                            }
                            virtual bool Visit(const Render::Text::TextFormat& tf)
                            {
                                GFx::FontHandle* fh = static_cast<GFx::FontHandle*>(tf.GetFontHandle());
                                if (fh && fh->pSourceMovieDef == pDefImpl)
                                    return false;
                                return true;
                            }
                        } vis(defimpl);
                        MemContext->TextAllocator->VisitTextFormatCache(vis);
                    }

                    for (unsigned i = 0; i < GFX_MAX_MICE_SUPPORTED; ++i)
                    {
                        for (UPInt j = 0; j < mMouseState[i].RolloverStack.GetSize();)
                        {
                            Ptr<GFx::InteractiveObject> obj = mMouseState[i].RolloverStack[j];
                            if (obj && ToAvmDisplayObj(obj)->DoesAbcBelongTo(defimpl))
                            {
                                mMouseState[i].RolloverStack.RemoveAt(j);
                            }
                            else
                                ++j;
                        }

                        if (mMouseState[i].LastMouseOverObj)
                        {
                            if (ToAvmDisplayObj(mMouseState[i].LastMouseOverObj)->DoesAbcBelongTo(defimpl))
                                mMouseState[i].LastMouseOverObj = 0;
                        }
                    }
                }
            }
        }

        ToAvmDisplayObj(contentDisplayObj)->OnDetachFromTimeline();
        if (doc)
            doc->ClearDisplayList();
    }

    if (gc)
        GetAVM()->GetGC().ScheduleCollect(GFx::Movie::GCF_Full);
}

}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_1420da0c0
#pragma pop_macro("GFX_MAX_MICE_SUPPORTED")
