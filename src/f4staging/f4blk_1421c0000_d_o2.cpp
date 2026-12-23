// src/f4staging/f4blk_1421c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1421cd010
namespace f4m_1421cd010 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421cd010(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd010

// @f4 0x1421cd050
namespace f4m_1421cd050 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421cd050(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd050

// @f4 0x1421cd090
namespace f4m_1421cd090 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421cd090(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd090

// @f4 0x1421cd0d0
namespace f4m_1421cd0d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421cd0d0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd0d0

// @f4 0x1421cd110
namespace f4m_1421cd110 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421cd110(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd110

// @f4 0x1421cd150
namespace f4m_1421cd150 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421cd150(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd150

// @f4 0x1421cd190
namespace f4m_1421cd190 {
struct Manager_1421c5040;
struct Object_1421169e0;
struct Owner_1421169e0;

struct RefObj_1421cd190
{
    uint64_t unk00;
    long refCount;           
};

struct AllocManager_1421cd190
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
    virtual void unk50();
    virtual void unk58();
    virtual void Release(void* object); 
};

struct SmartPtr_1421cd190
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t object;         
};

extern Manager_1421c5040* DAT_146577eb0;
void FUN_14210ead0(Owner_1421169e0*);

SmartPtr_1421cd190* FUN_1421cd190(SmartPtr_1421cd190* ptr, uint32_t flags)
{
    RefObj_1421cd190* object = (RefObj_1421cd190*)(ptr->object & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        AllocManager_1421cd190* manager = (*reinterpret_cast<AllocManager_1421cd190**>(reinterpret_cast<Object_1421169e0**>(&DAT_146577eb0)));
        manager->Release(object);
    }

    FUN_14210ead0(reinterpret_cast<Owner_1421169e0*>(ptr));

    if (flags & 1)
    {
        AllocManager_1421cd190* manager = (*reinterpret_cast<AllocManager_1421cd190**>(reinterpret_cast<Object_1421169e0**>(&DAT_146577eb0)));
        manager->Release(ptr);
    }

    return ptr;
}
}   // namespace f4m_1421cd190

// @f4 0x1421cd1f0
namespace f4m_1421cd1f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_1421cd1f0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd1f0

// @f4 0x1421cd230
namespace f4m_1421cd230 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14235f690(void*, int);

void* FUN_1421cd230(void* apArg1, int apArg2)
{
    FUN_14235f690(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421cd230

// @f4 0x1421cd450
namespace f4m_1421cd450 {
extern uint64_t FUN_142141880(uint64_t, uint64_t);
extern void FUN_1421cb9e0(uint64_t, uint64_t);

void FUN_1421cd450(uint64_t argument1)
{
  int64_t value1;

  value1 = FUN_142141880((uint64_t)(argument1), (uint64_t)(0x100000));
  FUN_1421cb9e0((uint64_t)(value1 + 0x40), (uint64_t)(6));
  *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) & 0xefff;
  return;
}
}   // namespace f4m_1421cd450

// @f4 0x1421cd480
namespace f4m_1421cd480 {
extern uint64_t FUN_142141880(uint64_t, uint64_t);
extern void FUN_1421cb9e0(uint64_t, uint64_t);

void FUN_1421cd480(uint64_t argument1)
{
  int64_t value1;

  value1 = FUN_142141880((uint64_t)(argument1), (uint64_t)(0x80000));
  FUN_1421cb9e0((uint64_t)(value1 + 0x40), (uint64_t)(5));
  *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) & 0xf7ff;
  return;
}
}   // namespace f4m_1421cd480

// @f4 0x1421cd4b0
namespace f4m_1421cd4b0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int64_t FUN_1421cd4b0(uint64_t argument1,uint64_t argument2)
{
  int64_t *value1;
  int64_t value2;

  value1 = *(int64_t **)
            (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
            ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
            8);
  value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x40)))((uint64_t)(value1), (uint64_t)(argument2));
  if (value2 != 0) {
    ((Callback3V)(*(uint64_t *)(*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(value2), (uint64_t)(argument2));
  }
  return value2;
}
}   // namespace f4m_1421cd4b0

// @f4 0x1421cd530
namespace f4m_1421cd530 {
struct Heap_1421cd530 {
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
    virtual void* unk50(uint64_t size, void* info);
};

struct Context_1421cd530 {
    Heap_1421cd530* pHeap;
};

struct TreeNode_1421cd530;

struct NodeData_1421cd530;

struct CloneArg_1421cd530 {
    const NodeData_1421cd530* pSource;

    explicit CloneArg_1421cd530(const NodeData_1421cd530& source) : pSource(&source) {}
    CloneArg_1421cd530(const CloneArg_1421cd530& other) : pSource(other.pSource) {}
};

void FUN_1421cc890(NodeData_1421cd530* self, CloneArg_1421cd530 arg);
TreeNode_1421cd530* FUN_142141270(Context_1421cd530* context, NodeData_1421cd530* data);
extern const void* const DAT_142eb44e0[];

struct NodeData_1421cd530 {
    const void* vtable;
    char pad[0x88];
    void* ChildrenData;
    void* ChildrenSize;

};

// src: PC_PDB_2019 0x1421cd530
TreeNode_1421cd530* FUN_1421cd530(const NodeData_1421cd530* self, Context_1421cd530* context)
{
    CloneArg_1421cd530 arg(*self);
    NodeData_1421cd530* data = static_cast<NodeData_1421cd530*>(context->pHeap->unk50(sizeof(NodeData_1421cd530), 0));
    if (data) {
        FUN_1421cc890(data, arg);
        data->vtable = DAT_142eb44e0;
        data->ChildrenSize = 0;
        data->ChildrenData = 0;
    }
    return FUN_142141270(context, data);
}
}   // namespace f4m_1421cd530

// @f4 0x1421cd5b0
namespace f4m_1421cd5b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1421cd5b0();
};

int BGSActionData::FUN_1421cd5b0() {
    return 0;
}
}   // namespace f4m_1421cd5b0

// @f4 0x1421cd5c0
namespace f4m_1421cd5c0 {
namespace Scaleform {
namespace Render {

typedef unsigned long long UPInt;

namespace ContextImpl {

class Context {};

class Entry;

struct EntryData {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual Entry* CloneCreate(Context* context) const;       // +0x40 (index 8)
    virtual bool CloneInit(Entry* node, Context* context) const; // +0x48 (index 9)
};

struct EntryTable {
    unsigned char pad[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    unsigned char pad[0x20];
    EntryTable* pTable;
    unsigned char pad28[0x10];
    // Entries start at +0x38, sizeof(Entry) == 0x38
};

class Entry {
protected:
    void destroyHelper();
public:
    unsigned char pad0[8];
    UPInt RefCount;
    unsigned char pad10[0x28]; // total sizeof(Entry) == 0x38

    const EntryData* GetReadOnlyData() const {
        UPInt addr = reinterpret_cast<UPInt>(this);
        EntryPage* page = reinterpret_cast<EntryPage*>(addr & ~0xfffull);
        UPInt idx = static_cast<unsigned int>((reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page) - 0x38) / 0x38);
        return page->pTable->Entries[idx];
    }

    void Release() {
        if (--RefCount == 0)
            destroyHelper();
    }
};

} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;
    };
};

class TreeContainer : public TreeNode {
public:
    bool Add(TreeNode* pchild);

    struct ArrayData {
        UPInt pad0;
        UPInt Size;
        TreeNode* Data[1];
    };

    struct ChildrenArray {
        union {
            TreeNode* Items[2];
            ArrayData* pArray;
            unsigned char FlagByte;
        };

        bool IsIndirect() const { return (FlagByte & 1) != 0; }

        UPInt GetSize() const {
            if (!Items[0])
                return 0;
            if (IsIndirect())
                return reinterpret_cast<ArrayData*>(reinterpret_cast<UPInt>(pArray) & ~1ull)->Size;
            return (Items[1] != 0) ? 2 : 1;
        }

        TreeNode* At(UPInt idx) const {
            TreeNode* const* arr = IsIndirect()
                ? reinterpret_cast<ArrayData*>(reinterpret_cast<UPInt>(pArray) & ~1ull)->Data
                : Items;
            return arr[idx];
        }
    };

    class NodeData : public TreeNode::NodeData {
    public:
        unsigned char pad8[0x88];
        ChildrenArray Children; // +0x90

        virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;
    };
};

bool TreeContainer::NodeData::CloneInit(TreeNode* node, ContextImpl::Context* context) const {
    if (!TreeNode::NodeData::CloneInit(node, context))
        return false;

    UPInt count = Children.GetSize();
    for (UPInt i = 0; i < count; ++i) {
        TreeNode* child = Children.At(i);
        const ContextImpl::EntryData* childData = child->GetReadOnlyData();
        TreeNode* cloned = static_cast<TreeNode*>(childData->CloneCreate(context));
        if (cloned)
            childData->CloneInit(cloned, context);
        static_cast<TreeContainer*>(node)->Add(cloned);
        if (cloned)
            cloned->Release();
    }
    return true;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cd5c0

// @f4 0x1421cd700
namespace f4m_1421cd700 {
void FUN_142141350(void*);
void* FUN_142141880(void*, int);
void* FUN_1421cb850(void*, uint64_t);
uint64_t* FUN_1421cb880(void*, int);
void FUN_1421cbb90(void*, void*, void*);
void FUN_1421cf000(void*, void*);

struct NodeData
{
    uint8_t pad0[0x40];
    uint64_t m40;
};

struct StateData
{
    void* vtable;
    int Type;
};

typedef void* (__fastcall *CloneFn)(void*, void*);
typedef void (__fastcall *SetFn)(void*, void*, void*);

template<class T> inline T QLoad(const T& v) { return v; }

bool FUN_1421cd700(NodeData* states, void* node, void* context)
{
    uint8_t* data = (uint8_t*)FUN_142141880(node, 0xff0000);
    uint64_t count;
    if ((*(uint8_t*)&states->m40) & 1)
        count = 1;
    else
        count = states->m40 >> 1;
    bool found = false;
    uint64_t i = 0;
    if (count != 0)
    {
        do
        {
            uint64_t* entry = (uint64_t*)FUN_1421cb850(&states->m40, i);
            StateData* pdata = (StateData*)(entry[0] & 0xfffffffffffffffeULL);
            int type = pdata ? QLoad(pdata->Type) : 0;
            if (type != 4)
            {
                if (type != 9)
                {
                    FUN_1421cbb90((void*)(data + 0x40), pdata, (void*)entry[1]);
                }
            }
            else
            {
                found = true;
            }
            i = i + 1;
        } while (i < count);
        if (found)
        {
            uint64_t* st = (uint64_t*)FUN_1421cb880(&states->m40, 4);
            uint64_t v = st[1];
            uint64_t base = v & 0xfffffffffffff000ULL;
            int64_t diff = (int64_t)(v - base) - 0x38;
            uint32_t idx32 = (uint32_t)(diff / 0x38);
            uint64_t table = *(uint64_t*)(base + 0x20);
            void* obj = *(void**)(table + (uint64_t)idx32 * 8 + 0x28);
            void* ret = ((CloneFn)(*(void***)obj)[8])(obj, context);
            if (ret != 0)
            {
                ((SetFn)(*(void***)obj)[9])(obj, ret, context);
            }
            FUN_1421cf000(node, ret);
            if (ret != 0)
            {
                if (--*(int64_t*)((uint8_t*)ret + 8) == 0)
                {
                    FUN_142141350(ret);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1421cd700

// @f4 0x1421cd860
namespace f4m_1421cd860 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.cpp, TreeNode::NodeData::CopyGeomData
// src: PC_PDB_2019 0x1421cd860

namespace Scaleform { namespace Render {

template<class T> class Matrix2x4 {
public:
    T M[2][4];
    Matrix2x4& operator=(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
        return *this;
    }
};
template<class T> class Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4() { memset(M, 0, sizeof(M)); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; }
    Matrix3x4& operator=(const Matrix3x4& m) { memcpy(M, &m.M[0][0], 12 * sizeof(T)); return *this; }
};
template<class T> class Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4() { memset(M, 0, sizeof(M)); M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; M[3][3] = 1; }
};
typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

template<class T> class Rect { public:
    T x1, y1, x2, y2;
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
};
typedef Rect<float> RectF;

class Cxform { public: float M[2][4]; Cxform& operator=(const Cxform& c) { const unsigned long long* s = (const unsigned long long*)(const void*)c.M; unsigned long long* d = (unsigned long long*)(void*)M; d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; return *this; } };

enum StateType { State_None = 0, State_BlendMode = 1 };
enum BlendMode { Blend_None = 0 };

class StateData { public: class Interface; };
class State {
public:
    void* pInterface;
    void* DataValue;
    BlendMode GetBlendMode() const { return (BlendMode)(size_t)DataValue; }
};

class StateBag {
public:
    void* pData;
    void* pad;
    const State* GetState(StateType type) const;
    void SetStateVoid(StateData::Interface* iface, void* data);
    bool RemoveState(StateType type);
};

extern StateData::Interface DAT_146591ad0;

class ContextImpl {
public:
    class Entry;
    class EntryData {
    public:
        virtual void v00();
        short Type;
        unsigned short Flags;
        int pad;
        Matrix3F M34;
    };
    class Entry {
    public:
        char pad0[0x20];
        Entry* pParent;
        void* pPrev;
        char pad1[0x38 - 0x30];
    protected:
        void addToPropagateImpl();
        EntryData* getWritableData(unsigned changeBits);
    public:
        void AddToPropagate() { if (!pPrev) addToPropagateImpl(); }
        Entry* GetParent() const { return pParent; }
    };
    struct SnapshotPage { void* l0; void* l1; void* pEntryPage; void* pOlder; void* pNewer; EntryData* pData[1]; };
    struct EntryPage { void* l0; void* l1; unsigned UseCount; void* pSnapshot; SnapshotPage* pSnapshotPage; void* d; void* t; Entry Entries[1]; };
    struct EntryRef {
        EntryPage* pPage;
        unsigned Index;
        EntryRef(const Entry* pentry)
        {
            pPage = (EntryPage*)(((size_t)pentry) & ~(size_t)0xfff);
            Index = unsigned(pentry - &pPage->Entries[0]);
        }
        EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
    };
};

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        StateBag States;
        Cxform Cx;
        RectF AproxLocalBounds;
        RectF AproxParentBounds;

        bool IsVisible() const { return (Flags & 1) != 0; }
        bool Is3D() const { return (Flags & 0x200) != 0; }
        const Matrix3F& M3D() const { return M34; }
        const Matrix2F& M2D() const { return *(const Matrix2F*)(const void*)&M34; }
        void SetMatrix(const Matrix2F& mat) { *(Matrix2F*)(void*)&M34 = mat; }
        void SetMatrix3D(const Matrix3F& mat) { M34 = mat; Flags |= 0x200; }

        virtual void CopyGeomData(TreeNode* destNode, const TreeNode& srcNode);
    };

    const NodeData* GetReadOnlyData() const
    {
        return (const NodeData*)ContextImpl::EntryRef(this).GetData();
    }
    NodeData* GetWritableData(unsigned changeBits)
    {
        return (NodeData*)getWritableData(changeBits);
    }
    bool IsVisible() const { return GetReadOnlyData()->IsVisible(); }
    void SetVisible(bool visible);
    bool GetProjectionMatrix3D(Matrix4F* m) const;
    void SetProjectionMatrix3D(const Matrix4F& m);
    bool GetViewMatrix3D(Matrix3F* m) const;
    void SetViewMatrix3D(const Matrix3F& m);
    RectF GetScale9Grid() const;
    void SetScale9Grid(const RectF& rect);

    const State* GetState(StateType state) const { return GetReadOnlyData()->States.GetState(state); }
    BlendMode GetBlendMode() const
    {
        const State* state = GetState(State_BlendMode);
        return state ? state->GetBlendMode() : Blend_None;
    }
    void SetBlendMode(BlendMode mode)
    {
        NodeData* pdata = GetWritableData(0x20000);
        if (mode != Blend_None)
            pdata->States.SetStateVoid(&DAT_146591ad0, (void*)mode);
        else
            pdata->States.RemoveState(State_BlendMode);
        AddToPropagate();
    }
};

void TreeNode::NodeData::CopyGeomData(TreeNode* destNode, const TreeNode& srcNode)
{
    if (destNode == &srcNode)
        return;

    const NodeData& srcData = *srcNode.GetReadOnlyData();

    if (IsVisible() != srcNode.IsVisible())
    {
        destNode->SetVisible(srcNode.IsVisible());
        if (destNode->GetParent())
            destNode->GetParent()->AddToPropagate();
    }
    if (srcData.Is3D())
    {
        SetMatrix3D(srcData.M3D());

        {
            Matrix4F m4;
            if (srcNode.GetProjectionMatrix3D(&m4))
                destNode->SetProjectionMatrix3D(m4);
        }
        {
            Matrix3F m3;
            if (srcNode.GetViewMatrix3D(&m3))
                destNode->SetViewMatrix3D(m3);
        }
    }
    else
        SetMatrix(srcData.M2D());

    Cx = srcData.Cx;

    destNode->SetBlendMode(srcNode.GetBlendMode());

    RectF s9g = srcNode.GetScale9Grid();
    if (!s9g.IsEmpty())
    {
        destNode->SetScale9Grid(s9g);
    }
}

}}
}   // namespace f4m_1421cd860

// @f4 0x1421cdae0
namespace f4m_1421cdae0 {
namespace Scaleform
{
	namespace Render
	{
		class TreeNode;

		namespace ContextImpl
		{
			class Entry;

			class EntryData
			{
			public:
				virtual void Unk00();
				virtual void Unk01();
				virtual void Unk02();
				virtual void Unk03();
				virtual void Unk04();
				virtual void Unk05();
				virtual void Unk06();
				virtual void CopyGeomData(Entry* thisEntry, const TreeNode& src);  // 38
			};

			class Entry
			{
			protected:
				EntryData* getWritableData(unsigned changeBits);
			};
		}

		class TreeNode : public ContextImpl::Entry
		{
		public:
			enum { Change_Matrix = 1, Change_CxForm = 2 };
			void CopyGeomData(const TreeNode& src);
		};

		// src: PC_PDB_2019 0x1421cdae0
		void TreeNode::CopyGeomData(const TreeNode& src)
		{
			getWritableData(Change_Matrix | Change_CxForm)->CopyGeomData(this, src);
		}
	}
}
}   // namespace f4m_1421cdae0

// @f4 0x1421cdb20
namespace f4m_1421cdb20 {
struct Allocator_t;
struct Obj_t;

struct Table_t { uint8_t pad[0x28]; void* entries[1]; };
struct Page_t  { uint8_t pad[0x20]; Table_t* table; };

struct Obj_t {
    void* vptr;
    volatile unsigned int refCount;
    uint8_t pad0c[4];
    void* pData;
    uint32_t f18;
    uint8_t f1c;
    uint8_t pad1d[3];
    uint32_t flags;
};
struct Result_t { void* unk; Obj_t* value; };

struct Allocator_t {
    virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void v3()=0;
    virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0;
    virtual void v8()=0; virtual void v9()=0; virtual void v10()=0; virtual void v11()=0;
    virtual void v12()=0; virtual void v13()=0;
    virtual Obj_t* create(void*, uint32_t, int*) = 0;
};

struct Spill {
    void* volatile base;
    volatile uint32_t index;
};

extern "C" {
extern Allocator_t* DAT_146577eb0;
extern uint8_t DAT_146591a90;
extern void* DAT_142ec9560;
extern void* DAT_142d274a0;
void* FUN_142141880(void*, int);
void* FUN_1421cb880(void*, int);
void FUN_14210ebf0(void*);
void FUN_1421236f0(void*);
void FUN_1421cbb90(void*, void*, Obj_t*);
void FUN_14210ec90(Obj_t*);
}

void FUN_1421cdb20(void* source, uint8_t flag)
{
    void* context = FUN_142141880(source, 0x400000);
    uintptr_t src = (uintptr_t)source;
    uintptr_t base = src & ~((uintptr_t)0xfff);
    int64_t delta = (int64_t)(src - base) - 0x38;
    uint32_t index = (uint32_t)(delta / 0x38);

    Spill spill;
    spill.base = (void*)base;
    spill.index = index;

    Page_t* page = (Page_t*)base;
    void* slot = page->table->entries[index];
    void* key = (uint8_t*)slot + 0x40;

    Result_t* result = (Result_t*)FUN_1421cb880(key, 7);
    Obj_t* object;
    if (result != 0) {
        object = result->value;
        if (object != 0) FUN_14210ebf0(object);
    } else {
        Allocator_t* alloc = DAT_146577eb0;
        int state = 2;
        object = alloc->create(source, 0x28, &state);
        if (object != 0) {
            object->vptr = &DAT_142d274a0;
            object->refCount = 1;
            object->vptr = &DAT_142ec9560;
            FUN_1421236f0(&object->pData);
            object->f18 = 0;
            object->f1c = 0;
            object->flags = 0;
        } else object = 0;
    }
    object->flags |= 4;
    object->f1c = flag;
    FUN_1421cbb90((uint8_t*)context + 0x40, &DAT_146591a90, object);
    FUN_14210ec90(object);
}
}   // namespace f4m_1421cdb20

// @f4 0x1421cdc60
namespace f4m_1421cdc60 {
struct HeapPageLookup_1421cdc60;

struct HeapRegion_1421cdc60 {
    uint8_t unk00[0x20];
    HeapPageLookup_1421cdc60* lookup;  
};

struct HeapPageLookup_1421cdc60 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1421cdc60 {
    uint8_t unk00[0x40];
    uint8_t handle;                    
};

struct HandleResult_1421cdc60 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;                    
};

HandleResult_1421cdc60* FUN_1421cb880(void* handle, int flag);

uint32_t FUN_1421cdc60(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1421cdc60* region = (HeapRegion_1421cdc60*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1421cdc60* owner = (HeapSlotOwner_1421cdc60*)region->lookup->slots[(uint32_t)index];
    HandleResult_1421cdc60* result = FUN_1421cb880(&owner->handle, 1);
    if (result != 0)
        return result->value;
    return 0;
}
}   // namespace f4m_1421cdc60

// @f4 0x1421cdd50
namespace f4m_1421cdd50 {
namespace Scaleform {
namespace Render {

template <class T>
class Matrix4x4
{
public:
    T M[4][4];
};

enum StateType
{
    State_ProjectionMatrix3D = 6
};

class RefCountedData
{
public:
    virtual ~RefCountedData();
    int m_refCount;
};

class Matrix3DData : public RefCountedData
{
public:
    Matrix4x4<float> m_matrix;

    Matrix4x4<float> GetMatrix() const { return m_matrix; }
};

class State
{
public:
    const void* m_interface;
    const Matrix3DData* m_data;
};

class StateBag
{
public:
    const State* GetState(StateType type) const;
};

class NodeData
{
public:
    void* m_header[8];
    StateBag m_states;
};

class EntryContext
{
public:
    void* m_header[5];
    NodeData* m_nodeData[1];
};

class TreeNode
{
public:
    bool GetProjectionMatrix3D(Matrix4x4<float>* mat) const;

    void* m_fields[7];
};

class EntryPage
{
public:
    void* m_header[4];
    const EntryContext* m_context;
    void* m_reserved[2];
    TreeNode m_entries[1];
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421cdd50
bool Scaleform::Render::TreeNode::GetProjectionMatrix3D(Matrix4x4<float>* mat) const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xFFF));
    unsigned index = static_cast<unsigned>(this - page->m_entries);
    const State* state = page->m_context->m_nodeData[index]->m_states.GetState(State_ProjectionMatrix3D);
    if (!state)
        return false;
    *mat = state->m_data->GetMatrix();
    return true;
}
}   // namespace f4m_1421cdd50

// @f4 0x1421cdf30
namespace f4m_1421cdf30 {
namespace Scaleform { namespace Render
{
    typedef size_t UPInt;

    enum StateType
    {
        State_Renderer = 7
    };

    class RendererData
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        float    FloatValue;
    };

    class State
    {
    public:
        void*         pInterface;
        RendererData* pData;
    };

    class StateBag
    {
    public:
        const State* GetState(StateType state) const;
    };

    namespace ContextImpl
    {
        class Entry;
        struct EntryPage;

        class EntryData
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
            StateBag States;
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

            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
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

    class TreeNode : public ContextImpl::Entry
    {
    public:
        float GetRendererFloat() const;
    };

    // src: PC_PDB_2019 0x1421cdf30
    float TreeNode::GetRendererFloat() const
    {
        const State* state = GetDisplayData()->States.GetState(State_Renderer);
        if (state)
            return state->pData->FloatValue;
        return 0.0f;
    }
} }
}   // namespace f4m_1421cdf30

// @f4 0x1421cdfa0
namespace f4m_1421cdfa0 {
namespace Scaleform {
namespace Render {

enum StateType {
    State_None = 0,
    State_UserData = 7
};

class State {
public:
    uintptr_t pInterface;
    void* pData;
};

class StateBag {
public:
    const State* GetState(StateType type) const;
};

namespace ContextImpl {

struct EntryData {
    uint8_t pad00[0x40];
    StateBag States;
};

struct SnapshotPage {
    uint8_t pad00[0x28];
    EntryData* pData[1];
};

class Entry;

struct EntryPageBase {
    uint8_t pad00[0x20];
    SnapshotPage* pDisplayPage;
    uint8_t pad28[0x10];
};

class Entry {
public:
    uint8_t data[0x38];

    const EntryData* GetReadOnlyData() const {
        uintptr_t pageAddr = reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF);
        const EntryPageBase* page = reinterpret_cast<const EntryPageBase*>(pageAddr);
        const Entry* entries = reinterpret_cast<const Entry*>(pageAddr + sizeof(EntryPageBase));
        uint32_t idx = static_cast<uint32_t>(this - entries);
        return page->pDisplayPage->pData[idx];
    }
};

} // namespace ContextImpl

struct UserDataStateData {
    uint8_t pad00[0x10];
    uintptr_t RendererString;
};

class TreeNode : public ContextImpl::Entry {
public:
    const char* GetRendererString() const;
};

// src: PC_PDB_2019 0x1421cdfa0
const char* TreeNode::GetRendererString() const {
    const State* state = GetReadOnlyData()->States.GetState(State_UserData);
    if (state) {
        const UserDataStateData* data = static_cast<const UserDataStateData*>(state->pData);
        uintptr_t strNode = data->RendererString & ~static_cast<uintptr_t>(3);
        return reinterpret_cast<const char*>(strNode + 0x0C);
    }
    return 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cdfa0
