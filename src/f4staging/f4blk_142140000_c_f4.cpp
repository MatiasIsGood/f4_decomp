// src/f4staging/f4blk_142140000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14214c0f0
namespace f4m_14214c0f0 {
// src: PC_PDB_2019 0x14214c0f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (the library's atomic layers: AtomicOps over its union of the value and the raw word, then the raw 4-byte
    // operations; the pointer parameters are volatile where the PDB prototypes declare them, the members they take are volatile too).
    // Written after the Scaleform GFx 4.3 source, in our own words.
    typedef volatile long* InterlockTPtr;

    struct AtomicOpsRaw_4ByteImpl
    {
        static long ExchangeAdd_NoSync(volatile long* p, long val) { return _InterlockedExchangeAdd(p, val); }
    };
    template<class Impl> struct AtomicOpsRaw_DefImpl : public Impl
    {
    };
    template<int Bytes> struct AtomicOpsRaw;
    template<> struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };
    // src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
    template <class T>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(T)> Ops;
        union C2T_union
        {
            T c;
            long t;
        };

    public:
        static T ExchangeAdd_NoSync(volatile T* dest, T delta)
        {
            C2T_union u;
            u.c = delta;
            u.t = Ops::ExchangeAdd_NoSync(reinterpret_cast<InterlockTPtr>(dest), u.t);
            return u.c;
        }
    };

    // src: PDB 1.10.155 (class template AtomicValueBase: the volatile value; AtomicInt adds ExchangeAdd_NoSync)
    template<class T> class AtomicValueBase
    {
    public:
        volatile T Value;
    };
    template<class T> class AtomicInt : public AtomicValueBase<T>
    {
    public:
        T ExchangeAdd_NoSync(T val) { return AtomicOps<T>::ExchangeAdd_NoSync(&this->Value, val); }
    };

    // src: PDB 1.10.155 (class String: the constructor from a C string and the copy constructor stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    DAT_146577eb0->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class RefCountVImpl: vptr and RefCount; AddRef and Release stay in the library)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int RefCount;
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a reference it takes the reference as it is)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the one event used here)
        enum EventType
        {
            Event_DIPaletteMap = 0x14
        };

        // src: PDB 1.10.155 (enum BlendMode, the one mode used here)
        enum BlendMode
        {
            Blend_OverwriteAll = 0x10
        };

        // src: PDB 1.10.155 (enum ImageUse, the one value used here)
        enum ImageUse
        {
            ImageUse_Map_Mask = 0xc0
        };

        // src: PDB 1.10.155 (enum ImageFormat: only the first value and the type are used)
        enum ImageFormat
        {
            Image_None = 0
        };

        // src: PDB 1.10.155 (class template Size: the converting constructor builds the integer form from the unsigned one)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size<T>& sz) : Width(sz.Width), Height(sz.Height) {}
            template <class Other>
            Size(const Size<Other>& sz) : Width((T)sz.Width), Height((T)sz.Height) {}

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template Matrix2x4, class template Rect and the stand-in class and struct: only named, they are passed by reference or pointer)
        template <class T>
        class Matrix2x4;
        struct VertexFormat;
        class ImageBase;
        class MemoryManager;

        // src: PDB 1.10.155 (class template Rect: the corners; Left, Top, Right, Bottom in the library)
        template <class T>
        struct Rect
        {
            T x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class RenderEvent, virtual End at +0x18)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent, the event name travels as a String: it ends its event when the scope ends)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent() { EventObj.End(); }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class Palette: reference count, color count; the release frees through the heap)
        class Palette
        {
        public:
            void Release()
            {
                if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
                    DAT_146577eb0->unknown060(this);
            }

            AtomicInt<int> RefCount;
            unsigned short ColorCount;
            bool HasAlphaFlag;
        };

        // src: PDB 1.10.155 (struct ImagePlane)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned char* GetScanline(unsigned y) { return pData + Pitch * y; }

            unsigned long Width;
            unsigned long Height;
            unsigned long long Pitch;
            unsigned long long DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (class ImageData: freePlanes stays in the library; the pixel store is the 32-bit form)
        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0), pPalette() {}
            ~ImageData() { freePlanes(); }

            unsigned char* GetScanline(unsigned y) { return pPlanes[0].GetScanline(y); }
            void SetPixelInScanline(unsigned char* scanline, unsigned x, unsigned long c) { ((unsigned long*)scanline)[x] = c; }

            ImageFormat Format;
            unsigned Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;

        private:
            void freePlanes();
        };

        // src: PDB 1.10.155 (class Texture: Map and Unmap, the other slots are named by their offset)
        class Texture : public RefCountVImpl
        {
        public:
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
            virtual void unknown060();
            virtual bool Map(ImageData* pdata, unsigned mipLevel, unsigned levelCount);
            virtual bool Unmap();
        };

        // src: PDB 1.10.155 (class TextureManager: CreateTexture at slot 1, GetDrawableImageFormat at slot 13)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const ImageSize& size, unsigned use,
                                           ImageBase* pimage, MemoryManager* pmanager) = 0;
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
            virtual void unknown060();
            virtual ImageFormat GetDrawableImageFormat() const;
        };

        // src: PDB 1.10.155 (class RenderTarget: the view rectangle sits at +0x30)
        class RenderTarget
        {
        public:
            unsigned char unknown000[0x30];
            Rect<int> ViewRect;

            const Size<int> GetSize() const { Size<int> r; r.Width = ViewRect.x2 - ViewRect.x1; r.Height = ViewRect.y2 - ViewRect.y1; return r; }
        };

        // src: PDB 1.10.155 (class RefCountImplCore, vptr and RefCount)
        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        // src: PDB 1.10.155 (struct HAL::RenderTargetEntry: the target pointer is the first member)
        struct RenderTargetEntry
        {
            Ptr<RenderTarget> pRenderTarget;
            unsigned char unknown008[0x308];
        };

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset; RenderTargetStack at +0x278)
        class HAL : public RefCountImplCore
        {
        public:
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
            virtual RenderEvent& GetEvent(EventType type);
            virtual TextureManager* GetTextureManager() const = 0;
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
            virtual void drawScreenQuad() = 0;

            void applyBlendMode(BlendMode mode, bool sfmode, bool forceAc);

            unsigned char gap010[0x268];
            RenderTargetEntry* RenderTargetStackData;       // +0x278
            unsigned long long RenderTargetStackSize;       // +0x280
            unsigned char gap288[0xa8];

            RenderTargetEntry& RenderTargetStackBack() { return RenderTargetStackData[RenderTargetStackSize - 1]; }
        };
    }

    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (struct, class and class stand-ins that name the shader manager's template arguments)
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct Uniform;
            class Texture;

            // src: PDB 1.10.155 (class ShaderInterface: the shader data block, 0x1190 bytes)
            class ShaderInterface
            {
            public:
                unsigned char unknown000[0x1190];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: only SetDrawablePaletteMap is used here)
        template <class SDesc, class VSDesc, class UDesc, class SI, class Tex>
        class StaticShaderManager
        {
        public:
            bool SetDrawablePaletteMap(Render::Texture** tex, const Matrix2x4<float>* texgen, const Size<int> texsize,
                                       const Matrix2x4<float>& mvp, Render::Texture* paletteMap, const VertexFormat* pvf,
                                       SI* psi, unsigned flags = 0);
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class ShaderManager: the static manager plus its tables, 0x37170 bytes in all)
            class ShaderManager : public StaticShaderManager<ShaderDesc, VertexShaderDesc, Uniform, ShaderInterface, Texture>
            {
            public:
                unsigned char unknown000[0x37170];
            };

            // src: PDB 1.10.155 (struct ShaderPair: the current shader set, five pointers)
            struct ShaderPair
            {
                const void* pVS;
                const void* pVDesc;
                const void* pFS;
                const void* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (class template ShaderHAL: DrawablePaletteMap, the shader manager and shader data members)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            virtual void DrawablePaletteMap(Texture** tex, const Matrix2x4<float>* texgen, const Matrix2x4<float>& mvp,
                                            unsigned channelMask, const unsigned long* values);

            const D3D1x::ShaderPair Shader;                     // +0x330
            SManagerT SManager;                                 // +0x358
            SInterfaceT ShaderData;                             // +0x374c8
            const VertexFormat* MappedXY16iAlphaTexture[3];    // +0x38658
        };

        template <>
        void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawablePaletteMap(Texture** tex, const Matrix2x4<float>* texgen,
            const Matrix2x4<float>& mvp, unsigned channelMask, const unsigned long* values)
        {
            ScopedRenderEvent GPUEvent(GetEvent(Event_DIPaletteMap), "HAL::DrawablePaletteMap");

            ImageData data;
            TextureManager* mgr = GetTextureManager();
            Ptr<Texture> ptex = *mgr->CreateTexture(mgr->GetDrawableImageFormat(), 1, ImageSize(256, 4), ImageUse_Map_Mask, 0, 0);
            if (!ptex || !ptex->Map(&data, 0, 1))
                return;
            for (int channel = 0; channel < 4; ++channel)
            {
                unsigned long* dst = (unsigned long*)data.GetScanline(channel);
                if (channelMask & (1 << channel))
                {
                    memcpy(dst, values + channel * 256, 256 * sizeof(unsigned long));
                }
                else
                {
                    for (unsigned n = 0; n < 256; ++n)
                        *dst++ = (n << (channel * 8));
                }
            }
            if (!ptex->Unmap())
                return;

            applyBlendMode(Blend_OverwriteAll, true, true);
            SManager.SetDrawablePaletteMap(tex, texgen, RenderTargetStackBack().pRenderTarget->GetSize(), mvp, ptex,
                                           MappedXY16iAlphaTexture[1], &ShaderData, 0);
            drawScreenQuad();
        }
    }
}
}   // namespace f4m_14214c0f0
