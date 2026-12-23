// src/f4staging/f4blk_1421e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421e9070
namespace f4m_1421e9070 {
struct Object_1421e9070
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual bool unk270();

    uint8_t unk08_pad[0x70];
    void*   unk78_field;
    uint8_t unk80_pad[0x8];
    uint16_t flags;
};

void FUN_1421e8e70(Object_1421e9070* self, int arg);

void FUN_1421e9070(Object_1421e9070* self, void* value)
{
    if (self->unk78_field != 0)
    {
        if (!self->unk270())
        {
            if (self->unk78_field != 0)
                FUN_1421e8e70(self, 0);
        }
    }

    self->unk78_field = value;

    if (value != 0)
        self->flags |= 4;
    else
        self->flags &= 0xFFFB;
}
}   // namespace f4m_1421e9070

// @f4 0x1421e9470
namespace f4m_1421e9470 {
extern void FUN_142141880(uint64_t, uint64_t);
extern void FUN_1421cf160(uint64_t, uint64_t);
extern uint64_t FUN_1421e6400(uint64_t);
extern void FUN_1421ec7f0(uint64_t);

void FUN_1421e9470(int64_t argument1,uint32_t *argument2)
{
  uint32_t *value1;
  uint64_t value2;

  value1 = *(uint32_t **)(argument1 + 0x60);
  if (value1 == (uint32_t *)0x0) {
    value2 = FUN_1421e6400((uint64_t)(argument1));
    FUN_1421cf160((uint64_t)(value2), (uint64_t)(argument2));
    FUN_1421ec7f0((uint64_t)(argument1));
    return;
  }
  *value1 = *argument2;
  value1[1] = argument2[1];
  value1[2] = argument2[2];
  value1[3] = argument2[3];
  value1[4] = argument2[4];
  value1[5] = argument2[5];
  value1[6] = argument2[6];
  value1[7] = argument2[7];
  value1[8] = argument2[8];
  value1[9] = argument2[9];
  value1[10] = argument2[10];
  value1[0xb] = argument2[0xb];
  *(uint8_t *)(*(int64_t *)(argument1 + 0x60) + 0x30) = 1;
  value2 = FUN_1421e6400((uint64_t)(argument1));
  FUN_142141880((uint64_t)(value2), (uint64_t)(1));
  FUN_1421ec7f0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1421e9470

// @f4 0x1421e9780
namespace f4m_1421e9780 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421e9780
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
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
    public:
        Matrix3x4(const Matrix2x4<T> &m);
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    };
    template<typename T>
    inline Matrix3x4<T>::Matrix3x4(const Matrix2x4<T> &m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = 0;
        M[2][1] = 0;
        M[2][2] = 1.0f;
        M[2][3] = 0;
    }
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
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
typedef Matrix4x4<float>    Matrix4F;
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
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
using Render::Matrix3F;
}}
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
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
protected:
    EntryData*      getWritableData(unsigned changeBits);
};
class EntryData
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    };
    inline NodeData* GetWritableData(unsigned cb) { return (NodeData*)Entry::getWritableData(cb); }
    void            SetMatrix(const Matrix2F& m);
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
        Matrix3F OrigTransformMatrix;
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
public:
    virtual void            SetMatrix(const Matrix& m);
    virtual void            UpdateViewAndPerspective();
    Render::TreeNode*       GetRenderNode() const;
public:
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
};
}}
namespace Scaleform { namespace GFx {
void DisplayObjectBase::SetMatrix(const Matrix& m)
{
    if (!pIndXFormData)
        GetRenderNode()->SetMatrix(m);
    else
    {
        pIndXFormData->OrigTransformMatrix = m;
        GetRenderNode()->GetWritableData(Render::Change_Matrix);
    }
    DisplayObjectBase::UpdateViewAndPerspective();
}
}}
}   // namespace f4m_1421e9780

// @f4 0x1421e9980
namespace f4m_1421e9980 {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx
{
    class DisplayObject;

    class CharacterHandle
    {
    public:
        void SetOriginalName(const ASString& on);

        int            RefCount;
        DisplayObject* pCharacter;
        ASString       Name;
        ASString       NamePath;
        ASString       OriginalName;
    };

    // src: PC_PDB_2019 0x1421e9980
    void CharacterHandle::SetOriginalName(const ASString& on)
    {
        OriginalName = on;
    }
} }
}   // namespace f4m_1421e9980

// @f4 0x1421e99b0
namespace f4m_1421e99b0 {
extern void FUN_1421aca00(void);
extern uint64_t FUN_1421e5170(uint64_t);
extern void FUN_1421e9890(void);

void FUN_1421e99b0(int64_t argument1,int64_t *argument2)
{
  int *value1;
  int64_t value2;
  int64_t value3;

  FUN_1421e9890();
  value3 = *(int64_t *)(argument1 + 0x70);
  if ((value3 == 0) && (value3 = FUN_1421e5170((uint64_t)(argument1)), value3 == 0)) {
    return;
  }
  value2 = *argument2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  value1 = (int *)(*(int64_t *)(value3 + 0x20) + 0x18);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    FUN_1421aca00();
  }
  *(int64_t *)(value3 + 0x20) = value2;
  return;
}
}   // namespace f4m_1421e99b0

// @f4 0x1421e9b80
namespace f4m_1421e9b80 {
namespace Scaleform {
namespace Render {

template <class T> class Matrix4x4;

namespace ContextImpl {

class EntryData;

struct SnapshotPage {
    uint8_t links[0x28];
    EntryData* Entries[72];
};

class Entry {
public:
    const EntryData* GetData() const;

private:
    uint8_t state[0x38];
};

struct EntryPage {
    uint8_t links[0x20];
    SnapshotPage* pSnapshot;
    uint8_t snapshotState[0x10];
    Entry Entries[72];
};

inline const EntryData* Entry::GetData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(this - page->Entries);
    return page->pSnapshot->Entries[index];
}

class EntryData {
    uint8_t state[0xa];

protected:
    unsigned short renderFlags : 9;
    unsigned short is3D : 1;
    unsigned short matrixFlags : 2;
    unsigned short hasProjectionMatrix3D : 1;
};

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
    class NodeData : public ContextImpl::EntryData {
    public:
        bool Is3D() const { return is3D; }
        bool HasProjectionMatrix3D() const { return hasProjectionMatrix3D; }
    };

public:
    bool Is3D() const { return static_cast<const NodeData*>(GetData())->Is3D(); }
    bool HasProjectionMatrix3D() const { return static_cast<const NodeData*>(GetData())->HasProjectionMatrix3D(); }
    void SetProjectionMatrix3D(const Matrix4x4<float>& matrix);
};

} // namespace Render

namespace GFx {

class DisplayObjectBase;
class DisplayObjContainer;

class MovieImpl {
public:
    struct LevelInfo {
        int Level;
        DisplayObjContainer* pSprite;
    };

    uint8_t movieState[0x58];
    LevelInfo* LevelMovies;
    uint8_t levelState[0x28];
    Render::TreeNode* pRenderRoot;
    uint8_t renderState[8];
    Render::TreeNode* pTopmostRoot;
};

class ASMovieRootBase {
public:
    uint8_t rootState[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>& matrix);

    Render::TreeNode* GetRenderNode() const;
    bool Is3D() const { return pRenderNode && pRenderNode->Is3D(); }
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }

private:
    struct PerspectiveDataType;

    uint8_t displayState[0x18];
    ASMovieRootBase* pASRoot;
    uint8_t rootState[0x10];
    DisplayObjContainer* pParent;
    uint8_t parentState[8];
    Render::TreeNode* pRenderNode;
    uint8_t renderState[8];
    PerspectiveDataType* pPerspectiveData;
};

class DisplayObjContainer : public DisplayObjectBase {};

// src: PC_PDB_2019 0x1421e9b80
void DisplayObjectBase::SetProjectionMatrix3D(const Render::Matrix4x4<float>& matrix)
{
    const bool hasProjection = pRenderNode && pRenderNode->HasProjectionMatrix3D();
    if (!pParent || !pParent->Is3D() || pParent->pPerspectiveData || hasProjection) {
        GetRenderNode()->SetProjectionMatrix3D(matrix);
        MovieImpl* movie = GetMovieImpl();
        if (movie && movie->LevelMovies[0].pSprite == this) {
            movie->pRenderRoot->SetProjectionMatrix3D(matrix);
            movie->pTopmostRoot->SetProjectionMatrix3D(matrix);
        }
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e9b80

// @f4 0x1421e9ca0
namespace f4m_1421e9ca0 {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
    void AddRef() { ++RefCount; }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}

class TreeNode : public ContextImpl::Entry
{
public:
    void SetRendererFloat(float f);
};
}

namespace GFx {

class DisplayObjectBase
{
public:
    Render::TreeNode* GetRenderNode() const;
    void SetRendererFloat(float fl);
};

// src: PC_PDB_2019 0x1421e9ca0
void DisplayObjectBase::SetRendererFloat(float fl)
{
    Render::TreeNode* node = GetRenderNode();
    if (node)
        node->AddRef();
    node->SetRendererFloat(fl);
    if (node)
        node->Release();
}

}
}
}   // namespace f4m_1421e9ca0

// @f4 0x1421e9cf0
namespace f4m_1421e9cf0 {
extern void FUN_142141350(uint64_t);
extern void FUN_1421cf690(uint64_t, uint64_t);
extern uint64_t FUN_1421e6400(void);

void FUN_1421e9cf0(uint64_t argument1,uint64_t argument2)
{
  int64_t *value1;
  int64_t value2;

  value2 = FUN_1421e6400();
  if (value2 != 0) {
    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;
  }
  FUN_1421cf690((uint64_t)(value2), (uint64_t)(argument2));
  if (value2 != 0) {
    value1 = (int64_t *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_142141350((uint64_t)(value2));
    }
  }
  return;
}
}   // namespace f4m_1421e9cf0
