// src/f4staging/f4blk_1420b0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1420b9a40
#pragma push_macro("SF_MAX_UPINT")
namespace f4m_1420b9a40 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:2786-2834 (MovieRoot::FindExtensionContexts, MovieRoot::NotifyStatusEvent)
// src: PC_PDB_2019 0x1420b9a40, 0x14209a680

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef long             SInt32;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef unsigned char    UInt8;
typedef unsigned char    UByte;
typedef signed char      SInt8;

#define SF_MAX_UPINT ((UPInt)-1)

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Atomic.h:166-171,699,713 (ExchangeAdd_NoSync, 4-byte form)
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef long T;
    typedef T* InterlockTPtr;
    inline static T ExchangeAdd_NoSync(T* p, T val) { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T         T;
    typedef typename Ops::T*        PT;
    union C2T_union { C c; T t; };
public:
    inline static C ExchangeAdd_NoSync(C* p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};

template<class T>
struct ListNode
{
};

class SysAllocPaged;
struct AllocInfo;

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MemoryHeap.h:84,389-414 (virtual order; Free is slot 12)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
    virtual ~MemoryHeap();
    virtual void        CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void        DestroyArena(UPInt arena) = 0;
    virtual bool        ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void        SetLimitHandler(LimitHandler* handler) = 0;
    virtual void        SetLimit(UPInt newLimit) = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h:107,151
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void        Free(void* p) { pGlobalHeap->Free(p); }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h:60,77-109,131-137,181-204
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32  RefCount;
        char    Data[1];

        void Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
        UPInt GetSize() const { return Size & ~(UPInt(1) << (sizeof(UPInt) * 8 - 1)); }
    };
    enum HeapType
    {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt       GetSize() const { return GetData()->GetSize(); }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_KeyCodes.h:172 (layout only)
class KeyModifiers
{
public:
    UInt8 States;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_AutoPtr.h:32
template<class T>
class AutoPtr
{
public:
    T&  operator*() const { return *pObject; }
    T*  operator->() const { return pObject; }
    T*  GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }
private:
    T*   pObject;
    bool Owner;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Array.h:33-46,78-198,455,575-591
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template<class T>
class ArrayLH
{
public:
    UPInt    GetSize() const { return Size; }
    T&       operator[](UPInt index) { return Data[index]; }
    const T& operator[](UPInt index) const { return Data[index]; }

    void Clear()
    {
        if (0 < (Policy.GetCapacity() >> 1))
        {
            if (Data)
            {
                Memory::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        Size = 0;
    }

    void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            Clear();
        }
        else
        {
            memmove(Data + index, Data + index + 1, (Size - 1 - index) * sizeof(T));
            --Size;
        }
    }

private:
    T*                 Data;
    UPInt              Size;
    ArrayDefaultPolicy Policy;
};

namespace GFx {

class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class MovieDefImpl;
class MovieImpl;
class MemoryContext;
class ASStringManager;
struct InputEventsQueueEntry;
struct MouseState;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.h:466-585 (fields only)
class EventId
{
public:
    UInt32 Id;
    UInt32 WcharCode;
    UInt32 KeyCode;
    union
    {
        UByte    AsciiCode;
        UInt8    ButtonId;
        unsigned TouchID;
    };
    UInt8        RollOverCnt;
    union
    {
        SInt8 ControllerIndex;
        SInt8 MouseIndex;
        SInt8 KeyboardIndex;
    };
    KeyModifiers KeysState;
    SInt8        MouseWheelDelta;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.h:762-774
class StatusEventId : public EventId
{
public:
    String* Code;
    String* Level;
    String* ExtensionId;
    String* ContextId;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51-100
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    UInt32           RefCount;
    UInt32           HashFlags;
    unsigned         Size;

    ASStringManager* GetManager() const { return pManager; }
    void             AddRef() { RefCount++; }
    void             Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
    bool IsNull() const;
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASString;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:130-241
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
    ASConstString(const ASConstString& other)
    : ASStringNodeHolder(other)
    {
    }
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->GetManager(); }
    bool IsEmpty() const { return pNode->Size == 0; }
    bool IsNull() const;
    bool operator == (const ASConstString& str) const { return pNode == str.pNode; }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:366-394
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};

inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:668,725,789-826
class ASStringManager
{
    char         pad_0[0x68];
    ASStringNode NullStringNode;
public:
    ASString      CreateString(const String& str)
    {
        return ASString(CreateStringNode(str.ToCStr(), str.GetSize()));
    }
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
};

inline
bool ASStringNode::IsNull() const
{
    return this == pManager->GetNullStringNode();
}

inline
bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:884-911
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager*   pStringManager;
    const char**       pStaticStrings;
public:
    ASString CreateString(const String& str) const { return pStringManager->CreateString(str); }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASMovieRootBase.h:41-192 (virtual list, in order)
class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void        SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame);
    virtual void        ChangeMouseCursorType(unsigned mouseIdx);
    virtual bool        CheckAvm();
    virtual void        ClearDisplayList();
    virtual void*       CreateMovieDefRootNode(void* pheap, MovieDefImpl* pdefImpl, bool importFlag);
    virtual void        DoActions();
    virtual InteractiveObject* FindTarget(const void* path) const;
    virtual void        ForceCollect(unsigned gcFlags);
    virtual void        ForceEmergencyCollect();
    virtual void        SuspendGC(bool suspend);
    virtual void        ScheduleGC(unsigned gcFlags);
    virtual void        GenerateMouseEvents(unsigned mouseIndex);
    virtual void        GenerateTouchEvents(unsigned mouseStateIndex);
    virtual void        GenerateGestureEvents(void* topmost, unsigned phase, const void* pos, const void* scale, float rotation, unsigned gestureMask);
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj) const;
    virtual bool        Init(MovieDefImpl* pmovieDef);
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe, const MouseState& ms, int mi);
    virtual void        NotifyOnResize();
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, unsigned fmt);
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused, InteractiveObject* pNewFocus, unsigned controllerIdx);
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused, InteractiveObject* toBeFocused, unsigned controllerIdx, unsigned fmt, void* pfocusKeyInfo);
    virtual void        NotifyGamePadAnalogEvent(const EventId* id);
    virtual void        NotifyStatusEvent(const EventId* id);
    virtual void        NotifyAccelerometerEvent(const EventId* id, int evtIdAvv);
    virtual void        NotifyGeolocationEvent(const EventId* id, int evtIdAvv);
    virtual void        OnMovieFocus(bool set);
    virtual void        OnNextFrame();
    virtual void        OnDeviceOrientationChanged(const void* orient);
    virtual void        OnAppLifecycleEvent(const void* evt);
    virtual void        OnAccelerometerEvent(const void* evt);
    virtual void        OnGeolocationEvent(const void* evt);
    virtual void        PrintObjectsReport(unsigned flags, void* log);
    virtual void        GetObjectsTree(void* rootObjects, void* heap);
    virtual void*       GetDisplayObjectsTree(void* heap) const;
    virtual void        ProcessLoadQueueEntry(void* pentry, void* pls);
    virtual void        ProcessLoadVarsMT(void* pentry, void* pls, const String& data, UPInt fileLen, bool succeeded);
    virtual void        ProcessLoadBinaryMT(void* pentry, void* pls, const void* data, UPInt fileLen, bool succeeded);
    virtual void        RegisterAuxASClasses();
    virtual void        ResolveStickyVariables(InteractiveObject* pcharacter);
    virtual void        SetExternalInterfaceRetVal(const void* val);
    virtual void        SetMemoryParams(unsigned frameBetweenCollections, unsigned maxRootCount);
    virtual void        Shutdown();
    virtual void        CreateString(void* pvalue, const char* pstring);
    virtual void        CreateStringW(void* pvalue, const wchar_t* pstring);
    virtual void        CreateObject(void* pvalue, const char* className, const void* pargs, unsigned nargs);
    virtual void        CreateArray(void* pvalue);
    virtual void        CreateFunction(void* pvalue, void* pfc, void* puserData);
    virtual bool        SetVariable(const char* ppathToVar, const char* value, unsigned setType);
    virtual bool        GetVariable(void* pval, const char* ppathToVar) const;
    virtual bool        SetVariableArray(void* pval, const char* ppathToVar, unsigned setType, const void* pargs, unsigned count);
    virtual bool        SetVariableArraySize(const char* ppathToVar, unsigned count, unsigned setType);
    virtual unsigned    GetVariableArraySize(const char* ppathToVar);
    virtual bool        GetVariableArray(void* pval, const char* ppathToVar, unsigned index, void* pdata, unsigned count);
    virtual bool        IsAvailable(const char* ppathToVar) const;
    virtual bool        Invoke(const char* ppathToMethod, void* presult, const char* pargFmt, unsigned numArgs);
    virtual bool        Invoke(const char* ppathToMethod, void* presult, const char* pargFmt, ...);
    virtual bool        InvokeArgs(const char* ppathToMethod, void* presult, const char* pargFmt, void* args);
    virtual MemoryContext* GetMemoryContext() const;
    virtual ASStringManager* GetStringManager() const;
    virtual void*       GetTextAllocator();

protected:
    int        RefCount;
    MovieImpl* pMovieImpl;
    void*      pASSupport;
    UByte      AVMVersion;
};

namespace AS3 {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_StringManager.h:49-152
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
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
    AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_StringManager.h:156-163
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
public:
    StringManager(ASStringManager* pstrMgr);
    ~StringManager() { }
};

namespace Instances {
namespace fl_events {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.h:103,202
class EventDispatcher
{
public:
    bool Dispatch(const GFx::EventId& evtId, GFx::DisplayObject* dispObject);
};

}
namespace fl_external {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/External/AS3_Obj_External_ExtensionContext.h:62
class ExtensionContext : public fl_events::EventDispatcher
{
public:
    char     pad_0[0x58];
    ASString ExtensionID;
    ASString ContextID;
};

}
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.h:411,616,676,805,808,951,953
class MovieRoot : public ASMovieRootBase
{
public:
    virtual void NotifyStatusEvent(const GFx::EventId* id);
    virtual void BroadcastGeolocationStatusEvent(const GFx::EventId* id);

    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.h:676
    StringManager* GetStringManager() { return &BuiltinsMgr; }

    UPInt FindExtensionContexts(const ASString& extensionID, const ASString& contextType);

private:
    char pad_28[0x160 - 0x28];
    StringManager BuiltinsMgr;
    char pad_378[0x498 - 0x378];
    AutoPtr<ArrayLH<Instances::fl_external::ExtensionContext*> > ExtensionContextArray;
};

// @f4-second-body 0x14209a680
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:2786
UPInt MovieRoot::FindExtensionContexts(const ASString& extensionID, const ASString& contextType)
{
    if (ExtensionContextArray)
    {
        for (SPInt i = ExtensionContextArray->GetSize() - 1; i >= 0; --i)
        {
            Instances::fl_external::ExtensionContext* pTempExtCtx = (*ExtensionContextArray)[i];
            if (pTempExtCtx == NULL)
            {
                ExtensionContextArray->RemoveAt(i);
                continue;
            }
            if (extensionID == pTempExtCtx->ExtensionID)
            {
                if ((contextType == pTempExtCtx->ContextID) || (contextType.IsEmpty() && pTempExtCtx->ContextID.IsNull()))
                    return i;
            }
        }
    }

    return SF_MAX_UPINT;
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:2810
void MovieRoot::NotifyStatusEvent(const GFx::EventId* id)
{
    const GFx::StatusEventId& seid = static_cast<const GFx::StatusEventId&>(*id);

    if (seid.ExtensionId == NULL)
        this->BroadcastGeolocationStatusEvent(id);
    else
    {
        ASString extensionId = GetStringManager()->CreateString(*seid.ExtensionId);
        ASString contextId = GetStringManager()->CreateString(*seid.ContextId);

        UPInt i = this->FindExtensionContexts(extensionId, contextId);
        if (i != SF_MAX_UPINT)
            (*ExtensionContextArray)[i]->Dispatch(*id, NULL);

        delete seid.ExtensionId;
        delete seid.ContextId;
    }

    delete seid.Code;
    delete seid.Level;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420b9a40
#pragma pop_macro("SF_MAX_UPINT")
