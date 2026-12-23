// src/f4staging/f4blk_1422f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include <math.h>

// @f4 0x1422ff0a0
namespace f4m_1422ff0a0 {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
    T x, y;

    Point(T x, T y) : x(x), y(y) {}
};

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

namespace Math2D {
template <class SegmentPoint, class QueryPoint>
float PointToSegmentPos(const SegmentPoint& start, const SegmentPoint& end,
                        const QueryPoint& point);
}

}
namespace GFx {

using Render::Point;
using Render::Rect;


// src: PC_PDB_2019 0x1422ff0a0
Point<float> ClosestPointOnRectangle(const Rect<float>& r, const Point<float>& p)
{
    const Point<float> topLeft(r.x1, r.y1);
    const Point<float> topRight(r.x2, r.y1);
    const Point<float> bottomLeft(r.x1, r.y2);
    const Point<float> bottomRight(r.x2, r.y2);
    const float left = r.x1;
    const float top = r.y1;
    const float right = r.x2;
    const float bottom = r.y2;

    enum Region
    {
        Left = 0, Middle = 1, Right = 2,
        Top = 0, Center = 0x10, Bottom = 0x20
    };

    unsigned region;
    if (left >= p.x)
        region = Left;
    else if (p.x >= right)
        region = Right;
    else
        region = Middle;
    if (top >= p.y)
        region |= Top;
    else if (p.y >= bottom)
        region |= Bottom;
    else
        region |= Center;

    switch (region)
    {
    case Left | Top:
        return Point<float>(left, top);
    case Left | Center:
    {
        const float t = Render::Math2D::PointToSegmentPos(topLeft, bottomLeft, p);
        return Point<float>((left - left) * t + left,
                            (bottom - top) * t + top);
    }
    case Left | Bottom:
        return Point<float>(left, bottom);
    case Middle | Top:
    {
        const float t = Render::Math2D::PointToSegmentPos(topLeft, topRight, p);
        return Point<float>((right - left) * t + left,
                            (top - top) * t + top);
    }
    case Middle | Center:
    case Middle | Bottom:
    {
        const float t = Render::Math2D::PointToSegmentPos(bottomLeft, bottomRight, p);
        return Point<float>((right - left) * t + left,
                            (bottom - bottom) * t + bottom);
    }
    case Right | Top:
        return Point<float>(right, top);
    case Right | Center:
    {
        const float t = Render::Math2D::PointToSegmentPos(topRight, bottomRight, p);
        return Point<float>((right - right) * t + right,
                            (bottom - top) * t + top);
    }
    case Right | Bottom:
        return Point<float>(right, bottom);
    default:
        return Point<float>(FLT_MAX, FLT_MAX);
    }
}

}
}
}   // namespace f4m_1422ff0a0

// @f4 0x1422ff380
namespace f4m_1422ff380 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void FUN_1423f1a60(uint64_t);
uint64_t FUN_142141270(uint64_t, uint64_t);
void FUN_142141350(uint64_t);

int64_t * FUN_1422ff380(uint64_t argument1,int64_t *argument2,uint64_t *argument3)



{

  int64_t *destination1;

  int64_t value2;

  

  value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*argument3 + 0x50)))((uint64_t)((int64_t *)*argument3), (uint64_t)(0xb0), (uint64_t)(0));

  if (value2 != 0) {

    FUN_1423f1a60((uint64_t)(value2));

  }

  value2 = FUN_142141270((uint64_t)(argument3),(uint64_t)(value2));

  if (value2 != 0) {

    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;

  }

  *argument2 = value2;

  if (value2 != 0) {

    destination1 = (int64_t *)(value2 + 8);

    *destination1 = *destination1 + -1;

    if (*destination1 == 0) {

      FUN_142141350((uint64_t)(value2));

    }

  }

  return argument2;

}
}   // namespace f4m_1422ff380

// @f4 0x1422ff400
namespace f4m_1422ff400 {
// src: PC_PDB_2019 0x1422ff400 (declaration types; members are read and written at byte offsets)

struct MemoryHeap1422ff400
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(size_t size, const void* info);
};

struct MovieImpl1422ff400
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
    virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
    virtual MemoryHeap1422ff400* GetMovieHeap();
};

uint8_t* FUN_1421e5660(uint8_t*);
uint8_t* FUN_1423e76e0(uint8_t*);

struct StaticTextCharacter1422ff400
{
    uint8_t pad0[0x170];
    uint8_t* pHighlight;
};

uint8_t* FUN_1422ff400(StaticTextCharacter1422ff400* self)
{
    if (!self->pHighlight) {
        MemoryHeap1422ff400* heap = ((MovieImpl1422ff400*)FUN_1421e5660((uint8_t*)self))->GetMovieHeap();
        uint8_t* mem = (uint8_t*)heap->Alloc(0x38, 0);
        uint8_t* p;
        if (mem) {
            FUN_1423e76e0(mem);
            p = mem;
        } else {
            p = 0;
        }
        self->pHighlight = p;
    }
    return self->pHighlight;
}
}   // namespace f4m_1422ff400

// @f4 0x1422ff490
namespace f4m_1422ff490 {
struct Arg1;
struct Object;

struct Arg1
{
	float f0;
	float f4;
};

struct Object
{
	char pad00[0x20];
	float f20;
	float f24;
	float f28;
	float f2c;
};



unsigned char FUN_1422ff490(Object* apThis, Arg1* apArg1)
{
	float v0 = apArg1->f0;
	if (apThis->f28 >= v0)
	{
	if (v0 >= apThis->f20)
	{
	float v1 = apThis->f2c;
	float v2 = apArg1->f4;
	if (v1 >= v2)
	{
	if (v2 >= apThis->f24)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1422ff490

// @f4 0x1422ff4c0
namespace f4m_1422ff4c0 {
// Does nothing (an empty override or callback).
void FUN_1422ff4c0()
{
}
}   // namespace f4m_1422ff4c0

// @f4 0x1422ff4d0
namespace f4m_1422ff4d0 {
struct FUN_1422ff4d0_Object;
void FUN_14210ecb0(FUN_1422ff4d0_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct FUN_1422ff4d0_Ptr
{
    FUN_1422ff4d0_Object* object;
    void FUN_1422ff4d0();
};

void FUN_1422ff4d0_Ptr::FUN_1422ff4d0()
{
    if (object)
        FUN_14210ecb0(object);
}
}   // namespace f4m_1422ff4d0

// @f4 0x1422ff4e0
namespace f4m_1422ff4e0 {
// Does nothing (an empty override or callback).
void FUN_1422ff4e0()
{
}
}   // namespace f4m_1422ff4e0

// @f4 0x1422ff4f0
namespace f4m_1422ff4f0 {
// Does nothing (an empty override or callback).
void FUN_1422ff4f0()
{
}
}   // namespace f4m_1422ff4f0

// @f4 0x1422ff500
namespace f4m_1422ff500 {
class RefCounted_1422ff500
{
public:
    void FUN_14210ecb0();       // Release
};

// A 16-byte element holding a counted reference.
struct Element_1422ff500
{
    ~Element_1422ff500()
    {
        if (object)
            object->FUN_14210ecb0();
    }

    RefCounted_1422ff500* object;
    void* extra;
};

// Destroys count elements, last first (Scaleform DestructArray).
void FUN_1422ff500(Element_1422ff500* elements, size_t count)
{
    elements += count - 1;
    for (size_t i = 0; i < count; ++i, --elements)
        elements->~Element_1422ff500();
}
}   // namespace f4m_1422ff500

// @f4 0x1422ff560
namespace f4m_1422ff560 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ff560
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
namespace UTF8Util
{
    UInt32   __stdcall DecodeNextChar_Advance0(const char** putf8Buffer);
    inline UInt32 DecodeNextChar(const char** putf8Buffer)
    {
        UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
        if (ch == 0)
            (*putf8Buffer)--;
        return ch;
    }
}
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
class RefCountImplCore
{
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
}}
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
inline int __cdecl SFtoupper(int c)
{
    return (c >= 'a' && c <= 'z') ? c - 'a' + 'A' : c;
}
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringLH : public String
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
struct ASStringNodeHolder
{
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
class CharacterDef : public Resource
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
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
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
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
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace GFx {
class StaticTextSnapshotData : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    int             FindTextA(UPInt start, const char* query, bool bcaseSensitive) const;
private:
    struct CharRef
    {
    };
    ArrayLH<CharRef>       StaticTextCharRefs;
    StringLH               SnapshotString;
};
}}
namespace Scaleform {
namespace GFx {
int   StaticTextSnapshotData::FindTextA(UPInt start, const char* query, bool bcaseSensitive) const
{
    int startidx = (int)start;
    UInt32 chr;
    UInt32 first = UTF8Util::DecodeNextChar(&query);
    const char* string = SnapshotString.ToCStr();
    for(int i = 0;
        (chr = UTF8Util::DecodeNextChar(&string)) != 0;
        i++)
    {
        if (i >= startidx &&
            (( (bcaseSensitive && chr == first)) || (!bcaseSensitive && SFtoupper(chr) == SFtoupper(first))))
        {
            const char* s1 = string;
            const char* s2 = query;
            UInt32 c1, c2 = 0;
            int  skipCount;
            for(;;)
            {
                skipCount = -1;
                c2 = UTF8Util::DecodeNextChar(&s2);
                do
                {
                    c1 = UTF8Util::DecodeNextChar(&s1);
                    ++skipCount;
                }
                while (c1 == '\n');
                if (c1 == 0 || c2 == 0) break;
                if (bcaseSensitive)
                {
                    if (c1 != c2)
                        break;
                }
                else
                {
                    if (SFtoupper(c1) != SFtoupper(c2))
                        break;
                }
            }
            if (c2 == 0)
            {
                return i;
            }
            if (c1 == 0)
            {
                return -1;
            }
            i -= skipCount;
        }
        else if (chr == '\n')
            --i;
    }
    return -1;
}
}}
}   // namespace f4m_1422ff560

// @f4 0x1422ff890
namespace f4m_1422ff890 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword20To0And24To4And28To8And2CToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[8];
    dest[1] = src[9];
    dest[2] = src[10];
    dest[3] = src[11];
    return dest;
}
}   // namespace f4m_1422ff890

// @f4 0x1422ff8b0
namespace f4m_1422ff8b0 {
struct ObjectWithPointer10 {
  void *unk00;
  void *unk08;
  void *pointer10;
};

void *FUN_1422ff8b0(ObjectWithPointer10 *object) { return object->pointer10; }
}   // namespace f4m_1422ff8b0

// @f4 0x1422ff8c0
namespace f4m_1422ff8c0 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_1422ff8c0(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_1422ff8c0

// @f4 0x1422ff8d0
namespace f4m_1422ff8d0 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_1422ff8d0(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_1422ff8d0

// @f4 0x1422ff8e0
namespace f4m_1422ff8e0 {
struct Elem {
    uint64_t key;
    uint64_t value;
};

struct Vec {
    Elem* data;
    uint64_t size;
};

uint64_t FUN_1422ff8e0(Vec* v)
{
    uint64_t total = 0;
    for (uint64_t i = 0; i < v->size; i++)
    {
        total += v->data[i].value;
    }
    return total;
}
}   // namespace f4m_1422ff8e0

// @f4 0x1422ff970
namespace f4m_1422ff970 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* FUN_1422ff970(Obj* self) { return self->m_value; }
}   // namespace f4m_1422ff970

// @f4 0x1422ff980
namespace f4m_1422ff980 {
struct FUN_1422ff980_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" float FUN_1422ff980(FUN_1422ff980_Struct* self)
{
    uint64_t count = self->unk08;
    float sum = 0.0f;
    if (count != 0) {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unk00);
        do {
            sum += *reinterpret_cast<float*>(ptr + 4);
            ptr += 8;
        } while (--count != 0);
    }
    return sum;
}
}   // namespace f4m_1422ff980

// @f4 0x1422ff9b0
namespace f4m_1422ff9b0 {
// Returns its argument unchanged.
void* FUN_1422ff9b0(void* object)
{
    return object;
}
}   // namespace f4m_1422ff9b0

// @f4 0x1422ff9c0
namespace f4m_1422ff9c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1422ff9c0(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_1422ff9c0

// @f4 0x1422ffa30
namespace f4m_1422ffa30 {
// Returns the fixed value 0x8200; what the value means is not known yet.
int FUN_1422ffa30()
{
    return 0x8200;
}
}   // namespace f4m_1422ffa30

// @f4 0x1422ffa40
namespace f4m_1422ffa40 {
// Reasoned: the angle of a direction from its x (0x00) and y (0x10) components.
struct FUN_1422ffa40_Matrix
{
    float FUN_1422ffa40() const;

    float x;      // 0x00
    float unk04[3];
    float y;      // 0x10
};

float FUN_1422ffa40_Matrix::FUN_1422ffa40() const
{
    return atan2f(y, x);
}
}   // namespace f4m_1422ffa40

// @f4 0x1422ffa50
namespace f4m_1422ffa50 {
// src: PC_PDB_2019 0x1422ffa50 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetData, ToCStr)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String();
        void AppendChar(unsigned long ch);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)3); }
        const char* ToCStr() const { return GetData()->Data; }

        unsigned __int64 HeapTypeBits;
    };

    class StringLH : public String
    {
    };

    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);

        // src: PDB 1.10.155 (function name, parameter name)
        inline unsigned long DecodeNextChar(const char** putf8Buffer)
        {
            unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
            {
                --*putf8Buffer;
            }
            return ch;
        }
    }

    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members)
            struct HighlightDesc
            {
                unsigned __int64 StartPos;
                unsigned __int64 Length;
                uint8_t unknown010[0x30];
            };

            // src: PDB 1.10.155 (size, operator*, operator++, IsFinished)
            class HighlighterRangeIterator
            {
            public:
                HighlightDesc operator*();
                void operator++(int);
                bool IsFinished() const;

                uint8_t unknown000[0x60];
            };

            class Highlighter
            {
            public:
                HighlighterRangeIterator GetRangeIterator(unsigned __int64 startPos = 0,
                                                          unsigned int flags = ~0u) const;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, GetTextHighlighter, GetManager)
        class StaticTextCharacter
        {
        public:
            struct HighlightDesc
            {
                Render::Text::Highlighter& GetManager() { return HighlightManager; }

                Render::Text::Highlighter HighlightManager;
            };

            HighlightDesc* GetTextHighlighter() { return pHighlight; }

            uint8_t unknown000[0x170];
            HighlightDesc* pHighlight;
        };

        // src: PDB 1.10.155 (members)
        class StaticTextSnapshotData
        {
        public:
            struct CharRef
            {
                Ptr<StaticTextCharacter> pChar;
                unsigned __int64 CharCount;
            };

            String GetSelectedText(bool binclNewLines) const;

            ArrayLH<CharRef, 2, ArrayDefaultPolicy> StaticTextCharRefs;
            StringLH SnapshotString;
        };

        String StaticTextSnapshotData::GetSelectedText(bool binclNewLines) const
        {
            String result;
            unsigned __int64 base = 0;
            unsigned __int64 done = 0;
            const char* pchar = SnapshotString.ToCStr();
            for (unsigned __int64 i = 0; i < StaticTextCharRefs.GetSize(); ++i)
            {
                StaticTextCharacter::HighlightDesc* highlight = StaticTextCharRefs[i].pChar->GetTextHighlighter();
                if (!highlight)
                {
                    continue;
                }

                Render::Text::HighlighterRangeIterator ranges = highlight->GetManager().GetRangeIterator();
                for (; !ranges.IsFinished(); ranges++)
                {
                    Render::Text::HighlightDesc desc = *ranges;
                    desc.StartPos += base;
                    unsigned __int64& first = desc.StartPos;
                    unsigned __int64 last = first + desc.Length;
                    if (last <= done)
                    {
                        continue;
                    }

                    while (done < first)
                    {
                        unsigned long ch = UTF8Util::DecodeNextChar(&pchar);
                        if (ch == '\n')
                        {
                            --done;
                        }
                        ++done;
                    }

                    for (unsigned __int64 index = done; index < last; ++index)
                    {
                        unsigned long ch;
                        do
                        {
                            ch = UTF8Util::DecodeNextChar(&pchar);
                            if (binclNewLines && ch == '\n')
                            {
                                result.AppendChar(ch);
                            }
                        } while (ch == '\n');
                        result.AppendChar(ch);
                    }
                    done = last;
                }
                base += StaticTextCharRefs[i].CharCount;
            }
            return result;
        }
    }
}
}   // namespace f4m_1422ffa50

// @f4 0x1422ffc60
namespace f4m_1422ffc60 {
// Forward declarations for Scaleform types

struct GString // src: PDB 1.10.155
{
};

struct GFxStaticTextSnapshotData // src: PDB 1.10.155
{
  char pad_0x0[0x18];
  unsigned __int64 field_18; // offset 0x18
};

extern "C" {
  void FUN_142122ec0(GString* result); // String::String // src: PDB 1.10.155
  void FUN_142123f80(GString* str, unsigned int ch); // String::AppendChar // src: PDB 1.10.155
  unsigned int FUN_14211cf90(const char** pchar); // UTF8Util::DecodeNextChar_Advance0 // src: PDB 1.10.155
}

GString* FUN_1422ffc60(GFxStaticTextSnapshotData* pThis, GString* result, unsigned __int64 start, unsigned __int64 end, bool inclNewLines)
{
  FUN_142122ec0(result);
  const char* pchar = (const char*)((pThis->field_18 & 0xFFFFFFFFFFFFFFFCULL) + 12);
  if (start < end)
  {
    do
    {
      unsigned int ch = FUN_14211cf90(&pchar);
      if (ch == 0)
        break;
      if (ch != 0xa)
      {
        FUN_142123f80(result, ch);
        ++start;
      }
      else if (inclNewLines)
      {
        FUN_142123f80(result, 0xa);
      }
    }
    while (start < end);
  }
  return result;
}
}   // namespace f4m_1422ffc60

// @f4 0x1422ffd10
namespace f4m_1422ffd10 {
// A lookup request: result slot, an opaque handle and a one-byte filter flag.
struct Request {
    void*   result;                 // +0x00
    uint8_t pad0[0x10 - 0x08];
    void*   handle;                 // +0x10
    uint8_t pad1[0x24 - 0x18];
    uint8_t filter;                 // +0x24
};

struct Context {
    uint8_t pad[0x90];
    void*   source;                 // +0x90
};

extern "C" void* FUN_1421e65e0(void* a1, void* a2, void* a3, uint8_t a4, void* a5);

uint32_t FUN_1422ffd10(Context* a1, void* a2, Request* a3)
{
    void* found = FUN_1421e65e0(a1, a1->source, a2, a3->filter, a3->handle);
    a3->result = found;
    return found ? 1 : 2;
}
}   // namespace f4m_1422ffd10

// @f4 0x1422ffd50
namespace f4m_1422ffd50 {
// Returns the fixed value 0x5; what the value means is not known yet.
int FUN_1422ffd50()
{
    return 0x5;
}
}   // namespace f4m_1422ffd50

// @f4 0x1422ffd60
namespace f4m_1422ffd60 {
// Returns the fixed value 0x5; what the value means is not known yet.
int FUN_1422ffd60()
{
    return 0x5;
}
}   // namespace f4m_1422ffd60

// @f4 0x1422ffd70
namespace f4m_1422ffd70 {
struct Object_1422ffd70
{
    uint32_t FUN_1422ffd70() const;

    uint8_t unk00[0x68];
    uint8_t unkBits : 1; // 0x68
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_1422ffd70::FUN_1422ffd70() const
{
    return flag;
}
}   // namespace f4m_1422ffd70

// @f4 0x1422ffd80
namespace f4m_1422ffd80 {
struct Object_1422ffd80
{
    uint32_t FUN_1422ffd80() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 13; // 0x1C
    uint32_t flag : 1;    // bit 13
};

// Returns flag bit 13.
uint32_t Object_1422ffd80::FUN_1422ffd80() const
{
    return flag;
}
}   // namespace f4m_1422ffd80
