// src/f4staging/f4blk_1421e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x1421e8050
namespace f4m_1421e8050 {
// src: PC_PDB_2019 0x1421e8050

namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Matrix3x4
        {
        public:
            Matrix3x4()
            {
                memset(this, 0, sizeof(*this));
            }

            static Matrix3x4 Scaling(T sX, T sY, T sZ)
            {
                Matrix3x4 m;
                m.M[0][0] = sX;
                m.M[1][1] = sY;
                m.M[2][2] = sZ;
                return m;
            }

            T M[3][4];
        };
    }
}

template class Scaleform::Render::Matrix3x4<float>;
}   // namespace f4m_1421e8050

// @f4 0x1421e80b0
namespace f4m_1421e80b0 {
// src: PC_PDB_2019 0x1421e80b0

namespace Scaleform {
namespace GFx {

extern __declspec(align(16)) const float DAT_142c68f30[4];
extern __declspec(align(16)) const float DAT_142c4c7e0[4];
extern const double DAT_142c68008;
extern __declspec(align(16)) const double DAT_142eb43a0[2];

struct ForeignState {
    char pad[0x2f80];
    unsigned int packedFlags;
};

struct MovieHandle {
    char pad[0x10];
    ForeignState* state;
};

inline bool allowsAnimMoves(const ForeignState* state)
{
    unsigned char shifted = static_cast<unsigned char>(state->packedFlags >> 13);
    return (shifted & 1) != 0;
}

class DisplayObjectBase {
public:
    struct GeomDataType {
        void* source;
        double left;
        double top;
        double depth;
        __m128 matrix;
        __m128 color;
        __m128d bounds;
        __m128 padding;
    };

    virtual void baseVirtual() = 0;

    GeomDataType& GetGeomData(GeomDataType& data) const;
    void SetGeomData(const GeomDataType& data);

    char pad0[0x18];
    MovieHandle* movie;
    char pad1[0x28];
    void* nameHandle;
    char pad2[0x18];
};

class DisplayObject : public DisplayObjectBase {
public:
    virtual void SetAcceptAnimMoves(bool accept);

    char pad0[0x18];
    unsigned short flags;
    char pad1[6];
};

class DispatchObject {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void releaseHandle(void* handle) = 0;
};

extern DispatchObject* DAT_146577eb0;

void DisplayObject::SetAcceptAnimMoves(bool accept)
{
    if (this->nameHandle == 0) {
        GeomDataType data;
        __m128 m = _mm_load_ps(DAT_142c68f30);
        __m128 c = _mm_load_ps(DAT_142c4c7e0);
        data.source = 0;
        data.matrix = m;
        data.color = c;
        double v = DAT_142c68008;
        data.top = v;
        data.left = v;
        c = _mm_setzero_ps();
        _mm_store_sd(&data.depth, _mm_castps_pd(c));
        __m128d b = _mm_load_pd(DAT_142eb43a0);
        data.padding = c;
        data.bounds = b;
        SetGeomData(GetGeomData(data));
    }

    if (accept)
        this->flags |= 8;
    else
        this->flags &= static_cast<unsigned short>(~8);

    if (allowsAnimMoves(this->movie->state))
        this->flags |= 0x10;
    else
        this->flags &= static_cast<unsigned short>(~0x10);

    if (allowsAnimMoves(this->movie->state) && accept) {
        DAT_146577eb0->releaseHandle(this->nameHandle);
        this->nameHandle = 0;
    }
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421e80b0

// @f4 0x1421e81c0
namespace f4m_1421e81c0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421e81c0() {
}
}   // namespace f4m_1421e81c0

// @f4 0x1421e81d0
namespace f4m_1421e81d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx {

struct DisplayObject
{
    uint8_t unknown000[0x88];
    uint16_t Flags;
};

void FUN_1421e81d0(DisplayObject* const object, bool v)
{
    if (v)
        object->Flags |= 8;
    else
        object->Flags &= 0xfff7;
}

} }
}   // namespace f4m_1421e81d0

// @f4 0x1421e81f0
namespace f4m_1421e81f0 {
namespace Scaleform {
namespace Render {
class Cxform {
public:
    __declspec(align(16)) float M[2][4];
};

namespace ContextImpl {
class EntryData {
public:
    virtual ~EntryData();
    unsigned short type, flags;
};
class Entry {
protected:
    EntryData* getWritableData(unsigned change);
public:
    Entry* prev;
    Entry* next;
    void* native;
    void* renderer;
    Entry* parent;
    Entry* propagatePrev;
    Entry* propagateNext;
};
struct EntryPage;
struct SnapshotPage {
    SnapshotPage* prev;
    SnapshotPage* next;
    EntryPage* entryPage;
    SnapshotPage* olderSnapshotPage;
    SnapshotPage* newerSnapshotPage;
    EntryData* data[72];
};
struct EntryPage {
    EntryPage* prev;
    EntryPage* next;
    unsigned useCount;
    void* snapshot;
    SnapshotPage* snapshotPage;
    SnapshotPage* displaySnapshotPage;
    SnapshotPage* tempPage;
    Entry entries[72];
};
}
class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        unsigned char transformState[0x40];
        Cxform cxform;
    };
    const Cxform& GetCxform() const {
        using namespace ContextImpl;
        const EntryPage* page = reinterpret_cast<const EntryPage*>(
            reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
        unsigned index = static_cast<unsigned>(static_cast<const Entry*>(this) - page->entries);
        return static_cast<const NodeData*>(page->snapshotPage->data[index])->cxform;
    }
    void SetCxform(const Cxform& cx) {
        memcpy(&static_cast<NodeData*>(getWritableData(2))->cxform, &cx, sizeof(cx));
    }
};
}
namespace GFx {
class DisplayObjectBase {
public:
    struct Methods {
        void* beforeSetAcceptAnimMoves[53];
        void (DisplayObjectBase::*SetAcceptAnimMoves)(bool);
    };
    const Methods* methods;
    int refCount;
    void* weakProxy;
    void* logVTable;
    void* pASRoot;
    unsigned Id;
    int Depth;
    unsigned CreateFrame;
    DisplayObjectBase* pParent;
    float LastHitTestX, LastHitTestY;
    Render::TreeNode* pRenNode;

    Render::TreeNode* GetRenderNode() const;
    void SetAlpha(double alpha);
};

union DoubleBits { double number; uint64_t bits; };
static inline bool IsNaN(double value)
{
    DoubleBits rep = { value };
    const uint64_t exponent = 0x7ff0000000000000ULL & rep.bits;
    const uint64_t fraction = rep.bits & 0xfffffffffffffULL;
    if (0x7ff0000000000000ULL == exponent)
        return fraction != 0;
    return false;
}
}
}
extern const Scaleform::Render::Cxform DAT_14386c780;

// src: PC_PDB_2019 0x1421e81f0
void Scaleform::GFx::DisplayObjectBase::SetAlpha(double alpha)
{
    if (IsNaN(alpha))
        return;
    Render::Cxform cx = pRenNode ? pRenNode->GetCxform() : DAT_14386c780;
    cx.M[0][3] = static_cast<float>(alpha / 100.0);
    GetRenderNode()->SetCxform(cx);
    (this->*methods->SetAcceptAnimMoves)(false);
}
}   // namespace f4m_1421e81f0

// @f4 0x1421e82e0
namespace f4m_1421e82e0 {
extern void FUN_1421cee20(uint64_t, uint32_t);
extern uint64_t FUN_1421e6400(void);

void FUN_1421e82e0(int64_t argument1,int argument2)
{
  uint8_t value1;
  uint64_t value2;

  value1 = (uint8_t)argument2;
  if (argument2 == 1) {
    argument2 = 0;
  }
  value2 = FUN_1421e6400();
  FUN_1421cee20((uint64_t)(value2), (uint32_t)(argument2));
  *(uint8_t *)(argument1 + 0x6c) = value1;
  return;
}
}   // namespace f4m_1421e82e0

// @f4 0x1421e8440
namespace f4m_1421e8440 {
namespace Scaleform { namespace Render
{
    class __declspec(align(16)) Cxform
    {
    public:
        float M[2][4];
    };

    namespace ContextImpl
    {
        class EntryData
        {
        };

        class Entry
        {
        public:
            template<class D>
            D* GetWritableData(unsigned changeBits)
            {
                return static_cast<D*>(getWritableData(changeBits));
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
        };
    }

    enum ChangeBits
    {
        Change_CxForm = 0x2
    };

    class TreeNode : public ContextImpl::Entry
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
                uint64_t unk00;
                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
                uint64_t unk40;
                uint64_t unk48;
                Cxform   Cx;
        };

        void SetCxform(const Cxform& cx)
        {
            NodeData* data = GetWritableData<NodeData>(Change_CxForm);
            data->Cx = cx;
        }
    };
} }

namespace Scaleform { namespace GFx
{
    class DisplayObjectBase
    {
    public:
        Render::TreeNode* GetRenderNode() const;

        void SetCxform(const Render::Cxform& cx);
    };

    // src: PC_PDB_2019 0x1421e8440
    void DisplayObjectBase::SetCxform(const Render::Cxform& cx)
    {
        GetRenderNode()->SetCxform(cx);
    }
} }
}   // namespace f4m_1421e8440

// @f4 0x1421e8470
namespace f4m_1421e8470 {
namespace Scaleform { namespace Render
{
    class __declspec(align(16)) Cxform
    {
    public:
        float M[2][4];
    };

    namespace ContextImpl
    {
        class EntryData
        {
        };

        class Entry
        {
        public:
            template<class D>
            D* GetWritableData(unsigned changeBits)
            {
                return static_cast<D*>(getWritableData(changeBits));
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
        };
    }

    enum ChangeBits
    {
        Change_CxForm = 0x2
    };

    class TreeNode : public ContextImpl::Entry
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
                uint64_t unk00;
                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
                uint64_t unk30;
                uint64_t unk38;
                uint64_t unk40;
                uint64_t unk48;
                Cxform   Cx;
        };

        void SetCxform(const Cxform& cx);
    };

    // src: PC_PDB_2019 0x1421e8470
    void TreeNode::SetCxform(const Cxform& cx)
    {
        NodeData* data = GetWritableData<NodeData>(Change_CxForm);
        data->Cx = cx;
    }
} }
}   // namespace f4m_1421e8470

// @f4 0x1421e84a0
namespace f4m_1421e84a0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421e84a0() {
}
}   // namespace f4m_1421e84a0

// @f4 0x1421e84b0
namespace f4m_1421e84b0 {
// src: PC_PDB_2019 0x1421e84b0

struct AllocInfo
{
    unsigned int StatId;
};

struct MemoryHeap
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void* AllocAutoHeap(const void* p, uint64_t size, const AllocInfo* info) = 0;
};

extern MemoryHeap* DAT_146577eb0;

struct PerspectiveDataType
{
    double FovDeg;
    char rest[0x48];
};

PerspectiveDataType* FUN_1421e3d90(PerspectiveDataType* self);

static inline bool IsNaN(double v)
{
    union { double d; uint64_t i; } bits;
    bits.d = v;
    return (bits.i & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (bits.i & 0x000FFFFFFFFFFFFFULL) != 0;
}

static inline bool IsNEGATIVE_INFINITY(double v)
{
    return *reinterpret_cast<uint64_t*>(&v) == 0xFFF0000000000000ULL;
}

static inline bool IsPOSITIVE_INFINITY(double v)
{
    return *reinterpret_cast<uint64_t*>(&v) == 0x7FF0000000000000ULL;
}

struct DisplayObjectBase
{
    char unknown00[0x58];
    PerspectiveDataType* pPerspectiveData;

    void FUN_1421ec7f0();
    void FUN_1421e84b0(double fovdeg);
};

void DisplayObjectBase::FUN_1421e84b0(double fovdeg)
{
    if (IsNaN(fovdeg))
        return;
    if (IsNEGATIVE_INFINITY(fovdeg) || IsPOSITIVE_INFINITY(fovdeg))
        fovdeg = 0;
    if (!pPerspectiveData)
    {
        AllocInfo info = { 322 };
        void* memory = DAT_146577eb0->AllocAutoHeap(this, sizeof(PerspectiveDataType), &info);
        pPerspectiveData = memory ? FUN_1421e3d90(static_cast<PerspectiveDataType*>(memory)) : 0;
    }
    if (pPerspectiveData->FovDeg != fovdeg)
    {
        pPerspectiveData->FovDeg = fovdeg;
        FUN_1421ec7f0();
    }
}
}   // namespace f4m_1421e84b0

// @f4 0x1421e8580
namespace f4m_1421e8580 {
void* FUN_1421cef00(void*, void*);
void* FUN_1421e6400(void*);

void FUN_1421e8580(void* apArg1, void* apArg2)
{
    void* result = FUN_1421e6400(apArg1);
    if (result != 0)
    {
        void* result2 = FUN_1421e6400(apArg1);
        FUN_1421cef00(result2, apArg2);
    }
}
}   // namespace f4m_1421e8580

// @f4 0x1421e85c0
namespace f4m_1421e85c0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo {
    unsigned StatId;
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory {
public:
    static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
};

namespace GFx {

union DoubleBits { double d; unsigned long long i; };
static inline bool IsNaN(double v)
{
    DoubleBits u; u.d = v;
    return (u.i & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.i & 0xfffffffffffffULL) != 0;
}
static inline bool IsNegInf(double v) { DoubleBits u; u.d = v; return u.i == 0xfff0000000000000ULL; }
static inline bool IsPosInf(double v) { DoubleBits u; u.d = v; return u.i == 0x7ff0000000000000ULL; }

class DisplayObjectBase
{
public:
    struct PerspectiveDataType
    {
        PerspectiveDataType() throw();
        char pad00[8];
        double FocalLength;     // 0x08
        char pad10[0x50 - 0x10];
    };

    virtual void SetFocalLength(double focalLength);
    virtual void UpdateViewAndPerspective();

    char pad08[0x58 - 0x8];
    PerspectiveDataType* pPerspectiveData;     // 0x58
};

// src: PC_PDB_2019 0x1421e85c0
void DisplayObjectBase::SetFocalLength(double focalLength)
{
    if (IsNaN(focalLength))
        return;
    if (IsNegInf(focalLength) || IsPosInf(focalLength))
        focalLength = 0.0;
    if (!pPerspectiveData)
    {
        PerspectiveDataType* pData = static_cast<PerspectiveDataType*>(Memory::AllocAutoHeap(this, 0x50, AllocInfo(0x142)));
        if (pData)
            pData = new (pData) PerspectiveDataType;
        pPerspectiveData = pData;
    }
    if (pPerspectiveData->FocalLength != focalLength)
    {
        pPerspectiveData->FocalLength = focalLength;
        DisplayObjectBase::UpdateViewAndPerspective();
    }
}

}}
}   // namespace f4m_1421e85c0

// @f4 0x1421e8690
namespace f4m_1421e8690 {
// src: PC_PDB_2019 0x1421e8690 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    class MemAddressStub;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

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
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    template <int> class NewOverrideBase;

    // src: PDB 1.10.155 (operator new and delete by address)
    template <>
    class NewOverrideBase<322>
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            AllocInfo info(322, 0, 0);
            return DAT_146577eb0->AllocAutoHeap(address, size, &info);
        }

        static void operator delete(void* memory, MemAddressStub* address)
        {
            DAT_146577eb0->Free(memory);
        }
    };

    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        // src: PDB 1.10.155 (base, copy, assignment, SetMatrix)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }

            const Matrix2x4& operator=(const Matrix2x4& other)
            {
                SetMatrix(other);
                return *this;
            }

            // element by element, both rows
            void SetMatrix(const Matrix2x4& other)
            {
                for (int row = 0; row < 2; ++row)
                {
                    this->M[row][0] = other.M[row][0];
                    this->M[row][1] = other.M[row][1];
                    this->M[row][2] = other.M[row][2];
                    this->M[row][3] = other.M[row][3];
                }
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, GeomDataType, SetGeomData)
        class DisplayObjectBase
        {
        public:
            // src: PDB 1.10.155 (base, members)
            struct GeomDataType : public NewOverrideBase<322>
            {
                int X;
                int Y;
                double XScale;
                double YScale;
                double Rotation;
                Render::Matrix2x4<float> OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            void SetGeomData(const GeomDataType& gd);

            uint8_t unknown000[0x50];
            GeomDataType* pGeomData;
        };

        void DisplayObjectBase::SetGeomData(const GeomDataType& gd)
        {
            // the first call makes the record in this object's heap; later calls overwrite it
            if (pGeomData)
            {
                *pGeomData = gd;
            }
            else
            {
                pGeomData = new (reinterpret_cast<MemAddressStub*>(this)) GeomDataType(gd);
            }
        }
    }
}
}   // namespace f4m_1421e8690

// @f4 0x1421e8e70
namespace f4m_1421e8e70 {
// src: PC_PDB_2019 0x1421e8e70
// Scaleform::GFx::DisplayObject::SetMask -- attach pmaskSprite as this object's mask, or
// detach the current mask when pmaskSprite is null.

namespace Scaleform {

// The non-thread-safe reference-counted core of the display tree.
class RefCountNTSImpl {
public:
    void AddRef() const { ++RefCount; }
    void Release() const;                       // ?Release@RefCountNTSImpl@Scaleform@@QEBAXXZ
protected:
    void* pVTable;                              // 0x00
    mutable unsigned int RefCount;              // 0x08
    unsigned int m_pad0c;
};

namespace Render {

// A node of the render tree: a counted object.
class ContextImpl {
public:
    class Entry {
    public:
        void AddRef() { ++RefCount; }
        void Release() { if (--RefCount == 0) destroyHelper(); }
    protected:
        void destroyHelper();                    // ?destroyHelper@Entry@ContextImpl@Render@Scaleform@@IEAAXXZ
        void* pVTable;                          // 0x00
        size_t RefCount;                        // 0x08
    };
};

class TreeNode : public ContextImpl::Entry {
public:
    void SetMaskNode(TreeNode* pnode);           // ?SetMaskNode@TreeNode@Render@Scaleform@@QEAAXPEAV123@@Z
};

template <class T> class Rect { public: T x1, y1, x2, y2; };

}  // namespace Render

// A counted handle to a render-tree node; the node is released when the handle goes away.
template <class T> class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(const Ptr<T>& src) : pObject(src.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<T>& operator=(const Ptr<T>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GFx {

class DisplayObject;
class DisplayObjectBase;

// The DisplayObjectBase vtable slot consulted by SetMask.
struct DisplayObjectBaseVTable {
    void* slots[0x270 / 8];
    bool (*IsUsedAsMask)(const DisplayObjectBase* pThis);
};

class DisplayObjectBase : public Scaleform::RefCountNTSImpl {
public:
    Render::TreeNode* GetRenderNode() const;     // ?GetRenderNode@DisplayObjectBase@GFx@Scaleform@@QEBAPEAVTreeNode@Render@3@XZ
    bool IsUsedAsMask() const
    {
        return ((const DisplayObjectBaseVTable*) pVTable)->IsUsedAsMask(this);
    }
protected:
    Scaleform::Ptr<Render::TreeNode> SetIndirectTransform(Render::TreeNode* pnode);
    void RemoveIndirectTransform();              // ?RemoveIndirectTransform@DisplayObjectBase@GFx@Scaleform@@IEAAXXZ
    char m_pad10[0x60];
};

class DisplayObject : public DisplayObjectBase {
public:
    void SetMask(DisplayObject* pmaskSprite) throw();
    void SetMaskOwner(DisplayObject* powner);    // ?SetMaskOwner@DisplayObject@GFx@Scaleform@@QEAAXPEAV123@@Z
    DisplayObject* GetMaskOwner() const
    {
        if (pMaskOwner && IsUsedAsMask())
            return pMaskOwner;
        return 0;
    }
    void SetScrollRect(const Render::Rect<double>* prect);
protected:
    void ResetClipDepth();                       // ?ResetClipDepth@DisplayObject@GFx@Scaleform@@IEAAXXZ
public:
    void* pNameHandle;                           // 0x70
    union {
        DisplayObject* pMaskCharacter;           // 0x78
        DisplayObject* pMaskOwner;
    };
    void* pScrollRect;                           // 0x80
    unsigned short Flags;                        // 0x88
    unsigned short m_pad8a;
    int m_pad8c;
};

void DisplayObject::SetMask(DisplayObject* pmaskSprite) throw()
{
    Render::TreeNode* pnodePtr = GetRenderNode();
    if (pnodePtr) pnodePtr->AddRef();
    Scaleform::Ptr<Render::TreeNode> pnode;
    pnode.pObject = pnodePtr;

    ResetClipDepth();

    if (pmaskSprite)
    {
        if (pScrollRect)
            SetScrollRect(0);
        pmaskSprite->ResetClipDepth();
    }

    // Take the mask that is in place off this object.
    if (pMaskCharacter && !IsUsedAsMask())
    {
        DisplayObject* pmask = pMaskCharacter;
        if (pmask)
        {
            if (pmask->pMaskCharacter && !pmask->IsUsedAsMask() && pmask->pMaskCharacter)
                pmask->SetMask(0);

            pmask->Flags &= 0xfffb;
            pmask->pMaskOwner = 0;
            pnode->SetMaskNode(0);
            pmask->RemoveIndirectTransform();
        }
    }

    if (pMaskCharacter && IsUsedAsMask() && pMaskCharacter)
        pMaskCharacter->SetMask(0);

    if (pmaskSprite && pmaskSprite->GetMaskOwner())
        pmaskSprite->GetMaskOwner()->SetMask(0);

    if (pMaskCharacter && !IsUsedAsMask())
        pMaskCharacter->Release();

    Scaleform::Ptr<Render::TreeNode> pmaskNode;
    if (pmaskSprite)
        pmaskNode = pmaskSprite->SetIndirectTransform(pnode);

    pnode->SetMaskNode(pmaskNode);
    Flags &= 0xfffb;

    if (pmaskNode)
    {
        pMaskCharacter = pmaskSprite;
        if (pmaskSprite)
        {
            pmaskSprite->AddRef();
            pmaskSprite->SetMaskOwner(this);
        }
    }
    else
        pMaskCharacter = 0;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421e8e70
