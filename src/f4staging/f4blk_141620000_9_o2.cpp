// src/f4staging/f4blk_141620000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1416296c0
namespace f4m_1416296c0 {
// Find functor: when the item's object at +0x20 is of the RTTI type DAT_146543d88 (or derived from it), stores the
// object in the result slot; returns whether a result has been found.

struct NiRTTI
{
	const char* name;      // 00
	const NiRTTI* base;    // 08
};

extern NiRTTI DAT_146543d88;

class NiObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI();  // 10
};

struct Item1416296c0
{
	uint64_t unk00;    // 00
	uint64_t unk08;    // 08
	uint64_t unk10;    // 10
	uint64_t unk18;    // 18
	NiObject* object;  // 20
};

struct FindObjectFunctor
{
	bool FUN_1416296c0(Item1416296c0* a_item);

	NiObject** result;  // 00
};

bool FindObjectFunctor::FUN_1416296c0(Item1416296c0* a_item)
{
	NiObject* object = a_item->object;
	if (object) {
		for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->base) {
			if (rtti == &DAT_146543d88) {
				*result = a_item->object;
				break;
			}
		}
	}
	return *result != 0;
}
}   // namespace f4m_1416296c0

// @f4 0x1416297c0
namespace f4m_1416297c0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1416297c0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1416297c0

// @f4 0x141629850
namespace f4m_141629850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141629850(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141629850

// @f4 0x1416298a0
namespace f4m_1416298a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1416298a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1416298a0

// @f4 0x141629930
namespace f4m_141629930 {
class BSFixedString {
public:
    const char* m_data;

    bool operator==(const BSFixedString& a_rhs) const {
        return m_data == a_rhs.m_data;
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;

    bool operator==(const BSTTuple& a_rhs) const {
        return First == a_rhs.First && Second == a_rhs.Second;
    }
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& a_value);

    const T& operator[](uint32_t a_index) const {
        return reinterpret_cast<const T*>(this->data)[a_index];
    }
};

template <class T, class Allocator>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && index == (unsigned int)-1; ++i) {
        if (arArray[i] == arValue) {
            index = i;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x141629930
template <>
unsigned int AddUnique<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>(
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>& arArray,
    const BSTTuple<BSFixedString, BSFixedString>& arValue)
{
    unsigned int index = Find(arArray, arValue);
    if (index == (unsigned int)-1) {
        index = arArray.Add(arValue);
    }
    return index;
}
}   // namespace f4m_141629930

// @f4 0x1416299a0
namespace f4m_1416299a0 {
struct AnimGraphPtr {
    void* ptr;
};

struct AnimGraphArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t Find(const AnimGraphPtr& item) const
    {
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFFu; ++i) {
            AnimGraphPtr* entries = static_cast<AnimGraphPtr*>(allocator.data);
            if (entries[i].ptr == item.ptr) {
                index = i;
            }
        }
        return index;
    }
};

extern uint32_t FUN_14163c310(AnimGraphArray* self, const AnimGraphPtr& item);

uint32_t FUN_1416299a0(AnimGraphArray* self, const AnimGraphPtr& item)
{
    uint32_t index = self->Find(item);
    if (index == 0xFFFFFFFFu) {
        index = FUN_14163c310(self, item);
    }
    return index;
}
}   // namespace f4m_1416299a0

// @f4 0x141629a00
namespace f4m_141629a00 {
extern void FUN_141629a60(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_141629a00(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_141629a60(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_141629a00

// @f4 0x141629a60
namespace f4m_141629a60 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void FUN_141b138c0(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void FUN_141629a60(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_141629a60(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_141629a60(owner, child, context, release);
        }
        if (release) {
            FUN_141b138c0(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_141629a60

// @f4 0x141629d70
namespace f4m_141629d70 {
void FUN_1418843d0(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_141629d70(ElementArray* object, uint32_t index, uint32_t count, void* argument)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_1418843d0(current, argument);
        ++current;
    }
}
}   // namespace f4m_141629d70

// @f4 0x141629e40
namespace f4m_141629e40 {
struct StringSlot_141629e40
{
    void* unk00;                      
    uint32_t unk08;                   
    uint8_t unk0c;                    
};

struct StringOwner_141629e40
{
    void* unk00;                      
    StringSlot_141629e40* slots;      
};

void FUN_141b41d70(StringSlot_141629e40* destination, const StringSlot_141629e40* source);

void FUN_141629e40(StringOwner_141629e40* owner, uint32_t index, uint32_t count, const StringSlot_141629e40* source)
{
    StringSlot_141629e40* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            FUN_141b41d70(slot, source);
            slot->unk08 = source->unk08;
            slot->unk0c = source->unk0c;
        }
        ++slot;
    }
}
}   // namespace f4m_141629e40

// @f4 0x141629ea0
namespace f4m_141629ea0 {
namespace BShkbUtils {

struct SavedHavokVectorData {
    float x;
    float y;
    float z;
    float w;
};

struct SavedHavokQuaternionData {
    float x;
    float y;
    float z;
    float w;
};

struct SavedHavokQsTransformData {
    SavedHavokVectorData Translation;
    SavedHavokQuaternionData Rotation;
    SavedHavokVectorData Scale;
};

// The saved state of one bone of a look-at modifier.
struct SavedLookAtModifierBoneData {
    SavedHavokVectorData CurrentFwdAxisLS;
    SavedHavokQuaternionData CurrentRotMS;
    float fCurrentGain;
    float fDefaultOffsetFwd;
    float fDefaultOffsetVert;
    SavedHavokQsTransformData CustomRefTransformMS;
    SavedHavokQsTransformData CustomRefTransformLS;
    float fCustomOffsetFwd;
    float fCustomOffsetVert;
    SavedHavokQsTransformData CurrentRefTransformMS;
    SavedHavokQsTransformData CurrentRefTransformLS;
    float fCurrentOffsetFwd;
    float fCurrentOffsetVert;
};

} // namespace BShkbUtils

// An array buffer taken from the thread's scrap heap.
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiBufferSize;
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    template <class Arg>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Arg aP0);

    unsigned int uiSize;
};

// Copy-constructs aiCount items from aP0 starting at aiStartIndex.  src: PC_PDB_2019 0x141629ea0
template <>
template <>
void BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::ConstructItems<const BShkbUtils::SavedLookAtModifierBoneData&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BShkbUtils::SavedLookAtModifierBoneData& aP0)
{
    BShkbUtils::SavedLookAtModifierBoneData* pItem = static_cast<BShkbUtils::SavedLookAtModifierBoneData*>(pBuffer) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++pItem)
        ::new (pItem) BShkbUtils::SavedLookAtModifierBoneData(aP0);
}
}   // namespace f4m_141629ea0
