// src/f4staging/f4blk_142330000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14233cd20
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14233cd20 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// vftables of Render::RenderBuffer, Render::RenderTarget and RBGenericImpl::RenderTarget
extern const void* const DAT_142ebb990[];
extern const void* const DAT_142ebb9a8[];
extern const void* const DAT_142eeb808[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }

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
        class Texture
        {
        public:
            void AddRef();
        };

        class RenderBufferManager;
        class RenderTargetData;

        enum RenderBufferType
        {
            RBuffer_Default
        };

        enum RenderTargetStatus
        {
            RTS_Available
        };

        template <class T>
        class Size
        {
        public:
            Size(const Size& s) { SetSize(s.Width, s.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }
            T Width, Height;
        };

        template <class T>
        class Rect
        {
        public:
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE RenderBuffer : public RefCountBase<RenderBuffer, 2>
        {
        public:
            RenderBuffer(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Type(type), pManager(manager), pRenderTargetData(0), BufferSize((*reinterpret_cast<const void* const**>(this) = DAT_142ebb990, bufferSize))
            {
            }

            RenderBufferType Type;
            RenderBufferManager* pManager;
            RenderTargetData* pRenderTargetData;
            Size<unsigned long> BufferSize;
        };

        class SF_NOVTABLE RenderTarget : public RenderBuffer
        {
        public:
            RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : RenderBuffer(manager, type, bufferSize),
                  ViewRect((*reinterpret_cast<const void* const**>(this) = DAT_142ebb9a8, 0), 0, bufferSize.Width, bufferSize.Height)
            {
            }

            Rect<int> ViewRect;
        };

        namespace RBGenericImpl
        {
            class RenderBufferManager;

            class CacheData : public ListNode<CacheData>
            {
            public:
                CacheData(Render::RenderBuffer* buffer) : ListNode<CacheData>(), pBuffer(buffer), unk58(0), unk60(0) {}

                Render::RenderBuffer* pBuffer;
                void* unk58;
                void* unk60;
            };

            // The game's RenderTarget vftables (three levels) have no symbol-map names,
            // so each ctor stores its own by hand.
            class SF_NOVTABLE RenderTarget : public Render::RenderTarget, public CacheData
            {
            public:
                RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize);

                Ptr<Texture> pTexture;
                RenderTargetStatus RTStatus;
            };

            // src: PC_PDB_2019 0x14233cd20
            RenderTarget::RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& bufferSize)
                : Render::RenderTarget((Render::RenderBufferManager*)manager, type, bufferSize), CacheData(this),
                  pTexture((*reinterpret_cast<const void* const**>(this) = DAT_142eeb808, (Texture*)0)), RTStatus(RTS_Available)
            {
            }
        }
    }
}
}   // namespace f4m_14233cd20
#pragma pop_macro("SF_NOVTABLE")
