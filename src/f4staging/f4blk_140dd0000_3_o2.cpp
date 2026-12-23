// src/f4staging/f4blk_140dd0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "Actor.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140dd3030
namespace f4m_140dd3030 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual __int64 s162(int, __int64);
};

__declspec(noalias) void FUN_140dfd140(__int64, __int64, int, int);

struct BA_167e { struct E { char b[40]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int FUN_140dd3030(__int64 a0, __int64 a1)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    struct { __int64 rz_v; } v1010;


    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    struct { unsigned int rz_v; } v1026;
    __int64 v1027;
    __int64 v1032;
    __int64 v1041;

    __int64 v1043;
    unsigned int v1044;
    unsigned int v1062;


    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 16));
    ;
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)((__int64)(a0));
    ;
    v1010.rz_v = (__int64)(((BA_167e*)((__int64)(a0)))->begin()); v1007 = (__int64)(((BA_167e*)((__int64)(a0)))->end());
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    if (v1010.rz_v != v1007) {
        do {
            v1013 = (__int64)(*(__int64*)((char*)(v1008)));
            v1014 = (__int64)(*(__int64*)((char*)(v1010.rz_v)));
            v1015 = (unsigned int)(*(unsigned char*)((char*)(v1013)));
            if ((unsigned char)*(unsigned char*)((char*)(v1014) + 26) == (unsigned char)(v1015)) {
                v1016 = (__int64)(*(__int64*)((char*)(v1008) + 8));
                v1017 = (__int64)(*(__int64*)((char*)(v1010.rz_v) + 32));
                v1018 = (__int64)(*(__int64*)((char*)(v1016)));
                v1019 = (__int64)(*(__int64*)((char*)(v1018)));
                v1020 = (__int64)(*(__int64*)((char*)(v1019)));
                if ((__int64)*(__int64*)((char*)(v1017) + 16) == v1020) {
                    v1021 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                    v1022 = (unsigned int)(*(int*)((char*)(v1021)));
                    v1023 = (unsigned int)(((unsigned int)*(int*)((char*)(v1017) + 24) < v1022) ? (unsigned int)*(int*)((char*)(v1017) + 24) : v1022);
                    *(int*)((char*)(v1017) + 24) = (int)(v1023);
                    v1024 = (__int64)(*(__int64*)((char*)(v1018) + 8));
                    *(int*)((char*)(v1024)) -= (int)(v1023);
                    v1025 = (__int64)(*(__int64*)((char*)(v1018) + 16));
                    v1026.rz_v = (unsigned int)(*(int*)((char*)(v1010.rz_v) + 24));
                    v1027 = (__int64)(*(__int64*)((char*)(v1025)));
                    v1032 = (__int64)((vc0*)(v1025))->s162((int)((int)(v1023)), (__int64)(v1017));
                    v1041 = (__int64)(*(__int64*)((char*)(v1018) + 16));

                    v1043 = (__int64)(v1032);
                    v1044 = (unsigned int)(v1026.rz_v);
                    FUN_140dfd140((__int64)(v1041), (__int64)(v1043), (int)((int)(v1044)), (int)((int)(((unsigned int)((unsigned int)0)))));
                }
            }
            v1010.rz_v = (__int64)(v1010.rz_v + (__int64)40);
        } while (v1010.rz_v != v1007);
    }
    v1062 = (unsigned int)((int)1);
    return (int)((int)(v1062));
}
}   // namespace f4m_140dd3030

// @f4 0x140dd3100
namespace f4m_140dd3100 {
// src: PC_PDB_2019 0x140dd3100

namespace BSContainer {
    enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};

class BGSEquipIndex {
public:
    unsigned int index;
};

class EquippedWeaponData {};

class EquippedItem {
public:
    TESObjectWEAP* object;
    char pad[0x10];
    BGSEquipIndex equipIndex;
    char pad2[4];
    EquippedWeaponData* weaponData;
};

struct Holder {
    Actor* actor;
    void** process;
};

struct MatchHolder {
    unsigned char const* type;
    Holder** holder;
};

struct NotifyArgs {
    unsigned int code;
    BGSEquipIndex index;
};

extern void* DAT_145ac64f0;
extern "C" void FUN_140d5b120(void*, void*, void*, BGSEquipIndex, bool);
extern "C" void FUN_140e79aa0(void*, void*);
extern "C" void FUN_140e6f680(void*, uint8_t);

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return 0 == size ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult FUN_140dd3100(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, MatchHolder const& functor)
{
    EquippedItem* it = self->begin();
    EquippedItem* last = self->end();
    for (; it != last; ++it) {
        if (it->object->type == *functor.type) {
            Holder* __restrict h = *functor.holder;
            TESObjectWEAP* __restrict weapon = it->object;
            if (weapon) {
                BGSEquipIndex eqi = it->equipIndex;
                FUN_140d5b120(DAT_145ac64f0, h->actor, weapon, eqi, false);
            }

            void** pp = h->process;
            NotifyArgs args;
            args.code = 0x2;
            args.index = ((&it->equipIndex)[0]);
            FUN_140e79aa0(*pp, &args);
            FUN_140e6f680(it->weaponData, false);
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140dd3100

// @f4 0x140dd31d0
namespace f4m_140dd31d0 {
class Entry;

extern "C" void FUN_140078140(Entry* entry);

class EntryArray
{
public:
    uint32_t FUN_140dd31d0();

    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t EntryArray::FUN_140dd31d0()
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        if (entry != 0)
            FUN_140078140(entry);
    }
    return 1;
}
}   // namespace f4m_140dd31d0

// @f4 0x140dd3220
namespace f4m_140dd3220 {
struct Info_140dd3220
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Entry_140dd3220
{
    Info_140dd3220* info;       // 0x00
    char pad08[0x18 - 8];
    uint32_t id;                // 0x18
    char pad1c[0x28 - 0x1c];
};

struct Target_140dd3220;
void FUN_140dbb0d0(Target_140dd3220* target, uint32_t id);

struct Context_140dd3220
{
    uint8_t* kind;              // 0x00
    Target_140dd3220** target;  // 0x08
};

struct List_140dd3220
{
    Entry_140dd3220* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140dd3220* begin() { return size == 0 ? 0 : data; }
    Entry_140dd3220* end() { return size == 0 ? 0 : data + size; }
};

int FUN_140dd3220(List_140dd3220* list, Context_140dd3220* ctx)
{
    Entry_140dd3220* it = list->begin();
    Entry_140dd3220* last = list->end();
    for (; it != last; ++it)
    {
        if (it->info->kind == *ctx->kind)
            FUN_140dbb0d0(*ctx->target, it->id);
    }
    return 1;
}
}   // namespace f4m_140dd3220

// @f4 0x140dd32a0
namespace f4m_140dd32a0 {
namespace Movement { struct MaxSpeeds; }
class BGSMovementType
{
public:
    static BGSMovementType* GetMovementTypeFromID(const BSFixedString& arID);
    char pad[0x28];
    char speeds[1];     // 0x28
};
namespace MovementUtils { bool CanStrafe(const Movement::MaxSpeeds& arSpeeds); }

struct StrafeFunctor_140dd32a0
{
    bool* pCanStrafe;

    int operator()(const BSFixedString& arID) const
    {
        BGSMovementType* t = BGSMovementType::GetMovementTypeFromID(arID);
        *pCanStrafe = t && MovementUtils::CanStrafe(*(const Movement::MaxSpeeds*)t->speeds);
        return *pCanStrafe == 0 ? 1 : 0;
    }
};

class ArrayOfStrings_140dd32a0
{
public:
    int FUN_140dd32a0(const StrafeFunctor_140dd32a0& functor) const;

    BSFixedString* data;    // 0x00
    uint32_t cap;           // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10
};

int ArrayOfStrings_140dd32a0::FUN_140dd32a0(const StrafeFunctor_140dd32a0& functor) const
{
    const BSFixedString* it = size == 0 ? 0 : data;
    const BSFixedString* end = size == 0 ? 0 : data + size;
    int result = 1;
    for (; it != end; ++it)
    {
        result = functor(*it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd32a0

// @f4 0x140dd3340
namespace f4m_140dd3340 {
// FUN_140dd3340: hands each item of an array whose object has the filter's type to FUN_140dc72b0 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140dc72b0(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140dc72b0(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140dd3340(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140dd3340(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd3340

// @f4 0x140dd34d0
namespace f4m_140dd34d0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_140dd33e0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_140dd34d0(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_140dd33e0(owner->part, argument);
}
}   // namespace f4m_140dd34d0

// @f4 0x140dd3540
namespace f4m_140dd3540 {
extern "C" void FUN_140078340(void* element, uint8_t flag);

class ObjectArray
{
public:
    uint32_t FUN_140dd3540();

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::FUN_140dd3540()
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            FUN_140078340(item, 1);
    }
    return 1;
}
}   // namespace f4m_140dd3540

// @f4 0x140dd3590
namespace f4m_140dd3590 {
// FUN_140dd3590: hands each item of an array whose object has the filter's type to FUN_140dc7390 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140dc7390(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140dc7390(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140dd3590(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140dd3590(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd3590

// @f4 0x140dd36c0
namespace f4m_140dd36c0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_140dd3630(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_140dd36c0(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_140dd3630(owner->part, argument);
}
}   // namespace f4m_140dd36c0

// @f4 0x140dd3730
namespace f4m_140dd3730 {
struct Target_140dd3730
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry_140dd3730
{
    Target_140dd3730* target;   // 0x00
    char pad08[0x18];
    void* handler;              // 0x20
};

struct Functor_140dd3730
{
    const uint8_t* type;        // 0x00
    uint8_t*** value;           // 0x08
};

struct Array_140dd3730
{
    Entry_140dd3730* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140dd3730* begin() { return size == 0 ? 0 : data; }
    Entry_140dd3730* end() { return size == 0 ? 0 : data + size; }
};

void FUN_140e6f680(void* handler, uint8_t value) throw();

int FUN_140dd3730(Array_140dd3730* array, Functor_140dd3730* functor)
{
    Entry_140dd3730* it = array->begin();
    Entry_140dd3730* last = array->end();
    for (; it != last; ++it)
    {
        if (it->target->type == *functor->type)
            FUN_140e6f680(it->handler, ***functor->value);
    }
    return 1;
}
}   // namespace f4m_140dd3730

// @f4 0x140dd37c0
namespace f4m_140dd37c0 {
// Calls FUN_140e6f5d0 on the object (+0x20) of every 0x28-byte entry whose form has the wanted form type; always
// continues. Reached only through a pointer table, so its real name is unknown.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;   // 1a
};

struct Target;
void FUN_140e6f5d0(Target* target);

struct FormEntry
{
    TESForm* form;          // 00
    char unk08[0x20 - 0x08];
    Target* target;         // 20
};

struct FormEntryArray
{
    FormEntry* data;        // 00
    uint64_t capacity;      // 08
    uint32_t size;          // 10

    FormEntry* begin() { FormEntry* p = 0; if (size) p = data; return p; }
    FormEntry* end() { FormEntry* p = 0; if (size) p = data + size; return p; }
};

struct FormTypeFilter
{
    const uint8_t* formType;
};

int FUN_140dd37c0(FormEntryArray& entries, const FormTypeFilter& filter)
{
    for (FormEntry* it = entries.begin(), *last = entries.end(); it != last; ++it) {
        if (it->form->formType == *filter.formType)
            FUN_140e6f5d0(it->target);
    }
    return 1;
}
}   // namespace f4m_140dd37c0

// @f4 0x140dd3840
namespace f4m_140dd3840 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140dd3840 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140dd3840 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int FUN_140dc76e0(void* context, Entry_140dd2080_140dd3840* entry);

int FUN_140dd3840(Owner_140dd2080_140dd3840* owner, void* context) {
    Entry_140dd2080_140dd3840* last = 0;
    Entry_140dd2080_140dd3840* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140dd3840*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140dd3840*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = FUN_140dc76e0(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd3840

// @f4 0x140dd38c0
namespace f4m_140dd38c0 {
struct Form
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t revision;
    uint8_t type;
};

struct FormEntry
{
    Form* form;
    unsigned char entryState[0x20];
};

struct FormArray
{
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    FormEntry* Begin() const
    {
        FormEntry* first = 0;
        if (count)
            first = entries;
        return first;
    }

    FormEntry* End() const
    {
        FormEntry* end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct Visitor;
enum VisitResult
{
    Continue = 1
};

VisitResult FUN_140dc6520(Visitor* visitor, FormEntry* entry);

struct VisitContext
{
    const uint8_t* formType;
    Visitor* const* visitor;


};

VisitResult FUN_140dd38c0(const FormArray* forms, const VisitContext& context)
{
    FormEntry* entry = forms->Begin();
    FormEntry* end = forms->End();
    if (entry != end)
    {
        VisitResult result;
        do
        {
            if (entry->form->type == *context.formType)
            {
                const VisitResult callbackResult = FUN_140dc6520(*context.visitor, entry);
                result = callbackResult;
                if (callbackResult != Continue)
                    return callbackResult;
            }
            else
            {
                result = Continue;
            }
            ++entry;
        } while (entry != end);
        return result;
    }
    return Continue;
}
}   // namespace f4m_140dd38c0

// @f4 0x140dd3960
namespace f4m_140dd3960 {
// FUN_140dd3960: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t FUN_140dccb90(void* visitor, NiPointer<RefCounted> entry);

uint32_t FUN_140dd3960(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return FUN_140dccb90(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140dd3960

// @f4 0x140dd3a00
namespace f4m_140dd3a00 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140dd3a00
{
    explicit BSAutoLock_140dd3a00(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140dd3a00() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Part_140dd3a00
{
    char data[0x10];
};

struct Owner_140dd3a00
{
    char pad000[0x18];
    Part_140dd3a00 part;        // 0x18
};

extern BSSpinLock DAT_1458d0658;

void FUN_140dd3960(Part_140dd3a00* part, void* argument) throw();

void FUN_140dd3a00(Owner_140dd3a00* self, void* argument)
{
    BSAutoLock_140dd3a00 guard(&DAT_1458d0658);
    FUN_140dd3960(&self->part, argument);
}
}   // namespace f4m_140dd3a00

// @f4 0x140dd3a70
namespace f4m_140dd3a70 {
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

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// An equip slot form.  src: RTTI
class BGSEquipSlot;

// An object with its instance data.  src: modding community (CommonLibF4, name); layout src: reasoned
struct BGSObjectInstance {
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// The data an equipped item carries.  src: RTTI
class EquippedItemData {
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// An item an actor has equipped.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x28 bytes)
struct EquippedItem {
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;                  // src: reasoned (+0x10)
    uint32_t equipIndex;                      // src: reasoned (+0x18)
    BSTSmartPointer<EquippedItemData> data;   // src: reasoned (+0x20)
};

// The data of an equipped weapon.  src: RTTI
class EquippedWeaponData : public EquippedItemData {
public:
    // EquippedWeaponData::ReleaseSounds  // src: modding community (Buffout 4 PDB)
    void FUN_140e6f680(bool immediately);
};

// The array of an actor's equipped items.  src: modding community (Buffout 4 PDB, name)
class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    EquippedItem* begin() { return empty() ? 0 : static_cast<EquippedItem*>(data); }
    EquippedItem* end() { return empty() ? 0 : static_cast<EquippedItem*>(data) + size; }

    // BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<_lambda_ba68b3c5b2f4f46fec81c7cc02385626_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_140dd3a70(F& functor);
};

// _lambda_ba68b3c5b2f4f46fec81c7cc02385626_: releases the sounds of the equipped items of one form type (its type has
// no name in C++).
struct ReleaseSoundsBa68b3c5 {
    BSContainer::ForEachResult operator()(EquippedItem& item)
    {
        if (item.item.object->formType == formType) {
            static_cast<EquippedWeaponData*>(item.data.get())->FUN_140e6f680(false);
        }
        return BSContainer::kContinue;
    }

    const uint8_t& formType;
};

// Calls the lambda on each equipped item until it says to stop.
template <>
BSContainer::ForEachResult EquippedItemArray::FUN_140dd3a70<ReleaseSoundsBa68b3c5>(ReleaseSoundsBa68b3c5& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (EquippedItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd3a70

// @f4 0x140dd3af0
namespace f4m_140dd3af0 {
struct Element
{
    unsigned char unknown000[0x10];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_140dde860(Element* element, const void* source);

uint32_t FUN_140dd3af0(const ElementArray* array, const void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        FUN_140dde860(element, source);
    return 1;
}
}   // namespace f4m_140dd3af0

// @f4 0x140dd3be0
namespace f4m_140dd3be0 {
class Actor;

class TESForm {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

class TESObjectWEAP : public TESForm {};

class BGSEquipIndex {
public:
    unsigned int index;
};

class TaskQueueInterface {
public:
    void QueueReparentWeapon(Actor* apActor, const TESObjectWEAP* apWeapon, BGSEquipIndex aEquipIndex, bool abForce);
};

extern TaskQueueInterface* DAT_145ac64f0;

struct EquippedItem {
    TESForm* object;
    uint64_t instanceData;
    uint64_t equipSlot;
    BGSEquipIndex equipIndex;
    uint32_t pad1C;
    uint64_t data;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct ActorOwner {
    Actor* actor;
};

struct ReparentWeaponsFunctor {
    const uint8_t& formType;
    ActorOwner* const& owner;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const {
        TESObjectWEAP* weapon = item.object->formType == formType ? static_cast<TESObjectWEAP*>(item.object) : 0;
        if (weapon) {
            DAT_145ac64f0->QueueReparentWeapon(owner->actor, weapon, item.equipIndex, false);
        }
        return BSContainer::kContinue;
    }
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct const_iterator {
        const EquippedItem* ptr;
        const_iterator() : ptr(0) {}
        explicit const_iterator(const EquippedItem* p) : ptr(p) {}
        const EquippedItem& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    const EquippedItem* GetData() const { return static_cast<const EquippedItem*>(data); }

    BSContainer::ForEachResult FUN_140dd3be0(const ReparentWeaponsFunctor& functor) const;
};

// src: PC_PDB_2019 0x140dd3be0
BSContainer::ForEachResult EquippedItemArray::FUN_140dd3be0(const ReparentWeaponsFunctor& functor) const {
    const EquippedItem* endIt = 0;
    const EquippedItem* it = 0;
    if (size) {
        it = GetData();
    }
    if (size) {
        endIt = GetData() + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != endIt && result == BSContainer::kContinue; ++it) {
        result = functor(*it);
    }
    return result;
}
}   // namespace f4m_140dd3be0

// @f4 0x140dd3c80
namespace f4m_140dd3c80 {
namespace BSContainer{enum ForEachResult{Stop,Continue};}
class TBO_InstanceData;class EquippedItemData;class ActorValueInfo;class Actor;class BGSSoundDescriptorForm;
class TESForm{public:virtual ~TESForm();void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;};class TESBoundObject:public TESForm{};
template<class T>class NiPointer{public:T* pObject;};
class BGSEquipSlot;
template<class T>class BSTArrayConstIterator{const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A>class BSTArray:public A,public BSTArrayBase{public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}template<class F>BSContainer::ForEachResult ForEach(const F& functor)const{BSTArrayConstIterator<T> current=begin();const T* finish=end();BSContainer::ForEachResult result=BSContainer::Continue;for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}return result;}};
class BGSObjectInstance{public:TESBoundObject* object;TBO_InstanceData* data;};class BGSEquipIndex{public:unsigned int value;};
class EquippedItem{public:BGSObjectInstance Item;const BGSEquipSlot* pEquipSlot;BGSEquipIndex EquipIndex;NiPointer<EquippedItemData> spData;};
class TESObjectWEAP:public TESBoundObject{public:class InstanceData{public:unsigned char precedingInstanceData[48];BGSSoundDescriptorForm* pIdleSound;};BGSSoundDescriptorForm* GetIdleSound()const{return *reinterpret_cast<BGSSoundDescriptorForm*const*>(reinterpret_cast<const char*>(this)+456);}};
template<class T>class BGSObjectInstanceT:public BGSObjectInstance{};
class EquippedItemData{};
class EquippedWeaponData:public EquippedItemData{public:void PreloadWeapon(Actor*,const BGSObjectInstanceT<TESObjectWEAP>&);void SetupFireSounds(const Actor&,const BGSObjectInstanceT<TESObjectWEAP>&);};
namespace ActorSounds{void PlayWeaponIdleSound(const Actor&,BGSEquipIndex,const BGSSoundDescriptorForm&);}
struct WeaponSetupAction{Actor* actor;const bool& playIdle;
 void operator()(const EquippedItem& entry,BGSEquipIndex index)const{
 const BGSObjectInstance& item=entry.Item;
 const BGSObjectInstanceT<TESObjectWEAP>& instance=static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(item);
 static_cast<EquippedWeaponData*>(entry.spData.pObject)->PreloadWeapon(actor,instance);static_cast<EquippedWeaponData*>(entry.spData.pObject)->SetupFireSounds(*actor,instance);
 if(playIdle){const TESObjectWEAP::InstanceData* data=static_cast<const TESObjectWEAP::InstanceData*>(static_cast<const void*>(item.data));BGSSoundDescriptorForm* sound=data?data->pIdleSound:static_cast<const TESObjectWEAP*>(item.object)->GetIdleSound();if(sound)ActorSounds::PlayWeaponIdleSound(*actor,index,*sound);}
 }
};
struct WeaponSetupVisitor{const unsigned char& formType;WeaponSetupAction*const& setup;
 BSContainer::ForEachResult operator()(const EquippedItem& item)const{if(item.Item.object->cFormType==formType)(*setup)(item,item.EquipIndex);return BSContainer::Continue;}
};
// src: PC_PDB_2019 0x140dd3c80
// src: reasoned names for weapon preload and idle-sound captures
template<>template<>BSContainer::ForEachResult BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<WeaponSetupVisitor>(const WeaponSetupVisitor& functor)const{
 BSTArrayConstIterator<EquippedItem> current=begin();const EquippedItem* finish=end();BSContainer::ForEachResult result=BSContainer::Continue;for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}return result;
}
}   // namespace f4m_140dd3c80

// @f4 0x140dd3d60
namespace f4m_140dd3d60 {
// FUN_140dd3d60: hands each item of an array whose object has the filter's type to FUN_140dc8ed0 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140dc8ed0(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140dc8ed0(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140dd3d60(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140dd3d60(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dd3d60

// @f4 0x140dd3e00
namespace f4m_140dd3e00 {
class FilteredElement;
class FilterVisitor;

bool FUN_140fc91c0(FilteredElement** element);                         // whether the element takes part
uint32_t FUN_140dcc830(FilterVisitor* visitor, FilteredElement** element);  // visits it; returns 1 to go on

// A BSTArray of element pointers.
struct FilteredElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

inline FilteredElement** BeginOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data);
}

inline FilteredElement** EndOf(FilteredElementArray* array)
{
    return array->size == 0 ? 0 : static_cast<FilteredElement**>(array->data) + array->size;
}

// Visits the element when it passes the filter; returns 1 (go on) for one that does not.
inline uint32_t VisitIfKept(FilterVisitor** visitor, FilteredElement** element)
{
    uint32_t result = 1;
    if (FUN_140fc91c0(element)) {
        result = FUN_140dcc830(*visitor, element);
    }
    return result;
}

// src: reasoned name (one instance of a filtered walk template). Hands each element that passes the filter to the
// visitor until it asks to stop, and returns its last answer (1 when the walk reached the end).
uint32_t FUN_140dd3e00(FilteredElementArray* array, FilterVisitor** visitor)
{
    FilteredElement** it = BeginOf(array);
    FilteredElement** end = EndOf(array);
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = VisitIfKept(visitor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140dd3e00

// @f4 0x140dd3ea0
namespace f4m_140dd3ea0 {
// An interaction the reference can be made to perform.  // src: PDB 1.10.155
class RefrInteraction
{
public:
    void* pVtbl;            // 0x00
    volatile long refCount; // 0x08
};

// BSTArrayIterator<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> >  // src: PDB 1.10.155
struct InteractionIterator
{
    RefrInteraction* const* pCurrent;
};

// BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InteractionArray : BSTArrayHeapAllocator, BSTArrayBase
{
    InteractionIterator begin() const
    {
        InteractionIterator it;
        it.pCurrent = nullptr;
        if (size != 0)
            it.pCurrent = reinterpret_cast<RefrInteraction* const*>(data);
        return it;
    }

    RefrInteraction* const* end() const
    {
        RefrInteraction* const* p = nullptr;
        if (size != 0)
            p = reinterpret_cast<RefrInteraction* const*>(data) + size;
        return p;
    }
};

// Actor::SetFlyState lambda.  // src: PDB 1.10.155
int FUN_140dccc50(void* functor, RefrInteraction** ppInteraction);

// BSTArray<...>::ForEach<Actor::SetFlyState lambda>  // src: PDB 1.10.155
int FUN_140dd3ea0(InteractionArray* array, void* functor)
{
    InteractionIterator it[1];
    it[0] = array->begin();
    RefrInteraction* const* pEnd = array->end();

    int result = 1;
    while (it[0].pCurrent != pEnd)
    {
        RefrInteraction* pInteraction = *it[0].pCurrent;
        if (pInteraction != nullptr)
            _InterlockedIncrement(&pInteraction->refCount);
        result = FUN_140dccc50(functor, &pInteraction);
        if (result != 1)
            break;
        ++it[0].pCurrent;
    }
    return result;
}
}   // namespace f4m_140dd3ea0

// @f4 0x140dd3f40
namespace f4m_140dd3f40 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_140dd3ea0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_140dd3f40(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_140dd3ea0(owner->part, argument);
}
}   // namespace f4m_140dd3f40

// @f4 0x140dd3fc0
namespace f4m_140dd3fc0 {
void FUN_141b10930(void*);
void FUN_140dd8d90(void*, void*);
void FUN_141b10bf0(void*);

void FUN_140dd3fc0(void* apArg1, void* apArg2)
{
    FUN_141b10930(apArg1);
    FUN_140dd8d90((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        FUN_141b10bf0(apArg1);
    }
}
}   // namespace f4m_140dd3fc0
