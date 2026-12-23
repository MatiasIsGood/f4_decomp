// src/f4staging/f4blk_1421d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d52f0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421d52f0 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::MorphShapeData vftable
extern const void* const DAT_142ec97e8[];
// Render::ShapeDataFloatTempl<ArrayLH_POD<UByte> > vftable
extern const void* const DAT_142ec9790[];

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

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        struct FillStyleType;
        struct StrokeStyleType;

        class SF_NOVTABLE ShapeDataInterface : public RefCountBaseStatImpl<RefCountVImpl, 71>
        {
        };

        // The game's ShapeDataFloatTempl vftable (DAT_142ec9790) has no symbol-map name,
        // so its ctor stores it by hand.
        template <class ContainerType>
        class SF_NOVTABLE ShapeDataFloatTempl : public ShapeDataInterface
        {
        public:
            enum DataStatus
            {
                Status_Clear
            };

            ShapeDataFloatTempl(ContainerType* data)
                : Status((*reinterpret_cast<const void* const**>(this) = DAT_142ec9790, Status_Clear)), Data(data), StartingPos(0), StartX(0), StartY(0), LastX(0), LastY(0) {}

            DataStatus Status;
            ArrayLH<FillStyleType, 2, ArrayDefaultPolicy> Fills;
            ArrayLH<StrokeStyleType, 2, ArrayDefaultPolicy> Strokes;
            ContainerType* Data;
            unsigned StartingPos;
            float StartX;
            float StartY;
            float LastX;
            float LastY;
        };

        // The game's MorphShapeData vftable (DAT_142ec97e8) has no symbol-map name,
        // so the ctor stores it by hand.
        struct SF_NOVTABLE MorphShapeData : public RefCountBase<MorphShapeData, 71>
        {
            MorphShapeData(ShapeDataInterface* morphTo);

            Ptr<ShapeDataInterface> pMorphTo;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container1;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container2;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData1;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData2;
        };

        // src: PC_PDB_2019 0x1421d52f0
        MorphShapeData::MorphShapeData(ShapeDataInterface* morphTo)
            : pMorphTo((*reinterpret_cast<const void* const**>(this) = DAT_142ec97e8, morphTo)), ShapeData1(&Container1), ShapeData2(&Container2)
        {
        }
    }
}
}   // namespace f4m_1421d52f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421d5420
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421d5420 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::MeshProvider_KeySupport vftables (RefCountBase part, MeshProvider part)
extern const void* const DAT_142ec96e0[];
extern const void* const DAT_142ec96f0[];
// Render::ShapeMeshProvider vftables (RefCountBase part, MeshProvider part)
extern const void* const DAT_142ec97f0[];
extern const void* const DAT_142ec9800[];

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
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() { this->Value = 0; }
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD() : Data(0), Size(0) {}
        // stand-in: an empty copy, so the ShapeMeshProvider ctor can store its vftables before DrawLayers
        ArrayLH_POD(const ArrayLH_POD&) : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        class MeshKeySet;

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        class MeshProvider_KeySupport;
    }

    // The MeshProvider_KeySupport vftables (no symbol-map names) are stored by hand right after the
    // refcount base is built, where the compiler would store the real ones.
    template <>
    inline RefCountBase<Render::MeshProvider_KeySupport, 71>::RefCountBase();

    namespace Render
    {
        class SF_NOVTABLE MeshProvider_KeySupport : public RefCountBase<MeshProvider_KeySupport, 71>, public MeshProvider
        {
        public:
            MeshProvider_KeySupport() : pDelegate(0) {}

            AtomicPtr<MeshKeySet> hKeySet;
            void* pDelegate;
        };
    }

    template <>
    inline RefCountBase<Render::MeshProvider_KeySupport, 71>::RefCountBase()
    {
        Render::MeshProvider_KeySupport* self = static_cast<Render::MeshProvider_KeySupport*>(this);
        *reinterpret_cast<const void* const**>(static_cast<RefCountBase<Render::MeshProvider_KeySupport, 71>*>(self)) = DAT_142ec96e0;
        *reinterpret_cast<const void* const**>(static_cast<Render::MeshProvider*>(self)) = DAT_142ec96f0;
    }

    namespace Render
    {
        class ShapeDataInterface : public RefCountVImpl
        {
        };

        // stand-in with the PDB size (104 bytes)
        template <class C>
        class ShapeDataFloatTempl
        {
        public:
            UPInt unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60;
        };

        class MorphShapeData : public RefCountVImpl
        {
        public:
            MorphShapeData(ShapeDataInterface* shape);

            static void* operator new(UPInt size, const void* paddr) { return DAT_146577eb0->AllocAutoHeap(paddr, size, AllocInfo(71)); }
            static void operator delete(void* p, const void* paddr);

            Ptr<ShapeDataInterface> pMorphTo;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container1;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container2;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData1;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData2;
        };

        // The game's ShapeMeshProvider vftables (DAT_142ec97f0 / DAT_142ec9800) have no symbol-map
        // names, so the ctor stores them by hand.
        class SF_NOVTABLE ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            struct DrawLayerType;

            ShapeMeshProvider(ShapeDataInterface* shape, ShapeDataInterface* shapeMorph);

        private:
            void createMorphData();
            void acquireShapeData();

        public:
            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned int, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            Rect<float> IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // src: PC_PDB_2019 0x1421d5420
        ShapeMeshProvider::ShapeMeshProvider(ShapeDataInterface* shape, ShapeDataInterface* shapeMorph)
            : DrawLayers((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<MeshProvider_KeySupport, 71>*>(this)) = DAT_142ec97f0,
                          *reinterpret_cast<const void* const**>(static_cast<MeshProvider*>(this)) = DAT_142ec9800,
                          ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy>())),
              pShapeData(shape), GradientMorph(false), Strokes(false)
        {
            if (shapeMorph)
            {
                pMorphData = *new (this) MorphShapeData(shapeMorph);
                createMorphData();
            }
            acquireShapeData();
        }
    }
}
}   // namespace f4m_1421d5420
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1421d5ab0
namespace f4m_1421d5ab0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class RefCountVImpl {
public:
    void Release();
};

template<typename T>
struct Ptr {
    T* pObject;
    ~Ptr() {
        if (pObject) pObject->Release();
    }
};

struct ArrayDefaultPolicy {};

template<typename T, int Stat>
struct AllocatorLH {};

template<typename T, typename Alloc, typename Policy>
struct ArrayDataBase {
    char pad[0x18];
    ~ArrayDataBase();
};

struct RawBuf {
    void* Data;
    char pad08[0x10];
    ~RawBuf() {
        DAT_146577eb0->Free(Data);
    }
};

struct BaseObj {
    char pad[0x10];
    ~BaseObj();
};

void FUN_14210ead0(BaseObj* p);
inline BaseObj::~BaseObj() { FUN_14210ead0(this); }

namespace Render {
struct FillStyleType {};
struct StrokeStyleType {};

struct ShapeStyles {
    BaseObj Base;
    char pad10[8];
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> Fills;
    ArrayDataBase<StrokeStyleType, AllocatorLH<StrokeStyleType, 2>, ArrayDefaultPolicy> Strokes;
};

struct MorphShapeData : public BaseObj {
    Ptr<RefCountVImpl> pRef;
    RawBuf Buf1;
    RawBuf Buf2;
    ShapeStyles StylesA;
    char pad90[0x20];
    ShapeStyles StylesB;

    ~MorphShapeData();
};

MorphShapeData::~MorphShapeData() {
}

}
}
}   // namespace f4m_1421d5ab0
