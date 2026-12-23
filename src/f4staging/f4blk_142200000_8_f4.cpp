// src/f4staging/f4blk_142200000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142208670
namespace f4m_142208670 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142208670
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
class   WeakPtrProxy;
class RefCountImplCore
{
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
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetNodeEntry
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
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
    UInt32              HashFlags;
    unsigned            Size;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    bool        IsEmpty() const         { return pNode->Size == 0; }
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
}
}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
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
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
public:
    bool                        IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }
    InteractiveObject*          CharToInteractiveObject_Unsafe();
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
    mutable UInt16          Flags;
};
class DisplayObject : public DisplayObjectBase
{
public:
    ASString                GetName() const;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
inline
InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
{
    return static_cast<InteractiveObject*>(this);
}
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
    };
    struct MemberVisitor
    {
        virtual ~MemberVisitor () ;
        virtual void    Visit(const ASString& name, InteractiveObject* pch) = 0;
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
public:
    void            VisitMembers(MemberVisitor *pvisitor) const;
};
}}
namespace Scaleform { namespace GFx {
void    DisplayList::VisitMembers(MemberVisitor *pvisitor) const
{
    for (UPInt i = 0, n = DisplayObjectArray.GetSize(); i < n; ++i)
    {
        const DisplayEntry& dobj = DisplayObjectArray[i];
        DisplayObjectBase*       ch   = dobj.GetDisplayObject();
        if (ch->IsInteractiveObject())
        {
            const ASString& name = ch->CharToInteractiveObject_Unsafe()->GetName();
            if (!name.IsEmpty())
                pvisitor->Visit(name, ch->CharToInteractiveObject_Unsafe());
        }
    }
}
}}
}   // namespace f4m_142208670

// @f4 0x142208a60
namespace f4m_142208a60 {
// src: PC_PDB_2019 0x142208a60 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, template arguments, helpers)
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

    template <class Base, int Stat> class RefCountBaseStatImpl;

    // src: PDB 1.10.155 (base, operator new and delete in a heap)
    template <>
    class RefCountBaseStatImpl<RefCountImpl, 74> : public RefCountImpl
    {
    public:
        static void* operator new(unsigned __int64 size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        static void operator delete(void* memory, MemoryHeap* heap) { DAT_146577eb0->Free(memory); }
    };

    template <class C, int Stat> class RefCountBase;

    namespace Render
    {
        namespace Text
        {
            class FontManagerBase;
        }
    }

    template <>
    class RefCountBase<Render::Text::FontManagerBase, 74> : public RefCountBaseStatImpl<RefCountImpl, 74>
    {
    };

    namespace Render
    {
        namespace Text
        {
            class FontManagerBase : public RefCountBase<FontManagerBase, 74>
            {
            };
        }
    }

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class MovieImpl;
        class MovieDefImpl;
        class FontManagerStates;
        class MovieDefRootNode;

        // src: PDB 1.10.155 (base, constructor)
        class FontManager : public Render::Text::FontManagerBase
        {
        public:
            FontManager(MovieImpl* movie, MovieDefImpl* pdefImpl, FontManagerStates* pstate);

            uint8_t unknown010[0x60];
        };
    }

    // src: PDB 1.10.155 (member, operator= from a reference)
    template <>
    class Ptr<GFx::FontManager>
    {
    public:
        const Ptr& operator=(GFx::FontManager& robj)
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
            pObject = &robj;
            return *this;
        }

        GFx::FontManager* pObject;
    };

    template <class T> struct ListNode;

    // src: PDB 1.10.155 (members)
    template <>
    struct ListNode<GFx::MovieDefRootNode>
    {
        GFx::MovieDefRootNode* pPrev;
        GFx::MovieDefRootNode* pNext;
    };

    template <class T, class B> class List;

    // src: PDB 1.10.155 (member, GetFirst, IsNull, PushFront)
    template <>
    class List<GFx::MovieDefRootNode, GFx::MovieDefRootNode>
    {
    public:
        GFx::MovieDefRootNode* GetFirst() { return Root.pNext; }
        bool IsNull(const GFx::MovieDefRootNode* p) const;
        void PushFront(GFx::MovieDefRootNode* e);

        ListNode<GFx::MovieDefRootNode> Root;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slot 0, bases, members)
        class MovieDefRootNode : public ListNode<MovieDefRootNode>
        {
        public:
            virtual ~MovieDefRootNode();

            unsigned int SpriteRefCount;
            MovieDefImpl* pDefImpl;
            unsigned int LoadingFrame;
            unsigned long BytesLoaded;
            bool ImportFlag;
            Ptr<FontManager> pFontManager;
        };
    }

    inline bool List<GFx::MovieDefRootNode, GFx::MovieDefRootNode>::IsNull(const GFx::MovieDefRootNode* p) const
    {
        return p == static_cast<const GFx::MovieDefRootNode*>(&Root);
    }

    inline void List<GFx::MovieDefRootNode, GFx::MovieDefRootNode>::PushFront(GFx::MovieDefRootNode* e)
    {
        e->pNext = Root.pNext;
        e->pPrev = static_cast<GFx::MovieDefRootNode*>(&Root);
        Root.pNext->pPrev = e;
        Root.pNext = e;
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, members, BindTaskData with its volatile byte count, GetBytesLoaded)
        class MovieDefImpl
        {
        public:
            class BindTaskData
            {
            public:
                unsigned long GetBytesLoaded() const { return BytesLoaded; }

                uint8_t unknown000[0xf4];
                volatile unsigned long BytesLoaded;
                uint8_t unknown0f8[0x8];
            };

            virtual ~MovieDefImpl();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual unsigned int GetLoadingFrame() const;

            unsigned long GetBytesLoaded() const { return pBindData->GetBytesLoaded(); }

            uint8_t unknown008[0x30];
            Ptr<BindTaskData> pBindData;
        };

        // src: PDB 1.10.155 (members, GetMovieHeap)
        class MovieImpl
        {
        public:
            MemoryHeap* GetMovieHeap() const { return pHeap; }

            uint8_t unknown000[0x40];
            MemoryHeap* pHeap;
            uint8_t unknown048[0x28];
            List<MovieDefRootNode, MovieDefRootNode> RootMovieDefNodes;
            uint8_t unknown080[0x1c0];
            Ptr<FontManagerStates> pFontManagerStates;
        };

        // src: PDB 1.10.155 (slots, member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* heap, MovieDefImpl* defImpl,
                                                             bool importFlag) = 0;

            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown008[0x8];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class DisplayObjectBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            uint8_t unknown000[0x20];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (base, member)
        class InteractiveObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown028[0x88];
            Ptr<MovieDefImpl> pDefImpl;
        };

        // src: PDB 1.10.155 (base, member, GetMovieHeap)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            MemoryHeap* GetMovieHeap() const { return GetMovieImpl()->GetMovieHeap(); }

        protected:
            void AssignRootNode(bool importFlag);

        public:
            uint8_t unknown0b8[0x50];
            MovieDefRootNode* pRootNode;
        };

        void DisplayObjContainer::AssignRootNode(bool importFlag)
        {
            if (!pRootNode)
            {
                MovieDefRootNode* node = GetMovieImpl()->RootMovieDefNodes.GetFirst();
                while (!GetMovieImpl()->RootMovieDefNodes.IsNull(node))
                {
                    if (node->pDefImpl == pDefImpl && node->ImportFlag == importFlag)
                    {
                        node->SpriteRefCount++;
                        pRootNode = node;
                        break;
                    }
                    node = node->pNext;
                }

                if (!pRootNode)
                {
                    MemoryHeap* heap = GetMovieHeap();

                    pRootNode = pASRoot->CreateMovieDefRootNode(heap, pDefImpl, importFlag);
                    pRootNode->BytesLoaded = pDefImpl->GetBytesLoaded();
                    pRootNode->LoadingFrame = importFlag ? 0 : pDefImpl->GetLoadingFrame();

                    pRootNode->pFontManager =
                        *new (heap) FontManager(GetMovieImpl(), pDefImpl, pASRoot->GetMovieImpl()->pFontManagerStates);
                    pASRoot->GetMovieImpl()->RootMovieDefNodes.PushFront(pRootNode);
                }
            }
        }
    }
}
}   // namespace f4m_142208a60

// @f4 0x142208e70
namespace f4m_142208e70 {
// src: PC_PDB_2019 0x142208e70 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetRefCount)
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
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (base, layout)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (member, constructors, destructor, GetPtr, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* object) : pObject(object)
        {
            if (object)
            {
                object->AddRef();
            }
        }
        // takes over the reference the caller hands in
        Ptr(T& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class MovieImpl;
        class InteractiveObject;
        class DisplayObjectBase;
        class ASString;

        // src: PDB 1.10.155 (member, copy constructor, GetIdIndex)
        class ResourceId
        {
        public:
            ResourceId(const ResourceId& source) : Id(source.Id) {}

            // the low 16 bits are the index
            unsigned int GetIdIndex() const { return Id & 0xffff; }

            unsigned long Id;
        };

        // src: PDB 1.10.155 (enum value)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Unknown = 0
            };
        };

        // src: PDB 1.10.155 (members)
        struct CharacterCreateInfo
        {
            CharacterDef* pCharDef;
            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (GetCharacterCreateInfo)
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
        };

        // src: PDB 1.10.155 (members)
        class CharPosInfo
        {
        public:
            uint8_t unknown000[0x4c];
            int Depth;
            ResourceId CharacterId;
            uint8_t unknown054[0x1c];
        };

        class State
        {
        public:
            virtual ~State();
        };

        // src: PDB 1.10.155 (base, slots)
        class ASSupport : public State
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* movie, const CharacterCreateInfo& info,
                                                               InteractiveObject* parent, ResourceId id,
                                                               CharacterDef::CharacterDefType type = CharacterDef::Unknown) = 0;
        };

        // src: PDB 1.10.155 (members, GetASSupport, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            ASSupport* GetASSupport() const { return pASSupport; }
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
        };

        // src: PDB 1.10.155 (slots, LogError)
        template <class T>
        class LogBase
        {
        public:
            virtual ~LogBase();
            virtual bool IsVerboseActionErrors() const;

            void LogError(const char* format, ...) const;
        };

        // src: PDB 1.10.155 (bases, members, slots, IsUnloadQueuedUp, GetMovieImpl)
        class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase>
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknownVirtual030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknownVirtual070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknownVirtual090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknownVirtual0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknownVirtual108();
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
            virtual void SetVisible(bool visible);
            virtual bool GetVisible() const;

            // a character waiting to be unloaded sits below depth -1
            bool IsUnloadQueuedUp() const { return Depth < -1; }
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            ASMovieRootBase* pASRoot;
            ResourceId Id;
            int Depth;
            uint8_t unknown030[0x40];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, members)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x20];
            Ptr<MovieDefImpl> pDefImpl;
            uint8_t unknown0b8[0x20];
        };

        // src: PDB 1.10.155 (GetCharacterAtDepth)
        class DisplayList
        {
        public:
            DisplayObjectBase* GetCharacterAtDepth(int depth, ResourceId id, unsigned __int64* index = 0) const;

            uint8_t unknown000[0x30];
        };

        // src: PDB 1.10.155 (base, members, CreateAndReplaceDisplayObject, ReplaceDisplayObject)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual void CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name, DisplayObjectBase** newChar);

            void ReplaceDisplayObject(const CharPosInfo& pos, DisplayObjectBase* ch, const ASString& name);

            DisplayList mDisplayList;
            uint8_t unknown108[0x8];
        };

        void DisplayObjContainer::CreateAndReplaceDisplayObject(const CharPosInfo& pos, const ASString& name,
                                                                DisplayObjectBase** newChar)
        {
            CharacterCreateInfo ccinfo = pDefImpl->GetCharacterCreateInfo(pos.CharacterId);
            if (ccinfo.pCharDef == 0)
            {
                LogError("DisplayObjContainer::ReplaceDisplayObject() - unknown cid = %d", pos.CharacterId.GetIdIndex());
                return;
            }

            // a character already at this depth hands its visibility on to the new one
            Ptr<DisplayObjectBase> existing = mDisplayList.GetCharacterAtDepth(pos.Depth, pos.CharacterId);
            int visible = -1;
            if (existing && !existing->IsUnloadQueuedUp())
            {
                visible = existing->GetVisible();
            }

            Ptr<DisplayObjectBase> character = *pASRoot->GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, this,
                                                                                                 pos.CharacterId);

            ReplaceDisplayObject(pos, character, name);

            if (visible > -1)
            {
                character->SetVisible(visible != 0);
            }

            if (newChar)
            {
                *newChar = (character.GetPtr()->GetRefCount() > 1) ? character.GetPtr() : 0;
            }
        }
    }
}
}   // namespace f4m_142208e70
