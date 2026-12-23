// src/f4staging/f4blk_140dd0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140dd9570
#pragma push_macro("BGSListForm_140dd9570")
#pragma push_macro("TESForm_140dd9570")
namespace f4m_140dd9570 {
// addr: 0x140dd9570
// src: reasoned, PC_PDB_2019 0x140dd9570
// BGSKeywordForm::ForEachKeyword with the race keyword list lambda: records whether a keyword of the form is in
// the list, stops at the first hit, then also checks the default keyword.

#define BGSListForm_140dd9570 BGSListForm
#define TESForm_140dd9570 TESForm

class TESForm_140dd9570;

class BGSKeyword_140dd9570;

class BGSListForm_140dd9570
{
public:
    int GetItemIndex(const TESForm_140dd9570* apForm) const;
};

struct ActorRace_140dd9570
{
    uint8_t pad[0xc8];
    BGSListForm_140dd9570* pList;
};

struct Actor_140dd9570
{
    uint8_t pad[0x330];
    ActorRace_140dd9570* pRace;

    BGSListForm_140dd9570* GetList() const { return pRace->pList; }
};

struct KeywordFunc_140dd9570
{
    bool* pResult;
    Actor_140dd9570* pActor;

    int operator()(const BGSKeyword_140dd9570* apKeyword) const
    {
        *pResult = apKeyword && pActor->GetList()->GetItemIndex((const TESForm_140dd9570*)apKeyword) >= 0;
        return *pResult ? 0 : 1;
    }
};

class BGSKeywordForm_140dd9570
{
public:
    virtual ~BGSKeywordForm_140dd9570();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual BGSKeyword_140dd9570* GetDefaultKeyword() const;

    void* pad08;
    BGSKeyword_140dd9570** pKeywordsA;
    unsigned int uiNumKeywords;

    void FUN_140dd9570(const KeywordFunc_140dd9570& arFunc) const;
};

void BGSKeywordForm_140dd9570::FUN_140dd9570(const KeywordFunc_140dd9570& arFunc) const
{
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
    {
        if (arFunc(pKeywordsA[i]) == 0)
            i = uiNumKeywords;
    }
    BGSKeyword_140dd9570* pDefault = GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace f4m_140dd9570
#pragma pop_macro("BGSListForm_140dd9570")
#pragma pop_macro("TESForm_140dd9570")

// @f4 0x140dd9640
namespace f4m_140dd9640 {
extern "C" void FUN_14004c8a0(void* a, void** b);

struct Cls_140dd9640 {
    void* vtable;
    uint8_t unk08[8];
    void** data;
    uint32_t count;
};

extern "C" void FUN_140dd9640(Cls_140dd9640* self, void** out)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            void* local = item;
            if (item != nullptr) {
                FUN_14004c8a0(*out, &local);
            }
            ++i;
        } while (i < self->count);
    }
    void** vtbl = static_cast<void**>(self->vtable);
    void* result = reinterpret_cast<void*(*)(Cls_140dd9640*)>(vtbl[7])(self);
    if (result != nullptr) {
        void* local = result;
        FUN_14004c8a0(*out, &local);
    }
}
}   // namespace f4m_140dd9640

// @f4 0x140dd96c0
namespace f4m_140dd96c0 {
struct Subsystem_140dd96c0 {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
};

struct SubsystemHost_140dd96c0 {
    char pad000[0x3c8];
    Subsystem_140dd96c0* subsystems[4];
};

void FUN_140dd96c0(SubsystemHost_140dd96c0* host)
{
    Subsystem_140dd96c0** slot = host->subsystems;
    uint64_t remaining = 4;
    do {
        Subsystem_140dd96c0* subsystem = *slot;
        if (subsystem != 0) {
            subsystem->unk80();
        }
        ++slot;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_140dd96c0

// @f4 0x140dd9700
namespace f4m_140dd9700 {
class Handler_140dd9700;

class Handler_140dd9700
{
public:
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8(void* event);
};

struct HandlerSet_140dd9700
{
    uint8_t unk000[0x3c8];
    Handler_140dd9700* handlers[4];
};

void FUN_140dd9700(HandlerSet_140dd9700* self, void** event)
{
    for (int i = 0; i < 4; ++i)
    {
        Handler_140dd9700* handler = self->handlers[i];
        if (handler != 0)
            handler->unkd8(*event);
    }
}
}   // namespace f4m_140dd9700

// @f4 0x140dd9880
namespace f4m_140dd9880 {
struct Target_140dd9880
{
    uint8_t unk00[0xb1];          
    uint8_t flag;                 
    uint8_t unkb2[0x16];          
    void* argument;               
};

struct Level_140dd9880
{
    uint8_t unk00[0x330];         
    Target_140dd9880* target;     
};

struct Context_140dd9880
{
    Level_140dd9880* level;       
    uint8_t* result;              
};

struct Object_140dd9880
{
    uint8_t unk00[0x1a];          
    uint8_t kind;                 
};

struct Element_140dd9880
{
    Object_140dd9880* object;     
    uint64_t unk08;               
};

struct Object2_140dd9880
{
    Element_140dd9880* data;      
    uint8_t unk08[8];             
    uint32_t count;               
};

int FUN_1404b07c0(void* argument, Object_140dd9880* object);

void FUN_140dd9880(Context_140dd9880* context, Object2_140dd9880* array)
{
    if (array == 0)
        return;

    uint32_t count = array->count;
    Element_140dd9880* end = 0;
    Element_140dd9880* begin = 0;
    if (count != 0) {
        begin = array->data;
        end = begin + count;
    }

    for (Element_140dd9880* element = begin; element != end; ++element) {
        Object_140dd9880* object = element->object;
        if (object != 0 && object->kind == 8) {
            if (FUN_1404b07c0(context->level->target->argument, object) >= 0) {
                Target_140dd9880* target = context->level->target;
                uint8_t* out = context->result;
                *out = (target->flag == 0);
                return;
            }
        }
    }
}
}   // namespace f4m_140dd9880

// @f4 0x140dd9930
namespace f4m_140dd9930 {
extern float DAT_142c48d60;
extern float DAT_142c4b1f0;

struct Item_140dd9930
{
    char pad[0x1a];
    uint8_t type;           // 0x1a
};

class Sink_140dd9930
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void Apply(uint32_t flag, Item_140dd9930* item, float value);
};

struct Target_140dd9930
{
    char pad[0x58];
    Sink_140dd9930 sink;    // 0x58
};

struct Entry_140dd9930
{
    Item_140dd9930* item;   // 0x00
    uint32_t count;         // 0x08
    uint32_t pad0c;
};

struct EntryArray_140dd9930
{
    Entry_140dd9930* data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    Entry_140dd9930* begin() { return size == 0 ? 0 : data; }
    Entry_140dd9930* end() { return size == 0 ? 0 : data + size; }
};

struct Owner_140dd9930
{
    Target_140dd9930* target;   // 0x00
    bool* useFirst;             // 0x08

    void FUN_140dd9930(EntryArray_140dd9930* entries);
};

void Owner_140dd9930::FUN_140dd9930(EntryArray_140dd9930* entries)
{
    if (!entries)
        return;
    Entry_140dd9930* it = entries->begin();
    Entry_140dd9930* last = entries->end();
    if (it != last)
    {
        float scaleA = DAT_142c48d60;
        float scaleB = DAT_142c4b1f0;
        for (; it != last; ++it)
        {
        Item_140dd9930* item = it->item;
        uint32_t count = it->count;
        if (item && item->type == 0x62 && count)
        {
            float scale = *useFirst ? scaleA : scaleB;
            target->sink.Apply(1, item, (float)count * scale);
        }
        }
    }
}
}   // namespace f4m_140dd9930

// @f4 0x140dd99f0
namespace f4m_140dd99f0 {
// BGSTypedFormValuePair::ForEachPair<<lambda_a2a3701dddf765035b85d4cc8f7f87d3> > (src: PC_PDB_2019 0x140ca8dd0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void ModActorValue(int aeModifier, TESForm* apActorValue, float afDelta); // slot 6
};

struct Owner_140ca8dd0
{
    char pad[0x58];
    ActorValueOwner kValues;  // +0x58
};

struct SharedVal_140ca8dd0
{
    TESForm* pForm;           // +0x00
    unsigned int uiValue;     // +0x08
    unsigned int pad0c;
};

template <class T> class PairArray_140ca8dd0
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    void* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};


struct Lambda_140ca8dd0
{
    Owner_140ca8dd0* pOwner;
    const bool* pbAdd;
    void operator()(TESForm* apForm, unsigned int auiValue) const
    {
        pOwner->kValues.ModActorValue(1, apForm, (float)auiValue * (*pbAdd ? 1.0f : -1.0f));
    }
};

void FUN_140dd99f0(const Lambda_140ca8dd0& arFunc, const PairArray_140ca8dd0<SharedVal_140ca8dd0>* apArray)
{
    if (apArray)
    {
        for (SharedVal_140ca8dd0* it = apArray->begin(), *last = apArray->end(); it != last; ++it)
        {
            TESForm* pForm = it->pForm;
            unsigned int uiValue = it->uiValue;
            if (pForm && pForm->formType == 0x62 && uiValue)
                arFunc(pForm, uiValue);
        }
    }
}
}   // namespace f4m_140dd99f0

// @f4 0x140dd9ab0
namespace f4m_140dd9ab0 {
uint64_t FUN_14055d170(uint64_t, uint64_t);

void FUN_140dd9ab0(uint64_t arg1, uint64_t arg2)
{
    uint64_t loopValue1 = arg1 + 0x58;
    uint64_t loopValue2 = static_cast<uint64_t>(0x1a);
    for (;;) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value321 == 0)) {
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg2);
            FUN_14055d170(value321, value401);
        }
        loopValue1 = (loopValue1 + 8);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}
}   // namespace f4m_140dd9ab0

// @f4 0x140dd9b00
namespace f4m_140dd9b00 {
class Actor;
class HitData;
class BGSObjectInstance;

class BGSBodyPart {
public:
    unsigned char pad0[0x100];
    void* m100;
    unsigned char pad104[0xc];
    unsigned char m114;
    unsigned char m115;
};

class Block {
public:
    uint32_t values[0x20];
    Block* next;
};

class LimbSet {
public:
    unsigned char pad0[8];
    Block* m8;
    unsigned char pad10[8];
    Block* m18;
    unsigned char pad20[8];
    uint32_t* m28;
    uint32_t* m30;
};

class Visitor {
public:
    LimbSet* m0;
    unsigned char* m8;
    bool* m10;
    bool* m18;
    bool* m20;
    Actor* m28;
    const HitData* m30;
    const BGSObjectInstance* m38;
    bool* m40;
    Actor* m48;
};

class BGSBodyPartData {
public:
    unsigned char pad0[0x58];
    BGSBodyPart* pPartArray[26];

    void ForEachPart(const Visitor& arFunctor);
};

void CheckLimbExplodeOrDismember(Actor*, const BGSBodyPart*, const HitData&, const BGSObjectInstance&, bool, bool&, bool&);
extern "C" void FUN_140dc9b40(Actor*, BGSBodyPart*, bool, bool, bool, bool);

struct Range {
    uint32_t* begin;
    Block* block;
    Range(uint32_t* b, Block* p) : begin(b), block(p) {}
};

static inline uint32_t* AdjustEnd(Block* pBlock, uint32_t* pEnd) {
    if (pBlock != 0 && (char*)pEnd >= (char*)pBlock + 0x80) {
        if (pBlock->next != 0) pEnd = (uint32_t*)pBlock->next;
    }
    return pEnd;
}

// src: PC_PDB_2019 0x140dd9b00
void BGSBodyPartData::ForEachPart(const Visitor& arFunctor) {
    void* zero = 0;
    BGSBodyPart** pPart = pPartArray;
    uint64_t count = 26;
    do {
        BGSBodyPart* part = *pPart;
        if (part != zero && part->m115 != 0 && part->m100 != zero) {
            LimbSet* set = arFunctor.m0;
            uint32_t value = part->m115;
            const Range& range = (set->m30 == set->m28)
                ? Range(AdjustEnd(set->m18, set->m28), (Block*)zero)
                : Range(set->m8 != zero ? set->m30 : (uint32_t*)zero, set->m8);
            uint32_t* end = AdjustEnd(set->m18, set->m28);
            uint32_t* it = range.begin;
            Block* block = range.block;
            bool found;
            for (;;) {
                if (it == end) {
                    found = false;
                    break;
                }
                if (*it == value) {
                    found = true;
                    break;
                }
                ++it;
                if ((char*)it < (char*)block + 0x80) continue;
                block = block->next;
                if (block != zero) it = (uint32_t*)block;
            }
            bool enabled = *arFunctor.m8 == 0 || (part->m114 & 0x10) != 0;
            if (!found && enabled) {
                *arFunctor.m10 = false;
                *arFunctor.m18 = *arFunctor.m20;
                CheckLimbExplodeOrDismember(arFunctor.m28, part, *arFunctor.m30, *arFunctor.m38,
                                            *arFunctor.m40, *arFunctor.m18, *arFunctor.m10);
                FUN_140dc9b40(arFunctor.m48, part, *arFunctor.m18, *arFunctor.m10,
                              *arFunctor.m20, *arFunctor.m40);
            }
        }
        ++pPart;
        --count;
    } while (count != 0);
}
}   // namespace f4m_140dd9b00

// @f4 0x140dd9cd0
namespace f4m_140dd9cd0 {
// src: PC_PDB_2019 (projectile array element type)
class Projectile;
class HandleManager;
class TESObjectREFR;

template <class Object, class Manager>
class BSPointerHandleManagerInterface;

template <class HandleInterface>
class BSPointerHandleSmartPointer {
public:
    TESObjectREFR* const& GetReference() const { return reference; }

private:
    TESObjectREFR* reference;
};

// src: PC_PDB_2019 (iterator type returned by array removal)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

private:
    T* item;
};

// src: PC_PDB_2019 (collector result type, continuation value inferred from traversal)
enum class ForEachResult { Continue = 1 };

// src: PC_PDB_2019 (projectile array layout and ForEach member)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(first);
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(this->data) + size);
    }

    template <class Functor>
    ForEachResult ForEach(Functor& visit)
    {
        // Q14: Bind the starting iterator to its temporary for the duration of the traversal.
        auto&& current = begin();
        const auto last = end();
        for (; current != last; ++current) {
            const auto result = visit(*current);
            if (result != ForEachResult::Continue)
                return result;
        }
        return ForEachResult::Continue;
    }
};

// src: PC_PDB_2019 (manager base)
template <class T>
struct BSTSingletonSDM {
    uint8_t singletonBasePad;
};

// Q14: the functor is a lambda in the original (its type name cannot be spelled); this stand-in calls its
// operator() at 0x140dcc830 by the placeholder name.
class Lambda_140dcc830 {
public:
    ForEachResult FUN_140dcc830(TESObjectREFR* const& reference) const throw(); // Q14: The lambda has no unwind path.
    ForEachResult operator()(TESObjectREFR* const& reference) const throw() { return FUN_140dcc830(reference); }
};

class Projectile {
public:
    class Manager;
};

// src: PC_PDB_2019 (manager fields)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager> {
public:
    template <class Functor>
    void ForEachProjectile(
        const Functor& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending);

    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

    static bool IsProjectileCellAttached(const ProjectilePointer& projectile) throw(); // Q14: The attachment check has no unwind path.

private:

    BSTArray<ProjectilePointer> UnlimitedA;
    BSTArray<ProjectilePointer> LimitedA;
    BSTArray<ProjectilePointer> PendingA;
    BSSpinLock ProjectileLock;
};

// src: PC_PDB_2019 0x140dd9cd0
template <>
void Projectile::Manager::ForEachProjectile(
    const Lambda_140dcc830& arFunctor, bool abIncludeUnlimited, bool abIncludeLimited, bool abIncludePending)
{
    BSAutoLock<BSSpinLock> lock(ProjectileLock);

    const auto visitAttached = [&arFunctor](const ProjectilePointer& projectile) throw() {
        if (IsProjectileCellAttached(projectile))
            return arFunctor(projectile.GetReference());
        return ForEachResult::Continue;
    };

    if (abIncludeUnlimited)
        UnlimitedA.ForEach(visitAttached);
    if (abIncludeLimited)
        LimitedA.ForEach(visitAttached);
    if (abIncludePending)
        PendingA.ForEach(visitAttached);
}
}   // namespace f4m_140dd9cd0

// @f4 0x140dd9e70
namespace f4m_140dd9e70 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* FUN_14008a430();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An object with its instance data.  src: modding community (CommonLibF4, name); layout src: reasoned
struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_c0ccfbcf04b1d915306451c507f63e47_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_140dd9e70(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_c0ccfbcf04b1d915306451c507f63e47_: finds the stack with one instance (its type has no name in C++).
struct FindInstanceC0ccfbcf {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        TBO_InstanceData* wanted = instance.instanceData;
        if (wanted == stack.extra->FUN_14008a430()) {
            found = &stack;
            return BSContainer::kStop;
        }
        ++index;
        return BSContainer::kContinue;
    }

    const BGSObjectInstance& instance;
    BGSInventoryItem::Stack*& found;
    uint32_t& index;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_140dd9e70<FindInstanceC0ccfbcf>(FindInstanceC0ccfbcf& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140dd9e70
