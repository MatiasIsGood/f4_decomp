// src/f4staging/f4blk_142130000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142137900
namespace f4m_142137900 {
// Scaleform::Render::SubImage vftable
extern const void* const DAT_142ebb500[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase(T v) : Value(v) {}
        AtomicValueBase() {}
        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;

        template <class T>
        class Rect
        {
        public:
            Rect() {}
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
            T x1, y1, x2, y2;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        // The game's Render::SubImage vftable (DAT_142ebb500) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7SubImage.
        class __declspec(novtable) SubImage : public Image
        {
        public:
            SubImage(Image* pimage, const Rect<unsigned long>& rect);

            Ptr<Image> pImage;
            Rect<unsigned long> SubRect;
        };

        // src: PC_PDB_2019 0x142137900
        SubImage::SubImage(Image* pimage, const Rect<unsigned long>& rect) : pImage((*reinterpret_cast<const void* const**>(this) = DAT_142ebb500, pimage)), SubRect(rect)
        {
        }
    }
}
}   // namespace f4m_142137900

// @f4 0x1421379a0
namespace f4m_1421379a0 {
namespace Scaleform
{
    // Reference count adjusted with atomic operations.
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;  // +0x08
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        virtual ~RefCountImpl();
    };

    // Pointer field that is read and exchanged atomically.
    template <class C>
    class AtomicPtr
    {
    public:
        AtomicPtr(C* object) { *this = object; }

        C* operator=(C* object)
        {
            Value = object;
            return Value;
        }
        operator C*() const { return Value; }

        C* volatile Value;
    };

    namespace Render
    {
        enum ImageFormat
        {
            Image_None = 0
        };

        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}
            Size(const Size& other) : Width(other.Width), Height(other.Height) {}
            T Width;
            T Height;
        };

        class Texture
        {
        public:
            void FUN_14210ebf0();  // AddRef
        };

        class ImageUpdateSync;
        class Matrix2F;

        class ImageBase : public RefCountImpl
        {
        public:
            virtual ~ImageBase();
        };

        class Image : public ImageBase
        {
        public:
            Image(Texture* ptexture, ImageUpdateSync* psync) : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
            {
                if (ptexture)
                    ptexture->FUN_14210ebf0();
            }
            virtual ~Image();

            AtomicPtr<Texture> pTexture;    // +0x10
            ImageUpdateSync* pUpdateSync;   // +0x18
            Matrix2F* pInverseMatrix;       // +0x20
        };

        class TextureImage : public Image
        {
        public:
            TextureImage(ImageFormat format, const Size<unsigned long>& size, unsigned int use, Texture* ptexture, ImageUpdateSync* psync);
            virtual ~TextureImage();

            ImageFormat Format;          // +0x28
            Size<unsigned long> Size;    // +0x2c
            unsigned int Use;            // +0x34
        };

        // src: PC_PDB_2019 0x1421379a0
        TextureImage::TextureImage(ImageFormat format, const Render::Size<unsigned long>& size, unsigned int use, Texture* ptexture, ImageUpdateSync* psync)
            : Image(ptexture, psync), Format(format), Size(size.Width, size.Height), Use(use)
        {
        }
    }
}
}   // namespace f4m_1421379a0

// @f4 0x142137a40
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142137a40 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::TextureManager vftables (RefCountBase part, ImageUpdateSync part)
extern const void* const DAT_142ebb350[];
extern const void* const DAT_142ebb418[];
// Render::TextureManager::ServiceCommand vftable
extern const void* const DAT_142ebb340[];
// Render::TextureManagerLocks vftable
extern const void* const DAT_142ebb300[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    class Mutex
    {
    public:
        Mutex(bool recursive = true, bool multiWait = false);

        void* pImpl;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
    };

    class WaitCondition
    {
    public:
        WaitCondition();

        void* pImpl;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class TextureCache : public RefCountVImpl
        {
        };
        class DepthStencilSurface;
        struct TextureFormat;

        class Texture : public RefCountBase<Texture, 72>, public ListNode<Texture>
        {
        };

        class DSSurface : public RefCountBase<DSSurface, 72>, public ListNode<DSSurface>
        {
        };

        class SF_NOVTABLE ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        class SF_NOVTABLE ThreadCommand : public RefCountBase<ThreadCommand, 2>
        {
        public:
            virtual void Execute() = 0;
        };

        class ImageUpdateQueue
        {
        public:
            ImageUpdateQueue() : unk00(0), unk08(0), unk10(0) {}

            void* unk00;
            void* unk08;
            void* unk10;
        };

        class TextureManager;

        class SF_NOVTABLE TextureManagerLocks : public RefCountBase<TextureManagerLocks, 72>
        {
        public:
            TextureManagerLocks(TextureManager* pmanager) : pManager((*reinterpret_cast<const void* const**>(this) = DAT_142ebb300, pmanager))
            {
            }

            static void* operator new(UPInt size, const void* paddr) { return DAT_146577eb0->AllocAutoHeap(paddr, size, AllocInfo(72)); }
            static void operator delete(void* p, const void* paddr);

            TextureManager* pManager;
            Lock ImageLock;
            Mutex TextureMutex;
            WaitCondition TextureInitWC;
        };

        class SF_NOVTABLE TextureManager : public RefCountBase<TextureManager, 72>, public ImageUpdateSync
        {
        public:
            class SF_NOVTABLE ServiceCommand : public ThreadCommand
            {
            public:
                ServiceCommand(TextureManager* pmanager) : pManager(pmanager) { *reinterpret_cast<const void* const**>(this) = DAT_142ebb340; }
                virtual void Execute();

                TextureManager* pManager;
            };

            TextureManager(void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* textureCache);

            ServiceCommand ServiceCommandInstance;
            void* RenderThreadId;
            ThreadCommandQueue* pRTCommandQueue;
            Ptr<TextureCache> pTextureCache;
            Ptr<TextureManagerLocks> pLocks;
            ImageUpdateQueue ImageUpdates;
            ArrayLH<TextureFormat*, 2, ArrayDefaultPolicy> TextureFormats;
            List<Texture, Texture> Textures;
            List<Texture, Texture> TextureInitQueue;
            List<DSSurface, DSSurface> DepthStencilInitQueue;
        };

        // src: PC_PDB_2019 0x142137a40
        TextureManager::TextureManager(void* renderThreadId, ThreadCommandQueue* commandQueue, TextureCache* textureCache)
            : ServiceCommandInstance((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<TextureManager, 72>*>(this)) = DAT_142ebb350, *reinterpret_cast<const void* const**>(static_cast<ImageUpdateSync*>(this)) = DAT_142ebb418, this)), RenderThreadId(renderThreadId), pRTCommandQueue(commandQueue), pTextureCache(textureCache)
        {
            pLocks = *new (this) TextureManagerLocks(this);
        }
    }
}
}   // namespace f4m_142137a40
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142137fe0
namespace f4m_142137fe0 {
void FUN_14210ead0(void* object);

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* Alloc(size_t size, size_t align, const void* info);
    virtual void* Realloc(void* p, size_t newSize);
    virtual void Free(void* p);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class C>
class AtomicPtr {
public:
    C* Exchange_NoSync(C* p) { return (C*)_InterlockedExchangePointer((void**)&pObject, p); }
    C* pObject;
};

template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};

namespace Render {

struct Matrix2F {
    float M[2][4];
};

class Texture {
public:
    virtual ~Texture();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void ImageLost();
    void FUN_14210ec90();
};

class __declspec(novtable) ImageBase {
public:
    virtual ~ImageBase() { FUN_14210ead0(this); }
    virtual void AddRef();
    virtual void Release();
    int RefCount;
};

class Image : public ImageBase {
public:
    __forceinline virtual ~Image()
    {
        Texture* ptexture = pTexture.Exchange_NoSync(0);
        if (ptexture)
        {
            ptexture->ImageLost();
            ptexture->FUN_14210ec90();
        }
        if (pInverseMatrix)
            DAT_146577eb0->Free(pInverseMatrix);
    }

    mutable AtomicPtr<Texture> pTexture;
    void* pUpdateSync;
    Matrix2F* pInverseMatrix;
};

class __declspec(novtable) SubImage : public Image {
public:
    virtual ~SubImage();

    Ptr<Image> pImage;
    unsigned long SubRect[4];
};

// src: PC_PDB_2019 0x142137fe0 (Scaleform/Render/Render_Image.cpp)
SubImage::~SubImage()
{
}

}
}
}   // namespace f4m_142137fe0
