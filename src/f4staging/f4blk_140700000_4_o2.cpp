// src/f4staging/f4blk_140700000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140704780
namespace f4m_140704780 {
class Actor;
class TESObjectREFR;
class AIProcess;

// The distance measure the visitor captures: slot 4 gives an actor's distance.
class ProcessLevelDistance {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual float GetDistance(Actor* actor);  // 4
};

// What the visitor captures (the distance measure at +0x08).
struct ProcessLevelCapture {
    void* unk00;                        // 00
    ProcessLevelDistance* distance;     // 08
};

// The process's current package data, as read here.
struct ProcessLevelPackage {
    char unk00[0x24];   // 00
    uint32_t flags;     // 24
    char unk28[0x03];   // 28
    uint8_t level;      // 2B
};

extern TESObjectREFR* DAT_1459d6fd0;  // the player's reference
extern float DAT_14371a4f0;           // the fixed update distance setting value

ProcessLevelPackage* FUN_140e72d30(AIProcess* process);   // the process's current package data
uint32_t FUN_140e3b0b0(AIProcess* process);               // whether the process uses the fixed distance
uint16_t FUN_140e22e60(void* actorData, uint8_t level);   // the level for a package-set value
// The process level for a distance against the near/far limits.
uint32_t FUN_140e3bae0(AIProcess* process, Actor* actor, float distance, float nearLimit, float farLimit, bool unk1,
                       bool unk2);
void FUN_140e3bc40(AIProcess* process, Actor* actor, uint32_t level, bool unk);   // sets the process level

// Whether the package sets the level itself (bit 13 of its flags).
inline bool ProcessLevelFromPackage(const ProcessLevelPackage* package)
{
    return (package->flags >> 13) & 1;
}

// src: reasoned name (a capturing visitor over actors; the real name is not known yet).
// Updates an actor's process level (the player excepted): from its distance against the fixed limit when the process
// uses it, from the package when the package sets it, or from its distance against the given radius (and four times
// that) otherwise.
void FUN_140704780(ProcessLevelCapture* capture, Actor*** item, float radius)
{
    Actor* actor = **item;
    if (reinterpret_cast<TESObjectREFR*>(actor) == DAT_1459d6fd0) {
        return;
    }
    AIProcess* process = *reinterpret_cast<AIProcess**>(reinterpret_cast<char*>(actor) + 0x300);
    ProcessLevelPackage* package = FUN_140e72d30(process);
    uint32_t level;
    if (FUN_140e3b0b0(process)) {
        const float distance = capture->distance->GetDistance(actor);
        const float limit = DAT_14371a4f0 * DAT_14371a4f0;
        level = FUN_140e3bae0(process, actor, distance, limit, limit, false, false);
    } else if (package && ProcessLevelFromPackage(package)) {
        level = FUN_140e22e60(reinterpret_cast<char*>(actor) + 0x128, package->level);
    } else {
        const float distance = capture->distance->GetDistance(actor);
        const float nearLimit = radius * radius;
        level = FUN_140e3bae0(process, actor, distance, nearLimit, nearLimit * 4.0f, false, true);
    }
    FUN_140e3bc40(process, actor, level, true);
}
}   // namespace f4m_140704780

// @f4 0x140704890
namespace f4m_140704890 {
// What a context may be bound to; its fifteenth virtual function says whether it is ready.
class BoundObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual bool IsReady();
};

struct Context {
    uint64_t unk00;
    BoundObject* object;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    bool forced;
    bool disabled;
};

// Whether the context can be used: never when disabled; otherwise when forced, unbound, or bound to a ready object.
bool FUN_140704890(Context* context)
{
    return context->disabled ? false : (context->forced || !context->object || context->object->IsReady());
}
}   // namespace f4m_140704890

// @f4 0x1407048e0
namespace f4m_1407048e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1407048e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1407048e0

// @f4 0x140704910
namespace f4m_140704910 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140704910(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140704910

// @f4 0x140704960
namespace f4m_140704960 {
struct BSFixedString_140704960 {
    const char* data;
};

struct _Obj_140704960 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_140704960 {
    void** vtbl;
    _Obj_140704960* GetObj() {
        typedef _Obj_140704960* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_140704960 {
    const char* key;
    _Val_140704960* val;
    _Entry_140704960* next;
};

extern "C" {
    extern BSFixedString_140704960 DAT_1458ceba0;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_140704960 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_140704960* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_140704960* entries;

    _Entry_140704960* Find(uint32_t h, const BSFixedString_140704960& key) {
        _Entry_140704960* res = 0;
        if (entries) {
            _Entry_140704960* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_140704960* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_140704960() {
    _Table_140704960* tbl = FUN_140012080();
    const BSFixedString_140704960& k = DAT_1458ceba0;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_140704960* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_140704960* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_140704960

// @f4 0x140704a20
namespace f4m_140704a20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140704a20(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140704a20

// @f4 0x140704aa0
namespace f4m_140704aa0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140704aa0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140704aa0

// @f4 0x140704b50
namespace f4m_140704b50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140704b50(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140704b50

// @f4 0x140704b70
namespace f4m_140704b70 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140704b70(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140704b70

// @f4 0x140704bc0
namespace f4m_140704bc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140704bc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140704bc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140704bc0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140704bc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140704bc0(void* context, Entry140704bc0** item)
{
    EntryManager140704bc0* manager = DAT_1438ccfd0;
    Entry140704bc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140704bc0

// @f4 0x140704c10
namespace f4m_140704c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140704c10(ManagedObject* const& object)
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
}   // namespace f4m_140704c10

// @f4 0x140704c90
namespace f4m_140704c90 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140704c90(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140704c90

// @f4 0x140704cd0
namespace f4m_140704cd0 {
void FUN_1400115b0(void* apArg1);

int FUN_140704cd0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140704cd0

// @f4 0x140704d60
namespace f4m_140704d60 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140704d60(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140704d60

// @f4 0x140704e00
namespace f4m_140704e00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_140704e00(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_140704e00

// @f4 0x140704e40
namespace f4m_140704e40 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void FUN_140011500(void* receiver, Element& element);

int FUN_140704e40(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            FUN_140011500(*context->receiver, element);
    }
    return 1;
}
}   // namespace f4m_140704e40

// @f4 0x140704ec0
namespace f4m_140704ec0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140704f40(void* element, void* first, void* second);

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
int FUN_140704ec0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140704f40(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140704ec0

// @f4 0x140704f40
namespace f4m_140704f40 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140704f40(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140704f40(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140704f40
