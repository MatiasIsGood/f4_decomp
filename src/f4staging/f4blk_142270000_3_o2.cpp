// src/f4staging/f4blk_142270000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422730b0
namespace f4m_1422730b0 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorGH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    void Resize(unsigned __int64 newSize);
};

template <class ArrayDataType>
class ArrayBase {
public:
    ArrayDataType Data;

    unsigned __int64 GetSize() const { return Data.Size; }
    typename ArrayDataType::ValueType* GetDataPtr() { return Data.Data; }
    const typename ArrayDataType::ValueType* GetDataPtr() const { return Data.Data; }
    void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> > {
};

namespace GFx {

class Task {
public:
    virtual ~Task();
    char pad_task[16];
};

class LoadBinaryTask : public Task {
public:
    // src: PC_PDB_2019 0x1422730b0
    bool GetData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data, int* fileLen, bool* succeeded) const;

    void* pLoadStates;
    void* Level0Path;
    void* Url;
    Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Data;
    int FileLen;
    volatile unsigned int Done;
    bool Succeeded;
};

bool LoadBinaryTask::GetData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* data, int* fileLen, bool* succeeded) const
{
    if (Done != 1)
        return false;

    data->Resize(Data.GetSize());
    memcpy(data->GetDataPtr(), Data.GetDataPtr(), Data.GetSize());
    *fileLen = FileLen;
    *succeeded = Succeeded;
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422730b0

// @f4 0x142273120
namespace f4m_142273120 {
namespace Scaleform {

class String
{
public:
    void operator=(const String& src) throw();
    void* pData;
};

namespace GFx {

class Task
{
public:
    virtual ~Task();
    virtual void v1();
    char pad08[0x10];
};

class LoadVarsTask : public Task
{
public:
    bool GetData(String* data, int* fileLen, bool* succeeded) const;

    void* pLoadStates;              // 0x18
    String Level0Path;              // 0x20
    String Url;                     // 0x28
    String Data;                    // 0x30
    int FileLen;                    // 0x38
    volatile unsigned int Done;     // 0x3c
    bool Succeeded;                 // 0x40
};

// src: PC_PDB_2019 0x142273120
bool LoadVarsTask::GetData(String* data, int* fileLen, bool* succeeded) const
{
    if (Done != 1)
        return false;
    *data = Data;
    *fileLen = FileLen;
    *succeeded = Succeeded;
    return true;
}

}
}
}   // namespace f4m_142273120

// @f4 0x142273180
namespace f4m_142273180 {
struct Record_142273180
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 value;
};
unsigned __int64 FUN_142273180(const Record_142273180* record)
{
    return record->value;
}
}   // namespace f4m_142273180

// @f4 0x142273190
namespace f4m_142273190 {
extern char DAT_142d271d0[];
extern char DAT_142eb9818[];

struct String_142273190
{
    uint64_t length;             
    uint32_t unk08;              
    char data[1];                
};

struct Holder_142273190
{
    String_142273190* string;    
};

static inline uint64_t StringLength_142273190(const String_142273190* str)
{
    return str->length & 0x7fffffffffffffffULL;
}

void FUN_142122ec0(void* context);
int FUN_1421246d0(const char* text, const char* suffix);
void FUN_142124670(void* context);
void FUN_142124140(void* context, const char* data, uint64_t length);

void* FUN_142273190(void* context, Holder_142273190* holder)
{
    FUN_142122ec0(context);
    String_142273190* first = (String_142273190*)((uintptr_t)holder->string & ~3ULL);
    if (StringLength_142273190(first) > 4)
    {
        if (FUN_1421246d0((const char*)first + 8 + StringLength_142273190(first), DAT_142d271d0) == 0)
        {
            FUN_142124670(context);
            String_142273190* second = (String_142273190*)((uintptr_t)holder->string & ~3ULL);
            FUN_142124140(context, second->data, StringLength_142273190(second) - 4);
            FUN_142124140(context, DAT_142eb9818, -1);
        }
    }
    return context;
}
}   // namespace f4m_142273190

// @f4 0x142273230
namespace f4m_142273230 {
// src: PC_PDB_2019 0x142273230
namespace Scaleform { namespace GFx {

class MoviePreloadTask {
public:
    unsigned char m_task[24];      // 0x00 base class Scaleform::GFx::Task
    void* pLoadStates;             // 0x18
    unsigned int LoadFlags;        // 0x20
    void* m_level0Path;            // 0x28
    void* m_url;                   // 0x30
    void* m_urlStrGfx;             // 0x38
    void* pDefImpl;                // 0x40
    volatile unsigned int Done;    // 0x48
    bool IsDone() const;
};

bool MoviePreloadTask::IsDone() const
{
    auto const& done = Done;
    return done == 1;
}

}}
}   // namespace f4m_142273230

// @f4 0x142273240
namespace f4m_142273240 {
namespace Scaleform
{
namespace GFx
{

// Load queue entry used by the multi-threaded loader.
class LoadQueueEntryMT
{
public:
    virtual bool IsPreloadingFinished();
};

bool LoadQueueEntryMT::IsPreloadingFinished() // src: PC_PDB_2019 0x142273240
{
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142273240

// @f4 0x142273400
namespace f4m_142273400 {
struct Object
{
    uint8_t pad0[0x6a];
    unsigned char m6a; // +0x6a
    uint8_t pad6b[0x4d];
    unsigned int mFlags; // +0xb8
};

int FUN_142203f40(void*);

void FUN_142273400(Object* apArg1)
{
    unsigned int flags = apArg1->mFlags;
    unsigned char isOptimized;
    if (((uint8_t)(flags >> 21) & 1) != 0)
    {
        if (((uint8_t)(flags >> 22) & 1) != 0)
        {
            goto L_shared;
        }
        isOptimized = 1;
    }
    else
    {
    L_shared: ;
        isOptimized = 0;
    }
    if ((flags & 0xc) == 0)
    {
        uint8_t stateBits = apArg1->m6a;
        stateBits >>= 6;
        stateBits = (uint8_t)~stateBits;
        if ((stateBits & 1) != 0)
        {
            switch ((int)(isOptimized == 0))
            {
            case 1:
                FUN_142203f40(apArg1);
                break;
            case -1:
                apArg1->mFlags = apArg1->mFlags | 0x400000u;
                break;
            }
            return;
        }
    }
    if (isOptimized != 0)
    {
        apArg1->mFlags = apArg1->mFlags | 0x400000u;
    }
}
}   // namespace f4m_142273400

// @f4 0x142273460
namespace f4m_142273460 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142273460(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142273460

// @f4 0x142273480
namespace f4m_142273480 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142273480(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142273480

// @f4 0x1422734a0
namespace f4m_1422734a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1422734a0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1422734a0

// @f4 0x1422734c0
namespace f4m_1422734c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1422734c0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1422734c0

// @f4 0x1422736c0
namespace f4m_1422736c0 {
// src: PC_PDB_2019 0x1422736c0
class MemMgr_1422736c0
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
	virtual void Free(void* p);
};

extern MemMgr_1422736c0* DAT_146577eb0;

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};
}

struct Elem_1422736c0
{
	Scaleform::RefCountNTSImpl* m_p;
	char m_pad[8];

	~Elem_1422736c0()
	{
		if (m_p != 0)
			m_p->Release();
	}
};

class Array_1422736c0
{
public:
	Elem_1422736c0* m_pData;
	unsigned __int64 m_uiSize;

	~Array_1422736c0();
};

// src: PC_PDB_2019 0x1422736c0
Array_1422736c0::~Array_1422736c0()
{
	Elem_1422736c0* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem_1422736c0* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem_1422736c0();
			--p;
		} while (--uiCount != 0);
	}

	MemMgr_1422736c0& mgr = *DAT_146577eb0;
	mgr.Free(m_pData);
}
}   // namespace f4m_1422736c0

// @f4 0x142273840
namespace f4m_142273840 {
struct Object;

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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142273740(void*, int);

void* FUN_142273840(void* apArg1, int apArg2)
{
    FUN_142273740(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142273840

// @f4 0x142273880
namespace f4m_142273880 {
namespace Scaleform {
class String;

namespace GFx {
class AvmInteractiveObjBase;
class AvmTextFieldBase;
class AvmButtonBase;
class AvmDisplayObjContainerBase;
class AvmSpriteBase;

class EventId {
public:
    enum IdCode { Event_EnterFrame = 2 };

    explicit EventId(IdCode id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0)
    {
    }

private:
    IdCode Id;
    unsigned int WcharCode;
    unsigned int KeyCode;
    unsigned char AsciiCode;
    union PointerState {
        struct Components {
            unsigned char ButtonId;
            unsigned char ControllerIndex;
            unsigned char KeyModifiers;
            unsigned char RollOverCount;
        };

        PointerState()
        {
            Values.ButtonId = 0;
            Values.ControllerIndex = 0xff;
            Values.KeyModifiers = 0;
            Values.RollOverCount = 0;
        }

        Components Values;
        unsigned int Packed;
    } Pointer;
};

class AvmCharacterBase {
public:
    virtual ~AvmCharacterBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual AvmButtonBase* ToAvmButtonBase();
    virtual AvmDisplayObjContainerBase* ToAvmDisplayObjContainerBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual const char* GetAbsolutePath(String* path) const;
    virtual bool HasEventHandler(const EventId& event) const;
    virtual bool OnEvent(const EventId& event);
};

class AvmButtonBase : public AvmCharacterBase {};

class Button {
public:
    virtual void AdvanceFrame(bool nextFrame, float framePos);

private:
    AvmCharacterBase* GetAvmObj()
    {
        return reinterpret_cast<AvmCharacterBase*>(reinterpret_cast<unsigned char*>(this) +
                                                  AvmObjOffset * sizeof(unsigned int));
    }

    unsigned char interactiveObjectData[0x65];
    unsigned char AvmObjOffset;
};

// src: PC_PDB_2019 0x142273880
void Button::AdvanceFrame(bool nextFrame, float)
{
    if (nextFrame && AvmObjOffset) {
        const EventId event(EventId::Event_EnterFrame);
        GetAvmObj()->ToAvmButtonBase()->OnEvent(event);
    }
}
}
}
}   // namespace f4m_142273880

// @f4 0x1422738d0
namespace f4m_1422738d0 {
struct Object_1422738d0
{
    uint8_t unk00[0x6a];
    uint8_t flags6a;                  
    uint8_t unk6b[0xb8 - 0x6b];
    uint8_t flagsb8;                  
};

int FUN_1422738d0(Object_1422738d0* object, uint8_t arg)
{
    int result = 0;

    if ((object->flagsb8 & 0xc) == 0)
    {
        uint8_t bit = (uint8_t)(object->flags6a >> 6);
        if ((uint8_t)~bit & 1)
        {
            result = (arg == 0) ? 1 : 0;
            return result;
        }
    }

    if (arg != 0)
        result = -1;

    return result;
}
}   // namespace f4m_1422738d0

// @f4 0x142273900
namespace f4m_142273900 {
void FUN_1420cad90(void*, void*, int);

void FUN_142273900(void* apArg1)
{
    FUN_1420cad90(apArg1, apArg1, 0);
}
}   // namespace f4m_142273900

// @f4 0x142273910
namespace f4m_142273910 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Button.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142273910
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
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
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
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
struct Scale9Grid : public NewOverrideBase<StatMD_CharDefs_Mem>
{
};
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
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
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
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
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline Entry*       GetParent() const { return pParent; }
};
class EntryData
{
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
    SnapshotPage*   pSnapshotPage;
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
    };
    inline TreeNode*  GetParent() const;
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
    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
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
    void        Remove(UPInt index, UPInt count);
    UPInt       GetSize() const
    {
        return GetReadOnlyData()->Children.GetSize();
    }
};
inline TreeNode* TreeNode::GetParent() const
{
    return static_cast<TreeNode*>(Context::Entry::GetParent());
}
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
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
    virtual Render::TreeContainer* GetRenderContainer() ;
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
    UInt16                  ClipDepth;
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
};
}}
namespace Scaleform {
namespace GFx {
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
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
}}
namespace Scaleform { namespace GFx {
class ButtonDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class Button : public InteractiveObject
{
public:
    enum ButtonState
    {
        Up,
        Over,
        Down,
        Hit,
        StatesCount
    };
    struct CharToRec
    {
    };
    typedef ArrayLH<CharToRec>  StateCharArray;
protected:
    ButtonDef*                          pDef;
    struct StateCharacters
    {
        Ptr<Render::TreeContainer> pRenNode;
        StateCharArray             Characters;
    }                                   States[StatesCount];
public:
    void                    ClearRenderTreeForState(ButtonState state);
};
}}
namespace Scaleform { namespace GFx {
void Button::ClearRenderTreeForState(ButtonState state)
{
    if (States[state].pRenNode)
    {
        States[state].pRenNode->Remove(0, States[state].pRenNode->GetSize());
        if (States[state].pRenNode->GetParent())
        {
            GetRenderContainer()->Remove(0, 1);
        }
    }
}
}}
}   // namespace f4m_142273910

// @f4 0x142273980
namespace f4m_142273980 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CharacterState
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
};

struct CharacterObject
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual CharacterState* unknown018() = 0;
};

struct Button
{
    uint8_t unknown000[16][4];
    uint8_t unknown040[0x2d];
    uint8_t unknown06d;
};

void FUN_142273980(Button* object)
{
    if (object->unknown06d)
    {
        CharacterObject* character = (CharacterObject*)&object->unknown000[object->unknown06d];
        CharacterState* state = character->unknown018();
        state->unknown0b0();
    }
}
}   // namespace f4m_142273980

// @f4 0x1422739b0
namespace f4m_1422739b0 {
// src: PC_PDB_2019 0x1422739b0

namespace Scaleform {
    template <class T>
    class Ptr {
    public:
        T* pObject;

        Ptr() : pObject(nullptr) {}
        Ptr(const Ptr& rhs) : pObject(rhs.pObject) {}
        Ptr(T* ptr) : pObject(ptr) {}
    };

    class MemoryHeap {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* AllocAligned(unsigned __int64 size, unsigned __int64 align, const void* allocInfo);
        virtual void* Alloc(unsigned __int64 size, const void* allocInfo);
    };

    namespace Render {
        namespace ContextImpl {
            struct Context {
                Scaleform::MemoryHeap* pHeap;
            };

            struct Entry {
                char pad00[8];
                unsigned __int64 RefCount;
            };
        }

        namespace TreeNode {
            struct NodeData {
                const unsigned char* virtualTable;
                char pad08[0x88];
            };
        }

        struct TreeNodeArray {
            unsigned __int64 pData[2];
        };

        class TreeContainer : public ContextImpl::Entry {
        public:
            struct NodeData : TreeNode::NodeData {
                TreeNodeArray Children;
            };
        };
    }

    namespace GFx {
        class DisplayObjectBase {
        public:
            char pad00[216];
        };

        class InteractiveObject : public DisplayObjectBase {
        };

        class ButtonDef;

        class Button : public InteractiveObject {
        public:
            enum ButtonState {
                Up = 0,
                Over = 1,
                Down = 2,
                HitTest = 3
            };

            ButtonDef* pDef;

            struct StateCharacters {
                Scaleform::Ptr<Scaleform::Render::TreeContainer> pRenNode;
                char pad08[24];
            };

            StateCharacters States[4];
            int LastMouseFlags;
            int mMouseFlags;
            int MouseState;

            Scaleform::Ptr<Scaleform::Render::TreeContainer> CreateStateRenderContainer(ButtonState buttonState);
        };
    }
}

extern "C" Scaleform::Render::ContextImpl::Context* FUN_1421e63f0(Scaleform::GFx::DisplayObjectBase* displayObj);
extern "C" void* FUN_142141270(Scaleform::Render::ContextImpl::Context* context, void* nodeData);
extern "C" void FUN_142141350(Scaleform::Render::ContextImpl::Entry* entry);
extern "C" void FUN_142061c50(Scaleform::Render::TreeNode::NodeData* nodeData, int type);
extern "C" const unsigned char DAT_142eb44e0[];

Scaleform::Ptr<Scaleform::Render::TreeContainer> Scaleform::GFx::Button::CreateStateRenderContainer(ButtonState buttonState)
{
    Scaleform::Render::ContextImpl::Context* renderContext = FUN_1421e63f0(this);
    Scaleform::Render::TreeContainer::NodeData* nodeData = (Scaleform::Render::TreeContainer::NodeData*)renderContext->pHeap->Alloc(160, nullptr);
    if (nodeData) {
        FUN_142061c50(nodeData, 2);
        nodeData->virtualTable = reinterpret_cast<const unsigned char*>(&DAT_142eb44e0);
        nodeData->Children.pData[1] = 0;
        nodeData->Children.pData[0] = 0;
    }
    Scaleform::Render::TreeContainer* entry = (Scaleform::Render::TreeContainer*)FUN_142141270(renderContext, nodeData);

    Scaleform::Render::TreeContainer* pOld = this->States[buttonState].pRenNode.pObject;
    if (pOld) {
        if (--pOld->RefCount == 0) {
            FUN_142141350(pOld);
        }
    }

    this->States[buttonState].pRenNode.pObject = entry;
    if (entry) {
        ++entry->RefCount;
    }

    return this->States[buttonState].pRenNode;
}
}   // namespace f4m_1422739b0

// @f4 0x142273a90
namespace f4m_142273a90 {
namespace Scaleform {
namespace Render {

// Rectangle corners: (x1, y1) is the upper-left, (x2, y2) the lower-right one.
template <class T>
class RectData
{
public:
    T   x1;
    T   y1;
    T   x2;
    T   y2;

    RectData() : x1(0), y1(0), x2(0), y2(0) {}
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}

    Rect(const RectData<T>& r)
    {
        x1 = r.x1;
        x2 = r.x2;
        y1 = r.y1;
        y2 = r.y2;
    }

    Rect<T>& operator=(const Rect<T>& r)
    {
        x1 = r.x1;
        y1 = r.y1;
        x2 = r.x2;
        y2 = r.y2;
        return *this;
    }

    // True when both corners are the same point, so the rectangle covers nothing.
    bool IsDegenerate() const
    {
        return x2 == x1 && y2 == y1;
    }

    // Smallest rectangle holding both this one and r.
    Rect<T> Union(const Rect<T>& r) const
    {
        Rect<T> u;
        u.x1 = x1 > r.x1 ? r.x1 : x1;
        u.x2 = x2 > r.x2 ? x2 : r.x2;
        u.y1 = y1 > r.y1 ? r.y1 : y1;
        u.y2 = y2 > r.y2 ? y2 : r.y2;
        return u;
    }
};

// Affine 2x4 matrix, two rows of four.
template <class T>
class Matrix2x4Data
{
public:
    T   M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

} // namespace Render
} // namespace Scaleform

namespace Scaleform {
namespace GFx {

class ButtonRecord
{
public:
    enum MouseStateType
    {
        MouseState_Up = 0,
        MouseState_Down = 1,
        MouseState_Over = 2
    };
};

// The interactive object a button derives from; its own members are not needed here.
class InteractiveObject
{
public:
    virtual ~InteractiveObject();

private:
    char    Reserved[0xD8];
};

// One entry of a state's record list: the record drawn, in the order the state lists them.
class ButtonStateRecord
{
public:
    ButtonRecord*   pRecord;
    ButtonRecord*   pReserved;
};

class Button : public InteractiveObject
{
public:
    // The records drawn for one mouse state.
    class StateCharacters
    {
    public:
        void*               pUnused;
        ButtonStateRecord*  pRecords;
        uintptr_t           NumRecords;
        uintptr_t           Reserved;
    };

    virtual Scaleform::Render::Rect<float> GetBounds(
        const Scaleform::Render::Matrix2x4<float>& transform) const;

    // Bounds of one record, in the coordinate space the transform maps into.
    Scaleform::Render::RectData<float> FUN_142273bd0(
        const Scaleform::Render::Matrix2x4<float>& transform, ButtonRecord* precord) const;

private:
    StateCharacters             States[4];      // Up, Over, Down and the last state
    int                         LastMouseFlags;
    int                         mMouseFlags;
    ButtonRecord::MouseStateType MouseState;
};

// src: PC_PDB_2019 0x142273a90
Scaleform::Render::Rect<float> Button::GetBounds(
    const Scaleform::Render::Matrix2x4<float>& transform) const
{
    bool                            haveBounds = false;
    Scaleform::Render::Rect<float>  bounds;

    // The state characters are kept in the order Up, Over, Down.
    int state = 0;
    switch (MouseState)
    {
    case ButtonRecord::MouseState_Up:
        state = 0;
        break;
    case ButtonRecord::MouseState_Down:
        state = 2;
        break;
    case ButtonRecord::MouseState_Over:
        state = 1;
        break;
    }

    for (uintptr_t i = 0; i < States[state].NumRecords; i++)
    {
        ButtonRecord* const precord = States[state].pRecords[i].pRecord;

        Scaleform::Render::Rect<float> r = FUN_142273bd0(transform, precord);
        if (r.IsDegenerate())
            continue;

        if (!haveBounds)
        {
            bounds = r;
            haveBounds = true;
        }
        else
            bounds = bounds.Union(r);
    }

    return bounds;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142273a90

// @f4 0x142273da0
namespace f4m_142273da0 {
// src: PC_PDB_2019 0x142273da0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, enum type)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, conversion to a plain pointer)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    namespace Render
    {
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members, constructors, IsNull, Union, UnionRect, SetRect)
        template <class T>
        class Rect
        {
        public:
            Rect() {}
            explicit Rect(T value) { SetRect(0, 0, value, value); }
            Rect(T minX, T minY, T maxX, T maxY) { SetRect(minX, minY, maxX, maxY); }

            Rect(const Rect<T>& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            Rect<T>& operator=(const Rect<T>& other)
            {
                SetRect(other.x1, other.y1, other.x2, other.y2);
                return *this;
            }

            void SetRect(T minX, T minY, T maxX, T maxY)
            {
                x1 = minX;
                y1 = minY;
                x2 = maxX;
                y2 = maxY;
            }

            bool IsNull() const { return x2 == x1 && y2 == y1; }

            // the smallest rectangle around both
            void UnionRect(Rect<T>* dest, const Rect<T>& other) const
            {
                dest->x1 = (x1 > other.x1) ? other.x1 : x1;
                dest->x2 = (x2 > other.x2) ? x2 : other.x2;
                dest->y1 = (y1 > other.y1) ? other.y1 : y1;
                dest->y2 = (y2 > other.y2) ? y2 : other.y2;
            }

            Rect<T>& Union(const Rect<T>& other)
            {
                Rect<T> both;
                UnionRect(&both, other);
                SetRect(both.x1, both.y1, both.x2, both.y2);
                return *this;
            }

            T x1;
            T y1;
            T x2;
            T y2;
        };
    }

    namespace GFx
    {
        class DisplayObjectBase;
        class ButtonRecord;
        class ButtonDef;

        // src: PDB 1.10.155 (size)
        class InteractiveObject
        {
        public:
            uint8_t unknown000[0xd8];
        };

        // src: PDB 1.10.155 (base, members, nested types, ButtonState, GetBoundsOfRecord, GetBoundsOfState)
        class Button : public InteractiveObject
        {
        public:
            enum ButtonState
            {
            };

            // src: PDB 1.10.155 (members)
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord* Record;
            };

            // src: PDB 1.10.155 (members)
            struct StateCharacters
            {
                uint8_t unknown000[0x8];
                ArrayLH<CharToRec> Characters;
            };

            Render::Rect<float> GetBoundsOfRecord(const Render::Matrix2x4<float>& transform, DisplayObjectBase* child) const;
            Render::Rect<float> GetBoundsOfState(const Render::Matrix2x4<float>& transform, ButtonState state) const;

            ButtonDef* pDef;
            StateCharacters States[4];
            uint8_t unknown160[0x10];
        };

        // the union of the non-empty bounds of the state's characters
        Render::Rect<float> Button::GetBoundsOfState(const Render::Matrix2x4<float>& transform, ButtonState state) const
        {
            Render::Rect<float> total(0.0f);
            Render::Rect<float> part;
            const ArrayLH<CharToRec>& list = States[state].Characters;
            for (unsigned __int64 index = 0; index < list.GetSize(); ++index)
            {
                DisplayObjectBase* child = list[index].Char;
                part = GetBoundsOfRecord(transform, child);
                if (!part.IsNull())
                {
                    if (total.IsNull())
                    {
                        total = part;
                    }
                    else
                    {
                        total.Union(part);
                    }
                }
            }
            return total;
        }
    }
}
}   // namespace f4m_142273da0

// @f4 0x142273f00
namespace f4m_142273f00 {
// src: PC_PDB_2019 0x142273f00

namespace Scaleform
{
namespace GFx
{
class ButtonRecord
{
public:
    enum MouseState
    {
        Mouse_Up = 0,
        Mouse_Down = 1,
        Mouse_Over = 2
    };
};

class Button
{
public:
    enum ButtonState
    {
        State_Up = 0,
        State_Over = 1,
        State_Down = 2
    };

    static ButtonState GetButtonState(ButtonRecord::MouseState mouseState);
};

Button::ButtonState Button::GetButtonState(ButtonRecord::MouseState mouseState)
{
    switch (mouseState)
    {
    case ButtonRecord::Mouse_Up:
        return State_Up;
    case ButtonRecord::Mouse_Down:
        return State_Down;
    case ButtonRecord::Mouse_Over:
        return State_Over;
    default:
        return State_Up;
    }
}
}
}
}   // namespace f4m_142273f00

// @f4 0x142273f20
namespace f4m_142273f20 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void* FUN_142273f20(Object* apArg1)
{
    return apArg1->md8;
}
}   // namespace f4m_142273f20

// @f4 0x142273f30
namespace f4m_142273f30 {
struct Element_142273f30
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
};

struct Container_142273f30
{
    uint64_t unk00;                  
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
    Element_142273f30 elements[3];   
};

Element_142273f30* FUN_142273f30(Container_142273f30* container, int index)
{
    int slot = 0;
    if (index != 0)
    {
        switch (index)
        {
        case 1:
            slot = 2;
            break;
        case 2:
            slot = 1;
            break;
        }
    }
    return &container->elements[slot];
}
}   // namespace f4m_142273f30
