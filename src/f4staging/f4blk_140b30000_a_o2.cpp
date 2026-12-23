// src/f4staging/f4blk_140b30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b3a440
namespace f4m_140b3a440 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b3a440Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool FUN_141b10e10(BSTArrayBase& base, const Unknown140b3a440Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// A perk; perks of one chain link through pNextPerk.  src: PC_PDB_2019 (class BGSPerk)
class BGSPerk {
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
    uint64_t unk50;
    uint64_t Data;
    uint64_t PerkConditions;
    uint64_t PerkEntries;
    uint64_t unk70;
    uint64_t unk78;
    BGSPerk* pNextPerk;
};

// A sorted BSTArray<const BGSPerk*> on the heap allocator.
class Unknown140b3a440Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Orders two perks by address: 1, -1 or 0.
    static int32_t Compare(const BGSPerk* a, const BGSPerk* b)
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }

    // The index of item, or the index it would be inserted at.
    uint32_t GetSortedIndex(const BGSPerk* item) const
    {
        uint32_t index = 0xffffffff;
        if (size == 0) {
            index = 0;
        } else {
            int32_t low = 0;
            int32_t high = size - 1;
            while (low <= high && index == 0xffffffff) {
                uint32_t mid = low + ((high - low) >> 1);
                const BGSPerk* midItem = static_cast<const BGSPerk* const*>(data)[mid];
                int32_t result = Compare(item, midItem);
                if (result < 0) {
                    high = mid - 1;
                } else if (result > 0) {
                    low = mid + 1;
                } else {
                    index = mid;
                }
            }
            if (index == 0xffffffff) {
                index = low;
            }
        }
        return index;
    }

    void InsertSorted(const BGSPerk* const& item)
    {
        uint32_t index = GetSortedIndex(item);
        if (index != 0xffffffff) {
            Unknown140b3a440Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            bool inserted = FUN_141b10e10(*this, functor, data, capacity, index, sizeof(const BGSPerk*));
            functor.vtable = DAT_142c496c8;
            if (inserted) {
                new (static_cast<const BGSPerk**>(data) + index) const BGSPerk*(item);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
class Value;
}
}

// Collects the perks for the level-up menu.  src: PC_PDB_2019 0x140b3a440 (class layout)
class PerkAccumulatorFunc {
protected:
    void MarkPerkChainProcessed(const BGSPerk* apPerk);

    Scaleform::GFx::Value& rPerkObjArray;
    Unknown140b3a440Array ProcessedPerksA;
};

// src: PC_PDB_2019 0x140b3a440
void PerkAccumulatorFunc::MarkPerkChainProcessed(const BGSPerk* apPerk)
{
    const BGSPerk* pPerk = apPerk;
    do {
        if (!pPerk) {
            break;
        }
        ProcessedPerksA.InsertSorted(pPerk);
        pPerk = pPerk->pNextPerk;
    } while (pPerk && pPerk != apPerk);
}
}   // namespace f4m_140b3a440

// @f4 0x140b3a600
namespace f4m_140b3a600 {
extern unsigned char DAT_145a67330;

void FUN_140b3a600()
{
    DAT_145a67330 = 1;
}
}   // namespace f4m_140b3a600

// @f4 0x140b3a610
namespace f4m_140b3a610 {
extern "C" void* FUN_14204ca50();
extern "C" bool FUN_142042160(void* self, void* arg);
extern "C" void* FUN_14204c930();
extern "C" void FUN_14204cb90(void* self, void* arg, uint32_t flag);
extern "C" void* FUN_14204b670();
extern "C" void FUN_14204fb60(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_1412be320(const char* name);
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1458e2a30;
extern "C" void* DAT_1458d0ac8;
extern "C" uint8_t DAT_145a67330;
extern "C" uint8_t DAT_145a67388;

extern "C" void FUN_140b3a610(uint8_t flag)
{
    if (flag == 0) {
        void* rbx = DAT_1458d0898;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x1e0) > 0) {
            return;
        }
        void* rax = DAT_1458e2a30;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x40) != 0) {
            return;
        }
        void* r = FUN_14204ca50();
        if (FUN_142042160(rbx, r)) {
            return;
        }
    }
    void* rbx2 = DAT_1458d0ac8;
    void* r2 = FUN_14204c930();
    FUN_14204cb90(rbx2, r2, 1);
    void* r3 = FUN_14204b670();
    FUN_14204fb60(r3, 1, flag);
    if (DAT_145a67330 != 0) {
        FUN_1412be320("MUSSpecialSuccess");
        DAT_145a67330 = 0;
    }
    DAT_145a67388 = 0;
}
}   // namespace f4m_140b3a610

// @f4 0x140b3a6c0
namespace f4m_140b3a6c0 {
class BSFixedString;
class IPromptMenuRequest;

namespace InterfaceStrings
{
    const BSFixedString& QWorkshopMenu() throw();
    const BSFixedString& QExamineMenu() throw();
    const BSFixedString& QDialogueMenu() throw();
    const BSFixedString& QPowerArmorModMenu() throw();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& name) throw();

    char pad00[0x1e0];
    uint32_t modalCount;        // 0x1e0
};

class BSInputEnableManager
{
public:
    bool UserEventEnabled(uint32_t flag) const throw();
};

class IPromptMenuRequest
{
public:
    virtual void Slot0();
};

namespace nsLevelUpMenu
{
    class LevelUpPromptRequest : public IPromptMenuRequest
    {
    public:
        LevelUpPromptRequest() throw();
        char data[0x28];
    };
}

namespace nsPromptMenu
{
    void ShowMenu(IPromptMenuRequest* request) throw();
}

void* AllocateDefaultAlignedBytes(size_t size) throw();

extern UI* DAT_1458d0898;
extern BSInputEnableManager* DAT_1458d0780;
extern uint32_t DAT_14372fd28;
extern bool DAT_145a67388;
extern float DAT_145a67380;
extern float DAT_145a67384;
extern const float DAT_142c4b194;

void FUN_140b3a6c0()
{
    UI* ui = DAT_1458d0898;
    if (ui->modalCount > 0)
        return;
    if (ui->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
        return;
    ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QExamineMenu()))
        return;
    ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QDialogueMenu()))
        return;
    ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QPowerArmorModMenu()))
        return;
    if (!DAT_1458d0780->UserEventEnabled(0x100))
        return;
    void* memory = AllocateDefaultAlignedBytes(0x30);
    nsLevelUpMenu::LevelUpPromptRequest* request = memory ? new (memory) nsLevelUpMenu::LevelUpPromptRequest() : 0;
    nsPromptMenu::ShowMenu(request);
    DAT_145a67388 = true;
    float value = (float)DAT_14372fd28 * DAT_142c4b194;
    DAT_145a67380 = value;
    DAT_145a67384 = value;
}
}   // namespace f4m_140b3a6c0

// @f4 0x140b3a7d0
namespace f4m_140b3a7d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b3a7d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3a7d0

// @f4 0x140b3a850
namespace f4m_140b3a850 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b3a850(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3a850

// @f4 0x140b3a8d0
namespace f4m_140b3a8d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b3a8d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3a8d0

// @f4 0x140b3a950
namespace f4m_140b3a950 {
// Visitor: passes each non-null object with the stored value to the manager's list at +200; returns false.

struct ObjectList
{
	void FUN_14010d0b0(void* a_object, uint32_t a_value);
};

struct ListManager
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	ObjectList list;  // 200
};

extern ListManager* DAT_1458d0800;

struct ValueVisitor
{
	bool FUN_140b3a950(void** a_object);

	uint32_t value;  // 00
};

bool ValueVisitor::FUN_140b3a950(void** a_object)
{
	void* object = *a_object;
	if (object)
		DAT_1458d0800->list.FUN_14010d0b0(object, value);
	return false;
}
}   // namespace f4m_140b3a950

// @f4 0x140b3a9d0
namespace f4m_140b3a9d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b3a9d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b3a9d0

// @f4 0x140b3aa60
namespace f4m_140b3aa60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b3aa60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b3aa60

// @f4 0x140b3aab0
namespace f4m_140b3aab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b3aab0(ManagedObject* const& object)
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
}   // namespace f4m_140b3aab0

// @f4 0x140b3ab30
namespace f4m_140b3ab30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b3ab30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b3ab30

// @f4 0x140b3ab50
namespace f4m_140b3ab50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b3ab50(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b3ab50

// @f4 0x140b3ab80
namespace f4m_140b3ab80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b3ab80(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b3ab80

// @f4 0x140b3abd0
namespace f4m_140b3abd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b3abd0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b3abd0

// @f4 0x140b3ac30
namespace f4m_140b3ac30 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b3ac30(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b3ac30

// @f4 0x140b3ac50
namespace f4m_140b3ac50 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b3ac50(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b3ac50

// @f4 0x140b3ac80
namespace f4m_140b3ac80 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b3ac80(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b3ac80

// @f4 0x140b3aca0
namespace f4m_140b3aca0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b3aca0(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b3aca0

// @f4 0x140b3ad10
namespace f4m_140b3ad10 {
// src: modding community (Buffout 4 PDB)
class BGSPerk;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
template <>
class BSTArray<BGSPerk*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BGSPerk*, ArrayQuickSortFunctor<BGSPerk*>, BSTArrayHeapAllocator, BGSPerk*>(BSTArray<BGSPerk*, BSTArrayHeapAllocator>& array, BGSPerk*& key, ArrayQuickSortFunctor<BGSPerk*>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BGSPerk*& item = static_cast<BGSPerk**>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140b3ad10

// @f4 0x140b3ad90
namespace f4m_140b3ad90 {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140b3ad90
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class BGSPerk;
typedef const BGSPerk* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);

}   // namespace f4m_140b3ad90

// @f4 0x140b3ae30
namespace f4m_140b3ae30 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140b39b20(void* context, void* item);

void FUN_140b3ae30(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140b39b20(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140b3ae30

// @f4 0x140b3aea0
namespace f4m_140b3aea0 {
// src: PC_PDB_2019 0x140b3aea0
// SortedFind<BGSPerk const*,ArrayQuickSortFunctor<BGSPerk const*>,BSTArrayHeapAllocator,BGSPerk const*>
// (Game/Interface/Menus/LevelUpMenu.cpp)

class BGSPerk;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Functor, class Allocator, class V>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const BGSPerk*, ArrayQuickSortFunctor<const BGSPerk*>, BSTArrayHeapAllocator, const BGSPerk*>(const BSTArray<const BGSPerk*, BSTArrayHeapAllocator>&, const BGSPerk* const&, const ArrayQuickSortFunctor<const BGSPerk*>&);
}   // namespace f4m_140b3aea0

// @f4 0x140b3af40
namespace f4m_140b3af40 {
// src: PC_PDB_2019 0x140b01e70
// SortedFind<BGSPerk const*,ArrayQuickSortFunctor<BGSPerk const*>,BSTArrayHeapAllocator,BGSPerk const*>
// (Game/Interface/Menus/BarterMenu.cpp)

class BGSPerk;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    ArrayQuickSortFunctor<T> functor;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, functor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const BGSPerk*, BSTArrayHeapAllocator>(const BSTArray<const BGSPerk*, BSTArrayHeapAllocator>&, const BGSPerk* const&);
}   // namespace f4m_140b3af40

// @f4 0x140b3afe0
namespace f4m_140b3afe0 {
class SortedArray;

extern int32_t FUN_140b3ad10(const SortedArray* entries, const uint64_t& entry);
extern void FUN_140b3b880(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t FUN_140b3afe0(SortedArray* entries, const uint64_t& entry)
{
    const int32_t index = FUN_140b3ad10(entries, entry);
    if (index != -1)
        FUN_140b3b880(entries, index, entry);
    return index;
}
}   // namespace f4m_140b3afe0
