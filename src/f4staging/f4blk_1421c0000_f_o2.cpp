// src/f4staging/f4blk_1421c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>

// @f4 0x1421cf000
namespace f4m_1421cf000 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x34];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

extern unsigned char DAT_146591af0[];
extern unsigned char DAT_146591b00[];
void FUN_142141140(void*);
Object2* FUN_142141880(void*, int);
Object3* FUN_1421cb880(void*, int);
void* FUN_1421cb9e0(void*, int);
void* FUN_1421cbb90(void*, void*, void*);

void FUN_1421cf000(Object5* apArg1, Object* apArg2)
{
    Object2* result = (Object2*)(FUN_142141880(apArg1, 0x40000));
    if (apArg2 != 0)
    {
        Object2* result2 = (Object2*)(FUN_142141880(apArg2, 0x80));
        apArg2->m20 = apArg1;
        result2->ma |= 0x20;
        FUN_1421cbb90(&result2->m40, DAT_146591b00, apArg1);
        result->ma |= 0x10;
        FUN_1421cbb90(&result->m40, DAT_146591af0, apArg2);
    }
    else
    {
        Object3* result5 = (Object3*)(FUN_1421cb880(&result->m40, 4));
        if (result5 != 0)
        {
            Object2* result6 = (Object2*)(FUN_142141880(result5->m8, 0x80));
            result5->m8->m20 = 0;
            result6->ma &= 0xffdf;
            FUN_1421cb9e0(&result6->m40, 9);
            FUN_1421cb9e0(&result->m40, 4);
            result->ma &= 0xffef;
        }
    }
    if (apArg1->m28 == 0)
    {
        FUN_142141140(apArg1);
        return;
    }
}
}   // namespace f4m_1421cf000

// @f4 0x1421cf160
namespace f4m_1421cf160 {
// src: PC_PDB_2019 0x1421cf160 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (base, Set, assignment)
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            void Set(const T* values, int count) { memcpy(this->M, values, count * sizeof(T)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }
        };

        class TreeCacheNode;

        namespace ContextImpl
        {
            struct EntryPage;

            // src: PDB 1.10.155 (slot 0, members)
            class EntryData
            {
            public:
                virtual ~EntryData();

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (members, nested type, helpers)
            class Entry
            {
            public:
                struct PropagateNode : public ListNode<PropagateNode>
                {
                    bool IsAdded() const { return pPrev != 0; }
                };

                uint8_t unknown000[0x10];
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                PropagateNode PNode;

            protected:
                void addToPropagateImpl();
                EntryData* getWritableData(unsigned int changeBits);
                inline const EntryData* GetReadOnlyDataBase() const;

            public:
                void AddToPropagate()
                {
                    if (!PNode.IsAdded())
                    {
                        addToPropagateImpl();
                    }
                }
                Entry* GetParent() const { return pParent; }
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                unsigned int UseCount;
                void* pSnapshot;
                struct SnapshotPage* pSnapshotPage;
                struct SnapshotPage* pDisplaySnapshotPage;
                struct SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (base, members)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    // entries live in pages aligned to 4 KB
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)0xfff);
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }

                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetReadOnlyDataBase() const
            {
                return EntryRef(this).GetData();
            }
        }

        // src: PDB 1.10.155 (base, nested data, helpers)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (base, members, Is3D, SetMatrix3D)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                bool Is3D() const { return (Flags & 0x200) != 0; }   // the node's 3D bit
                void SetMatrix3D(const Matrix3x4<float>& matrix)
                {
                    M34 = matrix;
                    Flags |= 0x200;
                }

                Matrix3x4<float> M34;
                uint8_t unknown040[0x50];
            };

            NodeData* GetWritableData(unsigned int changeBits) { return (NodeData*)Entry::getWritableData(changeBits); }
            const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
            TreeNode* GetParent() const { return static_cast<TreeNode*>(Entry::GetParent()); }
            bool Is3D() const { return GetReadOnlyData()->Is3D(); }

            void SetMatrix3D(const Matrix3x4<float>& m);
        };

        void TreeNode::SetMatrix3D(const Matrix3x4<float>& m)
        {
            // the matrix changes; a node that was 2D also reports the switch to 3D
            unsigned int flags = 0x1;
            if (!GetReadOnlyData()->Is3D())
            {
                flags |= 0x2000;
            }

            NodeData* data = GetWritableData(flags);
            data->SetMatrix3D(m);

            // mark every ancestor up to the first 3D one as having a 3D child
            if ((flags & 0x2000) && GetParent())
            {
                TreeNode* node = GetParent();
                do
                {
                    NodeData* parentData = node->GetWritableData(flags);
                    parentData->Flags |= 0x4000;
                    node->AddToPropagate();
                    node = node->GetParent();
                } while (node && !node->Is3D());
            }

            AddToPropagate();
        }
    }
}
}   // namespace f4m_1421cf160

// @f4 0x1421cf310
namespace f4m_1421cf310 {
namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4& operator=(const Matrix2x4& other)
            {
                for (int row = 0; row < 2; ++row)
                    for (int col = 0; col < 4; ++col)
                        this->M[row][col] = other.M[row][col];
                return *this;
            }
        };

        class ContextImpl
        {
        public:
            class EntryData
            {
            public:
                virtual ~EntryData();

                uint64_t unk08;
            };

            class Entry
            {
            protected:
                EntryData* getWritableData(unsigned int changeBits);
                void addToPropagateImpl();

            public:
                void AddToPropagate()
                {
                    if (!pPropagateNext)
                        addToPropagateImpl();
                }

                uint8_t unk00[0x28];
                Entry* pPropagateNext;  // +0x28
                uint64_t unk30;
            };
        };

        class TreeNode : public ContextImpl::Entry
        {
        public:
            enum { Change_Matrix = 1 };

            class NodeData : public ContextImpl::EntryData
            {
            public:
                Matrix2x4<float> M2D;  // +0x10
            };

            NodeData* GetWritableData(unsigned int changeBits) { return static_cast<NodeData*>(getWritableData(changeBits)); }
            void SetMatrix(const Matrix2x4<float>& m);
        };

        // src: PC_PDB_2019 0x1421cf310
        void TreeNode::SetMatrix(const Matrix2x4<float>& m)
        {
            NodeData* data = GetWritableData(Change_Matrix);
            data->M2D = m;
            AddToPropagate();
        }
    }
}
}   // namespace f4m_1421cf310

// @f4 0x1421cf380
namespace f4m_1421cf380 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct TreeNode;

struct Object
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x34];
    unsigned char m40; // +0x40
};

struct TreeNode
{
    void SetOrigScale9Parent(void* origParent);
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

extern unsigned char DAT_146591aa0[];
void* FUN_142141140(void*);
Object* FUN_142141880(void*, int);
void* FUN_1421cb9e0(void*, int);
void* FUN_1421cbb90(void*, void*, void*);

// src: PC_PDB_2019 0x1421cf380
void TreeNode::SetOrigScale9Parent(void* origParent)
{
    Object* result = (Object*)(FUN_142141880(this, 0x10000));
    if (origParent != 0)
    {
        FUN_1421cbb90(&result->m40, DAT_146591aa0, origParent);
        result->ma |= 0x2000;
    }
    else
    {
        FUN_1421cb9e0(&result->m40, 8);
        result->ma &= 0xdfff;
    }
    if (this->m28 == 0)
    {
        FUN_142141140(this);
    }
}
}   // namespace f4m_1421cf380

// @f4 0x1421cf410
namespace f4m_1421cf410 {
void FUN_142936d38(void* dst, int val, size_t count);   // memset
void FUN_14210ec90(void* object);                       // RefCountVImpl::Release
void* FUN_142141880(void* entry, unsigned changeMask);  // Entry::getWritableData
void FUN_1421cbb90(void* pstateBag, const void* pstateType, void* pdata);   // StateBag::SetStateVoid

extern const unsigned char DAT_142d274a0[];   // RefCountImplCore vftable
extern const unsigned char DAT_142ec9550[];   // Matrix4x4Ref<float> vftable
extern unsigned char DAT_146591ab0[];         // ProjectionMatrix3DState::InterfaceImpl

// src: PDB 1.10.155
struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}

    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
};

extern MemoryHeap* DAT_146577eb0;             // Scaleform::Memory::pGlobalHeap

class StateBag
{
    unsigned char Opaque[0x10];
};

// src: PDB 1.10.155
class EntryData
{
public:
    void* vftable;                 // +0x00
    unsigned short Type;           // +0x08
    unsigned short Flags;          // +0x0a
    unsigned char pad0c[0x34];     // +0x0c
    StateBag stateBag;             // +0x40
};

namespace Scaleform
{
namespace Render
{

template <class T>
class Matrix4x4
{
public:
    void SetIdentity();

    T M[4][4];
};

template <class T>
void Matrix4x4<T>::SetIdentity()
{
    FUN_142936d38(&M[0][0], 0, sizeof(M));
    M[0][0] = 1.0f;
    M[1][1] = 1.0f;
    M[2][2] = 1.0f;
    M[3][3] = 1.0f;
}

class RefCountImplCore
{
public:
    const void* volatile vftable; // +0x00
    volatile int RefCount;        // +0x08
};

template <class T>
class Matrix4x4Ref : public RefCountImplCore
{
public:
    Matrix4x4<T> Mat;             // +0x10
};

class TreeNode
{
public:
    void SetProjectionMatrix3D(const Matrix4x4<float>& mat3D);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421cf410
void Scaleform::Render::TreeNode::SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float>& mat3D)
{
    using namespace Scaleform::Render;

    EntryData* pdata = (EntryData*)FUN_142141880(this, 0x100000);
    AllocInfo allocInfo(2);
    Matrix4x4Ref<float>* pmat = (Matrix4x4Ref<float>*)DAT_146577eb0->AllocAutoHeap(
        this, sizeof(Matrix4x4Ref<float>), &allocInfo);
    if (pmat)
    {
        pmat->Mat.SetIdentity();
        pmat->vftable = DAT_142d274a0;
        pmat->RefCount = 1;
        pmat->vftable = DAT_142ec9550;
    }
    else
        pmat = 0;

    pmat->Mat = mat3D;
    FUN_1421cbb90(&pdata->stateBag, DAT_146591ab0, pmat);
    pdata->Flags |= 0x1000;
    FUN_14210ec90(pmat);
}
}   // namespace f4m_1421cf410

// @f4 0x1421cf7c0
namespace f4m_1421cf7c0 {
namespace Scaleform {

class RefCountImplCore {
protected:
    volatile int RefCount;
public:
    RefCountImplCore() : RefCount(1) {}
    __declspec(dllexport) virtual ~RefCountImplCore();
};

} // namespace Scaleform

namespace {

struct Allocator {
    virtual void* slot00() = 0;
    virtual void* slot01() = 0;
    virtual void* slot02() = 0;
    virtual void* slot03() = 0;
    virtual void* slot04() = 0;
    virtual void* slot05() = 0;
    virtual void* slot06() = 0;
    virtual void* slot07() = 0;
    virtual void* slot08() = 0;
    virtual void* slot09() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void* slot12() = 0;
    virtual void* slot13() = 0;
    virtual void* Alloc(void* owner, unsigned size, const int* tag) = 0;
};

struct StateObj {
    Scaleform::RefCountImplCore core;
    float Left;
    float Top;
    float Right;
    float Bottom;
};

struct StateBagStub {};

struct EntryDataStub {
    char pad[0x40];
    StateBagStub bag;
};

struct RectStub {
    float Left;
    float Top;
    float Right;
    float Bottom;
};

struct TreeNodeStub {
    void FUN_1421cf7c0(const RectStub& rect);
};

} // namespace

extern Allocator* DAT_146577eb0;
extern char DAT_146591a80[];
extern char DAT_142ec9530[];

extern void* FUN_142141880(void* self, unsigned id);
extern void FUN_1421cb9e0(void* bag, int type);
extern void FUN_1421cbb90(void* bag, void* iface, void* state);
extern void FUN_14210ec90(void* state);

// src: PC_PDB_2019 0x1421cf7c0
void TreeNodeStub::FUN_1421cf7c0(const RectStub& rect)
{
    EntryDataStub* data = (EntryDataStub*)FUN_142141880(this, 0x10000);
    if (rect.Right > rect.Left && rect.Bottom > rect.Top)
    {
        int tag = 0x47;
        void* mem = DAT_146577eb0->Alloc(this, 0x20, &tag);
        if (!mem)
            return;
        StateObj* state = (StateObj*)mem;
        new (&state->core) Scaleform::RefCountImplCore();
        *(void**)state = DAT_142ec9530;
        state->Left = 0.0f;
        state->Top = 0.0f;
        state->Right = 0.0f;
        state->Bottom = 0.0f;
        float bottom = rect.Bottom;
        float right = rect.Right;
        float top = rect.Top;
        state->Left = rect.Left;
        state->Top = top;
        state->Right = right;
        state->Bottom = bottom;
        FUN_1421cbb90(&data->bag, DAT_146591a80, state);
        FUN_14210ec90(state);
    }
    else
    {
        FUN_1421cb9e0(&data->bag, 2);
    }
}
}   // namespace f4m_1421cf7c0

// @f4 0x1421cf8e0
namespace f4m_1421cf8e0 {
namespace Scaleform {

class RefCountImplCore {
protected:
    volatile int RefCount;
public:
    RefCountImplCore() : RefCount(1) {}
    __declspec(dllexport) virtual ~RefCountImplCore();
};

namespace Render {

template <class T> class Matrix3x4 {
public:
    T M[3][4];
};

class TreeNode {
public:
    void SetViewMatrix3D(const Matrix3x4<float>& mat3D);
};

} // namespace Render
} // namespace Scaleform

namespace {

struct RenderAllocator {
    virtual void* slot00() = 0;
    virtual void* slot01() = 0;
    virtual void* slot02() = 0;
    virtual void* slot03() = 0;
    virtual void* slot04() = 0;
    virtual void* slot05() = 0;
    virtual void* slot06() = 0;
    virtual void* slot07() = 0;
    virtual void* slot08() = 0;
    virtual void* slot09() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void* slot12() = 0;
    virtual void* slot13() = 0;
    virtual void* Alloc(void* owner, unsigned size, const int* tag) = 0;
};

struct VolatileInt { volatile int v; };

struct ViewMatrixState {
    Scaleform::RefCountImplCore core;
    Scaleform::Render::Matrix3x4<float> matrix;
};

struct StateBagStub {};
struct EntryDataStub {
    char pad[0xa];
    unsigned short flags;
    char rest[0x34];
    StateBagStub bag;
};

} // namespace

extern RenderAllocator* DAT_146577eb0;
extern char DAT_146591ae0[];
extern char DAT_142ec9540[];

extern void* FUN_142141880(void* self, unsigned id);
extern void FUN_1421cbb90(void* bag, void* iface, void* state);
extern void FUN_14210ec90(void* state);

// src: PC_PDB_2019 0x1421cf8e0
void Scaleform::Render::TreeNode::SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float>& mat3D)
{
    EntryDataStub* data = (EntryDataStub*)FUN_142141880(this, 0x80000);
    int tag = 2;
    ViewMatrixState* state = (ViewMatrixState*)DAT_146577eb0->Alloc(this, 0x40, &tag);
    if (state)
    {
        memset(&state->matrix, 0, sizeof(state->matrix));
        for (int i = 0; i < 3; ++i)
            state->matrix.M[i][i] = 1.0f;
        new (&state->core) Scaleform::RefCountImplCore();
        *(void**)state = DAT_142ec9540;
    }
    else
        state = 0;
    const VolatileInt* src = (const VolatileInt*)&mat3D;
    VolatileInt* dst = (VolatileInt*)&state->matrix;
    dst[0].v = src[0].v;
    dst[1].v = src[1].v;
    dst[2].v = src[2].v;
    dst[3].v = src[3].v;
    dst[4].v = src[4].v;
    dst[5].v = src[5].v;
    dst[6].v = src[6].v;
    dst[7].v = src[7].v;
    dst[8].v = src[8].v;
    dst[9].v = src[9].v;
    dst[10].v = src[10].v;
    dst[11].v = src[11].v;
    FUN_1421cbb90(&data->bag, DAT_146591ae0, state);
    data->flags |= 0x800;
    FUN_14210ec90(state);
}
}   // namespace f4m_1421cf8e0

// @f4 0x1421cfa00
namespace f4m_1421cfa00 {
// src: PC_PDB_2019 0x1421cfa00

namespace Scaleform {
namespace Render {

class Viewport {
public:
    int32_t BufferWidth;
    int32_t BufferHeight;
    int32_t Left;
    int32_t Top;
    int32_t Width;
    int32_t Height;
    int32_t ScissorLeft;
    int32_t ScissorTop;
    int32_t ScissorWidth;
    int32_t ScissorHeight;
    uint32_t Flags;

    bool operator==(const Viewport& other) const {
        return BufferWidth == other.BufferWidth &&
               BufferHeight == other.BufferHeight &&
               Left == other.Left &&
               Top == other.Top &&
               Width == other.Width &&
               Height == other.Height &&
               ScissorLeft == other.ScissorLeft &&
               ScissorTop == other.ScissorTop &&
               ScissorWidth == other.ScissorWidth &&
               ScissorHeight == other.ScissorHeight &&
               Flags == other.Flags;
    }
};

namespace ContextImpl {

class EntryData {
public:
    uint64_t unk00[20];
    Viewport m_viewport;
};

struct PageData {
    uint64_t unk00[5];
    EntryData* Entries[1];
};

struct Entry;

struct Page {
    uint64_t unk00[4];
    PageData* pData;
    uint64_t unk28[2];
};

struct Entry {
    uint64_t unk00[7];

    const EntryData* getReadOnlyData() const {
        const Page* page = reinterpret_cast<const Page*>(reinterpret_cast<uintptr_t>(this) & ~0xFFFULL);
        const Entry* base = reinterpret_cast<const Entry*>(page + 1);
        size_t idx = static_cast<size_t>(this - base);
        return page->pData->Entries[static_cast<uint32_t>(idx)];
    }

protected:
    EntryData* getWritableData(unsigned int changeBits);
};

} // namespace ContextImpl

struct TreeRoot : public ContextImpl::Entry {
    void SetViewport(const Viewport& vp);
};

void TreeRoot::SetViewport(const Viewport& vp) {
    if (getReadOnlyData()->m_viewport == vp) {
        return;
    }
    ContextImpl::EntryData* data = getWritableData(0x1000);
    data->m_viewport = vp;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cfa00

// @f4 0x1421cfb40
namespace f4m_1421cfb40 {
namespace Scaleform { namespace Render
{
    typedef size_t UPInt;

    namespace ContextImpl
    {
        class Entry;
        struct EntryPage;

        class EntryData
        {
        public:
            uint64_t unk00;
            uint16_t unk08;
            uint16_t Flags;
        };

        struct SnapshotPage
        {
            uint64_t   unk00;
            uint64_t   unk08;
            uint64_t   unk10;
            uint64_t   unk18;
            uint64_t   unk20;
            EntryData* pData[1];
        };

        class Entry
        {
        public:
            enum { Page_Size = 4096 };

            EntryPage* getEntryPage() const
            {
                return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~UPInt(Page_Size - 1));
            }

            const EntryData* GetDisplayData() const;

            void addToPropagate()
            {
                if (!PNode.pNext)
                    addToPropagateImpl();
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
            void addToPropagateImpl();

        public:
            struct PropagateNode
            {
                Entry* pNext;
                Entry* pPrev;
            };

            Entry*        pPrev;
            Entry*        pNext;
            EntryData*    pNative;
            void*         pRenderer;
            Entry*        pParent;
            PropagateNode PNode;
        };

        struct EntryPage
        {
            uint64_t      unk00;
            uint64_t      unk08;
            uint64_t      unk10;
            uint64_t      unk18;
            SnapshotPage* pSnapshotPage;
            uint64_t      unk28;
            uint64_t      unk30;
            Entry         Entries[1];
        };

        inline const EntryData* Entry::GetDisplayData() const
        {
            EntryPage* page = getEntryPage();
            unsigned index = static_cast<unsigned>(this - page->Entries);
            return page->pSnapshotPage->pData[index];
        }
    }

    enum ChangeBits
    {
        Change_Visible = 0x4
    };

    class TreeNode : public ContextImpl::Entry
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
            enum { NF_Visible = 0x1 };

            bool IsVisible() const { return (Flags & NF_Visible) != 0; }
            void SetVisible(bool visible) { Flags &= ~NF_Visible; Flags |= visible ? NF_Visible : 0; }
        };

        const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(GetDisplayData()); }

        template<class D>
        D* GetWritableData(unsigned changeBits)
        {
            return static_cast<D*>(getWritableData(changeBits));
        }

        void SetVisible(bool visible);
    };

    // src: PC_PDB_2019 0x1421cfb40
    void TreeNode::SetVisible(bool visible)
    {
        if (GetReadOnlyData()->IsVisible() != visible)
        {
            NodeData* data = GetWritableData<NodeData>(Change_Visible);
            data->SetVisible(visible);
            if (pParent)
                pParent->addToPropagate();
        }
    }
} }
}   // namespace f4m_1421cfb40

// @f4 0x1421cfc10
namespace f4m_1421cfc10 {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_1421cfc10(uint64_t argument1,int64_t argument2,uint64_t argument3)
{
  uint32_t *value1;

  value1 = (uint32_t *)
           ((Callback4R)(*(uint64_t *)(*DAT_146577eb0 + 0x70)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1), (uint64_t)(argument2 * 8 + 0x10), (uint64_t)(0));
  if (value1 != (uint32_t *)0x0) {
    *value1 = 1;
    *(uint64_t *)(value1 + 2) = argument3;
  }
  return;
}
}   // namespace f4m_1421cfc10

// @f4 0x1421cfc50
namespace f4m_1421cfc50 {
extern void FUN_1421ad690(uint64_t, uint64_t);

void FUN_1421cfc50(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  for (value1 = *(uint64_t *)(argument1 + 0x20); value1 != 0; value1 = *(uint64_t *)(value1 + 0x20)) {
    FUN_1421ad690((uint64_t)(argument2), (uint64_t)(*(int64_t *)
                           (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x20) + 0x28 +
                           ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 &
                           0xffffffffU) * 8) + 0x10));
  }
  return;
}
}   // namespace f4m_1421cfc50

// @f4 0x1421cfd30
namespace f4m_1421cfd30 {
extern "C" float ceilf(float);
extern "C" double fabs(double);
namespace Scaleform {
namespace Render {
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
  void Expand(T x, T y) {
    x1 -= x;
    x2 += x;
    y1 -= y;
    y2 += y;
  }
};
enum FilterType { Filter_Blur, Filter_Shadow, Filter_Glow, Filter_Bevel };
class RefCountBase {
public:
  virtual ~RefCountBase();
  long RefCount;
};
class Filter : public RefCountBase {
public:
  FilterType Type;
  bool Frozen;
};
struct BlurFilterParams {
  unsigned Mode, Passes;
  float BlurX, BlurY;
  struct {
    float x, y;
  } Offset;
};
class BlurFilterImpl : public Filter {
public:
  BlurFilterParams Params;
};
class FilterSet;

class FilterSet {
public:
  unsigned FUN_142328b70() const;
  const Filter *GetFilter(unsigned __int64) const;
};
class State {};
class FilterState : public State {
public:
  const FilterSet *GetFilters() const;
};
enum StateType { State_Filter = 3 };
class StateBag {
public:
  const State *GetState(StateType) const;
};
namespace ContextImpl {
class EntryData {
public:
  virtual ~EntryData();
  unsigned short Type, Flags;
};
} // namespace ContextImpl
class TreeNode {
public:
  class NodeData : public ContextImpl::EntryData {
  public:
    float M34[3][4];
    StateBag States;
    bool expandByFilterBounds(Rect<float> *, bool) const;
  };
};
void SnapRectToPixels(Rect<float> &, float);

// src: PC_PDB_2019 0x1421cfd30
bool TreeNode::NodeData::expandByFilterBounds(Rect<float> *bounds,
                                              bool boundsEmpty) const {
  if (boundsEmpty)
    return boundsEmpty;
  const FilterState *state =
      static_cast<const FilterState *>(States.GetState(State_Filter));
  if (state) {
    const FilterSet *filters = state->GetFilters();
    if (!filters)
      return false;
    for (unsigned i = 0; i < filters->FUN_142328b70(); ++i) {
      const Filter *filter = filters->GetFilter(i);
      if (!filter || unsigned(filter->Type) > Filter_Bevel)
        continue;
      float factor = filter->Type == Filter_Bevel ? 2.0f : 1.0f;
      const BlurFilterParams &p =
          static_cast<const BlurFilterImpl *>(filter)->Params;
      bounds->Expand((p.BlurX * 0.05f * 20.0f + 20.0f) * p.Passes * factor,
                     (p.BlurY * 0.05f * 20.0f + 20.0f) * p.Passes * factor);
      if (filter->Type == Filter_Shadow || filter->Type == Filter_Bevel) {
        float ox = p.Offset.x, oy = p.Offset.y;
        if (ox > 0) {
          bounds->x1 -= 0.0f;
          bounds->x2 += ceilf(float(fabs(ox)) * factor);
        } else {
          bounds->x1 -= ceilf(float(fabs(ox)) * factor);
          bounds->x2 += 0.0f;
        }
        if (oy > 0) {
          bounds->y1 -= 0.0f;
          bounds->y2 += ceilf(float(fabs(oy)) * factor);
        } else {
          bounds->y1 -= ceilf(float(fabs(oy)) * factor);
          bounds->y2 += 0.0f;
        }
      }
      SnapRectToPixels(*bounds, 0.5f);
    }
  }
  return false;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cfd30
