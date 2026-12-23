// src/f4staging/f4blk_1409e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1409e53f0
namespace f4m_1409e53f0 {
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
bool FUN_1409e53f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e53f0

// @f4 0x1409e5440
namespace f4m_1409e5440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409e5440(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409e5440

// @f4 0x1409e54a0
namespace f4m_1409e54a0 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409e54a0(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_1409e54a0

// @f4 0x1409e54d0
namespace f4m_1409e54d0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1409e54d0(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_1409e54d0

// @f4 0x1409e5500
namespace f4m_1409e5500 {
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
bool FUN_1409e5500(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e5500

// @f4 0x1409e5580
namespace f4m_1409e5580 {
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
bool FUN_1409e5580(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e5580

// @f4 0x1409e5600
namespace f4m_1409e5600 {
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
bool FUN_1409e5600(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409e5600

// @f4 0x1409e56b0
namespace f4m_1409e56b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409e56b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409e56b0

// @f4 0x1409e56d0
namespace f4m_1409e56d0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409e56d0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409e56d0

// @f4 0x1409e5720
namespace f4m_1409e5720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409e5720(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409e5720

// @f4 0x1409e5770
namespace f4m_1409e5770 {
// Streamed resource entry; the load state is in bits 28-30 of a word other threads update.
struct ResourceEntry
{
    uint8_t pad00[0xc];
    volatile uint32_t stateFlags;  // 0x0c

    uint32_t GetState() const { return stateFlags & 0x70000000; }
};

struct ResourceQueue;

// Resource manager; its pending queue is at 0x100.
struct ResourceManager
{
    uint8_t pad000[0x100];
    uint8_t pendingQueue[8];  // 0x100
};

extern ResourceManager* DAT_1438ccfd0;

void FUN_1400041b0(void* queue, ResourceEntry* entry);

// Visitor: requeues entries whose state is 1 or 2; always continues.
bool FUN_1409e5770(ResourceEntry** entryPointer)
{
    ResourceManager* manager = DAT_1438ccfd0;
    ResourceEntry* entry = *entryPointer;
    uint32_t state = entry->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pendingQueue, entry);
        state = entry->GetState();  // re-read after queuing
    }
    return true;
}
}   // namespace f4m_1409e5770

// @f4 0x1409e57d0
namespace f4m_1409e57d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409e57d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409e57d0

// @f4 0x1409e5820
namespace f4m_1409e5820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409e5820(ManagedObject* const& object)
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
}   // namespace f4m_1409e5820

// @f4 0x1409e58a0
namespace f4m_1409e58a0 {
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
int FUN_1409e58a0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409e58a0

// @f4 0x1409e58e0
namespace f4m_1409e58e0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_1409e58e0(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_1409e58e0

// @f4 0x1409e5920
namespace f4m_1409e5920 {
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
int FUN_1409e5920(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409e5920

// @f4 0x1409e5950
namespace f4m_1409e5950 {
struct Screen_1409e5950
{
    char pad00[8];
    void* model;                    // 0x08
    void* second;                   // 0x10
    void* third;                    // 0x18
    uint8_t flag;                   // 0x20
};

struct Node_1409e5950
{
    char pad00[0x4e];
    uint8_t flag;                   // 0x4e
};

struct LoadOptions_1409e5950
{
    void* parent;
    uint8_t a : 1;
    uint8_t b : 1;
    uint8_t c : 1;
    uint8_t d : 1;
    uint8_t e : 1;
    uint8_t f : 1;
};

extern Screen_1409e5950* DAT_145a5f890;
extern const char DAT_142d119d8[];

void* FUN_14204cab0();
Node_1409e5950* FUN_140ae59b0(void* manager, int id, float scale, bool flag);
void FUN_141ba55b0(bool flag);
void FUN_141c8df60(const char* path, void** out, LoadOptions_1409e5950* options);
void FUN_1409e5c90(Screen_1409e5950* self);

Screen_1409e5950* FUN_1409e5950(Screen_1409e5950* self)
{
    DAT_145a5f890 = self;
    self->model = 0;
    self->second = 0;
    self->third = 0;
    self->flag = 0;
    Node_1409e5950* node = FUN_140ae59b0(FUN_14204cab0(), 13, 0.0f, true);
    node->flag = 0;
    LoadOptions_1409e5950 options;
    options.parent = 0;
    options.a = 1;
    options.b = 0;
    options.c = 1;
    options.d = 1;
    options.e = 1;
    options.f = 1;
    FUN_141ba55b0(false);
    FUN_141c8df60("Interface/Objects/LoadScreen/LoadScreen02.nif", &self->model, &options);
    FUN_141c8df60(DAT_142d119d8, &self->second, &options);
    FUN_1409e5c90(self);
    FUN_141ba55b0(true);
    return self;
}
}   // namespace f4m_1409e5950

// @f4 0x1409e5a10
namespace f4m_1409e5a10 {
struct BSFixedString;

struct NiNode
{
    virtual ~NiNode();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ModelEntry
{
    void* data;
};

struct ReleaseBucket
{
    ModelEntry* entries[3];
};

struct ModelEntryDB
{
    unsigned char pad[0x88700];
    ReleaseBucket buckets[512];
    volatile uint32_t uiStep;
};

struct BackgroundScreenModel
{
    void* singleton;
    ModelEntry* hModel;
    ModelEntry* hModelTranslucent;
    NiNode* spNode;
    bool bShowing;
    ~BackgroundScreenModel();
};

extern "C" const BSFixedString& FUN_14204cab0(void);
extern "C" void* FUN_140ae5ca0(const BSFixedString& name);
extern "C" void FUN_140ae5ad0(void* renderer);
extern "C" bool FUN_141b6e100(ModelEntry* entry);
extern "C" void FUN_14000e6f0(ReleaseBucket* bucket, ModelEntry* entry);

extern "C" ModelEntryDB* DAT_1458cd0a0;
extern "C" BackgroundScreenModel* DAT_145a5f890;

// src: PC_PDB_2019 0x1409e5a10
BackgroundScreenModel::~BackgroundScreenModel()
{
    void* renderer = FUN_140ae5ca0(FUN_14204cab0());
    if (renderer != nullptr)
        FUN_140ae5ad0(renderer);

    NiNode* node = spNode;
    if (node != nullptr)
    {
        uint32_t newRefCount = _InterlockedDecrement(&node->refCount);
        if (newRefCount == 0)
            node->DeleteThis();
    }

    ModelEntry* entry = hModelTranslucent;
    if (entry != nullptr)
    {
        ModelEntryDB* db = DAT_1458cd0a0;
        if (FUN_141b6e100(entry))
        {
            uint32_t index = db->uiStep + 511;
            index &= 511;
            FUN_14000e6f0(&db->buckets[index], entry);
        }
    }

    entry = hModel;
    if (entry != nullptr)
    {
        ModelEntryDB* db = DAT_1458cd0a0;
        if (FUN_141b6e100(entry))
        {
            uint32_t index = db->uiStep + 511;
            index &= 511;
            FUN_14000e6f0(&db->buckets[index], entry);
        }
    }

    DAT_145a5f890 = nullptr;
}
}   // namespace f4m_1409e5a10

// @f4 0x1409e5b00
namespace f4m_1409e5b00 {
// FUN_1409e5b00: passes its argument to FUN_14204cab0 and that result on to FUN_140ae5ca0.
// src: reasoned (name unknown)
void* FUN_14204cab0(void* a_value);
void FUN_140ae5ca0(void* a_value);

void FUN_1409e5b00(void* a_value)
{
    FUN_140ae5ca0(FUN_14204cab0(a_value));
}
}   // namespace f4m_1409e5b00

// @f4 0x1409e5b20
namespace f4m_1409e5b20 {
struct View
{
    enum { kSetEnabledSlot = 45 };
    const void* const* dispatch;

    void SetEnabled(bool enabled)
    {
        typedef void (*SetEnabledFunction)(View*, bool);
        reinterpret_cast<SetEnabledFunction>(dispatch[kSetEnabledSlot])(this, enabled);
    }
};

struct ViewOwner
{
    const void* vtable;
    void* owner;
    uintptr_t viewFlags;
    void* viewData;
    View* view;
};

struct InterfaceManager;
struct InterfaceState;

InterfaceManager* FUN_14204cab0();
InterfaceState* FUN_140ae5ca0(InterfaceManager* manager);
void FUN_140ae5bc0(InterfaceState* state, bool updateCurrent);

struct ViewSwitcher
{
    const void* vtable;
    ViewOwner* primary;
    ViewOwner* secondary;
    void* switchContext;
    bool initialized;

    void FUN_1409e5b20(bool enablePrimary, bool forceUpdate);
};

void ViewSwitcher::FUN_1409e5b20(bool enablePrimary, bool forceUpdate)
{
    if (!initialized || forceUpdate)
    {
        secondary->view->SetEnabled(!enablePrimary);
        primary->view->SetEnabled(enablePrimary);
        FUN_140ae5bc0(FUN_140ae5ca0(FUN_14204cab0()), false);
        initialized = true;
    }
}
}   // namespace f4m_1409e5b20

// @f4 0x1409e5ba0
namespace f4m_1409e5ba0 {
void* FUN_14204cab0();            // the top-level object
void* FUN_140ae5ca0(void* top);    // its part
void FUN_140ae5c10(void* part);    // handles the part

// src: reasoned name. An object with a pending flag at +0x20.
struct PendingFlagOwner {
    char unk00[0x20];
    bool pending;  // 20
};

// src: reasoned name. Handles the pending work once and clears the flag.
void FUN_1409e5ba0(PendingFlagOwner* owner)
{
    if (owner->pending) {
        FUN_140ae5c10(FUN_140ae5ca0(FUN_14204cab0()));
        owner->pending = false;
    }
}
}   // namespace f4m_1409e5ba0

// @f4 0x1409e5be0
namespace f4m_1409e5be0 {
struct Refd {
    void** vtable;
    uint32_t refCount;
};

struct Target {
    void** vtable;
    uint32_t unk008;
    uint32_t unk00c;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01c;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02c;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03c;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04c;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05c;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06c;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07c;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08c;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09c;
    uint32_t unk0a0;
    uint32_t unk0a4;
    uint32_t unk0a8;
    uint32_t unk0ac;
    uint32_t unk0b0;
    uint32_t unk0b4;
    uint32_t unk0b8;
    uint32_t unk0bc;
    uint32_t unk0c0;
    uint32_t unk0c4;
    uint32_t unk0c8;
    uint32_t unk0cc;
    uint32_t unk0d0;
    uint32_t unk0d4;
    uint32_t unk0d8;
    uint32_t unk0dc;
    uint32_t unk0e0;
    uint32_t unk0e4;
    uint32_t unk0e8;
    uint32_t unk0ec;
    uint32_t unk0f0;
    uint32_t unk0f4;
    uint32_t unk0f8;
    uint32_t unk0fc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint16_t level;
};

struct Request {
    Request() : unk08(0), unk10(0), unk18(0), value(0.0f) {}
    float value;
    void* unk08;
    void* unk10;
    int32_t unk18;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Target* target;
};

void ProcessForwardableRequest(void* target, void* request);

void FUN_1409e5be0(Owner* owner, Refd* arg)
{
    Refd* held = arg;
    arg = 0;
    Target* t = owner->target;
    if (t->level > 2)
        ((void (*)(Target*, int, Refd**))t->vtable[62])(t, 2, &arg);
    if (held)
        ((void (*)(Target*, Refd*, bool))owner->target->vtable[58])(owner->target, held, true);
    Request req;
    ProcessForwardableRequest(owner->target, &req);
    if (arg) {
        Refd* p = arg;
        uint32_t n = _InterlockedDecrement((long*)&p->refCount);
        if (n == 0)
            ((void (*)(Refd*))p->vtable[1])(p);
    }
}
}   // namespace f4m_1409e5be0
