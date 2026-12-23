// src/f4staging/f4blk_1409e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"

// @f4 0x1409e8210
namespace f4m_1409e8210 {
// src: PC_PDB_2019 0x1409e8210

class MouseMoveEvent {
public:
    uint8_t pad0[0x38];
    int iMouseInputX;
    int iMouseInputY;
};

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFR {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x98];
    float fAngleZ;

    void SetAngleOnReferenceZ(float a) throw();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseRefr(TESObjectREFR* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0) {
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
    }
}

struct RefrHandle { unsigned int m_bits; };

extern "C" {
    bool FUN_14000ab60(RefrHandle const* aHandle, NiPointer<TESObjectREFR>& aOut);
    extern RefrHandle DAT_145a5f970;
    extern float DAT_143759b28;
}

class BSInputEventSingleUser {
public:
    virtual ~BSInputEventSingleUser();
    virtual void vfn_08();
};

namespace BuildABot {
class InputHandler : public BSInputEventSingleUser {
public:
    uint8_t pad0[0x8];
    float fTimeDelta;
    bool bMouseRotation;

    virtual void HandleEvent(MouseMoveEvent const* apEvent) throw();
};

// src: PC_PDB_2019 0x1409e8210
void InputHandler::HandleEvent(MouseMoveEvent const* apEvent) throw()
{
    if (!bMouseRotation)
        return;

    NiPointer<TESObjectREFR> sprobot;
    FUN_14000ab60(&DAT_145a5f970, sprobot);

    TESObjectREFR* refr = sprobot.m_pObject;
    if (refr) {
        float angle = DAT_143759b28 * fTimeDelta * (float)apEvent->iMouseInputX + refr->fAngleZ;
        refr->SetAngleOnReferenceZ(angle);
        ((void (*)(TESObjectREFR*, bool))(*(void***)refr)[0x50])(refr, true);
        releaseRefr(refr);
    }
}
}
}   // namespace f4m_1409e8210

// @f4 0x1409e82c0
namespace f4m_1409e82c0 {
// 0x1409e82c0

struct Elem16 {
    uint64_t a;
    uint64_t b;
};

struct Visitor1 {
    void** out;
};

struct Visitor2 {
    void** out;
    bool* changed;
};

extern "C" uint32_t FUN_1409e9bc0(Visitor1* v, const Elem16* e);
extern "C" uint32_t FUN_1409e9d70(Visitor2* v, const Elem16* e);

struct Container {
    void* pad0;
    Elem16* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    __forceinline const Elem16* begin() const { return size == 0 ? nullptr : data; }
    __forceinline const Elem16* end() const { return size == 0 ? nullptr : data + size; }

    template <class Fn>
    void Visit(Fn& fn) const {
        for (const Elem16* it = begin(), *e = end(); it != e; ++it) {
            if (fn(it) != 1) break;
        }
    }
};

struct F1 { Visitor1 v; uint32_t operator()(const Elem16* e) { return FUN_1409e9bc0(&v, e); } };
struct F2 { Visitor2 v; uint32_t operator()(const Elem16* e) { return FUN_1409e9d70(&v, e); } };

extern "C" void* FUN_1409e82c0(const Container* self) {
    void* result = nullptr;
    {
        Visitor1 v1 = { &result };
        for (const Elem16* it = self->begin(), *end = self->end(); it != end; ++it) {
            if (FUN_1409e9bc0(&v1, it) != 1) break;
        }
    }
    if (result) {
        bool changed;
        Visitor2 v2 = { &result, &changed };
        do {
            changed = false;
            for (const Elem16* it = self->begin(), *end = self->end(); it != end; ++it) {
                if (FUN_1409e9d70(&v2, it) != 1) break;
            }
        } while (changed);
    }
    return result;
}
}   // namespace f4m_1409e82c0

// @f4 0x1409e83d0
namespace f4m_1409e83d0 {
struct Local_1409e83d0
{
    char base[8];                   // 0x00 (initialised by FUN_141b13830)
    void* head;                     // 0x08
    void** self;                    // 0x10
    void* pad18;                    // 0x18
    __m128i zero;                   // 0x20
    uint64_t tail;                  // 0x30
    uint32_t count;                 // 0x38
};

struct Wrapper_1409e83d0
{
    Local_1409e83d0* local;
};

struct Callback_1409e83d0
{
    void* owner;
    uint8_t* result;
};

void FUN_141b13830(Local_1409e83d0* local);
void FUN_1409f1a30(void* source, Wrapper_1409e83d0* wrapper);
void FUN_1409ef4f0(Local_1409e83d0* local, Callback_1409e83d0* callback);
void FUN_1409f2740(Local_1409e83d0* local);

uint8_t FUN_1409e83d0(void* owner, void* source)
{
    uint8_t result = 0;
    Local_1409e83d0 local;
    FUN_141b13830(&local);
    local.head = 0;
    local.self = &local.head;
    local.pad18 = 0;
    local.zero = _mm_setzero_si128();
    local.tail = 0;
    local.count = 0;
    Wrapper_1409e83d0 wrapper;
    wrapper.local = &local;
    FUN_1409f1a30(source, &wrapper);
    Callback_1409e83d0 callback;
    callback.owner = owner;
    callback.result = &result;
    FUN_1409ef4f0(&local, &callback);
    uint8_t r = result;
    FUN_1409f2740(&local);
    return r;
}
}   // namespace f4m_1409e83d0

// @f4 0x1409e8490
namespace f4m_1409e8490 {
struct SelectableEntry_1409e8490 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t selectedIndex;
};

void FUN_1409ee7b0(void* selectionSlot, uint8_t notify);
void FUN_1409e8870(SelectableEntry_1409e8490* entry);

void FUN_1409e8490(SelectableEntry_1409e8490* entry, void* target)
{
    uint32_t found = 0xffffffff;
    uint32_t count = entry->count;
    uint32_t i = 0;
    while (i < count) {
        if (found != 0xffffffff)
            break;
        if (entry->items[i] == target) {
            found = i;
        }
        ++i;
    }
    if (found == 0xffffffff)
        return;
    if (found == entry->selectedIndex)
        return;

    entry->selectedIndex = found;
    FUN_1409ee7b0(&entry->unk08, 1);

    if (entry->items[entry->selectedIndex] != 0)
        return FUN_1409e8870(entry);
}
}   // namespace f4m_1409e8490

// @f4 0x1409e8510
namespace f4m_1409e8510 {
namespace BGSMod { namespace Attachment {
class Mod : public TESForm {};
}}

class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(const TESForm*);
};

namespace BSStringPool { class Entry; }
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return GetData()[index]; }

    void Remove(uint32_t index, uint32_t count) {
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
};

template<class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>&, bool);

template<class T, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& array, const Value& value) {
    uint32_t index = UINT32_MAX;
    for (uint32_t i = 0; i < array.QSize() && index == UINT32_MAX; ++i) {
        if (array[i] == value)
            index = i;
    }
    return index;
}

class BGSKeyword;
class BuildABot {
public:
    class ModTreeNode;
};

class BuildABot::ModTreeNode {
public:
    bool RemoveModsWithoutRecipes();

    void SetSelectedMod(const BGSMod::Attachment::Mod* mod) {
        uint32_t index = Find(AvailableModA, mod);
        if (index != UINT32_MAX && index != SelectedModIdx) {
            SelectedModIdx = index;
            ClearArray(ChildrenA, true);
            if (AvailableModA[SelectedModIdx])
                RebuildChildArray();
        }
    }

private:
    void RebuildChildArray();

    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
};

// src: PC_PDB_2019 0x1409e8510
bool BuildABot::ModTreeNode::RemoveModsWithoutRecipes()
{
    bool removed = false;
    for (int i = AvailableModA.QSize() - 1; i >= 0; --i) {
        if (AvailableModA[i] && !BGSConstructibleObject::FindRecipe(AvailableModA[i])) {
            AvailableModA.Remove(i, 1);
            removed = true;
        }
    }
    if (removed) {
        if (AvailableModA.QSize())
            SetSelectedMod(AvailableModA[0]);
        else
            SelectedModIdx = 0;
    }
    return removed;
}
}   // namespace f4m_1409e8510

// @f4 0x1409e8640
namespace f4m_1409e8640 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);

    void* pData;
};

class TESDataHandler;
extern TESDataHandler* DAT_1458cf080;  // TESDataHandler singleton

namespace BGSMod { namespace Attachment { class Mod; } }

// src: PC_PDB_2019 (class BGSKeyword)
class BGSKeyword
{
public:
    const char* GetDisplayName() const;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator) throw();  // BSTArrayHeapAllocator()
void FUN_141b10d00(BSTArrayBase* apBase) throw();                // BSTArrayBase()

// TESDataHandler::ForEachFormOfType with this file's lambda (inlined body).  src: reasoned name
namespace BuildABot { class ModTreeNode; }

// The captures of the constructor's lambda that collects the mods for one attach point.  src: reasoned name
struct ModTreeNodeAddModsFunctor
{
    const BGSKeyword* pKeyword;
    unsigned char* pIdx;
    BuildABot::ModTreeNode* pNode;
};

void FUN_1409eff00(TESDataHandler* apHandler, int aeFormType, ModTreeNodeAddModsFunctor& arFunctor) throw();

// A BSTArray<T, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout), BSTArray.h parts
template <class T>
struct HeapArray
{
    HeapArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    unsigned int PushBack(const T& aValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != (unsigned int)-1) {
            T* pSlot = (T*)allocator.data + index;
            if (pSlot) {
                *pSlot = aValue;
            }
        }
        return index;
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

namespace BuildABot
{
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aIdx);

    // src: PC_PDB_2019 (class BuildABot::ModTreeNode, 80 bytes)
    class ModTreeNode
    {
    private:
        ModTreeNode(ModTreeNode& arParent, const BGSKeyword& arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry);

    public:
        BSFixedString Name;                                  // 00
        HeapArray<ModTreeNode*> ChildrenA;                   // 08
        HeapArray<const BGSMod::Attachment::Mod*> AvailableModA;  // 20
        ModTreeNode* pParent;                                // 38
        const BGSKeyword* pKeyword;                          // 40
        unsigned int SelectedModIdx;                         // 48
        unsigned char ucIndex;                               // 4c
    };

    // src: PC_PDB_2019 0x1409e8640
    ModTreeNode::ModTreeNode(ModTreeNode& arParent, const BGSKeyword& arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry) :
        Name(arKeyword.GetDisplayName()),
        pParent(&arParent),
        pKeyword(&arKeyword),
        SelectedModIdx(0),
        ucIndex(aIdx)
    {
        if (aAddEmptyAvailableEntry) {
            AvailableModA.PushBack(0);
        }
        {
            ModTreeNodeAddModsFunctor addMod = { &arKeyword, &aIdx, this };
            FUN_1409eff00(DAT_1458cf080, 0x90, addMod);
        }
    }
}
}   // namespace f4m_1409e8640

// @f4 0x1409e8870
namespace f4m_1409e8870 {
// Forward declarations
struct BGSKeyword;

namespace BGSMod {
namespace Attachment {
    struct BGSTypedKeywordValue
    {
        unsigned short KeywordIndex;
    };

    struct BGSAttachParentArray
    {
        void* vptr;
        BGSTypedKeywordValue* pArray;
        unsigned int uiSize;
    };

    struct Mod
    {
        char pad00[0x98];
        BGSAttachParentArray AttachParents;
    };
}
}

namespace BuildABot {
    struct ModTreeNode
    {
        char pad00[0x08];
        BSTArrayHeapAllocator ChildrenA_alloc;
        BSTArrayBase ChildrenA_base;
        BSTArrayHeapAllocator AvailableModA_alloc;
        BSTArrayBase AvailableModA_base;
        ModTreeNode* pParent;
        const BGSKeyword* pKeyword;
        unsigned int SelectedModIdx;
        unsigned char ucIndex;

        void RebuildChildArray();
    };
}

// BGSKeyword::GetTypedKeywordByIndex  // src: PDB 1.10.155
BGSKeyword* FUN_140569070(unsigned int aType, unsigned short aIndex);

// BuildABot::ModTreeNode::AddChild  // src: PDB 1.10.155
void FUN_1409e8740(BuildABot::ModTreeNode* apThis, const BGSKeyword* apKeyword, unsigned char aucIndex, bool abFlag);

// src: PDB 1.10.155
void BuildABot::ModTreeNode::RebuildChildArray()
{
    ModTreeNode* parent = this->pParent;
    if (parent != nullptr)
    {
        unsigned char parentIndex = parent->ucIndex;
        if (parentIndex != 0)
            this->ucIndex = parentIndex;
    }

    const BGSMod::Attachment::Mod* mod = static_cast<const BGSMod::Attachment::Mod**>(this->AvailableModA_alloc.data)[this->SelectedModIdx];
    if (mod != nullptr)
    {
        for (unsigned int i = 0; i < mod->AttachParents.uiSize; ++i)
        {
            BGSKeyword* keyword = FUN_140569070(2, mod->AttachParents.pArray[i].KeywordIndex);
            if (keyword != nullptr)
                FUN_1409e8740(this, keyword, this->ucIndex, true);
        }
    }
}
}   // namespace f4m_1409e8870

// @f4 0x1409e8970
namespace f4m_1409e8970 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409e8970(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_1409e8970

// @f4 0x1409e89a0
namespace f4m_1409e89a0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409e89a0(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_1409e89a0

// @f4 0x1409e8a80
namespace f4m_1409e8a80 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // name is a guess
    long DecRefCount()
    {
        long remaining = _InterlockedDecrement(&uiRefCount);
        if (!remaining)
            DeleteSelf();
        return remaining;
    }
    long uiRefCount;
};

class NiAVObject : public NiRefObject {};
class BSGeometry : public NiAVObject {};

template<class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    operator T*() const { return m_pObject; }
private:
    T* m_pObject;
};

class VatsEffectControl
{
public:
    static void ClearTargets();
    static void Disable(bool clearTargets);
};

class BSShaderUtil
{
public:
    static void SetMaterialAlpha(NiAVObject* object, float alpha, bool fade);
};

typedef NiPointer<BSGeometry> GeometryPtr;
template<class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;

    static bool IsEmptySlot(const BSTScatterTableEntry* entry, const BSTScatterTableEntry* limit)
    {
        return entry < limit && !entry->pNext;
    }
};

typedef BSTScatterTableEntry<GeometryPtr, GeometryPtr, BSTSetKeyValuePolicy> HighlightEntry;

struct TableCounts
{
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
};

extern TableCounts DAT_143759b44;
extern HighlightEntry* DAT_143759b60;
void FUN_1409f5830(const GeometryPtr& key, const GeometryPtr& value);

namespace BuildABot {
namespace VATSHighlightUtils {

// src: PC_PDB_2019 0x1409e8a80
void ClearHighlightedMod()
{
    VatsEffectControl::ClearTargets();
    VatsEffectControl::Disable(true);

    HighlightEntry* table = DAT_143759b60;
    unsigned capacity = DAT_143759b44.uiSize;
    HighlightEntry* entry = 0;
    HighlightEntry* limit = 0;
    if (table)
    {
        limit = table + capacity;
        entry = table;
        while (HighlightEntry::IsEmptySlot(entry, limit))
            ++entry;
    }
    HighlightEntry* end = DAT_143759b60 ? DAT_143759b60 + DAT_143759b44.uiSize : 0;
    while (entry != end)
    {
        BSShaderUtil::SetMaterialAlpha(entry->key, 1.0f, false);
        do
            ++entry;
        while (HighlightEntry::IsEmptySlot(entry, limit));
    }

    entry = DAT_143759b60;
    if (entry)
    {
        for (unsigned remaining = DAT_143759b44.uiSize; remaining--; ++entry)
        {
            if (entry->pNext)
            {
                FUN_1409f5830(entry->key, entry->key);
                entry->pNext = 0;
                entry->~HighlightEntry();
            }
        }
    }
    else
        DAT_143759b44.uiSize = 0;
    DAT_143759b44.uiLastFree = DAT_143759b44.uiFree = DAT_143759b44.uiSize;
}

}
}
}   // namespace f4m_1409e8a80

// @f4 0x1409e8db0
namespace f4m_1409e8db0 {
struct Node_1409e8db0;

struct Item_1409e8db0
{
    Node_1409e8db0* node;       // 0x00
    uint8_t flag;               // 0x08
};

class ItemArray_1409e8db0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Node_1409e8db0
{
    char pad00[8];
    Node_1409e8db0** children;  // 0x08
    uint32_t pad10;
    uint32_t pad14;
    uint32_t childCount;        // 0x18
    uint32_t pad1c;
    Node_1409e8db0** slots;     // 0x20
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t slotCount;         // 0x30
    char pad34[0x14];
    uint32_t slotIndex;         // 0x48
    uint8_t slotFlag;           // 0x4c

    void FUN_1409e8db0(ItemArray_1409e8db0* out);
};

void Node_1409e8db0::FUN_1409e8db0(ItemArray_1409e8db0* out)
{
    if (slotIndex < slotCount)
    {
        Node_1409e8db0* node = slots[slotIndex];
        if (node)
        {
            uint8_t flag = slotFlag;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(out);
            uint32_t index = out->base.AddUninitialized(functor, out->capacity, sizeof(Item_1409e8db0));
            if (index != 0xffffffff)
            {
                Item_1409e8db0* item = (Item_1409e8db0*)out->data + index;
                if (item)
                {
                    item->node = node;
                    item->flag = flag;
                }
            }
        }
    }
    Node_1409e8db0** it = childCount == 0 ? 0 : children;
    Node_1409e8db0** last = childCount == 0 ? 0 : children + childCount;
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->FUN_1409e8db0(out);
    }
}
}   // namespace f4m_1409e8db0
