// src/f4staging/f4blk_142430000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14243a1f0
namespace f4m_14243a1f0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef uint8_t UByte;
    typedef uint16_t UInt16;
    typedef uint32_t UInt32;
    typedef int32_t SInt32;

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
        virtual void Free(void* mem);  // 60
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;
        typedef volatile T* InterlockTPtr;

        inline static T ExchangeAdd_NoSync(volatile T* p, T val) { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
    };

    template <class O>
    struct AtomicOpsRaw_DefImpl : public O
    {
    };

    template <int size>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(C)> Ops;
        typedef typename Ops::T T;
        typedef volatile typename Ops::T* PT;
        union C2T_union
        {
            C c;
            T t;
        };

    public:
        inline static C ExchangeAdd_NoSync(volatile C* p, C val)
        {
            C2T_union u;
            u.c = val;
            u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
            return u.c;
        }
    };

    template <class T>
    class AtomicValueBase
    {
    protected:
        typedef AtomicOps<T> Ops;

    public:
        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
        typedef typename AtomicValueBase<T>::Ops Ops;

    public:
        inline T ExchangeAdd_NoSync(T val) { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
    };

    template <int SID>
    class AllocatorBaseLH
    {
    };

    template <class T>
    class ConstructorPOD
    {
    public:
        static void ConstructArray(void*, UPInt) {}
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    public:
        static void DestructArrayPaged(T**, UPInt, UPInt, UPInt, UPInt) {}
    };

    template <class T, int SID>
    struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T>
    {
    };

    template <class T, int SID>
    struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T>
    {
    };

    template <class T, class Allocator>
    class ArrayUnsafeBase
    {
    public:
        void Reserve(UPInt cap, UPInt extraTail = 0);

        void Resize(UPInt size, UPInt extraTail = 0)
        {
            Reserve(size, extraTail);
            Size = size;
            Allocator::ConstructArray(Data, size);
        }

        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt i) const { return Data[i]; }
        T& operator[](UPInt i) { return Data[i]; }

    private:
        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <class T, int SID>
    class ArrayUnsafeLH_POD : public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
    {
    };

    template <class T, int PageSh, int PtrPoolInc, class Allocator>
    class ArrayPagedBase : public Allocator
    {
    public:
        enum PageConsts
        {
            PageShift = PageSh,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        void Clear()
        {
            Allocator::DestructArrayPaged(Pages, 0, Size, PageShift, PageMask);
            Size = 0;
        }

        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
        T& operator[](UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    private:
        UPInt Size;
        UPInt NumPages;
        UPInt MaxPages;
        T** Pages;
    };

    template <class T, int PageSh, int PtrPoolInc, int SID>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject) {
                pObject->Release();
            }
        }
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

    protected:
        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;
        };

        typedef Rect<SInt32> ImageRect;

        enum ImageFormat
        {
            Image_None = 0
        };

        class Palette
        {
            mutable AtomicInt<int> RefCount;

        public:
            void Release()
            {
                if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) {
                    Memory::Free(this);
                }
            }
        };

        struct ImagePlane
        {
            UInt32 Width, Height;
            UPInt Pitch;
            UPInt DataSize;
            UByte* pData;

            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            void operator=(const ImagePlane& src)
            {
                Width = src.Width;
                Height = src.Height;
                Pitch = src.Pitch;
                DataSize = src.DataSize;
                pData = src.pData;
            }

            UByte* GetScanline(unsigned y) { return pData + Pitch * y; }
            const UByte* GetScanline(unsigned y) const { return pData + Pitch * y; }
        };

        class ImageData
        {
        public:
            ImageFormat Format;
            unsigned Use;
            UByte Flags;
            UByte LevelCount;
            UInt16 RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;

        private:
            ImagePlane Plane0;

            void freePlanes();

        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0) {}
            ~ImageData() { freePlanes(); }
        };

        class RawImage
        {
        public:
            bool GetImageData(ImageData* pdata);
        };

        class TextureManager;

        class Texture
        {
        public:
            struct UpdateDesc
            {
                ImagePlane SourcePlane;
                ImageRect DestRect;
                unsigned PlaneIndex;
            };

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
            virtual void Unk0C();
            virtual void Unk0D();
            virtual void Unk0E();
            virtual void Unk0F();
            virtual void Unk10();
            virtual void Unk11();
            virtual bool Update(const UpdateDesc* updates, unsigned count = 1, unsigned mipLevel = 0) = 0;  // 90
        };

        class Image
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
            virtual void Unk0C();
            virtual void Unk0D();
            virtual void Unk0E();
            virtual void Unk0F();
            virtual void Unk10();
            virtual void Unk11();
            virtual void Unk12();
            virtual void Unk13();
            virtual void Unk14();
            virtual Texture* GetTexture(TextureManager* pmanager);  // A8

            void Release();
        };

        class GlyphTextureImage : public Image
        {
        };

        class GlyphCache;

        class GlyphTextureMapper
        {
        public:
            bool Update(const Texture::UpdateDesc* updates, unsigned count);

        private:
            bool Valid;
            unsigned Method;
            TextureManager* pTexMan;
            GlyphCache* pCache;
            unsigned TextureId;
            ImageData Data;
            Ptr<RawImage> pRawImg;
            Ptr<GlyphTextureImage> pTexImg;
            void* pFill;
            bool Mapped;

        public:
            unsigned NumGlyphsToUpdate;
        };

        class TextureUpdatePacker
        {
        public:
            void Clear()
            {
                LastX = 0;
                LastY = 0;
                LastMaxHeight = 0;
            }

        private:
            unsigned Width, Height, LastX, LastY, LastMaxHeight;
        };

        class GlyphCache
        {
            enum
            {
                SID = 2
            };

            enum
            {
                TexturePoolSize = 32
            };

        public:
            enum TextureUpdateMethod
            {
                TU_DirectMap,
                TU_MultipleUpdate,
                TU_WholeImage
            };

        private:
            struct UpdateRect
            {
                unsigned SrcX, SrcY;
                unsigned DstX, DstY;
                unsigned w, h;
                unsigned TextureId;
            };

            typedef Texture::UpdateDesc UpdateDesc;

            void partialUpdateTextures();

            char pad0000[0x80];
            unsigned MaxNumTextures;                          // 80
            char pad0084[0x98 - 0x84];
            GlyphTextureMapper Textures[TexturePoolSize];     // 98
            char pad1098[0x11E0 - 0x1098];
            TextureUpdateMethod Method;                       // 11E0
            TextureUpdatePacker UpdatePacker;                 // 11E4
            Ptr<RawImage> UpdateBuffer;                       // 11F8
            ArrayPagedLH_POD<UpdateRect, 6, 16, SID> GlyphsToUpdate;  // 1200
            ArrayUnsafeLH_POD<UpdateDesc, SID> RectsToUpdate;         // 1228
        };

        inline bool GlyphTextureMapper::Update(const Texture::UpdateDesc* updates, unsigned count)
        {
            bool ret = false;
            if (Method == GlyphCache::TU_MultipleUpdate) {
                Texture* tex = pTexImg->GetTexture(pTexMan);
                if (tex) {
                    ret = tex->Update(updates, count);
                }
            }
            return ret;
        }

        // src: PC_PDB_2019 0x14243a1f0
        void GlyphCache::partialUpdateTextures()
        {
            ImageData d;
            UpdateBuffer->GetImageData(&d);

            unsigned i, j;
            for (i = 0; i < MaxNumTextures; ++i) {
                GlyphTextureMapper& tex = Textures[i];
                if (tex.NumGlyphsToUpdate) {
                    RectsToUpdate.Resize(tex.NumGlyphsToUpdate, 32);
                    unsigned numRects = 0;
                    for (j = 0; j < (unsigned)GlyphsToUpdate.GetSize(); j++) {
                        if (GlyphsToUpdate[j].TextureId == i) {
                            const UpdateRect& r = GlyphsToUpdate[j];
                            UpdateDesc& desc = RectsToUpdate[numRects++];
                            ImageData data;
                            UpdateBuffer->GetImageData(&data);
                            desc.DestRect.x1 = r.DstX;
                            desc.DestRect.y1 = r.DstY;
                            desc.DestRect.x2 = r.DstX + r.w;
                            desc.DestRect.y2 = r.DstY + r.h;
                            desc.SourcePlane = d.pPlanes[0];
                            desc.SourcePlane.pData = data.pPlanes[0].GetScanline(r.SrcY) + r.SrcX;
                            desc.PlaneIndex = 0;
                        }
                    }
                    tex.Update(&RectsToUpdate[0], numRects);
                    tex.NumGlyphsToUpdate = 0;
                }
            }
            GlyphsToUpdate.Clear();
            UpdatePacker.Clear();
        }
    }
}
}   // namespace f4m_14243a1f0

// @f4 0x14243a950
namespace f4m_14243a950 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::updateTextureGlyph
// src: PC_PDB_2019 0x14243a950

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* DAT_146577eb0;

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned long UInt32;
typedef size_t UPInt;

class MemoryHeap;

template<class T> class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator -> () const { return pObject; }
    T* pObject;
};

template<class T, int Stat> struct AllocatorPagedLH_POD {};

template<class T, unsigned PageSh, unsigned PtrPoolInc, class Allocator> class ArrayPagedBase
{
public:
public:
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
private:
    void allocatePage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageSh;
        if (nb >= NumPages)
            allocatePage(nb);
        return Pages[nb] + (Size & ((1 << PageSh) - 1));
    }
    void*         pAlloc;
    UPInt         Size;
    UPInt         NumPages;
    UPInt         MaxPages;
    T**           Pages;
};

namespace Render {

typedef int ImageFormat;
template<class T> class Size { public: T Width, Height; };
typedef Size<UInt32> ImageSize;

class Palette
{
public:
    void Release()
    {
        if ((_InterlockedExchangeAdd((long*)&RefCount, -1) - 1) == 0)
            DAT_146577eb0->Free(this);
    }
    int RefCount;
};

struct ImagePlane
{
    UInt32 Width, Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;

    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
};

class ImageData
{
public:
    ImageFormat Format;
    unsigned Use;
    UByte Flags;
    UByte LevelCount;
    UInt16 RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane Plane0;

    ImageData()
        : Format(0), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) {}
    ~ImageData() { freePlanes(); }
private:
    void freePlanes();
};

class RawImage
{
public:
    bool GetImageData(ImageData* pdata);
};

class TextureManager;
class PrimitiveFillManager;
class GlyphCache;
class PrimitiveFill;
class RawImageX;
class GlyphTextureImage;

class GlyphTextureMapper
{
public:
    bool Create(unsigned method, MemoryHeap* heap,
                TextureManager* texMan, PrimitiveFillManager* fillMan, GlyphCache* cache,
                unsigned textureId, const ImageSize& size);
    ImagePlane* Map();
    bool IsValid() const { return Valid; }

    bool                Valid;
    unsigned            Method;
    TextureManager*     pTexMan;
    GlyphCache*         pCache;
    unsigned            TextureId;
    ImageData           Data;
    void*               pRawImg;
    void*               pTexImg;
    void*               pFill;
    bool                Mapped;
    unsigned            NumGlyphsToUpdate;
};

struct GlyphRect { UInt16 x, y, w, h; };
struct GlyphSlot
{
    char pad[0x40];
    unsigned TextureId;
    enum { Mask = 0x8000 };
};
struct GlyphNode
{
    char pad0[24];
    GlyphSlot* pSlot;
    char pad1[16];
    GlyphRect mRect;
};

class TextureUpdatePacker
{
public:
    bool Allocate(unsigned w, unsigned h, unsigned* x, unsigned* y)
    {
        if (LastX + w <= Width && LastY + h <= Height)
        {
            *x = LastX;
            *y = LastY;
            LastX += w;
            if (h > LastMaxHeight)
                LastMaxHeight = h;
            return true;
        }

        LastY += LastMaxHeight;
        if (LastY + h <= Height)
        {
            *x = 0;
            *y = LastY;
            LastX = w;
            LastMaxHeight = h;
            return true;
        }
        return false;
    }

    unsigned Width, Height, LastX, LastY, LastMaxHeight;
};

class RQCacheInterface
{
public:
    void SetCacheLocked(int type) { LockFlags |= (1 << type); }
    void* pCaches[2];
    unsigned LockFlags;
};

class GlyphCache
{
public:
    struct UpdateRect
    {
        unsigned SrcX, SrcY;
        unsigned DstX, DstY;
        unsigned w, h;
        unsigned TextureId;
    };
    bool updateTextureGlyph(const GlyphNode* node);
private:
    void partialUpdateTextures();
    void copyImageData(ImagePlane* pl, const UByte* data, unsigned pitch,
                       unsigned dstX, unsigned dstY, unsigned w, unsigned h);
public:

    unsigned GetTextureId(const GlyphNode* node) const { return UInt16(node->pSlot->TextureId & ~GlyphSlot::Mask); }

    char                pad0[88];
    MemoryHeap*         pHeap;
    void*               pRenderer;
    PrimitiveFillManager* pFillMan;
    TextureManager*     pTexMan;
    unsigned            TextureWidth;
    unsigned            TextureHeight;
    char                pad1[24];
    GlyphTextureMapper  Textures[32];
    char                pad2[4576 - 152 - 128 * 32];
    unsigned            Method;
    TextureUpdatePacker UpdatePacker;
    Ptr<RawImage>       UpdateBuffer;
    ArrayPagedBase<UpdateRect, 6, 16, AllocatorPagedLH_POD<UpdateRect, 2> > GlyphsToUpdate;
    char                pad3[4728 - 4648];
    RQCacheInterface*   pRQCaches;
    char                pad4[6824 - 4736];
    const UByte*        RasterData;
    char                pad5[6896 - 6832];
    unsigned            RasterPitch;
};

bool GlyphCache::updateTextureGlyph(const GlyphNode* node)
{
    unsigned textureId = GetTextureId(node);
    const UByte* data  = RasterData;
    unsigned     pitch = RasterPitch;
    unsigned     dstX  = node->mRect.x;
    unsigned     dstY  = node->mRect.y;
    unsigned     w     = node->mRect.w;
    unsigned     h     = node->mRect.h;

    if (!Textures[textureId].IsValid())
    {
        ImageSize sz;
        sz.Width = TextureWidth;
        sz.Height = TextureHeight;
        Textures[textureId].Create(Method, pHeap, pTexMan, pFillMan, this, textureId, sz);
    }

    pRQCaches->SetCacheLocked(1);
    if (Method == 1)
    {
        unsigned updX, updY;
        if (!UpdatePacker.Allocate(w, h, &updX, &updY))
        {
            partialUpdateTextures();
            if (!UpdatePacker.Allocate(w, h, &updX, &updY))
            {
                return false;
            }
        }
        ImageData d;
        UpdateBuffer->GetImageData(&d);
        copyImageData(d.pPlanes, data, pitch, updX, updY, w, h);
        Textures[textureId].NumGlyphsToUpdate++;
        UpdateRect r;
        r.SrcX = updX;
        r.SrcY = updY;
        r.DstX = dstX;
        r.DstY = dstY;
        r.w = w;
        r.h = h;
        r.TextureId = textureId;
        GlyphsToUpdate.PushBack(r);
        return true;
    }
    else
    {
        ImagePlane* p = Textures[textureId].Map();
        if (p)
        {
            copyImageData(p, data, pitch, dstX, dstY, w, h);
            return true;
        }
    }
    return false;
}

}}
}   // namespace f4m_14243a950
