// src/f4staging/f4blk_140bb0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x140bb3040
namespace f4m_140bb3040 {
unsigned int FUN_140089600(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Nodeb3040
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Nodeb3040* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct Listb3040
{
	void*      unk00;   // 00
	Nodeb3040* m_head;  // 08

	int FUN_140bb3040(unsigned int** a_out);
};

// Stores FUN_140089600 of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int Listb3040::FUN_140bb3040(unsigned int** a_out)
{
	int result = 1;
	Nodeb3040* node = m_head;
	while (result == 1 && node) {
		**a_out = FUN_140089600(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace f4m_140bb3040

// @f4 0x140bb3100
namespace f4m_140bb3100 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140bae940(void* context, void* item);

void FUN_140bb3100(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140bae940(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bb3100

// @f4 0x140bb3170
namespace f4m_140bb3170 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int FUN_140bb0960(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_140bb3170(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_140bb0960(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140bb3170

// @f4 0x140bb3200
namespace f4m_140bb3200 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140baecd0(void* context, void* item);

void FUN_140bb3200(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140baecd0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bb3200

// @f4 0x140bb3270
namespace f4m_140bb3270 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int FUN_140bb0f40(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_140bb3270(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_140bb0f40(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140bb3270

// @f4 0x140bb3300
namespace f4m_140bb3300 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t FUN_140baf510(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void FUN_140bb3300(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!FUN_140baf510(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_140bb3300

// @f4 0x140bb3360
namespace f4m_140bb3360 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t FUN_140bb0420(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void FUN_140bb3360(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!FUN_140bb0420(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_140bb3360

// @f4 0x140bb33c0
namespace f4m_140bb33c0 {
// FUN_140bb33c0: cleanup/dispatch helper for an owner object holding an optional subobject.
// src: reasoned name from the call graph (BSTArray-related destructor helpers).

extern "C" {
    void FUN_141b10930(void* array);
    void FUN_140bb2370(void* field, void* arg);
    void FUN_141b10bf0(void* array);
    void* FUN_1404011f0();
    void* FUN_1401a5f80();
    void FUN_140bb2ed0(void* allocator, void* pair);
}

struct SubObject {
    uint8_t pad58[0x58];
    uint8_t field58;
    uint8_t pad78[0x1f];
    uint8_t field78;
};

struct Owner {
    uint8_t padF8[0xf8];
    SubObject* sub;
};

struct ArgPair {
    void* first;
    void* second;
};

void FUN_140bb33c0(Owner* self, void* arg, bool flag)
{
    SubObject* sub = self->sub;
    if (sub) {
        void* array = &sub->field78;
        FUN_141b10930(array);
        FUN_140bb2370(&sub->field58, arg);
        if (array) {
            FUN_141b10bf0(array);
        }
        return;
    }
    if (!flag) {
        void* allocator = FUN_1404011f0();
        if (allocator) {
            ArgPair pair;
            pair.first = FUN_1401a5f80();
            pair.second = arg;
            FUN_140bb2ed0(allocator, &pair);
        }
    }
}
}   // namespace f4m_140bb33c0

// @f4 0x140bb34e0
namespace f4m_140bb34e0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140bb3740(void* owner, void* value);

void FUN_140bb34e0(void* owner, void* value)
{
    void* saved = value;
    FUN_140bb3740(owner, &saved);
}
}   // namespace f4m_140bb34e0

// @f4 0x140bb3500
namespace f4m_140bb3500 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140bb3540(void* owner, void* value);

void FUN_140bb3500(void* owner, void* value)
{
    void* saved = value;
    FUN_140bb3540(owner, &saved);
}
}   // namespace f4m_140bb3500

// @f4 0x140bb3520
namespace f4m_140bb3520 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140bb3650(void* owner, void* value);

void FUN_140bb3520(void* owner, void* value)
{
    void* saved = value;
    FUN_140bb3650(owner, &saved);
}
}   // namespace f4m_140bb3520

// @f4 0x140bb3540
namespace f4m_140bb3540 {
// addr: 0x140bb3540
// src: reasoned, PC_PDB_2019 0x140bb3540
// BGSObjectInstanceExtra::ForEachModIndexData with the robot mod menu functor

class TESForm_140bb3540 {};

// BGSMod::Attachment::Mod
class Mod_140bb3540 : public TESForm_140bb3540 {
public:
    unsigned char pad[0x10];
    unsigned int uiFlags; // +0x10
};

// BGSConstructibleObject
class BGSConstructibleObject_140bb3540 : public TESForm_140bb3540 {
public:
};

// WorkbenchMenuBase::ModChoiceData
struct ModChoiceData_140bb3540 {
    unsigned char data[8];
};

// BSTArray<WorkbenchMenuBase::ModChoiceData>
class ModChoiceArray_140bb3540;

struct ModIndexData_140bb3540 {
    unsigned int uiModID;    // +0
    unsigned char ucIndex;   // +4
    unsigned char ucUnk5;    // +5
    unsigned char bDisabled; // +6
    unsigned char ucUnk7;    // +7
};

// BSTDataBuffer
struct DataBuffer_140bb3540 {
    const unsigned char* pData; // +0
    unsigned int uiLength;      // +8
};

// lambda captures
struct MenuState_140bb3540 {
    const bool* pCheck;                  // +0
    ModChoiceArray_140bb3540** ppArray;  // +8
};

struct Functor_140bb3540 {
    const MenuState_140bb3540* pMenu; // +0
};

// BGSObjectInstanceExtra
class BGSObjectInstanceExtra_140bb3540 {
public:
    unsigned char pad[0x18];
    const DataBuffer_140bb3540* spValues; // +0x18
    unsigned short usItemIndex;           // +0x20

    void FUN_140bb3540(const Functor_140bb3540& arFunctor) const;
};

Mod_140bb3540* FUN_14003ca20(unsigned int auiModID); // BGSObjectInstanceExtra::GetModFromID
BGSConstructibleObject_140bb3540* FUN_1402e8480(const TESForm_140bb3540* apForm); // BGSConstructibleObject::FindRecipe
unsigned int FUN_140b29a20(ModChoiceArray_140bb3540* apArray, BGSConstructibleObject_140bb3540* apRecipe,
    Mod_140bb3540* apMod, unsigned char aucIndex); // BSTArray<WorkbenchMenuBase::ModChoiceData>::Add

void BGSObjectInstanceExtra_140bb3540::FUN_140bb3540(const Functor_140bb3540& arFunctor) const
{
    const DataBuffer_140bb3540* pBuffer = spValues;
    if (pBuffer) {
        const ModIndexData_140bb3540* pData = 0;
        unsigned int uiCount;
        if (pBuffer->pData) {
            const unsigned int* pHeader = (const unsigned int*)(pBuffer->pData + pBuffer->uiLength);
            if (pHeader) {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < 1; ++i) {
                    const unsigned char ucType = ((const unsigned char*)pHeader)[3];
                    if (ucType == 0) {
                        pData = (const ModIndexData_140bb3540*)(pBuffer->pData + uiOffset);
                        uiCount = (*pHeader >> 3) & 0x1fffff;
                        goto found;
                    }
                    if (ucType == 0xff)
                        break;
                    uiOffset += *pHeader & 0xffffff;
                    ++pHeader;
                }
            }
        }
        uiCount = 0;
    found:
        for (unsigned int i = 0; i < uiCount; ++i) {
            Mod_140bb3540* pMod = FUN_14003ca20(pData[i].uiModID);
            if (pMod) {
                const MenuState_140bb3540* pState = arFunctor.pMenu;
                if (!pData[i].bDisabled && (!*pState->pCheck || !(bool)((pMod->uiFlags >> 7) & 1))) {
                    const unsigned char ucIndex = pData[i].ucIndex;
                    ModChoiceArray_140bb3540** ppArray = pState->ppArray;
                    BGSConstructibleObject_140bb3540* pRecipe = FUN_1402e8480(pMod);
                    FUN_140b29a20(*ppArray, pRecipe, pMod, ucIndex);
                }
            }
        }
    }
}
}   // namespace f4m_140bb3540

// @f4 0x140bb3650
namespace f4m_140bb3650 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* FUN_14003ca20(uint32_t id);
extern int FUN_140bafc90(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void FUN_140bb3650(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = FUN_14003ca20(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!FUN_140bafc90(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace f4m_140bb3650

// @f4 0x140bb3740
namespace f4m_140bb3740 {
// addr: 0x140bb3740
// src: PC_PDB_2019 0x140bb3740
// src: reasoned BGSObjectInstanceExtra::ForEachModIndexData with the robot mod menu lambda

namespace BGSMod {
namespace Attachment {
class Mod_140bb3740
{
public:
    char m_pad00[0x10];
    unsigned int uiFormFlags;   // +0x10

    bool GetFormFlag(unsigned int auiBit) const
    {
        return ((uiFormFlags >> auiBit) & 1) != 0;
    }
};
}
}

class BGSConstructibleObject_140bb3740;

// One typed block of a data buffer: byte size and type id packed together.
struct BSDataBufferBlock_140bb3740
{
    unsigned int uiSize : 24;
    unsigned int uiType : 8;
};

struct ModIndexData_140bb3740
{
    unsigned int uiModID;        // +0x00
    unsigned char ucAttachIndex; // +0x04
    unsigned char ucRank;        // +0x05
    bool bDisabled;              // +0x06
};

template <unsigned int N>
class BSTDataBuffer_140bb3740
{
public:
    char* pData;            // +0x00
    unsigned int uiSize;    // +0x08

    template <class T>
    unsigned int GetData(unsigned int auiType, T*& arpData) const
    {
        arpData = 0;
        if (pData)
        {
            const BSDataBufferBlock_140bb3740* pBlock = (const BSDataBufferBlock_140bb3740*)(pData + uiSize);
            if (pBlock)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i, ++pBlock)
                {
                    if (pBlock->uiType == auiType)
                    {
                        arpData = (T*)(pData + uiOffset);
                        return pBlock->uiSize / sizeof(T);
                    }
                    if (pBlock->uiType == 0xff)
                    {
                        break;
                    }
                    uiOffset += pBlock->uiSize;
                }
            }
        }
        return 0;
    }
};

class ModChoiceArray_140bb3740;

BGSMod::Attachment::Mod_140bb3740* FUN_14003ca20(unsigned int auiModID);   // BGSObjectInstanceExtra::GetModFromID
BGSConstructibleObject_140bb3740* FUN_1402e8480(const BGSMod::Attachment::Mod_140bb3740* apForm);   // BGSConstructibleObject::FindRecipe
unsigned int FUN_140b29a20(ModChoiceArray_140bb3740* apArray, BGSConstructibleObject_140bb3740* apRecipe,
    BGSMod::Attachment::Mod_140bb3740* apMod, unsigned char aucAttachIndex);   // BSTArray<WorkbenchMenuBase::ModChoiceData>::Add

struct ModChoiceArrayRef_140bb3740
{
    ModChoiceArray_140bb3740* pChoices;   // +0x00
};

// What the menu lambda captures by reference.
struct RobotModCaptures_140bb3740
{
    bool* pOnlyUnlocked;                     // +0x00
    ModChoiceArrayRef_140bb3740* pChoiceRef; // +0x08
};

struct RobotModLambda_140bb3740
{
    RobotModCaptures_140bb3740* pCaptures;   // +0x00

    void operator()(BGSMod::Attachment::Mod_140bb3740* apMod, const ModIndexData_140bb3740& arData) const
    {
        RobotModCaptures_140bb3740* pCapt = pCaptures;
        if (arData.bDisabled)
        {
            return;
        }
        if (*pCapt->pOnlyUnlocked && apMod->GetFormFlag(7))
        {
            return;
        }
        unsigned char ucAttachIndex = arData.ucAttachIndex;
        ModChoiceArrayRef_140bb3740* pRef = pCapt->pChoiceRef;
        BGSConstructibleObject_140bb3740* pRecipe = FUN_1402e8480(apMod);
        FUN_140b29a20(pRef->pChoices, pRecipe, apMod, ucAttachIndex);
    }
};

class BGSObjectInstanceExtra_140bb3740
{
public:
    char m_pad00[0x18];
    const BSTDataBuffer_140bb3740<1>* pData;  // +0x18
    unsigned short usItemIndex;               // +0x20

    void FUN_140bb3740(const RobotModLambda_140bb3740& arFunctor) const;
};

void BGSObjectInstanceExtra_140bb3740::FUN_140bb3740(const RobotModLambda_140bb3740& arFunctor) const
{
    if (pData)
    {
        ModIndexData_140bb3740* pModData;
        unsigned int uiCount = pData->GetData(0, pModData);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            const ModIndexData_140bb3740& rData = pModData[i];
            BGSMod::Attachment::Mod_140bb3740* pMod = FUN_14003ca20(rData.uiModID);
            if (pMod)
            {
                arFunctor(pMod, rData);
            }
        }
    }
}
}   // namespace f4m_140bb3740

// @f4 0x140bb3850
namespace f4m_140bb3850 {
class BGSKeyword;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

// src: modding community
class BSFixedString {
    const char* data;
};

// src: PC_PDB_2019, dynamic array iterator
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item = nullptr) : item(item) {}

    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    T* item;
};

// src: PC_PDB_2019 0x140bb3850
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }

    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first;
        if (size) {
            first = BSTArrayIterator<T>(static_cast<T*>(this->data));
        }
        return first;
    }

    BSTArrayIterator<T> end()
    {
        BSTArrayIterator<T> last;
        if (size) {
            last = BSTArrayIterator<T>(static_cast<T*>(this->data) + size);
        }
        return last;
    }
};

namespace BSContainer {
// src: PC_PDB_2019 0x140bb3850
enum ForEachResult {
    kStop,
    kContinue
};
}

namespace BuildABot {
// src: PC_PDB_2019 0x140bb3850
class ModTreeNode {
public:
    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
    unsigned char ucIndex;

    // src: reasoned name for a node with selectable mods
    unsigned int IsModSlot() const
    {
        return AvailableModA.GetSize() > 0u ? 1u : 0u;
    }

    bool MatchesSlot(const BGSKeyword* const& keyword, const unsigned char& index) const
    {
        return pKeyword == keyword && ucIndex == index;
    }
};

}

using BuildABot::ModTreeNode;

// src: PC_PDB_2019 0x140bb3850
class lambda_7eea1bc846f4533ea989cf1436c3bd7f {
public:
    const BGSKeyword*& keyword;
    const unsigned char& index;
    ModTreeNode*& foundSlot;

    BSContainer::ForEachResult operator()(BuildABot::ModTreeNode& node) const
    {
        if (node.MatchesSlot(keyword, index)) {
            foundSlot = &node;
        }
        return static_cast<BSContainer::ForEachResult>(foundSlot == nullptr);
    }
};

namespace BuildABot {
template <class Visitor>
BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, Visitor& arFunc);

// src: PC_PDB_2019 0x140bb3850
template <>
BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode,
                                         lambda_7eea1bc846f4533ea989cf1436c3bd7f& arFunc)
{
    BSContainer::ForEachResult result =
        static_cast<BSContainer::ForEachResult>(apModTreeNode != nullptr);
    if (result == BSContainer::kContinue) {
        const unsigned int hasMods = apModTreeNode->IsModSlot();
        if (hasMods) {
            result = static_cast<BSContainer::ForEachResult>(arFunc(*apModTreeNode) && hasMods);
        }

        for (auto* child : apModTreeNode->ChildrenA) {
            if (child) {
                result = ForEachModSlot(child, arFunc);
            }
            if (result != BSContainer::kContinue) {
                break;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_140bb3850

// @f4 0x140bb3920
namespace f4m_140bb3920 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSFixedString {
    const char* data;
};

namespace BGSMod { namespace Attachment { class Mod; } }

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

namespace BuildABot {
    class ModTreeNode {
    public:
        BSFixedString Name;
        BSTArray<ModTreeNode*> ChildrenA;
        BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    };
}

class lambda_dc889d73199331cf1c19b72f8be3ce41;
BSContainer::ForEachResult FUN_140baf640(lambda_dc889d73199331cf1c19b72f8be3ce41&, BuildABot::ModTreeNode*);

namespace BuildABot {
    template<class Func>
    BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, Func& arFunc);

    // src: PC_PDB_2019 0x140bb3920
    template<>
    BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, lambda_dc889d73199331cf1c19b72f8be3ce41& arFunc)
    {
        using namespace BSContainer;
        ForEachResult result = apModTreeNode ? Continue : Stop;
        const int hasMods = result == Continue ? apModTreeNode->AvailableModA.size > 0 : 0;
        if (result == Continue) {
            if (hasMods)
                result = FUN_140baf640(arFunc, apModTreeNode);
            for (auto child : apModTreeNode->ChildrenA) {
                if (child)
                    result = ForEachModSlot(child, arFunc);
                if (result != Continue)
                    break;
            }
        }
        return result;
    }
}
}   // namespace f4m_140bb3920

// @f4 0x140bb39d0
namespace f4m_140bb39d0 {
struct Entry
{
    void* value;
    uint8_t unknown008[8];
};

struct EntryArray
{
    Entry* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Container
{
    void* object;
};

extern "C" void FUN_140beb060(void* object, void* value);

void FUN_140bb39d0(Container* container, const EntryArray* entries)
{
    if (entries)
    {
        Entry* begin = entries->count == 0 ? 0 : entries->data;
        Entry* end = entries->count == 0 ? 0 : entries->data + entries->count;
        for (Entry* entry = begin; entry != end; ++entry)
            FUN_140beb060(container->object, entry->value);
    }
}
}   // namespace f4m_140bb39d0

// @f4 0x140bb3a30
namespace f4m_140bb3a30 {
extern "C" int FUN_140bb0180(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140bb3a30(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140bb0180(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140bb3a30

// @f4 0x140bb3aa0
namespace f4m_140bb3aa0 {
extern "C" int FUN_140bb0a60(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140bb3aa0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140bb0a60(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140bb3aa0

// @f4 0x140bb3b10
namespace f4m_140bb3b10 {
// addr: 0x140bb3b10
// src: PC_PDB_2019 0x140bb3b10
// src: reasoned from disassembly

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142c496c8[];

struct AllocatorFunctor_140bb3b10 {
    void* vtbl;
    void* allocator;
};

struct Pair_140bb3b10 {
    void* form;
    uint32_t value;
};

struct Array_140bb3b10 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Lambda_140bb3b10 {
    Array_140bb3b10* result;
};

extern "C" uint32_t FUN_141b10d80(void* base, AllocatorFunctor_140bb3b10& allocator, uint32_t capacity, uint32_t itemSize);

void FUN_140bb3b10(Lambda_140bb3b10* arFunc, Array_140bb3b10* apPairs)
{
    if (!apPairs)
        return;
    Pair_140bb3b10* begin = 0;
    if (apPairs->size)
        begin = static_cast<Pair_140bb3b10*>(apPairs->data);
    Pair_140bb3b10* end = 0;
    if (apPairs->size)
        end = static_cast<Pair_140bb3b10*>(apPairs->data) + apPairs->size;
    Pair_140bb3b10* it = begin;
    for (; it != end; ++it) {
        Array_140bb3b10* out = arFunc->result;
        uint32_t value = it->value;
        void* form = it->form;
        uint32_t capacity = out->capacity;
        AllocatorFunctor_140bb3b10 functor;
        functor.vtbl = DAT_142c4a948;
        functor.allocator = out;
        uint32_t index = FUN_141b10d80(&out->size, functor, capacity, 16);
        functor.vtbl = DAT_142c496c8;
        if (index != 0xffffffff) {
            Pair_140bb3b10* slot = static_cast<Pair_140bb3b10*>(out->data) + index;
            if (slot) {
                slot->form = form;
                slot->value = value;
            }
        }
    }
}
}   // namespace f4m_140bb3b10

// @f4 0x140bb3bf0
namespace f4m_140bb3bf0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_140bb3bf0(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140bb3bf0

// @f4 0x140bb3c60
namespace f4m_140bb3c60 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_140bb3c60(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_140bb3c60

// @f4 0x140bb3cd0
namespace f4m_140bb3cd0 {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorCPMEvent>*, BSTEventSink<ActorCPMEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorCPMEventEqualFunctor {
    bool operator()(const BSTEventSinkActorCPMEvent* a, const BSTEventSinkActorCPMEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorCPMEventPtrArray& array, BSTEventSinkActorCPMEvent*& key, BSTEventSinkActorCPMEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorCPMEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140bb3cd0

// @f4 0x140bb3d30
namespace f4m_140bb3d30 {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorCPMEventPtrArray& array, BSTEventSinkActorCPMEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorCPMEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140bb3d30

// @f4 0x140bb3d90
namespace f4m_140bb3d90 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140bb3d90(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140bb3d90

// @f4 0x140bb3e50
namespace f4m_140bb3e50 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140bb3e50(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140bb3e50

// @f4 0x140bb3f10
namespace f4m_140bb3f10 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140bb5b50(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140bb3f10(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140bb3f10(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140bb5b50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140bb3f10
