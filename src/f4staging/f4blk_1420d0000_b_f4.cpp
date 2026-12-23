// src/f4staging/f4blk_1420d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1420db0e0
namespace f4m_1420db0e0 {
// src: PC_PDB_2019 0x1420db0e0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template and its delete operator)
    template <int IdTag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr);
    };

    // src: PDB 1.10.155 (class, the base of the reference-counted wide string storage)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        unsigned char unknown008[0x10];
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the string node: data pointer, reference count, ReleaseNode)
        class ASStringNode
        {
        public:
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            unsigned char unknown008[0x10];
            int RefCount;
        };

        // src: PDB 1.10.155 (class, the wide string storage with its data pointer after the reference-counting base)
        class MovieImpl;

        class WideStringStorage : public RefCountVImpl
        {
        public:
            const wchar_t* pData;
        };

        namespace AS3
        {
            class Value
            {
            public:
                unsigned char unknown000[0x20];
            };

            template <int IdTag>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount (low 22 bits are the count), Decrement, IsRefCntZero, ReleaseInternal)
            template <int IdTag>
            class RefCountBaseGC : public NewOverrideBase<IdTag>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<IdTag>*, void (*)(RefCountCollector<IdTag>*, const RefCountBaseGC<IdTag>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void Release_Unsafe() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class, the AS3 object)
            class Object : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x18];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (class, the sparse array: the element count first, At)
                class SparseArray
                {
                public:
                    unsigned GetSize() const { return Length; }
                    const Value& At(unsigned __int64 index) const;

                    unsigned Length;
                    unsigned char unknown004[0x1c];
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, the AS3 Array instance: its sparse array after the object part)
                    class Array : public Object
                    {
                    public:
                        unsigned GetSize() const { return A.GetSize(); }
                        const Value& At(unsigned index) const { return A.At(index); }

                        Impl::SparseArray A;
                    };
                }
            }
        }

        // src: PDB 1.10.155 (class, the movie root's value conversion)
        class ASMovieRootBase
        {
        public:
            unsigned char unknown000[0x10];
        };

        class Value;

        namespace AS3
        {
            class MovieRoot : public ASMovieRootBase
            {
            public:
                void ASValue2GFxValue(const AS3::Value& value, GFx::Value* pdestVal) const;
            };
        }

        // src: PDB 1.10.155 (class, member pASMovieRoot)
        class MovieImpl
        {
        public:
            unsigned char unknown000[0x18];
            ASMovieRootBase* pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, the public value: object interface, type and data)
        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0,
                VT_String = 6,
                VT_StringW = 7,
                VT_Object = 8,
                VT_Array = 9,
                VT_DisplayObject = 10,
                VT_Closure = 11,

                VT_TypeMask = 0x8F,
                VTC_ManagedBit = 0x40
            };

            // src: PDB 1.10.155 (class, the object interface: movie, VisitElements and the release of a managed value)
            class ObjectInterface
            {
            public:
                // src: PDB 1.10.155 (class, the array visitor)
                class ArrVisitor
                {
                public:
                    virtual ~ArrVisitor();
                    virtual void Visit(unsigned idx, const Value& val) = 0;
                };

                void VisitElements(void* pdata, ArrVisitor* visitor, unsigned idx, int count) const;

                void ObjectRelease(Value* val, void* pobj)
                {
                    switch (val->GetType())
                    {
                    case Value::VT_String:
                        {
                            ASStringNode* ps = (ASStringNode*)(((unsigned char*)pobj) - offsetof(ASStringNode, pData));
                            ps->Release();
                        }
                        break;
                    case Value::VT_StringW:
                        {
                            WideStringStorage* pws = (WideStringStorage*)(((unsigned char*)pobj) - offsetof(WideStringStorage, pData));
                            pws->Release();
                        }
                        break;
                    case Value::VT_DisplayObject:
                    case Value::VT_Object:
                    case Value::VT_Array:
                        ((AS3::Object*)pobj)->Release_Unsafe();
                        break;
                    case Value::VT_Closure:
                        ((AS3::Object*)((unsigned __int64)pobj & ~(unsigned __int64)2))->Release_Unsafe();
                        break;
                    default:
                        break;
                    }
                }

                unsigned char unknown000[8];
                MovieImpl* pMovieImpl;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VT_TypeMask); }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = 0;
            }

            ObjectInterface* pObjectInterface;
            unsigned Type;
            void* mValue;
            unsigned __int64 DataAux;
        };

        void Value::ObjectInterface::VisitElements(void* pdata, ArrVisitor* visitor, unsigned idx, int count) const
        {
            AS3::Instances::fl::Array* arr = (AS3::Instances::fl::Array*)(AS3::Object*)pdata;
            AS3::MovieRoot* root = static_cast<AS3::MovieRoot*>(pMovieImpl->pASMovieRoot);

            unsigned sz = (unsigned)arr->GetSize();
            if (idx >= sz)
                return;
            if (count < 0)
                count = (sz - idx);

            Value val;
            unsigned eidx = (sz < idx + count) ? sz : idx + count;

            for (unsigned i = idx; i < eidx; i++)
            {
                const AS3::Value& asval = arr->At(i);
                root->ASValue2GFxValue(asval, &val);
                visitor->Visit(i, val);
            }
        }
    }
}
}   // namespace f4m_1420db0e0

// @f4 0x1420db210
namespace f4m_1420db210 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (preprocessed with Shipping x64 defines; GFX_AS2_SUPPORT,
//      GFX_AS_ENABLE_GFXVALUE_CLEANUP, GFX_SOUND_FMOD, SF_ENABLE_SOCKETS, and video addon off; 1 mouse, 1 keyboard)
// src: PC_PDB_2019 0x1420db210 (Scaleform::GFx::Value::ObjectInterface::VisitMembers; SF_AS3_NAME_IN_SLOTINFO off
//      in SlotInfo; BuiltinTraitsType omits Traits_ByteArray and Traits_Vector_{int,uint,double,String};
//      MovieRoot omits MovieDefImpl::ReleaseNotifier base)
// Note: 5 required same-TU .cpp sibling bodies tagged as second-body below (all 5 byte-exact at their own addresses).
// Note: All 13 unions in this file (named and anonymous) are verbatim from Scaleform GFx 4.3.28.
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { typedef double  Double; }
namespace Scaleform {
template<class T> class AtomicValueBase { };
}
namespace Scaleform {
enum StatBasicValues { Stat_Default_Mem = 2 };
enum StatGroup
{};
}
namespace Scaleform {
template<class T> struct ListNode { };
}
namespace Scaleform {
class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { };
}
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> {
public:
  struct HeapDesc { };
  struct LimitHandler { };
protected:
  virtual ~MemoryHeap() ;
public:
  virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
  virtual void DestroyArena(UPInt arena) = 0;
  virtual bool ArenaIsEmpty(UPInt arena) = 0;
  virtual MemoryHeap* CreateHeap(const char* name,
                  const HeapDesc& desc) = 0;
  virtual void    SetLimitHandler(LimitHandler* handler) = 0;
  virtual void    SetLimit(UPInt newLimit) = 0;
  virtual void    AddRef() = 0;
  virtual void    Release() = 0;
  virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
  virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
  virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory {
public:
  static MemoryHeap *pGlobalHeap;
  static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat> class NewOverrideBase {
public:
       void operator delete(void *p) { Scaleform::Memory::Free(p); }
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore {
protected:
  int    RefCount;
public:
   virtual ~RefCountImplCore();
};
class RefCountNTSImplCore {
protected:
  mutable int    RefCount;
public:
   virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore {
public:
   void    Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl {
protected:
  mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType> class RefCountBaseStatImpl : public Base { };
template<class C, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> { };
template<class C> class Ptr {
protected:
  C   *pObject;
public:
  inline C* GetPtr() const               { return pObject; }
  inline C* operator -> ()  const        { return pObject; }
  inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T> class RectData { };
template <class T> class Rect : public RectData<T> { };
}}
namespace Scaleform { namespace Render {
template <typename T> class Matrix2x4Data { };
}}
namespace Scaleform { namespace GFx {
enum StatMovieView {
 StatMV_MovieClip_Mem = 322, StatMV_ActionScript_Mem = 323, StatMV_Other_Mem = 327, StatMV_VM = 328,
 StatMV_VM_SlotInfo_Mem = 332, StatMV_VM_SlotInfoHash_Mem = 333, StatMV_VM_Instance_Mem = 337,
 StatMV_VM_AbcFile_Mem = 338
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem> class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseDH { };
template<class T> class ConstructorPOD { };
template<class T> class ConstructorMov { };
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
  typedef T                                           ValueType;
  ValueType*  Data;
  UPInt       Size;
  SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class ArrayData> class ArrayBase {
public:
  typedef typename ArrayData::ValueType       ValueType;
  UPInt   GetSize()       const       { return Data.Size;  }
  const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
protected:
  ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
}
namespace Scaleform { class String { }; }
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem> {
public:
  class IListener { };
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase {
public:
  typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
  struct ConstIterator {
    const C*    operator -> () const { return &pHash->E(Index).Value; }
    void    operator ++ () {
      if (Index <= (SPInt)pHash->pTable->SizeMask) {
        Index++;
        while ((UPInt)Index <= pHash->pTable->SizeMask &&
          pHash->E(Index).IsEmpty()) { Index++; }
      }
    }
    bool    IsEnd() const {
      return (pHash == 0) ||
        (pHash->pTable == 0) ||
        (Index > (SPInt)pHash->pTable->SizeMask);
    }
  public:
    ConstIterator(const SelfType* h, SPInt index)
      : pHash(h), Index(index)
    { }
  protected:
    const SelfType* pHash;
    SPInt           Index;
  };
  struct Iterator : public ConstIterator {
  public:
    Iterator(const SelfType* h, SPInt index)
      : ConstIterator(h, index)
    { }
  };
  Iterator    Begin() {
    if (pTable == 0)
      return Iterator(0, 0);
    UPInt  i0 = 0;
    while (i0 <= pTable->SizeMask && E(i0).IsEmpty()) { i0++; }
    return Iterator(this, i0);
  }
  ConstIterator   Begin() const   { return const_cast<SelfType*>(this)->Begin();     }
private:
  const Entry& E(UPInt index) const { return *(((Entry*) (pTable + 1)) + index); }
  struct TableType {
    UPInt EntryCount;
    UPInt SizeMask;
  };
  TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     int SID = Stat_Default_Mem,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> { };
template<class C, class U, class HashF> struct HashNode {
  C   First;
  U   Second;
  struct NodeHashF { };
  struct NodeAltHashF { };
};
template<class C, class HashF> class HashsetNodeEntry { };
template<class C, class HashF> class HashsetCachedNodeEntry {
public:
  SPInt NextInChain;
  UPInt HashValue;
  C     Value;
  bool    IsEmpty() const            { return NextInChain == -2;  }
};
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     class Allocator = AllocatorGH<C>,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
     class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
       typename HashNode::NodeAltHashF, Allocator,
       Entry> >
class Hash {
public:
  Container   mHash;
public:
  typedef typename Container::ConstIterator   ConstIterator;
  inline ConstIterator   Begin() const        { return mHash.Begin(); }
};
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     int SID = Stat_Default_Mem,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem> class HashUncachedLH
  : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
          HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
}
namespace Scaleform { namespace GFx {
class   ASStringManager;
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51, ASStringNode (verbatim union)
struct ASStringNode {
  const char*         pData;
  ASStringManager*    pManager;
  union {
    ASStringNode*   pLower;
    ASStringNode*   pNextAlloc;
  };
  UInt32              RefCount;
  void    AddRef() { RefCount++; }
  void    Release() {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void    ReleaseNode();
};
struct ASStringNodeHolder {
  ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
  ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder {
public:
  explicit ASConstString(ASStringNode *pnode)
  : ASStringNodeHolder(pnode) { }
public:
  const char* ToCStr() const          { return pNode->pData; }
};
class ASString : public ASConstString {
public:
  explicit ASString(ASStringNode *pnode)
  : ASConstString(pnode) { pNode->AddRef(); }
  ~ASString() { pNode->Release(); }
};
}}
namespace Scaleform { namespace Render {
  template <typename T> class Matrix3x4Data { };
  template <typename T> class Matrix3x4 : public Matrix3x4Data<T> { };
}}
namespace Scaleform { namespace GFx {
class ResourceId { };
class FileTypeConstants { };
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem> { };
class StateBag : public FileTypeConstants {
protected:
  virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived> class LogBase {
public:
  virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl { class Context; }
  using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry { };
class Context {
public:
  typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport { };
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry { };
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Value {
  friend class MovieImpl;
protected:
  enum ValueTypeControl {
    VTC_ConvertBit      = 0x80,
    VTC_ManagedBit      = 0x40,
    VTC_OrphanedBit     = 0x20,
    VTC_TypeMask        = VTC_ConvertBit | 0x0F,
  };
  class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem> {
  public:
    class ObjVisitor {
    public:
      virtual ~ObjVisitor() ;
      virtual bool    IncludeAS3PublicMembers() const  ;
      virtual void    Visit(const char* name, const Value& val) = 0;
    };
    virtual ~ObjectInterface() ;
    void ObjectRelease(Value* val, void* pobj);
    void VisitMembers(void* pdata, ObjVisitor* visitor, bool isdobj) const;
    MovieImpl*  GetMovieImpl() const { return pMovieRoot; }
  protected:
    MovieImpl*   pMovieRoot;
  };
public:
  enum ValueType {
 VT_Undefined = 0x0, VT_String = 0x6, VT_StringW = 0x7, VT_Object = 0x8, VT_Array = 0x9,
 VT_DisplayObject = 0xa, VT_Closure = 0xb
};
  Value()                      : pObjectInterface(0), Type(VT_Undefined)  { }
  ~Value() {
    if (IsManagedValue()) ReleaseManagedValue();
    Type = VT_Undefined;
  }
  inline ValueType   GetType() const         { return ValueType(Type & VTC_TypeMask); }
public:
  typedef     ObjectInterface::ObjVisitor     ObjectVisitor;
protected:
  ObjectInterface*     pObjectInterface;
  // src: Scaleform GFx 4.3.28, Src/GFx/GFx_Player.h:1339, Value::ValueUnion (verbatim union)
  union ValueUnion {
    SInt32          IValue;
    UInt32          UIValue;
    double          NValue;
    bool            BValue;
    const char*     pString;
    const char**    pStringManaged;
    const wchar_t*  pStringW;
    void*           pData;
  };
  ValueType   Type;
  ValueUnion  mValue;
  UPInt       DataAux;
  inline bool        IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
  void                ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag {
public:
  Ptr<ASMovieRootBase> pASMovieRoot;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class DisplayObjContainer;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem> { };
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase {
public:
  virtual ~AvmDisplayObjBase() ;
  virtual class AvmInteractiveObjBase*    ToAvmInteractiveObjBase() =0;
  virtual class AvmSpriteBase*            ToAvmSpriteBase() =0;
  virtual class AvmButtonBase*            ToAvmButttonBase() =0;
  virtual class AvmTextFieldBase*         ToAvmTextFieldBase() =0;
  virtual class AvmDisplayObjContainerBase* ToAvmDispContainerBase() =0;
  virtual const char*                     GetAbsolutePath(String *ppath) const =0;
  virtual bool                            HasEventHandler(const EventId& id) const =0;
  virtual bool                            OnEvent(const EventId& id) =0;
  virtual void                            OnEventLoad()   =0;
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
             public LogBase<DisplayObjectBase> {
public:
  struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem> { };
  struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem> { };
  struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem> { };
protected:
  enum FlagMasks { Mask_DisplayObjContainer = 0x200 };
public:
  AvmDisplayObjBase*      GetAvmObjImpl();
public:
  bool                        IsDisplayObjContainer() const { return (Flags & Mask_DisplayObjContainer) != 0; }
  DisplayObjContainer*        CharToDisplayObjContainer();
protected:
  ASMovieRootBase*        pASRoot;
  ResourceId              Id;
  int                     Depth;
  unsigned                CreateFrame;
  union {
    InteractiveObject*  pParent;
    DisplayObjectBase*  pParentChar;
  };
  mutable float           LastHitTestX;
  mutable Ptr<Render::TreeNode> pRenNode;
  GeomDataType*           pGeomData;
  PerspectiveDataType*    pPerspectiveData;
  IndirectTransformDataType* pIndXFormData;
  UInt16                  ClipDepth;
  mutable UInt16          Flags;
  UInt8                   BlendMode;
  UInt8                   AvmObjOffset;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem> { };
class DisplayObject : public DisplayObjectBase {
protected:
  mutable Ptr<CharacterHandle>    pNameHandle;
  union {
    DisplayObject*              pMaskCharacter;
    DisplayObject*              pMaskOwner;
  };
  struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem> { };
  ScrollRectInfo*                 pScrollRect;
  UInt16                          Flags;
public:
  ASString                GetName() const;
};
inline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl() {
  return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
}
}}
namespace Scaleform {
template<class T> class AutoPtr {
private:
  T*   pObject;
  bool Owner;
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject {
public:
  InteractiveObject*  pPlayNext;
  InteractiveObject*  pPlayPrev;
  union {
    InteractiveObject* pPlayNextOpt;
    InteractiveObject* pNextUnloaded;
  };
  InteractiveObject*  pPlayPrevOpt;
protected:
  Ptr<MovieDefImpl>               pDefImpl;
  UInt32      Flags;
  SInt16      TabIndex;
  UInt16      FocusGroupMask;
  UInt8       RollOverCnt;
public:
  void                    (__cdecl *pDisplayCallback)(void*);
  void*                   DisplayCallbackUserPtr;
};
class AvmInteractiveObjBase : public AvmDisplayObjBase { };
}}
namespace Scaleform { enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T> class SPtr {
public:
  typedef T       ObjType;
public:
  SPtr(ObjType* v = 0)
    : pObject(v) { AddRef(); }
  ~SPtr() { Release(); }
public:
  ObjType*  GetPtr() const { return pObject; }
  operator ObjType*() const { return pObject; }
private:
  void AddRef() const {
    if (pObject)
      pObject->AddRef();
  }
  void Release() {
    if (pObject) {
      if ((Scaleform::UPInt)pObject & 1)
        pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
      else { pObject->Release(); }
    }
  }
private:
  mutable ObjType* pObject;
};
namespace ClassTraits { class Traits; }
struct ThunkInfo;
namespace Abc {
  enum NamespaceKind { NS_Public = 0 };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Traits;
class WeakProxy;
namespace Instances {
  class Function;
  class ThunkFunction;
}
namespace Instances {
  namespace fl { class Namespace; }
}
namespace InstanceTraits { class Traits; }
class CheckResult {
public:
  ~CheckResult() { }
public:
  void DoNotCheck() const { }
};
class Value {
public:
  typedef Double Number;
  enum KindType {
 kUndefined = 0, kClassTraits = 9, kString = 10, kNamespace = 11, kObject = 12, kClass = 13,
 kFunction = 14, kThunkFunction = 15, kThunkClosure = 16, kVTableIndClosure = 17
};
public:
  inline Value() : Flags(kUndefined) { }
  explicit Value(Object* v);
  ~Value() { Release(); }
public:
  inline void SetWeakRef(bool v = true) {
    Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
  }
public:
  bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
  enum { kindMask = 0x1f, weakRefMask = 0x200 };
  inline KindType GetKind() const {
    return static_cast<KindType>(Flags & kindMask);
  }
public:
  static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
  void ReleaseInternal();
  void ReleaseWeakRef();
  inline void Release() {
    if (IsRefCounted()) {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
private:
  inline void SetKind(KindType v) {
    Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
  }
private:
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1587, Value::Extra (verbatim union)
  union Extra {
    Extra() : pWeakProxy(0) {}
    Extra(WeakProxy* v) : pWeakProxy(v) {}
    WeakProxy* pWeakProxy;
  };
  union V1U {
    bool VBool;
    SInt32 VInt;
    UInt32 VUInt;
    ASStringNode* VStr;
    Object* VObj;
    Class* VClass;
    Instances::Function* VFunct;
    const ThunkInfo* VThunk;
    Instances::ThunkFunction* VThunkFunct;
    Instances::fl::Namespace* VNs;
    InstanceTraits::Traits* ITr;
    ClassTraits::Traits* CTr;
  };
  union V2U {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1631, Value::VU (verbatim union)
  union VU {
  public:
    VU() {}
    VU(bool v) { VS._1.VBool = v; }
    VU(SInt32 v) { VS._1.VInt = v; }
    VU(UInt32 v) { VS._1.VUInt = v; }
    VU(float v) { VNumber = v; }
    VU(Number v) { VNumber = v; }
    VU(ASStringNode* v) { VS._1.VStr = v; }
    VU(Object* v) { VS._1.VObj = v; }
    VU(Class* v) { VS._1.VClass = v; }
    VU(Instances::Function* v) { VS._1.VFunct = v; }
    VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
    VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
    VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
    VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
    VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
    VU(Object* p, const ThunkInfo& f) {
      VS._2.VObj = p;
      VS._1.VThunk = &f;
    }
    VU(Object* p, SInt32 v) {
      VS._2.VObj = p;
      VS._1.VInt = v;
    }
    VU(SInt32 v, const Traits& tr) {
      VS._2.pTraits = &tr;
      VS._1.VInt = v;
    }
  public:
    operator bool&() { return VS._1.VBool; }
    operator bool() const { return VS._1.VBool; }
    operator SInt32&() { return VS._1.VInt; }
    operator SInt32() const { return VS._1.VInt; }
    operator UInt32&() { return VS._1.VUInt; }
    operator UInt32() const { return VS._1.VUInt; }
    operator UPInt() const { return VS._1.VUInt; }
    operator Number&() { return reinterpret_cast<Number&>(VNumber); }
    operator Number() const { return VNumber; }
    operator ASStringNode*() const { return VS._1.VStr; }
    operator Object*() const { return VS._1.VObj; }
    operator Class*() const { return VS._1.VClass; }
    operator Instances::Function*() const { return VS._1.VFunct; }
    operator const ThunkInfo&() const { return *VS._1.VThunk; }
    operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
    operator Instances::fl::Namespace*() const { return VS._1.VNs; }
    Instances::Function* GetFunct() const { return VS._1.VFunct; }
    const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
    const Traits& GetTraits() const { return *VS._2.pTraits; }
  public:
    double  VNumber;
    VStruct VS;
  };
private:
  UInt32  Flags;
  Extra   Bonus;
  VU      value;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex {
public:
	typedef AbsoluteIndex SelfType;
  explicit AbsoluteIndex(SPInt ind)
  : Index(ind) { }
public:
  bool operator <(UPInt other) { return Index < 0 ? true : (UPInt)Index < other; }
  SelfType& operator ++() {
    ++Index;
    return *this;
  }
public:
  UInt32 Get() const { return static_cast<UInt32>(Index); }
protected:
  SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat> class RefCountCollector;
template <int Stat = Stat_Default_Mem> class RefCountBaseGC : public NewOverrideBase<Stat> {
  friend class Value;
  template <typename T> friend class SPtr;
public:
  typedef class RefCountCollector<Stat> Collector;
  typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
  enum { Mask_State = 0x7, Shift_State = 28, Flag_ToBeFinalized = 0x400000, Mask_RefCount = 0x3fffff };
  enum States { State_InUse = 0 };
  union {
    mutable Collector*            _pRCC;
    mutable UPInt                 pRCCRaw;
  };
  union {
    mutable const RefCountBaseGC* pNext;
    mutable const RefCountBaseGC* pNextRoot;
  };
  union {
    mutable const RefCountBaseGC* pPrev;
    mutable const RefCountBaseGC* pPrevRoot;
  };
  mutable UInt32                    RefCount;
  void Increment() const { ++RefCount; }
  unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
private:
  virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
  bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
  void SetState(States c) const {
    RefCount = (RefCount & ~(Mask_State << Shift_State)) |
          (((UInt32)c & Mask_State) << Shift_State);
  }
  void ReleaseInternal() const;
public:
  void    Release_Unsafe() const { Release(); }
private:
  void AddRef() const {
    Increment();
    SetState(State_InUse);
    RefCount &= ~Flag_ToBeFinalized;
  }
private:
  void Release() const;
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578, RefCountBaseGC::Release
template <int Stat> inline void RefCountBaseGC<Stat>::Release() const {
  if (IsRefCntZero())
    return;
  Decrement();
  ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class WeakProxy : public NewOverrideBase<Mem_Stat> {
public:
  void Release() const {
    if (--RefCount == 0)
      delete this;
  }
private:
  mutable int      RefCount;
};
class GASRefCountBase : public GASRefCountBaseType { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
enum MultinameKindBits
{};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
  class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.h:50, SlotInfo
// src: PC_PDB_2019 (SF_AS3_NAME_IN_SLOTINFO off in AS3_Slot.h:26; size 0x28, no Name member)
class SlotInfo {
public:
  enum BindingType { BT_Code = 11, BT_Get = 12 };
public:
  bool IsMethod() const { return GetBindingType() == BT_Code; }
  bool IsSetter() const {
    const BindingType bt = GetBindingType();
    return bt > BT_Get;
  }
public:
  CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
public:
  const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
  BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
private:
  SInt32  ReadOnly:2;
  SInt32  DontEnum:2;
  SInt32  DontDelete:2;
  SInt32  Internal:2;
  SInt32  CppBinding:2;
  SInt32  BindType:5;
  SPtr<const Instances::fl::Namespace>    pNs;
  mutable SPtr<const ClassTraits::Traits> CTraits;
  SPtr<VMAbcFile>                         File;
  const Abc::TraitInfo*                   TI;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:406, BuiltinTraitsType
// src: PC_PDB_2019 (Traits_ByteArray and Traits_Vector_{int,uint,double,String} absent; Traits_DisplayObjectContainer = 24)
enum BuiltinTraitsType { Traits_DisplayObjectContainer = 24, Traits_DisplayObject_End = 29 };
class Object : public GASRefCountBase {
public:
  struct DynAttrsKey {
    struct HashFunctor { };
    const ASString& GetName() const { return Name; }
  private:
    mutable UInt32  Flags;
    ASString        Name;
  };
  typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
  const Traits& GetTraits() const { return *pTraits; }
  BuiltinTraitsType GetTraitsType() const;
public:
  const DynAttrsType* GetDynamicAttrs() const { return &DynAttrs; }
protected:
  struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> { };
private:
  SPtr<Traits>    pTraits;
  DynAttrsType    DynAttrs;
  UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { };
class Slots {
public:
  typedef SlotInfo ValueType;
  typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
  class CIterator {
    friend class Slots;
  private:
    CIterator(const Slots& p, AbsoluteIndex ind) : Ind(ind), Parent(&p) {}
  public:
    CIterator& operator++() {
      if (Ind < Parent->GetSlotInfoNum())
        ++Ind;
      return *this;
    }
    bool IsEnd() const { return Ind.Get() >= Parent->GetSlotInfoNum(); }
    const SlotInfo& GetSlotInfo() const { return Parent->GetSlotInfo(Ind); }
    ASStringNode* GetSlotName() const { return Parent->GetSlotNameNode(Ind); }
  private:
    AbsoluteIndex   Ind;
    const Slots*    Parent;
  };
  CIterator Begin() const { return CIterator(*this, AbsoluteIndex(0)); }
public:
  UPInt GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }
  const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
    if (ind < FirstOwnSlotNum) { return Parent->GetSlotInfo(ind); }
    return VArray[ind.Get() - FirstOwnSlotNum].Value;
  }
  ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const {
    if (ind < FirstOwnSlotNum) { return Parent->GetSlotNameNode(ind); }
    return VArray[ind.Get() - FirstOwnSlotNum].Key;
  }
private:
  struct Pair {
    Ptr<ASStringNode>   Key;
    SPInt               Prev;
    ValueType           Value;
  };
  typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
  UPInt           FirstOwnSlotNum;
  const Slots*    Parent;
  VArrayType      VArray;
  SetType         Set;
};
class Traits : public GASRefCountBase, public Slots {
public:
  BuiltinTraitsType GetTraitsType() const { return TraitsType; }
public:
  bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
protected:
  AbsoluteIndex       FirstOwnSlotInd;
  UPInt               FixedValueSlotNumber;
private:
  enum { IsClassOffset = 5 };
  enum { IsClassMask = 1 << IsClassOffset };
  unsigned            MemSize;
  mutable SPInt       Flags;
  BuiltinTraitsType   TraitsType;
};
namespace ClassTraits { class Traits : public AS3::Traits { }; }
inline BuiltinTraitsType Object::GetTraitsType() const {
  return GetTraits().GetTraitsType();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class Traits : public AS3::Traits { };
  class CTraits : public Traits { };
}
class Instance : public AS3::Object { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Object : public Instance { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
  class EventDispatcher : public Instances::fl::Object {
  public:
    struct EventDispatcherImpl : public NewOverrideBase<StatMV_ActionScript_Mem> { };
  public:
    AS3::VM&                        VMRef;
    AutoPtr<EventDispatcherImpl>    pImpl;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances {
  namespace fl_display { class LoaderInfo; }
}
namespace Instances { namespace fl_display {
  class DisplayObject : public Instances::fl_events::EventDispatcher {
  public:
    SPtr<LoaderInfo>        pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
  };
}}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Display/AS3_Obj_Display_DisplayObject.h:634, AreDisplayObjectContainerTraits
inline bool AreDisplayObjectContainerTraits(AS3::Object* obj) {
  BuiltinTraitsType tt = obj->GetTraitsType();
  return ((unsigned)(tt-Traits_DisplayObjectContainer) <
      (unsigned)(Traits_DisplayObject_End-Traits_DisplayObjectContainer) &&
      obj->GetTraits().IsInstanceTraits());
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_display {
  class InteractiveObject : public Instances::fl_display::DisplayObject { };
}}
}}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem> {
public:
  class DisplayEntry { };
private:
  ArrayLH<DisplayEntry>  DisplayObjectArray;
public:
  UPInt           GetCount() const        { return DisplayObjectArray.GetSize(); }
};
}}
namespace Scaleform { namespace GFx {
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase { };
class DisplayObjContainer : public InteractiveObject {
protected:
  DisplayList         mDisplayList;
public:
  DisplayObjectBase*  GetChildAt(unsigned index) const;
  unsigned            GetNumChildren() const { return (unsigned)mDisplayList.GetCount(); }
};
inline DisplayObjContainer* DisplayObjectBase::CharToDisplayObjContainer() {
  return IsDisplayObjContainer() ? static_cast<DisplayObjContainer*>(this) : 0;
}
}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObj :
  public NewOverrideBase<StatMV_ActionScript_Mem>,
  public AvmDisplayObjBase {
private:
  SPtr<Instances::fl_display::DisplayObject>  pAS3CollectiblePtr;
  Instances::fl_display::DisplayObject*       pAS3RawPtr;
protected:
  DisplayObject*                  pDispObj;
  const char*                     pClassName;
  VMAppDomain*                    AppDomain;
  UByte                       Flags;
private:
  virtual void Bind(DisplayObject* po);
public:
  virtual void                            OnEventUnload();
  virtual void                            OnRemoved(bool byTimeline);
  virtual bool                            OnUnloading(bool m);
  DisplayObject*                          GetDispObj() const { return pDispObj; }
  virtual unsigned                        CreateASInstance(bool execute);
  inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
};
inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po) {
  if (!po)
    return 0;
  return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
}
inline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const {
  union {
    UPInt v;
    Instances::fl_display::DisplayObject* p;
  } u;
  u.p = (pAS3RawPtr)?pAS3RawPtr:pAS3CollectiblePtr.GetPtr();
  if (u.v & 1)
    u.v -= 1;
  return u.p;
}
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmInteractiveObj :
  public AvmDisplayObj,
  public AvmInteractiveObjBase { UInt8       MouseOverCnt; };
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class AvmDisplayObjContainer :
  public AvmInteractiveObj,
  public AvmDisplayObjContainerBase {
public:
  const DisplayObjContainer*          GetDisplayObjContainer() const {
    return static_cast<const DisplayObjContainer*>(GetDispObj());
  }
  unsigned                            GetNumChildren() const { return GetDisplayObjContainer()->GetNumChildren(); }
  SPtr<Instances::fl_display::DisplayObject> GetAS3ChildAt(unsigned index);
};
inline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* po) {
  if (!po)
    return 0;
  return static_cast<AvmDisplayObjContainer*>(po->GetAvmObjImpl()->ToAvmDispContainerBase());
}
}}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie {
public:
  struct WideStringStorage : public RefCountBase<WideStringStorage, StatMV_Other_Mem> {
    ASStringNode*   pNode;
    UByte           pData[1];
  };
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Namespace : public GASRefCountBase {
  public:
    Abc::NamespaceKind GetKind() const      { return static_cast<Abc::NamespaceKind>(Kind); }
  private:
    SPInt                           Kind:4;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class FlashUI { };
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.h:411, MovieRoot
// src: PC_PDB_2019 (no MovieDefImpl::ReleaseNotifier base)
class MovieRoot :   public ASMovieRootBase,
          public FlashUI,
          public KeyboardState::IListener {
public:
  void                ASValue2GFxValue(const Value& value, GFx::Value* pdestVal) const;
};
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_AvmDisplayObjContainer.cpp:491, AvmDisplayObjContainer::GetAS3ChildAt
// @f4-second-body 0x1420a0760
SPtr<Instances::fl_display::DisplayObject> AvmDisplayObjContainer::GetAS3ChildAt(unsigned index) {
  DisplayObjectBase* pch = GetDisplayObjContainer()->GetChildAt(index);
  if (pch) {
    AvmDisplayObj* avobj = ToAvmDisplayObj(static_cast<GFx::DisplayObject*>(pch));
    avobj->CreateASInstance(true);
    return avobj->GetAS3Obj();
  }
  return 0;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_display {
  class DisplayObjectContainer : public Instances::fl_display::InteractiveObject { };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree { };
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP { };
}
namespace Scaleform { namespace GFx {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GFxValueImpl.cpp:266, Value::ObjectInterface::ObjectRelease
// @f4-second-body 0x1420b9c80
void GFx::Value::ObjectInterface::ObjectRelease(Value* val, void* pobj) {
  switch (val->GetType()) {
  case Value::VT_String: {
      size_t memberOffset = ((size_t) ( (char *)&((ASStringNode *)(16))->pData - (char *)16 ));
      ASStringNode* ps = (ASStringNode*)(((UByte*)pobj) - memberOffset);
      ps->Release();
    }
    break;
  case Value::VT_StringW: {
      size_t memberOffset = ((size_t) ( (char *)&((MovieImpl::WideStringStorage *)(16))->pData - (char *)16 ));
      MovieImpl::WideStringStorage* pws =
        (MovieImpl::WideStringStorage*)(((UByte*)pobj) - memberOffset);
      pws->Release();
    }
    break;
  case Value::VT_DisplayObject:
  case Value::VT_Object:
  case Value::VT_Array:
    ((AS3::Object*)pobj)->Release_Unsafe();
    break;
  case Value::VT_Closure:
    ((AS3::Object*)((UPInt)pobj & ~0x2))->Release_Unsafe();
    break;
  default:
    ((void)0);
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GFxValueImpl.cpp:575, Value::ObjectInterface::VisitMembers
void GFx::Value::ObjectInterface::VisitMembers(void* pdata, Value::ObjectVisitor* visitor,
                          bool isdobj) const {
  (isdobj);
  AS3::MovieRoot* root = static_cast<AS3::MovieRoot*>(GetMovieImpl()->pASMovieRoot.GetPtr());
  AS3::Object*    obj  = (AS3::Object*)pdata;
  const AS3::Object::DynAttrsType* dynAttrs = obj->GetDynamicAttrs();
  if (dynAttrs) {
    AS3::Object::DynAttrsType::ConstIterator it = dynAttrs->Begin();
    for (; !it.IsEnd(); ++it) {
      GFx::Value val;
      const ASString& name = it->First.GetName();
      const AS3::Value& asval = it->Second;
      root->ASValue2GFxValue(asval, &val);
      visitor->Visit(name.ToCStr(), val);
    }
  }
  if (visitor->IncludeAS3PublicMembers()) {
    const AS3::Traits &t = obj->GetTraits();
    AS3::Traits::CIterator it = t.Begin();
    for (; !it.IsEnd(); ++it) {
      GFx::Value val;
      ASString name(it.GetSlotName());
      const AS3::SlotInfo& slotInfo = it.GetSlotInfo();
      if (slotInfo.IsMethod() || slotInfo.IsSetter())
        continue;
      if (slotInfo.GetNamespace().GetKind() != AS3::Abc::NS_Public)
        continue;
      AS3::Value asval;
      slotInfo.GetSlotValueUnsafe(asval, obj).DoNotCheck();
      root->ASValue2GFxValue(asval, &val);
      visitor->Visit(name.ToCStr(), val);
    }
  }
  if (AreDisplayObjectContainerTraits(obj)) {
    AS3::AvmDisplayObjContainer* pcurr =
      AS3::ToAvmDisplayObjContainer(static_cast<AS3::Instances::fl_display::DisplayObjectContainer*>(
      obj)->pDispObj->CharToDisplayObjContainer());
    for (unsigned i = 0; i < pcurr->GetNumChildren(); i++) {
      AS3::Instances::fl_display::DisplayObject* pchild = pcurr->GetAS3ChildAt(i);
      {
        ASString name = pchild->pDispObj->GetName();
        AS3::Value asval(pchild);
        GFx::Value val;
        root->ASValue2GFxValue(asval, &val);
        visitor->Visit(name.ToCStr(), val);
      }
    }
  }
}
}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:160, Value::ReleaseWeakRef
// @f4-second-body 0x1420c6b30
void Value::ReleaseWeakRef() {
  Bonus.pWeakProxy->Release();
  Bonus.pWeakProxy = 0;
  value.VS._1.VObj = 0;
  value.VS._2.VObj = 0;
  SetWeakRef(false);
  SetKind(kUndefined);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:174, Value::ReleaseInternal
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal() {
  const Value::KindType kind = GetKind();
  switch(kind) {
  case kString:
    ((void)0);
    value.VS._1.VStr->Release();
    break;
  case kNamespace: {
      Instances::fl::Namespace* ns = value.VS._1.VNs;
      if ((UPInt)ns & 1)
        value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
      else if (ns)
        ns->Release();
    }
    break;
  case kClass:
  case kFunction:
  case kThunkFunction:
  case kObject: {
      Object* obj = value.VS._1.VObj;
      if ((UPInt)obj & 1)
        value.VS._1.VObj = (Object*)((UPInt)obj - 1);
      else if (obj)
        obj->Release();
    }
    break;
  case kThunkClosure:
  case kVTableIndClosure: {
      Object* obj = value.VS._2.VObj;
      if ((UPInt)obj & 1)
        value.VS._2.VObj = (Object*)((UPInt)obj - 1);
      else if (obj)
        obj->Release();
    }
    break;
  default:
    ((void)0);
    break;
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:2146, Value::Value(Object*)
// @f4-second-body 0x142065d50
Value::Value(Object* v)
: Flags(kObject)
, value(v) {
  if (v)
    v->AddRef();
}
}}}
}   // namespace f4m_1420db210

// @f4 0x1420dbef0
namespace f4m_1420dbef0 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Free(void* p);
};

} // namespace Scaleform

// Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    enum { RefCountMask = 0x3fffff };

    void Release() const
    {
        if ((RefCount & RefCountMask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCCPrev;
    void* pRCCNext;
    void* pNextToKill;
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;
};

class Value;

class Object : public RefCountBaseGC<328> {
public:
    void Construct(Value& result, unsigned argc, const Value* argv, bool extCall)
    {
        reinterpret_cast<ObjectVTable*>(vtable)->Construct(this, result, argc, argv, extCall);
    }

    // The object's virtual function table (only the slot used here is named).
    struct ObjectVTable {
        void* earlierEntries[12];
        void (*Construct)(Object* pthis, Value& result, unsigned argc, const Value* argv, bool extCall);
    };
};

// A pointer to a garbage-collected object; a set low bit marks a pointer that holds no reference.
template <class T>
class SPtr {
public:
    SPtr& SetPtr(T* p);
    void SetNull()
    {
        if (pObject) {
            if (reinterpret_cast<size_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }

    T* pObject;
};

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kUndefined = 0, kThunkFunction = 9, kNamespace = 10, kObject = 12, kClass = 15, kWeakRef = 0x200 };

    struct WeakProxy {
        int RefCount;
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsObjectStruct() const { return (GetKind() >= kObject && GetKind() <= kClass) || GetKind() == kNamespace; }
    bool IsNull() const { return IsObjectStruct() && !value.pObject; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    bool IsRefCounted() const { return static_cast<int>(GetKind()) > kThunkFunction; }
    Object* GetObject() const { return value.pObject; }

    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void Release()
    {
        if (IsWeakRef()) {
            WeakProxy* proxy = Bonus.pWeakProxy;
            if (--proxy->RefCount == 0)
                DAT_146577eb0->Free(proxy);
        } else {
            FUN_1420c6890();
        }
    }
    void FUN_1420c6890();  // ReleaseInternal

    unsigned long Flags;
    union {
        WeakProxy* pWeakProxy;
    } Bonus;
    struct {
        Object* pObject;
        void* second;
    } value;
};

class ASVM {
public:
    bool IsException() const { return HandleException; }
    bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv);

    uint8_t vmData[0xa8];
    bool HandleException;
};

// Constructs an instance of a class; fails (and drops any exception) when construction gives no object.
// src: PC_PDB_2019 0x1420dbef0
bool ASVM::_constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv)
{
    Value v;
    classObj->Construct(v, argc, argv, true);
    if (IsException() || v.IsNullOrUndefined()) {
        pobj.SetNull();
        if (IsException())
            HandleException = false;
        return false;
    }
    pobj.SetPtr(v.GetObject());
    return true;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420dbef0
