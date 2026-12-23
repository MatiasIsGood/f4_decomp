// src/f4staging/f4blk_142100000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1421080c0
namespace f4m_1421080c0 {
struct MemoryManager_142107e60;

struct ManagerVtbl_1421080c0;

struct Manager_1421080c0
{
    ManagerVtbl_1421080c0* vtbl;
};

struct ManagerVtbl_1421080c0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(Manager_1421080c0* self, void* block);
};

extern MemoryManager_142107e60* DAT_146577eb0;

// A counted block released through the manager.
struct Block_1421080c0
{
    int refCount;
};

struct Slot_1421080c0
{
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint64_t unk20;
    Block_1421080c0* block;   // 28
    uint32_t unk30;
    uint8_t unk34[0x15];
    uint8_t active;           // 49
    uint8_t unk4a[0x16];
};

struct Owner_1421080c0
{
    uint8_t unk00[0x2958];
    Slot_1421080c0 slots[15];  // 2958
    uint8_t unk2ef8[0x58];
    uint32_t slotCount;        // 2f50
};

void FUN_1420cb350(void* slot, uint64_t value, int flag);
void FUN_1421e3eb0(void* block);

static inline void Release_1421080c0(Block_1421080c0** reference)
{
    Block_1421080c0* block = *reference;
    if (block != 0)
    {
        if (--block->refCount <= 0)
        {
            FUN_1421e3eb0(block);
            Manager_1421080c0* manager = (Manager_1421080c0*)DAT_146577eb0;
            manager->vtbl->unk60(manager, block);
        }
    }
    *reference = 0;
}

// Drops every slot's block and clears its state.
void FUN_1421080c0(Owner_1421080c0* owner)
{
    for (uint32_t i = 0; i < owner->slotCount; ++i)
    {
        Release_1421080c0(&owner->slots[i].block);
        if (owner->slots[i].active & 1)
        {
            Slot_1421080c0* slot = &owner->slots[i];
            FUN_1420cb350(slot, slot->unk18, 0);
            owner->slots[i].active = 0;
        }
        owner->slots[i].unk30 = 0;
    }
}
}   // namespace f4m_1421080c0

// @f4 0x142108190
namespace f4m_142108190 {
void FUN_142109300(void*, int, int, int);

void FUN_142108190(void* apArg1, int apArg2)
{
    FUN_142109300(apArg1, 0, apArg2, 3);
}
}   // namespace f4m_142108190

// @f4 0x1421081a0
namespace f4m_1421081a0 {
namespace Scaleform
{
    namespace GFx
    {
        class KeyboardState
        {
        public:
            void ResetState();
        };

        class MovieImpl
        {
        public:
            char m_pad[0x2230];
            KeyboardState m_keyboardState;

            void ResetKeyboardState();
        };

        // src: reasoned name (sits between MovieImpl::ResetFocusStates at 0x1421080c0 and FocusGroupDescr::ResetTabableArray at 0x1421081d0; tail-calls KeyboardState::ResetState on the member at +0x2230)
        void MovieImpl::ResetKeyboardState()
        {
            m_keyboardState.ResetState();
        }
    }
}
}   // namespace f4m_1421081a0

// @f4 0x1421081b0
namespace f4m_1421081b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x21d0];
    unsigned char m21d0; // +0x21d0
};

void FUN_14220b520(void*);

void FUN_1421081b0(Object* apArg1)
{
    FUN_14220b520(&apArg1->m21d0);
}
}   // namespace f4m_1421081b0

// @f4 0x1421081c0
namespace f4m_1421081c0 {
struct Record_1421081c0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
};
void FUN_1421081c0(Record_1421081c0* record)
{
    record->unk34 = record->unk30;
}
}   // namespace f4m_1421081c0

// @f4 0x1421081d0
namespace f4m_1421081d0 {
// Scaleform::GFx::FocusGroupDescr::ResetTabableArray
// src: PC_PDB_2019 0x1421081d0

extern "C" void FUN_1420cb350(void* array, void* allocator, unsigned int newSize);

struct ArrayStub
{
    void* data;
    void* size;
    void* capacity;
    void* allocator;
};

struct Descr
{
    void* unk00;
    void* arrData;
    void* arrSize;
    void* arrCapacity;
    void* arrAllocator;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    unsigned char focusRectShown;
    unsigned char status;
};

void FUN_1421081d0(Descr* self)
{
    if (self->status & 1)
    {
        ArrayStub* arr = (ArrayStub*)&self->arrData;
        FUN_1420cb350(arr, arr->allocator, 0);
        self->status = 0;
    }
}
}   // namespace f4m_1421081d0

// @f4 0x142108200
namespace f4m_142108200 {
// Scaleform::GFx::MovieImpl::ResetTabableArrays  // src: PDB 1.10.155

extern "C" void FUN_1420cb350(void* arData, void* pHeap, unsigned __int64 newSize);

// Scaleform array data block: data pointer, size, capacity and the heap it was
// allocated from.
struct ArrayDataBase
{
	void* pData;
	unsigned __int64 Size;
	unsigned __int64 Capacity;
	void* pHeap;

	void ResizeNoConstruct(unsigned __int64 newSize)
	{
		FUN_1420cb350(this, pHeap, newSize);
	}
};

// One focus group's tabable-object array and the flag that says the array is
// stale and has to be rebuilt.
struct FocusGroupDescr
{
	ArrayDataBase TabableArrayData;
	char pad[0x29];
	unsigned char TabableArrayStatus;
	char pad2[0x16];
};

struct MovieImpl
{
	char pad[0x2958];
	FocusGroupDescr FocusGroups[15];
	char pad2[0x58];
	unsigned int FocusGroupsCnt;
};

void FUN_142108200(MovieImpl* self)
{
	for (unsigned int i = 0; i < self->FocusGroupsCnt; ++i)
	{
		if ((self->FocusGroups[i].TabableArrayStatus & 1) != 0)
		{
			self->FocusGroups[i].TabableArrayData.ResizeNoConstruct(0);
			self->FocusGroups[i].TabableArrayStatus = 0;
		}
	}
}
}   // namespace f4m_142108200

// @f4 0x142108270
namespace f4m_142108270 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142108270
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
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
class SysAllocBase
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
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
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
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline Matrix2x4&  AppendScaling (T sx, T sy);
    inline static Matrix2x4        Translation(T dx, T dy);
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
{
    SetMatrix(v0,v1,v2,v3,v4,v5,v6,v7);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = v2_0;
    M[0][3] = v3_Tx;
    M[1][0] = v4_Shy;
    M[1][1] = v5_Sy;
    M[1][2] = v6_0;
    M[1][3] = v7_Ty;
}
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::Translation(T dx, T dy)
{
    return Matrix2x4<T>(1.0, 0.0, 0.0, dx,
                        0.0, 1.0, 0.0, dy);
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T sx, T sy)
{
    M[0][0] *= sx;
    M[0][1] *= sx;
    M[0][2] *= sx;
    M[0][3] *= sx;
    M[1][0] *= sy;
    M[1][1] *= sy;
    M[1][2] *= sy;
    M[1][3] *= sy;
    return *this;
}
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
class AmpStats;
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
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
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
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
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
class State :  public RefCountBase<State, Stat_Default_Mem>
{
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
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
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
class EntryData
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
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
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
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class MouseState
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    typedef Matrix2F Matrix;
    struct LevelInfo
    {
    };
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
    void                ResetViewportMatrix();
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
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
void MovieImpl::ResetViewportMatrix()
{
    ViewportMatrix = Render::Matrix2F::Translation(-VisibleFrameRect.x1, -VisibleFrameRect.y1);
    ViewportMatrix.AppendScaling(mViewport.Width / VisibleFrameRect.Width(),
                                 mViewport.Height / VisibleFrameRect.Height());
}
}}
}   // namespace f4m_142108270

// @f4 0x142108360
namespace f4m_142108360 {
void FUN_1421085e0();

void FUN_142108360(void)
{
    FUN_1421085e0();
    return;
}
}   // namespace f4m_142108360

// @f4 0x142108370
namespace f4m_142108370 {
extern "C" void FUN_1420cb350(void* self, void* a, void* b);

struct Cls_142108370 {
    void* data;
    uint64_t count;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_142108370(Cls_142108370* self, uint64_t index)
{
    uint64_t oldCount = self->count;
    FUN_1420cb350(self, self->unk18, reinterpret_cast<void*>(index));
    if (index > oldCount) {
        uint64_t* p = reinterpret_cast<uint64_t*>(self->data) + oldCount;
        uint64_t n = index - oldCount;
        if (n != 0) {
            do {
                if (p != nullptr) {
                    *p = 0;
                }
                ++p;
                --n;
            } while (n != 0);
        }
    }
}
}   // namespace f4m_142108370

// @f4 0x1421083d0
namespace f4m_1421083d0 {
extern "C" void FUN_1421086b0(void* self, void* param_rdx, void* param_r8);

struct FUN_1421083d0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void FUN_1421083d0(FUN_1421083d0_Struct* self, uint64_t count)
{
    uint64_t oldSize = self->unk08;
    FUN_1421086b0(self, self, (void*)count);
    if (count > oldSize)
    {
        uint64_t* p = (uint64_t*)((uint8_t*)self->unk00 + (oldSize << 4));
        uint64_t n = count - oldSize;
        if (n != 0)
        {
            do
            {
                if (p != nullptr)
                {
                    p[0] = 0;
                    p[1] = 0;
                }
                p += 2;
            } while (--n);
        }
    }
}
}   // namespace f4m_1421083d0

// @f4 0x142108440
namespace f4m_142108440 {
struct Elem_142108440
{
    void* a;
    void* b;
    void* c;
    uint32_t d;
    uint32_t pad;
    Elem_142108440() throw() : a(0), b(0), c(0), d(0xffffffff) {}
};

inline void* operator new(size_t, void* p) throw() { return p; }
inline void operator delete(void*, void*) throw() {}

struct Vec_142108440;
void FUN_142108780(Vec_142108440* self, Vec_142108440* self2, uint64_t n) throw();

struct Vec_142108440
{
    Elem_142108440* data;
    uint64_t size;

    void FUN_142108440(uint64_t n) throw();
};

void Vec_142108440::FUN_142108440(uint64_t n) throw()
{
    uint64_t oldSize = size;
    FUN_142108780(this, this, n);
    if (n > oldSize) {
        Elem_142108440* p = data + oldSize;
        for (uint64_t count = n - oldSize; count != 0; --count) {
            new (p) Elem_142108440();
            ++p;
        }
    }
}
}   // namespace f4m_142108440

// @f4 0x1421084b0
namespace f4m_1421084b0 {
struct Element
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Object
{
    Element* elements;
    uint64_t count;
};

void FUN_142108820(Object* object, Object* other, uint64_t count);

void FUN_1421084b0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_142108820(object, object, count);
    if (count > oldCount)
    {
        Element* element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                element->unknown008 = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1421084b0

// @f4 0x142108520
namespace f4m_142108520 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_1421088e0(Object* object, Object* other, uint64_t count);

void FUN_142108520(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_1421088e0(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_142108520

// @f4 0x142108580
namespace f4m_142108580 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_142108a40(Object* object, Object* other, uint64_t count);

void FUN_142108580(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_142108a40(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_142108580

// @f4 0x1421085e0
namespace f4m_1421085e0 {
uint64_t FUN_1421079f0(uint64_t, uint64_t, uint64_t);

void FUN_1421085e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(arg2 >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(arg2 >= (value3 >> 1))) {
            const uint64_t callResult1 = FUN_1421079f0(arg1, value1, arg2);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(arg2 <= value3)) {
        const uint64_t callResult1 = FUN_1421079f0(arg1, value1, ((arg2 >> 2) + arg2));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    return;
}
}   // namespace f4m_1421085e0

// @f4 0x142108650
namespace f4m_142108650 {
extern "C" void FUN_1421079f0(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Resize(void* alloc, size_t newSize);
};
void GArr::Resize(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_1421079f0(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_1421079f0(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_142108650

// @f4 0x1421086b0
namespace f4m_1421086b0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace GFx {

class Resource
{
public:
    void Release();
};

class MovieImpl
{
public:
    struct FontDesc
    {
        Ptr<Resource> pFont;
        Ptr<Resource> pImage;
    };
};

}

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// src: PC_PDB_2019 0x1421086b0
template <>
void ArrayDataBase<GFx::MovieImpl::FontDesc, AllocatorLH<GFx::MovieImpl::FontDesc, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        UPInt count = oldSize - newSize;
        GFx::MovieImpl::FontDesc* p = Data + newSize + count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
        {
            p->pImage.~Ptr();
            p->pFont.~Ptr();
        }
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_1421086b0

// @f4 0x142108780
namespace f4m_142108780 {
extern "C" void FUN_1420ff640(void* self, uint64_t count);
extern "C" void FUN_142107b40(void* self, void* src, uint64_t count);

struct Cls_142108780 {
    void* data;
    uint64_t size;
    uint64_t capacity;
};

extern "C" void FUN_142108780(Cls_142108780* self, void* src, uint64_t count)
{
    uint64_t cap = self->size;
    if (count < cap) {
        FUN_1420ff640(static_cast<uint8_t*>(self->data) + (count << 5), cap - count);
        if (count < (self->capacity >> 1)) {
            FUN_142107b40(self, src, count);
        }
        self->size = count;
        return;
    }
    if (count > self->capacity) {
        FUN_142107b40(self, src, count + (count >> 2));
        self->size = count;
        return;
    }
    self->size = count;
}
}   // namespace f4m_142108780

// @f4 0x142108820
namespace f4m_142108820 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class Resource
{
public:
    void Release();
};

class MovieImpl
{
public:
    struct MDKillListEntry
    {
        unsigned KillFrameId;
        Ptr<Resource> pMovieDef;
    };
};
}

// src: PC_PDB_2019 0x142108820
template void ArrayDataBase<GFx::MovieImpl::MDKillListEntry, AllocatorGH<GFx::MovieImpl::MDKillListEntry, 327>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_142108820

// @f4 0x1421088e0
namespace f4m_1421088e0 {
extern void FUN_14210ec90(void* ptr);

struct PointerArray;
extern void FUN_142107c80(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            FUN_14210ec90(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void FUN_1421088e0(PointerArray* arr, void* allocator, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            FUN_142107c80(arr, allocator, newSize);
        }
    } else if (newSize > arr->capacity) {
        FUN_142107c80(arr, allocator, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace f4m_1421088e0

// @f4 0x142108990
namespace f4m_142108990 {
extern void FUN_14210ecb0(void* ptr);

struct PointerArray;
extern void FUN_142107d20(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            FUN_14210ecb0(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void FUN_142108990(PointerArray* arr, void* allocator, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            FUN_142107d20(arr, allocator, newSize);
        }
    } else if (newSize > arr->capacity) {
        FUN_142107d20(arr, allocator, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace f4m_142108990

// @f4 0x142108a40
namespace f4m_142108a40 {
extern void FUN_14210ecb0(void* ptr);

struct PointerArray;
extern void FUN_142107dc0(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            FUN_14210ecb0(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void FUN_142108a40(PointerArray* arr, void* allocator, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            FUN_142107dc0(arr, allocator, newSize);
        }
    } else if (newSize > arr->capacity) {
        FUN_142107dc0(arr, allocator, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace f4m_142108a40

// @f4 0x142108ea0
namespace f4m_142108ea0 {
struct Object;

struct Member110_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x88];
	unsigned __int64 u88;
	char pad90[0x80];
	Member110_Object k110;
};

void FUN_142108270();
void FUN_1421cf310(unsigned __int64, void*);

void FUN_142108ea0(Object* apThis)
{
	FUN_142108270();
	FUN_1421cf310(apThis->u88, &apThis->k110);
}
}   // namespace f4m_142108ea0

// @f4 0x142108f20
namespace f4m_142108f20 {
// FUN_142108f20: calls virtual function 12 of the object held at +0x18.
// src: reasoned (name unknown)
class Inner_142108f20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();  // 60
};

struct Object_142108f20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_142108f20* inner;  // 18

    void FUN_142108f20();
};

void Object_142108f20::FUN_142108f20()
{
    inner->Unk0C();
}
}   // namespace f4m_142108f20

// @f4 0x142108f30
namespace f4m_142108f30 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x2fb8];
	unsigned __int64 u2fd8;
};

void FUN_14210ebf0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);

void FUN_142108f30(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	FUN_14210ebf0(auiArg1);
	}
	unsigned __int64 v0 = apThis->u2fd8;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	apThis->u2fd8 = auiArg1;
	if (auiArg1)
	{
	FUN_14210ebf0(auiArg1);
	}
	unsigned __int64 v1 = apThis->u18;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	unsigned __int64 v2 = apThis->u2fd8;
	apThis->u18 = v2;
}
}   // namespace f4m_142108f30
