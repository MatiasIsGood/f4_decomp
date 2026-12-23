// src/f4staging/f4blk_140c40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140c421c0
namespace f4m_140c421c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
    uint8_t pad50[0x20];
    void* m70; // +0x70
};

struct Object3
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
    virtual int vf103();
};

int FUN_140c0c4a0(void*, int);

int FUN_140c421c0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0->m48;
        if (apArg1->m0->m48 != 0)
        {
            void* value = apArg1->m0->m48;
            if (apArg1->m0->m48->vf103() == 0xa)
            {
                auto t1 = apArg1->m0->m70;
                return FUN_140c0c4a0(t1, 0);
            }
            value2 = value;
        }
        return FUN_140c0c4a0(value2, 0);
    }
    return 1;
}
}   // namespace f4m_140c421c0

// @f4 0x140c42240
namespace f4m_140c42240 {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* FUN_140c4eb80(unsigned __int64);

unsigned char FUN_140c42240(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	Result0* r0 = FUN_140c4eb80(v0);
	Result0* v1 = r0;
	if (!((unsigned char)(r0->u70 >> 0xf) & 1))
	{
	if ((unsigned int)auiArg1 != 0x3b)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c42240

// @f4 0x140c42280
namespace f4m_140c42280 {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
};

struct Result1
{
	char pad00[0x70];
	unsigned int u70;
};

unsigned int FUN_140c421c0();
Result1* FUN_140c4eb80(unsigned __int64);

unsigned char FUN_140c42280(Object* apThis)
{
	unsigned int r0 = FUN_140c421c0();
	unsigned __int64 v0 = apThis->u0;
	unsigned int v1 = (unsigned int)r0;
	if (v0)
	{
	Result1* r1 = FUN_140c4eb80(v0);
	Result1* v2 = r1;
	if (!((unsigned char)(r1->u70 >> 0xf) & 1))
	{
	if (v1 != 0x3b)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c42280

// @f4 0x140c422e0
namespace f4m_140c422e0 {
extern "C" void* FUN_140c4eb80(void* self);

struct Obj
{
    char pad000[0x70];
    unsigned int m_u70;
    char pad074[0x10];
    unsigned int m_u84;
    char pad088[0x08];
    int m_i90;
};

struct Self
{
    Obj* m_p0;
};

bool FUN_140c422e0(Self* self, float a2)
{
    Obj* p = self->m_p0;
    bool b = (p->m_u84 & 0x8000) == 0;
    if (b)
    {
        if (p->m_i90 != 3 || a2 > 0.0f)
            return true;
        Obj* r = (Obj*)FUN_140c4eb80(p);
        bool ok = (r->m_u70 >> 9) & 1;
        if (ok)
            return true;
    }
    return false;
}
}   // namespace f4m_140c422e0

// @f4 0x140c42340
namespace f4m_140c42340 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c42340(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c42340

// @f4 0x140c423c0
namespace f4m_140c423c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c423c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c423c0

// @f4 0x140c42440
namespace f4m_140c42440 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c42440(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c42440

// @f4 0x140c424d0
namespace f4m_140c424d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c424d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c424d0

// @f4 0x140c424f0
namespace f4m_140c424f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c424f0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c424f0

// @f4 0x140c42540
namespace f4m_140c42540 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c42540 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c42540 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c42540* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c42540* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c42540(void* context, Entry140c42540** item)
{
    EntryManager140c42540* manager = DAT_1438ccfd0;
    Entry140c42540* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c42540

// @f4 0x140c42590
namespace f4m_140c42590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c42590(ManagedObject* const& object)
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
}   // namespace f4m_140c42590

// @f4 0x140c425f0
namespace f4m_140c425f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c425f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c425f0

// @f4 0x140c42640
namespace f4m_140c42640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c42640(ManagedObject* const& object)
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
}   // namespace f4m_140c42640

// @f4 0x140c426a0
namespace f4m_140c426a0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140c426a0: hash a 64-bit value with the supplied seed.
uint32_t FUN_140c426a0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c426a0

// @f4 0x140c426c0
namespace f4m_140c426c0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140c426c0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c426c0

// @f4 0x140c426e0
namespace f4m_140c426e0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140c426e0: hash a 64-bit value with the supplied seed.
uint32_t FUN_140c426e0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c426e0

// @f4 0x140c42700
namespace f4m_140c42700 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140c42700(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c42700

// @f4 0x140c42720
namespace f4m_140c42720 {
struct ScatterTableEntry140c42720
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140c42720* next;
};

struct ScatterTable140c42720
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c42720* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140c42720(ScatterTable140c42720* table, ScatterTableEntry140c42720* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c42720* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c42720* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c42720* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c42720

// @f4 0x140c42800
namespace f4m_140c42800 {
struct RefObj_140c42800 {
    virtual ~RefObj_140c42800();
    volatile long refCount;
};

struct SmartPtr_140c42800 {
    RefObj_140c42800* ptr;

    __forceinline ~SmartPtr_140c42800() {
        RefObj_140c42800* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            delete p;
        }
    }
};

struct ScatterEntry_140c42800 {
    SmartPtr_140c42800 key;
    uint64_t value;
    ScatterEntry_140c42800* next;

    __forceinline ~ScatterEntry_140c42800() {
        next = 0;
    }
};

struct ExtractFunctor_140c42800 {
    uint64_t* outValue;
};

struct ScatterTable_140c42800 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c42800* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140c42800* entries, uint32_t hash, const SmartPtr_140c42800* key, ExtractFunctor_140c42800* pred);
};

// src: PC_PDB_2019 0x140c42800
bool ScatterTable_140c42800::ConditionalRemoveAt(ScatterEntry_140c42800* entries, uint32_t hash, const SmartPtr_140c42800* key, ExtractFunctor_140c42800* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140c42800* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140c42800* prev = 0;
            do {
                if (cur->key.ptr == key->ptr) {
                    *pred->outValue = cur->value;
                    ScatterEntry_140c42800* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140c42800();
                    } else {
                        cur->~ScatterEntry_140c42800();
                        memcpy_s(cur, sizeof(ScatterEntry_140c42800), next, sizeof(ScatterEntry_140c42800));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c42800

// @f4 0x140c42930
namespace f4m_140c42930 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template <class F> BSContainer::ForEachResult ForEach(F& functor);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != nullptr; }

    T* pObject;
};

// src: PC_PDB_2019 (class names)
class TESForm {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual void VirtualFunction2E();
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual void VirtualFunction3C();
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void VirtualFunction4E();
    virtual void VirtualFunction4F();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction5A();
    virtual void VirtualFunction5B();
    virtual void VirtualFunction5C();
    virtual void VirtualFunction5D();
    virtual void VirtualFunction5E();
    virtual void VirtualFunction5F();
    virtual void VirtualFunction60();
    virtual void VirtualFunction61();
    virtual void VirtualFunction62();
    virtual void VirtualFunction63();
    virtual void VirtualFunction64();
    virtual void VirtualFunction65();
    virtual void VirtualFunction66();
};

// The spell type an active effect reports.  Reasoned name; 10 marks an addiction.
enum SPELL_TYPE {
    SPELL_TYPE_ADDICTION = 10
};

// src: PC_PDB_2019 (class name); the spell type is read through the vtable.
class MagicItem : public TESForm {
public:
    virtual SPELL_TYPE GetSpellType() const;
};

// src: PC_PDB_2019 (class name)
class EffectSetting {
public:
    enum {
        HIDE_IN_UI_BIT = 15
    };

    bool IsHiddenInUI() const { return ((uiFlags >> HIDE_IN_UI_BIT) & 1) != 0; }

    char Unknown00[0x70];
    unsigned int uiFlags;   // +0x70
};

// src: PC_PDB_2019 (class name and QEffectSetting)
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;

    char Unknown00[0x48];
    MagicItem* pSpell;     // +0x48
    char Unknown50[0x20];
    TESForm* pSource;      // +0x70  the item an addiction came from.  Reasoned name.
};

// src: PC_PDB_2019 (class names)
class BGSInventoryItem {
public:
    class Stack;
};

// src: PC_PDB_2019 (class name and GetItemIconID)
class PipboyInventoryData {
public:
    enum ITEM_ICON_ID {
        ITEM_ICON_NONE = 0x3b
    };

    static ITEM_ICON_ID GetItemIconID(TESForm* apForm, const BGSInventoryItem::Stack* apStack);
};

// src: PC_PDB_2019 (class name, AddEffect and the functor layout)
class PipboyStatsData {
private:
    void AddEffect(const BSTSmartPointer<ActiveEffect>& arEffect);

public:
    class PopulateActiveEffectsFunctor {
    public:
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arEffect)
        {
            if (arEffect) {
                MagicItem* pSpell = arEffect->pSpell;
                PipboyInventoryData::ITEM_ICON_ID eIcon;
                if (pSpell && pSpell->GetSpellType() == SPELL_TYPE_ADDICTION) {
                    TESForm* pSource = arEffect->pSource;
                    eIcon = PipboyInventoryData::GetItemIconID(pSource, nullptr);
                } else {
                    eIcon = PipboyInventoryData::GetItemIconID(pSpell, nullptr);
                }
                if (arEffect && !arEffect->QEffectSetting()->IsHiddenInUI() && eIcon != PipboyInventoryData::ITEM_ICON_NONE) {
                    rStatsData.AddEffect(arEffect);
                }
            }
            return BSContainer::Continue;
        }

        PipboyStatsData& rStatsData;
    };
};

// src: PC_PDB_2019 0x140c42930
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult
BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach(PipboyStatsData::PopulateActiveEffectsFunctor&);
}   // namespace f4m_140c42930

// @f4 0x140c429f0
namespace f4m_140c429f0 {
class TESObjectREFR;

void FUN_140c42930(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c429f0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c429f0()
{
    unk18++;
    FUN_140c42930(this);
    unk18--;
}
}   // namespace f4m_140c429f0

// @f4 0x140c42a10
namespace f4m_140c42a10 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c42930(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c42a10(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c42930(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c42a10

// @f4 0x140c42a50
namespace f4m_140c42a50 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140c42a50(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140c42a50(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c42a50

// @f4 0x140c42ac0
namespace f4m_140c42ac0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140c42ac0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140c42ac0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c42ac0

// @f4 0x140c42b30
namespace f4m_140c42b30 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140c42b30
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_140c42b30(HashTableHeader_140c42b30* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c42b30

// @f4 0x140c42ba0
namespace f4m_140c42ba0 {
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

extern "C" ScatterTableEntry* FUN_140c436d0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140c42ba0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140c42ba0(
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
                ScatterTableEntry* freeEntry = FUN_140c436d0(this, entries);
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
}   // namespace f4m_140c42ba0

// @f4 0x140c42d10
namespace f4m_140c42d10 {
struct RefKey_140c42d10 {
    uint64_t unk00;
    volatile long refCount;
};

struct SPKey_140c42d10 {
    RefKey_140c42d10* ptr;
    SPKey_140c42d10(const SPKey_140c42d10& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_140c42d10 {
    SPKey_140c42d10 key;
    uint64_t value;
    ScatterEntry_140c42d10* next;
    ScatterEntry_140c42d10(const SPKey_140c42d10& newKey, const uint64_t& newValue, ScatterEntry_140c42d10* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140c42d10;
extern ScatterEntry_140c42d10* FUN_140c43730(ScatterTable_140c42d10* table, ScatterEntry_140c42d10* entries);
extern void FUN_141b10830(uint32_t* outHash, RefKey_140c42d10* key, uint32_t seed);

struct ScatterTable_140c42d10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c42d10* sentinel;
    bool SetAt(ScatterEntry_140c42d10* entries, uint32_t hash, const SPKey_140c42d10* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x140c42d10
bool ScatterTable_140c42d10::SetAt(ScatterEntry_140c42d10* entries, uint32_t hash, const SPKey_140c42d10* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c42d10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c42d10(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c42d10* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c42d10* freeEntry = FUN_140c43730(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_140c42d10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c42d10(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c42d10), entry, sizeof(ScatterEntry_140c42d10));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c42d10(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c42d10

// @f4 0x140c42eb0
namespace f4m_140c42eb0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c43a20(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c42ba0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c42eb0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c42ba0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c43a20(table);
    }
}
}   // namespace f4m_140c42eb0

// @f4 0x140c42f40
namespace f4m_140c42f40 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// The 32-bit hash of a 64-bit key.
inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

struct TableEntry;

struct Table {
    void FUN_140c42f40(const uint64_t& key, void* value, TableEntry** result);
    bool FUN_140c42d10(TableEntry* entries, uint32_t hash, const uint64_t& key, void* value, TableEntry** result);
    void FUN_140c43b30();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;
};

// Inserts the key and value, growing the table until the insertion succeeds; `result` receives the entry.
void Table::FUN_140c42f40(const uint64_t& key, void* value, TableEntry** result)
{
    uint32_t hash = HashKey(key);
    while (!FUN_140c42d10(entries, hash, key, value, result)) {
        FUN_140c43b30();
    }
}
}   // namespace f4m_140c42f40
