// src/f4staging/f4blk_140a20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140a211c0
namespace f4m_140a211c0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a211c0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a211c0

// @f4 0x140a21210
namespace f4m_140a21210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a21210(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a21210

// @f4 0x140a21450
namespace f4m_140a21450 {
// src: reasoned name. An object with a byte at +0xb0.
struct ByteAtb0 {
    char unk00[0xb0];
    uint8_t value;  // b0
};

void FUN_1420f1d40(ByteAtb0* object, uint8_t value);  // takes the object and the byte

// src: reasoned name (one instance of a forwarding template). Calls 0x1420f1d40 with the object and its byte at +0xb0.
void FUN_140a21450(ByteAtb0* object)
{
    FUN_1420f1d40(object, object->value);
}
}   // namespace f4m_140a21450

// @f4 0x140a21470
namespace f4m_140a21470 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	unsigned char ub0;
};

extern void* DAT_142d14858[];
extern void* DAT_142d14890[];
void FUN_1420f1ad0();
void FUN_1420f1d40(Object*, unsigned int);

Object* FUN_140a21470(Object* apThis)
{
	FUN_1420f1ad0();
	apThis->pVtable = DAT_142d14858;
	apThis->ub0 = 0;
	apThis->pVtable50 = DAT_142d14890;
	FUN_1420f1d40(apThis, 0);
	return apThis;
}
}   // namespace f4m_140a21470

// @f4 0x140a214c0
namespace f4m_140a214c0 {
struct HUDCompassDirectionMarker
{
    void* m0;
    uint8_t pad8[0x48];
    void* m50;
    uint8_t pad58[0x58];
    unsigned char mb0;
    uint8_t padb1[0x7];
    unsigned char mb8;
    uint8_t padb9[0x7];
    unsigned char mc0;
    uint8_t padc1[0x47];
    float fHeading;
};

struct ObjectInterface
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
    virtual void vf12(void*);
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint32_t padc;
    void* m10;
};

struct DisplayObjectInit
{
    uint8_t pad0[0xe0];
    void* me0;
    void* me8;
    uint8_t padf0[0x8];
    void* mf8;
    uint64_t m100;
};

extern ObjectInterface* DAT_146577eb0;
extern unsigned char DAT_142d14858[];
extern unsigned char DAT_142d14890[];
extern unsigned char DAT_142d148a8[];
extern unsigned char DAT_142d148e0[];
void FUN_140a08eb0(void*, void*);
void FUN_141b427e0(void*);
void FUN_1420b9c80(void*, void*, void*);
void* FUN_1420f0dc0(void*, void*, const char*);
void FUN_1420f10c0(void*, const char*, const char*);
void FUN_1420f1ad0(void*, void*, void*);
void FUN_1420f1d40(void*, int);
void* FUN_14210d040(void*, const char*);
void FUN_14210d1c0(void*, void*);
bool FUN_14210d680(void*, void*);

HUDCompassDirectionMarker* FUN_140a214c0(HUDCompassDirectionMarker* apThis, void* arParentObject, float afDirection, void* apLocalizationString)
{
    DisplayObjectInit init;
    GFxValue direction;
    void* pInit = FUN_14210d040(&init, "DirectionMarkerWidget");
    FUN_1420f1ad0(apThis, arParentObject, pInit);
    apThis->m0 = DAT_142d14858;
    apThis->m50 = DAT_142d14890;
    apThis->mb0 = 0;
    FUN_1420f1d40(apThis, 0);
    FUN_140a08eb0(init.mf8, (void*)(init.m100));
    if (init.mf8 != 0)
    {
        DAT_146577eb0->vf12(init.mf8);
    }
    FUN_141b427e0(&init.me8);
    FUN_141b427e0(&init.me0);
    apThis->m0 = DAT_142d148a8;
    apThis->m50 = DAT_142d148e0;
    void* result = FUN_1420f0dc0((uint8_t*)apThis + 8, &direction, "Direction_tf");
    FUN_14210d1c0(&apThis->mb8, result);
    uint32_t flags = direction.m8;
    if (((uint8_t)(flags >> 6) & 1) != 0)
    {
        FUN_1420b9c80(direction.m0, &direction, direction.m10);
    }
    apThis->fHeading = afDirection;
    FUN_1420f10c0(&apThis->mc0, "autoSize", "center");
    FUN_14210d680(&apThis->mb8, apLocalizationString);
    return apThis;
}
}   // namespace f4m_140a214c0

// @f4 0x140a21d80
namespace f4m_140a21d80 {
// FUN_140a21d80: sets the 32-bit value at +0xDC to zero.
// src: reasoned (name unknown)
struct Object_140a21d80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint32_t unkD8;  // D8
    uint32_t value;  // DC

    void FUN_140a21d80();
};

void Object_140a21d80::FUN_140a21d80()
{
    value = 0;
}
}   // namespace f4m_140a21d80

// @f4 0x140a21da0
namespace f4m_140a21da0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_140a21da0(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_140a21da0(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140a21da0

// @f4 0x140a21db0
namespace f4m_140a21db0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a21db0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a21db0

// @f4 0x140a21e30
namespace f4m_140a21e30 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a21e30(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a21e30

// @f4 0x140a21ec0
namespace f4m_140a21ec0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a21ec0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a21ec0

// @f4 0x140a21f10
namespace f4m_140a21f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a21f10(ManagedObject* const& object)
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
}   // namespace f4m_140a21f10

// @f4 0x140a21f90
namespace f4m_140a21f90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a21f90(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a21f90

// @f4 0x140a21fb0
namespace f4m_140a21fb0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a21fb0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a21fb0
