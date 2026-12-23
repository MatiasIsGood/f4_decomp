// src/f4staging/f4blk_142200000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142207000
namespace f4m_142207000 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
    unsigned short m28;
};

struct Object2
{
    void* m0;
};

void* FUN_142208440(Object*, void*, __int64, void*);

bool FUN_142207000(Object* apArg1, void* apArg2, void* apArg3)
{
    void* value;
    void* value2;
    __int64 cur = 0;
    Object2* cur2;
    void* result;
    if (apArg1->m8 != 0)
    {
        value = apArg1->m8;
        value2 = apArg1->m0;
        cur2 = (Object2*)value2;
        do
        {
            if ((void*)cur2->m0 == (void*)apArg3)
            {
                goto L_39;
            }
            cur = cur + 1;
            cur2 = (Object2*)((uint8_t*)cur2 + 0x10);
        } while (((unsigned __int64)(cur)) < (unsigned __int64)value);
        return false;
        L_39: ;
        if (cur >= 0)
        {
            ++apArg1->m28;
            result = FUN_142208440(apArg1, apArg2, cur, value);
            apArg1->m20 = 0;
        }
    }
    return false;
}
}   // namespace f4m_142207000

// @f4 0x142207060
namespace f4m_142207060 {
extern void FUN_142206ea0(uint64_t, uint64_t);
extern void FUN_1422070b0(void);

void FUN_142207060(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_1422070b0();
  FUN_142206ea0((uint64_t)(argument1), (uint64_t)(argument3));
  *(short *)(argument1 + 0x28) = *(short *)(argument1 + 0x28) + 1;
  *(uint64_t *)(argument1 + 0x20) = 0;
  if ((*(uint8_t *)(argument1 + 0x2a) & 2) != 0) {
    *(uint8_t *)(argument1 + 0x2a) = *(uint8_t *)(argument1 + 0x2a) | 1;
  }
  return;
}
}   // namespace f4m_142207060

// @f4 0x1422070b0
namespace f4m_1422070b0 {
extern void FUN_1420fbca0(void *self, void *md);
extern void FUN_142141350(void *self);
extern void FUN_14210c0b0(void *, void *, void *);
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class EntryData {
public:
  virtual ~EntryData();
  unsigned short Type, Flags;
};
class Entry {
public:
  void *pChange;
  size_t RefCount;
  EntryData *pNative;
  void *pRenderer;
  Entry *pParent;
  void *PNode[2];
  EntryData *data() const {
    struct SnapshotPage {
      void *state[5];
      EntryData *data[72];
    };
    struct EntryPage {
      void *state[4];
      SnapshotPage *pSnapshot;
      void *links[2];
      Entry Entries[72];
    };
    const EntryPage *page =
        reinterpret_cast<const EntryPage *>(size_t(this) & ~size_t(4095));
    return page->pSnapshot->data[unsigned(this - page->Entries)];
  }
};
} // namespace ContextImpl
class TreeNode : public ContextImpl::Entry {
public:
  bool IsMask() const { return (data()->Flags >> 4) & 1; }
};
class TreeContainer : public TreeNode {
public:
  TreeNode *GetAt(size_t) const;
  void Remove(size_t, size_t);
  bool Insert(size_t, TreeNode *);
};
} // namespace Render
namespace GFx {
struct ASMovieRoot {
  void *state[2];
  void *movie;
};
class DisplayObjectBase {
public:
  struct Methods {
    void *prefix[66];
    void *(*movieDef)(DisplayObjectBase *);
    void *transform[2];
    Render::TreeContainer *(*container)(DisplayObjectBase *);
  };
  Methods *methods;
  char objectData[24];
  ASMovieRoot *root;
  char renderData[66];
  unsigned short flags;
  bool IsIndirect() const {
    return static_cast<unsigned char>(flags >> 15) & 1;
  }
  void *GetMovieDef() { return methods->movieDef(this); }
  void *Movie() { return root->movie; }
};
struct DisplayEntry {
  DisplayObjectBase *pCharacter;
  unsigned TreeIndex, MaskTreeIndex;
};
class DisplayList {
  DisplayEntry *entries;
  size_t size;
  void RemoveFromRenderTree(DisplayObjectBase *, size_t);
};
// src: PC_PDB_2019 0x1422070b0
void DisplayList::RemoveFromRenderTree(DisplayObjectBase *owner, size_t index) {
  using namespace Render;
  DisplayEntry &entry = entries[index];
  const unsigned invalid = ~0u;

  if (entry.TreeIndex == invalid) {
    if (entry.pCharacter->IsIndirect())
      FUN_14210c0b0(owner->Movie(), entry.pCharacter, 0);
    return;
  }
  DisplayObjectBase *child = entry.pCharacter;
  void *parentDef = owner->GetMovieDef();
  if (child->GetMovieDef() != parentDef) {
    void *movie = entry.pCharacter->Movie();
    FUN_1420fbca0(movie, entry.pCharacter->GetMovieDef());
  }
  TreeContainer *container = owner->methods->container(owner);

  if (entry.MaskTreeIndex == invalid) {

    TreeContainer *mask =
        static_cast<TreeContainer *>(container->GetAt(entry.TreeIndex));
    int delta = -1;
    if (mask->IsMask()) {
      for (size_t i = index + 1; i < size; ++i) {
        DisplayEntry &next = entries[i];
        if ((next.TreeIndex != entry.TreeIndex ||
             next.MaskTreeIndex == invalid) &&
            next.TreeIndex != invalid)
          break;
        ++index;
        if (next.TreeIndex == invalid)
          continue;
        TreeNode *node = mask->GetAt(0);
        if (node)
          ++node->RefCount;
        mask->Remove(0, 1);
        unsigned dest = next.TreeIndex = entry.TreeIndex + next.MaskTreeIndex;
        next.MaskTreeIndex = invalid;
        container->Insert(dest, node);
        ++delta;
        if (node && !--node->RefCount)
          FUN_142141350(node);
      }
    }
    container->Remove(entry.TreeIndex + delta + 1, 1);
    for (size_t i = index + 1; i < size; ++i)
      if (entries[i].TreeIndex != invalid)
        entries[i].TreeIndex += delta;
  } else {
    static_cast<TreeContainer *>(container->GetAt(entry.TreeIndex))
        ->Remove(entry.MaskTreeIndex, 1);
    for (size_t i = index + 1; i < size; ++i) {
      if (entries[i].TreeIndex == invalid)
        continue;
      if (entries[i].TreeIndex != entry.TreeIndex)
        break;
      --entries[i].MaskTreeIndex;
    }
  }
  entry.TreeIndex = entry.MaskTreeIndex = invalid;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422070b0

// @f4 0x142207570
namespace f4m_142207570 {
struct CountedPtr_142207b40;

struct Slot_142207570 {
    void* object;      
    int32_t unk08;
};

struct Container_142207570 {
    Slot_142207570* slots;   
    uint64_t capacity;       
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;          
    uint16_t unk28;          
    uint8_t unk2a;           
};
void FUN_14210ecb0(CountedPtr_142207b40*);
void FUN_142207610(Container_142207570* self, void* a, uint64_t index);
void FUN_1422065a0(Container_142207570* self, void* a, uint64_t index);

void FUN_142207570(Container_142207570* self, void* arg, uint64_t index, void* object)
{
    if (index >= self->capacity)
        return;

    ++self->unk28;
    Slot_142207570* slot = &self->slots[index];
    self->unk20 = 0;

    if (slot->object)
        FUN_14210ecb0((CountedPtr_142207b40*)slot->object);

    slot->object = object;
    if (object)
        ++*(int32_t*)((uint8_t*)object + 8);

    if (slot->unk08 != -1)
        FUN_142207610(self, arg, index);
    else
        FUN_1422065a0(self, arg, index);

    if (self->unk2a & 2)
        self->unk2a |= 1;
}
}   // namespace f4m_142207570

// @f4 0x142207610
namespace f4m_142207610 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142207610
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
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
protected:
    int    RefCount;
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
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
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
template <class T>
class Point
{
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
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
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
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class StateBag : public FileTypeConstants
{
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
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetReadOnlyDataBase() const;
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
        bool  HasMask() const       { return (Flags & NF_HasMask) != 0; }
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void        SetMaskNode(TreeNode* node);
    bool        HasMask() const     { return GetReadOnlyData()->HasMask(); }
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        int    RefCount;
        UPInt           Size;
        TreeNode*       pNodes[FirstNodeSize];
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
public:
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode*const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    bool        Insert(UPInt index, TreeNode* pnode);
    void        Remove(UPInt index, UPInt count);
    TreeNode* GetAt(UPInt index) const
    {
        return GetReadOnlyData()->Children.GetAt(index);
    }
};
}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
    virtual void SetMovie(MovieImpl* pmovie);
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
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
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    Render::TreeNode*       GetRenderNode() const;
    virtual Render::TreeContainer* GetRenderContainer() ;
public:
    bool HasIndirectTransform() const { return (Flags & Mask_IndirectTransform) != 0; }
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
    mutable UInt16          Flags;
};
class DisplayObject : public DisplayObjectBase
{
};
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
        unsigned                    MaskTreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
private:
    void ReplaceRenderTreeNode(DisplayObjectBase* owner, UPInt index);
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    void                AddMovieDefToKillList(MovieDefImpl*);
public:
    void                UpdateTransformParent(DisplayObjectBase* obj, DisplayObjectBase* transfParent);
};
}}
namespace Scaleform { namespace GFx {
void    DisplayList::ReplaceRenderTreeNode(DisplayObjectBase* owner, UPInt index)
{
    DisplayEntry& dobj = DisplayObjectArray[index];
    if (dobj.GetDisplayObject()->HasIndirectTransform())
    {
        owner->GetMovieImpl()->UpdateTransformParent(dobj.GetDisplayObject(), owner);
        return;
    }
    Render::TreeContainer* pcontainerNode = owner->GetRenderContainer();
    if (dobj.GetDisplayObject()->GetResourceMovieDef() != owner->GetResourceMovieDef())
        dobj.GetDisplayObject()->GetMovieImpl()->AddMovieDefToKillList(dobj.GetDisplayObject()->GetResourceMovieDef());
    Render::TreeNode* node = pcontainerNode->GetAt(dobj.TreeIndex);
    if (dobj.MaskTreeIndex == ~0u)
    {
        if (node->HasMask())
        {
            node->SetMaskNode(dobj.GetDisplayObject()->GetRenderNode());
        }
        else
        {
            pcontainerNode->Remove(dobj.TreeIndex, 1);
            pcontainerNode->Insert(dobj.TreeIndex, dobj.GetDisplayObject()->GetRenderNode());
        }
    }
    else
    {
        Render::TreeContainer* maskNode = static_cast<Render::TreeContainer*>(node);
        maskNode->Remove(dobj.MaskTreeIndex, 1);
        maskNode->Insert(dobj.MaskTreeIndex, dobj.GetDisplayObject()->GetRenderNode());
    }
}
}}
}   // namespace f4m_142207610

// @f4 0x1422077d0
namespace f4m_1422077d0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class DisplayList
{
public:
    struct DepthToIndexMapElem
    {
        int Depth;
        unsigned int Index;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422077d0
template <>
void ArrayDataBase<Scaleform::GFx::DisplayList::DepthToIndexMapElem, AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::DisplayList::DepthToIndexMapElem*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::DisplayList::DepthToIndexMapElem) * newCapacity);
        } else {
            Data = (Scaleform::GFx::DisplayList::DepthToIndexMapElem*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::DisplayList::DepthToIndexMapElem) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1422077d0

// @f4 0x142207870
namespace f4m_142207870 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
class DisplayObjectBase;

class DisplayList
{
public:
    class DisplayEntry
    {
    public:
        Scaleform::GFx::DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142207870
template <>
void ArrayDataBase<Scaleform::GFx::DisplayList::DisplayEntry, AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::DisplayList::DisplayEntry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::DisplayList::DisplayEntry*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::DisplayList::DisplayEntry) * newCapacity);
        } else {
            Data = (Scaleform::GFx::DisplayList::DisplayEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::DisplayList::DisplayEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142207870

// @f4 0x142207920
namespace f4m_142207920 {
struct Object_142207920 {
    uint64_t* data;        
    uint64_t count;        
    uint64_t capacity;     
};

void FUN_1422077d0(Object_142207920* array, Object_142207920* owner, uint64_t capacity);

void FUN_142207920(Object_142207920* array, uint64_t count)
{
    uint64_t oldCount = array->count;

    if (count < oldCount) {
        if (count < array->capacity / 2)
            FUN_1422077d0(array, array, count);
    } else {
        if (count > array->capacity)
            FUN_1422077d0(array, array, count + count / 4);
    }

    array->count = count;

    if (count > oldCount) {
        uint64_t* slot = array->data + oldCount;
        uint64_t remaining = count - oldCount;
        while (remaining != 0) {
            if (slot)
                *slot = (uint64_t)-1;
            slot++;
            remaining--;
        }
    }
}
}   // namespace f4m_142207920

// @f4 0x1422079b0
namespace f4m_1422079b0 {
void FUN_142207a80(void* array, void* self, uint64_t count);

struct Entry16_1422079b0 {
    void* unk00;
    uint64_t unk08;
};

struct ArrayOwner_1422079b0 {
    Entry16_1422079b0* data;
    uint64_t size;
};

void FUN_1422079b0(ArrayOwner_1422079b0* array, uint64_t count)
{
    uint64_t oldSize = array->size;
    FUN_142207a80(array, array, count);

    if (count > oldSize) {
        Entry16_1422079b0* entry = &array->data[oldSize];
        uint64_t remaining = count - oldSize;
        while (remaining != 0) {
            if (entry != 0) {
                entry->unk00 = 0;
                entry->unk08 = 0xffffffffffffffff;
            }
            ++entry;
            --remaining;
        }
    }
}
}   // namespace f4m_1422079b0

// @f4 0x142207a20
namespace f4m_142207a20 {
struct ArrData {
    void* data;
    uint64_t size;
    uint64_t cap;
};

extern "C" void FUN_1422077d0(ArrData* self, void* heap, uint64_t newCap);

void target_142207a20(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            FUN_1422077d0(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        FUN_1422077d0(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace f4m_142207a20

// @f4 0x142207a80
namespace f4m_142207a80 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (RefCountNTSImpl)
class RefCountNTSImpl
{
public:
    void Release() const;

    void* vtable;              // 00
    mutable int RefCount;      // 08
};

// src: Scaleform SDK (Ptr<C>: releases its object when destroyed)
template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;   // 00
};

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;   // 00
};

// src: Scaleform SDK (AllocatorBaseLH / ConstructorMov)
template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

namespace GFx {

class DisplayObjectBase : public RefCountNTSImpl
{
};

// src: Scaleform SDK (DisplayList)
class DisplayList
{
public:
    // src: Scaleform SDK (DisplayList::DisplayEntry, 16 bytes)
    class DisplayEntry
    {
    public:
        Ptr<DisplayObjectBase> pCharacter;   // 00
        unsigned int Flags;                  // 08
    };
};

}   // namespace GFx

// src: Scaleform SDK (ArrayDataBase<T, Allocator, SizePolicy>)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

// src: PC_PDB_2019 0x142207a80
// Destroys the entries past the new size and shrinks the storage when less than half is used, or grows it by a
// quarter when the new size does not fit.
template <>
void ArrayDataBase<GFx::DisplayList::DisplayEntry, AllocatorLH<GFx::DisplayList::DisplayEntry, 2>,
                   ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorLH<GFx::DisplayList::DisplayEntry, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}   // namespace Scaleform
}   // namespace f4m_142207a80

// @f4 0x142207b40
namespace f4m_142207b40 {
struct CountedPtr_142207b40
{
    uint64_t unk00;
    long refCount;
};

struct CountedHandle_142207b40
{
    CountedPtr_142207b40* ptr;
};

void FUN_14210ecb0(CountedPtr_142207b40* ptr);

void FUN_142207b40(CountedHandle_142207b40* handle, CountedPtr_142207b40* value)
{
    CountedPtr_142207b40* previous = handle->ptr;
    if (previous != 0)
        FUN_14210ecb0(previous);

    handle->ptr = value;
    if (value != 0)
        ++value->refCount;
}
}   // namespace f4m_142207b40

// @f4 0x142207b80
namespace f4m_142207b80 {
// src: PC_PDB_2019 0x142207b80
// Scaleform::GFx::DisplayList::DepthToIndexContainer::SetElement: writes one
// depth-to-index entry, growing the array by one element when the index is new.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
namespace GFx
{
namespace DisplayList
{

struct DepthToIndexMapElem
{
    int          Depth;         // 0x0
    unsigned int MappedIndex;   // 0x4
};

void FUN_1422077d0(void* pArray, const void* pmem, UPInt newSize);

class DepthToIndexContainer
{
public:
    void SetElement(UPInt index, int depth, unsigned int mappedIndex);

private:
    void Reserve(const void* pmem, UPInt newSize);

    DepthToIndexMapElem* mData;     // 0x00
    UPInt                mSize;     // 0x08
    UPInt                mCapacity; // 0x10
};

void DepthToIndexContainer::SetElement(UPInt index, int depth, unsigned int mappedIndex)
{
    DepthToIndexMapElem elem;
    elem.Depth = depth;
    elem.MappedIndex = mappedIndex;

    if (index < mSize)
    {
        mData[index] = elem;
        return;
    }

    UPInt newSize = mSize + 1;
    if (newSize < mSize)
    {
        if (newSize < (mCapacity >> 1))
            FUN_1422077d0(this, this, newSize);
    }
    else
    {
        if (newSize > mCapacity)
            FUN_1422077d0(this, this, newSize + (newSize >> 2));
    }

    mSize = newSize;
    index = newSize - 1;

    DepthToIndexMapElem* pElem = &mData[index];
    if (pElem)
        *pElem = elem;
}

}
}
}
}   // namespace f4m_142207b80
