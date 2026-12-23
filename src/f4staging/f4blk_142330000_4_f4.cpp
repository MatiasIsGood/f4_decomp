// src/f4staging/f4blk_142330000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1423341b0
namespace f4m_1423341b0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    template <int MinCapacity = 0, int Granularity = 4, bool NeverShrink = false>
    struct ArrayConstPolicy
    {
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }
    };

    template <class T, int SID = 2, class SizePolicy = ArrayConstPolicy<0, 4, false> >
    class ArrayLH
    {
    public:
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace Render
    {
        enum BlendMode
        {
            Blend_None
        };

        class BlendPrimitive : public RefCountVImpl
        {
        public:
            BlendMode GetBlendMode() const { return Mode; }

            char Pad10[0x40];
            BlendMode Mode;
        };

        class RenderTarget
        {
        public:
            virtual void vf00();
            virtual void AddRef();
            virtual void Release();
        };

        class HAL
        {
        public:
            enum HALStateFlags
            {
                HS_InDisplay = 0x08,
                HS_InRenderTarget = 0x10
            };

            struct BlendStackEntry
            {
                Ptr<BlendPrimitive> pPrimitive;
                Ptr<RenderTarget> pRenderTarget;
                Ptr<RenderTarget> pLayerAlpha;
                bool NoLayerParent;
                bool OriginalSource;
            };

            virtual ~HAL();
            virtual void PushBlendMode(BlendPrimitive* prim);

            bool checkState(unsigned state, const char*)
            {
                if ((HALState & state) != state)
                    return false;
                return true;
            }
            void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);

            char Pad8[8];
            unsigned HALState;
            char Pad14[0x22c];
            ArrayLH<BlendStackEntry, 2, ArrayConstPolicy<0, 8, true> > BlendModeStack;
        };

        // src: PC_PDB_2019 0x1423341b0
        void HAL::PushBlendMode(BlendPrimitive* prim)
        {
            if (!checkState(HS_InDisplay, __FUNCTION__))
                return;

            BlendMode mode = prim->GetBlendMode();
            BlendStackEntry e = {prim};
            BlendModeStack.PushBack(e);
            applyBlendMode(mode, false, (HALState & HS_InRenderTarget) != 0);
        }
    }
}
}   // namespace f4m_1423341b0
