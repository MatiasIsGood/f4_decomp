// src/f4staging/f4blk_1421c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1421ce100
namespace f4m_1421ce100 {
extern void FUN_1421cb880(uint64_t, uint64_t);

void FUN_1421ce100(uint64_t argument1,uint32_t argument2)
{
  FUN_1421cb880((uint64_t)(*(int64_t *)
                 (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
                 ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 &
                 0xffffffffU) * 8) + 0x40), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_1421ce100

// @f4 0x1421ce150
namespace f4m_1421ce150 {
namespace Scaleform {
namespace Render {

enum StateType {
    StateType_Unknown = 0,
    StateType_Blend,
    StateType_Filter,
    StateType_Transform
};

namespace StateData {

class Interface {
public:
    virtual void GetTypeSlot() = 0;  // vtable entry keeps Type at offset 8
    StateType Type;                  // offset 8

    StateType GetType() const;
};

} // namespace StateData
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421ce150
Scaleform::Render::StateType Scaleform::Render::StateData::Interface::GetType() const
{
    return Type;
}
}   // namespace f4m_1421ce150

// @f4 0x1421ce160
namespace f4m_1421ce160 {
struct TaggedPtr_1421ce160
{
    uint64_t unk00;
    uint32_t unk08;
};

uint32_t FUN_1421ce160(const uint64_t* holder)
{
    uint64_t tagged = *holder;
    TaggedPtr_1421ce160* ptr = (TaggedPtr_1421ce160*)(tagged & ~(uint64_t)1);
    if (ptr != 0)
        return ptr->unk08;
    return 0;
}
}   // namespace f4m_1421ce160

// @f4 0x1421ce170
namespace f4m_1421ce170 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1421ce170()
{
    return 1;
}
}   // namespace f4m_1421ce170

// @f4 0x1421ce180
namespace f4m_1421ce180 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_1421ce180()
{
    return 3;
}
}   // namespace f4m_1421ce180

// @f4 0x1421ce190
namespace f4m_1421ce190 {
// Fixed result: always reports four.
int FUN_1421ce190()
{
    return 4;
}
}   // namespace f4m_1421ce190

// @f4 0x1421ce1a0
namespace f4m_1421ce1a0 {
// Returns the immutable state-type discriminator for the scale-9 state.
// src: PC_PDB_2019 0x1421ce1a0
int FUN_1421ce1a0()
{
    return 10;
}
}   // namespace f4m_1421ce1a0

// @f4 0x1421ce1b0
namespace f4m_1421ce1b0 {
// Returns the static StateType for ProjectionMatrix3DState.
int FUN_1421ce1b0()
{
    return 6;
}
}   // namespace f4m_1421ce1b0

// @f4 0x1421ce1c0
namespace f4m_1421ce1c0 {
namespace Scaleform { namespace Render {
enum StateType { ViewMatrix3D = 2 };
class ViewMatrix3DState { public: static StateType GetType_Static(); };
// src: PC_PDB_2019 0x1421ce1c0
StateType ViewMatrix3DState::GetType_Static() { return ViewMatrix3D; }
} }
}   // namespace f4m_1421ce1c0

// @f4 0x1421ce1d0
namespace f4m_1421ce1d0 {
// src: PC_PDB_2019 0x1421ce1d0
namespace Scaleform {
namespace Render {
enum StateType {
    StateType_None = 0
};
} // namespace Render
} // namespace Scaleform

Scaleform::Render::StateType FUN_1421ce1d0()
{
    return (Scaleform::Render::StateType)7;
}
}   // namespace f4m_1421ce1d0

// @f4 0x1421ce1e0
namespace f4m_1421ce1e0 {
namespace Scaleform {
namespace Render {

enum StateType {
    StateType_Color = 1,
    StateType_ViewMatrix3D = 5,
};

class ViewMatrix3DState {
public:
    static StateType FUN_1421ce1e0();
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1421ce1e0
Scaleform::Render::StateType Scaleform::Render::ViewMatrix3DState::FUN_1421ce1e0()
{
    return StateType_ViewMatrix3D;
}
}   // namespace f4m_1421ce1e0

// @f4 0x1421ce1f0
namespace f4m_1421ce1f0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1421ce1f0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1421ce1f0()
{
    return form;
}
}   // namespace f4m_1421ce1f0

// @f4 0x1421ce200
namespace f4m_1421ce200 {
namespace Scaleform {
namespace Render {

template <typename T>
class Matrix3x4 {
public:

    T M[3][4];
};

enum StateType {
    State_None,
    State_1,
    State_2,
    State_3,
    State_4,
    State_ViewMatrix3D
};

// A matrix shared by count.
class Matrix3FRef {
public:
    virtual ~Matrix3FRef();

    int RefCount;
    int unk0C;
    Matrix3x4<float> M;
};

class State {
public:
    virtual ~State();
};

// The state holding the view matrix of a 3D subtree.
class ViewMatrix3DState : public State {
public:
    const Matrix3FRef* GetViewMatrix3D() const { return ViewMatrix3D; }

    Matrix3FRef* ViewMatrix3D;
};

class StateBag {
public:
    const State* GetState(StateType type) const;
};

namespace ContextImpl {

class EntryData {
public:
    virtual ~EntryData();
};

struct SnapshotPage {
    char unk00[0x28];
    EntryData* pData[1];
};

struct EntryPage;

// An item managed by a render context; items live in page-aligned blocks.
class Entry {
public:
    inline const EntryData* getReadOnlyData() const;

    char unk00[0x38];
};

struct EntryPage {
    char unk00[0x20];
    SnapshotPage* pSnapshotPage;
    char unk28[0x10];
    Entry Entries[1];
};

inline const EntryData* Entry::getReadOnlyData() const
{
    EntryPage* ppage = reinterpret_cast<EntryPage*>(reinterpret_cast<size_t>(this) & ~static_cast<size_t>(0xFFF));
    return ppage->pSnapshotPage->pData[static_cast<unsigned>(this - ppage->Entries)];
}

}

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        char unk08[0x38];
        StateBag States;
    };

    const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(getReadOnlyData()); }

    template <class S>
    const S* GetState() const
    {
        return static_cast<const S*>(GetReadOnlyData()->States.GetState(State_ViewMatrix3D));
    }

    bool GetViewMatrix3D(Matrix3x4<float>* mat) const;
};

// src: PC_PDB_2019 0x1421ce200
bool TreeNode::GetViewMatrix3D(Matrix3x4<float>* mat) const
{
    const ViewMatrix3DState* state = GetState<ViewMatrix3DState>();
    if (!state) {
        return false;
    }
    *mat = Matrix3x4<float>(state->GetViewMatrix3D()->M);
    return true;
}

}
}
}   // namespace f4m_1421ce200

// @f4 0x1421ce370
namespace f4m_1421ce370 {
struct Context_1421ce370 {
    uint8_t unk00[0x28];
    void* unk28;
};

struct State_1421ce370 {
    uint8_t unk00[0x08];
    uint64_t counter;
    uint8_t unk10[0x10];
    void* owner;
};

void* FUN_142141880(Context_1421ce370* context, int type);
bool FUN_1421ce3e0(void* target, void* arg, State_1421ce370* state);
void FUN_142141140(Context_1421ce370* context);

bool FUN_1421ce370(Context_1421ce370* context, void* arg, State_1421ce370* state)
{
    void* object = FUN_142141880(context, 0x100);
    bool result = FUN_1421ce3e0((uint8_t*)object + 0x90, arg, state);
    if (result)
    {
        ++state->counter;
        state->owner = context;
        if (context->unk28 == 0)
            FUN_142141140(context);
    }
    return result;
}
}   // namespace f4m_1421ce370

// @f4 0x1421ce3e0
namespace f4m_1421ce3e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.cpp, TreeNodeArray::Insert
// src: PC_PDB_2019 0x1421ce3e0

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09(); virtual void* v0a(); virtual void* v0b();
    virtual void Free(void* memory);
    virtual void* v0d();
    virtual void* AllocAutoHeap(void* owner, size_t size, void* info);
};
extern IMemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace Render {

typedef size_t UPInt;

class TreeNode;

class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple - 1
    };

    struct ArrayData
    {
        int RefCount;
        UPInt        Size;
        TreeNode*    pNodes[FirstNodeSize];

        void Release()
        {
            if ((_InterlockedExchangeAdd((long*)&RefCount, -1) - 1) == 0)
                DAT_146577eb0->Free(this);
        }
    };

    union {
        TreeNode* pNodes[FixedStoreSize];
        UPInt     pData[FixedStoreSize];
    };

    static bool       hasArrayDataBit(UPInt data) { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)     { return (ArrayData*)(data & ~(UPInt)1); }

    bool       hasArrayData() const { return hasArrayDataBit(pData[0]); }
    ArrayData* getArrayData() const { return toArrayData(pData[0]); }
    UPInt      getCapacity() const  { return pData[1]; }

    void setArrayData(ArrayData* data, UPInt capacity = 0)
    {
        pData[0] = ((UPInt)data) | 1;
        pData[1] = capacity;
    }

    UPInt roundUpSize(UPInt size)
    {
        return FirstNodeSize + ((size - FirstNodeSize + RoundMask) & ~((UPInt)RoundMask));
    }
    UPInt calcIncreasedCapacity(UPInt oldSize)
    { return roundUpSize(oldSize + (oldSize >> 1)); }

    ArrayData* allocByCapacity(UPInt capacity, UPInt size)
    {
        UPInt allocSize = sizeof(ArrayData) + sizeof(TreeNode*) * (capacity - FirstNodeSize);
        ArrayData* pdata = (ArrayData*)DAT_146577eb0->AllocAutoHeap(this, allocSize, 0);
        if (pdata)
        {
            pdata->RefCount = 1;
            pdata->Size = size;
        }
        return pdata;
    }

    bool Insert(UPInt index, TreeNode* node);
};

bool TreeNodeArray::Insert(UPInt index, TreeNode* node)
{
    if (!pNodes[0])
    {
        pNodes[0] = node;
        return true;
    }
    if (!hasArrayData())
    {
        if (pNodes[1] == 0)
        {
            if (index == 0)
                pNodes[1] = pNodes[0];
            pNodes[index] = node;
        }
        else
        {
            UPInt      capacity = calcIncreasedCapacity(2);
            ArrayData* data = allocByCapacity(capacity, 3);
            if (!data)
                return false;

            switch (index)
            {
            case 0:
                data->pNodes[1] = pNodes[0];
                *(((TreeNode**)data->pNodes) + 2) = pNodes[1];
                break;
            case 1:
                data->pNodes[0] = pNodes[0];
                *(((TreeNode**)data->pNodes) + 2) = pNodes[1];
                break;
            case 2:
                data->pNodes[0] = pNodes[0];
                data->pNodes[1] = pNodes[1];
            default:
                break;
            }
            data->pNodes[index] = node;
            setArrayData(data, capacity);
        }
        return true;
    }

    ArrayData* data = getArrayData();
    if (((data->Size + 1) <= getCapacity()))
    {
        for (UPInt j = data->Size; j > index; j--)
            data->pNodes[j] = data->pNodes[j - 1];
        data->pNodes[index] = node;
        data->Size++;
    }
    else
    {
        UPInt      newCapacity = calcIncreasedCapacity(data->Size);
        ArrayData* newData = allocByCapacity(newCapacity, data->Size + 1);
        if (!newData)
            return false;

        if (index > 0)
            memcpy(newData->pNodes, data->pNodes, index * sizeof(TreeNode*));
        newData->pNodes[index] = node;
        if (index < data->Size)
            memcpy(newData->pNodes + index + 1, data->pNodes + index,
                   (data->Size - index) * sizeof(TreeNode*));

        data->Release();
        setArrayData(newData, newCapacity);
    }

    return true;
}

}}
}   // namespace f4m_1421ce3e0

// @f4 0x1421ce600
namespace f4m_1421ce600 {
struct HandleResult_1421cdc60;

struct HeapPageLookup_1421ce600;

struct HeapRegion_1421ce600 {
    uint8_t unk00[0x20];
    HeapPageLookup_1421ce600* lookup;  
};

struct HeapPageLookup_1421ce600 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct SlotOwner_1421ce600 {
    uint8_t unk00[0x40];
    uint8_t container[1];              
};

struct LookupResult_1421ce600 {
    uint8_t unk00[8];
    struct LookupInner_1421ce600* inner; 
};

struct LookupInner_1421ce600 {
    uint8_t unk00[0x1c];
    uint8_t value;                     
};
HandleResult_1421cdc60* FUN_1421cb880(void*,int);

uint8_t FUN_1421ce600(void* block)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion_1421ce600* region = (HeapRegion_1421ce600*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    SlotOwner_1421ce600* owner = (SlotOwner_1421ce600*)region->lookup->slots[(uint32_t)index];
    LookupResult_1421ce600* result = (LookupResult_1421ce600*)FUN_1421cb880(owner->container, 7);
    if (result != 0)
        return result->inner->value;
    return 0;
}
}   // namespace f4m_1421ce600

// @f4 0x1421cea30
namespace f4m_1421cea30 {
namespace Scaleform {
namespace Render {

namespace ContextImpl {
class Entry
{
public:
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper() throw();
private:
    uint64_t pad;
    uint64_t RefCount;
};
}

class TreeContainer;

class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData
    {
    public:
        virtual void ReleaseNodes() const;
        char pad08[0x90 - 0x08];
    };

    char pad10[0x20 - 0x10];
    TreeNode* pParent;                  // 0x20
};

class TreeNodeArray
{
public:
    struct HeapData
    {
        uint64_t pad;
        uint64_t Size;
        TreeNode* Items[1];
    };

    bool IsHeap() const { return (Value & 1) != 0; }
    HeapData* GetHeap() const { return (HeapData*)(Value & ~(uint64_t)1); }

    uint64_t GetSize() const
    {
        if (!Value)
            return 0;
        if (IsHeap())
            return GetHeap()->Size;
        return (uint64_t)(Second != 0) + 1;
    }
    TreeNode* const* GetData() const
    {
        if (IsHeap())
            return GetHeap()->Items;
        return (TreeNode* const*)&Value;
    }

    uint64_t Value;
    TreeNode* Second;
};

class TreeContainer
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        virtual void ReleaseNodes() const;

        TreeNodeArray Children;         // 0x90
    };
};

// src: PC_PDB_2019 0x1421cea30
void TreeContainer::NodeData::ReleaseNodes() const
{
    uint64_t count = Children.GetSize();
    if (count)
    {
        TreeNode* const* data = Children.GetData();
        while (count--)
        {
            (*data)->pParent = 0;
            (*data)->Release();
            ++data;
        }
    }
    TreeNode::NodeData::ReleaseNodes();
}

}
}
}   // namespace f4m_1421cea30

// @f4 0x1421ceae0
namespace f4m_1421ceae0 {
struct Context_1421ce370;
struct HandleResult_1421cdc60;
HandleResult_1421cdc60* FUN_1421cb880(void*,int);
void* FUN_142141880(Context_1421ce370*,int);
void FUN_1421cb9e0(void *object, int value);
void FUN_1421cb960(void *object);

struct Node_1421ceae0
{
    uint8_t unk00[0x0a];
    uint16_t flags;
    uint8_t unk0c[0x34];
    uint8_t payload[1];
};

void FUN_1421ceae0(Node_1421ceae0 *node)
{
    uint8_t bits = (uint8_t)(node->flags >> 4);
    if (bits & 1)
    {
        Node_1421ceae0 *child = (Node_1421ceae0 *)FUN_1421cb880(node->payload, 4);
        if (child)
        {
            void *owner = *(void **)((uint8_t *)child + 8);
            Node_1421ceae0 *result = (Node_1421ceae0 *)FUN_142141880((Context_1421ce370*)owner, 0x80);
            *(uint64_t *)(*(uint8_t **)((uint8_t *)child + 8) + 0x20) = 0;
            result->flags &= 0xffdf;
            FUN_1421cb9e0(result->payload, 9);
        }
    }
    FUN_1421cb960(node->payload);
}
}   // namespace f4m_1421ceae0

// @f4 0x1421ceb60
namespace f4m_1421ceb60 {
// src: PC_PDB_2019 0x1421ceb60 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        class TreeNode;

        // src: PDB 1.10.155 (class, members pData, GetMultipleAt, Remove)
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

            TreeNode* const* GetMultipleAt(size_t index) const;
            bool Remove(size_t index, size_t count);
        };

        TreeNode* const* TreeNodeArray::GetMultipleAt(size_t index) const
        {
            TreeNode* const* nodes;

            if (!pNodes[0])
            {
                if (index == 0)
                    return 0;
            }

            if (hasArrayData())
            {
                ArrayData* data = getArrayData();
                nodes = data->pNodes;
            }
            else
            {
                nodes = pNodes;
            }
            return nodes + index;
        }

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class, member DataTail; getWritableData)
            class EntryData
            {
            public:
                unsigned char unknown000[0x90];
            };

            // src: PDB 1.10.155 (class, members RefCount, pParent, PNode; AddToPropagate, SetParent, Release)
            class Entry
            {
            public:
                struct PropagateNode
                {
                    PropagateNode* pPrev;
                    PropagateNode* pNext;

                    bool IsAdded() const { return pPrev != 0; }
                };

                void AddToPropagate() { if (!PNode.IsAdded()) addToPropagateImpl(); }
                Entry* GetParent() const { return pParent; }
                void SetParent(Entry* parent) { pParent = parent; }
                void Release() { if (--RefCount == 0) destroyHelper(); }

            protected:
                void destroyHelper();
                void addToPropagateImpl();
                EntryData* getWritableData(unsigned changeBits);

                void* pPrev;
                size_t RefCount;
                void* pNative;
                void* pRenderer;
                Entry* pParent;
                PropagateNode PNode;
            };
        }

        // src: PDB 1.10.155 (class, base Entry)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PDB 1.10.155 (enumeration, the value this function uses)
        enum ChangeBits
        {
            Change_ChildRemove = 0x00000200
        };

        // src: PDB 1.10.155 (class, base TreeNode, nested NodeData with Children, Remove)
        class TreeContainer : public TreeNode
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                TreeNodeArray Children;
            };

            void Remove(size_t index, size_t count);

        private:
            NodeData* GetWritableData(unsigned cb) { return (NodeData*)getWritableData(cb); }
        };

        void TreeContainer::Remove(size_t index, size_t count)
        {
            if (count == 0)
                return;
            NodeData* pdata = GetWritableData(Change_ChildRemove);

            TreeNode* const* pn = pdata->Children.GetMultipleAt(index);
            size_t c = count;
            while (c--)
            {
                (*pn)->SetParent(0);
                (*pn)->Release();
                pn++;
            }
            AddToPropagate();
            pdata->Children.Remove(index, count);
        }
    }
}
}   // namespace f4m_1421ceb60

// @f4 0x1421cec30
namespace f4m_1421cec30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421cec30
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class EntryData
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        int    RefCount;
        UPInt           Size;
        TreeNode*       pNodes[FirstNodeSize];
        void Release()
        {
            if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
    UPInt       getCapacity() const   { return pData[1]; }
    void        setArrayData(ArrayData* data, UPInt capacity = 0)
    {
        pData[0] = ((UPInt)data) | 1;
        pData[1] = capacity;
    }
    void       setCapacity(UPInt capacity) { pData[1] = capacity; }
    UPInt       roundUpSize(UPInt size)
    {
        return FirstNodeSize + ((size - FirstNodeSize + RoundMask) & ~((UPInt)RoundMask));
    }
    UPInt       calcRemoveCapacity(UPInt oldCapacity, UPInt newSize)
    {
        if ((oldCapacity/2 < newSize) || (oldCapacity <= (FirstNodeSize + RoundMultiple*2)))
            return oldCapacity;
        return roundUpSize(newSize);
    }
    ArrayData*  allocByCapacity(UPInt capacity, UPInt size);
public:
    bool        Remove(UPInt index, UPInt count = 1);
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
bool TreeNodeArray::Remove(UPInt index, UPInt count)
{
    if (count == 0)
        return true;
    if (!hasArrayData())
    {
        typedef char assertion_failed___FILE___766[2*!!(FixedStoreSize == 2)-1] ;;
        if (pNodes[1] == 0)
        {
            pNodes[0] = 0;
        }
        else
        {
            if (count == 2)
            {
                pNodes[0] = 0;
                pNodes[1] = 0;
            }
            else
            {
                if (index == 0)
                {
                    pNodes[0] = pNodes[1];
                    pNodes[1] = 0;
                }
                else
                {
                    pNodes[1] = 0;
                }
            }
        }
        return true;
    }
    ArrayData* data = getArrayData();
    UPInt      newSize = data->Size - count;
    if (newSize <= 1)
    {
        if (newSize == 1)
        {
            if (index != 0)
                pNodes[0] = data->pNodes[0];
            else
                pNodes[0] = data->pNodes[index+count];
        }
        else
        {
            pNodes[0] = 0;
        }
        pNodes[1] = 0;
        data->Release();
        return true;
    }
    UPInt newCapacity;
    if (getCapacity())
    {
        newCapacity = calcRemoveCapacity(getCapacity(), newSize);
    }
    else
    {
        newCapacity = roundUpSize(newSize);
    }
    if (newCapacity != getCapacity())
    {
        ArrayData* newData = allocByCapacity(newCapacity, newSize);
        if (!newData)
            return false;
        if (index > 0)
            memcpy(newData->pNodes, data->pNodes, index * sizeof(TreeNode*));
        if ((index+count) < data->Size)
            memcpy(newData->pNodes + index, data->pNodes + index + count,
                   (data->Size - index - count) * sizeof(TreeNode*));
        data->Release();
        setArrayData(newData, newCapacity);
    }
    else
    {
        for(UPInt j = index; j < newSize; j++)
            data->pNodes[j] = data->pNodes[j+count];
        data->Size = newSize;
        setCapacity(newCapacity);
    }
    return true;
}
}}
}   // namespace f4m_1421cec30

// @f4 0x1421cee20
namespace f4m_1421cee20 {
namespace Scaleform { namespace Render
{
    typedef size_t UPInt;

    enum StateType
    {
        State_BlendMode = 1
    };

    class State;

    namespace StateData
    {
        class Interface;
    }

    class StateBag
    {
    public:
        void SetStateVoid(StateData::Interface* pi, void* data);
        bool RemoveState(StateType state);
    };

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
            uint32_t unk0C;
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
        Change_Visible = 0x4,
        Change_State_BlendMode = 0x20000
    };

    enum BlendMode
    {
        Blend_None = 0
    };

    // BlendState's StateData::Interface, not yet named in the shared symbol map.
    extern StateData::Interface DAT_146591ad0;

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
        void SetBlendMode(BlendMode mode);
    };

    // src: PC_PDB_2019 0x1421cee20
    void TreeNode::SetBlendMode(BlendMode mode)
    {
        NodeData* data = GetWritableData<NodeData>(Change_State_BlendMode);
        if (mode != Blend_None)
            data->States.SetStateVoid(&DAT_146591ad0, reinterpret_cast<void*>(static_cast<UPInt>(mode)));
        else
            data->States.RemoveState(State_BlendMode);
        addToPropagate();
    }
} }
}   // namespace f4m_1421cee20

// @f4 0x1421cee90
namespace f4m_1421cee90 {
extern uint64_t FUN_142141880(uint64_t, uint64_t);

void FUN_1421cee90(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  if ((*(uint16_t *)
        (*(int64_t *)
          (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +
          ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8)
        + 10) & 0xc) != argument2) {
    value1 = FUN_142141880((uint64_t)(argument1), (uint64_t)(0x20));
    *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) & 0xfff3;
    *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) | (uint16_t)argument2;
  }
  return;
}
}   // namespace f4m_1421cee90
