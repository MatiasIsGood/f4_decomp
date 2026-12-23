// src/f4staging/f4blk_142390000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423982c0
namespace f4m_1423982c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveBundle.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x1423982c0
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned long       UInt32;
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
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
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
     virtual ~RefCountNTSImplCore();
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
template <class T>
class Size
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
    template<>
    class Matrix4x4Data<float>
    {
    public:
        static const unsigned Rows = 4;
        __declspec(align(16)) float M[Rows][4];
    };
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    Matrix4x4()                              { SetIdentity(); }
    Matrix4x4(const T pVals[4][4])           { Set(&pVals[0][0], 16);  }
    void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }
};
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
typedef Matrix4x4Ref<float> Matrix4FRef;
}}
namespace Scaleform { namespace Render {
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual ~Interface() ;
    };
};
class ProjectionMatrix3DPrimitive : public RefCountBase<ProjectionMatrix3DPrimitive, StatRender_RenderPipeline_Mem>,
    public RenderQueueItem::Interface
{
public:
    ProjectionMatrix3DPrimitive() : bHasProjectionMatrix(false) { }
    void            SetProjectionMatrix3D(const Matrix4F &projMat)
    {
        ProjectionMatrix = projMat;
        bHasProjectionMatrix = true;
    }
private:
    Matrix4F        ProjectionMatrix;
    bool            bHasProjectionMatrix;
};
}}
namespace Scaleform { namespace Render {
class BundleEntry;
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
protected:
    ArrayLH<BundleEntry*> Entries;
    BundleEntry *pTop;
    bool  NeedUpdate;
public:
    unsigned FrameId;
    Bundle(BundleEntry* top) : NeedUpdate(true)
    {
        FrameId =0;
        UpdateChain(top);
        NeedUpdate = true;
    }
    void UpdateChain(BundleEntry *newTop);
};
}}
namespace Scaleform { namespace Render {
class ProjectionMatrix3DBundle : public Bundle
{
public:
    ProjectionMatrix3DPrimitive Prim;
    ProjectionMatrix3DBundle(Matrix4FRef *projMat);
};
}}
namespace Scaleform { namespace Render {
ProjectionMatrix3DBundle::ProjectionMatrix3DBundle(Matrix4FRef *ppm)
: Bundle(0), Prim()
{
    if (ppm)
        Prim.SetProjectionMatrix3D(ppm->M);
}
}}
}   // namespace f4m_1423982c0

// @f4 0x142398960
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142398960 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::Bundle, Render::UserDataBundle vftables
extern const void* const DAT_142f00910[];
extern const void* const DAT_142f00a48[];
// Render::UserDataPrimitive vftables (RefCountBase part, RenderQueueItem::Interface part)
extern const void* const DAT_142f00880[];
extern const void* const DAT_142f00888[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    class RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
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

    template <class C, int StatType>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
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

    namespace Render
    {
        class BundleEntry;

        struct UserDataState
        {
            struct Data : public RefCountVImpl
            {
            };
        };

        struct RenderQueueItem
        {
            class Interface
            {
            public:
                virtual ~Interface();
            };
        };

        class Bundle;
    }

    // The Bundle vftable (DAT_142f00910, no symbol-map name) is stored by hand right after the
    // refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBaseNTS<Render::Bundle, 67>::RefCountBaseNTS()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142f00910;
    }

    namespace Render
    {
        // The game's Bundle vftable (DAT_142f00910) has no symbol-map name, so its ctor stores it by hand.
        class SF_NOVTABLE Bundle : public RefCountBaseNTS<Bundle, 67>
        {
        public:
            Bundle(BundleEntry* top) : NeedUpdate(true), FrameId(0)
            {
                UpdateChain(top);
                NeedUpdate = true;
            }

            void UpdateChain(BundleEntry* pentry);

            ArrayLH<BundleEntry*, 2, ArrayDefaultPolicy> Entries;
            BundleEntry* pTop;
            bool NeedUpdate;
            unsigned int FrameId;
        };

        // The game's UserDataPrimitive vftables (DAT_142f00880 / DAT_142f00888) have no
        // symbol-map names, so its ctor stores them by hand.
        class SF_NOVTABLE UserDataPrimitive : public RefCountBase<UserDataPrimitive, 67>, public RenderQueueItem::Interface
        {
        public:
            UserDataPrimitive(UserDataState::Data* data)
                : pData((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<UserDataPrimitive, 67>*>(this)) = DAT_142f00880,
                         *reinterpret_cast<const void* const**>(static_cast<RenderQueueItem::Interface*>(this)) = DAT_142f00888, data))
            {
            }

            Ptr<UserDataState::Data> pData;
        };

        // The game's UserDataBundle vftable (DAT_142f00a48) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE UserDataBundle : public Bundle
        {
        public:
            UserDataBundle(UserDataState::Data* data);

            UserDataPrimitive Prim;
        };

        // src: PC_PDB_2019 0x142398960
        UserDataBundle::UserDataBundle(UserDataState::Data* data) : Bundle(0), Prim((*reinterpret_cast<const void* const**>(this) = DAT_142f00a48, data))
        {
        }
    }
}
}   // namespace f4m_142398960
#pragma pop_macro("SF_NOVTABLE")
