// src/f4staging/f4blk_142140000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421426f0
namespace f4m_1421426f0 {
// src: PC_PDB_2019 0x1421426f0

// The map names the reference-counting table but not this class's table, so the
// second one is stored through its data placeholder.
extern char DAT_142d274a0;
extern char DAT_142ebb728;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl
    {
    public:
        void AddRef();
    };

    template <class T>
    class ListNode
    {
    public:
        // Runs after the count is set and before the members are built, which is
        // where the class's own table belongs.
        ListNode(void* owner) { *(void**)owner = (void*)&DAT_142ebb728; }

        T* pPrev;
        T* pNext;
    };

    template <class T>
    class Ptr
    {
    public:
        explicit Ptr(T* p = 0)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        T* pObject;
    };

    template <class T>
    class Size
    {
    public:
        Size(T w, T h) : Width(w), Height(h) {}

        T Width;
        T Height;
    };

    namespace Render
    {
        class TextureManagerLocks : public RefCountVImpl
        {
        };

        class Texture
        {
        public:
            typedef unsigned CreateState;
        };

        class __declspec(novtable) DepthStencilSurface
            : public RefCountImplCore,
              public ListNode<DepthStencilSurface>
        {
        public:
            DepthStencilSurface(TextureManagerLocks* pmanagerLocks,
                                const Scaleform::Size<unsigned long>& size);

            Ptr<TextureManagerLocks> pManagerLocks;
            Texture::CreateState State;
            Size<unsigned long> Size;
        };

        DepthStencilSurface::DepthStencilSurface(TextureManagerLocks* pmanagerLocks,
                                                 const Scaleform::Size<unsigned long>& size)
            : RefCountImplCore()
            , ListNode<DepthStencilSurface>(this)
            , pManagerLocks(pmanagerLocks)
            , State(0)
            , Size(size.Width, size.Height)
        {
        }
    }
}
}   // namespace f4m_1421426f0

// @f4 0x142142850
namespace f4m_142142850 {
namespace Scaleform {
class AllocInfo;
class MemoryHeap {
public:
    void* AllocAutoHeap(const void* owner,size_t size,const AllocInfo* info) {
        typedef void* (*Allocate)(MemoryHeap*,const void*,size_t,const AllocInfo*);
        const void* const* methods=*reinterpret_cast<const void* const* const*>(this);
        return reinterpret_cast<Allocate>(const_cast<void*>(methods[14]))(this,owner,size,info);
    }
};
template<class T,int Stat> class RefCountBase {
public: virtual ~RefCountBase(); unsigned int RefCount;
};
template<class T> class ListNode { public: T* pPrev;T* pNext; };
namespace Render {
template<class T> class Size { public:T Width,Height; };
enum ImageFormat { Image_None=0 };
class ImageBase;
class TextureManagerLocks;
class MappedTextureBase;
struct TextureFormat {
    virtual ~TextureFormat();
    virtual ImageFormat GetImageFormat() const;
};
class ImageData { public:static unsigned int GetFormatPlaneCount(ImageFormat); };
class Texture : public RefCountBase<Texture,72>,public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;
    int State;
    unsigned char MipLevels,TextureCount;
    unsigned short Use;
    unsigned char TextureFlags;
    MappedTextureBase* pMap;
    const TextureFormat* pFormat;
    Texture(TextureManagerLocks*,const Size<unsigned long>&,unsigned char,unsigned short,ImageBase*,const TextureFormat*);
    virtual ~Texture();
};
namespace D3D1x {
struct TextureFormat : public Render::TextureFormat {};
class Texture : public Render::Texture {
public:
    struct HWTextureDesc {
        Render::Size<unsigned long> Size;
        void* pTexture;
        void* pView;
        void* pStagingTexture;
    };
    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;
    Texture(TextureManagerLocks* pmanagerLocks,const TextureFormat* pformat,unsigned int mipLevels,
        const Size<unsigned long>& size,unsigned int use,ImageBase* pimage);
    virtual ~Texture();
};
}
}
}
extern Scaleform::MemoryHeap* DAT_146577eb0;
extern const void* const DAT_142ebb790[];
extern "C" void FUN_142138e20(Scaleform::Render::Texture*,const char*);

// src: PC_PDB_2019 0x142142850
Scaleform::Render::D3D1x::Texture::Texture(TextureManagerLocks* pmanagerLocks,
    const TextureFormat* pformat,unsigned int mipLevels,const Size<unsigned long>& size,
    unsigned int use,ImageBase* pimage)
    :Render::Texture(pmanagerLocks,size,static_cast<unsigned char>(mipLevels),static_cast<unsigned short>(use),pimage,pformat) {
    *reinterpret_cast<const void* const**>(this)=DAT_142ebb790;
    FUN_142138e20(this,"Texture CTOR (scaleform alloc)");
    TextureCount=static_cast<unsigned char>(ImageData::GetFormatPlaneCount(pformat->GetImageFormat()));
    if(TextureCount>1)
        pTextures=static_cast<HWTextureDesc*>(DAT_146577eb0->AllocAutoHeap(this,TextureCount*sizeof(HWTextureDesc),0));
    else pTextures=&Texture0;
    memset(pTextures,0,TextureCount*sizeof(HWTextureDesc));
}
}   // namespace f4m_142142850

// @f4 0x142142900
namespace f4m_142142900 {
// Scaleform::Render::Texture vftable
extern const void* const DAT_142ebb670[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class ImageBase;
        class MappedTextureBase;
        struct TextureFormat;

        class TextureManagerLocks : public RefCountBase<TextureManagerLocks, 72>
        {
        };

        template <class T>
        class Size
        {
        public:
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        // The game's Texture vftable (DAT_142ebb670) has no symbol-map name, so the ctor stores it by hand.
        class __declspec(novtable) Texture : public RefCountBase<Texture, 72>, public ListNode<Texture>
        {
        public:
            enum CreateState
            {
                State_InitPending
            };

            Texture(TextureManagerLocks* pmanagerLocks, const Size<unsigned long>& size, unsigned char mipLevels, unsigned short use, ImageBase* pimage, const TextureFormat* pformat);

            Ptr<TextureManagerLocks> pManagerLocks;
            ImageBase* pImage;
            Size<unsigned long> ImgSize;
            CreateState State;
            unsigned char MipLevels;
            unsigned char TextureCount;
            unsigned short Use;
            unsigned char TextureFlags;
            MappedTextureBase* pMap;
            const TextureFormat* pFormat;
            unsigned long textureID;
        };

        // src: PC_PDB_2019 0x142142900
        Texture::Texture(TextureManagerLocks* pmanagerLocks, const Size<unsigned long>& size, unsigned char mipLevels, unsigned short use, ImageBase* pimage, const TextureFormat* pformat)
            : ListNode<Texture>(), pManagerLocks((*reinterpret_cast<const void* const**>(this) = DAT_142ebb670, pmanagerLocks)), pImage(pimage), ImgSize(size),
              State(State_InitPending), MipLevels(mipLevels), TextureCount(1), Use(use), TextureFlags(0), pMap(0), pFormat(pformat)
        {
        }
    }
}
}   // namespace f4m_142142900
