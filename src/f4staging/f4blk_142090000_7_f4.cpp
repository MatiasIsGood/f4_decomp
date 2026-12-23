// src/f4staging/f4blk_142090000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142097590
namespace f4m_142097590 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (preprocessed with Shipping x64 defines; GFX_AS2_SUPPORT,
//      GFX_AS_ENABLE_GFXVALUE_CLEANUP, GFX_SOUND_FMOD, SF_ENABLE_SOCKETS, and video addon off; 1 mouse, 1 keyboard)
// src: PC_PDB_2019 0x142097590 (Scaleform::GFx::AS3::Stage::ExecuteFrame0Events; AS3_AvmStage.cpp:268 uses
//      pas3Root->IncASFramesCnt(ToAvmDisplayObj(prootMovie)->CallCtor(false)); AS3_AvmStage.cpp:288
//      SetChildrenCreatedFlag() absent; AvmDisplayObjContainerBase omits GetTopMostEntity per game vtable 0x142eb13e0;
//      MovieRoot omits MovieDefImpl::ReleaseNotifier; VM omits TraitsByteArray/AliasClass/ClassAlias)
// Note: 3 required same-TU .cpp sibling bodies tagged as second-body below (all 3 byte-exact at their own addresses).
// Note: All 17 unions in this file (named and anonymous) are verbatim from Scaleform GFx 4.3.28.
typedef char*va_list;
extern "C" size_t strlen(const char* text);
extern "C" void FUN_1422040a0(void* self); // Scaleform::GFx::InteractiveObject::AddToPlayList (not in symbol map)
namespace Scaleform{typedef size_t UPInt;typedef unsigned char UInt8;
typedef UInt8 UByte;
typedef short SInt16;
typedef unsigned short UInt16;
typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UInt64;
}
namespace Scaleform{typedef double Double;enum StatBasicValues{Stat_Default_Mem=2};
template<class T> struct ListNode{
 union{
 T*pPrev;
 void*pVoidPrev;
 };
 union{
 T*pNext;
 void*pVoidNext;
 };
};
template<class T,class B=T> class List{
private:
 ListNode<B> Root;
};
class SysAllocBase{};
class SysAllocPaged:public SysAllocBase{};
}
namespace Scaleform{struct AllocInfo{};class MemoryHeap:public ListNode<MemoryHeap>{
public:
 struct HeapDesc{};
 struct LimitHandler{};
protected:
 virtual ~MemoryHeap();
public:
 virtual void CreateArena(UPInt,SysAllocPaged*)=0;
 virtual void DestroyArena(UPInt)=0;
 virtual bool ArenaIsEmpty(UPInt)=0;
 virtual MemoryHeap*CreateHeap(const char*,const HeapDesc&)=0;
 virtual void SetLimitHandler(LimitHandler*)=0;
 virtual void SetLimit(UPInt)=0;
 virtual void AddRef()=0;
 virtual void Release()=0;
 virtual void*Alloc(UPInt,const AllocInfo*)=0;
 virtual void*Alloc(UPInt,UPInt,const AllocInfo*)=0;
 virtual void*Realloc(void*,UPInt)=0;
 virtual void Free(void*)=0;
};
class Memory{
public:
 static MemoryHeap*pGlobalHeap;
 static void __stdcall Free(void*p){return pGlobalHeap->Free(p);}
};
template<int Stat> class NewOverrideBase{
public:
 void operator delete(void*p){Scaleform::Memory::Free(p);}
};
class WeakPtrProxy;
class RefCountImplCore{
protected:
 int RefCount;
public:
 virtual ~RefCountImplCore();
};
class RefCountNTSImplCore{
protected:
 mutable int RefCount;
public:
 virtual ~RefCountNTSImplCore();
};
class RefCountImpl:public RefCountImplCore{};
class RefCountNTSImpl:public RefCountNTSImplCore{
public:
 inline void AddRef() const{RefCount++;}
 void Release() const;
};
class RefCountWeakSupportImpl:public RefCountNTSImpl{
protected:
 mutable WeakPtrProxy*pWeakProxy;
};
template<class Base,int StatType> class RefCountBaseStatImpl:public Base{};
template<class C,int Stat> class RefCountBase:public RefCountBaseStatImpl<RefCountImpl,Stat>{};
template<class C,int Stat> class RefCountBaseNTS:public RefCountBaseStatImpl<RefCountNTSImpl,Stat>{};
template<class C,int Stat>
class RefCountBaseWeakSupport:public RefCountBaseStatImpl<RefCountWeakSupportImpl,Stat>{};
template<class C> class Ptr{
protected:
 C*pObject;
public:
 inline Ptr(C&robj):pObject(&robj)
 {}
 inline Ptr(C*pobj){
 if (pobj) pobj->AddRef();
 pObject=pobj;
 }
 inline ~Ptr(){if (pObject) pObject->Release();}
 inline const Ptr<C>&operator=(C*psrc){
 if (psrc) psrc->AddRef();
 if (pObject) pObject->Release();
 pObject=psrc;
 return*this;
 }
 inline C*GetPtr() const{return pObject;}
 inline C*operator -> () const{return pObject;}
 inline operator C* () const{return pObject;}
};
template<class C> class WeakPtr{
private:
 mutable Ptr<WeakPtrProxy> pProxy;
};
}
namespace Scaleform{namespace Render{
template<class T> class Point{
public:
 T x;
 T y;
};
template<class T> class RectData{};
template<class T> class Rect:public RectData<T>{};
typedef Point<float> PointF;
typedef Rect<float> RectF;
template<>
class RectData<float>{
public:
 __declspec(align(16)) float x1;
};
}}
namespace Scaleform{namespace Render{
template<typename T> class Matrix2x4Data{
public:
 static const unsigned Rows=2;
 T M[Rows][4];
};
template<typename T> class Matrix2x4:public Matrix2x4Data<T>{};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform{namespace GFx{
enum StatMovieData{StatMD_Tags_Mem=260};
enum StatMovieView{
 StatMV_MovieClip_Mem=322,StatMV_ActionScript_Mem=323,StatMV_ASString_Mem=324,
 StatMV_Other_Mem=327,StatMV_VM=328,StatMV_VM_VM_Mem=329,StatMV_VM_CallFrame_Mem=330,
 StatMV_VM_Instance_Mem=337,StatMV_VM_AbcFile_Mem=338
};
}template<int SID=Stat_Default_Mem> class AllocatorBaseLH{};
template<int SID=Stat_Default_Mem> class AllocatorBaseDH{};
template<int SID=Stat_Default_Mem> class AllocatorBaseGH{};
template<class T> class ConstructorPOD{};
template<class T> class ConstructorMov{};
template<class T,int SID=Stat_Default_Mem> struct AllocatorGH_POD:AllocatorBaseGH<SID>,ConstructorPOD<T>{};
template<class T,int SID=Stat_Default_Mem> struct AllocatorGH:AllocatorBaseGH<SID>,ConstructorMov<T>{};
template<class T,int SID=Stat_Default_Mem> struct AllocatorLH_POD:AllocatorBaseLH<SID>,ConstructorPOD<T>{};
template<class T,int SID=Stat_Default_Mem> struct AllocatorLH:AllocatorBaseLH<SID>,ConstructorMov<T>{};
template<class T,int SID=Stat_Default_Mem> struct AllocatorDH:AllocatorBaseDH<SID>,ConstructorMov<T>{};
struct ArrayDefaultPolicy{};
template<class T,class Allocator,class SizePolicy> struct ArrayDataBase{
 typedef T ValueType;
 ValueType*Data;
 UPInt Size;
 SizePolicy Policy;
};
template<class T,class Allocator,class SizePolicy> struct ArrayData :
ArrayDataBase<T,Allocator,SizePolicy>{};
template<class T,class Allocator,class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T,Allocator,SizePolicy>{const MemoryHeap*pHeap;};
template<class ArrayData> class ArrayBase{
public:
 typedef typename ArrayData::ValueType ValueType;
 UPInt GetSize() const{return Data.Size;}
protected:
 ArrayData Data;
};
template<class T,int SID=Stat_Default_Mem,class SizePolicy=ArrayDefaultPolicy>
class Array:public ArrayBase<ArrayData<T,AllocatorGH<T,SID>,SizePolicy> >{};
template<class T,int SID=Stat_Default_Mem,class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD:public ArrayBase<ArrayData<T,AllocatorGH_POD<T,SID>,SizePolicy> >{};
template<class T,int SID=Stat_Default_Mem,class SizePolicy=ArrayDefaultPolicy>
class ArrayLH:public ArrayBase<ArrayData<T,AllocatorLH<T,SID>,SizePolicy> >{};
template<class T,int SID=Stat_Default_Mem,class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD:public ArrayBase<ArrayData<T,AllocatorLH_POD<T,SID>,SizePolicy> >{};
template<class T,int SID=Stat_Default_Mem,class SizePolicy=ArrayDefaultPolicy>
class ArrayDH:public ArrayBase<ArrayDataDH<T,AllocatorDH<T,SID>,SizePolicy> >{};
class Key{
public:
 enum Code{B=66,C=67,M=77,T=84,U=85,Left=37,Insert=45,KeyCount=229};
};
inline UPInt __cdecl SFstrlen(const char*str){return strlen(str);}
class String{};
class StringDataPtr{
public:
 StringDataPtr(const char*pstr)
 : pStr(pstr),Size((pstr != 0) ? SFstrlen(pstr):0){}
protected:
 const char*pStr;
 UPInt Size;
};
}
namespace Scaleform{namespace GFx{
class EventId;
class AccelerometerEvent;
class GeolocationEvent;
class InteractiveObject;
class Event:public NewOverrideBase<Stat_Default_Mem>{
public:
 enum EventType{Unknown=0,SetFocus=8,KillFocus=9};
};
class OrientationEvent:public Event{};
class AppLifecycleEvent:public Event{};
class KeyboardState:public RefCountBase<KeyboardState,Stat_Default_Mem>{
public:
 class IListener{
 public:
 virtual ~IListener();
 };
protected:
 class KeyQueue{
 private:
 enum{KeyQueueSize=100};
 struct KeyRecord{
 UInt32 wcharCode;
 short code;
 Event::EventType event;
 UByte ascii;
 } Buffer[KeyQueueSize];
 unsigned PutIdx;
 unsigned GetIdx;
 unsigned Count;
 public:
 } KeyQueue;
 UByte Keymap[Key::KeyCount / 8 + 1];
};
}template<class C,class HashF=FixedSizeHash<C>,
 class AltHashF=HashF,
 class Allocator=AllocatorGH<C>,
 class Entry=HashsetCachedEntry<C,HashF> >
class HashSetBase{};
template<class C,class HashF=FixedSizeHash<C>,
 class AltHashF=HashF,
 class Allocator=AllocatorGH<C>,
 class Entry=HashsetCachedEntry<C,HashF> >
class HashSet:public HashSetBase<C,HashF,AltHashF,Allocator,Entry>{};
template<class C,class U,class HashF> struct HashNode{
 struct NodeHashF{};
 struct NodeAltHashF{};
};
template<class C,class HashF> class HashsetNodeEntry{};
template<class C,class HashF> class HashsetCachedNodeEntry{};
template<class C,class U,
 class HashF=FixedSizeHash<C>,
 class Allocator=AllocatorGH<C>,
 class HashNode=Scaleform::HashNode<C,U,HashF>,
 class Entry=HashsetCachedNodeEntry<HashNode,typename HashNode::NodeHashF>,
 class Container=HashSet<HashNode,typename HashNode::NodeHashF,
 typename HashNode::NodeAltHashF,Allocator,
 Entry> >
class Hash{};
template<class C,class U,
 class HashF=FixedSizeHash<C>,
 int SID=Stat_Default_Mem,
 class HashNode=Scaleform::HashNode<C,U,HashF>,
 class Entry=HashsetCachedNodeEntry<HashNode,typename HashNode::NodeHashF> >
class HashLH
 : public Hash<C,U,HashF,AllocatorLH<C,SID>,HashNode,Entry>{};
template<class C,class U,class HashF=FixedSizeHash<C>,int StatId=Stat_Default_Mem> class HashUncachedLH
 : public HashLH<C,U,HashF,StatId,HashNode<C,U,HashF>,
  HashsetNodeEntry<HashNode<C,U,HashF>,typename HashNode<C,U,HashF>::NodeHashF> >{};
}
namespace Scaleform{namespace GFx{
class ASStringManager;
struct ASStringNode{
 const char*pData;
 ASStringManager*pManager;
 union{
 ASStringNode*pLower;
 ASStringNode*pNextAlloc;
 };
 UInt32 RefCount;
 void AddRef(){RefCount++;}
 void Release(){
 if (--RefCount == 0)
 ReleaseNode();
 }
 void ReleaseNode();
};
struct ASStringNodeHolder{
 ASStringNodeHolder(ASStringNode*pnode=0): pNode(pnode){}
 ASStringNode*pNode;
};
class ASConstString:protected ASStringNodeHolder{
public:
 explicit ASConstString(ASStringNode*pnode)
 : ASStringNodeHolder(pnode){}
};
class ASString:public ASConstString{
public:
 explicit ASString(ASStringNode*pnode)
 : ASConstString(pnode){pNode->AddRef();}
 ~ASString(){pNode->Release();}
};
class ASStringManager:public RefCountBase<ASStringManager,StatMV_ASString_Mem>{
public:
 ASString CreateConstString(const char*pstr){return ASString(CreateConstStringNode(pstr,SFstrlen(pstr),0));}
 ASStringNode*CreateConstStringNode(const char*,UPInt,UInt32);
};
template<class Builtin_Type,unsigned Builtin_Count> class ASStringBuiltinManagerT{
 ASStringNodeHolder Builtins[Builtin_Count];
 ASStringManager*pStringManager;
 const char**pStaticStrings;
};
struct ASStringHashFunctor{};
template<class U,class BaseType> class ASStringHashBase:public BaseType{};
template<class U>
class ASStringHash:public ASStringHashBase<U,HashUncachedLH<ASString,U,ASStringHashFunctor,StatMV_ASString_Mem> >{};
}}
namespace Scaleform{namespace Render{
class Color{};
}}
namespace Scaleform{namespace Render{
 template<typename T> class Matrix3x4Data{
 public:
 static const unsigned Rows=3;
 T M[Rows][4];
 };
 template<typename T> class Matrix3x4:public Matrix3x4Data<T>{};
 typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform{namespace Render{
template<typename T> class Matrix4x4Data{
public:
 static const unsigned Rows=4;
 T M[Rows][4];
};
template<typename T> class Matrix4x4:public Matrix4x4Data<T>{};
typedef Matrix4x4<float> Matrix4F;
}namespace GFx{
using Render::Color;
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
enum PlayState{
 State_Playing,
 State_Stopped
};
enum FocusMovedType{
 GFx_FocusMovedByMouse=1,
 GFx_FocusMovedByKeyboard=2,
 GFx_FocusMovedByAS=3
};
template<UInt32 mask> inline void G_SetFlag(UInt32&pvalue,bool state){
 (state) ? (pvalue |= mask):(pvalue&= (~mask));
}
}}
namespace Scaleform{namespace GFx{
class ResourceId{
 UInt32 Id;
public:
 inline explicit ResourceId(UInt32 resId){Id=resId;}
 inline ResourceId(const ResourceId&src){Id=src.Id;}
};
class FileTypeConstants{};
class ResourceKey{};
class ResourceLibBase:public RefCountBase<ResourceLibBase,Stat_Default_Mem>{};
class Resource:public NewOverrideBase<Stat_Default_Mem>{
private:
 ResourceLibBase*pLib;
public:
 virtual ResourceKey GetKey();
};
class ResourceReport{};
}namespace GFx{
class DisplayObjectBase;
class CharacterDef:public Resource{
public:
 enum CharacterDefType{Unknown=0,Sprite=3};
};
class TimelineDef:public CharacterDef{};
}}
namespace Scaleform{class Log:public RefCountBase<Log,Stat_Default_Mem>{};namespace GFx{class MovieImpl;}
class AmpStats:public RefCountBase<AmpStats,Stat_Default_Mem>{};
class AmpMovieObjectDesc:public RefCountBase<AmpMovieObjectDesc,Stat_Default_Mem>{};
}
namespace Scaleform{namespace Render{
enum BlendMode
{};
}namespace GFx{
class	ASIMEManager;
struct MemoryParams;
class MemoryContext;
class ExternalInterface;
struct CharacterCreateInfo;
class State:public RefCountBase<State,Stat_Default_Mem>{};
class UserEventHandler:public State{};
class FSCommandHandler:public State{};
class URLBuilder:public State{
public:
 friend class LoadStates;
};
class ASSupport:public State{
public:
 virtual MovieImpl*CreateMovie(MemoryContext*) =0;
	virtual Ptr<GFx::ASIMEManager> CreateASIMEManager()=0;
 virtual MemoryContext*CreateMemoryContext(const char*,const MemoryParams&,bool)=0;
 virtual DisplayObjectBase*CreateCharacterInstance
 (MovieImpl*proot,const CharacterCreateInfo&ccinfo,InteractiveObject*pparent,ResourceId rid,CharacterDef::CharacterDefType type=CharacterDef::Unknown)=0;
};
class StateBag:public FileTypeConstants{
protected:
 virtual StateBag*GetStateBagImpl() const;
};
}}
namespace Scaleform{namespace GFx{
template<class Derived> class LogBase{
protected:
 virtual bool IsVerboseActionErrors() const;
};
}}
namespace Scaleform{namespace Render{
namespace ContextImpl{
 class Context;
 template<class C> class DisplayHandle;
}
 using ContextImpl::Context;
 using ContextImpl::DisplayHandle;
}}
namespace Scaleform{namespace Render{namespace ContextImpl{
class EntryChange;
class RTHandle{};
template<class C> class DisplayHandle:public RTHandle{};
class Entry{
protected:
 union{
 Entry*pPrev;
 EntryChange*pChange;
 };
 union{
 Entry*pNext;
 UPInt RefCount;
 };
 void destroyHelper();
public:
 inline void AddRef(){RefCount++;}
 inline void Release(){if (--RefCount == 0) destroyHelper();}
};
class Context{
public:
 typedef ContextImpl::Entry Entry;
};
}}}
namespace Scaleform{namespace Render{
class Viewport{
public:
 int BufferWidth,BufferHeight;
 int Left,Top;
 int Width,Height;
 int ScissorLeft,ScissorTop;
 int ScissorWidth,ScissorHeight;
 unsigned Flags;
};
}}
namespace Scaleform{namespace Render{
class TreeNode:public Context::Entry{};
class TreeContainer:public TreeNode{
public:
 bool Insert(UPInt,TreeNode*);
};
class TreeRoot:public TreeContainer{};
}}
namespace Scaleform{namespace Render{
class FilterSet:public RefCountBase<FilterSet,Stat_Default_Mem>{};
}namespace GFx{
class InputEventsQueueEntry;
class MouseState;
class ASMovieRootBase;
class Viewport:public Render::Viewport{
public:
 float Scale;
 float AspectRatio;
};
class MemoryContext:public RefCountBase<MemoryContext,Stat_Default_Mem>{};
class MovieDef:public Resource,public StateBag{};
class Value{
 friend class MovieImpl;
protected:
 class ObjectInterface:public NewOverrideBase<StatMV_Other_Mem>{};
};
class FunctionHandler:public RefCountBase<FunctionHandler,Stat_Default_Mem>{};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie:public RefCountBase<Movie,StatMV_Other_Mem>,public StateBag{
public:
 Ptr<ASMovieRootBase> pASMovieRoot;
 enum SetVarType{
 SV_Normal,
 SV_Sticky,
 SV_Permanent
 };
 enum SetArrayType{
 SA_Int,
 SA_Double,
 SA_Float,
 SA_String,
 SA_StringW,
 SA_Value
 };
};
class ExternalLibPtr{};
}namespace GFx{
class LoadQueueEntry;
class MovieDefImpl;
class DisplayObject;
class DisplayObjContainer;
struct ProcessFocusKeyInfo;
class MovieDefRootNode;
class ASMovieRootBase:public RefCountBase<ASMovieRootBase,StatMV_Other_Mem>{
protected:
 MovieImpl*pMovieImpl;
 Ptr<ASSupport> pASSupport;
 UByte AVMVersion;
public:
 inline ASSupport*GetASSupport() const{return pASSupport;}
 inline MovieImpl*GetMovieImpl() const{return pMovieImpl;}
 virtual void SetMovie(MovieImpl*);
 virtual void AdvanceFrame(bool) =0;
 virtual void ChangeMouseCursorType(unsigned mouseIdx,unsigned newCursorType) =0;
 virtual bool CheckAvm() =0;
 virtual void ClearDisplayList() =0;
 virtual MovieDefRootNode*CreateMovieDefRootNode(MemoryHeap*,MovieDefImpl*,bool) =0;
 virtual void DoActions() =0;
 virtual InteractiveObject*FindTarget(const ASString&) const =0;
 virtual void ForceCollect(unsigned gcFlags) =0;
 virtual void ForceEmergencyCollect() =0;
 virtual void SuspendGC(bool)=0;
 virtual void ScheduleGC(unsigned gcFlags)=0;
 virtual void GenerateMouseEvents(unsigned mouseIndex) =0;
 virtual void GenerateTouchEvents(unsigned);
 virtual void GenerateGestureEvents(InteractiveObject*,unsigned,const PointF&,const PointF&,const PointF&,float,unsigned);
 virtual DisplayObjContainer*GetRootMovie(DisplayObject*) const =0;
 virtual bool Init(MovieDefImpl*) =0;
 virtual void NotifyMouseEvent(const InputEventsQueueEntry*,const MouseState&,int) =0;
 virtual void NotifyOnResize() =0;
 virtual void NotifyQueueSetFocus(InteractiveObject*,unsigned controllerIdx,FocusMovedType) =0;
 virtual void NotifyTransferFocus(InteractiveObject*,InteractiveObject*,unsigned controllerIdx) =0;
 virtual bool NotifyOnFocusChange(InteractiveObject*,InteractiveObject*,unsigned controllerIdx,FocusMovedType,ProcessFocusKeyInfo*) =0;
 virtual void NotifyGamePadAnalogEvent(const EventId*);
	virtual void NotifyStatusEvent(const EventId*);
	virtual void NotifyAccelerometerEvent(const EventId*,int);
	virtual void NotifyGeolocationEvent(const EventId*,int);
 virtual void OnMovieFocus(bool) =0;
 virtual void OnNextFrame() =0;
 virtual void OnDeviceOrientationChanged(const OrientationEvent&);
 virtual void OnAppLifecycleEvent(const AppLifecycleEvent&);
	virtual void		OnAccelerometerEvent(const AccelerometerEvent&);
	virtual void		OnGeolocationEvent(const GeolocationEvent&);
 virtual void PrintObjectsReport(UInt32,Log*,const char*);
 virtual void GetObjectsTree(Array<Ptr<AmpMovieObjectDesc> >*,MemoryHeap*);
 virtual AmpMovieObjectDesc*GetDisplayObjectsTree(MemoryHeap*) const;
 virtual void ProcessLoadQueueEntry(GFx::LoadQueueEntry*,LoadStates*) =0;
 virtual void ProcessLoadVarsMT
 (GFx::LoadQueueEntry*pentry,LoadStates*pls,const String&data,UPInt fileLen,bool succeeded) =0;
 virtual void ProcessLoadBinaryMT
 (GFx::LoadQueueEntry*pentry,LoadStates*pls,const ArrayPOD<UByte>&data,UPInt fileLen,bool succeeded);
 virtual void RegisterAuxASClasses() =0;
 virtual void ResolveStickyVariables(InteractiveObject*) =0;
 virtual void SetExternalInterfaceRetVal(const GFx::Value&) =0;
 virtual void SetMemoryParams(unsigned frameBetweenCollections,unsigned maxRootCount) =0;
 virtual void Shutdown() =0;
 virtual void CreateString(GFx::Value*,const char*)=0;
 virtual void CreateStringW(GFx::Value*,const wchar_t*)=0;
 virtual void CreateObject(GFx::Value*,const char*,const GFx::Value*,unsigned nargs)=0;
 virtual void CreateArray(GFx::Value*)=0;
 virtual void CreateFunction(GFx::Value*,GFx::FunctionHandler*,void*)=0;
 virtual bool SetVariable(const char*,const GFx::Value&,Movie::SetVarType) =0;
 virtual bool GetVariable(GFx::Value*,const char*) const =0;
 virtual bool SetVariableArray(Movie::SetArrayType,const char*,unsigned index,const void*,unsigned count,Movie::SetVarType) =0;
 virtual bool SetVariableArraySize(const char*,unsigned count,Movie::SetVarType) =0;
 virtual unsigned GetVariableArraySize(const char*) =0;
 virtual bool GetVariableArray(Movie::SetArrayType,const char*,unsigned index,void*,unsigned count) =0;
 virtual bool IsAvailable(const char*) const =0;
 virtual bool Invoke(const char*,GFx::Value*,const GFx::Value*,unsigned numArgs) =0;
 virtual bool Invoke(const char*,GFx::Value*,const char*,...) =0;
 virtual bool InvokeArgs(const char*,GFx::Value*,const char*,va_list) =0;
 virtual MemoryContext*GetMemoryContext() const=0;
 virtual ASStringManager*GetStringManager() const=0;
};
}namespace GFx{
using Render::FilterSet;
class FontManager;
class DrawingContext;
class Sprite;
class AvmDisplayObjBase{
public:
 virtual ~AvmDisplayObjBase();
 virtual class AvmInteractiveObjBase*ToAvmInteractiveObjBase() =0;
 virtual class AvmSpriteBase*ToAvmSpriteBase() =0;
 virtual class AvmButtonBase*ToAvmButttonBase() =0;
 virtual class AvmTextFieldBase*ToAvmTextFieldBase() =0;
 virtual class AvmDisplayObjContainerBase*ToAvmDispContainerBase() =0;
 virtual const char*GetAbsolutePath(String*) const =0;
 virtual bool HasEventHandler(const EventId&) const =0;
 virtual bool OnEvent(const EventId&) =0;
 virtual void OnEventLoad() =0;
 virtual void OnEventUnload() =0;
 virtual bool OnUnloading(bool) =0;
};
class DisplayObjectBase:public RefCountBaseWeakSupport<DisplayObjectBase,StatMV_MovieClip_Mem>,
  public LogBase<DisplayObjectBase>{
public:
 typedef Matrix2F Matrix;
 typedef Render::BlendMode BlendType;
 struct GeomDataType:public NewOverrideBase<StatMV_MovieClip_Mem>{};
 struct IndirectTransformDataType:public NewOverrideBase<StatMV_MovieClip_Mem>{};
 struct PerspectiveDataType:public NewOverrideBase<StatMV_MovieClip_Mem>{};
protected:
 enum FlagMasks{Mask_MovieClip=0x800,Mask_Loaded=0x2000};
 virtual Ptr<Render::TreeNode> CreateRenderNode(Render::Context&) const =0;
public:
 bool HasAvmObject() const{return AvmObjOffset != 0;}
 AvmDisplayObjBase*GetAvmObjImpl();
 InteractiveObject*GetParent() const{return pParent;}
 void SetParent(InteractiveObject*parent){pParent=parent;}
 virtual const Matrix&GetMatrix() const;
 virtual void SetMatrix(const Matrix&);
 virtual const Matrix3F&GetMatrix3D() const;
 virtual void SetMatrix3D(const Matrix3F&);
 virtual bool GetProjectionMatrix3D(Matrix4F*,bool) const;
 virtual void SetProjectionMatrix3D(const Matrix4F&);
 virtual void ClearProjectionMatrix3D();
 virtual bool GetViewMatrix3D(Matrix3F*,bool) const;
 virtual void SetViewMatrix3D(const Matrix3F&);
 virtual void ClearViewMatrix3D();
 virtual void UpdateViewAndPerspective();
 virtual void UpdateTransform3D();
 virtual bool Has3D();
	virtual BlendType GetBlendMode() const;
	virtual void SetBlendMode(BlendType);
 virtual float GetRatio() const;
 virtual void SetRatio(float);
 virtual void SetScale9Grid(const RectF&);
 virtual void PropagateScale9GridExists();
 virtual void SetX(Double);
 virtual Double GetX() const;
 virtual void SetY(Double);
 virtual Double GetY() const;
 virtual void SetZ(Double);
 virtual Double GetZ() const;
 virtual void SetXScale(Double);
 virtual Double GetXScale() const;
 virtual void SetYScale(Double);
 virtual Double GetYScale() const;
 virtual void SetZScale(Double);
 virtual Double GetZScale() const;
 virtual void SetRotation(Double);
 virtual Double GetRotation() const;
 virtual void SetXRotation(Double);
 virtual Double GetXRotation() const;
 virtual void SetYRotation(Double);
 virtual Double GetYRotation() const;
 virtual void SetFOV(Double);
 virtual Double GetFOV() const;
 virtual void SetFocalLength(Double);
 virtual Double GetFocalLength() const;
 virtual void SetProjectionCenter(PointF);
 virtual PointF GetProjectionCenter() const;
 virtual void SetWidth(Double);
 virtual Double GetWidth() const;
 virtual void SetHeight(Double);
 virtual Double GetHeight() const;
 virtual Double GetMouseX() const;
 virtual Double GetMouseY() const;
 virtual bool GetAcceptAnimMoves() const;
 virtual bool GetContinueAnimationFlag() const;
 virtual void SetAcceptAnimMoves(bool);
 virtual bool GetCacheAsBitmap() const;
 virtual void SetCacheAsBitmap(bool);
 virtual void SetFilters(const FilterSet*);
 virtual const FilterSet*GetFilters() const;
 virtual void SetVisible(bool);
 virtual bool GetVisible() const;
 virtual void ForceShutdown ();
 void SetLoaded(bool v=true){(v) ? (Flags |= Mask_Loaded):(Flags&= (~Mask_Loaded));}
 virtual RectF GetBounds(const Matrix&) const;
 virtual RectF GetRectBounds(const Matrix&) const;
 virtual bool PointTestLocal(const Render::PointF&,UInt8) const;
 struct TopMostDescr{};
 enum TopMostResult{
 TopMost_Found=1,
 TopMost_FoundNothing=2,
 TopMost_Continue=3
 };
 virtual TopMostResult GetTopMostMouseEntity(const Render::PointF&,TopMostDescr*);
 virtual CharacterDef*GetCharacterDef() const=0;
 virtual MovieDefImpl*GetResourceMovieDef() const;
 virtual FontManager*GetFontManager() const;
 virtual InteractiveObject*GetTopParent(bool) const;
 virtual Render::TreeContainer*GetRenderContainer();
 virtual void Restart();
 virtual void AdvanceFrame(bool,float);
 virtual bool OnEvent(const EventId&);
 virtual void OnEventLoad();
 virtual bool OnUnloading();
protected:
 virtual void OnEventUnload();
public:
 virtual Log*GetLog() const;
 virtual bool IsVerboseAction() const;
 Sprite*CharToSprite_Unsafe();
 void SetMovieClipFlag(){((void)0);Flags |= Mask_MovieClip;}
 virtual bool IsUsedAsMask() const;
 virtual void SetStateChangeFlags(UInt8);
 virtual UInt8 GetStateChangeFlags() const;
 virtual CharacterDef::CharacterDefType GetType() const;
 MovieImpl*GetMovieImpl() const{return pASRoot->GetMovieImpl();}
 ASMovieRootBase*GetASMovieRoot() const{return pASRoot;}
protected:
 ASMovieRootBase*pASRoot;
 ResourceId Id;
 int Depth;
 unsigned CreateFrame;
 union{
 InteractiveObject*pParent;
 DisplayObjectBase*pParentChar;
 };
 mutable float LastHitTestX;
 mutable Ptr<Render::TreeNode> pRenNode;
 GeomDataType*pGeomData;
 PerspectiveDataType*pPerspectiveData;
 IndirectTransformDataType*pIndXFormData;
 UInt16 ClipDepth;
 mutable UInt16 Flags;
 UInt8 BlendMode;
 UInt8 AvmObjOffset;
};
class CharacterHandle:public NewOverrideBase<StatMV_MovieClip_Mem>{};
class DisplayObject:public DisplayObjectBase{
protected:
 mutable Ptr<CharacterHandle> pNameHandle;
 union{
 DisplayObject*pMaskCharacter;
 DisplayObject*pMaskOwner;
 };
 struct ScrollRectInfo:public NewOverrideBase<StatMV_MovieClip_Mem>{};
 ScrollRectInfo*pScrollRect;
 enum FlagMasks{Mask_TimelineObject=0x1,Mask_ExecutionAborted=0x20};
 UInt16 Flags;
 virtual ASString CreateNewInstanceName() const;
public:
 virtual DrawingContext*GetDrawingContext();
 void SetExecutionAborted(){Flags |= Mask_ExecutionAborted;}
 void SetTimelineObjectFlag(bool v){(v) ? Flags |= Mask_TimelineObject:Flags&= (~Mask_TimelineObject);}
 virtual void DoDisplayCallback();
};
inline AvmDisplayObjBase*DisplayObjectBase::GetAvmObjImpl(){
 return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
}
}template<class T> class AutoPtr{
public:
 T*operator->() const{return pObject;}
 T*GetPtr() const{return pObject;}
private:
 T*pObject;
 bool Owner;
};
namespace GFx{
class StateBagImpl:public RefCountBase<StateBagImpl,Stat_Default_Mem>,
 public StateBag,
 public LogBase<StateBagImpl>{};
class LoaderImpl:public RefCountBase<LoaderImpl,Stat_Default_Mem>,public StateBag,public LogBase<LoaderImpl>{};
}template<typename T> class ConstructorPagedMovCC:public ConstructorMov<T>{};
template<typename T,int SID> struct AllocatorPagedCC:AllocatorBaseLH<SID>,ConstructorPagedMovCC<T>{};
template<class T,int PageSh,int PtrPoolInc,class Allocator> class ArrayPagedBase:public Allocator{
public:
 typedef T ValueType;
private:
 UPInt Size;
 UPInt NumPages;
 UPInt MaxPages;
 T**Pages;
};
template<typename T,int PageSh=6,int PtrPoolInc=64,int SID=Stat_Default_Mem> class ArrayPagedCC :
 public ArrayPagedBase<T,PageSh,PtrPoolInc,AllocatorPagedCC<T,SID> >{
private:
 ValueType DefaultValue;
};
}
namespace Scaleform{namespace GFx{
class CharPosInfo{};
}namespace GFx{
class SwfEvent;
class MovieDataDef:public GFx::TimelineDef,public ResourceReport{};
class MovieDefBindStates:public RefCountBase<MovieDefBindStates,Stat_Default_Mem>{};
struct CharacterCreateInfo{
 CharacterDef*pCharDef;
 MovieDefImpl*pBindDefImpl;
 Resource*pResource;
 CharacterCreateInfo(CharacterDef*pcharDef,MovieDefImpl*pbindDefImpl) :
 pCharDef(pcharDef),pBindDefImpl(pbindDefImpl),pResource(0){}
};
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.h:1159, MovieDefImpl (PC_PDB_2019: no ReleaseNotifiers/Lock)
class MovieDefImpl:public MovieDef{
public:
 Ptr<StateBagImpl> pStateBag;
 Ptr<LoaderImpl> pLoaderImpl;
 Ptr<MovieDefBindStates> pBindStates;
 class BindTaskData:public RefCountBase<BindTaskData,Stat_Default_Mem>{
 MemoryHeap*pHeap;
 Ptr<MovieDataDef> pDataDef;
 public:
 MovieDataDef*GetDataDef() const{return pDataDef;}
 };
 Ptr<BindTaskData> pBindData;
 MovieDataDef*GetDataDef() const{return pBindData->GetDataDef();}
};
}}
namespace Scaleform{namespace GFx{
class InteractiveObject:public DisplayObject{
public:
 InteractiveObject*pPlayNext;
 InteractiveObject*pPlayPrev;
 union{
 InteractiveObject*pPlayNextOpt;
 InteractiveObject*pNextUnloaded;
 };
 InteractiveObject*pPlayPrevOpt;
protected:
 Ptr<MovieDefImpl> pDefImpl;
 enum FlagMasks{Mask_MouseDisabled=0x1000};
 UInt32 Flags;
 SInt16 TabIndex;
 UInt16 FocusGroupMask;
 UInt8 RollOverCnt;
public:
 virtual bool IsFocusAllowed(MovieImpl*,unsigned controllerIdx) const;
 virtual bool IsFocusAllowed(MovieImpl*,unsigned controllerIdx);
public:
 void SetMouseDisabledFlag(bool v=true){(v) ? Flags |= Mask_MouseDisabled:Flags&= (~Mask_MouseDisabled);}
 void (__cdecl*pDisplayCallback)(void*);
 void*DisplayCallbackUserPtr;
public:
 virtual bool IsTabable() const;
 virtual bool IsFocusRectEnabled() const;
 virtual bool IsFocusEnabled(FocusMovedType) const;
 struct FillTabableParams{};
 enum FocusEventType{
 KillFocus,
 SetFocus
 };
 virtual void OnFocus(FocusEventType,InteractiveObject*,unsigned controllerIdx,FocusMovedType);
 virtual void OnGettingKeyboardFocus(unsigned controllerIdx,FocusMovedType);
 virtual bool OnLosingKeyboardFocus
 (InteractiveObject*newFocusCh,unsigned controllerIdx,FocusMovedType fmt=GFx_FocusMovedByKeyboard);
 virtual RectF GetFocusRect() const;
 virtual void CloneInternalData(const InteractiveObject*);
 virtual void SetPause(bool);
 virtual bool OnKeyEvent(const EventId&,int*);
 virtual bool OnCharEvent(UInt32,unsigned controllerIdx);
 virtual bool OnMouseWheelEvent(int);
 virtual void PropagateMouseEvent(const EventId&);
 virtual bool OnMouseEvent(const EventId&);
 virtual void PropagateKeyEvent(const EventId&,int*);
 virtual void SetDisplayCallback(void (__cdecl*callback)(void*),void*userPtr);
 virtual int CheckAdvanceStatus(bool);
 virtual void PropagateNoAdvanceGlobalFlag();
 virtual void PropagateNoAdvanceLocalFlag();
 virtual void PropagateFocusGroupMask(unsigned mask);
 void AddToPlayList(){f4m_142097590::FUN_1422040a0(this);}
 virtual unsigned GetCurrentFrame() const;
 virtual bool GetLabeledFrame(const char*,unsigned*,bool);
 virtual const String*GetFrameLabel(unsigned,unsigned*);
 virtual void GotoFrame(unsigned targetFrameNumber);
 virtual unsigned GetLoadingFrame() const;
 virtual void ExecuteFrame0Events(){}
 virtual bool HasLooped() const;
 virtual void SetPlayState(PlayState);
 virtual PlayState GetPlayState() const;
 virtual unsigned GetCursorType() const;
 virtual void RemoveDisplayObject(DisplayObjectBase*);
};
class AvmInteractiveObjBase:public AvmDisplayObjBase{
public:
 virtual bool ActsAsButton() const =0;
 virtual unsigned GetCursorType() const =0;
 virtual void CloneInternalData(const InteractiveObject*) =0;
 virtual void CopyPhysicalProperties(const InteractiveObject*) =0;
 virtual void OnFocus
 (InteractiveObject::FocusEventType event,InteractiveObject*oldOrNewFocusCh,unsigned controllerIdx,FocusMovedType fmt) =0;
 virtual void OnGettingKeyboardFocus(unsigned controllerIdx,FocusMovedType) =0;
 virtual bool OnKeyEvent(const EventId&,int*) =0;
 virtual bool OnLosingKeyboardFocus
 (InteractiveObject*newFocusCh,unsigned controllerIdx,FocusMovedType fmt=GFx_FocusMovedByKeyboard) =0;
 virtual bool IsFocusEnabled(FocusMovedType) const =0;
 virtual bool IsTabable() const=0;
};
}}
namespace Scaleform{namespace GFx{namespace AS3{
enum BuiltinType{AS3BuiltinConst_Count_=65};
class StringManager
 : public ASStringBuiltinManagerT<BuiltinType,AS3BuiltinConst_Count_>{};
}}}
namespace Scaleform{enum{Mem_Stat=GFx::StatMV_VM};}
namespace Scaleform{namespace GFx{namespace AS3{
class VM;
class VMAppDomain;
template<typename T> class SPtr{
public:
 typedef T ObjType;
 typedef SPtr<T> SelfType;
public:
 SPtr(ObjType*v=0)
 : pObject(v){AddRef();}
 ~SPtr(){Release();}
public:
 SelfType&operator =(ObjType*p){return SetPtr(p);}
public:
 SelfType&SetPtr(ObjType*p){
 if (p != pObject){
 if (p)
 p->AddRef();
 Release();
 pObject=p;
 }
 return*this;
 }
public:
 ObjType*operator->() const{return pObject;}
 ObjType*GetPtr() const{return pObject;}
 operator ObjType*() const{return pObject;}
private:
 void AddRef() const{
 if (pObject)
 pObject->AddRef();
 }
 void Release(){
 if (pObject){
 if ((Scaleform::UPInt)pObject& 1)
 pObject=(ObjType*)((Scaleform::UPInt)pObject - 1);
 else{pObject->Release();}
 }
 }
private:
 mutable ObjType*pObject;
};
namespace ClassTraits{class Traits;}
struct ThunkInfo;
namespace Abc{class MbiInd{};}
class Object;
class Class;
class Traits;
class WeakProxy;
namespace Instances{
 class Function;
 class ThunkFunction;
}
namespace Instances{
 namespace fl{
 class GlobalObject;
 class Namespace;
 }
}
namespace InstanceTraits{class Traits;}
class CheckResult{};
class Value{
public:
 typedef Double Number;
 enum KindType{kUndefined=0,kClassTraits=9,kString=10,kNamespace=11,kThunkClosure=16};
 inline Value():Flags(kUndefined){}
 void SetUndefined(){
 Release();
 SetKind(kUndefined);
 }
 inline void SetWeakRef(bool v=true){Flags=(Flags& ~weakRefMask) | (-static_cast<SInt32>(v)&weakRefMask);}
 Object*GetObject() const{return value.VS._1.VObj;}
 bool IsWeakRef() const{return (Flags&weakRefMask) != 0;}
 enum{kindMask=0x1f,weakRefMask=0x200};
 inline KindType GetKind() const{return static_cast<KindType>(Flags&kindMask);}
 bool IsNull() const{
 const KindType k=GetKind();
 return (IsObject(k) || IsString(k))&&value.VS._1.VObj == 0;
 }
 static bool IsString(const KindType k){return k == kString;}
 static bool IsUndefined(const KindType k){return k == kUndefined;}
 bool IsNullOrUndefined() const{return IsUndefined(GetKind()) || IsNull();}
 static bool IsObject(const KindType k){return k > kNamespace&&k < kThunkClosure;}
 static bool IsRefCounted(const KindType k){return k > kClassTraits;}
 bool IsRefCounted() const{return IsRefCounted(GetKind());}
private:
 void ReleaseInternal();
 void ReleaseWeakRef();
public:
 ~Value(){Release();}
private:
 inline void Release(){
 if (IsRefCounted()){
 if (IsWeakRef())
 ReleaseWeakRef();
 else
 ReleaseInternal();
 }
 }
 inline void SetKind(KindType v){Flags=(Flags& ~kindMask) | (static_cast<UInt32>(v));}
 union Extra{
 Extra():pWeakProxy(0){}
 Extra(WeakProxy*v):pWeakProxy(v){}
 WeakProxy*pWeakProxy;
 };
 union V1U{
 bool VBool;
 SInt32 VInt;
 UInt32 VUInt;
 ASStringNode*VStr;
 Object*VObj;
 Class*VClass;
 Instances::Function*VFunct;
 const ThunkInfo*VThunk;
 Instances::ThunkFunction*VThunkFunct;
 Instances::fl::Namespace*VNs;
 InstanceTraits::Traits*ITr;
 ClassTraits::Traits*CTr;
 };
 union V2U{
 Object*VObj;
 const Traits*pTraits;
 };
 struct VStruct{
 V1U _1;
 V2U _2;
 };
 union VU{
 public:
 VU(){}
 VU(bool v){VS._1.VBool=v;}
 VU(SInt32 v){VS._1.VInt=v;}
 VU(UInt32 v){VS._1.VUInt=v;}
 VU(float v){VNumber=v;}
 VU(Number v){VNumber=v;}
 VU(ASStringNode*v){VS._1.VStr=v;}
 VU(Object*v){VS._1.VObj=v;}
 VU(Class*v){VS._1.VClass=v;}
 VU(Instances::Function*v){VS._1.VFunct=v;}
 VU(const ThunkInfo&v){VS._1.VThunk=&v;}
 VU(Instances::ThunkFunction*v){VS._1.VThunkFunct=v;}
 VU(Instances::fl::Namespace*v){VS._1.VNs=v;}
 VU(InstanceTraits::Traits&tr){VS._1.ITr=&tr;}
 VU(ClassTraits::Traits&tr){VS._1.CTr=&tr;}
 VU(Object*p,const ThunkInfo&f){
 VS._2.VObj=p;
 VS._1.VThunk=&f;
 }
 VU(Object*p,SInt32 v){
 VS._2.VObj=p;
 VS._1.VInt=v;
 }
 VU(SInt32 v,const Traits&tr){
 VS._2.pTraits=&tr;
 VS._1.VInt=v;
 }
 public:
 operator bool&(){return VS._1.VBool;}
 operator bool() const{return VS._1.VBool;}
 operator SInt32&(){return VS._1.VInt;}
 operator SInt32() const{return VS._1.VInt;}
 operator UInt32&(){return VS._1.VUInt;}
 operator UInt32() const{return VS._1.VUInt;}
 operator UPInt() const{return VS._1.VUInt;}
 operator Number&(){return reinterpret_cast<Number&>(VNumber);}
 operator Number() const{return VNumber;}
 operator ASStringNode*() const{return VS._1.VStr;}
 operator Object*() const{return VS._1.VObj;}
 operator Class*() const{return VS._1.VClass;}
 operator Instances::Function*() const{return VS._1.VFunct;}
 operator const ThunkInfo&() const{return*VS._1.VThunk;}
 operator Instances::ThunkFunction*() const{return VS._1.VThunkFunct;}
 operator Instances::fl::Namespace*() const{return VS._1.VNs;}
 Instances::Function*GetFunct() const{return VS._1.VFunct;}
 const ThunkInfo&GetThunkFunct() const{return*VS._1.VThunk;}
 const Traits&GetTraits() const{return*VS._2.pTraits;}
 public:
 double VNumber;
 VStruct VS;
 };
private:
 UInt32 Flags;
 Extra Bonus;
 VU value;
};
template<int Stat> class RefCountCollector;
typedef ArrayDH<Value> ValueArrayDH;
typedef ValueArrayDH ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
class AbsoluteIndex{};
template<int Stat=Stat_Default_Mem> class RefCountBaseGC:public NewOverrideBase<Stat>{
 template<typename T> friend class SPtr;
public:
 typedef class RefCountCollector<Stat> Collector;
 typedef void (*GcOp)(Collector*prcc,const RefCountBaseGC<Stat>**pchild);
private:
 enum{Mask_State=0x7,Shift_State=28,Flag_ToBeFinalized=0x400000,Mask_RefCount=0x3fffff};
 enum States{State_InUse=0};
 union{
 mutable Collector*_pRCC;
 mutable UPInt pRCCRaw;
 };
 union{
 mutable const RefCountBaseGC*pNext;
 mutable const RefCountBaseGC*pNextRoot;
 };
 union{
 mutable const RefCountBaseGC*pPrev;
 mutable const RefCountBaseGC*pPrevRoot;
 };
 mutable UInt32 RefCount;
 void Increment() const{++RefCount;}
 unsigned Decrement() const{return ((--RefCount)&Mask_RefCount);}
private:
protected:
 virtual void ForEachChild_GC(Collector*,GcOp) const=0;
 virtual ~RefCountBaseGC();
 virtual void Finalize_GC();
private:
 bool IsRefCntZero() const{return (RefCount&Mask_RefCount) == 0;}
 void SetState(States c) const{
 RefCount=(RefCount& ~(Mask_State << Shift_State)) |
  (((UInt32)c&Mask_State) << Shift_State);
 }
 void ReleaseInternal() const;
private:
 void AddRef() const{
 Increment();
 SetState(State_InUse);
 RefCount&= ~Flag_ToBeFinalized;
 }
private:
 void Release() const;
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578, RefCountBaseGC::Release
template<int Stat> inline void RefCountBaseGC<Stat>::Release() const{
 if (IsRefCntZero())
 return;
 Decrement();
 ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class WeakProxy:public NewOverrideBase<Mem_Stat>{
public:
 void Release() const{
 if (--RefCount == 0)
 delete this;
 }
private:
 mutable int RefCount;
};
class GASRefCountBase:public GASRefCountBaseType{};
}}}
namespace Scaleform{namespace GFx{namespace AS3{namespace Abc{
 typedef ArrayLH_POD<UPInt,StatMV_VM_AbcFile_Mem> TOpCode;
typedef const TOpCode::ValueType*TOpCodeVTP;
}namespace Instances{namespace fl{
 class XMLList;
}}
class Multiname{};
class Object:public GASRefCountBase{
public:
 struct DynAttrsKey{struct HashFunctor{};};
 typedef HashLH<DynAttrsKey,Value,DynAttrsKey::HashFunctor> DynAttrsType;
 virtual CheckResult SetProperty(const Multiname&,const Value&);
 virtual CheckResult GetProperty(const Multiname&,Value&);
 virtual void GetDynamicProperty(AbsoluteIndex,Value&);
 virtual bool HasProperty(const Multiname&,bool);
 virtual void GetDescendants(Instances::fl::XMLList&,const Multiname&);
 virtual CheckResult DeleteProperty(const Multiname&);
 virtual void Call(const Value&,Value&,unsigned argc,const Value*const argv);
 virtual CheckResult ExecutePropertyUnsafe(const Multiname&,Value&,unsigned argc,const Value*);
 virtual void AS3Constructor(unsigned argc,const Value*);
 virtual void Construct(Value&,unsigned argc,const Value*,bool)=0;
protected:
 struct UserDataHolder:public NewOverrideBase<StatMV_VM_Instance_Mem>{};
private:
 SPtr<Traits> pTraits;
 DynAttrsType DynAttrs;
 UserDataHolder*pUserDataHolder;
};
class Class:public Object{};
class Instance:public AS3::Object{};
namespace Instances{namespace fl{
 class Object:public Instance{};
}}
}}}
namespace Scaleform{namespace GFx{
class InputEventsQueueEntry{
public:
 enum QueueEntryType{
 QE_Mouse,
 QE_Key,
 QE_Touch,
 QE_Gesture,
 QE_AnalogGamePad,
		QE_Accelerometer,
		QE_Geolocation,
		QE_Status
 } t;
 struct MouseEntry{};
 struct KeyEntry{};
 struct GamePadAnalogEntry{};
 struct TouchEntry{};
 struct GestureEntry{};
	struct AccelerometerEntry{};
	struct GeolocationEntry{
		int IdGeo;
		double Latitude,Longitude,Altitude;
		double HAccuracy,VAccuracy,Speed,Heading,Timestamp;
 };
	struct StatusEntry{};
 union Entry{
 MouseEntry mouseEntry;
 KeyEntry keyEntry;
 TouchEntry touchEntry;
 GestureEntry gestureEntry;
 GamePadAnalogEntry gamepadAnalogEntry;
		AccelerometerEntry accelerometerEntry;
		GeolocationEntry geolocationEntry;
		StatusEntry statusEntry;
 } u;
};
class InputEventsQueue{
public:
 typedef InputEventsQueueEntry QueueEntry;
protected:
 enum{Queue_Length=100};
 QueueEntry Queue[Queue_Length];
 UPInt StartPos;
 UPInt UsedEntries;
 PointF LastMousePos[1];
 UInt32 LastMousePosMask;
};
class MouseState{
protected:
 mutable WeakPtr<InteractiveObject> TopmostEntity;
 mutable WeakPtr<InteractiveObject> PrevTopmostEntity;
 mutable WeakPtr<InteractiveObject> ActiveEntity;
 mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
 unsigned CurButtonsState;
 unsigned PrevButtonsState;
 PointF LastPosition;
 unsigned mPresetCursorType;
 int WheelDelta;
 bool MouseMoved :1;
};
}}
namespace Scaleform{namespace GFx{namespace AS3{
namespace Instances{namespace fl_events{class Event;}}
namespace Instances{namespace fl_events{
 class EventDispatcher:public Instances::fl::Object{
 public:
 struct EventDispatcherImpl:public NewOverrideBase<StatMV_ActionScript_Mem>{};
 AS3::VM&VMRef;
 AutoPtr<EventDispatcherImpl> pImpl;
 };
}}
namespace Instances{namespace fl_display{class LoaderInfo;}}
namespace Instances{namespace fl_display{
 class DisplayObject:public Instances::fl_events::EventDispatcher{
 public:
 void SetLoaderInfo(LoaderInfo*);
 };
}}
}}}
namespace Scaleform{namespace Render{
class TreeShape:public TreeNode{};
}}
namespace Scaleform{namespace GFx{
class DisplayList:public NewOverrideBase<StatMV_MovieClip_Mem>{
public:
 class DisplayEntry{};
private:
 ArrayLH<DisplayEntry> DisplayObjectArray;
 struct DepthToIndexContainer:public NewOverrideBase<StatMV_MovieClip_Mem>{};
	mutable DepthToIndexContainer*DepthToIndexMap;
 mutable DisplayObject*pCachedChar;
 UInt16 ModId;
public:
 void AddEntryAtIndex(DisplayObjectBase*,UPInt,DisplayObjectBase*);
 UPInt GetCount() const{return DisplayObjectArray.GetSize();}
};
}}
namespace Scaleform{namespace GFx{
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObjContainer.h:24, AvmDisplayObjContainerBase
// src: PC_PDB_2019 (GetTopMostEntity absent; FillTabableArray is the sole virtual, shifting ExecuteInitActionFrameTags to +0xd8)
class AvmDisplayObjContainerBase:public AvmInteractiveObjBase{
public:
 virtual void FillTabableArray(InteractiveObject::FillTabableParams*) =0;
};
class DisplayObjContainer:public InteractiveObject{
protected:
 DisplayList mDisplayList;
 MovieDefRootNode*pRootNode;
public:
 virtual DisplayObjectBase*AddDisplayObject(const CharPosInfo&pos,const ASString&name,const ArrayLH<SwfEvent*,StatMD_Tags_Mem>*peventHandlers,const void*pinitSource,unsigned createFrame=unsigned(Scaleform::UInt32(0xffffffff)),
 UInt32 addFlags=0,
 CharacterCreateInfo*pcharCreateOverride=0,
 InteractiveObject*origChar=0);
 virtual void ExecuteImportedInitActions(MovieDef*);
 virtual Sprite*GetHitArea() const;
 virtual Sprite*GetHitAreaHolder() const;
 virtual void OnInsertionAsLevel(int);
 virtual void CreateAndReplaceDisplayObject(const CharPosInfo&,const ASString&,DisplayObjectBase**);
};
}namespace GFx{
namespace AS3{
class AvmDisplayObj :
 public NewOverrideBase<StatMV_ActionScript_Mem>,
 public AvmDisplayObjBase{
private:
 SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
 Instances::fl_display::DisplayObject*pAS3RawPtr;
protected:
 DisplayObject*pDispObj;
 const char*pClassName;
 VMAppDomain*AppDomain;
 UByte Flags;
private:
 virtual void Bind(DisplayObject*);
public:
 virtual void OnRemoved(bool);
 virtual unsigned CreateASInstance(bool);
 bool CreateASInstanceNoCtor();
 unsigned CallCtor(bool);
 virtual const char*GetDefaultASClassName() const;
 virtual String&GetASClassName(String*) const;
 inline Instances::fl_display::DisplayObject*GetAS3Obj() const;
 virtual void ForceShutdown();
 virtual void PropagateEvent(const Instances::fl_events::Event&,bool);
 virtual void OnAdded(bool);
};
inline AvmDisplayObj*ToAvmDisplayObj(DisplayObject*po){
 if (!po)
 return 0;
 return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}
inline Instances::fl_display::DisplayObject*AvmDisplayObj::GetAS3Obj() const{
 union{
 UPInt v;
 Instances::fl_display::DisplayObject*p;
 } u;
 u.p=(pAS3RawPtr)?pAS3RawPtr:pAS3CollectiblePtr.GetPtr();
 if (u.v& 1)
 u.v -= 1;
 return u.p;
}
}}namespace GFx{
namespace AS3{
class AvmInteractiveObj :
 public AvmDisplayObj,
 public AvmInteractiveObjBase{UInt8 MouseOverCnt;};
}}namespace GFx{
namespace AS3{
class AvmDisplayObjContainer :
 public AvmInteractiveObj,
 public AvmDisplayObjContainerBase{};
}}}
namespace Scaleform{namespace GFx{
class AvmSpriteBase:public AvmDisplayObjContainerBase{
public:
 virtual DisplayObjectBase*AddDisplayObject(const CharPosInfo&,const ASString&,const ArrayLH<SwfEvent*,StatMD_Tags_Mem>*,const void*,unsigned createFrame,UInt32,CharacterCreateInfo*,InteractiveObject*) =0;
 virtual void AdvanceFrame(bool,float) =0;
 virtual void ExecuteFrame0Events() =0;
 virtual void ExecuteFrameTags(unsigned frame) =0;
 virtual void ExecuteInitActionFrameTags(unsigned frame) =0;
};
class Sprite:public DisplayObjContainer{
public:
 void SetLoadedSeparately(bool);
 virtual void SetName(const ASString&);
 void ExecuteInitActionFrameTags(unsigned frame){
 if (HasAvmObject())
 GetAvmSprite()->ExecuteInitActionFrameTags(frame);
 }
private:
 inline AvmSpriteBase*GetAvmSprite(){return GetAvmObjImpl()->ToAvmSpriteBase();}
};
inline Sprite*DisplayObjectBase::CharToSprite_Unsafe(){return static_cast<Sprite*>(this);}
}namespace GFx{
namespace AS3{
class Stage:public DisplayObjContainer{
 Ptr<DisplayObjContainer> pRoot;
 Ptr<InteractiveObject> FrameCounterObj;
public:
 virtual void ExecuteFrame0Events();
 void SetRoot(DisplayObjContainer*proot){pRoot=proot;}
};
}}}
namespace Scaleform{namespace GFx{
class FontManagerStates:public RefCountBaseNTS<FontManagerStates,StatMV_Other_Mem>,public StateBag{};
}}
namespace Scaleform{namespace Render{
class ScreenToWorld{
private:
 float Sx,Sy;
 float LastX,LastY;
 Matrix4F MatProj;
 Matrix3F MatView;
 Matrix3F MatWorld;
 Matrix4F MatInvProj;
};
}namespace GFx{
class ASIntervalTimerIntf:public RefCountBase<ASIntervalTimerIntf,StatMV_ActionScript_Mem>{};
struct FocusGroupDescr{
 Ptr<Render::TreeShape> FocusRectNode;
 ArrayDH<Ptr<InteractiveObject>,StatMV_Other_Mem> TabableArray;
 mutable WeakPtr<InteractiveObject> LastFocused;
 Ptr<CharacterHandle> ModalClip;
 RectF LastFocusedRect;
 bool FocusRectShown;
};
class MovieImpl:public Movie{
public:
 typedef Matrix2F Matrix;
 struct LevelInfo{};
 struct ReturnValueHolder:public NewOverrideBase<StatMV_ActionScript_Mem>{};
 class DragState{
 public:
 InteractiveObject*pCharacter;
 InteractiveObject*pTopmostEntity;
 bool LockCenter;
 PointF BoundLT;
 PointF BoundRB;
 PointF CenterDelta;
 };
 struct StickyVarNode:public NewOverrideBase<StatMV_ActionScript_Mem>{};
 enum FlagsType{Flag_OptimizedAdvanceListInvalid=0x80000};
 ASStringManager*GetStringManager(){return pASMovieRoot->GetStringManager();}
 LoadQueueEntry*pLoadQueueHead;
 UInt32 LastLoadQueueEntryCnt;
 void InvalidateOptAdvanceList(){G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags,true);}
 Ptr<AmpStats> AdvanceStats;
 Render::TreeRoot*GetRenderRoot(){return pRenderRoot;}
 Value::ObjectInterface*pObjectInterface;
 MemoryHeap*pHeap;
 Ptr<MovieDefImpl> pMainMovieDef;
 InteractiveObject*pMainMovie;
 ArrayLH<LevelInfo,StatMV_Other_Mem> MovieLevels;
 List<MovieDefRootNode> RootMovieDefNodes;
 Ptr<StateBagImpl> pStateBag;
 Ptr<Render::TreeRoot> pRenderRoot;
 MovieDisplayHandle hDisplayRoot;
 Ptr<Render::TreeContainer> pTopMostRoot;
 GFx::Viewport mViewport;
 float ViewScaleX,ViewScaleY;
 float ViewOffsetX,ViewOffsetY;
 RectF VisibleFrameRect;
 RectF SafeRect;
 Matrix ViewportMatrix;
 Render::ScreenToWorld ScreenToWorld;
 mutable Ptr<Log> pCachedLog;
 Ptr<UserEventHandler> pUserEventHandler;
 Ptr<FSCommandHandler> pFSCommandHandler;
 Ptr<ExternalInterface> pExtIntfHandler;
 Ptr<FontManagerStates> pFontManagerStates;
 ExternalLibPtr*pXMLObjectManager;
 UInt64 TimeElapsed;
 float TimeRemainder;
 float FrameTime;
 unsigned ForceFrameCatchUp;
 GFx::InputEventsQueue			InputEventsQueue;
 Color BackgroundColor;
 MouseState mMouseState[1];
 unsigned MouseCursorCount;
 void*UserData;
 KeyboardState KeyboardStates[1];
protected:
 ReturnValueHolder*pRetValHolder;
public:
 UInt32 InstanceNameCount;
 DragState CurrentDragStates[1];
 ASStringHash<StickyVarNode*> StickyVariables;
 ArrayLH<Ptr<InteractiveObject>,StatMV_Other_Mem> TopmostLevelCharacters;
 UInt64 StartTickMs,PauseTickMs;
 ArrayLH<Ptr<ASIntervalTimerIntf>,StatMV_Other_Mem> IntervalTimers;
 int LastIntervalTimerId;
 Ptr<Render::TreeContainer> FocusRectContainerNode;
 FocusGroupDescr FocusGroups[16];
 unsigned FocusGroupsCnt;
 UInt8 FocusGroupIndexes[16];
 InteractiveObject*pPlayListHead;
 InteractiveObject*pPlayListOptHead;
 InteractiveObject*pUnloadListHead;
 UInt32 Flags;
};
}template<class Allocator> class FixedBitSetBase{
protected:
 UByte*pData;
 unsigned BitsCount;
};
template<int SID=Stat_Default_Mem> class FixedBitSetLH:public FixedBitSetBase<AllocatorLH<UByte,SID> >{};
namespace GFx{
namespace AS3{
class AvmSprite :
 public AvmDisplayObjContainer,
 public AvmSpriteBase{
public:
 FixedBitSetLH<StatMV_ActionScript_Mem> InitActionsExecuted;
 enum{
 Flag_ButtonMode=0x01,
 Flag_NeedExecuteFrame=0x02,
 Flag_ChildrenCreated=0x04
 };
 UInt8 Flags;
public:
 bool IsChildrenCreatedFlagSet() const{return (Flags&Flag_ChildrenCreated) != 0;}
};
inline AvmSprite*ToAvmSprite(InteractiveObject*po){
 return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(po->GetAvmObjImpl()));
}
class FlashUI{
public:
 enum StateType{sError,sBreakpoint,sPreStep,sStep};
 virtual ~FlashUI();
protected:
 StateType State;
};
class VSBase{
public:
 typedef Value ValueType;
protected:
 ValueType*pCurrent;
 ValueType*pStack;
};
class ValueStack:public VSBase{
public:
 struct Page{};
private:
 Page*pCurrentPage;
 Page*pReserved;
};
class VRFBase{
public:
 typedef Value ValueType;
protected:
 UInt16 ReservedNum;
 ValueType*pRF;
};
class ValueRegisterFile:public VRFBase{
public:
 struct Page{};
private:
 UInt16 MaxReservedPageSize;
 Page*pCurrentPage;
 Page*pReserved;
};
class VMFile:public GASRefCountBase{};
class VMAbcFile:public VMFile{};
typedef ValueRegisterFile RegistersType;
class CallFrame:public NewOverrideBase<StatMV_VM_CallFrame_Mem>{
private:
 bool DiscardResult;
 UPInt ScopeStackBaseInd;
 mutable Abc::TOpCodeVTP CP;
 RegistersType*pRegisterFile;
 MemoryHeap*pHeap;
 VMAbcFile*pFile;
 Abc::MbiInd MBIIndex;
 const ScopeStackType*pSavedScope;
 const Traits*OriginationTraits;
 ScopeStackType*pScopeStack;
 Value*PrevInitialStackPos;
 SPtr<Instances::fl::Namespace> DefXMLNamespace;
 Value*PrevFirstStackPos;
 Value Invoker;
};
class XMLSupport:public GASRefCountBase{};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:1033, VM
// src: PC_PDB_2019 (no TraitsByteArray, AliasClass, or ClassAlias members)
class VM:public NewOverrideBase<StatMV_VM_VM_Mem>{
 friend class Stage;
public:
 virtual ~VM();
private:
 int ExecuteCode(unsigned max_stack_depth);
public:
 typedef ValueStack OpStackType;
 typedef ArrayPagedCC<CallFrame,6,64,StatMV_VM_VM_Mem> CallStackType;
 void OutputError(const Value&);
 bool IsException() const{return HandleException;}
 void IgnoreException(){HandleException=false;}
 void OutputAndIgnoreException(){
 IgnoreException();
 OutputError(ExceptionObj);
 ExceptionObj.SetUndefined();
 }
 Class*GetClass(const StringDataPtr&,VMAppDomain&);
private:
 class GCGuard{};
public:
 VMAppDomain&GetCurrentAppDomain() const{return*CurrentDomain;}
private:
 bool Initialized;
 AS3::StringManager&StringManagerRef;
 GCGuard GC;
 FlashUI&UI;
 int InInitializer;
 MemoryHeap*const MHeap;
 SPtr<XMLSupport> XMLSupport_;
 OpStackType OpStack;
 RegistersType RegisterFile;
 ScopeStackType ScopeStack;
 bool HandleException;
 Value ExceptionObj;
 TGlobalObjects GlobalObjects;
 CallStackType CallStack;
 SPtr<VMAppDomain> SystemDomain;
 SPtr<VMAppDomain> CurrentDomain;
};
}}namespace GFx{
namespace AS3{
class MemoryContextImpl:public MemoryContext{};
class ASVM:public VM{
private:
 bool _constructInstance(SPtr<Object>&,Object*,unsigned argc,const Value*);
public:
 template<class T> bool ConstructInstance(SPtr<T>&pobj,Object*classObj,
   unsigned argc=0,const Value*argv=0){
 return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj),classObj,argc,argv);
 }
};
class EventChains{};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.h:411, MovieRoot
// src: PC_PDB_2019 (no MovieDefImpl::ReleaseNotifier base)
class MovieRoot:public ASMovieRootBase,
  public FlashUI,
  public KeyboardState::IListener{
 friend class Stage;
protected:
 struct MemContextPtr:public Ptr<MemoryContextImpl>{};
 MemContextPtr MemContext;
 AutoPtr<ASVM> pAVM;
public:
 enum ActionLevel{AL_Highest=0,AL_High=1,AL_Frame=3,AL_Total=7};
 Value ExternalIntfRetVal;
protected:
 unsigned NumAdvancesSinceCollection;
 ASStringHash<Value>*pInvokeAliases;
public:
 struct ActionEntry:public NewOverrideBase<StatMV_ActionScript_Mem>{};
protected:
 struct ActionQueueEntry{
 ActionEntry*pActionRoot;
 ActionEntry*pInsertEntry;
 ActionEntry*pLastEntry;
 };
 struct ActionQueueType{
 ActionQueueEntry Entries[AL_Total];
 int ModId;
 ActionEntry*pFreeEntry;
 unsigned FreeEntriesCount;
 MemoryHeap*pHeap;
 };
 ActionQueueType ActionQueue;
 EventChains mEventChains;
 Ptr<Stage> pStage;
 StringManager BuiltinsMgr;
 unsigned ASFramesToExecute;
public:
 void ExecuteActionQueue(ActionLevel);
 Sprite*CreateMovieClip(TimelineDef*,MovieDefImpl*,InteractiveObject*,ResourceId,bool);
 ASVM*GetAVM() const{return pAVM.GetPtr();}
 void IncASFramesCnt(unsigned i){ASFramesToExecute += i;}
};
inline MovieRoot*ToAS3Root(GFx::MovieImpl*pm){return static_cast<MovieRoot*>(pm->pASMovieRoot.GetPtr());}
namespace Instances{namespace fl_display{
 class LoaderInfo:public Instances::fl_events::EventDispatcher{
 public:
 void SetContent(DisplayObject*c){Content=c;}
 protected:
 UInt32 BytesTotal;
 SPtr<DisplayObject> Content;
 };
}}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_AvmStage.cpp:181, Stage::ExecuteFrame0Events
void Stage::ExecuteFrame0Events() {
 AS3::MovieRoot* pas3Root = ToAS3Root(GetMovieImpl());
 Ptr<Sprite> prootMovie = *static_cast<MovieRoot*>(GetASMovieRoot())->
 CreateMovieClip(pDefImpl->GetDataDef(), pDefImpl, this, ResourceId(0), true);
 if (!prootMovie) { return ; }
 prootMovie->SetLoaded();
 prootMovie->SetMouseDisabledFlag(true);
 prootMovie->ExecuteInitActionFrameTags(0);
 prootMovie->SetName(GetMovieImpl()->GetStringManager()->CreateConstString("root1"));
 prootMovie->SetTimelineObjectFlag(true);
 SetRoot(prootMovie);
 SetFOV(55.0f);
 prootMovie->SetFOV(55.0f);
 Ptr<Render::TreeContainer> node = GetRenderContainer();
 mDisplayList.AddEntryAtIndex(this, unsigned(mDisplayList.GetCount()), prootMovie);
 GetMovieImpl()->GetRenderRoot()->Insert(0, node);
 prootMovie->SetParent(this);
 prootMovie->AddToPlayList();
 pas3Root->IncASFramesCnt(ToAvmDisplayObj(this)->CreateASInstance(false));
 SPtr<AS3::Object> _class = pas3Root->GetAVM()->GetClass("flash.display.LoaderInfo", pas3Root->GetAVM()->GetCurrentAppDomain());
 if (_class) {
 AS3::Instances::fl_display::DisplayObject* as3obj = ToAvmDisplayObj(this)->GetAS3Obj();
 SPtr<Instances::fl_display::LoaderInfo> ploaderInfo;
 if (pas3Root->GetAVM()->ConstructInstance(ploaderInfo, _class) && as3obj) {
 as3obj->SetLoaderInfo(ploaderInfo);
 ploaderInfo->SetContent(as3obj);
 }
 }
 ToAvmDisplayObj(prootMovie)->CreateASInstanceNoCtor();
 if (_class) {
 AS3::Instances::fl_display::DisplayObject* as3obj = ToAvmDisplayObj(prootMovie)->GetAS3Obj();
 SPtr<Instances::fl_display::LoaderInfo> ploaderInfo;
 if (pas3Root->GetAVM()->ConstructInstance(ploaderInfo, _class) && as3obj) {
 as3obj->SetLoaderInfo(ploaderInfo);
 ploaderInfo->SetContent(as3obj);
 }
 }
 pas3Root->IncASFramesCnt(ToAvmDisplayObj(prootMovie)->CallCtor(false));
 if (!ToAvmSprite(prootMovie)->IsChildrenCreatedFlagSet())
 prootMovie->ExecuteFrame0Events();
 DisplayObjContainer::ExecuteFrame0Events();
 ToAS3Root(GetMovieImpl())->ExecuteActionQueue(MovieRoot::AL_Highest);
 ToAS3Root(GetMovieImpl())->ExecuteActionQueue(MovieRoot::AL_High);
 while (pas3Root->ASFramesToExecute > 0) {
 unsigned cnt = pas3Root->ASFramesToExecute;
 pas3Root->ASFramesToExecute=0;
 pas3Root->pAVM->ExecuteCode(cnt);
 if (pas3Root->pAVM->IsException()) {
 pas3Root->pAVM->OutputAndIgnoreException();
 FrameCounterObj->SetExecutionAborted();
 }
 }
 if (prootMovie->GetParent())
 ToAvmSprite(prootMovie)->OnAdded(true);
 GetMovieImpl()->InvalidateOptAdvanceList();
 FrameCounterObj->AdvanceFrame(true, 0);
 ToAS3Root(GetMovieImpl())->ExecuteActionQueue(MovieRoot::AL_Frame);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:159, ASVM::_constructInstance
// @f4-second-body 0x1420dbef0
bool ASVM::_constructInstance(SPtr<Object> &pobj, Object* classObj,
  unsigned argc, const Value* argv) {
 Value v;
 classObj->Construct(v, argc, argv, true);
 if (!IsException() && !v.IsNullOrUndefined()) {
 pobj = v.GetObject();
 return true;
 }
 pobj=0;
 if (IsException())
 IgnoreException();
 return false;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.cpp:1320, MovieRoot::CreateMovieClip
// @f4-second-body 0x14208a590
Sprite* MovieRoot::CreateMovieClip(TimelineDef* pdef, MovieDefImpl* pdefImpl, InteractiveObject* parent, ResourceId id,
   bool loadedSeparately) {
 CharacterCreateInfo ccinfo(pdef, pdefImpl);
 DisplayObjectBase* pdo = GetASSupport()->CreateCharacterInstance
 (GetMovieImpl(), ccinfo, parent, id, CharacterDef::Sprite);
 Sprite* pspr = pdo->CharToSprite_Unsafe();
 pspr->SetLoadedSeparately(loadedSeparately);
 pspr->SetMovieClipFlag();
 return pspr;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:160, Value::ReleaseWeakRef
// @f4-second-body 0x1420c6b30
void Value::ReleaseWeakRef() {
 Bonus.pWeakProxy->Release();
 Bonus.pWeakProxy=0;
 value.VS._1.VObj=0;
 value.VS._2.VObj=0;
 SetWeakRef(false);
 SetKind(kUndefined);
}
}}}
}   // namespace f4m_142097590

// @f4 0x142097b20
namespace f4m_142097b20 {
extern void FUN_142078190(void *, const void *, void *);
extern void FUN_14209ed00(void *, const void *, void *);
extern void FUN_14208ecc0(void *, size_t);
extern void FUN_14210ebf0(void *);
extern void FUN_14210ec90(void *);
extern void FUN_1420c6790(void *);
extern void FUN_1421aca00(void *);
namespace Scaleform {
struct MemoryHeap {
  struct Methods {
    void *preceding[10];
    void *(*Alloc)(MemoryHeap *, size_t, const unsigned *);
    void *alignedAlloc;
    void (*Free)(MemoryHeap *, void *);
  };
  Methods *methods;
};
namespace GFx {
struct ASStringNode {
  char nodeData[24];
  unsigned RefCount;
};
struct GCObject {
  char objectData[32];
  unsigned RefCount;
};
class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *ptr;
    size_t bits;
  } mValue;
  size_t DataAux;
  enum Types {
    Undefined,
    String = 6,
    StringW,
    Object,
    Array,
    DisplayObject,
    Closure,
    Managed = 0x40
  };
  bool IsManaged() const { return ((Type >> 6) & 1) != 0; }
  int GetType() const { return Type & 0x8f; }
  Value() : pObjectInterface(0), Type(Undefined) {}
  void AddManaged() {
    void *p = mValue.ptr;
    switch (GetType()) {
    case String:
      ++static_cast<ASStringNode *>(p)->RefCount;
      break;
    case StringW:
      FUN_14210ebf0(static_cast<char *>(p) - 24);
      break;
    case Closure:
      p = reinterpret_cast<void *>(reinterpret_cast<size_t>(p) & ~size_t(2));
    case Object:
    case Array:
    case DisplayObject: {
      auto *o = static_cast<GCObject *>(p);
      o->RefCount = (o->RefCount + 1) & 0x8fbfffff;
      break;
    }
    }
  }
  Value(const Value &rhs)
      : pObjectInterface(0), Type(rhs.Type), mValue(rhs.mValue),
        DataAux(rhs.DataAux) {
    if (rhs.IsManaged()) {
      pObjectInterface = rhs.pObjectInterface;
      AddManaged();
    }
  }
  ~Value() {
    if (IsManaged()) {
      void *p = mValue.ptr;
      switch (GetType()) {
      case String:
        if (!--static_cast<ASStringNode *>(p)->RefCount)
          FUN_1421aca00(p);
        break;
      case StringW:
        FUN_14210ec90(static_cast<char *>(p) - 24);
        break;
      case Closure:
        p = reinterpret_cast<void *>(reinterpret_cast<size_t>(p) & ~size_t(2));
      case Object:
      case Array:
      case DisplayObject: {
        auto *o = static_cast<GCObject *>(p);
        if (o->RefCount & 0x3fffff) {
          --o->RefCount;
          FUN_1420c6790(o);
        }
        break;
      }
      }
      pObjectInterface = 0;
    }
    Type = Undefined;
  }
};
struct FunctionHandler {
  struct Params {
    Value *pRetVal;
    void *pMovie;
    const Value *pThis;
    Value *pArgsWithThis, *pArgs;
    unsigned ArgCount;
    void *pUserData;
  };
  virtual ~FunctionHandler();
  virtual void Call(const Params &) = 0;
};
struct MovieRoot {
  void *state[2];
  void *pMovie;
};
namespace AS3 {
class Value {
  size_t words[4];
};
struct VM {
  char state[0x2d0];
  MovieRoot *pMovieRoot;
};
struct Traits {
  char traitData[0x80];
  VM *pVM;
};
class UserDefinedFunction {
  char objectData[0x28];
  Traits *pTraits;
  char functionData[0x18];
  FunctionHandler *pHandler;
  void *pUserData;
  void ExecuteImpl(const Value &_this, Value &result, unsigned argc,
                   const Value *argv) const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
extern Scaleform::MemoryHeap *DAT_146577eb0;
namespace Scaleform {
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <class T, int N> struct AllocatorGH_CPP {
  static void Construct(void *p, const T &v) { new (p) T(v); }
};
template <class T, class Alloc, class Policy> class ArrayDataBase {
public:
  T *data;
  size_t size;
  Policy policy;
  ArrayDataBase() : data(0), size(0) { policy.Capacity = 0; }
  void Reserve(const void *, size_t requested) {
    if (!requested) {
      if (data) {
        DAT_146577eb0->methods->Free(DAT_146577eb0, data);
        data = 0;
      }
      policy.Capacity = 0;
      return;
    }
    size_t rounded = (requested + 3) & ~size_t(3);
    unsigned sid = 2;
    T *buffer = static_cast<T *>(DAT_146577eb0->methods->Alloc(
        DAT_146577eb0, rounded * sizeof(T), &sid));
    if (data) {
      size_t keep = size < rounded ? size : rounded;
      for (size_t i = 0; i < keep; ++i) {
        new (buffer + i) T(data[i]);
        data[i].~T();
      }
      for (size_t i = keep; i < size; ++i)
        data[i].~T();
      if (data)
        DAT_146577eb0->methods->Free(DAT_146577eb0, data);
    }
    data = buffer;
    policy.Capacity = rounded;
  }

  void ResizeNoConstruct(const void *heap, size_t count) {
    if (count < size) {
      FUN_14208ecc0(data + count, size - count);
      if (count < (policy.Capacity >> 1))
        Reserve(heap, count);
    } else if (count > policy.Capacity)
      Reserve(heap, count + (count >> 2));
    size = count;
  }
};
template <class T, class A, class P>
class ArrayData : public ArrayDataBase<T, A, P> {
public:
  void PushBack(const T &v) {
    this->ResizeNoConstruct(this, this->size + 1);
    A::Construct(this->data + this->size - 1, v);
  }
  ~ArrayData() {
    FUN_14208ecc0(this->data, this->size);
    if (this->data)
      DAT_146577eb0->methods->Free(DAT_146577eb0, this->data);
  }
};
template <class T, class A, class P> class ArrayBase {
public:
  ArrayData<T, A, P> Data;
  void PushBack(const T &v) { Data.PushBack(v); }
  T *GetData() { return Data.data; }
  size_t GetSize() const { return Data.size; }
};
} // namespace Scaleform
typedef Scaleform::ArrayBase<
    Scaleform::GFx::Value, Scaleform::AllocatorGH_CPP<Scaleform::GFx::Value, 2>,
    Scaleform::ArrayDefaultPolicy>
    ValueArray;
// src: PC_PDB_2019 0x142097b20
void Scaleform::GFx::AS3::UserDefinedFunction::ExecuteImpl(
    const AS3::Value &_this, AS3::Value &result, unsigned argc,
    const AS3::Value *argv) const {
  using namespace Scaleform::GFx;
  ValueArray args;
  GFx::Value thisValue, returnValue;
  AS3::VM *vm = pTraits->pVM;
  MovieRoot *root = vm->pMovieRoot;
  FUN_142078190(root, &_this, &thisValue);
  args.PushBack(thisValue);
  for (unsigned i = 0; i < argc; ++i) {
    GFx::Value arg;
    FUN_142078190(root, argv + i, &arg);
    args.PushBack(arg);
  }
  FunctionHandler::Params params;
  void *movie = vm->pMovieRoot->pMovie;
  params.pRetVal = &returnValue;
  params.pMovie = movie;
  params.pThis = &thisValue;
  params.pArgs = argc ? args.GetData() + 1 : 0;
  params.pArgsWithThis = args.GetData();
  params.ArgCount = unsigned(args.GetSize() - 1);
  params.pUserData = pUserData;
  pHandler->Call(params);
  if (returnValue.GetType() != GFx::Value::Undefined)
    FUN_14209ed00(root, &returnValue, &result);
}
}   // namespace f4m_142097b20

// @f4 0x142097ef0
namespace f4m_142097ef0 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount; // +0x08

    void AddRef() const { ++RefCount; }
    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(T* p) {
        if (p)
            p->AddRef();
        pObject = p;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
};

struct Action {
    virtual ~Action();
    virtual void Execute(void* target); // +0x08
};

struct ActionList {
    Action** pActions; // +0x00
    unsigned int Count; // +0x08
};

struct DefObj {
    virtual ~DefObj();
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
    virtual bool GetActions(ActionList* out, unsigned int frame); // +0x60
};

struct TargetObj : public RefCountNTSImpl {
    char pad10[0x100];
    DefObj* pDef; // +0x110
};

struct Runner_142097ef0 {
    char pad00[0x18];
    TargetObj* pTarget; // +0x18
    char pad20[0x38];
    unsigned char* Bitset; // +0x58

    void RunFrame_142097ef0(unsigned int frame);
};

void Runner_142097ef0::RunFrame_142097ef0(unsigned int frame) {
    unsigned __int64 byteIdx = static_cast<unsigned __int64>(frame) >> 3;
    unsigned int bitIdx = frame & 7;
    if ((Bitset[byteIdx] & (1 << bitIdx)) == 0) {
        Ptr<TargetObj> guard(pTarget);
        ActionList list;
        list.pActions = 0;
        list.Count = 0;
        if (pTarget->pDef->GetActions(&list, frame) && list.Count) {
            for (unsigned int i = 0; i < list.Count; ++i) {
                list.pActions[i]->Execute(pTarget);
            }
            Bitset[byteIdx] |= static_cast<unsigned char>(1 << bitIdx);
        }
    }
}

}
}   // namespace f4m_142097ef0
