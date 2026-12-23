// src/f4staging/f4blk_142130000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include <string.h>

// @f4 0x142138050
namespace f4m_142138050 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};
typedef void (*Callback)(__int64);

extern unsigned char DAT_142ee8268[];
extern __int64 DAT_146577eb0;
void FUN_14210ead0(__int64);
void FUN_14210ec90(__int64);

void FUN_142138050(__int64 obj)
{
    *(__int64*)obj = (__int64)DAT_142ee8268;
    __int64 ptr = _InterlockedExchange64((__int64*)((char*)obj + 0x10), (__int64)(unsigned int)0);
    if (ptr != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x40))(ptr);
        FUN_14210ec90(ptr);
    }
    __int64 value = *(__int64*)((char*)obj + 0x20);
    if (value != 0) {
        ((VObject*)DAT_146577eb0)->Unk_0C(value);
    }
    FUN_14210ead0(obj);
}
}   // namespace f4m_142138050

// @f4 0x1421381e0
namespace f4m_1421381e0 {
extern void* DAT_142ebb300;

void FUN_14203f030(void* obj);
void FUN_14203ee80(void* obj);
void FUN_14211e360(void* obj);
void FUN_14210ead0(void* obj);

struct Object_1421381e0 {
    void* vtable;         
    uint8_t unk08[0x60];  
    void* unk68;          
};

void FUN_1421381e0(Object_1421381e0* object)
{
    void* vtable = &DAT_142ebb300;
    object->vtable = vtable;
    FUN_14203f030((uint8_t*)object + 0x68);
    FUN_14203ee80((uint8_t*)object + 0x40);
    FUN_14211e360((uint8_t*)object + 0x18);
    FUN_14210ead0(object);
}
}   // namespace f4m_1421381e0

// @f4 0x142138230
namespace f4m_142138230 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* DAT_146577eb0;

void FUN_142138230(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x48;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142138230

// @f4 0x1421382a0
namespace f4m_1421382a0 {
class MemoryHeap
{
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
	virtual void Free(void* p);  // 60
};

extern MemoryHeap* DAT_146577eb0;  // Memory::pGlobalHeap


namespace Scaleform
{
	namespace Render
	{
		class Palette
		{
		public:
			void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
			void Release()
			{
				if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
					DAT_146577eb0->Free(this);
			}
			long RefCount;  // 00
		};
	}

	template <class C> class Ptr
	{
	public:
		const Ptr& operator=(const Ptr& src);
		C* pObject;
	};

	// src: PC_PDB_2019 0x1421382a0
	template <>
	const Ptr<Render::Palette>& Ptr<Render::Palette>::operator=(const Ptr<Render::Palette>& src)
	{
		if (src.pObject)
			src.pObject->AddRef();
		if (pObject)
			pObject->Release();
		pObject = src.pObject;
		return *this;
	}
}
}   // namespace f4m_1421382a0

// @f4 0x1421382f0
namespace f4m_1421382f0 {
struct Object_142138f80;

struct RefObject_1421382f0 {
    long refCount;  
};

struct Dispatcher_1421382f0 {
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
    virtual void unk60(RefObject_1421382f0* obj);
};

extern Object_142138f80* DAT_146577eb0;

RefObject_1421382f0** FUN_1421382f0(RefObject_1421382f0** slot, RefObject_1421382f0* incoming)
{
    if (incoming != 0)
        _InterlockedExchangeAdd(&incoming->refCount, 1);

    RefObject_1421382f0* old = *slot;
    if (old != 0 && _InterlockedDecrement(&old->refCount) == 0)
        (*reinterpret_cast<Dispatcher_1421382f0**>(&DAT_146577eb0))->unk60(old);

    *slot = incoming;
    return slot;
}
}   // namespace f4m_1421382f0

// @f4 0x142138350
namespace f4m_142138350 {
struct RefTarget_142138350 {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder_142138350 {
    RefTarget_142138350* target;
};

RefHolder_142138350* FUN_142138350(RefHolder_142138350* holder, RefTarget_142138350* value)
{
    RefTarget_142138350* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}
}   // namespace f4m_142138350

// @f4 0x142138390
namespace f4m_142138390 {
// src: PC_PDB_2019 0x142138390
namespace Scaleform
{
	namespace Render
	{
		class TextureManagerLocks;
	}
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::TextureManagerLocks>;
}
}   // namespace f4m_142138390

// @f4 0x1421383e0
namespace f4m_1421383e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421383e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct FullSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync    O_FullSync;
    inline static O_T   ExchangeAdd_Sync(O_T* p, O_T val)             { O_FullSync    sync; (sync); return AtomicOpsRaw_DefImpl<O>::ExchangeAdd_NoSync(p, val); }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_Sync(C* p, C val)          { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Sync((PT)p, u.t); return u.c; }
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_Sync(T val)            { return Ops::ExchangeAdd_Sync(&this->Value, val); }
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
    inline T operator ++ (int)   { return ExchangeAdd_Sync((T)1); }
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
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
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    void        SetData(const ImageSize &sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
    {
        Width   = sz.Width;
        Height  = sz.Height;
        Pitch   = pitch;
        DataSize= dataSize;
        pData   = pdata;
    }
    void        operator = (const ImagePlane& src)
    {
        Width  = src.Width;
        Height = src.Height;
        Pitch  = src.Pitch;
        DataSize=src.DataSize;
        pData  = src.pData;
    }
};
class Palette
{
    mutable AtomicInt<int> RefCount;
public:
    void AddRef()   { RefCount ++; }
    void Release()  { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) Scaleform::Memory::Free((this)); }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    enum {
        Flag_SeparateMipmaps  = 0x01,
        Flag_AllocPlanes      = 0x02,
        Flag_LocalHeap        = 0x04,
        Flag_ImageMapped      = 0x10
    };
private:
    ImagePlane  Plane0;
    bool    allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps = false);
    void    freePlanes();
public:
    ImageData& operator=(const ImageData& rhs);
    void            SetPlane(unsigned plane, const ImageSize &sz, UPInt pitch,
                             UPInt dataSize = 0, UByte* pdata = 0)
    {
        pPlanes[plane].SetData(sz, pitch, dataSize, pdata);
    }
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14213d880
void    ImageData::freePlanes()
{
    if (Flags & Flag_AllocPlanes)
    {
        Flags &= ~Flag_AllocPlanes;
        Scaleform::Memory::Free((pPlanes));
    }
    pPlanes = &Plane0;
}
ImageData& ImageData::operator=(const ImageData& rhs)
{
    freePlanes();
    Format = rhs.Format;
    Use = rhs.Use;
    Flags = rhs.Flags;
    LevelCount = rhs.LevelCount;
    RawPlaneCount = rhs.RawPlaneCount;
    pPalette = rhs.pPalette;
    Plane0 = rhs.Plane0;
    if (rhs.Flags & Flag_AllocPlanes)
    {
        Flags &= ~Flag_AllocPlanes;
        allocPlanes(Format, LevelCount, (Flags & Flag_SeparateMipmaps) != 0);
        for (UInt16 p = 0; p < rhs.RawPlaneCount; p++)
        {
            SetPlane(p, ImageSize(rhs.pPlanes[p].Width, rhs.pPlanes[p].Height),
                rhs.pPlanes[p].Pitch, rhs.pPlanes[p].DataSize, rhs.pPlanes[p].pData);
        }
    }
    else
    {
        pPlanes = &Plane0;
    }
    return *this;
}
}}
}   // namespace f4m_1421383e0

// @f4 0x142138570
namespace f4m_142138570 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned short UInt16;
    typedef size_t UPInt;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        C& operator*() const { return *pObject; }

        C* pObject;
    };

    namespace Render
    {
        enum ImageFormat
        {
            Image_None = 0,
            Image_Y8_U2_V2 = 200,
            Image_Y8_U2_V2_A8 = 201,
            ImageFormat_Mask = 0xfff
        };

        class Palette
        {
        public:
            bool operator!=(const Palette& other) const;
        };

        struct ImagePlane
        {
            void GetMipLevel(ImageFormat format, unsigned level, ImagePlane* p, unsigned plane = 0) const;

            bool MatchSizes(const ImagePlane& other) const
            {
                return Width == other.Width && Height == other.Height && Pitch == other.Pitch && DataSize == other.DataSize;
            }

            ImagePlane& operator=(const ImagePlane& src)
            {
                Width = src.Width;
                Height = src.Height;
                Pitch = src.Pitch;
                DataSize = src.DataSize;
                pData = src.pData;
                return *this;
            }

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;
        };

        class ImageData
        {
        public:
            static unsigned GetFormatPlaneCount(ImageFormat fmt)
            {
                switch (fmt & ImageFormat_Mask)
                {
                case Image_None:
                    return 0;
                case Image_Y8_U2_V2:
                    return 3;
                case Image_Y8_U2_V2_A8:
                    return 4;
                default:
                    return 1;
                }
            }

            ImageFormat GetFormat() const { return Format; }

            bool operator==(const ImageData& other) const;

            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            UInt16 RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };
    }
}

// Same format, use, level and plane counts, palette, plane sizes and pixel data.
// src: PC_PDB_2019 0x142138570
bool Scaleform::Render::ImageData::operator==(const ImageData& other) const
{
    UInt16 planeCount;
    if (Format != other.Format || Use != other.Use || LevelCount != other.LevelCount || (planeCount = RawPlaneCount) != other.RawPlaneCount)
        return false;

    if (pPalette.GetPtr())
    {
        if (!other.pPalette.GetPtr() || *pPalette != *other.pPalette)
            return false;
    }
    else if (other.pPalette.GetPtr())
    {
        return false;
    }

    unsigned i;
    for (i = 0; i < planeCount; i++)
    {
        if (!pPlanes[i].MatchSizes(other.pPlanes[i]))
            return false;
    }
    for (i = 0; i < planeCount; i++)
    {
        if (memcmp(pPlanes[i].pData, other.pPlanes[i].pData, pPlanes[i].DataSize) != 0)
            return false;
    }
    return true;
}
}   // namespace f4m_142138570

// @f4 0x1421386a0
namespace f4m_1421386a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" int FUN_142936d3e(const void* first, const void* second, uint64_t length);

namespace Scaleform {
namespace Render {

class Palette
{
public:
    uint8_t unknown000[4];
    uint16_t unknown004;
    uint8_t unknown006;
    uint8_t unknown007;
    uint32_t unknown008[1];

    bool FUN_1421386a0(const Palette& other) const;
};

}

}

bool Scaleform::Render::Palette::FUN_1421386a0(const Palette& other) const
{
    if (unknown004 == other.unknown004 &&
        unknown006 == other.unknown006 &&
        FUN_142936d3e(unknown008, other.unknown008, unknown004 * sizeof(uint32_t)) == 0)
        return true;
    return false;
}
}   // namespace f4m_1421386a0

// @f4 0x142138700
namespace f4m_142138700 {
// bool Scaleform::Render::Palette::operator!=(Scaleform::Render::Palette const& other) const
// src: PC_PDB_2019 0x142138700
namespace Scaleform { namespace Render {

class Palette
{
public:
    int RefCount;
    unsigned short NumColors;
    bool HasAlpha;
    unsigned int Colors[1];

    bool operator==(const Palette& other) const
    {
        return NumColors == other.NumColors && HasAlpha == other.HasAlpha &&
               memcmp(Colors, other.Colors, NumColors * sizeof(unsigned int)) == 0;
    }
    bool operator!=(const Palette& other) const;
};

// src: PC_PDB_2019 0x142138700
bool Palette::operator!=(const Palette& other) const
{
    return !(*this == other);
}

}}
}   // namespace f4m_142138700

// @f4 0x142138860
namespace f4m_142138860 {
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
void FUN_14210ead0(void*, int);

void* FUN_142138860(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142138860

// @f4 0x1421388a0
namespace f4m_1421388a0 {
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
void FUN_14210ead0(void*, int);

void* FUN_1421388a0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421388a0

// @f4 0x1421388e0
namespace f4m_1421388e0 {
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
void FUN_14210ead0(void*, int);

void* FUN_1421388e0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421388e0

// @f4 0x142138920
namespace f4m_142138920 {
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
void FUN_14210ead0(void*, int);

void* FUN_142138920(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142138920

// @f4 0x142138960
namespace f4m_142138960 {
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
void FUN_14210ead0(void*, int);

void* FUN_142138960(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142138960

// @f4 0x1421389a0
namespace f4m_1421389a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebb2c8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421389a0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebb2c8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421389a0

// @f4 0x1421389d0
namespace f4m_1421389d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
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

extern Object3* DAT_146577eb0;
void FUN_14210ead0(void*);

void* FUN_1421389d0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2(apArg2);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421389d0

// @f4 0x142138a20
namespace f4m_142138a20 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebb308[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142138a20(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebb308;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142138a20

// @f4 0x142138a50
namespace f4m_142138a50 {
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
void FUN_142137f20(void*, int);

void* FUN_142138a50(void* apArg1, int apArg2)
{
    FUN_142137f20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142138a50

// @f4 0x142138a90
namespace f4m_142138a90 {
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
void FUN_14210ead0(void*, int);

void* FUN_142138a90(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142138a90

// @f4 0x142138ad0
namespace f4m_142138ad0 {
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
void FUN_142137fe0(void*, int);

void* FUN_142138ad0(void* apArg1, int apArg2)
{
    FUN_142137fe0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142138ad0

// @f4 0x142138ba0
namespace f4m_142138ba0 {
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
void FUN_1421380b0(void*, int);

void* FUN_142138ba0(void* apArg1, int apArg2)
{
    FUN_1421380b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142138ba0

// @f4 0x142138be0
namespace f4m_142138be0 {
struct Object_142138f80;

extern void* DAT_142ebb300;
extern Object_142138f80* DAT_146577eb0;

void FUN_14203f030(void* object);
void FUN_14203ee80(void* object);
void FUN_14211e360(void* object);
void FUN_14210ead0(void* object);

struct Object_142138be0
{
    void* vtable;              
    char unk08[0x10];
    char unk18[0x28];
    char unk40[0x28];
    char unk68[0x08];
};

Object_142138be0* FUN_142138be0(Object_142138be0* self, int flags)
{
    self->vtable = &DAT_142ebb300;
    FUN_14203f030(&self->unk68);
    FUN_14203ee80(&self->unk40);
    FUN_14211e360(&self->unk18);
    FUN_14210ead0(self);

    if (flags & 1)
    {
        void** manager = (void**)DAT_146577eb0;
        void* vtable = *manager;
        ((void (__fastcall*)(void*, Object_142138be0*))*(void**)((char*)vtable + 0x60))(DAT_146577eb0, self);
    }

    return self;
}
}   // namespace f4m_142138be0

// @f4 0x142138c40
namespace f4m_142138c40 {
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
void FUN_14210ead0(void*, int);

void* FUN_142138c40(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142138c40

// @f4 0x142138c80
namespace f4m_142138c80 {
namespace Scaleform {
namespace Render {

struct ImageUpdateSync;

struct Image_138c80
{
    void* base[2];
    void* pTexture;
    ImageUpdateSync* pUpdateSync;
    void* pInverseMatrix;
};

struct ImageUpdateQueueData
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

struct ImageUpdateQueue
{
    ImageUpdateQueueData Queue;

    // src: PC_PDB_2019 0x142138c80
    void Add(Image_138c80* pimage);
};

}

void FUN_14213c250(Scaleform::Render::ImageUpdateQueueData* data, const void* oldData, uint64_t newCapacity);

namespace Render {

void ImageUpdateQueue::Add(Image_138c80* pimage)
{
    uint64_t oldSize = Queue.size;
    uint64_t newSize = oldSize + 1;
    uint64_t value = reinterpret_cast<uint64_t>(pimage) | 1;

    if (newSize < oldSize) {
        uint64_t halfCapacity = Queue.capacity >> 1;
        if (newSize < halfCapacity) {
            FUN_14213c250(&Queue, this, newSize);
        }
    }
    else {
        if (newSize > Queue.capacity) {
            FUN_14213c250(&Queue, this, newSize + (newSize >> 2));
        }
    }

    uint64_t* entry = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(Queue.data) + newSize * 8 - 8);
    Queue.size = newSize;
    if (entry)
        *entry = value;

    void** vtable = *reinterpret_cast<void***>(pimage);
    reinterpret_cast<void (__fastcall*)(Image_138c80*)>(vtable[1])(pimage);
}

}
}
}   // namespace f4m_142138c80

// @f4 0x142138d10
namespace f4m_142138d10 {
struct Object_142138d10 {
    void** data;         
    uint64_t size;       
    uint64_t capacity;   
};

void FUN_14213c250(Object_142138d10* array, Object_142138d10* context, uint64_t newCapacity);
void* FUN_14210ebf0(void* item);

void* FUN_142138d10(Object_142138d10* array, void* item)
{
    uint64_t size = array->size;
    uint64_t newSize = size + 1;

    if (newSize < size) {
        if (newSize < array->capacity / 2)
            FUN_14213c250(array, array, newSize);
    } else if (newSize > array->capacity) {
        FUN_14213c250(array, array, newSize + newSize / 4);
    }

    void** data = array->data;
    array->size = newSize;
    void** slot = data + newSize - 1;
    if (slot)
        *slot = item;

    return FUN_14210ebf0(item);
}
}   // namespace f4m_142138d10

// @f4 0x142138dd0
namespace f4m_142138dd0 {
// virtual void Scaleform::Render::Texture::ApplyTexture(unsigned int stage, Scaleform::Render::ImageFillMode const& fillMode)
// src: PC_PDB_2019 0x142138dd0
namespace Scaleform { namespace Render {

class Texture;
class ImageFillMode;

class TextureManagerPart_142138dd0
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(Texture* texture);
};

class TextureManager
{
public:
    char pad[0x40];
    TextureManagerPart_142138dd0* pPart40;
};

class TextureManagerLocks
{
public:
    char pad[0x10];
    TextureManager* pManager;
};

class Texture
{
public:
    enum CreateState { State_Lost = 3 };
    virtual void V0();
    virtual void V1();
    virtual void ApplyTexture(unsigned int stage, const ImageFillMode& fillMode);
    char pad[0x18];
    TextureManagerLocks* pManagerLocks;
    char pad2[0x38 - 0x28];
    int State;

    TextureManager* GetManager() const { return pManagerLocks ? pManagerLocks->pManager : 0; }
};

// src: PC_PDB_2019 0x142138dd0
void Texture::ApplyTexture(unsigned int stage, const ImageFillMode& fillMode)
{
    if (State == State_Lost)
        V1();
    TextureManagerPart_142138dd0* part = GetManager()->pPart40;
    if (part)
        part->V5(this);
}

}}
}   // namespace f4m_142138dd0

// @f4 0x142138e20
namespace f4m_142138e20 {
// Empty stub: returns immediately without touching any state.
void FUN_142138e20() {
}
}   // namespace f4m_142138e20

// @f4 0x142138e30
namespace f4m_142138e30 {
// Empty stub: returns immediately without touching any state.
void FUN_142138e30() {
}
}   // namespace f4m_142138e30

// @f4 0x142138e40
namespace f4m_142138e40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
};

struct FieldBase
{
    uint8_t unknown008[0x38];
};

struct TextureManager : FieldBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    Child* child;
};

}
}

void FUN_142138e40(Scaleform::Render::TextureManager* object)
{
    object->unknown040();
    Scaleform::Render::Child* child = object->child;
    if (child != NULL)
        child->unknown008();
}
}   // namespace f4m_142138e40

// @f4 0x142138e70
namespace f4m_142138e70 {
// Empty stub: returns immediately without touching any state.
void FUN_142138e70() {
}
}   // namespace f4m_142138e70

// @f4 0x142138e80
namespace f4m_142138e80 {
// src: PC_PDB_2019 0x142138e80

namespace Scaleform
{
namespace Render
{

class ImageSwizzler;

// One plane of an image. Only the stride (+0x08) and the first pixel pointer
// (+0x18) that this scanline walk reads are modelled.
struct ImagePlane
{
    unsigned char* pReserved00;   // 0x00
    __int64        Stride;        // 0x08
    unsigned char* pReserved10;   // 0x10
    unsigned char* pData;         // 0x18
};

class ImageData
{
public:
    unsigned char m_header[0x10];   // the image header this function does not read
    ImagePlane*   pPlanes;          // 0x10
};

struct ImageSwizzlerContext
{
    ImageSwizzler*  pSwizzler;         // 0x00
    unsigned char*  pCurrentScanline;  // 0x08
    ImageData*      pImage;            // 0x10
    unsigned int    CachedBlockY;      // 0x18
    const int*      CachedBlockLine;   // 0x20
    void*           pPlane;            // 0x28
};

class ImageSwizzler
{
public:
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned int y);
};

void ImageSwizzler::CacheScanline(ImageSwizzlerContext& ctx, unsigned int y)
{
    const ImagePlane* pPlane = ctx.pImage->pPlanes;
    ctx.pCurrentScanline = pPlane->pData + pPlane->Stride * y;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142138e80

// @f4 0x142138ea0
namespace f4m_142138ea0 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_142138ea0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_142138ea0

// @f4 0x142138f00
namespace f4m_142138f00 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void* unknown058(void* pointer, uint32_t size);
    virtual void unknown060();
    virtual void unknown068();
    virtual void* unknown070(void* data, uint32_t size, uint32_t* policy);
};

extern Manager* DAT_146577eb0;

struct Object
{
    void* data;
    uint64_t count;
    uint64_t capacity;
};

void FUN_142138f00(Object* object)
{
    if (object->count <= 0ull || (object->capacity & ~1ull) <= 0ull)
    {
        object->count = 0ull;
        return;
    }
    void* pointer = object->data;
    void* result;
    if (pointer != NULL)
    {
        result = DAT_146577eb0->unknown058(pointer, 0x20u);
    }
    else
    {
        uint32_t policy = 0x48u;
        result = DAT_146577eb0->unknown070(object, 0x20u, &policy);
    }
    object->data = result;
    object->capacity = 4ull;
    object->count = 0ull;
}
}   // namespace f4m_142138f00

// @f4 0x142138f80
namespace f4m_142138f80 {
struct RefCountedBlock_142138f80
{
    long refCount;
};

struct Owner_142138f80
{
    RefCountedBlock_142138f80* block;
};

struct Object_142138f80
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
    virtual void unk60(void* block);
};

extern Object_142138f80* DAT_146577eb0;

void FUN_142138f80(Owner_142138f80* owner)
{
    RefCountedBlock_142138f80* block = owner->block;
    if (block != 0 && _InterlockedDecrement(&block->refCount) == 0)
        DAT_146577eb0->unk60(block);
    owner->block = 0;
}
}   // namespace f4m_142138f80

// @f4 0x142138fc0
namespace f4m_142138fc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    unsigned char m9; // +0x9
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    Object3* m18; // +0x18
    unsigned char m20; // +0x20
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
    virtual void vf12(void*);
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


extern Object2* DAT_146577eb0;

void FUN_142138fc0(Object* apArg1)
{
    if ((apArg1->m8 & 2) != 0)
    {
        void* value = apArg1->m10;
        apArg1->m8 = apArg1->m8 & 0xfd;
        DAT_146577eb0->vf12(value);
    }
    apArg1->m8 &= -5;
    apArg1->m0 = 0;
    apArg1->m9 = 0;
    apArg1->m10 = &apArg1->m20;
    (&apArg1->ma)[0] = 1;
    if (apArg1->m18 != 0)
    {
        void* value3 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m0) == 0)
        {
            DAT_146577eb0->vf12(value3);
        }
    }
    apArg1->m18 = 0;
    Object4* sub = (Object4*)&apArg1->m20;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    sub->m18 = 0;
}
}   // namespace f4m_142138fc0
