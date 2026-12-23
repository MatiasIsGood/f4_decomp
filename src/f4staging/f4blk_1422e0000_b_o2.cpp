// src/f4staging/f4blk_1422e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422eb120
namespace f4m_1422eb120 {
struct DrawTextImpl;
typedef DrawTextImpl DrawText;
class DrawTextManager;
struct TextParams;
struct TreeContainer;
struct AllocInfo;
class MemoryHeap;

namespace Render
{
template <class T>
struct Rect
{
    uint8_t data[sizeof(T) * 4];
};
}

extern "C" DrawTextImpl* FUN_1422e9ba0(void* allocation, DrawTextManager* manager);
extern "C" void* FUN_1423f2190(void* node);
extern "C" void FUN_1422ed3d0(DrawTextManager* manager, void* docView, const TextParams* params, const void* textFormat, const void* paragraphFormat);
extern "C" bool FUN_14207ab70(TreeContainer* container, void* node);
extern "C" bool FUN_1421ce370(TreeContainer* container, uint64_t depth, void* node);

struct AllocInfo
{
    uint32_t statId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

struct TextParams
{
    uint8_t data[1];
};

struct TreeContainer
{
    uint8_t data[1];
};

struct DrawTextImpl
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void SetText(const char* text, uint64_t length);
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void SetViewRect(const Render::Rect<float>& viewRect);

    uint8_t base[0x10];
    void* pNode;
    uint8_t tail[0x8];
};

struct DrawTextManagerImpl
{
    TreeContainer* pRoot;
    uint8_t pad[0x30];
    TextParams defaultParams;
};

class DrawTextManager
{
public:
    DrawText* FUN_1422eb120(const char* putf8Str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, uint32_t depth);

private:
    uint8_t base[0x18];
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

DrawText* DrawTextManager::FUN_1422eb120(const char* putf8Str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, uint32_t depth)
{
    void* allocation = pHeap->Alloc(sizeof(DrawTextImpl), 0);
    DrawTextImpl* ptext = allocation ? FUN_1422e9ba0(allocation, this) : 0;
    ptext->SetViewRect(viewRect);
    if (ptxtParams == 0)
        ptxtParams = &pImpl->defaultParams;
    void* docView = FUN_1423f2190(ptext->pNode);
    FUN_1422ed3d0(this, docView, ptxtParams, 0, 0);
    ptext->SetText(putf8Str, (uint64_t)-1);
    if (depth == 0xffffffffu)
        FUN_14207ab70(pImpl->pRoot, ptext->pNode);
    else
        FUN_1421ce370(pImpl->pRoot, depth, ptext->pNode);
    return ptext;
}
}   // namespace f4m_1422eb120

// @f4 0x1422eb550
namespace f4m_1422eb550 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x18];
    Object4* m18;
    Object2* m20;

    Object3* FUN_1422eb550(void* putf8Str, void* __restrict viewRect, void* ptxtParams, unsigned int depth);
};

struct Object2
{
    virtual void vf1();
    virtual void vf0() throw();
    virtual void vf3();
    virtual void vf2();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf4();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(unsigned int, int32_t);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void*, __int64);
    virtual void vf4();
    virtual void vf6();
    virtual void vf8();
    virtual void vf5();
    virtual void vf7();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf13();
    virtual void vf12();
    virtual void vf14();
    virtual void vf15();
    virtual void vf18();
    virtual void vf16();
    virtual void vf17();
    virtual void* vf19(void*);
    uint8_t pad8[0x10];
    void* __restrict m18;
};

struct Object4
{
    void* __restrict m0;
    uint8_t pad8[0x30];
    bool m38;
};

void* FUN_14207ab70(void*, void*);
void* FUN_1421ce370(void*, uint64_t, void*);
Object3* FUN_1422e9ba0(void*, void*);
void* FUN_1422ed3d0(void*, void*, void*, int32_t, __int64);
void* FUN_1423f2190(void*);

Object3* Object::FUN_1422eb550(void* putf8Str, void* __restrict viewRect, void* ptxtParams, unsigned int depth)
{
    void* result = m20->vf10(0x28, 0);
    Object3* value4;
    if (result != nullptr)
    {
        value4 = FUN_1422e9ba0(result, this);
    }
    else
    {
        value4 = 0;
    }
    value4->vf19(viewRect);
    value4->vf3(putf8Str, -1);
    if (ptxtParams == 0)
    {
        ptxtParams = &m18->m38;
    }
    FUN_1422ed3d0(this, FUN_1423f2190(value4->m18), ptxtParams, 0, 0);
    if (depth == -1)
    {
        FUN_14207ab70(m18->m0, value4->m18);
    }
    else
    {
        FUN_1421ce370(m18->m0, depth, value4->m18);
    }
    return value4;
}
}   // namespace f4m_1422eb550

// @f4 0x1422eb730
namespace f4m_1422eb730 {
struct Object2_1422eb730
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint32_t size, uint32_t alignment);
};

struct Object_1422eb730
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Object2_1422eb730* allocator;
};

void FUN_1422e9ba0(void* memory, Object_1422eb730* object);

void FUN_1422eb730(Object_1422eb730* object)
{
    void* memory = object->allocator->unk50(0x28, 0);
    if (memory != 0)
        FUN_1422e9ba0(memory, object);
}
}   // namespace f4m_1422eb730

// @f4 0x1422eb7b0
namespace f4m_1422eb7b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f1ef0(void*);

void FUN_1422eb7b0(Object* apArg1)
{
    FUN_1423f1ef0(apArg1->m18);
}
}   // namespace f4m_1422eb7b0

// @f4 0x1422eb7c0
namespace f4m_1422eb7c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f1f50(void*);

void FUN_1422eb7c0(Object* apArg1)
{
    FUN_1423f1f50(apArg1->m18);
}
}   // namespace f4m_1422eb7c0

// @f4 0x1422eb7d0
namespace f4m_1422eb7d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f2030(void*, void*);

void* FUN_1422eb7d0(Object* apArg1, void* apArg2)
{
    FUN_1423f2030(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace f4m_1422eb7d0

// @f4 0x1422eb7f0
namespace f4m_1422eb7f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f2090(void*, void*);

void* FUN_1422eb7f0(Object* apArg1, void* apArg2)
{
    FUN_1423f2090(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace f4m_1422eb7f0

// @f4 0x1422eb810
namespace f4m_1422eb810 {
struct HeapPageLookup_1422eb810;

struct HeapRegion_1422eb810 {
    uint8_t unk00[0x20];
    HeapPageLookup_1422eb810* lookup;  
};

struct HeapPageLookup_1422eb810 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1422eb810 {
    uint8_t unk00[0x50];
    uint8_t payload[1];                
};

struct Holder_1422eb810 {
    uint8_t unk00[0x18];
    void* block;                       
};

uint8_t* FUN_1422eb810(Holder_1422eb810* holder)
{
    uintptr_t address = (uintptr_t)holder->block;
    HeapRegion_1422eb810* region = (HeapRegion_1422eb810*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1422eb810* owner = (HeapSlotOwner_1422eb810*)region->lookup->slots[(uint32_t)index];
    return owner->payload;
}
}   // namespace f4m_1422eb810

// @f4 0x1422eb850
namespace f4m_1422eb850 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* FUN_1422eb850(Object* apArg1)
{
    return &apArg1->m18->m38;
}
}   // namespace f4m_1422eb850

// @f4 0x1422eb860
namespace f4m_1422eb860 {
// src: PC_PDB_2019 0x1422eb860 (function name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        class TreeNode;

        // src: PDB 1.10.155 (class, members pNodes, pData, ArrayData; GetSize, GetAt)
        class TreeNodeArray
        {
        public:
            struct ArrayData
            {
                int RefCount;
                size_t Size;
                TreeNode* pNodes[2];
            };

            union
            {
                TreeNode* pNodes[2];
                size_t pData[2];
            };

            static bool hasArrayDataBit(size_t data) { return (data & 1) != 0; }
            static ArrayData* toArrayData(size_t data) { return (ArrayData*)(data & ~(size_t)1); }

            bool hasArrayData() const { return hasArrayDataBit(pData[0]); }
            ArrayData* getArrayData() const { return toArrayData(pData[0]); }

            size_t GetSize() const
            {
                if (!pNodes[0])
                    return 0;
                if (hasArrayData())
                    return getArrayData()->Size;
                return pNodes[1] ? 2 : 1;
            }

            TreeNode* GetAt(size_t index) const
            {
                TreeNode* const* nodes;
                if (hasArrayData())
                {
                    ArrayData* data = getArrayData();
                    nodes = data->pNodes;
                }
                else
                {
                    nodes = pNodes;
                }
                return nodes[index];
            }
        };

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class)
            class EntryData
            {
            public:
                unsigned char unknown000[0x90];
            };

            struct SnapshotPage
            {
                unsigned char unknown000[0x28];
                EntryData* pData[72];
            };

            struct EntryPage;

            // src: PDB 1.10.155 (class)
            class Entry
            {
            public:
                const EntryData* GetReadOnlyDataBase() const;

                unsigned char unknown000[0x38];
            };

            struct EntryPage
            {
                unsigned char unknown000[0x20];
                SnapshotPage* pSnapshotPage;
                unsigned char unknown028[0x10];
                Entry Entries[72];
            };

            inline const EntryData* Entry::GetReadOnlyDataBase() const
            {
                EntryPage* page = (EntryPage*)(((size_t)this) & ~(size_t)0xfff);
                unsigned index = unsigned(this - &page->Entries[0]);
                return page->pSnapshotPage->pData[index];
            }
        }

        // src: PDB 1.10.155 (class, base Entry)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PDB 1.10.155 (class, base TreeNode, nested NodeData with Children, GetReadOnlyData, GetAt, GetSize)
        class TreeContainer : public TreeNode
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                TreeNodeArray Children;
            };

            const NodeData* GetReadOnlyData() const
            {
                return static_cast<const NodeData*>(GetReadOnlyDataBase());
            }

            TreeNode* GetAt(size_t index) const { return GetReadOnlyData()->Children.GetAt(index); }
            size_t GetSize() const { return GetReadOnlyData()->Children.GetSize(); }
        };

        // src: PDB 1.10.155 (class, base TreeContainer)
        class TreeRoot : public TreeContainer
        {
        };

        // src: PDB 1.10.155 (class, base TreeNode)
        class TreeText : public TreeNode
        {
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, member pRootNode)
        class DrawTextManagerImpl
        {
        public:
            Render::TreeRoot* pRootNode;
        };

        // src: PDB 1.10.155 (class, member pImpl)
        class DrawTextManager
        {
        public:
            unsigned char unknown000[0x18];
            DrawTextManagerImpl* pImpl;
        };

        // src: PDB 1.10.155 (class, members pDrawTextCtxt, pTextNode; GetDepth)
        class DrawTextImpl
        {
        public:
            virtual unsigned GetDepth() const;

            unsigned char unknown008[8];
            DrawTextManager* pDrawTextCtxt;
            Render::TreeText* pTextNode;
        };

        unsigned DrawTextImpl::GetDepth() const
        {
            size_t n = pDrawTextCtxt->pImpl->pRootNode->GetSize();
            for (size_t i = 0; i < n; ++i)
            {
                if (pDrawTextCtxt->pImpl->pRootNode->GetAt(i) == pTextNode)
                    return unsigned(i);
            }
            return ~0u;
        }
    }
}
}   // namespace f4m_1422eb860

// @f4 0x1422eb960
namespace f4m_1422eb960 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x180];
    unsigned char m180; // +0x180
};


void* FUN_1422eb960(Object* apArg1)
{
    return &apArg1->m18->m180;
}
}   // namespace f4m_1422eb960

// @f4 0x1422eb970
namespace f4m_1422eb970 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f2190(void*);

void FUN_1422eb970(Object* apArg1)
{
    FUN_1423f2190(apArg1->m18);
}
}   // namespace f4m_1422eb970

// @f4 0x1422eb980
namespace f4m_1422eb980 {
// src: PC_PDB_2019 0x1422eb980
namespace Scaleform {
class MemoryHeap {
public:
    unsigned int GetFlags() const;
};
}

unsigned int Scaleform::MemoryHeap::GetFlags() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace f4m_1422eb980

// @f4 0x1422eb990
namespace f4m_1422eb990 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* FUN_1422eb990(Object* apArg1)
{
    return apArg1->m18->m20;
}
}   // namespace f4m_1422eb990

// @f4 0x1422eb9a0
namespace f4m_1422eb9a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* FUN_1422eb9a0(Object* apArg1)
{
    return apArg1->m18->m28;
}
}   // namespace f4m_1422eb9a0

// @f4 0x1422eb9b0
namespace f4m_1422eb9b0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1422eb9b0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x16);
    return apArg2;
}
}   // namespace f4m_1422eb9b0

// @f4 0x1422eb9d0
namespace f4m_1422eb9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1423f2440(void*, void*);

void* FUN_1422eb9d0(Object* apArg1, void* apArg2)
{
    FUN_1423f2440(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace f4m_1422eb9d0

// @f4 0x1422ebf60
namespace f4m_1422ebf60 {
struct Matrix2F {
    float M[2][4];
};

struct NodeData {
    char pad00[0x10];
    Matrix2F Mat; // +0x10
};

struct DataTable {
    char pad00[0x28];
    NodeData* Items[1]; // +0x28
};

struct Page {
    char pad00[0x20];
    DataTable* pTable; // +0x20
    char pad28[0x10];
    char Nodes[1]; // +0x38
};

struct TreeNode {
    char pad00[0x38];

    const NodeData* GetReadOnlyData() const {
        unsigned __int64 addr = reinterpret_cast<unsigned __int64>(this);
        Page* page = reinterpret_cast<Page*>(addr & ~static_cast<unsigned __int64>(0xFFF));
        unsigned int idx = static_cast<unsigned int>((reinterpret_cast<const char*>(this) - page->Nodes) / static_cast<__int64>(sizeof(TreeNode)));
        return page->pTable->Items[idx];
    }
};

class Obj_1422ebf60 {
public:
    char pad00[0x18];
    TreeNode* pNode; // +0x18

    Matrix2F GetMatrix_1422ebf60() const;
};

Matrix2F Obj_1422ebf60::GetMatrix_1422ebf60() const {
    const Matrix2F& src = pNode->GetReadOnlyData()->Mat;
    Matrix2F m;
    m.M[0][0] = src.M[0][0];
    m.M[0][1] = src.M[0][1];
    m.M[0][2] = src.M[0][2];
    m.M[0][3] = src.M[0][3] * 0.05f;
    m.M[1][0] = src.M[1][0];
    m.M[1][1] = src.M[1][1];
    m.M[1][2] = src.M[1][2];
    m.M[1][3] = src.M[1][3] * 0.05f;
    return m;
}
}   // namespace f4m_1422ebf60
