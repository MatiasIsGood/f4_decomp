// src/f4staging/f4blk_1421e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <wctype.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1421e60e0
namespace f4m_1421e60e0 {
void FUN_1421ae900();

void FUN_1421e60e0(void)
{
    FUN_1421ae900();
    return;
}
}   // namespace f4m_1421e60e0

// @f4 0x1421e61e0
namespace f4m_1421e61e0 {
void FUN_1421ae900();

void FUN_1421e61e0(void)
{
    FUN_1421ae900();
    return;
}
}   // namespace f4m_1421e61e0

// @f4 0x1421e61f0
namespace f4m_1421e61f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* FUN_1421e61f0(Object* apArg1)
{
    return apArg1->m20->m10;
}
}   // namespace f4m_1421e61f0

// @f4 0x1421e6200
namespace f4m_1421e6200 {
// src: PC_PDB_2019 0x1421e6200

namespace Scaleform {

template <int Tag>
class NewOverrideBase {};

namespace GFx {

class DisplayObject;

class ASString {
    const char* Data;
};

class CharacterHandle : public NewOverrideBase<322> {
    int RefCount;
    DisplayObject* pCharacter;
    ASString Name;
    ASString NamePath;
    ASString OriginalName;

public:
    ASString const& GetName() const;
};

ASString const& CharacterHandle::GetName() const {
    return Name;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e6200

// @f4 0x1421e6210
namespace f4m_1421e6210 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e6210
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
class AmpMovieObjectDesc : public RefCountBase<AmpMovieObjectDesc, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class EventId;
class AccelerometerEvent;
class GeolocationEvent;
class InteractiveObject;
class OrientationEvent : public Event
{
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    AddRef()
    {
        RefCount++;
    }
};
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASString;
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
public:
    ASStringNode*       GetNode() const    { return pNode; }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
};
inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}
template<class C>
class ASStringNodeHashFunc
{
};
typedef HashSetUncachedLH<ASStringNode*,
                           ASStringNodeHashFunc<ASStringNode*>,
                           ASStringNodeHashFunc<ASStringNode*>,
                           StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
    ASStringNodeHash StringSet;
    MemoryHeap*      pHeap;
    struct StringNodePage
    {
    };
    struct TextPage
    {
        struct Entry
        {
        };
    };
    ASStringNode*   pFreeStringNodes;
    StringNodePage* pStringNodePages;
    TextPage::Entry* pFreeTextBuffers;
    TextPage*       pTextBufferPages;
    ASStringNode    EmptyStringNode;
public:
    ASString   CreateEmptyString()
    {
        return ASString(GetEmptyStringNode());
    }
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode;  }
};
}}
namespace Scaleform {
namespace GFx {
using Render::PointF;
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class   MemoryContext;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class InputEventsQueueEntry;
class MouseState;
class ASMovieRootBase;
class Value : public ListNode<Value>
{
    friend class MovieImpl;
};
class FunctionHandler : public RefCountBase<FunctionHandler, Stat_Default_Mem>
{
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum SetVarType
    {
        SV_Normal,
        SV_Sticky,
        SV_Permanent
    };
    enum SetArrayType
    {
        SA_Int,
        SA_Double,
        SA_Float,
        SA_String,
        SA_StringW,
        SA_Value
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class DisplayObject;
class DisplayObjContainer;
struct ProcessFocusKeyInfo;
class AppLifecycleEvent;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
    virtual void SetMovie(MovieImpl* pmovie);
    virtual void        AdvanceFrame(bool nextFrame) =0;
    virtual void        ChangeMouseCursorType(unsigned mouseIdx, unsigned newCursorType) =0;
    virtual bool        CheckAvm() =0;
    virtual void        ClearDisplayList() =0;
    virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* pheap, MovieDefImpl *pdefImpl, bool importFlag = false) =0;
    virtual void        DoActions() =0;
    virtual InteractiveObject* FindTarget(const ASString& path) const =0;
    virtual void        ForceCollect(unsigned gcFlags) =0;
    virtual void        ForceEmergencyCollect() =0;
    virtual void        SuspendGC(bool suspend) = 0;
    virtual void        ScheduleGC(unsigned gcFlags) = 0;
    virtual void        GenerateMouseEvents(unsigned mouseIndex) =0;
    virtual void        GenerateTouchEvents(unsigned ) ;
    virtual void        GenerateGestureEvents(InteractiveObject* ,
                                              unsigned ,
                                              const PointF& ,
                                              const PointF& ,
                                              const PointF& ,
                                              float ,
                                              unsigned ) ;
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj = 0) const =0;
    virtual bool        Init(MovieDefImpl* pmovieDef) =0;
    virtual void        NotifyMouseEvent(const InputEventsQueueEntry* qe,
                                         const MouseState& ms, int mi) =0;
    virtual void        NotifyOnResize() =0;
    virtual void        NotifyQueueSetFocus(InteractiveObject* ch, unsigned controllerIdx, FocusMovedType fmt) =0;
    virtual void        NotifyTransferFocus(InteractiveObject* curFocused,
                                            InteractiveObject* pNewFocus,
                                            unsigned controllerIdx) =0;
    virtual bool        NotifyOnFocusChange(InteractiveObject* curFocused,
                                            InteractiveObject* toBeFocused,
                                            unsigned controllerIdx,
                                            FocusMovedType fmt,
                                            ProcessFocusKeyInfo* pfocusKeyInfo = 0) =0;
    virtual void        NotifyGamePadAnalogEvent(const EventId* id) ;
	virtual void        NotifyStatusEvent(const EventId* id) ;
	virtual void        NotifyAccelerometerEvent(const EventId* id, int evtIdAvv) ;
	virtual void        NotifyGeolocationEvent(const EventId* id, int evtIdAvv) ;
    virtual void        OnMovieFocus(bool set) =0;
    virtual void        OnNextFrame() =0;
    virtual void        OnDeviceOrientationChanged(const OrientationEvent&) ;
    virtual void        OnAppLifecycleEvent(const AppLifecycleEvent&) ;
	virtual void		OnAccelerometerEvent(const AccelerometerEvent&) ;
	virtual void		OnGeolocationEvent(const GeolocationEvent&) ;
    virtual void        PrintObjectsReport(UInt32 flags = 0,
                                           Log* log = 0,
                                           const char* swfName = 0) ;
    virtual void        GetObjectsTree(Array<Ptr<AmpMovieObjectDesc> >* rootObjects, MemoryHeap* heap) ;
    virtual AmpMovieObjectDesc* GetDisplayObjectsTree(MemoryHeap* heap) const ;
    virtual void        ProcessLoadQueueEntry(GFx::LoadQueueEntry *pentry, LoadStates* pls) =0;
    virtual void        ProcessLoadVarsMT
        (GFx::LoadQueueEntry *pentry, LoadStates* pls,
        const String& data, UPInt fileLen, bool succeeded) =0;
    virtual void        ProcessLoadBinaryMT
        (GFx::LoadQueueEntry *pentry, LoadStates* pls,
        const ArrayPOD<UByte>& data, UPInt fileLen, bool succeeded) ;
    virtual void        RegisterAuxASClasses() =0;
    virtual void        ResolveStickyVariables(InteractiveObject *pcharacter) =0;
    virtual void        SetExternalInterfaceRetVal(const GFx::Value&) =0;
    virtual void        SetMemoryParams(unsigned frameBetweenCollections, unsigned maxRootCount) =0;
    virtual void        Shutdown() =0;
    virtual void        CreateString(GFx::Value* pvalue, const char* pstring) = 0;
    virtual void        CreateStringW(GFx::Value* pvalue, const wchar_t* pstring) = 0;
    virtual void        CreateObject(GFx::Value* pvalue, const char* className = 0,
                                     const GFx::Value* pargs = 0, unsigned nargs = 0) = 0;
    virtual void        CreateArray(GFx::Value* pvalue) = 0;
    virtual void        CreateFunction(GFx::Value* pvalue, GFx::FunctionHandler* pfc,
                                     void* puserData = 0) = 0;
    virtual bool        SetVariable(const char* ppathToVar, const GFx::Value& value, Movie::SetVarType setType = Movie::SV_Sticky) =0;
    virtual bool        GetVariable(GFx::Value *pval, const char* ppathToVar) const =0;
    virtual bool        SetVariableArray(Movie::SetArrayType type, const char* ppathToVar,
                                         unsigned index, const void* pdata, unsigned count, Movie::SetVarType setType = Movie::SV_Sticky) =0;
    virtual bool        SetVariableArraySize(const char* ppathToVar, unsigned count, Movie::SetVarType setType = Movie::SV_Sticky) =0;
    virtual unsigned    GetVariableArraySize(const char* ppathToVar) =0;
    virtual bool        GetVariableArray(Movie::SetArrayType type, const char* ppathToVar,
                                         unsigned index, void* pdata, unsigned count) =0;
    virtual bool        IsAvailable(const char* ppathToVar) const =0;
    virtual bool        Invoke(const char* ppathToMethod, GFx::Value *presult, const GFx::Value* pargs, unsigned numArgs) =0;
    virtual bool        Invoke(const char* ppathToMethod, GFx::Value *presult, const char* pargFmt, ...) =0;
    virtual bool        InvokeArgs(const char* ppathToMethod, GFx::Value *presult, const char* pargFmt, va_list args) =0;
    virtual MemoryContext* GetMemoryContext() const = 0;
    virtual ASStringManager* GetStringManager() const = 0;
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
public:
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
    int                         RefCount;
    DisplayObject*              pCharacter;
    ASString                    Name;
public:
    const ASString&             GetName() const         { return Name; }
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    CharacterHandle*        CreateCharacterHandle() const;
public:
    inline CharacterHandle* GetCharacterHandle() const
    {
        if (!pNameHandle)
            return CreateCharacterHandle();
        return pNameHandle;
    }
    ASString                GetName() const;
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    ASStringManager*        GetStringManager() { return pASMovieRoot->GetStringManager(); }
};
}}
namespace Scaleform { namespace GFx {
ASString DisplayObject::GetName() const
{
    CharacterHandle* pnameHandle = GetCharacterHandle();
    if (pnameHandle)
        return pnameHandle->GetName();
    return GetMovieImpl()->GetStringManager()->CreateEmptyString();
}
}}
}   // namespace f4m_1421e6210

// @f4 0x1421e6280
namespace f4m_1421e6280 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    long RefCount;              // 0x18
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ASString(const ASString& src) throw() : pNode(src.pNode) { ++pNode->RefCount; }
    ASStringNode* pNode;
};

struct StringManager
{
    char pad00[0x40];
    ASStringNode EmptyStringNode;   // 0x40
};

class MovieImpl
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual StringManager* GetStringManager();
};

struct ASRootImpl
{
    char pad00[0x18];
    MovieImpl* pMovie;          // 0x18
};

struct ASRoot
{
    char pad00[0x10];
    ASRootImpl* pImpl;          // 0x10
};

class CharacterHandle
{
public:
    char pad00[0x10];
    ASString Name;              // 0x10
    char pad18[8];
    ASString OriginalName;      // 0x20
};

class DisplayObjectBase
{
public:
    virtual void Slot0();
    char pad08[0x20 - 8];
    ASRoot* pRoot;              // 0x20
};

class DisplayObject : public DisplayObjectBase
{
public:
    ASString GetOriginalName() const;
protected:
    CharacterHandle* CreateCharacterHandle() const;
    char pad28[0x70 - 0x28];
    CharacterHandle* pNameHandle;   // 0x70
};

// src: PC_PDB_2019 0x1421e6280
ASString DisplayObject::GetOriginalName() const
{
    CharacterHandle* h = pNameHandle ? pNameHandle : CreateCharacterHandle();
    if (h)
        return h->OriginalName;
    h = pNameHandle ? pNameHandle : CreateCharacterHandle();
    if (h)
        return h->Name;
    return ASString(&pRoot->pImpl->pMovie->GetStringManager()->EmptyStringNode);
}

}}
}   // namespace f4m_1421e6280

// @f4 0x1421e6310
namespace f4m_1421e6310 {
namespace Scaleform {
namespace Render {
template <class T>
class Point {
public:
    Point() : x(0), y(0) {}
    Point(T x, T y) : x(x), y(y) {}
    Point(const Point& other) : x(other.x), y(other.y) {}

    T x;
    T y;
};
}

namespace GFx {
class DisplayObjectBase {
public:
    virtual Render::Point<float> GetProjectionCenter() const;

private:
    struct PerspectiveData {
        double FieldOfView;
        double FocalLength;
        Render::Point<float> ProjectionCenter;
    };

    unsigned char displayObjectData[0x50];
    PerspectiveData* pPerspectiveData;
};

// src: PC_PDB_2019 0x1421e6310
Render::Point<float> DisplayObjectBase::GetProjectionCenter() const
{
    return pPerspectiveData ? pPerspectiveData->ProjectionCenter : Render::Point<float>();
}
}
}
}   // namespace f4m_1421e6310

// @f4 0x1421e6360
namespace f4m_1421e6360 {
namespace Scaleform {
namespace Render {

template <class T> class Matrix4x4;

class TreeNode
{
public:
    bool GetProjectionMatrix3D(Matrix4x4<float>* m) const;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>* m, bool bInherit) const;

    char pad08[0x38 - 8];
    DisplayObjectBase* pParentChar;     // 0x38
    char pad40[0x48 - 0x40];
    Render::TreeNode* pRenNode;         // 0x48
};

// src: PC_PDB_2019 0x1421e6360
bool DisplayObjectBase::GetProjectionMatrix3D(Render::Matrix4x4<float>* m, bool bInherit) const
{
    if (pRenNode && pRenNode->GetProjectionMatrix3D(m))
        return true;
    if (!bInherit)
        return false;
    DisplayObjectBase* parent = pParentChar;
    if (!parent)
        return false;
    return parent->GetProjectionMatrix3D(m, bInherit);
}

}
}
}   // namespace f4m_1421e6360

// @f4 0x1421e63f0
namespace f4m_1421e63f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x2fe0];
    unsigned char m2fe0; // +0x2fe0
};


void* FUN_1421e63f0(Object* apArg1)
{
    return &apArg1->m20->m10->m2fe0;
}
}   // namespace f4m_1421e63f0

// @f4 0x1421e6400
namespace f4m_1421e6400 {
namespace Scaleform {
namespace Render {

struct ContextImplEntry {
    void* entryVtable;
    uint64_t refCount;
};

struct TreeNode : ContextImplEntry {
    void SetVisible(bool visible);
};

}

namespace GFx {

struct ResourceId {
    uint64_t value;
};

struct ASMovieRootBase {
    char pad00[0x10];
    uint8_t* renderData;
};

struct DisplayObjectBase {
    char pad00[0x20];
    ASMovieRootBase* pASRoot;
    ResourceId Id;
    int Depth;
    uint32_t CreateFrame;
    char pad38[0x10];
    Render::TreeNode* pRenNode;
    char pad50[0x18];
    uint16_t ClipDepth;
    uint16_t Flags;

    Render::TreeNode* GetRenderNode() const;
};

}
}

extern "C" void FUN_142141350(Scaleform::Render::ContextImplEntry* entry);
extern "C" void FUN_1421cfb40(Scaleform::Render::TreeNode* node, bool visible);

// src: PC_PDB_2019 0x1421e6400
Scaleform::Render::TreeNode* Scaleform::GFx::DisplayObjectBase::GetRenderNode() const
{
    DisplayObjectBase* self = const_cast<DisplayObjectBase*>(this);

    if (self->pRenNode == 0) {
        Scaleform::Render::TreeNode* temporary;
        uint8_t* argument = self->pASRoot->renderData + 0x2fe0;
        Scaleform::Render::TreeNode** holder =
            ((Scaleform::Render::TreeNode** (__cdecl *)(const Scaleform::GFx::DisplayObjectBase*, Scaleform::Render::TreeNode**, uint8_t*))(*(void***)this)[1])(
                this, &temporary, argument);

        Scaleform::Render::TreeNode* incoming = holder[0];
        if (incoming)
            ++incoming->refCount;

        Scaleform::Render::ContextImplEntry* oldNode = self->pRenNode;
        if (oldNode) {
            if (--oldNode->refCount == 0)
                FUN_142141350(oldNode);
        }

        self->pRenNode = holder[0];

        Scaleform::Render::ContextImplEntry* tempNode = temporary;
        if (tempNode) {
            if (--tempNode->refCount == 0)
                FUN_142141350(tempNode);
        }

        FUN_1421cfb40(self->pRenNode, ((self->Flags >> 14) & 1) != 0);
    }

    return self->pRenNode;
}
}   // namespace f4m_1421e6400

// @f4 0x1421e64f0
namespace f4m_1421e64f0 {
extern void FUN_142141350(uint64_t);
extern uint64_t FUN_1421cdfa0(uint64_t);
extern uint64_t FUN_1421e6400(void);

uint64_t FUN_1421e64f0(void)
{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  value2 = FUN_1421e6400();
  if (value2 != 0) {
    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;
  }
  value3 = FUN_1421cdfa0((uint64_t)(value2));
  if (value2 != 0) {
    value1 = (int64_t *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_142141350((uint64_t)(value2));
    }
  }
  return value3;
}
}   // namespace f4m_1421e64f0

// @f4 0x1421e6540
namespace f4m_1421e6540 {
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    virtual double GetRotation() const;
};

// src: PC_PDB_2019 0x1421e6540
double DisplayObjectBase::GetRotation() const
{
    GeomDataType data;
    return GetGeomData(data).Rotation;
}
}
}
}   // namespace f4m_1421e6540

// @f4 0x1421e65b0
namespace f4m_1421e65b0 {
extern void FUN_1421ce010(uint64_t, uint64_t);
extern uint64_t FUN_1421e6400(void);

uint64_t FUN_1421e65b0(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = FUN_1421e6400();
  FUN_1421ce010((uint64_t)(value1), (uint64_t)(argument2));
  return argument2;
}
}   // namespace f4m_1421e65b0

// @f4 0x1421e65e0
namespace f4m_1421e65e0 {
// src: PC_PDB_2019 0x1421e65e0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, virtual slots, flag values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        template <class T>
        class Matrix2x4;
    }

    namespace GFx
    {
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (slots 0-1)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        // src: PDB 1.10.155 (base, slot ActsAsButton)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual bool ActsAsButton() const = 0;
        };

        class DisplayObjectBase;
        class InteractiveObject;
        class Sprite;

        // src: PDB 1.10.155 (slot DefPointTestLocal)
        class CharacterDef
        {
        public:
            virtual ~CharacterDef();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual bool DefPointTestLocal(const Render::Point<float>& point, bool useShape,
                                           const DisplayObjectBase* instance) const;
        };

        // src: PDB 1.10.155 (members, Mask_Sprite, slots, GetVisible, TransformPointToLocal, GetParent, IsSprite,
        // HasAvmObject, GetAvmObjImpl, CharToSprite_Unsafe, GetTopMostMouseEntityDef)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_Sprite = 0x400
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual bool GetVisible() const;

            void TransformPointToLocal(Render::Point<float>* local, const Render::Point<float>& global, bool flag = true,
                                       const Render::Matrix2x4<float>* matrix = 0) const;

            InteractiveObject* GetParent() const { return pParent; }
            bool IsSprite() const { return (Flags & Mask_Sprite) != 0; }
            bool HasAvmObject() const { return AvmObjOffset != 0; }

            // the AVM part lives AvmObjOffset four-byte words into the object
            // forced inline, as the library declares it
            __forceinline const AvmDisplayObjBase* GetAvmObjImpl() const
            {
                return reinterpret_cast<const AvmDisplayObjBase*>(reinterpret_cast<const unsigned int*>(this) +
                                                                  AvmObjOffset);
            }

            Sprite* CharToSprite_Unsafe();

            InteractiveObject* GetTopMostMouseEntityDef(CharacterDef* pdef, const Render::Point<float>& pt, bool testAll,
                                                        const InteractiveObject* ignoreMC);

            uint8_t unknown008[0x30];
            union
            {
                InteractiveObject* pParent;
                uint8_t unknown038[0x8];
            };
            uint8_t unknown040[0x28];
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, GetAvmIntObj, ActsAsButton)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            // GetAvmIntObj and ActsAsButton: forced inline, as the library declares them
            __forceinline const AvmInteractiveObjBase* GetAvmIntObj() const
            {
                return const_cast<AvmDisplayObjBase*>(GetAvmObjImpl())->ToAvmInteractiveObjBase();
            }

            __forceinline bool ActsAsButton() const
            {
                if (HasAvmObject())
                {
                    return GetAvmIntObj()->ActsAsButton();
                }
                return false;
            }

        };

        // src: PDB 1.10.155 (base, slot GetHitAreaHolder)
        class Sprite : public InteractiveObject
        {
        public:
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual void unknownVirtual338();
            virtual void unknownVirtual340();
            virtual void unknownVirtual348();
            virtual void unknownVirtual350();
            virtual void unknownVirtual358();
            virtual void unknownVirtual360();
            virtual void unknownVirtual368();
            virtual void unknownVirtual370();
            virtual void unknownVirtual378();
            virtual void unknownVirtual380();
            virtual void unknownVirtual388();
            virtual void unknownVirtual390();
            virtual void unknownVirtual398();
            virtual void unknownVirtual3a0();
            virtual void unknownVirtual3a8();
            virtual void unknownVirtual3b0();
            virtual void unknownVirtual3b8();
            virtual void unknownVirtual3c0();
            virtual Sprite* GetHitAreaHolder() const;
        };

        // forced inline, as the library declares it
        __forceinline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        // the innermost parent sprite under the point that takes mouse input, skipping ignoreMC
        InteractiveObject* DisplayObjectBase::GetTopMostMouseEntityDef(CharacterDef* pdef, const Render::Point<float>& pt,
                                                                       bool testAll, const InteractiveObject* ignoreMC)
        {
            if (!GetVisible())
            {
                return 0;
            }

            Render::Point<float> p;
            TransformPointToLocal(&p, pt);

            if (ClipDepth == 0 && pdef->DefPointTestLocal(p, true, this))
            {
                InteractiveObject* parent = GetParent();
                while (parent && parent->IsSprite())
                {
                    Sprite* sprite = parent->CharToSprite_Unsafe();
                    if (testAll || parent->ActsAsButton() ||
                        (sprite->GetHitAreaHolder() && sprite->GetHitAreaHolder()->ActsAsButton()))
                    {
                        if (!ignoreMC || ignoreMC != parent)
                        {
                            return parent;
                        }
                    }
                    parent = parent->GetParent();
                }
            }
            return 0;
        }
    }
}
}   // namespace f4m_1421e65e0

// @f4 0x1421e6720
namespace f4m_1421e6720 {
namespace Scaleform
{
namespace GFx
{
class MovieDefImpl
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual unsigned int GetVersion() const;
};

class DisplayObjectBase
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual MovieDefImpl* GetResourceMovieDef() const;

    unsigned int GetVersion() const;
};

// src: PC_PDB_2019 0x1421e6720
unsigned int DisplayObjectBase::GetVersion() const
{
    return GetResourceMovieDef()->GetVersion();
}
}
}
}   // namespace f4m_1421e6720

// @f4 0x1421e6740
namespace f4m_1421e6740 {
// src: PC_PDB_2019 0x1421e6740

namespace Scaleform {
namespace Render {

template <class T>
struct Matrix3x4 {
    T e[12];
};

} // namespace Render

namespace GFx {

struct PerspectiveDataType {
    unsigned char reserved[0x20];
    unsigned int matrix[12];
};

struct OwnerRecord {
    unsigned char reserved[0x0a];
    unsigned short Word;
};

struct OwnerTable {
    unsigned char reserved[0x28];
    OwnerRecord* owners[1];
};

struct RenderNodePage {
    unsigned char reserved0[0x20];
    OwnerTable* table;
    unsigned char reserved1[0x18];
    unsigned char nodes[1];
};

struct DisplayObjectBase {
    virtual void reservedSlot0() = 0;
    virtual void reservedSlot1() = 0;
    virtual void reservedSlot2() = 0;
    virtual void reservedSlot3() = 0;
    virtual void reservedSlot4() = 0;
    virtual void reservedSlot5() = 0;
    virtual void reservedSlot6() = 0;
    virtual void reservedSlot7() = 0;
    virtual void reservedSlot8() = 0;

    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>* m, bool bInherit) const;

    unsigned char reservedVptr[0x30];
    DisplayObjectBase* pParentChar;
    unsigned char reservedAfterParent[8];
    void* pRenNode;
    unsigned char reservedAfterNode[8];
    PerspectiveDataType* pPerspectiveData;
    unsigned char tail[0x10];
};

static inline OwnerRecord* FindOwner(void* node)
{
    RenderNodePage* page = (RenderNodePage*)((uintptr_t)node & ~(uintptr_t)0xfff);
    intptr_t offset = (intptr_t)node - (intptr_t)page - 0x38;
    return page->table->owners[(unsigned int)(offset / 56)];
}

bool DisplayObjectBase::GetViewMatrix3D(Render::Matrix3x4<float>* m, bool bInherit) const
{
    if (pRenNode)
    {
        OwnerRecord* owner = FindOwner(pRenNode);
        unsigned char kind = (unsigned char)(owner->Word >> 11);
        if (kind & 1u)
        {
            unsigned int* dst = (unsigned int*)m;
            const unsigned int* src = pPerspectiveData->matrix;
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
            dst[6] = src[6];
            dst[7] = src[7];
            dst[8] = src[8];
            dst[9] = src[9];
            dst[10] = src[10];
            dst[11] = src[11];
            return true;
        }
    }
    if (!bInherit)
        return false;
    if (!pParentChar)
        return false;
    return pParentChar->GetViewMatrix3D(m, bInherit);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e6740

// @f4 0x1421e6810
namespace f4m_1421e6810 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
};


void* FUN_1421e6810(Object* apArg1)
{
    return &apArg1->mf0;
}
}   // namespace f4m_1421e6810

// @f4 0x1421e68f0
namespace f4m_1421e68f0 {
namespace Scaleform {
namespace GFx {

class InteractiveObject; // forward

// src: PC_PDB_2019 0x1421e68f0
class DisplayObjectBase {
public:
    char pad00[0x38];
    InteractiveObject* pParent; // 0x38
    char pad40[8];
    void* pRenNode; // 0x48: Scaleform::Ptr<Scaleform::Render::TreeNode>
};

} // namespace GFx

namespace Render {

class TreeNode; // forward

class Cxform {
public:
    float M[2][4]; // 32 bytes
};

} // namespace Render
} // namespace Scaleform

extern "C" unsigned char DAT_14386c780[]; // Scaleform::Render::Cxform::Identity (32 bytes)

// Scaleform::Render::Cxform::Prepend
void FUN_1421adca0(Scaleform::Render::Cxform* thisptr, const Scaleform::Render::Cxform* other);

// The transform stored for a render tree node, found through its page table. // src: reasoned
inline const Scaleform::Render::Cxform* GetNodeCxform(Scaleform::Render::TreeNode* pNode) {
    uintptr_t pageBase = reinterpret_cast<uintptr_t>(pNode) & 0xFFFFFFFFFFFFF000ULL;
    void** pages = *reinterpret_cast<void***>(pageBase + 0x20);
    __int64 offset = reinterpret_cast<__int64>(pNode) - static_cast<__int64>(pageBase) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    return reinterpret_cast<const Scaleform::Render::Cxform*>(
        reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(pages) + 0x28)[index] + 0x50);
}

// Scaleform::GFx::DisplayObjectBase::GetWorldCxform // src: PC_PDB_2019 0x1421e68f0
void GetWorldCxform(Scaleform::GFx::DisplayObjectBase* thisptr, Scaleform::Render::Cxform* pcxform) {
    Scaleform::GFx::InteractiveObject* pParent = thisptr->pParent;
    Scaleform::Render::TreeNode* pRenNode;
    const Scaleform::Render::Cxform* pCxform;
    if (pParent != nullptr) {
        GetWorldCxform(reinterpret_cast<Scaleform::GFx::DisplayObjectBase*>(pParent), pcxform);
        pRenNode = static_cast<Scaleform::Render::TreeNode*>(thisptr->pRenNode);
        if (pRenNode != nullptr)
            pCxform = GetNodeCxform(pRenNode);
        else
            pCxform = reinterpret_cast<const Scaleform::Render::Cxform*>(DAT_14386c780);
        FUN_1421adca0(pcxform, pCxform);
    } else {
        pRenNode = static_cast<Scaleform::Render::TreeNode*>(thisptr->pRenNode);
        if (pRenNode != nullptr)
            pCxform = GetNodeCxform(pRenNode);
        else
            pCxform = reinterpret_cast<const Scaleform::Render::Cxform*>(DAT_14386c780);
        *reinterpret_cast<__m128*>(&pcxform->M[0][0]) = *reinterpret_cast<const __m128*>(&pCxform->M[0][0]);
        *reinterpret_cast<__m128*>(&pcxform->M[1][0]) = *reinterpret_cast<const __m128*>(&pCxform->M[1][0]);
    }
}
}   // namespace f4m_1421e68f0

// @f4 0x1421e69f0
namespace f4m_1421e69f0 {
// src: PC_PDB_2019 0x1421e69f0
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4Data { public: T M[3][4]; };
template <class T> class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    void Prepend(const Matrix3x4& m);
};
}
namespace GFx {

class DisplayObjectBase
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const; // slot 4 (+0x20)
    char pad08[0x30];
    DisplayObjectBase* pParent; // +0x38

    void GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const;
};

void DisplayObjectBase::GetWorldMatrix3D(Render::Matrix3x4<float>* pmat) const
{
    if (pParent)
    {
        pParent->GetWorldMatrix3D(pmat);
        pmat->Prepend(GetMatrix3D());
    }
    else
    {
        *pmat = GetMatrix3D();
    }
}

}
}
}   // namespace f4m_1421e69f0

// @f4 0x1421e6a90
namespace f4m_1421e6a90 {
// src: PC_PDB_2019 0x1421e6a90
// Scaleform/GFx/GFx_DisplayObject.cpp: the world matrix is the parent's world matrix with
// this object's local matrix prepended.

namespace Scaleform
{
namespace Render
{
    template <typename T>
    class Matrix2x4Data
    {
    public:
        T M[2][4];
    };

    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4& operator=(const Matrix2x4& m)
        {
            this->M[0][0] = m.M[0][0]; this->M[0][1] = m.M[0][1]; this->M[0][2] = m.M[0][2]; this->M[0][3] = m.M[0][3];
            this->M[1][0] = m.M[1][0]; this->M[1][1] = m.M[1][1]; this->M[1][2] = m.M[1][2]; this->M[1][3] = m.M[1][3];
            return *this;
        }

        Matrix2x4& Prepend(const Matrix2x4& m);
    };
}

namespace GFx
{
    typedef Render::Matrix2x4<float> Matrix;

    class InteractiveObject;

    class DisplayObjectBase
    {
    public:
        virtual ~DisplayObjectBase();
        virtual void SetMatrix(const Matrix& m);
        virtual const Matrix& GetMatrix() const;

        InteractiveObject* GetParent() const { return pParent; }
        void GetWorldMatrix(Matrix* pmat) const;

        void* pWeakProxy;                // 0x08
        int RefCount;                    // 0x10
        void* pLog;                      // 0x18
        void* pASRoot;                   // 0x20
        unsigned int Id;                 // 0x28
        int Depth;                       // 0x2c
        unsigned int CreateFrame;        // 0x30
        InteractiveObject* pParent;      // 0x38
    };

    class InteractiveObject : public DisplayObjectBase
    {
    };

    void DisplayObjectBase::GetWorldMatrix(Matrix* pmat) const
    {
        InteractiveObject* pparent = GetParent();
        if (pparent)
        {
            pparent->GetWorldMatrix(pmat);
            pmat->Prepend(GetMatrix());
        }
        else
        {
            *pmat = GetMatrix();
        }
    }
}
}
}   // namespace f4m_1421e6a90

// @f4 0x1421e6b10
namespace f4m_1421e6b10 {
namespace Scaleform { namespace GFx {

struct Matrix2F
{
    float Mat[2][4];
    Matrix2F()
    {
        Mat[0][0] = 1.0f; Mat[0][1] = 0.0f; Mat[0][2] = 0.0f; Mat[0][3] = 0.0f;
        Mat[1][0] = 0.0f; Mat[1][1] = 1.0f; Mat[1][2] = 0.0f; Mat[1][3] = 0.0f;
    }
};

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;                   // 0x00 (twips)
        double XScale, YScale;      // 0x08
        double Rotation;            // 0x18
        Matrix2F OrigMatrix;        // 0x20
        double Z;                   // 0x40
        double ZScale;              // 0x48
        double XRotation;           // 0x50
        double YRotation;           // 0x58

        GeomDataType()
        {
            X = 0; Y = 0;
            XScale = YScale = 100.0;
            Rotation = XRotation = YRotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
        }
    };

    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual double GetX() const;

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
};

// src: PC_PDB_2019 0x1421e6b10
double DisplayObjectBase::GetX() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).X * (1.0 / 20.0);
}

}}
}   // namespace f4m_1421e6b10

// @f4 0x1421e6b90
namespace f4m_1421e6b90 {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix2x4 {
public:
    T Rows[2][4];

    Matrix2x4() {
        SetIdentity();
    }

    void SetIdentity() {
        Rows[0][0] = 1.0f; Rows[0][1] = 0.0f; Rows[0][2] = 0.0f; Rows[0][3] = 0.0f;
        Rows[1][0] = 0.0f; Rows[1][1] = 1.0f; Rows[1][2] = 0.0f; Rows[1][3] = 0.0f;
    }
};

} // namespace Render

namespace GFx {

class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;

        GeomDataType() {
            X = 0;
            Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
            XRotation = YRotation = 0.0;
        }
    };

    virtual ~DisplayObjectBase();
    virtual double GetXRotation() const;

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421e6b90
double Scaleform::GFx::DisplayObjectBase::GetXRotation() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).XRotation;
}
}   // namespace f4m_1421e6b90

// @f4 0x1421e6c00
namespace f4m_1421e6c00 {
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    virtual double GetXScale() const;
};

// src: PC_PDB_2019 0x1421e6c00
double DisplayObjectBase::GetXScale() const
{
    GeomDataType data;
    return GetGeomData(data).XScale;
}
}
}
}   // namespace f4m_1421e6c00

// @f4 0x1421e6c70
namespace f4m_1421e6c70 {
namespace Scaleform {
namespace GFx {

extern __declspec(align(16)) const float DAT_142c68f30[4];
extern __declspec(align(16)) const float DAT_142c4c7e0[4];
extern const double DAT_142c68008;
extern __declspec(align(16)) const double DAT_142eb43a0[2];
extern const double DAT_142d46b20;

class DisplayObjectBase {
public:
    struct GeomDataType {
        int x;
        int y;
        double left;
        double top;
        double depth;
        __m128 matrix;
        __m128 color;
        __m128d bounds;
        __m128 padding;
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    // real name: Scaleform::GFx::DisplayObjectBase::GetY
    // src: PC_PDB_2019 0x1421e6c70
    virtual double FUN_1421e6c70() const;
};

double DisplayObjectBase::FUN_1421e6c70() const
{
    __m128 m = _mm_load_ps(DAT_142c68f30);
    __m128 c = _mm_load_ps(DAT_142c4c7e0);
    GeomDataType geomData;
    geomData.x = 0;
    geomData.y = 0;
    geomData.matrix = m;
    geomData.color = c;
    double v = DAT_142c68008;
    geomData.top = v;
    geomData.left = v;
    __m128 z = _mm_setzero_ps();
    _mm_store_sd(&geomData.depth, _mm_castps_pd(z));
    __m128d b = _mm_load_pd(DAT_142eb43a0);
    geomData.padding = z;
    geomData.bounds = b;
    return (double)GetGeomData(geomData).y * DAT_142d46b20;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e6c70

// @f4 0x1421e6cf0
namespace f4m_1421e6cf0 {
namespace Scaleform { namespace GFx {

struct Matrix2F
{
    float Mat[2][4];
    Matrix2F()
    {
        Mat[0][0] = 1.0f; Mat[0][1] = 0.0f; Mat[0][2] = 0.0f; Mat[0][3] = 0.0f;
        Mat[1][0] = 0.0f; Mat[1][1] = 1.0f; Mat[1][2] = 0.0f; Mat[1][3] = 0.0f;
    }
};

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;                   // 0x00 (twips)
        double XScale, YScale;      // 0x08
        double Rotation;            // 0x18
        Matrix2F OrigMatrix;        // 0x20
        double Z;                   // 0x40
        double ZScale;              // 0x48
        double XRotation;           // 0x50
        double YRotation;           // 0x58

        GeomDataType()
        {
            X = 0; Y = 0;
            XScale = YScale = 100.0;
            Rotation = XRotation = YRotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
        }
    };

    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual double GetYRotation() const;

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
};

// src: PC_PDB_2019 0x1421e6cf0
double DisplayObjectBase::GetYRotation() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).YRotation;
}

}}
}   // namespace f4m_1421e6cf0

// @f4 0x1421e6d60
namespace f4m_1421e6d60 {
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    virtual double GetYScale() const;
};

// src: PC_PDB_2019 0x1421e6d60
double DisplayObjectBase::GetYScale() const
{
    GeomDataType data;
    return GetGeomData(data).YScale;
}
}
}
}   // namespace f4m_1421e6d60

// @f4 0x1421e6dd0
namespace f4m_1421e6dd0 {
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X, Y;
        double XScale, YScale, Rotation;
        __m128 matrixRow0, matrixRow1;
        double Z, ZScale, XRotation, YRotation;

        GeomDataType()
            : matrixRow0(_mm_setr_ps(1, 0, 0, 0)), matrixRow1(_mm_setr_ps(0, 1, 0, 0))
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    GeomDataType& GetGeomData(GeomDataType& data) const;
    virtual double GetZ() const;
};

// src: PC_PDB_2019 0x1421e6dd0
double DisplayObjectBase::GetZ() const
{
    GeomDataType data;
    return GetGeomData(data).Z;
}
}
}
}   // namespace f4m_1421e6dd0

// @f4 0x1421e6e40
namespace f4m_1421e6e40 {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix2x4 {
public:
    T Rows[2][4];

    Matrix2x4() {
        SetIdentity();
    }

    void SetIdentity() {
        Rows[0][0] = 1.0f; Rows[0][1] = 0.0f; Rows[0][2] = 0.0f; Rows[0][3] = 0.0f;
        Rows[1][0] = 0.0f; Rows[1][1] = 1.0f; Rows[1][2] = 0.0f; Rows[1][3] = 0.0f;
    }
};

} // namespace Render

namespace GFx {

class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;

        GeomDataType() {
            X = 0;
            Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0.0;
            Z = 0.0;
            ZScale = 100.0;
            XRotation = YRotation = 0.0;
        }
    };

    virtual ~DisplayObjectBase();
    virtual double GetZScale() const;

    GeomDataType& GetGeomData(GeomDataType& geomData) const;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421e6e40
double Scaleform::GFx::DisplayObjectBase::GetZScale() const
{
    GeomDataType geomData;
    return GetGeomData(geomData).ZScale;
}
}   // namespace f4m_1421e6e40

// @f4 0x1421e6eb0
namespace f4m_1421e6eb0 {
struct Vec2_1421e6eb0 {
    float x;   
    float y;   
    uint32_t unk08; 
};

void FUN_1421e6ef0(void* self, float* out);

Vec2_1421e6eb0* FUN_1421e6eb0(void* self, Vec2_1421e6eb0* result)
{
    float tmp[2];
    FUN_1421e6ef0(self, tmp);
    result->unk08 = 0;
    result->x = tmp[0];
    result->y = tmp[1];
    return result;
}
}   // namespace f4m_1421e6eb0

// @f4 0x1421e6ef0
namespace f4m_1421e6ef0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e6ef0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
class Event : public Waitable, public AcquireInterface
{
};
}
namespace Scaleform {
class AmpStats : public RefCountBase<AmpStats, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RTHandle
{
};
template<class C>
class DisplayHandle : public RTHandle
{
};
class Entry
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum ScaleModeType
    {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder
    };
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
	Render::PointF GlobalToLocal(const Render::PointF &ptIn) const;
    void                        TransformPointToLocal(Render::PointF *p, const Render::PointF & pt,
                                                      bool bPtInParentSpace = true, const Matrix2F *mat = 0) const;
public:
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class MouseState
{
};
}}
namespace Scaleform { namespace Render {
class ScreenToWorld
{
public:
    void SetNormalizedScreenCoords(float nsx, float nsy) { Sx=nsx; Sy=-nsy; }
private:
    float Sx, Sy;
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    struct LevelInfo
    {
    };
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
public:
    void                        SetNormalizedScreenCoords(const Render::PointF &pt);
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<Render::TreeRoot>       pRenderRoot;
    MovieDisplayHandle          hDisplayRoot;
    Ptr<Render::TreeContainer>  pTopMostRoot;
    GFx::Viewport               mViewport;
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    float                       ViewOffsetX, ViewOffsetY;
    ScaleModeType               ViewScaleMode;
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
    Render::ScreenToWorld       ScreenToWorld;
};
inline     void MovieImpl::SetNormalizedScreenCoords(const Render::PointF &mousePos)
{
    float nsx = 2.f * ((mousePos.x - PixelsToTwips(ViewOffsetX)) / VisibleFrameRect.Width()) - 1.0f;
    float nsy = 2.f * ((mousePos.y - PixelsToTwips(ViewOffsetY)) / VisibleFrameRect.Height()) - 1.0f;
    ScreenToWorld.SetNormalizedScreenCoords(nsx, nsy);
}
}}
namespace Scaleform { namespace GFx {
Render::PointF DisplayObjectBase::GlobalToLocal(const Render::PointF &ptIn) const
{
    Render::PointF ptOut;
    MovieImpl *proot = GetMovieImpl();
    if (proot)
    {
        float wx = (ptIn.x - proot->ViewOffsetX) / proot->ViewScaleX;
        float wy = (ptIn.y - proot->ViewOffsetY) / proot->ViewScaleY;
        proot->SetNormalizedScreenCoords(Render::PointF(wx, wy));
        TransformPointToLocal(&ptOut, ptIn, false);
    }
    return ptOut;
}
}}
}   // namespace f4m_1421e6ef0
