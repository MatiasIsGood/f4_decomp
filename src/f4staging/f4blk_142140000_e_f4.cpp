// src/f4staging/f4blk_142140000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14214e410
namespace f4m_14214e410 {
struct ID3D11RenderTargetView;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;

struct ID3D11DepthStencilView
{
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11DeviceContext
{
    virtual void pad00() = 0;
    virtual void pad01() = 0;
    virtual void pad02() = 0;
    virtual void pad03() = 0;
    virtual void pad04() = 0;
    virtual void pad05() = 0;
    virtual void pad06() = 0;
    virtual void pad07() = 0;
    virtual void pad08() = 0;
    virtual void pad09() = 0;
    virtual void pad10() = 0;
    virtual void pad11() = 0;
    virtual void pad12() = 0;
    virtual void pad13() = 0;
    virtual void pad14() = 0;
    virtual void pad15() = 0;
    virtual void pad16() = 0;
    virtual void pad17() = 0;
    virtual void pad18() = 0;
    virtual void pad19() = 0;
    virtual void pad20() = 0;
    virtual void pad21() = 0;
    virtual void pad22() = 0;
    virtual void pad23() = 0;
    virtual void pad24() = 0;
    virtual void pad25() = 0;
    virtual void pad26() = 0;
    virtual void pad27() = 0;
    virtual void pad28() = 0;
    virtual void pad29() = 0;
    virtual void pad30() = 0;
    virtual void pad31() = 0;
    virtual void pad32() = 0;
    virtual void OMSetRenderTargets(unsigned int NumViews, ID3D11RenderTargetView* const* ppRenderTargetViews, ID3D11DepthStencilView* pDepthStencilView) = 0;
};

namespace Scaleform
{
    class MemoryHeap
    {
    public:
        virtual void pad00() = 0;
        virtual void pad01() = 0;
        virtual void pad02() = 0;
        virtual void pad03() = 0;
        virtual void pad04() = 0;
        virtual void pad05() = 0;
        virtual void pad06() = 0;
        virtual void pad07() = 0;
        virtual void pad08() = 0;
        virtual void pad09() = 0;
        virtual void pad10() = 0;
        virtual void pad11() = 0;
        virtual void Free(void* ptr) = 0;
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };

        String(const char* pdata);
        String(const String& src);

        ~String()
        {
            DataDesc* pdesc = reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
            if (_InterlockedDecrement(&pdesc->RefCount) == 0)
            {
                DAT_146577eb0->Free(pdesc);
            }
        }
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;

        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        const Ptr<C>& operator=(C* psrc)
        {
            if (psrc) psrc->AddRef();
            if (pObject) pObject->Release();
            pObject = psrc;
            return *this;
        }
    };

    template <class T, int SID = 2>
    struct AllocatorLH
    {
    };

    template <int MinCapacity = 0, int Granularity = 8, bool NeverShrink = false>
    struct ArrayConstPolicy
    {
        size_t Capacity;
    };

    template <class T>
    struct ConstructorMov
    {
        static void ConstructArray(void* p, size_t count);
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayDataBase
    {
    public:
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
    public:
        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
            {
                ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
            }
        }
    };

    namespace Render
    {
        template <class T>
        struct Rect
        {
            T x1;
            T y1;
            T x2;
            T y2;

            void SetRect(T _x1, T _y1, T _x2, T _y2)
            {
                x1 = _x1;
                y1 = _y1;
                x2 = _x2;
                y2 = _y2;
            }

            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r.x1, r.y1, r.x2, r.y2);
                return *this;
            }
        };

        struct Viewport
        {
            int BufferWidth;
            int BufferHeight;
            int Left;
            int Top;
            int Width;
            int Height;
            int ScissorLeft;
            int ScissorTop;
            int ScissorWidth;
            int ScissorHeight;
            int Flags;
        };

        enum EventType
        {
            Event_RenderTarget = 11
        };

        class RenderEvent
        {
        public:
            virtual void pad0() = 0;
            virtual void pad1() = 0;
            virtual void Begin(String eventName) = 0;
            virtual void End() = 0;
        };

        class ScopedRenderEvent
        {
        public:
            RenderEvent& Event;

            ScopedRenderEvent(RenderEvent& event, String eventName = 0, bool begin = true)
                : Event(event)
            {
                if (begin)
                {
                    Event.Begin(eventName);
                }
            }

            ~ScopedRenderEvent()
            {
                Event.End();
            }
        };

        class DepthStencilBuffer
        {
        public:
            virtual void pad0() = 0;
            virtual void AddRef() = 0;
            virtual void Release() = 0;
        };

        struct RenderTargetData
        {
            uint8_t pad00[0x10];
            Ptr<DepthStencilBuffer> pDepthStencilBuffer;
            uint8_t pad18[0x08];
            ID3D11RenderTargetView* pRenderSurface;
            ID3D11DepthStencilView* pDSSurface;
        };

        enum RenderBufferType
        {
            RBuffer_Temporary = 3
        };

        class RenderTarget
        {
        public:
            uint8_t pad00[0x10];
            RenderBufferType Type;
            uint8_t pad14[0x0c];
            RenderTargetData* pRenderTargetData;

            RenderBufferType GetType() const { return Type; }
            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
        };

        class MatrixState
        {
        public:
            virtual void v0();
            virtual void v1();
            virtual void v2();
            virtual void v3();
            virtual void v4();
            virtual void v5();
            virtual void CopyFrom(MatrixState* state);
            uint8_t data[0x2b8];
        };

        class HAL
        {
        public:
            enum HALStateFlags
            {
                HS_InRenderTarget = 0x10,
                HS_ViewValid = 0x20
            };

            enum PopRenderTargetFlags
            {
                PRT_NoSet = 0x04
            };

            struct RenderTargetEntry
            {
                Ptr<RenderTarget> pRenderTarget;
                uint8_t pad08[0x08];
                MatrixState OldMatrixState;
                Rect<int> OldViewRect;
                Viewport OldViewport;
                uint32_t pad30c;
            };

            struct Stats
            {
                uint32_t RTChanges;
            };

            typedef ArrayData<RenderTargetEntry, AllocatorLH<RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, true> > RenderTargetStackData;

            struct RenderTargetStackType
            {
                RenderTargetStackData Data;

                size_t GetSize() const { return Data.Size; }
                RenderTargetEntry& Back() { return Data.Data[Data.Size - 1]; }
                void PopBack() { Data.Resize(Data.Size - 1); }
            };

            virtual void pad00() = 0;
            virtual void pad01() = 0;
            virtual void pad02() = 0;
            virtual void pad03() = 0;
            virtual void pad04() = 0;
            virtual void pad05() = 0;
            virtual void pad06() = 0;
            virtual void pad07() = 0;
            virtual void pad08() = 0;
            virtual void pad09() = 0;
            virtual void pad10() = 0;
            virtual void pad11() = 0;
            virtual void pad12() = 0;
            virtual void pad13() = 0;
            virtual void pad14() = 0;
            virtual void pad15() = 0;
            virtual void pad16() = 0;
            virtual void updateViewport() = 0;
            virtual void pad18() = 0;
            virtual void pad19() = 0;
            virtual void pad20() = 0;
            virtual void pad21() = 0;
            virtual void pad22() = 0;
            virtual void pad23() = 0;
            virtual void pad24() = 0;
            virtual void pad25() = 0;
            virtual void pad26() = 0;
            virtual void pad27() = 0;
            virtual void pad28() = 0;
            virtual void pad29() = 0;
            virtual void pad30() = 0;
            virtual void pad31() = 0;
            virtual void pad32() = 0;
            virtual void pad33() = 0;
            virtual void pad34() = 0;
            virtual void pad35() = 0;
            virtual void pad36() = 0;
            virtual void pad37() = 0;
            virtual void pad38() = 0;
            virtual void pad39() = 0;
            virtual void pad40() = 0;
            virtual void pad41() = 0;
            virtual void pad42() = 0;
            virtual void pad43() = 0;
            virtual void pad44() = 0;
            virtual void pad45() = 0;
            virtual void pad46() = 0;
            virtual void pad47() = 0;
            virtual void pad48() = 0;
            virtual void pad49() = 0;
            virtual void pad50() = 0;
            virtual void pad51() = 0;
            virtual void pad52() = 0;
            virtual void pad53() = 0;
            virtual void pad54() = 0;
            virtual void pad55() = 0;
            virtual void pad56() = 0;
            virtual void pad57() = 0;
            virtual void pad58() = 0;
            virtual void pad59() = 0;
            virtual RenderEvent& GetEvent(EventType eventType) = 0;
            virtual void PopRenderTarget(unsigned int flags) = 0;

            uint8_t _pad08[0x08];
            unsigned int HALState;
            uint8_t _pad14[0x14];
            Ptr<MatrixState> Matrices;
            uint8_t _pad30[0x28];
            Stats AccumulatedStats;
            uint8_t _pad5c[0x21c];
            RenderTargetStackType RenderTargetStack;
            uint8_t _pad290[0x60];
            Viewport VP;
            Rect<int> ViewRect;
        };

        namespace D3D1x
        {
            class TextureManager
            {
            public:
                void SetSamplerState(unsigned int stage, unsigned int viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state);
            };

            class HAL : public Render::HAL
            {
            public:
                uint8_t pad330[0x38360];
                ID3D11DeviceContext* pDeviceContext;
                uint8_t pad38698[0x320];
                Ptr<TextureManager> pTextureManager;

                virtual void PopRenderTarget(unsigned int flags);
            };
        }
    }
}

// src: PC_PDB_2019 0x14214e410
void Scaleform::Render::D3D1x::HAL::PopRenderTarget(unsigned int flags)
{
    ScopedRenderEvent GPUEvent(GetEvent(Event_RenderTarget), 0, false);

    RenderTargetEntry& entry = RenderTargetStack.Back();
    if (entry.pRenderTarget->GetType() == RBuffer_Temporary)
    {
        RenderTargetData* prtd = entry.pRenderTarget->GetRenderTargetData();
        if (prtd->pDSSurface)
        {
            prtd->pDSSurface->Release();
            prtd->pDSSurface = 0;
        }
        prtd->pDepthStencilBuffer = 0;
    }

    Matrices->CopyFrom(&entry.OldMatrixState);
    ViewRect = entry.OldViewRect;
    VP = entry.OldViewport;

    RenderTargetStack.PopBack();

    ID3D11DepthStencilView* pds = 0;
    RenderTargetData* prtd = 0;
    if (RenderTargetStack.GetSize() > 0)
    {
        RenderTargetEntry& back = RenderTargetStack.Back();
        prtd = back.pRenderTarget->GetRenderTargetData();
        pds = prtd->pDSSurface;
    }

    if (RenderTargetStack.GetSize() == 1)
    {
        HALState &= ~HS_InRenderTarget;
    }

    ID3D11ShaderResourceView* clearViews[2];
    memset(clearViews, 0, sizeof(clearViews));
    pTextureManager->SetSamplerState(0, 2, clearViews, 0);

    if ((flags & PRT_NoSet) == 0)
    {
        pDeviceContext->OMSetRenderTargets(1, &prtd->pRenderSurface, pds);
        ++AccumulatedStats.RTChanges;
        HALState |= HS_ViewValid;
        updateViewport();
    }
}
}   // namespace f4m_14214e410
