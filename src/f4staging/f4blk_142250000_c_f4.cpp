// src/f4staging/f4blk_142250000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225c4c0
namespace f4m_14225c4c0 {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    T* GetPtr() const { return pObject; }
};
template<class T> class AutoPtr { T* pObject; bool Owner; };

namespace GFx {
class ASString;
class AvmInteractiveObjBase { public: virtual ~AvmInteractiveObjBase(); };
class AvmSpriteBase;
class AvmTextFieldBase;
class AvmButtonBase;
class AvmDisplayObjContainerBase { public: virtual ~AvmDisplayObjContainerBase(); };
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual AvmButtonBase* ToAvmButtonBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
};
class DisplayObject {
public:
    AvmDisplayObjBase* GetAvmObj()
    {
        char* object = reinterpret_cast<char*>(this);
        unsigned char offset = *reinterpret_cast<unsigned char*>(object + 0x6d);
        return reinterpret_cast<AvmDisplayObjBase*>(object + sizeof(uint32_t) * offset);
    }
};

namespace AS3 {
class Traits;
class VM;
namespace Instances { namespace fl_display { class DisplayObject; class LoaderInfo; } }

template<int Stat> class PtrReleaseProxy;
template<int Stat> class RefCountBaseGC {
    uintptr_t CollectorAndGeneration;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrevious;
    mutable unsigned RefCount;
    void ReleaseInternal() const;
public:
    virtual ~RefCountBaseGC();
    void AddRef() const
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template<class T> class SPtr {
    T* pObject;
    void Release()
    {
        if (pObject) {
            uintptr_t address = reinterpret_cast<uintptr_t>(pObject);
            if (address & 1)
                pObject = reinterpret_cast<T*>(address - 1);
            else
                pObject->Release();
        }
    }
public:
    ~SPtr() { Release(); }
    void Clear()
    {
        if (pObject) {
            Release();
            pObject = nullptr;
        }
    }
    T* GetPtr() const { return pObject; }
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this) {
            if (other.pObject)
                other.pObject->AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
};

class GASRefCountBase : public RefCountBaseGC<328> {};
class Object : public GASRefCountBase {
    struct DynAttrsTable;
    struct UserDataHolder;
    SPtr<Traits> pTraits;
    DynAttrsTable* DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class AvmDisplayObjContainer {
public:
    static AvmDisplayObjContainer* FromBase(AvmDisplayObjContainerBase* base)
    {
        return base ? reinterpret_cast<AvmDisplayObjContainer*>(reinterpret_cast<char*>(base) - 0x48) : nullptr;
    }
    SPtr<Instances::fl_display::DisplayObject> GetAS3ChildByName(const ASString& name);
};

namespace Instances {
namespace fl { class Object : public AS3::Object {}; }
namespace fl_events {
class EventDispatcher : public fl::Object {
    struct EventDispatcherImpl;
    VM& VMRef;
    AutoPtr<EventDispatcherImpl> pImpl;
};
}
namespace fl_display {
class DisplayObject : public fl_events::EventDispatcher {
    SPtr<LoaderInfo> pLoaderInfo;
protected:
    Ptr<GFx::DisplayObject> pDispObj;
private:
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;
};

class DisplayObjectContainer : public DisplayObject {
public:
    void getChildByName(SPtr<DisplayObject>& result, const ASString& name);
};

// src: reasoned from the registered method and the display container bridge
void DisplayObjectContainer::getChildByName(SPtr<DisplayObject>& result, const ASString& name)
{
    GFx::DisplayObject* display = pDispObj.GetPtr();
    AvmDisplayObjContainer* container = display
        ? AvmDisplayObjContainer::FromBase(display->GetAvmObj()->ToAvmDispContainerBase())
        : nullptr;
    const SPtr<DisplayObject> child = container->GetAS3ChildByName(name);
    if (!child.GetPtr())
        result.Clear();
    else
        result = child;
}

}}}}}
}   // namespace f4m_14225c4c0

// @f4 0x14225c840
namespace f4m_14225c840 {
// src: PC_PDB_2019 0x14225c840 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (vtable slots, member)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (base, operator new)
    template <class Impl, int StatId>
    class RefCountBaseStatImpl : public Impl
    {
    public:
        static void* operator new(unsigned __int64 size) { return DAT_146577eb0->Alloc(size, 0); }
        static void operator delete(void* memory);
    };

    template <class Type, int StatId>
    class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, StatId>
    {
    };

    // src: PDB 1.10.155 (member, GetPtr, operator->, conversion, assignment of a new object); forced inline as the
    // library declares these four
    template <class Type>
    class Ptr
    {
    public:
        __forceinline Type* GetPtr() const { return pObject; }
        __forceinline Type* operator->() const { return pObject; }
        __forceinline operator Type*() const { return pObject; }

        __forceinline const Ptr& operator=(Type& object)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &object;
            return *this;
        }

        Type* pObject;
    };

    namespace Render
    {
        class Image;
        class HAL;
        class Renderer2D;
        class MemoryManager;
        class Texture;
        class DepthStencilSurface;
        class DepthStencilBuffer;
        class ImageBase;
        class ThreadCommand;

        // src: PDB 1.10.155 (enum values)
        enum ImageFormat
        {
            Image_None = 0
        };

        // src: PDB 1.10.155 (members, constructors)
        template <class Type>
        class Size
        {
        public:
            Size(Type width, Type height) : Width(width), Height(height) {}
            Size(const Size& other) : Width(other.Width), Height(other.Height) {}

            Type Width;
            Type Height;
        };

        // src: PDB 1.10.155 (member, copy constructor)
        class Color
        {
        public:
            Color(const Color& other) { Raw = other.Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (vtable slots)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual Texture* CreateTexture(ImageFormat pixelFormat, unsigned int levels, const Size<unsigned long>& extent,
                                           unsigned int usage, ImageBase* sourceImage, MemoryManager* memory) = 0;
            virtual unsigned int GetTextureFormatSupport() const;
            virtual unsigned int GetTextureUseCaps(ImageFormat pixelFormat) = 0;
            virtual bool IsNonPow2Supported(ImageFormat pixelFormat, unsigned short usage);
            virtual DepthStencilSurface* CreateDepthStencilSurface(const Size<unsigned long>& extent,
                                                                   MemoryManager* memory) = 0;
            virtual DepthStencilBuffer* CreateDSBuffer(const Size<unsigned long>& extent, MemoryManager* memory);
            virtual bool CanCreateTextureCurrentThread() const;
            virtual void ProcessQueues();
            virtual void BeginFrame();
            virtual void EndFrame();
            virtual void BeginScene();
            virtual void EndScene();
            virtual ImageFormat GetDrawableImageFormat() const;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct Interfaces
        {
            Interfaces(TextureManager* textureManager = 0, HAL* renderHal = 0, Renderer2D* renderer = 0, void* threadId = 0)
                : pTextureManager(textureManager), pHAL(renderHal), pRenderer2D(renderer), RenderThreadID(threadId)
            {
            }

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            void* RenderThreadID;
        };

        // src: PDB 1.10.155 (vtable slots)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(ThreadCommand* job) = 0;
            virtual void GetRenderInterfaces(Interfaces* interfaces);
        };

        // src: PDB 1.10.155 (member, GetQueue)
        class DrawableImageContext
        {
        public:
            ThreadCommandQueue* GetQueue() const { return pRTCommandQueue; }

            uint8_t unknown000[0x150];
            ThreadCommandQueue* pRTCommandQueue;
        };

        // src: PDB 1.10.155 (base, vtable slot, enum values)
        class ImageBase : public RefCountBaseV<Image, 3>
        {
        public:
            enum ImageType
            {
                Type_DrawableImage = 6
            };

            virtual ImageType GetImageType() const;
        };

        class Image : public ImageBase
        {
        };

        // src: PDB 1.10.155 (base, constructors)
        class DrawableImage : public Image
        {
        public:
            DrawableImage(ImageFormat pixelFormat, Size<unsigned long> dimensions, bool hasAlpha, Color background,
                          DrawableImageContext* imageContext);
            DrawableImage(bool hasAlpha, ImageBase* baseImage, DrawableImageContext* imageContext);

            uint8_t unknown010[0xb8];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (GetDrawableImageContext)
        class MovieImpl
        {
        public:
            Render::DrawableImageContext* GetDrawableImageContext();
        };

        // src: PDB 1.10.155 (member, GetImage)
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

            uint8_t unknown000[0x18];
            Render::ImageBase* pImage;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class MovieRoot : public ASMovieRootBase
            {
            };

            template <int> class RefCountCollector;
            template <int> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class VM
            {
            };

            // src: PDB 1.10.155 (member, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members)
                    class BitmapData : public fl::Object
                    {
                    public:
                        Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* sourceBitmapData);

                        uint8_t unknown030[0x10];
                        Ptr<ImageResource> pImageResource;
                        Ptr<Render::ImageBase> pImage;
                        uint8_t unknown050[0x8];
                        unsigned int Width;
                        unsigned int Height;
                        bool Transparent;
                        Render::Color ClearColor;
                    };

                    Render::DrawableImage* BitmapData::getDrawableImageFromBitmapData(BitmapData* sourceBitmapData)
                    {
                        if (!sourceBitmapData)
                        {
                            return 0;
                        }

                        // build the drawable image on first use
                        if (!sourceBitmapData->pImage ||
                            sourceBitmapData->pImage->GetImageType() != Render::ImageBase::Type_DrawableImage)
                        {
                            MovieRoot* root = static_cast<ASVM&>(GetVM()).GetMovieRoot();
                            Render::DrawableImageContext* context = root->GetMovieImpl()->GetDrawableImageContext();
                            Render::ThreadCommandQueue* commands = context->GetQueue();
                            if (commands)
                            {
                                Render::Interfaces interfaces;
                                commands->GetRenderInterfaces(&interfaces);
                                Render::TextureManager* textures = interfaces.pTextureManager;

                                if (!sourceBitmapData->pImageResource)
                                {
                                    // made in script: the image gets storage of its own
                                    sourceBitmapData->pImage = *new Render::DrawableImage(
                                        textures->GetDrawableImageFormat(),
                                        Render::Size<unsigned long>(sourceBitmapData->Width, sourceBitmapData->Height),
                                        sourceBitmapData->Transparent, sourceBitmapData->ClearColor, context);
                                }
                                else
                                {
                                    // made from a bitmap resource: draw through the resource's image
                                    sourceBitmapData->pImage = *new Render::DrawableImage(
                                        true, sourceBitmapData->pImageResource->GetImage(), context);
                                }
                            }
                        }

                        return static_cast<Render::DrawableImage*>(sourceBitmapData->pImage.GetPtr());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225c840

// @f4 0x14225ce10
namespace f4m_14225ce10 {
// src: PC_PDB_2019 0x14225ce10 (Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp)

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eInvalidBitmapData = 2015
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    // VM::ThrowError (not bound to a name yet).
    void FUN_1420d83e0(const Error& e);
};

class Traits {
public:
    char unk00[0x80];
    VM* pVM;    // 80
};

namespace Instances {
namespace fl {
class Object {
public:
    VM& GetVM() const { return *pTraits->pVM; }

    void* vtable;     // 00
    char unk08[0x20];
    Traits* pTraits;  // 28
    char unk30[0x10];
};
}
}

} // namespace AS3
} // namespace GFx

namespace Render {
class Color {
public:
    unsigned Raw;
};

class DrawableImage {
public:
    Color GetPixel(long x, long y);
};
}

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

class BitmapData : public fl::Object {
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* data);
    void getPixel(unsigned long& result, long x, long y);
};

void BitmapData::getPixel(unsigned long& result, long x, long y)
{
    Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
    if (!image) {
        VM& vm = GetVM();
        return vm.FUN_1420d83e0(VM::Error(VM::eInvalidBitmapData, vm));
    }
    result = image->GetPixel(x, y).Raw;
}

}
}
}
}
}
}   // namespace f4m_14225ce10
