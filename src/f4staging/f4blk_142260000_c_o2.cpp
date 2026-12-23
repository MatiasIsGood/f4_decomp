// src/f4staging/f4blk_142260000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>

// @f4 0x14226c1b0
namespace f4m_14226c1b0 {
namespace Scaleform { namespace GFx {

class MovieImpl;
class DisplayObject;

class CharacterHandle
{
public:
    DisplayObject* ResolveCharacter(MovieImpl* proot) const;
};

class MovieRoot
{
public:
    char unk00[0x10];
    MovieImpl* pMovieImpl;
};

class DisplayObject
{
public:
    virtual void v0();
    char unk08[0x18];
    MovieRoot* pASRoot;
    char unk28[0x42];
    unsigned short Flags;
    bool IsSprite() const { return (Flags >> 10) & 1; }
};

class Sprite : public DisplayObject
{
public:
    char unk70[0xb8];
    CharacterHandle* pHitAreaHandle;
    virtual Sprite* FUN_14226c1b0() const;
};

Sprite* Sprite::FUN_14226c1b0() const
{
    if (pHitAreaHandle)
    {
        MovieImpl* root = pASRoot->pMovieImpl;
        DisplayObject* ch = pHitAreaHandle->ResolveCharacter(root);
        if (ch)
            return ch->IsSprite() ? static_cast<Sprite*>(ch) : 0;
    }
    return 0;
}

}}
}   // namespace f4m_14226c1b0

// @f4 0x14226c200
namespace f4m_14226c200 {
struct Object;

struct Object
{
    uint8_t pad0[0x130];
    void* m130; // +0x130
};


void* FUN_14226c200(Object* apArg1)
{
    return apArg1->m130;
}
}   // namespace f4m_14226c200

// @f4 0x14226c210
namespace f4m_14226c210 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_1421fac80(void*);

void FUN_14226c210(Object* apArg1)
{
    FUN_1421fac80(apArg1->m40);
}
}   // namespace f4m_14226c210

// @f4 0x14226c220
namespace f4m_14226c220 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x110];
    Object2* m110; // +0x110
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};


void FUN_14226c220(Object* apArg1)
{
    apArg1->m110->vf13();
}
}   // namespace f4m_14226c220

// @f4 0x14226c230
namespace f4m_14226c230 {
// src: PC_PDB_2019 0x14226c230

namespace Scaleform
{
namespace GFx
{
// The level lives on the level source behind the display container.
class LevelSource
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void reserved06();
    virtual void reserved07();
    virtual void reserved08();
    virtual void reserved09();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();

    virtual int GetLevel();
};

class DisplayObjContainer
{
public:
    virtual void reserved0();
    virtual void reserved1();

    virtual LevelSource* GetLevelSource() const;
};

class Sprite
{
public:
    virtual void reserved0();
    virtual int GetLevel() const;

private:
    unsigned char m_state[0x65];
    unsigned char m_dispatchSlot;
};
}
}

int Scaleform::GFx::Sprite::GetLevel() const
{
    const DisplayObjContainer* container =
        (const DisplayObjContainer*)((const char*)this + 4 * (size_t)m_dispatchSlot);
    return container->GetLevelSource()->GetLevel();
}
}   // namespace f4m_14226c230

// @f4 0x14226c260
namespace f4m_14226c260 {
namespace Scaleform { namespace GFx {
class TimelineDef { public: virtual ~TimelineDef(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual unsigned GetLoadingFrame() const; };
struct MovieDefRootNode { uint8_t pad[0x28]; unsigned LoadingFrame; uint32_t pad2c; bool ImportFlag; };
class Sprite {
public:
    virtual unsigned GetLoadingFrame() const;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    MovieDefRootNode* pRootNode;   // 108
    TimelineDef* pDef;             // 110
};
}}

// src: PC_PDB_2019 0x14226c260
unsigned Scaleform::GFx::Sprite::GetLoadingFrame() const {
    return (pRootNode && !pRootNode->ImportFlag) ? pRootNode->LoadingFrame : pDef->GetLoadingFrame();
}
}   // namespace f4m_14226c260

// @f4 0x14226c290
namespace f4m_14226c290 {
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
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* FUN_14226c290(Object* apArg1)
{
    return apArg1->m20->m10->m40;
}
}   // namespace f4m_14226c290

// @f4 0x14226c2a0
namespace f4m_14226c2a0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14226c2a0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14226c2a0()
{
    return form;
}
}   // namespace f4m_14226c2a0

// @f4 0x14226c2b0
namespace f4m_14226c2b0 {
struct Object_14226c2b0
{
    uint8_t unk00[0x6a];
    uint16_t flags;          
    uint8_t unk6c[0x118 - 0x6c];
    uint32_t value;          
};

uint32_t FUN_14226c2b0(const Object_14226c2b0* object)
{
    uint16_t flags = object->flags;
    if ((uint8_t)((flags >> 0xb) & 1))
        return object->value;
    return 1;
}
}   // namespace f4m_14226c2b0

// @f4 0x14226c2d0
namespace f4m_14226c2d0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_1422061b0(void*, void*);

void* FUN_14226c2d0(Object* apArg1, void* apArg2)
{
    FUN_1422061b0(&apArg1->md8, apArg2);
    return apArg2;
}
}   // namespace f4m_14226c2d0

// @f4 0x14226c2f0
namespace f4m_14226c2f0 {
extern uint64_t FUN_142204660(void);

uint64_t FUN_14226c2f0(int64_t argument1)
{
  uint64_t value1;
  uint64_t *value2;

  value1 = FUN_142204660();
  if (*(int64_t *)(argument1 + 0x120) != 0) {
    value2 = (uint64_t *)
             (*(int64_t *)
               (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
               ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8
               ) + 0x90);
    if ((*(uint8_t *)value2 & 1) != 0) {
      value2 = (uint64_t *)((*value2 & 0xfffffffffffffffe) + 0x10);
    }
    value1 = value2[1];
  }
  return value1;
}
}   // namespace f4m_14226c2f0

// @f4 0x14226c3f0
namespace f4m_14226c3f0 {
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    virtual ~Resource();
    virtual void r1();
    virtual unsigned GetResourceTypeCode() const;
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual Resource* GetResource() const;
};

class StaticTextCharacter : public DisplayObjectBase {};

class StaticTextSnapshotData
{
public:
    void Add(StaticTextCharacter* pchar);
};

struct DisplayEntry
{
    DisplayObjectBase* pCharacter;
    void* pad;
};

class Sprite
{
public:
    char pad00[0xd8];
    DisplayEntry* DisplayEntries;       // 0xd8
    uint64_t DisplayCount;              // 0xe0
    void GetTextSnapshot(StaticTextSnapshotData* pdata) const;
};

// src: PC_PDB_2019 0x14226c3f0
void Sprite::GetTextSnapshot(StaticTextSnapshotData* pdata) const
{
    for (uint64_t i = 0, n = DisplayCount; i < n; i++)
    {
        DisplayObjectBase* ch = DisplayEntries[i].pCharacter;
        if (ch)
        {
            Resource* res = ch->GetResource();
            if (res && (res->GetResourceTypeCode() & 0xff00) == 0x8200)
                pdata->Add(static_cast<StaticTextCharacter*>(ch));
        }
    }
}

}
}
}   // namespace f4m_14226c3f0

// @f4 0x14226c490
namespace f4m_14226c490 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Sprite.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on ActsAsButton (GFx/GFx_InteractiveObject.h:471).
// src: PC_PDB_2019 0x14226c490
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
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
class String
{
};
}
namespace Scaleform { namespace GFx {
class EventId;
class InteractiveObject;
}}
namespace Scaleform { namespace GFx {
class   ASString;
}}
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
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
enum PlayState
{
    State_Playing,
    State_Stopped
};
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
}
}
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
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform {
namespace GFx {
struct  CharacterCreateInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ASSupport : public State
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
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
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace Render { namespace Text { class Allocator; } }
namespace GFx {
class DisplayObject;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
    Ptr<ASSupport>      pASSupport;
    UByte               AVMVersion;
public:
    inline int GetAVMVersion() const           { return AVMVersion; }
    virtual Render::Text::Allocator* GetTextAllocator() = 0;
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DrawingContext;
class Sprite;
class AvmDisplayObjBase
{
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
    virtual void                            OnEventUnload() =0;
    virtual bool                            OnUnloading(bool mayRemove)   =0;
};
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
public:
    bool                    HasAvmObject() const { return AvmObjOffset != 0; }
    const AvmDisplayObjBase* GetAvmObjImpl() const;
    InteractiveObject*      GetParent() const                   { return pParent; }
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
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
        InteractiveObject*          pResult;
        Render::PointF              LocalPt;
        const InteractiveObject*    pIgnoreMC;
        const DisplayObject*        pHitArea;
        unsigned                    ControllerIdx;
        bool                        TestAll;
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    virtual void            Restart()                               ;
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);
    virtual bool            OnEvent(const EventId& ) ;
    virtual void            OnEventLoad()               ;
    virtual bool            OnUnloading();
protected:
    virtual void            OnEventUnload();
public:
    virtual Log*            GetLog() const;
    virtual bool            IsVerboseAction() const;
    bool                        IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }
    virtual bool                IsUsedAsMask() const ;
    virtual UInt8 GetStateChangeFlags() const ;
    virtual CharacterDef::CharacterDefType GetType() const ;
    ASMovieRootBase*  GetASMovieRoot() const  { return pASRoot; }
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
    UInt8                   BlendMode;
    UInt8                   AvmObjOffset;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
    virtual ASString        CreateNewInstanceName() const;
public:
    virtual DrawingContext* GetDrawingContext() ;
};
inline
const AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl() const
{
    return reinterpret_cast<const AvmDisplayObjBase*>(reinterpret_cast<const UInt32*>(this) + AvmObjOffset);
}
}}
namespace Scaleform { namespace GFx {
class CharPosInfo
{
};
}}
namespace Scaleform {
namespace GFx {
class SwfEvent;
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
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
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::Context& context) const;
public:
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const;
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx);
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
public:
    virtual MovieDefImpl*   GetResourceMovieDef() const;
    virtual bool            IsTabable() const;
    virtual bool            IsFocusRectEnabled() const;
    virtual bool            IsFocusEnabled(FocusMovedType = GFx_FocusMovedByKeyboard) const;
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };
    virtual void            OnFocus(FocusEventType event,
        InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    virtual void            OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType) ;
    virtual bool            OnLosingKeyboardFocus
        (InteractiveObject* newFocusCh, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
    virtual RectF           GetFocusRect() const;
    virtual void            CloneInternalData(const InteractiveObject* src);
    virtual void            SetPause(bool pause)    ;
    virtual bool            OnKeyEvent(const EventId& id, int* pkeyMask);
    virtual bool            OnCharEvent(UInt32 wcharCode, unsigned controllerIdx);
    virtual bool            OnMouseWheelEvent(int mwDelta);
    virtual void            PropagateMouseEvent(const EventId& id);
    virtual bool            OnMouseEvent(const EventId& id)     ;
    virtual void            PropagateKeyEvent(const EventId& id, int* pkeyMask);
    virtual void            SetDisplayCallback(void (__cdecl * callback)(void*), void* userPtr);
    virtual void            DoDisplayCallback();
    virtual int             CheckAdvanceStatus(bool playingNow) ;
    virtual void            PropagateNoAdvanceGlobalFlag() ;
    virtual void            PropagateNoAdvanceLocalFlag() ;
    virtual void            PropagateFocusGroupMask(unsigned mask);
    virtual unsigned        GetCurrentFrame() const;
    virtual bool            GetLabeledFrame(const char* plabel, unsigned* frameNumber, bool translateNumbers = 1);
    virtual const String*   GetFrameLabel(unsigned, unsigned* = 0) ;
    virtual void            GotoFrame(unsigned targetFrameNumber);
    virtual unsigned        GetLoadingFrame() const ;
    virtual void            ExecuteFrame0Events() ;
    virtual bool            HasLooped() const ;
    virtual void            SetPlayState(PlayState) ;
    virtual PlayState       GetPlayState() const    ;
    virtual unsigned        GetCursorType() const;
    virtual void SetStateChangeFlags(UInt8 flags);
    virtual void            RemoveDisplayObject(DisplayObjectBase*) ;
    inline bool ActsAsButton() const;
    const AvmInteractiveObjBase*    GetAvmIntObj() const;
};
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual bool            ActsAsButton() const =0;
};
inline const AvmInteractiveObjBase* InteractiveObject::GetAvmIntObj() const
{
    return const_cast<const AvmInteractiveObjBase*>(
        const_cast<AvmDisplayObjBase*>(GetAvmObjImpl())->ToAvmInteractiveObjBase());
}
__forceinline
bool InteractiveObject::ActsAsButton() const
{
    if (HasAvmObject())
        return GetAvmIntObj()->ActsAsButton();
    return false;
}
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
    struct  DepthToIndexContainer : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
	mutable DepthToIndexContainer *DepthToIndexMap;
    mutable DisplayObject*   pCachedChar;
    UInt16                   ModId;
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList         mDisplayList;
    MovieDefRootNode*   pRootNode;
public:
    virtual CharacterDef*   GetCharacterDef() const ;
    virtual void            PropagateScale9GridExists();
    virtual void            SetScale9Grid(const RectF& rect);
    virtual RectF           GetRectBounds(const Matrix &t) const;
    virtual FontManager*    GetFontManager() const;
    virtual DisplayObjectBase*  AddDisplayObject(
        const CharPosInfo &pos,
        const ASString& name,
        const ArrayLH<SwfEvent*, StatMD_Tags_Mem>* peventHandlers,
        const void *pinitSource,
        unsigned createFrame = unsigned(Scaleform::UInt32(0xffffffff)),
        UInt32 addFlags = 0,
        CharacterCreateInfo* pcharCreateOverride = 0,
        InteractiveObject* origChar = 0);
    virtual void        ExecuteImportedInitActions(MovieDef*) ;
    virtual Sprite*     GetHitArea() const ;
    virtual Sprite*     GetHitAreaHolder() const ;
    virtual TopMostResult GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
};
}}
namespace Scaleform { namespace GFx {
class DrawingContext : public RefCountBaseNTS<DrawingContext, StatMV_MovieClip_Mem>, public ListNode<DrawingContext>
{
public:
    bool    DefPointTestLocal(const Render::PointF &pt, bool testShape = 0, const DisplayObjectBase *pinst = 0) const;
};
}}
namespace Scaleform { namespace GFx {
class Sprite : public DisplayObjContainer
{
    Ptr<TimelineDef>    pDef;
    PlayState           PlayStatePriv;
    Ptr<DrawingContext>     pDrawingAPI;
public:
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
};
}}
namespace Scaleform { namespace GFx {
DisplayObject::TopMostResult Sprite::GetTopMostMouseEntity(
    const Render::PointF &pt, TopMostDescr* pdescr)
{
    TopMostResult tr = DisplayObjContainer::GetTopMostMouseEntity(pt, pdescr);
    if (tr == TopMost_Continue)
    {
        if (pDrawingAPI)
        {
            Sprite* phitAreaHolder = GetHitAreaHolder();
            if ((GetASMovieRoot()->GetAVMVersion() == 2 && pdescr->TestAll) ||
                ActsAsButton() || (phitAreaHolder && (pdescr->TestAll || phitAreaHolder->ActsAsButton())))
            {
                if (pDrawingAPI->DefPointTestLocal(pdescr->LocalPt, true, this))
                {
                    if (phitAreaHolder && (pdescr->TestAll || phitAreaHolder->ActsAsButton()))
                    {
                        pdescr->pResult = phitAreaHolder;
                        pdescr->pHitArea = this;
                        return TopMost_Found;
                    }
                    else
                    {
                        Sprite* phitArea = GetHitArea();
                        if (GetASMovieRoot()->GetAVMVersion() == 1)
                        {
                            if (phitArea)
                            {
                                InteractiveObject* parent = phitArea;
                                do {
                                    parent = parent->GetParent();
                                } while (parent && parent != this);
                                if (!parent)
                                {
                                    pdescr->pResult = 0;
                                    return TopMost_FoundNothing;
                                }
                                if (phitArea == pdescr->pHitArea)
                                {
                                    pdescr->pResult = this;
                                    return TopMost_Found;
                                }
                                else
                                {
                                    pdescr->pResult = 0;
                                    return TopMost_FoundNothing;
                                }
                            }
                            else
                            {
                                pdescr->pResult = this;
                                return TopMost_Found;
                            }
                        }
                        else
                        {
                            if (phitArea)
                            {
                                if (!pdescr->pResult || pdescr->pResult == this || !pdescr->pResult->IsInteractiveObject())
                                {
                                    if (phitArea == pdescr->pHitArea)
                                    {
                                        pdescr->pResult = this;
                                        return TopMost_Found;
                                    }
                                    else
                                    {
                                        pdescr->pResult = 0;
                                        return TopMost_FoundNothing;
                                    }
                                }
                            }
                            else
                            {
                                pdescr->pResult = this;
                                return TopMost_Found;
                            }
                        }
                    }
                }
            }
        }
    }
    return tr;
}
}}
}   // namespace f4m_14226c490

// @f4 0x14226c630
namespace f4m_14226c630 {
// virtual Scaleform::GFx::InteractiveObject* Scaleform::GFx::Sprite::GetTopParent(bool ignoreLockRoot) const
// src: PC_PDB_2019 0x14226c630
namespace Scaleform { namespace GFx {

class InteractiveObject;

class MovieImpl
{
public:
    char pad[0x50];
    InteractiveObject* pMainMovie;
};

class ASMovieRootBase
{
public:
    char pad[0x10];
    MovieImpl* pMovieImpl;
};

class InteractiveObject
{
public:
    virtual void V000();
    char pad[0x18];
    ASMovieRootBase* pASRoot;
    char pad2[0x10];
    InteractiveObject* pParent;
    char pad3[0x6a - 0x40];
    unsigned short Flags;

    bool IsTopLevel() const { return ((Flags >> 4) & 1) != 0; }
    virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004(); virtual void V005(); virtual void V006();
    virtual void V007(); virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011(); virtual void V012();
    virtual void V013(); virtual void V014(); virtual void V015(); virtual void V016(); virtual void V017(); virtual void V018();
    virtual void V019(); virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023(); virtual void V024();
    virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029(); virtual void V030();
    virtual void V031(); virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035(); virtual void V036();
    virtual void V037(); virtual void V038(); virtual void V039(); virtual void V040(); virtual void V041(); virtual void V042();
    virtual void V043(); virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047(); virtual void V048();
    virtual void V049(); virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054();
    virtual void V055(); virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059(); virtual void V060();
    virtual void V061(); virtual void V062(); virtual void V063(); virtual void V064(); virtual void V065(); virtual void V066();
    virtual void V067();
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot) const;
};

class Sprite : public InteractiveObject
{
public:
    char pad4[0x138 - 0x70];
    unsigned char SpriteFlags;

    bool IsLockRoot() const { return (SpriteFlags & 0x10) && (SpriteFlags & 0x20); }
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot) const;
};

// src: PC_PDB_2019 0x14226c630
InteractiveObject* Sprite::GetTopParent(bool ignoreLockRoot) const
{
    if (!pParent || (!ignoreLockRoot && IsLockRoot()))
        return (InteractiveObject*)this;
    if (IsTopLevel())
        return pASRoot->pMovieImpl->pMainMovie;
    return pParent->GetTopParent(ignoreLockRoot);
}

}}
}   // namespace f4m_14226c630

// @f4 0x14226c680
namespace f4m_14226c680 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_14226c680()
{
    return 3;
}
}   // namespace f4m_14226c680

// @f4 0x14226c940
namespace f4m_14226c940 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110(int);
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf7];
    Object2* m110; // +0x110
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual unsigned char vf13(void*, void*, int);
};

void FUN_14226ccd0(void*, const char*, void*);

bool FUN_14226c940(Object* apArg1, void* apArg2, int apArg3)
{
    unsigned int tmp;
    Object2* value = apArg1->m110;
    tmp = 0xffffffff;
    if ((value->vf13(apArg2, &tmp, 0)) != 0)
    {
        apArg1->vf110(tmp + apArg3);
        return true;
    }
    FUN_14226ccd0(&apArg1->m18, "MovieImpl::GotoLabeledFrame('%s') unknown label", apArg2);
    return false;
}
}   // namespace f4m_14226c940

// @f4 0x14226c9d0
namespace f4m_14226c9d0 {
struct UnkObject_14226c9d0 {
    uint8_t unk00[0x138];
    uint8_t flags;                  
};

uint32_t FUN_14226c9d0(const UnkObject_14226c9d0* obj)
{
    return (obj->flags >> 1) & 1;
}
}   // namespace f4m_14226c9d0

// @f4 0x14226c9e0
namespace f4m_14226c9e0 {
namespace Scaleform { namespace GFx {

class TimelineDef
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual unsigned int GetFrameCount() const;
};

class DisplayObjectBase;

class DisplayList
{
public:
    void MarkAllEntriesForRemoval(DisplayObjectBase* pParent, unsigned int flags);
    char pad[0x38];
};

class Sprite
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual unsigned int GetLoopingFrame();
    virtual void v112();
    virtual void v113();
    virtual void OnEndOfTimeline(unsigned int val);
    void IncrementFrameAndCheckForLoop();

    char pad08[0xd0];
    DisplayList mDisplayList;       // 0xd8
    TimelineDef* pDef;              // 0x110
    int PlayStatePriv;              // 0x118
    unsigned int CurrentFrame;      // 0x11c
    char pad120[0x18];
    unsigned char Flags;            // 0x138
};

// src: PC_PDB_2019 0x14226c9e0
void Sprite::IncrementFrameAndCheckForLoop()
{
    ++CurrentFrame;
    unsigned int loopFrame = GetLoopingFrame();
    unsigned int frameCount = pDef->GetFrameCount();
    if (loopFrame < frameCount && CurrentFrame >= loopFrame)
    {
        CurrentFrame = loopFrame ? loopFrame - 1 : 0;
        return;
    }
    if (CurrentFrame >= frameCount)
    {
        Flags |= 2;
        CurrentFrame = 0;
        if (frameCount > 1)
            mDisplayList.MarkAllEntriesForRemoval((DisplayObjectBase*)this, 0);
        else
            OnEndOfTimeline(1);
    }
}

} }
}   // namespace f4m_14226c9e0

// @f4 0x14226cb00
namespace f4m_14226cb00 {
struct Result_14226cb00 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual bool unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual bool unka0(int action) = 0;
};

struct Handler_14226cb00 {
    virtual void unk00() = 0;
    virtual Result_14226cb00* unk08() = 0;
    virtual Result_14226cb00* unk10() = 0;
};

struct State_14226cb00 {
    uint32_t slots[0x1b];      
    uint8_t unk6c;             
    uint8_t index6d;           
    uint8_t unk6e[0xcb];       
    uint8_t mode;              
};

bool FUN_1422047b0(State_14226cb00* state, int action);

bool FUN_14226cb00(State_14226cb00* state, int action)
{
    if (action == 1)
        return FUN_1422047b0(state, action);

    if (state->mode == 0)
    {
        uint8_t index = state->index6d;
        if (index != 0)
        {
            Handler_14226cb00* handler = reinterpret_cast<Handler_14226cb00*>(&state->slots[index]);
            Result_14226cb00* result = handler->unk10();
            return result->unka0(action);
        }
    }
    if (state->mode == 2)
    {
        uint8_t index = state->index6d;
        if (index != 0)
        {
            Handler_14226cb00* handler = reinterpret_cast<Handler_14226cb00*>(&state->slots[index]);
            Result_14226cb00* result = handler->unk08();
            return result->unk60();
        }
        return false;
    }
    return state->mode == 1;
}
}   // namespace f4m_14226cb00

// @f4 0x14226cbc0
namespace f4m_14226cbc0 {
namespace Scaleform {
namespace GFx {

class InteractiveObject;

class FocusGroupDescr
{
public:
    bool IsFocused(const InteractiveObject* ch) const;

    char pad00[0x50];
    bool bFlag50;                   // 0x50
    char pad51[0x60 - 0x51];
};

class MovieImpl
{
public:
    bool IsKeyboardFocused(const InteractiveObject* ch, unsigned int controllerIdx) const;

    char pad00[10576];
    FocusGroupDescr FocusGroups[16];            // 10576
    unsigned int FocusGroupsCnt_pad;            // 12112
    unsigned char FocusGroupIndexes[16];        // 12116
};

// src: PC_PDB_2019 0x14226cbc0
bool MovieImpl::IsKeyboardFocused(const InteractiveObject* ch, unsigned int controllerIdx) const
{
    if (FocusGroups[FocusGroupIndexes[controllerIdx]].IsFocused(ch)
        && FocusGroups[FocusGroupIndexes[controllerIdx]].bFlag50)
        return true;
    return false;
}
}
}
}   // namespace f4m_14226cbc0

// @f4 0x14226cc30
namespace f4m_14226cc30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

struct DisplayObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual const void* unknown010() const;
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
    virtual bool unknown0f0() const;
};

struct Sprite
{
    uint32_t unknown000[0x1b];
    uint8_t unknown06c;
    uint8_t unknown06d;
    uint8_t unknown06e[0xd2];
};

}
}

bool FUN_14226cc30(const Scaleform::GFx::Sprite* object)
{
    uint8_t index = object->unknown06d;
    if (index != 0)
    {
        uint64_t wideIndex = index;
        const uint32_t* slot = &object->unknown000[wideIndex];
        const Scaleform::GFx::DisplayObjectBase* child = (const Scaleform::GFx::DisplayObjectBase*)slot;
        const void* render = child->unknown010();
        const Scaleform::GFx::DisplayObjectBase* result = (const Scaleform::GFx::DisplayObjectBase*)render;
        return result->unknown0f0();
    }
    return false;
}
}   // namespace f4m_14226cc30

// @f4 0x14226ccd0
namespace f4m_14226ccd0 {
namespace Scaleform
{
    class WeakProxy;

    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        mutable int RefCount;
    };

    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        mutable WeakProxy* pWeakProxy;
    };

    class LogMessageId
    {
    public:
        LogMessageId(int id) : Id(id) {}
        LogMessageId(const LogMessageId& other) : Id(other.Id) {}

        int Id;
    };

    enum LogMessageType
    {
        Log_Warning = 0x21000
    };

    class Log
    {
    public:
        virtual ~Log();
        virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, va_list argList);
    };

    namespace GFx
    {
        template<class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase() {}

            // src: PC_PDB_2019 0x14226ccd0
            void LogWarning(const char* pfmt, ...) const
            {
                va_list argList;
                va_start(argList, pfmt);
                Log* plog = static_cast<const Derived*>(this)->GetLog();
                if (plog)
                    plog->LogMessageVarg(Log_Warning, pfmt, argList);
                va_end(argList);
            }
        };

        class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase>
        {
        public:
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual void VirtualSlot11();
            virtual void VirtualSlot12();
            virtual void VirtualSlot13();
            virtual void VirtualSlot14();
            virtual void VirtualSlot15();
            virtual void VirtualSlot16();
            virtual void VirtualSlot17();
            virtual void VirtualSlot18();
            virtual void VirtualSlot19();
            virtual void VirtualSlot20();
            virtual void VirtualSlot21();
            virtual void VirtualSlot22();
            virtual void VirtualSlot23();
            virtual void VirtualSlot24();
            virtual void VirtualSlot25();
            virtual void VirtualSlot26();
            virtual void VirtualSlot27();
            virtual void VirtualSlot28();
            virtual void VirtualSlot29();
            virtual void VirtualSlot30();
            virtual void VirtualSlot31();
            virtual void VirtualSlot32();
            virtual void VirtualSlot33();
            virtual void VirtualSlot34();
            virtual void VirtualSlot35();
            virtual void VirtualSlot36();
            virtual void VirtualSlot37();
            virtual void VirtualSlot38();
            virtual void VirtualSlot39();
            virtual void VirtualSlot40();
            virtual void VirtualSlot41();
            virtual void VirtualSlot42();
            virtual void VirtualSlot43();
            virtual void VirtualSlot44();
            virtual void VirtualSlot45();
            virtual void VirtualSlot46();
            virtual void VirtualSlot47();
            virtual void VirtualSlot48();
            virtual void VirtualSlot49();
            virtual void VirtualSlot50();
            virtual void VirtualSlot51();
            virtual void VirtualSlot52();
            virtual void VirtualSlot53();
            virtual void VirtualSlot54();
            virtual void VirtualSlot55();
            virtual void VirtualSlot56();
            virtual void VirtualSlot57();
            virtual void VirtualSlot58();
            virtual void VirtualSlot59();
            virtual void VirtualSlot60();
            virtual void VirtualSlot61();
            virtual void VirtualSlot62();
            virtual void VirtualSlot63();
            virtual void VirtualSlot64();
            virtual void VirtualSlot65();
            virtual void VirtualSlot66();
            virtual void VirtualSlot67();
            virtual void VirtualSlot68();
            virtual void VirtualSlot69();
            virtual void VirtualSlot70();
            virtual void VirtualSlot71();
            virtual void VirtualSlot72();
            virtual void VirtualSlot73();
            virtual void VirtualSlot74();
            virtual void VirtualSlot75();
            virtual Log* GetLog() const;
        };

        template void LogBase<DisplayObjectBase>::LogWarning(const char* pfmt, ...) const;
    }
}
}   // namespace f4m_14226ccd0

// @f4 0x14226cd30
namespace f4m_14226cd30 {
struct Object_14226cd30
{
    uint8_t unk00[0x6d];
    uint8_t index;              
};

struct Base_14226cd30
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct Result_14226cd30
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
    virtual bool unkf8();
};

bool FUN_14226cd30(Object_14226cd30* object)
{
    uint8_t index = object->index;
    if (index != 0)
    {
        Base_14226cd30* base = (Base_14226cd30*)((uint32_t*)object + (uint32_t)index);
        Result_14226cd30* result = (Result_14226cd30*)base->unk10();
        return result->unkf8();
    }
    return false;
}
}   // namespace f4m_14226cd30

// @f4 0x14226cd70
namespace f4m_14226cd70 {
namespace Scaleform { namespace GFx {
struct EventId;
class AvmSpriteBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool OnEvent(const EventId& id);   // 40
};
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual void v1();
    virtual AvmSpriteBase* ToAvmSpriteBase();   // 10
};
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() const { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<size_t>(this) + static_cast<size_t>(AvmObjOffset) * 4); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;   // 6d
};
class Sprite : public DisplayObjectBase {
public:
    virtual bool OnEvent(const EventId& id);
    AvmSpriteBase* GetAvmSprite() const { return GetAvmObjImpl()->ToAvmSpriteBase(); }
};
}}

// src: PC_PDB_2019 0x14226cd70
bool Scaleform::GFx::Sprite::OnEvent(const EventId& id) {
    if (HasAvmObject())
        return GetAvmSprite()->OnEvent(id);
    return false;
}
}   // namespace f4m_14226cd70

// @f4 0x14226cdb0
namespace f4m_14226cdb0 {
// Empty stub: returns immediately without touching any state.
void FUN_14226cdb0() {
}
}   // namespace f4m_14226cdb0

// @f4 0x14226cdc0
namespace f4m_14226cdc0 {
namespace Scaleform {
namespace GFx {
class EventId {
public:
    enum Type { Event_LoadProgress = 0x1000002 };

    explicit EventId(Type type)
        : id(type), wcharCode(0), keyCode(0), asciiCode(0), mouseAndKeyState(NoMouse << 8) {}

private:
    enum { NoMouse = 0xff };
    Type id;
    uint32_t wcharCode;
    uint32_t keyCode;
    uint8_t asciiCode;
    uint32_t mouseAndKeyState;
};

class AvmSpriteBase;
class AvmInteractiveObjBase;

struct AvmSpriteVTable {
    void (*precedingSlots[8])();
    bool (*onEvent)(AvmSpriteBase* sprite, const EventId& event);
};

class AvmSpriteBase {
public:
    bool OnEvent(const EventId& event) {
        return vtable->onEvent(this, event);
    }

private:
    const AvmSpriteVTable* vtable;
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
};

class Sprite {
public:
    virtual void OnEventLoadProgress();

private:
    unsigned char displayObjectState[0x6d - sizeof(void*)];
    unsigned char avmObjectOffsetInWords;
};

// src: PC_PDB_2019 0x14226cdc0
void Sprite::OnEventLoadProgress() {
    if (avmObjectOffsetInWords) {
        EventId event(EventId::Event_LoadProgress);
        AvmDisplayObjBase* avm = reinterpret_cast<AvmDisplayObjBase*>(
            reinterpret_cast<unsigned char*>(this) + sizeof(uint32_t) * avmObjectOffsetInWords);
        avm->ToAvmSpriteBase()->OnEvent(event);
    }
}
}
}
}   // namespace f4m_14226cdc0

// @f4 0x14226ce10
namespace f4m_14226ce10 {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* beforeFree[12];
        void (*Free)(MemoryHeap*, void*);
    };
    const VTable* methods;

public:
    void Free(void* allocation) { methods->Free(this, allocation); }
};
}
extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace GFx {
class CharacterHandle {
    int RefCount;

public:
    ~CharacterHandle();
    static void operator delete(void* allocation) { DAT_146577eb0->Free(allocation); }
    void Release()
    {
        --RefCount;
        if (RefCount <= 0)
            delete this;
    }
};

class CharacterHandlePtr {
    CharacterHandle* pHandle;

public:
    operator bool() const { return pHandle != nullptr; }
    void Clear()
    {
        if (pHandle)
            pHandle->Release();
        pHandle = nullptr;
    }
};

class Sprite;
class AvmSpriteBase {
    struct VTable {
        void* beforeSetHitAreaNotify[32];
        void (*SetHitAreaNotify)(AvmSpriteBase*, Sprite*);
    };
    const VTable* methods;

public:
    void SetHitAreaNotify(Sprite* hitArea) { methods->SetHitAreaNotify(this, hitArea); }
};

class AvmDisplayObjBase {
    struct VTable {
        void* beforeToAvmSpriteBase[2];
        AvmSpriteBase* (*ToAvmSpriteBase)(AvmDisplayObjBase*);
    };
    const VTable* methods;

public:
    AvmSpriteBase* ToAvmSpriteBase() { return methods->ToAvmSpriteBase(this); }
};

class DisplayObjectBase {
protected:
    enum { Flag_Unloaded = 0x1000 };
    unsigned char characterState[0x62];
    unsigned short Flags;
    unsigned char depthState;
    unsigned char AvmObjOffset;

    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
    }

public:
    virtual void OnEventUnload();
};

class InteractiveObject : public DisplayObjectBase {
public:
    virtual void OnEventUnload();
};

class DisplayList {
    unsigned char listState[0x50];

public:
    void Clear(DisplayObjectBase* owner);
};

class DisplayObjContainer : public InteractiveObject {
    unsigned char interactiveState[0x68];

protected:
    DisplayList mDisplayList;
};

class Sprite : public DisplayObjContainer {
    CharacterHandlePtr pHitAreaHandle;
    Sprite* pHitAreaHolder;

public:
    virtual void OnEventUnload();
    Sprite* GetHitArea() const
    {
        struct VTable {
            void* beforeGetHitArea[120];
            Sprite* (*GetHitArea)(const Sprite*);
        };
        const VTable* const* methods = reinterpret_cast<const VTable* const*>(this);
        return (*methods)->GetHitArea(this);
    }
};

// src: PC_PDB_2019 0x14226ce10
void Sprite::OnEventUnload()
{
    Flags |= Flag_Unloaded;
    if (pHitAreaHandle) {
        Sprite* hitArea = GetHitArea();
        if (hitArea)
            hitArea->pHitAreaHolder = nullptr;
        pHitAreaHandle.Clear();
        if (AvmObjOffset)
            GetAvmObj()->ToAvmSpriteBase()->SetHitAreaNotify(nullptr);
    }
    mDisplayList.Clear(this);
    InteractiveObject::OnEventUnload();
}
}}
}   // namespace f4m_14226ce10

// @f4 0x14226ced0
namespace f4m_14226ced0 {
namespace Scaleform {
namespace GFx {

struct EventId {
    uint32_t Id;
    uint32_t WcharCode;
    uint32_t KeyCode;
    uint8_t AsciiCode;
    uint8_t pad0D;
    uint16_t pad0E;
    uint32_t SpecialKeysState;

    EventId(uint32_t id)
        : Id(id)
        , WcharCode(0)
        , KeyCode(0)
        , AsciiCode(0)
        , SpecialKeysState(0xff00) {}
};

class AvmSpriteBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool OnEvent(const EventId& id);
};

class AvmDisplayObjBase {
public:
    virtual void v0();
    virtual void v1();
    virtual AvmSpriteBase* ToAvmSprite();
};

class Sprite {
public:
    virtual void OnEventXmlsocketOnxml();

    bool OnEvent(const EventId& id) {
        if (AvmObjOffset != 0) {
            AvmDisplayObjBase* pAvm = reinterpret_cast<AvmDisplayObjBase*>(
                reinterpret_cast<char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
            return pAvm->ToAvmSprite()->OnEvent(id);
        }
        return false;
    }

    uint64_t unk08[12];
    uint32_t unk68;
    uint8_t unk6C;
    uint8_t AvmObjOffset;
};

// src: PC_PDB_2019 0x14226ced0
void Sprite::OnEventXmlsocketOnxml() {
    if (AvmObjOffset != 0) {
        EventId ev(0x01000007);
        AvmDisplayObjBase* pAvm = reinterpret_cast<AvmDisplayObjBase*>(
            reinterpret_cast<char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
        pAvm->ToAvmSprite()->OnEvent(ev);
    }
}

}
}
}   // namespace f4m_14226ced0

// @f4 0x14226cf20
namespace f4m_14226cf20 {
// src: PC_PDB_2019 0x14226cf20
namespace Scaleform { namespace GFx {

enum FocusMovedType { GFx_FocusMovedByMouse = 1, GFx_FocusMovedByKeyboard = 2 };

class EventId
{
public:
    enum IdCode { Event_SetFocus = 0x2000 };
    unsigned int Id;
    unsigned int WcharCode;
    unsigned int KeyCode;
    unsigned char AsciiCode;
    char pad0d[3];
    unsigned char KeysState;
    unsigned char ControllerIndex;
    unsigned short RollOverCnt;
    EventId(unsigned int id) : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), KeysState(0), ControllerIndex(0), RollOverCnt(0) {}
};

class AvmInteractiveObjBase
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual bool IsTabable() const; // slot 12 (+0x60)
};

class AvmDisplayObjBase
{
public:
    virtual void V0();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase(); // slot 1 (+0x08)
};

struct MovieImpl_14226cf20
{
    char pad[0x2f80];
    unsigned int Flags; // +0x2f80
    int GetFocusRectMode() const
    {
        unsigned int v = (Flags >> 28) & 3;
        return (v == 3) ? -1 : (int)v;
    }
};

struct ASMovieRoot_14226cf20
{
    char pad[0x10];
    MovieImpl_14226cf20* pMovieImpl;
};

class Sprite
{
public:
    char pad08[0x18];
    ASMovieRoot_14226cf20* pASRoot;   // +0x20
    char pad28[0x45];
    unsigned char AvmObjOffset;       // +0x6d

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() { return (AvmDisplayObjBase*)((char*)this + (unsigned __int64)AvmObjOffset * 4); }
    void OnEvent(const EventId& id);
    void CallOnEvent(const EventId& id);
    virtual void OnGettingKeyboardFocus(unsigned int controllerIdx, FocusMovedType fmt);
};

struct SpriteVTable_14226cf20
{
    void* slots[100];
    bool (*OnEvent)(Sprite* self, const EventId& id); // +0x320
};

void Sprite::OnGettingKeyboardFocus(unsigned int controllerIdx, FocusMovedType fmt)
{
    if (fmt == GFx_FocusMovedByKeyboard)
    {
        if (HasAvmObject() && GetAvmObjImpl()->ToAvmInteractiveObjBase()->IsTabable())
        {
            if (pASRoot->pMovieImpl->GetFocusRectMode() != 1)
            {
                EventId ev(EventId::Event_SetFocus);
                ev.ControllerIndex = (unsigned char)controllerIdx;
                (*(SpriteVTable_14226cf20**)this)->OnEvent(this, ev);
            }
        }
    }
}

} }
}   // namespace f4m_14226cf20

// @f4 0x14226cfc0
namespace f4m_14226cfc0 {
namespace Scaleform
{
namespace GFx
{

class Sprite
{
public:
    virtual void OnIntervalTimer(void* timer);
};

// src: PC_PDB_2019 0x14226cfc0
void Sprite::OnIntervalTimer(void* timer)
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14226cfc0

// @f4 0x14226cfd0
namespace f4m_14226cfd0 {
// src: PC_PDB_2019 0x14226cfd0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor)
    class KeyModifiers
    {
    public:
        KeyModifiers() : States(0) {}

        unsigned char States;
    };

    namespace GFx
    {
        class MovieImpl;
        class InteractiveObject;

        // src: PDB 1.10.155 (enum values)
        namespace Key
        {
            enum Code
            {
                Return = 13,
                Space = 0x20
            };
        }

        // src: PDB 1.10.155 (header helpers G_Get3WayFlag, G_Is3WayFlagTrue)
        template <unsigned int N>
        int G_Get3WayFlag(unsigned int value)
        {
            unsigned int v = (value >> N) & 3;
            return (v == 3) ? -1 : int(v);
        }

        template <unsigned int N>
        bool G_Is3WayFlagTrue(unsigned int value)
        {
            return G_Get3WayFlag<N>(value) == 1;
        }

        // src: PDB 1.10.155 (members, IdCode, constructor, ConvertToButtonKeyCode)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x40,
                Event_Press = 0x400,
                Event_Release = 0x800,
                Event_KeyPress = 0x20000
            };

            EventId(unsigned long id, unsigned long c, unsigned char ascii, unsigned long wcharCode = 0,
                    unsigned char keyboardIndex = 0)
                : Id(id), WcharCode(wcharCode), KeyCode(c), AsciiCode(ascii), RollOverCnt(0), MouseWheelDelta(0)
            {
                KeyboardIndex = keyboardIndex;
            }

            int ConvertToButtonKeyCode() const;

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                uint8_t unknown00c[0x4];
            };
            unsigned char RollOverCnt;
            union
            {
                char KeyboardIndex;
                uint8_t unknown011[0x1];
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (members, IsKeyboardFocused, IsAlwaysEnableKeyboardPress)
        class MovieImpl
        {
        public:
            bool IsKeyboardFocused(const InteractiveObject* ch, unsigned int controllerIdx) const;

            bool IsAlwaysEnableKeyboardPress() const { return G_Is3WayFlagTrue<26>(Flags); }

            uint8_t unknown0000[0x2f80];
            unsigned long Flags;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        class AvmSpriteBase;

        // src: PDB 1.10.155 (slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual void unknown008();
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual bool OnEvent(const EventId& id) = 0;
        };

        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
        {
        };

        class AvmSpriteBase : public AvmDisplayObjContainerBase
        {
        };

        // src: PDB 1.10.155 (slots, members, HasAvmObject, GetAvmObjImpl, GetMovieImpl)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknownVirtual028();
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

            bool HasAvmObject() const { return AvmObjOffset != 0; }

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
            }

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x45];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (slots)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
        };

        // src: PDB 1.10.155 (slots, KeyMask)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum KeyMask
            {
                KeyMask_KeyPress = 0x10000
            };

            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual bool IsFocusRectEnabled() const;
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);
        };

        class DisplayObjContainer : public InteractiveObject
        {
        };

        // src: PDB 1.10.155 (OnKeyEvent, GetAvmSprite)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual bool OnKeyEvent(const EventId& id, int* pkeyMask);

            AvmSpriteBase* GetAvmSprite() { return GetAvmObjImpl()->ToAvmSpriteBase(); }
        };

        bool Sprite::OnKeyEvent(const EventId& id, int* pkeyMask)
        {
            if (!HasAvmObject())
            {
                return false;
            }

            bool handled = false;
            if (id.Id == EventId::Event_KeyDown)
            {
                handled = GetAvmSprite()->OnEvent(id);

                // a key press that was already handled is not handled again
                if (!(*pkeyMask & InteractiveObject::KeyMask_KeyPress))
                {
                    int keyCode = id.ConvertToButtonKeyCode();
                    if (keyCode && (handled = GetAvmSprite()->OnEvent(EventId(EventId::Event_KeyPress, short(keyCode), 0))) != 0)
                    {
                        *pkeyMask |= InteractiveObject::KeyMask_KeyPress;
                    }
                }

                MovieImpl* movie = GetMovieImpl();
                if (movie->IsKeyboardFocused(this, id.KeyboardIndex) &&
                    (id.KeyCode == Key::Return || id.KeyCode == Key::Space))
                {
                    if (IsFocusRectEnabled() || movie->IsAlwaysEnableKeyboardPress())
                    {
                        // a focused sprite takes Enter and Space as a press and a release
                        EventId e(id);
                        e.Id = EventId::Event_Press;
                        GetAvmSprite()->OnEvent(e);
                        e.Id = EventId::Event_Release;
                        GetAvmSprite()->OnEvent(e);
                    }
                }
                return handled;
            }
            else
            {
                return GetAvmSprite()->OnEvent(id);
            }
        }
    }
}
}   // namespace f4m_14226cfd0
