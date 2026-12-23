// src/f4staging/f4blk_140f00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f00060
namespace f4m_140f00060 {
extern "C" {
    float FUN_140effe20(void* param_rcx, void* param_rdx, uint8_t param_r8);
    extern float DAT_142c48d60;
}

extern "C" bool FUN_140f00060(void* param_rcx, void* param_rdx)
{
    float result = FUN_140effe20(param_rcx, param_rdx, 1);
    return (result >= DAT_142c48d60) != 0;
}
}   // namespace f4m_140f00060

// @f4 0x140f00090
namespace f4m_140f00090 {
extern "C" void FUN_140dffd00(void* a, void** out, uint32_t c);
extern "C" void FUN_1412be3f0(void* a, uint8_t b);
extern "C" uint32_t DAT_1458e2998;
extern "C" void* DAT_145aa4388;
extern "C" void* DAT_1459dbd18;
extern "C" uint8_t DAT_1459dbc18;
extern "C" uint8_t DAT_1459dbc50;
extern "C" uint8_t DAT_1459dbc88;
extern "C" uint8_t DAT_1459dbcc0;

struct RefCounted_140f00090 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140f00090(uint8_t flag)
{
    void* out[2];
    FUN_140dffd00(DAT_145aa4388, out, DAT_1458e2998);
    void* ptr = out[0];
    if (ptr != nullptr) {
        void* r8 = out[1];
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(ptr) + 0x158);
        bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl[1])(reinterpret_cast<uint8_t*>(ptr) + 0x158, DAT_1459dbd18, r8);
        uint8_t* rax;
        uint8_t* rcx;
        if (r) {
            rax = &DAT_1459dbc18;
            rcx = &DAT_1459dbc50;
        } else {
            rax = &DAT_1459dbc88;
            rcx = &DAT_1459dbcc0;
        }
        if (flag != 0) {
            rcx = rax;
        }
        void* target = *reinterpret_cast<void**>(rcx + 0x20);
        FUN_1412be3f0(target, 1);
    }
    RefCounted_140f00090* rc = static_cast<RefCounted_140f00090*>(out[1]);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
}
}   // namespace f4m_140f00090

// @f4 0x140f00140
namespace f4m_140f00140 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f00140(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f00140

// @f4 0x140f001c0
namespace f4m_140f001c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f001c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f001c0

// @f4 0x140f00250
namespace f4m_140f00250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f00250(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f00250

// @f4 0x140f00270
namespace f4m_140f00270 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f00270(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f00270

// @f4 0x140f002c0
namespace f4m_140f002c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f002c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f002c0

// @f4 0x140f00310
namespace f4m_140f00310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f00310(ManagedObject* const& object)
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
}   // namespace f4m_140f00310

// @f4 0x140f003f0
namespace f4m_140f003f0 {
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
int FUN_140f003f0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f003f0

// @f4 0x140f00430
namespace f4m_140f00430 {
void FUN_1400115b0(void* apArg1);

int FUN_140f00430(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f00430

// @f4 0x140f004c0
namespace f4m_140f004c0 {
struct Form_140f004c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f004c0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f004c0** form);

struct Functor_140f004c0
{
    const uint8_t* formType;
    Collector_140f004c0** collector;

    uint32_t operator()(Form_140f004c0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f004c0(Functor_140f004c0* self, Form_140f004c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f004c0

// @f4 0x140f00560
namespace f4m_140f00560 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f00560Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Actor;

// An untyped handle.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
class Unknown140f00560UntypedHandle {
public:
    Unknown140f00560UntypedHandle(const Unknown140f00560UntypedHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
class Unknown140f00560Handle : public Unknown140f00560UntypedHandle {
};

// ShouldDisplayHUDMarker (anonymous namespace).  src: PC_PDB_2019 0x140effb60
bool FUN_140effb60(Unknown140f00560Handle ahActor, const NiPoint3& arPlayerPos, float aCompassDistSquare);

// A position in the array.
class Unknown140f00560Iterator {
public:
    explicit Unknown140f00560Iterator(Unknown140f00560Handle* item) : item(item) {}
    Unknown140f00560Handle*& Get() { return item; }
    Unknown140f00560Handle& operator*() const { return *item; }
    Unknown140f00560Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140f00560Iterator& other) const { return item != other.item; }

    Unknown140f00560Handle* item;
};

// A BSTArray<BSPointerHandle<Actor> > on the heap allocator.  src: PC_PDB_2019 0x140f00560
class Unknown140f00560Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f00560Iterator begin()
    {
        Unknown140f00560Handle* first = nullptr;
        if (size) {
            first = static_cast<Unknown140f00560Handle*>(data);
        }
        return Unknown140f00560Iterator(first);
    }
    Unknown140f00560Iterator end()
    {
        Unknown140f00560Handle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140f00560Handle*>(data) + size;
        }
        return Unknown140f00560Iterator(last);
    }

    void Add(const Unknown140f00560Handle& item)
    {
        Unknown140f00560Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140f00560Handle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140f00560Handle*>(data) + index) Unknown140f00560Handle(item);
        }
    }

    struct Lambda;
    // Visits every handle with the HUD marker lambda.  src: PC_PDB_2019 0x140f00560
    BSContainer::ForEachResult FUN_140f00560(const Lambda& functor);
};

// The player.  src: PC_PDB_2019 PlayerCharacter (ActorsToDisplayOnTheHUDArray at 0xc80)
class PlayerCharacter {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5a0;
    void* unk5a8;
    void* unk5b0;
    void* unk5b8;
    void* unk5c0;
    void* unk5c8;
    void* unk5d0;
    void* unk5d8;
    void* unk5e0;
    void* unk5e8;
    void* unk5f0;
    void* unk5f8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6a0;
    void* unk6a8;
    void* unk6b0;
    void* unk6b8;
    void* unk6c0;
    void* unk6c8;
    void* unk6d0;
    void* unk6d8;
    void* unk6e0;
    void* unk6e8;
    void* unk6f0;
    void* unk6f8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7a0;
    void* unk7a8;
    void* unk7b0;
    void* unk7b8;
    void* unk7c0;
    void* unk7c8;
    void* unk7d0;
    void* unk7d8;
    void* unk7e0;
    void* unk7e8;
    void* unk7f0;
    void* unk7f8;
    void* unk800;
    void* unk808;
    void* unk810;
    void* unk818;
    void* unk820;
    void* unk828;
    void* unk830;
    void* unk838;
    void* unk840;
    void* unk848;
    void* unk850;
    void* unk858;
    void* unk860;
    void* unk868;
    void* unk870;
    void* unk878;
    void* unk880;
    void* unk888;
    void* unk890;
    void* unk898;
    void* unk8a0;
    void* unk8a8;
    void* unk8b0;
    void* unk8b8;
    void* unk8c0;
    void* unk8c8;
    void* unk8d0;
    void* unk8d8;
    void* unk8e0;
    void* unk8e8;
    void* unk8f0;
    void* unk8f8;
    void* unk900;
    void* unk908;
    void* unk910;
    void* unk918;
    void* unk920;
    void* unk928;
    void* unk930;
    void* unk938;
    void* unk940;
    void* unk948;
    void* unk950;
    void* unk958;
    void* unk960;
    void* unk968;
    void* unk970;
    void* unk978;
    void* unk980;
    void* unk988;
    void* unk990;
    void* unk998;
    void* unk9a0;
    void* unk9a8;
    void* unk9b0;
    void* unk9b8;
    void* unk9c0;
    void* unk9c8;
    void* unk9d0;
    void* unk9d8;
    void* unk9e0;
    void* unk9e8;
    void* unk9f0;
    void* unk9f8;
    void* unka00;
    void* unka08;
    void* unka10;
    void* unka18;
    void* unka20;
    void* unka28;
    void* unka30;
    void* unka38;
    void* unka40;
    void* unka48;
    void* unka50;
    void* unka58;
    void* unka60;
    void* unka68;
    void* unka70;
    void* unka78;
    void* unka80;
    void* unka88;
    void* unka90;
    void* unka98;
    void* unkaa0;
    void* unkaa8;
    void* unkab0;
    void* unkab8;
    void* unkac0;
    void* unkac8;
    void* unkad0;
    void* unkad8;
    void* unkae0;
    void* unkae8;
    void* unkaf0;
    void* unkaf8;
    void* unkb00;
    void* unkb08;
    void* unkb10;
    void* unkb18;
    void* unkb20;
    void* unkb28;
    void* unkb30;
    void* unkb38;
    void* unkb40;
    void* unkb48;
    void* unkb50;
    void* unkb58;
    void* unkb60;
    void* unkb68;
    void* unkb70;
    void* unkb78;
    void* unkb80;
    void* unkb88;
    void* unkb90;
    void* unkb98;
    void* unkba0;
    void* unkba8;
    void* unkbb0;
    void* unkbb8;
    void* unkbc0;
    void* unkbc8;
    void* unkbd0;
    void* unkbd8;
    void* unkbe0;
    void* unkbe8;
    void* unkbf0;
    void* unkbf8;
    void* unkc00;
    void* unkc08;
    void* unkc10;
    void* unkc18;
    void* unkc20;
    void* unkc28;
    void* unkc30;
    void* unkc38;
    void* unkc40;
    void* unkc48;
    void* unkc50;
    void* unkc58;
    void* unkc60;
    void* unkc68;
    void* unkc70;
    void* unkc78;
    Unknown140f00560Array ActorsToDisplayOnTheHUDArray;
};

// The lambda's captures: the player position, the compass distance and the player.
struct Unknown140f00560Array::Lambda {
    const NiPoint3* pPlayerPos;
    const float* pCompassDistSquare;
    PlayerCharacter* pPlayer;

    BSContainer::ForEachResult operator()(Unknown140f00560Handle hActor) const
    {
        const float& fDist = *pCompassDistSquare;
        if (FUN_140effb60(hActor, *pPlayerPos, fDist)) {
            pPlayer->ActorsToDisplayOnTheHUDArray.Add(hActor);
        }
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult Unknown140f00560Array::FUN_140f00560(const Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown140f00560Handle& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140f00560

// @f4 0x140f00650
namespace f4m_140f00650 {
// Each element is tested against two values carried by the caller's context.
int FUN_140f006d0(void* element, void* first, void* second);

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
int FUN_140f00650(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140f006d0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140f00650

// @f4 0x140f006d0
namespace f4m_140f006d0 {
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
uint32_t FUN_140f006d0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140f006d0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140f006d0

// @f4 0x140f007a0
namespace f4m_140f007a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found;
    __int64 copy;
};

extern void* DAT_145aa4388;
void* FUN_140023740(void*, void*);
void FUN_140f012f0(void*, void*);
bool FUN_141025f90(void*, void*);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    FUN_140023740(&handle, &holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

static inline bool AcceptGroup(__int64 a1, __int64 group)
{
    if (!FUN_141025f90((void*)group, DAT_145aa4388)) {
        return false;
    }
    *(int*)((char*)a1 + 4) += *(int*)((char*)group + 0x30);
    return *(uint32_t*)((char*)group + 0x98) <= 0;
}

void FUN_140f007a0(__int64 a0, __int64 a1)
{
    uint32_t i = 0;
    if (0 < *(uint16_t*)((char*)a0 + 0x1a)) {
        do {
            __int64* arr = *(__int64**)((char*)a0 + 0x10);
            __int64 group = arr[i];
            if (group != 0) {
                if (AcceptGroup(a1, group)) {
                    uint32_t j = 0;
                    if (*(uint32_t*)((char*)group + 0x30) > j) {
                        do {
                            __int64 members = *(__int64*)((char*)group + 0x20);
                            uint32_t handle = *(uint32_t*)((char*)members + (__int64)j * 0x18);
                            int64_t spmember = GetSmartPointer(handle);
                            if (spmember != 0) {
                                FUN_140f012f0((void*)a1, (void*)spmember);
                                __int64 ref = spmember + 0x20;
                                long n = _InterlockedDecrement((long*)((char*)ref + 8));
                                if ((n & 0x3ff) == 0) {
                                    ((vc0*)ref)->s1();
                                }
                            }
                            j++;
                        } while (j < *(uint32_t*)((char*)group + 0x30));
                    }
                }
            }
            i++;
        } while (i < *(uint16_t*)((char*)a0 + 0x1a));
    }
}
}   // namespace f4m_140f007a0

// @f4 0x140f008b0
namespace f4m_140f008b0 {
struct Object
{
    uint8_t unknown000[0x40];
    uint32_t* items;
    uint8_t unknown048[0x8];
    uint32_t count;
};

bool FUN_140f00bd0(void* destination, uint32_t* element, uint32_t* items);

void FUN_140f008b0(Object* object, void* destination)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
        keepGoing = FUN_140f00bd0(destination, &object->items[index], object->items);
}
}   // namespace f4m_140f008b0

// @f4 0x140f00b10
namespace f4m_140f00b10 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void FUN_140f00b10(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_140f00b10

// @f4 0x140f00b70
namespace f4m_140f00b70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140f00b70(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140f00b70
