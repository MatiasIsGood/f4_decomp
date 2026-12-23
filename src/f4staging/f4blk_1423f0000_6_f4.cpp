// src/f4staging/f4blk_1423f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <Windows.h>

// @f4 0x1423f60e0
namespace f4m_1423f60e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423f60e0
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
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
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
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
    mutable AtomicInt<int> RefCount;
public:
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
private:
    ImagePlane  Plane0;
    void    freePlanes();
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
    ~ImageData()
    {
        freePlanes();
    }
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
    friend struct DICommand;
public:
    static bool             MapImageSource(ImageData* data, ImageBase* i);
protected:
    ImageData& getMappedData();
    void addToCPUModifiedList();
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count
};
struct DICommandContext
{
};
struct DISourceImages
{
    static const unsigned MaximumSources = 2;
    Image* pImages[MaximumSources];
    Image* operator [] (unsigned i) const
    {
        return pImages[i];
    }
};
struct DICommand
{
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    virtual ~DICommand() ;
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(DISourceImages*) const ;
    virtual void     ExecuteHW(DICommandContext&) const ;
    virtual void     ExecuteSW(DICommandContext& context,
                               ImageData& dest, ImageData** psrc = 0) const;
protected:
    bool     executeSWHelper(DICommandContext& context,
                             DrawableImage* i,
                             DISourceImages& images,
                             unsigned imageCount) const;
};
}}
namespace Scaleform { namespace Render {
bool DICommand::executeSWHelper(DICommandContext& context,
                                DrawableImage* di,
                                DISourceImages& images,
                                unsigned imageCount) const
{
    ImageData& destData = di->getMappedData();
    if (imageCount)
    {
        ImageData idata[2];
        ImageData* ipdata[2] = { 0, 0 };
        if (images[0] && !DrawableImage::MapImageSource(&idata[0], images[0]))
            return false;
        else
            ipdata[0] = &idata[0];
        if (images[1] && !DrawableImage::MapImageSource(&idata[1], images[1]))
            return false;
        else
            ipdata[1] = &idata[1];
        ExecuteSW(context, destData, &ipdata[0]);
    }
    else
    {
        ExecuteSW(context, destData, 0);
    }
    if ((GetRenderCaps() & RC_CPU_NoModify) == 0)
        di->addToCPUModifiedList();
    return true;
}
}}
}   // namespace f4m_1423f60e0

// @f4 0x1423f63e0
namespace f4m_1423f63e0 {
class Mutex {
public:
    struct Locker {
        Mutex* mutex;
        Locker(Mutex* m) : mutex(m) { mutex->FUN_14203f5b0(); }
        ~Locker() { mutex->FUN_142040300(); }
    };

public:
    void FUN_14203f5b0();
    void FUN_142040300();
};

struct ResourceHandle {
    void* object;

    void FUN_14203fc30();
};

struct ResourceSlot {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Mutex lock;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    ResourceHandle handle;

    void FUN_1423f63e0(void** result);
};

// Clears the result and releases the held resource under the slot lock.
void ResourceSlot::FUN_1423f63e0(void** result)
{
    Mutex::Locker locker(&lock);
    *result = 0;
    handle.FUN_14203fc30();
}
}   // namespace f4m_1423f63e0

// @f4 0x1423f6520
namespace f4m_1423f6520 {
namespace Scaleform {

class Lock {
    CRITICAL_SECTION Section;

public:
    class Locker {
        Lock* pLock;

    public:
        explicit Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&lock->Section); }
        ~Locker() { LeaveCriticalSection(&pLock->Section); }
    };
};

template <class T> class Ptr {
    T* pObject;

public:
    Ptr() : pObject(nullptr) {}
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = nullptr;
    }
};

namespace Render {
class DICommandQueue;

class DrawableImage {
    friend class DICommandQueue;
    unsigned char imageState[0x3c];
    unsigned State;
    unsigned char renderTargets[0x50];
    Ptr<DrawableImage> pNextCPUModified;
    enum StateFlags { CpuModified = 8 };

public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();

protected:
    void updateRenderTargetRT();
};

class DICommandQueue {
    unsigned char queueState[0x58];
    Ptr<DrawableImage> pCPUModifiedImageList;
    Ptr<DrawableImage> pGPUModifiedImageList;
    void* pRenderThreadQueue;
    Lock QueueLock;

protected:
    void updateCPUModifiedImagesRT();
};

// src: PC_PDB_2019 0x1423f6520
void DICommandQueue::updateCPUModifiedImagesRT()
{
    Lock::Locker lock(&QueueLock);
    Ptr<DrawableImage> current;
    Ptr<DrawableImage> image(pCPUModifiedImageList);
    pCPUModifiedImageList.Clear();
    while (image) {
        current = image;
        image->updateRenderTargetRT();
        image = image->pNextCPUModified;
        current->pNextCPUModified.Clear();
        current->State &= ~DrawableImage::CpuModified;
    }
}

}
}
}   // namespace f4m_1423f6520

// @f4 0x1423f6610
namespace f4m_1423f6610 {
namespace Scaleform
{
	class Lock
	{
	public:
		CRITICAL_SECTION cs;

		void DoLock() { EnterCriticalSection(&cs); }
		void Unlock() { LeaveCriticalSection(&cs); }

		class Locker
		{
		public:
			Lock* pLock;

			Locker(Lock* lock)
			{
				pLock = lock;
				pLock->DoLock();
			}
			~Locker() { pLock->Unlock(); }
		};
	};

	class Mutex
	{
	public:
		CRITICAL_SECTION cs;
	};

	class WaitCondition
	{
	public:
		void* pImpl;
	};

	template <class C> class Ptr
	{
	public:
		C* pObject;

		Ptr() : pObject(0) {}
		Ptr(C* object)
		{
			if (object)
				object->AddRef();
			pObject = object;
		}
		Ptr(const Ptr& other)
		{
			if (other.pObject)
				other.pObject->AddRef();
			pObject = other.pObject;
		}
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		Ptr& operator=(const Ptr& other)
		{
			if (other.pObject)
				other.pObject->AddRef();
			if (pObject)
				pObject->Release();
			pObject = other.pObject;
			return *this;
		}
		Ptr& operator=(C* object)
		{
			if (object)
				object->AddRef();
			if (pObject)
				pObject->Release();
			pObject = object;
			return *this;
		}
		C* operator->() const { return pObject; }
		operator C*() const { return pObject; }
	};

	template <class C, int Stat> class RefCountBase
	{
	public:
		int RefCount;

		virtual ~RefCountBase() {}
		virtual void AddRef();
		virtual void Release();
	};

	template <class T> struct ListNode
	{
		T* pPrev;
		T* pNext;
	};

	namespace Render
	{
		class DICommandSet;
		class ThreadCommandQueue;

		class DrawableImage : public RefCountBase<DrawableImage, 2>
		{
		public:
			unsigned& ImageFlags() { return *(unsigned*)((char*)this + 0x44); }
			Ptr<DrawableImage>& GPUModifiedNext() { return *(Ptr<DrawableImage>*)((char*)this + 0xa0); }

			enum
			{
				Flag_GPUModified = 0x10
			};

		protected:
			friend class DICommandQueue;
			void updateStagingTargetRT();
		};

		class DICommandQueue : public RefCountBase<DICommandQueue, 2>, public ListNode<DICommandQueue>
		{
		public:
			Mutex CommandSetMutex;
			WaitCondition CommandSetWC;
			DICommandSet* pRTCommands;
			Ptr<DrawableImage> pCPUModifiedImageList;
			Ptr<DrawableImage> pGPUModifiedImageList;
			ThreadCommandQueue* pRTCommandQueue;
			Lock QueueLock;

		protected:
			void updateGPUModifiedImagesRT();
		};

		// src: PC_PDB_2019 0x1423f6610
		void DICommandQueue::updateGPUModifiedImagesRT()
		{
			Lock::Locker scopeLock(&QueueLock);
			Ptr<DrawableImage> image;
			Ptr<DrawableImage> next = pGPUModifiedImageList;
			pGPUModifiedImageList = 0;
			while (next)
			{
				image = next;
				image->updateStagingTargetRT();
				next = image->GPUModifiedNext();
				image->GPUModifiedNext() = 0;
				image->ImageFlags() &= ~DrawableImage::Flag_GPUModified;
			}
		}
	}
}
}   // namespace f4m_1423f6610
