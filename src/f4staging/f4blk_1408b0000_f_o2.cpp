// src/f4staging/f4blk_1408b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1408bf020
namespace f4m_1408bf020 {
// src: reasoned name

void* FUN_1408bef40(void*, void*);

void* FUN_1408bf020(char* rcx)
{
    return FUN_1408bef40(rcx + 208, rcx);
}
}   // namespace f4m_1408bf020

// @f4 0x1408bf030
namespace f4m_1408bf030 {
// src: reasoned name

void* FUN_1408bef40(void*, void*);

void* FUN_1408bf030(char* rcx)
{
    return FUN_1408bef40(rcx + 152, rcx);
}
}   // namespace f4m_1408bf030

// @f4 0x1408bf040
namespace f4m_1408bf040 {
// src: reasoned name

void* FUN_1408bef40(void*, void*);

void* FUN_1408bf040(char* rcx)
{
    return FUN_1408bef40(rcx + 120, rcx);
}
}   // namespace f4m_1408bf040

// @f4 0x1408bf050
namespace f4m_1408bf050 {
// src: reasoned name

void* FUN_1408bef40(void*, void*);

void* FUN_1408bf050(char* rcx)
{
    return FUN_1408bef40(rcx + 64, rcx);
}
}   // namespace f4m_1408bf050

// @f4 0x1408bf060
namespace f4m_1408bf060 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void FUN_14100ad90(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool FUN_1408bf060(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        FUN_14100ad90(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1408bf060

// @f4 0x1408bf0c0
namespace f4m_1408bf0c0 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void FUN_14100ad90(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool FUN_1408bf0c0(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        FUN_14100ad90(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1408bf0c0

// @f4 0x1408bf120
namespace f4m_1408bf120 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void FUN_14100ad90(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool FUN_1408bf120(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        FUN_14100ad90(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1408bf120

// @f4 0x1408bf180
namespace f4m_1408bf180 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool FUN_1408bf180(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_1408bf180

// @f4 0x1408bf1d0
namespace f4m_1408bf1d0 {
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool Check(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* target;              // 118
    char unk120[0x50];
    OrCheckChecker* checker;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool FUN_1408bf1d0(OrCheckOwner* owner)
{
    bool result = owner->target != 0;
    if (!result && owner->checker->Check(owner)) {
        result = true;
    }
    return result;
}
}   // namespace f4m_1408bf1d0

// @f4 0x1408bf230
namespace f4m_1408bf230 {
// The object tested here: a kind at +0x14 and a flags byte at +0x38.  src: reasoned name
struct ModeOwner {
    char unknown000[0x14];
    int kind;
    char unknown018[0x20];
    uint8_t flags;

    void FUN_1408bf230();
};

void FUN_1411d9940(ModeOwner* owner);
void FUN_1411dc520(ModeOwner* owner, int mode);

static inline int CurrentMode(ModeOwner* owner)
{
    return (owner->kind == 2 && (owner->flags & 1)) ? 2 : 0;
}

void ModeOwner::FUN_1408bf230()
{
    switch (CurrentMode(this)) {
    case 1:
        FUN_1411dc520(this, 6);
        break;
    case 2:
        FUN_1411d9940(this);
        break;
    }
}
}   // namespace f4m_1408bf230

// @f4 0x1408bf260
namespace f4m_1408bf260 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1408bf260(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1408bf260

// @f4 0x1408bf290
namespace f4m_1408bf290 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1408bf290(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1408bf290

// @f4 0x1408bf2c0
namespace f4m_1408bf2c0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_1408bf2c0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_1408bf2c0

// @f4 0x1408bf2f0
namespace f4m_1408bf2f0 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_1408bf2f0(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_1408bf2f0

// @f4 0x1408bf310
namespace f4m_1408bf310 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_1408bf310(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_1408bf310

// @f4 0x1408bf330
namespace f4m_1408bf330 {
// src: reasoned name. A 0x18-byte item.
struct ScrapItem18 {
    char bytes[0x18];
};

// src: reasoned name. The iterator handed back (one item pointer).
struct ScrapItem18Iterator {
    ScrapItem18* item;
};

// src: reasoned name (the class exists only to make the target a member). A scrap-heap array of 0x18-byte
// items (block at +8, count at +0x18).
class ScrapItem18Array_1408bf330 {
public:
    ScrapItem18Iterator FUN_1408bf330();

    void* heap;          // 00
    ScrapItem18* data;   // 08
    uint32_t capacity;   // 10
    uint32_t pad14;      // 14
    uint32_t size;       // 18
};

// src: reasoned name (BSTArray<T>::end, one instance of the template). The iterator past the last item, or a
// null one when the array is empty.
ScrapItem18Iterator ScrapItem18Array_1408bf330::FUN_1408bf330()
{
    ScrapItem18Iterator result;
    result.item = size == 0 ? 0 : data + size;
    return result;
}
}   // namespace f4m_1408bf330

// @f4 0x1408bf360
namespace f4m_1408bf360 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint64_t* FUN_1408bf360(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk18;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk08;
        uint64_t multiplier = static_cast<uint64_t>(count) * 5;
        *dest = base + (multiplier << 3);
    }

    return dest;
}
}   // namespace f4m_1408bf360

// @f4 0x1408bf390
namespace f4m_1408bf390 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1408bf390(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1408bf390

// @f4 0x1408bf3b0
namespace f4m_1408bf3b0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1408bf3b0(void **item);
};

bool HolderStub::FUN_1408bf3b0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1408bf3b0

// @f4 0x1408bf3f0
namespace f4m_1408bf3f0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_1408bf3f0(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_1408bf3f0(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1408bf3f0

// @f4 0x1408bf400
namespace f4m_1408bf400 {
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
bool FUN_1408bf400(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408bf400

// @f4 0x1408bf450
namespace f4m_1408bf450 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408bf450 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408bf450 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408bf450* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1408bf450* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1408bf450(void* context, Entry1408bf450** item)
{
    EntryManager1408bf450* manager = DAT_1458cd0a0;
    Entry1408bf450* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408bf450

// @f4 0x1408bf4a0
namespace f4m_1408bf4a0 {
// src: reasoned name. An object with a reference count at +0.
struct CountedAtZero {
    long refCount;  // 00
};

// src: reasoned name. A pair: an owner and a counted object it keeps a reference to.
struct OwnerAndCounted {
    void* owner;              // 00
    CountedAtZero* counted;   // 08
};

// src: reasoned name (a constructor, written out). Stores the owner and the counted object, taking a reference;
// returns the pair.
OwnerAndCounted* FUN_1408bf4a0(OwnerAndCounted* pair, void* owner, CountedAtZero* const* counted)
{
    pair->owner = owner;
    pair->counted = *counted;
    if (*counted) {
        _InterlockedIncrement(&(*counted)->refCount);
    }
    return pair;
}
}   // namespace f4m_1408bf4a0

// @f4 0x1408bf4c0
namespace f4m_1408bf4c0 {
void *FUN_1408bf4c0(void *object, void *value) {
  *reinterpret_cast<void **>(object) = value;
  void *result = object;
  if (value) {
    _InterlockedIncrement(
        reinterpret_cast<long *>(static_cast<char *>(value) + 8));
  }
  return result;
}
}   // namespace f4m_1408bf4c0

// @f4 0x1408bf4e0
namespace f4m_1408bf4e0 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_1408bf4e0(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_1408bf4e0(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1408bf4e0

// @f4 0x1408bf4f0
namespace f4m_1408bf4f0 {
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
bool FUN_1408bf4f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408bf4f0

// @f4 0x1408bf570
namespace f4m_1408bf570 {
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
bool FUN_1408bf570(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408bf570

// @f4 0x1408bf600
namespace f4m_1408bf600 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1408bf600(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408bf600

// @f4 0x1408bf620
namespace f4m_1408bf620 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1408bf620(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408bf620

// @f4 0x1408bf670
namespace f4m_1408bf670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408bf670(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1408bf670

// @f4 0x1408bf6c0
namespace f4m_1408bf6c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408bf6c0(ManagedObject* const& object)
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
}   // namespace f4m_1408bf6c0

// @f4 0x1408bf7b0
namespace f4m_1408bf7b0 {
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
bool FUN_1408bf7b0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408bf7b0

// @f4 0x1408bf800
namespace f4m_1408bf800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408bf800(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1408bf800

// @f4 0x1408bf8a0
namespace f4m_1408bf8a0 {
struct Vector4_1408bf8a0 {
    float x;
    float y;
    float z;
    float w;
};

struct Writer_1408bf8a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

void FUN_140d0a110(void* writer, uint32_t size);

void FUN_1408bf8a0(Vector4_1408bf8a0* value, Writer_1408bf8a0* writer)
{
    float x = value->x;
    float y = value->y;
    float z = value->z;

    uint32_t end = writer->used + 12;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    float* at = (float*)&writer->data[writer->used];
    at[0] = x;
    at[1] = y;
    at[2] = z;
    writer->used = end;

    float w = value->w;
    end = writer->used + 4;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    *(float*)&writer->data[writer->used] = w;
    writer->used = end;
}
}   // namespace f4m_1408bf8a0

// @f4 0x1408bf950
namespace f4m_1408bf950 {
extern "C" void FUN_140d06e20(void* self, void* src, uint32_t size, uint32_t align);

extern "C" void FUN_1408bf950(void* self, void* writer)
{
    FUN_140d06e20(writer, self, 0xC, 4);
    FUN_140d06e20(writer, reinterpret_cast<uint8_t*>(self) + 0xC, 4, 4);
}
}   // namespace f4m_1408bf950

// @f4 0x1408bf9a0
namespace f4m_1408bf9a0 {
class CombatPosition;
class CombatPositionMap;
extern "C" CombatPositionMap* DAT_145a5cd58;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T> class BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <> inline CombatPositionMap*& BSTSingletonSDM<CombatPositionMap>::Instance()
{
    return DAT_145a5cd58;
}

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* terminator)
        : BSTDefaultScatterTable<Key, Value>(terminator) {}
};

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap> {
public:
    class Key;
    CombatPositionMap();

private:
    BSTHashMap<Key, CombatPosition> positions;
    BSReadWriteLock lock;
};

extern "C" const BSTScatterTableEntry<CombatPositionMap::Key, CombatPosition> DAT_143756e10;

// src: PC_PDB_2019 0x1408bf9a0
CombatPositionMap::CombatPositionMap()
    : positions(&DAT_143756e10), lock(BSReadWriteLock())
{
    static_assert(offsetof(CombatPositionMap, lock) == 0x38, "position map lock layout");
}
}   // namespace f4m_1408bf9a0

// @f4 0x1408bf9f0
namespace f4m_1408bf9f0 {
extern "C" {
    void FUN_1408c3410(void* param_rcx);
    extern uint64_t DAT_145a5cd58;
}

void FUN_1408bf9f0(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x10);
    FUN_1408c3410(param_rcx_adj);
    DAT_145a5cd58 = 0;
}
}   // namespace f4m_1408bf9f0
