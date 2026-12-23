// src/f4staging/f4blk_140220000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include <type_traits>
#include "BSTArray.h"
#include <functional>

// @f4 0x140224060
namespace f4m_140224060 {
class BSFixedString { public: BSFixedString(const char*) throw(); const char* data; };
extern BSFixedString DAT_146542bc0;
extern BSFixedString DAT_1458e0b00;
extern unsigned int DAT_1458e0b08;
void DAT_142b60290();

class NiExtraData {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* points;
};

class NiObjectNET { public: NiExtraData* GetExtraData(const BSFixedString& key) const; };

class NiAVObject : public NiObjectNET {};

class TESObjectREFR {
public:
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D() const;
};

struct ChildArgs_140224060 { void* visitor; };
struct ParentArgs_140224060 { const BSFixedString* const* filter; void* visitor; };

void FUN_140222b30(void* points, const ChildArgs_140224060* args);
void FUN_140223000(void* points, const ParentArgs_140224060* args);

void FUN_140224060(const TESObjectREFR* ref, void* visitor, bool parents, const BSFixedString* filter)
{
    if (!ref)
        return;
    NiAVObject* node = ref->Get3D();
    if (!node)
        return;
    if (!parents) {
        NiExtraData* extra = node->GetExtraData(DAT_146542bc0);
        if (!extra)
            return;
        ChildArgs_140224060 args = { visitor };
        FUN_140222b30(&extra->points, &args);
        return;
    }
    NiExtraData* extra = node->GetExtraData(DAT_146542bc0);
    if (!extra)
        return;
    if (!(DAT_1458e0b08 & 1)) {
        DAT_1458e0b08 |= 1;
        new (&DAT_1458e0b00) BSFixedString("WorkshopConnectPoints");
        atexit(DAT_142b60290);
    }
    ParentArgs_140224060 args = { &filter, visitor };
    FUN_140223000(&extra->points, &args);
}
}   // namespace f4m_140224060

// @f4 0x140224790
namespace f4m_140224790 {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct Entry {
    uint32_t count;
    uint32_t unk04;
    TESForm* value;
};

struct Sub {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Target {
    TESForm* value;
    Sub* sub;
};

struct FindFunctor {
    __forceinline uint32_t operator()(Entry* entry) {
        uint32_t result = 1;
        if (entry) {
            uint32_t count = entry->count;
            Target* current = target;
            current->value = entry->value;
            Sub* sub = current->sub;
            if (sub) {
                sub->count = count < 1 ? 1 : count;
            }
            TESForm* form = target->value;
            if (form && form->formType == 0x32) {
                **out = form;
            }
            result = 0;
        }
        return result;
    }

    Target* target;
    TESForm*** out;
};

struct EntryArray {
    uint32_t FUN_140224790(FindFunctor* functor);

    uint64_t unk00;
    Entry** data;
    uint32_t size;
};

// Visits entries until the functor stops.
uint32_t EntryArray::FUN_140224790(FindFunctor* functor) {
    uint32_t result = 1;
    for (uint32_t i = 0; i < size; ++i) {
        result = (*functor)(data[i]);
        if (result != 1) {
            i = size;
        }
    }
    return result;
}
}   // namespace f4m_140224790

// @f4 0x140224820
namespace f4m_140224820 {
class BGSKeyword;
class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class KeywordFormInterface {
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BaseFormComponent, public KeywordFormInterface {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

template <class T>
struct SmartPointer {
    T* pPtr;
};

struct ContainerObject {
    uint32_t i_count;
    TESForm* pObj;
};

struct BGSInventoryItem {
    struct Stack {
        uint8_t pad00[0x10];
        SmartPointer<Stack> spNextStack;
        SmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
    };

    TESForm* pObject;
    SmartPointer<Stack> spStackData;

    template <class Func>
    int ForEachStack(Func& arFunc)
    {
        Stack* stack = spStackData.pPtr;
        int result = 1;
        do {
            if (stack == nullptr) {
                break;
            }
            result = arFunc(*stack);
            if (result == 0) {
                break;
            }
            stack = stack->spNextStack.pPtr;
        } while (result == 1);
        return result;
    }
};

struct TESContainer {
    void* vftable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct FoodWaterFunctor {
    const BGSKeyword** pfoodKeyword;
    uint32_t* storedFood;
    const BGSKeyword** pwaterKeyword;
    uint32_t* storedWater;

    struct StackFunctor {
        BGSKeywordForm* keywordForm;
        const BGSKeyword** pfoodKeyword;
        uint32_t* storedFood;
        const BGSKeyword** pwaterKeyword;
        uint32_t* storedWater;

        int operator()(BGSInventoryItem::Stack& arStack) const
        {
            if (keywordForm->HasKeyword(*pfoodKeyword, arStack.spExtra.pPtr->GetInstanceData())) {
                *storedFood += arStack.uiCount;
                return 1;
            }
            if (keywordForm->HasKeyword(*pwaterKeyword, arStack.spExtra.pPtr->GetInstanceData())) {
                *storedWater += arStack.uiCount;
            }
            return 1;
        }
    };

    void operator()(BGSInventoryItem& arItem) const
    {
        BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject);
        if (keywordForm != nullptr) {
            StackFunctor stackFunctor;
            stackFunctor.keywordForm = keywordForm;
            stackFunctor.pfoodKeyword = pfoodKeyword;
            stackFunctor.storedFood = storedFood;
            stackFunctor.pwaterKeyword = pwaterKeyword;
            stackFunctor.storedWater = storedWater;
            arItem.ForEachStack(stackFunctor);
        }
    }
};

struct ContainerFunctor {
    BGSInventoryItem* ritem;
    const FoodWaterFunctor* arFunctor;
};

// Iterates container entries and accumulates keyword-matched stack counts.
// src: PC_PDB_2019 0x140224820
int FUN_140224820(TESContainer* apContainer, ContainerFunctor* apFunc)
{
    int result = 1;
    for (uint32_t i = 0; i < apContainer->uiNumContainerObjects; ++i) {
        ContainerObject* pEntry = apContainer->pContainerObjectsA[i];
        if (pEntry != nullptr) {
            uint32_t i_count = pEntry->i_count;
            BGSInventoryItem& rItem = *apFunc->ritem;
            rItem.pObject = pEntry->pObj;
            if (rItem.spStackData.pPtr != nullptr) {
                rItem.spStackData.pPtr->uiCount = i_count < 1 ? 1 : i_count;
            }
            (*apFunc->arFunctor)(*apFunc->ritem);
            result = 1;
            if (result == 0) {
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140224820

// @f4 0x140224a00
namespace f4m_140224a00 {
struct ChildReference;
struct ChildVisitor;
int FUN_140211bf0(ChildVisitor* visitor, ChildReference* child);

struct ChildArray
{
    ChildReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct CellChildren
{
    std::aligned_storage<0x68, 8>::type cellState;
    ChildArray groups[4];

    void FUN_140224a00(int group, ChildVisitor* visitor);
};

void CellChildren::FUN_140224a00(int group, ChildVisitor* visitor)
{
    ChildArray& children = groups[group];
    ChildReference** current = 0;
    if (children.count)
        current = children.entries;
    ChildReference** end = 0;
    if (children.count)
        end = children.entries + children.count;
    for (; current != end; ++current)
    {
        ChildReference* child = *current;
        if (child && !FUN_140211bf0(visitor, child))
            break;
    }
}
}   // namespace f4m_140224a00

// @f4 0x140224a70
namespace f4m_140224a70 {
struct Candidate
{
    void* vtable;
    uint8_t eventState[0x164];
    uint32_t flags;
    int32_t category;
};

struct CandidateGroup
{
    Candidate** entries;
    uint64_t capacity;
    uint32_t count;

    Candidate** Iterator(uint32_t index, uint32_t length)
    {
        Candidate** iterator = 0;
        if (length)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct CandidateRegistry
{
    uint8_t registryState[0x68];
    CandidateGroup groups[1];
};

struct CategoryFilter
{
    int32_t category;
};

struct CandidateVisitor
{
    CategoryFilter* filter;
    void* destination;

    bool Continue(Candidate* candidate);
};

int FUN_140210680(void* destination, Candidate* candidate);

inline bool CandidateVisitor::Continue(Candidate* candidate)
{
    if (candidate)
    {
        const int32_t category = filter->category;
        if ((category == 10 || candidate->category == category) &&
            !(static_cast<uint8_t>(candidate->flags >> 1) & 1))
        {
            return FUN_140210680(destination, candidate) != 0;
        }
    }
    return true;
}

void FUN_140224a70(CandidateRegistry* registry, int32_t groupIndex, CandidateVisitor* visitor)
{
    CandidateGroup& group = registry->groups[groupIndex];
    const uint32_t count = group.count;
    Candidate** current = group.Iterator(0, count);
    Candidate** end = group.Iterator(count, count);

    if (current != end)
    {
        do
        {
            if (!visitor->Continue(*current))
            {
                break;
            }
            ++current;
        } while (current != end);
    }
}
}   // namespace f4m_140224a70

// @f4 0x140224b00
namespace f4m_140224b00 {
struct ListedItem {
    void* unk000;  // 000
    void* unk008;  // 008
    void* unk010;  // 010
    void* unk018;  // 018
    void* unk020;  // 020
    void* unk028;  // 028
    void* unk030;  // 030
    void* unk038;  // 038
    void* unk040;  // 040
    void* unk048;  // 048
    void* unk050;  // 050
    void* unk058;  // 058
    void* unk060;  // 060
    void* unk068;  // 068
    void* unk070;  // 070
    void* unk078;  // 078
    void* unk080;  // 080
    void* unk088;  // 088
    void* unk090;  // 090
    void* unk098;  // 098
    void* unk0A0;  // 0A0
    void* unk0A8;  // 0A8
    void* unk0B0;  // 0B0
    void* unk0B8;  // 0B8
    void* unk0C0;  // 0C0
    void* unk0C8;  // 0C8
    void* unk0D0;  // 0D0
    void* unk0D8;  // 0D8
    void* unk0E0;  // 0E0
    void* unk0E8;  // 0E8
    void* unk0F0;  // 0F0
    void* unk0F8;  // 0F8
    void* unk100;  // 100
    void* unk108;  // 108
    void* unk110;  // 110
    void* unk118;  // 118
    void* unk120;  // 120
    void* unk128;  // 128
    void* unk130;  // 130
    void* unk138;  // 138
    void* unk140;  // 140
    void* unk148;  // 148
    void* unk150;  // 150
    void* unk158;  // 158
    void* unk160;  // 160
    uint32_t unk168;  // 168
    uint32_t flags;  // 16C: bit 1 set while the item is skipped

    bool IsSkipped() const { return (flags >> 1) & 1; }
    int32_t type;    // 170
};

struct ItemVisitor {
    int32_t FUN_140210840(ListedItem* item);
};

// The type every visited item must have (10: any type) and the visitor that sees them.
struct ItemFilter {
    const int32_t* type;   // 00
    ItemVisitor* visitor;  // 08
};

// An array of item pointers.
struct ItemList : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ItemLists {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    void* unk18;  // 18
    void* unk20;  // 20
    void* unk28;  // 28
    void* unk30;  // 30
    void* unk38;  // 38
    void* unk40;  // 40
    void* unk48;  // 48
    void* unk50;  // 50
    void* unk58;  // 58
    void* unk60;  // 60
    ItemList lists[1];  // 68

    void FUN_140224b00(int32_t listIndex, ItemFilter& filter);
};

// Shows the visitor every item of one list that has the filter's type and is not skipped; stops when it says so.
void ItemLists::FUN_140224b00(int32_t listIndex, ItemFilter& filter)
{
    ItemList& list = lists[listIndex];
    ListedItem** it = NULL;
    if (list.size) {
        it = static_cast<ListedItem**>(list.data);
    }
    ListedItem** end = NULL;
    if (list.size) {
        end = static_cast<ListedItem**>(list.data) + list.size;
    }
    for (; it != end; ++it) {
        ListedItem* item = *it;
        if (item) {
            int32_t type = *filter.type;
            if (type == 10 || item->type == type) {
                if (!item->IsSkipped()) {
                    if (filter.visitor->FUN_140210840(item) == 0) {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140224b00

// @f4 0x140224b90
namespace f4m_140224b90 {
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

int FUN_140210950(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_140224b90(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_140210950(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140224b90

// @f4 0x140224c20
namespace f4m_140224c20 {
struct GroupEntry;
struct GroupVisitor;

struct EntryArray
{
    GroupEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    GroupEntry** GetIterator(uint32_t index, uint32_t size) const
    {
        GroupEntry** iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }
};

struct GroupCollection
{
    static const size_t GroupsOffset = 0x68;

    const EntryArray& GetGroup(int32_t groupIndex) const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return reinterpret_cast<const EntryArray*>(storage + GroupsOffset)[groupIndex];
    }

    void FUN_140224c20(int32_t groupIndex, GroupVisitor* visitor);
};

int32_t FUN_140212850(GroupVisitor* visitor, GroupEntry* entry);

void GroupCollection::FUN_140224c20(int32_t groupIndex, GroupVisitor* visitor)
{
    const EntryArray& group = GetGroup(groupIndex);
    const uint32_t count = group.count;
    GroupEntry** entry = group.GetIterator(0, count);
    GroupEntry** end = group.GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        GroupEntry* current = *entry;
        if (current && FUN_140212850(visitor, current) == 0)
            break;
    }
}
}   // namespace f4m_140224c20

// @f4 0x140224c90
namespace f4m_140224c90 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140212540(void* context, void* item);

void FUN_140224c90(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140212540(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140224c90

// @f4 0x140224d00
namespace f4m_140224d00 {
class TESFile;
struct TESFileContainer {
    TESFile** files;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSKeyword : public TESForm {};
class BGSConstructibleObject : public TESForm {};

class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* objects[394];
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace Workshop {
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter);
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct WorkshopRecipeFilterFunctor {
    BGSKeyword** pKeyword;
    bool* pbCanShow;

    void operator()(TESForm* apForm) const {
        if (!apForm) {
            return;
        }
        if (*pKeyword && !(*pKeyword)->IsDeleted()) {
            BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            BGSKeyword* pFilter = *pKeyword;
            if (rManager.objects[382] == pFilter) {
                pFilter = 0;
            }
            if (Workshop::WorkshopCanShowRecipe(static_cast<BGSConstructibleObject*>(apForm), pFilter)) {
                *pbCanShow = true;
            }
        }
    }
};

enum ENUM_FORM_ID : int;

class TESDataHandler {
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    uint64_t eventSource[12];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140224d00
template <>
void TESDataHandler::ForEachFormOfType<WorkshopRecipeFilterFunctor>(ENUM_FORM_ID aeType, const WorkshopRecipeFilterFunctor& arFunc) {
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it) {
        arFunc(*it);
    }
}
}   // namespace f4m_140224d00

// @f4 0x140224dc0
namespace f4m_140224dc0 {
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

int FUN_1402103f0(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_140224dc0(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_1402103f0(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140224dc0

// @f4 0x140224e50
namespace f4m_140224e50 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace PowerUtils {
struct GridConnection;
struct GridAdjacencyMapNode {
    unsigned int id;
    void* connections;
};
}

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T, template <class> class H> struct BSTSet {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

struct GridAdjacencyLambda {
    std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)>& fn;
    BSContainer::ForEachResult operator()(unsigned int const& k, BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy>* const& v) const {
        PowerUtils::GridAdjacencyMapNode node;
        node.id = k;
        node.connections = v;
        return fn(node);
    }
};

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::EntryType Entry;
    unsigned char pad0[4];
    unsigned int count;
    unsigned char pad1[0x18];
    Entry* pTable;
};

typedef BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy>* GridSetPtr;
typedef BSTScatterTableTraits<
    unsigned int,
    GridSetPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, GridSetPtr, BSTScatterTableDefaultKVStorage> >,
    8> GridTraits;

typedef BSTScatterTableBase<GridTraits> Table;

// src: PC_PDB_2019 0x140224e50
extern "C" void FUN_140224e50(Table const* self, GridAdjacencyLambda const& aFunctor)
{
    typedef Table::Entry Entry;
    Entry* p = 0;
    Entry* end1 = 0;
    if (self->pTable) {
        p = self->pTable;
        end1 = self->pTable + self->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    Entry* end2 = self->pTable ? self->pTable + self->count : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = aFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->next == 0);
        } while (p != end2);
    }
}
}   // namespace f4m_140224e50

// @f4 0x140224f20
namespace f4m_140224f20 {
struct Value;

struct Entry {
    uint64_t key;
    Value* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;
};

struct Target;

int FUN_140202b50(Target* target, uint64_t key, Value* value);

static bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Calls a function on every key and value of a hash table while the result stays 1.
int FUN_140224f20(Table* table, Target* target)
{
    Entry* begin = 0;
    Entry* end = 0;
    if (table->entries) {
        begin = table->entries;
        end = begin + table->count;
        while (IsEmpty(begin, end)) {
            ++begin;
        }
    }
    Entry* last = table->entries ? table->entries + table->count : 0;
    int result = 1;
    while (begin != last && result == 1) {
        result = FUN_140202b50(target, begin->key, begin->value);
        do {
            ++begin;
        } while (begin < end && begin->link == 0);
    }
    return result;
}
}   // namespace f4m_140224f20

// @f4 0x140224fd0
namespace f4m_140224fd0 {
// src: PC_PDB_2019 0x140224fd0
// BSTScatterTableBase<...PowerUtils::GridConnection...>::ForEachImpl<...SetForEachConstShimFunctor<lambda>>
// Walk the occupied slots of a GridConnection set and hand each one to the
// caller's shim functor; stop as soon as the functor asks to.

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned __int64 handle;    // 0x00
    };
}

struct GridSetEntry
{
    PowerUtils::GridConnection key;     // 0x00
    GridSetEntry*              next;    // 0x08  null while the slot is free
};

// A cursor over the slot array that knows whether the slot it sits on is free.
struct GridSetCursor
{
    GridSetEntry* cur;      // 0x00
    GridSetEntry* end;      // 0x08

    bool AtFreeSlot() const { return cur < end && cur->next == 0; }
};

struct GridSetIterator
{
    GridSetEntry* first;    // 0x00  slot the iterator sits on
    GridSetEntry* second;   // 0x08  one past the last slot

    GridSetEntry& operator*() const { return *first; }
    bool operator!=(const GridSetIterator& a_rhs) const { return first != a_rhs.first; }

    GridSetIterator& operator++()
    {
        do
        {
            ++first;
        }
        while (first < second && first->next == 0);
        return *this;
    }
};

// The caller's own callable, reached through a std::function it captured by
// reference; a slot handler answers 1 to keep walking, 0 to stop.
struct GridSetLambda
{
    const std::function<int(const GridSetEntry&)>& m_functor;

    int operator()(const GridSetEntry& a_entry) const { return m_functor(a_entry); }
};

struct GridSetShimFunctor
{
    const GridSetLambda& m_functor;

    int operator()(const GridSetEntry& a_entry) const { return m_functor(a_entry); }
};

struct GridScatterTable
{
    unsigned int      unk00;        // 0x00
    unsigned int      capacity;     // 0x04  slot count, a power of two
    unsigned int      unk08;        // 0x08
    unsigned int      unk0c;        // 0x0c
    void*             chainEnd;     // 0x10
    unsigned __int64  unk18;        // 0x18
    GridSetEntry*     table;        // 0x20  slot array

    GridSetIterator begin() const
    {
        GridSetIterator it = { 0, 0 };
        if (table)
        {
            GridSetCursor cursor;
            cursor.cur = table;
            cursor.end = table + capacity;
            while (cursor.AtFreeSlot())
                cursor.cur += 1;
            it.first = cursor.cur;
            it.second = cursor.end;
        }
        return it;
    }

    GridSetIterator end() const
    {
        GridSetIterator it = { 0, 0 };
        if (table)
            it.first = table + capacity;
        return it;
    }

    void ForEachImpl(const GridSetShimFunctor& aFunctor) const;
};

void GridScatterTable::ForEachImpl(const GridSetShimFunctor& aFunctor) const
{
    GridSetIterator it = begin();
    GridSetIterator last = end();
    int keepGoing = 1;
    while (it != last && keepGoing == 1)
    {
        keepGoing = aFunctor(*it);
        ++it;
    }
}
}   // namespace f4m_140224fd0
