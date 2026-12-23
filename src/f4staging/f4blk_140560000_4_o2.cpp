// src/f4staging/f4blk_140560000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405640f0
namespace f4m_1405640f0 {
// The parent slots of an equip slot.
template <class T>
class SlotArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    T operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
    T* GetData() const { return pData; }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// src: PC_PDB_2019 (BGSEquipSlot: parent slots at 0x20, flags at 0x38)
class BGSEquipSlot
{
public:
    enum
    {
        FLAG_USE_ALL_PARENTS = 1 << 1,
    };

    bool CheckForSlotConflict(const BGSEquipSlot* apSlot) const;

    // Whether this slot is the given slot or descends from it.
    bool UsesSlot(const BGSEquipSlot* apSlot, bool abCheckFlags) const
    {
        bool bUses = false;
        if (apSlot && !(abCheckFlags && (iFlags & FLAG_USE_ALL_PARENTS)))
        {
            if (this == apSlot)
                return true;
            for (unsigned int i = 0; !bUses && i < kParentSlots.GetSize(); ++i)
                bUses = kParentSlots[i]->UsesSlot(apSlot, abCheckFlags);
        }
        return bUses;
    }

    char cData00[0x20];
    SlotArray<BGSEquipSlot*> kParentSlots;   // 0x20
    unsigned int iFlags;                     // 0x38
};

// Whether the two slots overlap: one uses the other, or one of this slot's parents conflicts with it.
// src: PC_PDB_2019 0x1405640f0
bool BGSEquipSlot::CheckForSlotConflict(const BGSEquipSlot* apCheckSlot) const
{
    bool bConflict = false;
    if (apCheckSlot)
    {
        if (apCheckSlot->UsesSlot(this, false))
            bConflict = true;
        else
        {
            const unsigned int uiCount = kParentSlots.GetSize();
            for (unsigned int i = 0; !bConflict && i < uiCount; ++i)
            {
                const unsigned __int64 uiSlot = i;   // Q14: the index goes through a 64-bit copy, which gives the game's register choice
                bConflict = kParentSlots.GetData()[uiSlot]->CheckForSlotConflict(apCheckSlot);
            }
        }
    }
    return bConflict;
}
}   // namespace f4m_1405640f0

// @f4 0x1405641b0
namespace f4m_1405641b0 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BGSEquipSlot : public TESForm {
    enum { kParentsOptional = 1 << 1 };
    BSTArray<BGSEquipSlot*> parentSlots;
    uint32_t flags;
    bool ParentsOptional() const { return (flags & kParentsOptional) != 0; }
public:
    bool UsesSlot(const BGSEquipSlot* slot, bool skipOptional) const;
};

// src: PC_PDB_2019 0x1405641b0
bool BGSEquipSlot::UsesSlot(const BGSEquipSlot* slot, bool skipOptional) const
{
    bool found = false;
    if (slot && !(skipOptional && ParentsOptional())) {
        if (this == slot) {
            found = true;
        } else {
            const uint32_t count = parentSlots.size;
            for (uint32_t i = 0; !found && i < count; ++i)
                found = parentSlots[i]->UsesSlot(slot, skipOptional);
        }
    }
    return found;
}
}   // namespace f4m_1405641b0

// @f4 0x140564240
namespace f4m_140564240 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

};

class ActorValueInfo;
class BGSEquipSlot;

// The filter lambda of GetBaseSlotCount: every base slot counts.
class lambda_66cf65372dc918686e805cfc236044ff
{
public:
    bool operator()(const BGSEquipSlot* apSlot) const { return true; }
};

// The counting lambda of GetBaseSlotCount.
class lambda_ca0843d6e0031d7967a0b62a5197786b
{
public:
    BSContainer::ForEachResult operator()(const BGSEquipSlot* apSlot) const
    {
        ++ruiCount;
        return BSContainer::Continue;
    }

    unsigned int& ruiCount;
};

// src: PC_PDB_2019 (BGSEquipSlot, 72 bytes)
class BGSEquipSlot
{
public:
    unsigned int GetBaseSlotCount() const;

    // BGSEquipSlot::ForEachBaseSlot<lambda_66cf..., lambda_ca08...>
    BSContainer::ForEachResult FUN_1405652e0(const lambda_66cf65372dc918686e805cfc236044ff& arFilter,
                                             const lambda_ca0843d6e0031d7967a0b62a5197786b& arFunctor) const;

    char cTESForm[0x20];
    BSTArray<BGSEquipSlot*> ParentSlotA;
    unsigned int uiFlags;
    unsigned int uiPad3C;
    ActorValueInfo* pConditionActorValue;
};

// How many base slots (slots without parents) this slot covers.
// src: PC_PDB_2019 0x140564240
unsigned int BGSEquipSlot::GetBaseSlotCount() const
{
    unsigned int uicount = 0;
    const lambda_ca0843d6e0031d7967a0b62a5197786b kCount = { uicount };
    const lambda_66cf65372dc918686e805cfc236044ff kFilter = {};
    if (ParentSlotA.size != 0)
    {
        for (BSTArray<BGSEquipSlot*>::const_iterator it = ParentSlotA.begin(), itEnd = ParentSlotA.end(); it != itEnd; ++it)
        {
            if ((*it)->FUN_1405652e0(kFilter, kCount) != BSContainer::Continue)
                break;
        }
    }
    else
        kCount(this);
    return uicount;
}
}   // namespace f4m_140564240

// @f4 0x1405642f0
namespace f4m_1405642f0 {
// addr: 0x1405642f0
// src: public PC_PDB_2019 0x1405642f0 BGSEquipSlot::GetBaseSlotIndex

enum ForEachResult_1405642f0
{
    kStop_1405642f0 = 0,
    kContinue_1405642f0 = 1
};

class BGSEquipSlot_1405642f0;

struct EquipSlotArray_1405642f0
{
    BGSEquipSlot_1405642f0** pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;

    bool empty() const { return uiSize == 0; }
    BGSEquipSlot_1405642f0** begin() const { return empty() ? 0 : pData; }
    BGSEquipSlot_1405642f0** end() const { return empty() ? 0 : pData + uiSize; }
};

struct SlotFlag_1405642f0
{
    bool bValue;
};

struct BaseSlotIndexFunctor_1405642f0
{
    ForEachResult_1405642f0 operator()(const BGSEquipSlot_1405642f0* apSlot) const
    {
        ++*puiIndex;
        return apSlot != *ppEquipSlot ? kContinue_1405642f0 : kStop_1405642f0;
    }

    unsigned int* puiIndex;
    const BGSEquipSlot_1405642f0** ppEquipSlot;
};

ForEachResult_1405642f0 FUN_140565630(const BGSEquipSlot_1405642f0* apSlot, SlotFlag_1405642f0& arFlag, BaseSlotIndexFunctor_1405642f0& arFunctor);

class BGSEquipSlot_1405642f0
{
public:
    char pad00[0x20];
    EquipSlotArray_1405642f0 ParentSlotA;
    unsigned int uiFlags;
    void* pConditionActorValue;

    unsigned int FUN_1405642f0(const BGSEquipSlot_1405642f0* apEquipSlot) const;

    ForEachResult_1405642f0 ForEachBaseSlot(SlotFlag_1405642f0& arFlag, BaseSlotIndexFunctor_1405642f0& arFunctor) const
    {
        if (!ParentSlotA.empty())
        {
            ForEachResult_1405642f0 eResult = kContinue_1405642f0;
            BGSEquipSlot_1405642f0** it = ParentSlotA.begin();
            BGSEquipSlot_1405642f0** itEnd = ParentSlotA.end();
            for (; it != itEnd; ++it)
            {
                eResult = FUN_140565630(*it, arFlag, arFunctor);
                if (eResult != kContinue_1405642f0)
                {
                    break;
                }
            }
            return eResult;
        }
        return arFunctor(this);
    }
};

unsigned int BGSEquipSlot_1405642f0::FUN_1405642f0(const BGSEquipSlot_1405642f0* apEquipSlot) const
{
    unsigned int uiindex = 0;
    BaseSlotIndexFunctor_1405642f0 kFunctor;
    kFunctor.puiIndex = &uiindex;
    kFunctor.ppEquipSlot = &apEquipSlot;
    SlotFlag_1405642f0 kFlag = SlotFlag_1405642f0();
    if (ForEachBaseSlot(kFlag, kFunctor) == kStop_1405642f0)
    {
        return uiindex - 1;
    }
    return static_cast<unsigned int>(-1);
}
}   // namespace f4m_1405642f0

// @f4 0x1405643b0
namespace f4m_1405643b0 {
// addr: 0x1405643b0
// src: public symbol name, PC_PDB_2019 0x1405643b0

// BGSEquipSlot::GetBaseSlot(auiSlotIndex)

class BGSEquipSlot_1405643b0;

// array of parent slots
struct EquipSlotArray_1405643b0
{
    BGSEquipSlot_1405643b0** pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;

    bool empty() const { return uiSize == 0; }
    BGSEquipSlot_1405643b0** begin() const { return empty() ? 0 : pData; }
    BGSEquipSlot_1405643b0** end() const { return empty() ? 0 : pData + uiSize; }
};

struct SlotFlag_1405643b0
{
    bool bValue;
};

// captures of the visitor: the result slot and the remaining index
struct BaseSlotFunctor_1405643b0
{
    BGSEquipSlot_1405643b0** ppequipSlot;
    unsigned int* puicurrentSlotIndex;
};

// recursive visit of one parent slot
int FUN_1405653a0(BGSEquipSlot_1405643b0* apSlot, SlotFlag_1405643b0& arFlag, BaseSlotFunctor_1405643b0& arFunctor);

class BGSEquipSlot_1405643b0
{
public:
    char pad00[0x20];
    EquipSlotArray_1405643b0 parentSlots;
    unsigned int uiFlags;
    void* pConditionActorValue;

    BGSEquipSlot_1405643b0* FUN_1405643b0(unsigned int auiSlotIndex);

    int ForEachBaseSlot(SlotFlag_1405643b0& arFlag, BaseSlotFunctor_1405643b0& arFunctor)
    {
        if (!parentSlots.empty())
        {
            BGSEquipSlot_1405643b0** it = parentSlots.begin();
            BGSEquipSlot_1405643b0** itEnd = parentSlots.end();
            for (; it != itEnd; ++it)
            {
                if (FUN_1405653a0(*it, arFlag, arFunctor) != 1)
                {
                    return 0;
                }
            }
            return 1;
        }
        *arFunctor.ppequipSlot = (*arFunctor.puicurrentSlotIndex == 0) ? this : 0;
        return 1;
    }
};

BGSEquipSlot_1405643b0* BGSEquipSlot_1405643b0::FUN_1405643b0(unsigned int auiSlotIndex)
{
    BGSEquipSlot_1405643b0* pequipSlot = 0;
    unsigned int uicurrentSlotIndex = auiSlotIndex;
    BaseSlotFunctor_1405643b0 functor;
    functor.ppequipSlot = &pequipSlot;
    functor.puicurrentSlotIndex = &uicurrentSlotIndex;
    SlotFlag_1405643b0 flag = SlotFlag_1405643b0();
    ForEachBaseSlot(flag, functor);
    return pequipSlot;
}
}   // namespace f4m_1405643b0

// @f4 0x140564470
namespace f4m_140564470 {
struct TreeNode;

struct LeafCounter
{
    uint32_t* count;  // 00
};

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TreeNode** begin() { return size == 0 ? 0 : static_cast<TreeNode**>(data); }
    TreeNode** end() { return size == 0 ? 0 : static_cast<TreeNode**>(data) + size; }
};

struct LeafFilter {};
int FUN_140565890(TreeNode* node, const LeafFilter& filter, LeafCounter& counter);

struct TreeNode
{
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    void* unk18;  // 18
    NodeArray children;  // 20
    uint32_t flags;  // 38

    uint32_t FUN_140564470();
};

// Visits the leaves below a node, stopping when a visit returns something other than 1.
inline int VisitLeaves(TreeNode* node, const LeafFilter& filter, LeafCounter& counter)
{
    int result = 1;
    if (node->children.size == 0 || (node->flags & 1))
        ++*counter.count;
    else
    {
        for (TreeNode* child : node->children)
        {
            result = FUN_140565890(child, filter, counter);
            if (result != 1)
                break;
        }
    }
    return result;
}

// Counts the leaves below this node; a node without children (or marked as a leaf) counts as one.
uint32_t TreeNode::FUN_140564470()
{
    uint32_t count = 0;
    LeafCounter counter = { &count };
    VisitLeaves(this, LeafFilter(), counter);
    return count;
}
}   // namespace f4m_140564470

// @f4 0x140564530
namespace f4m_140564530 {
enum ForEachResult_140564530
{
    kStop_140564530 = 0,
    kContinue_140564530 = 1
};

class BGSEquipSlot_140564530;

struct EquipSlotArray_140564530
{
    BGSEquipSlot_140564530** pData;
    uint8_t pad8[0x8];
    unsigned int uiSize;

    bool empty() const { return uiSize == 0; }
    BGSEquipSlot_140564530** begin() const { return empty() ? 0 : pData; }
    BGSEquipSlot_140564530** end() const { return empty() ? 0 : pData + uiSize; }
};

struct SlotFlag_140564530
{
    bool bValue;
};

struct BaseSlotIndexFunctor_140564530
{
    unsigned int* puiIndex;
    const BGSEquipSlot_140564530** ppEquipSlot;
};

extern "C" ForEachResult_140564530 FUN_1405659f0(const BGSEquipSlot_140564530* apSlot, SlotFlag_140564530& arFlag, BaseSlotIndexFunctor_140564530& arFunctor);

class BGSEquipSlot_140564530
{
public:
    uint8_t pad00[0x20];
    EquipSlotArray_140564530 ParentSlotA;
    unsigned int uiFlags;

    unsigned int FUN_140564530(const BGSEquipSlot_140564530* apEquipSlot) const;

    ForEachResult_140564530 ForEachBaseSlot(SlotFlag_140564530& arFlag, BaseSlotIndexFunctor_140564530& arFunctor) const
    {
        if (ParentSlotA.uiSize != 0 && (uiFlags & 1) == 0)
        {
            ForEachResult_140564530 eResult = kContinue_140564530;
            BGSEquipSlot_140564530** it = ParentSlotA.begin();
            BGSEquipSlot_140564530** itEnd = ParentSlotA.end();
            for (; it != itEnd; ++it)
            {
                eResult = FUN_1405659f0(*it, arFlag, arFunctor);
                if (eResult != kContinue_140564530)
                {
                    break;
                }
            }
            return eResult;
        }
        arFunctor.puiIndex[0] = arFunctor.puiIndex[0] + 1;
        return this == *arFunctor.ppEquipSlot ? kStop_140564530 : kContinue_140564530;
    }
};

unsigned int BGSEquipSlot_140564530::FUN_140564530(const BGSEquipSlot_140564530* apEquipSlot) const
{
    unsigned int uiindex = 0;
    BaseSlotIndexFunctor_140564530 kFunctor;
    kFunctor.puiIndex = &uiindex;
    kFunctor.ppEquipSlot = &apEquipSlot;
    SlotFlag_140564530 kFlag = SlotFlag_140564530();
    if (ForEachBaseSlot(kFlag, kFunctor) == kStop_140564530)
    {
        return uiindex - 1;
    }
    return static_cast<unsigned int>(-1);
}
}   // namespace f4m_140564530

// @f4 0x1405645f0
namespace f4m_1405645f0 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class BGSEquipSlot;
struct SlotTraversalCheck {};
struct SlotIndexVisitor {
 const BGSEquipSlot*& result;unsigned int& remaining;
};
BSContainer::ForEachResult FUN_140565930(const BGSEquipSlot*,const SlotTraversalCheck&,const SlotIndexVisitor&);
template<class T>class BSTArray {
 BSTArrayHeapAllocator allocator;BSTArrayBase base;
public:
 unsigned int size()const{return base.size;}
 T* begin()const{if(base.size==0)return 0;return static_cast<T*>(allocator.data);}
 T* end()const{if(base.size==0)return 0;return static_cast<T*>(allocator.data)+base.size;}
};
class BGSEquipSlot {
 unsigned char formState[32];
public:
 BSTArray<BGSEquipSlot*> ParentSlotA;
 unsigned int uiFlags;
 const BGSEquipSlot* GetSlot(unsigned int)const;
 void Traverse(const SlotTraversalCheck& check,const SlotIndexVisitor& visitor)const {
  if(ParentSlotA.size()!=0 && !(uiFlags&1)) {
   for(BGSEquipSlot** it=ParentSlotA.begin(),**last=ParentSlotA.end();it!=last;++it) {
    if(FUN_140565930(*it,check,visitor)!=BSContainer::Continue)break;
   }
  } else visitor.result=visitor.remaining--==0?this:0;
 }

};
// src: PC_PDB_2019 0x1405645f0
const BGSEquipSlot* BGSEquipSlot::GetSlot(unsigned int auiSlotIndex)const {
 const BGSEquipSlot* pequipSlot=0;
 unsigned int uicurrentSlotIndex=auiSlotIndex;
 SlotIndexVisitor visitor={pequipSlot,uicurrentSlotIndex};
 SlotTraversalCheck check={};
 Traverse(check,visitor);
 return pequipSlot;
}
}   // namespace f4m_1405645f0

// @f4 0x140564860
namespace f4m_140564860 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BaseSlotFunctor_1405656e0 {};
struct ParentSlotFunctor_1405656e0 {};

class BGSEquipSlot
{
public:
    struct SlotArray
    {
        BGSEquipSlot** pData;
        uint32_t uiCapacity;
        uint32_t uiPad;
        uint32_t uiSize;

        BGSEquipSlot** begin() const
        {
            BGSEquipSlot** p = 0;
            if (uiSize)
                p = pData;
            return p;
        }
        BGSEquipSlot** end() const
        {
            BGSEquipSlot** p = 0;
            if (uiSize)
                p = pData + uiSize;
            return p;
        }
    };

    void* vtable;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    SlotArray ParentSlots;
    uint32_t uiFlags;

    bool GetFlag4() const { return (bool)((uiFlags >> 2) & 1); }
    void SetFlag4(bool abSet)
    {
        if (abSet)
            uiFlags |= 4u;
        else
            uiFlags &= ~4u;
    }
    template <class F>
    BSContainer::ForEachResult ForEachParent(F& f) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (BGSEquipSlot** it = ParentSlots.begin(), **e = ParentSlots.end(); it != e; ++it)
        {
            result = f(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
    BSContainer::ForEachResult FUN_1405656e0(BaseSlotFunctor_1405656e0& a, ParentSlotFunctor_1405656e0& b);
};

struct Lambda_140564860
{
    BSContainer::ForEachResult FUN_140564860(BGSEquipSlot* apForm) const;
};

struct Inner
{
    BaseSlotFunctor_1405656e0* a;
    ParentSlotFunctor_1405656e0* b;
    BSContainer::ForEachResult operator()(BGSEquipSlot* p) const { return p->FUN_1405656e0(*a, *b); }
};

// src: PC_PDB_2019 0x140564860
BSContainer::ForEachResult Lambda_140564860::FUN_140564860(BGSEquipSlot* apForm) const
{
    ParentSlotFunctor_1405656e0 parentFunc = {};
    BaseSlotFunctor_1405656e0 baseFunc = {};
    BSContainer::ForEachResult result;
    if (apForm->ParentSlots.uiSize)
    {
        Inner f = { &baseFunc, &parentFunc };
        result = apForm->ForEachParent(f);
    }
    else
    {
        result = (BSContainer::ForEachResult)!apForm->GetFlag4();
    }
    apForm->SetFlag4(result == BSContainer::kStop);
    return BSContainer::kContinue;
}
}   // namespace f4m_140564860

// @f4 0x140564990
namespace f4m_140564990 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140564990(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140564990

// @f4 0x140564a20
namespace f4m_140564a20 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140564a20(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140564a20

// @f4 0x140564a40
namespace f4m_140564a40 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140564a40(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140564a40

// @f4 0x140564e10
namespace f4m_140564e10 {
// Each element is tested against two values carried by the caller's context.
int FUN_1405659f0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140564e10(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1405659f0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140564e10

// @f4 0x140564e90
namespace f4m_140564e90 {
// Each element is tested against two values carried by the caller's context.
int FUN_1405653a0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140564e90(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1405653a0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140564e90

// @f4 0x140564f10
namespace f4m_140564f10 {
// Each element is tested against two values carried by the caller's context.
int FUN_1405652e0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140564f10(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1405652e0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140564f10

// @f4 0x140564f90
namespace f4m_140564f90 {
// Each element is tested against two values carried by the caller's context.
int FUN_140565890(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140564f90(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140565890(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140564f90
