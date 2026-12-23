// src/f4staging/f4blk_1409b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <float.h>

// @f4 0x1409bc000
namespace f4m_1409bc000 {
extern uint32_t DAT_145a5d1f4;
extern const char DAT_142d10488[];
extern uint32_t DAT_145a5d1f0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bc000()
{
    if ((DAT_145a5d1f4 & 1) == 0) {
        DAT_145a5d1f4 |= 1;
        DAT_145a5d1f0 = FUN_14108a550(DAT_142d10488);
    }
    return DAT_145a5d1f0;
}
}   // namespace f4m_1409bc000

// @f4 0x1409bc040
namespace f4m_1409bc040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};


extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d10448[];
extern unsigned char DAT_142d104a8[];
void FUN_1408a0a00(void*, void*, int);

void* FUN_1409bc040(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m0 = DAT_142c4cc38;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apArg1->m20 = apArg2;
    apArg1->m28 = apArg3;
    (&apArg1->m0)[0] = DAT_142d10448;
    apArg1->m2c = 0;
    FUN_1408a0a00(apArg1->m20, apArg1, apArg3);
    apArg1->m0 = DAT_142d104a8;
    return apArg1;
}
}   // namespace f4m_1409bc040

// @f4 0x1409bc380
namespace f4m_1409bc380 {
extern uint32_t DAT_145a5d1fc;
extern const char DAT_142d104e8[];
extern uint32_t DAT_145a5d1f8;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bc380()
{
    if ((DAT_145a5d1fc & 1) == 0) {
        DAT_145a5d1fc |= 1;
        DAT_145a5d1f8 = FUN_14108a550(DAT_142d104e8);
    }
    return DAT_145a5d1f8;
}
}   // namespace f4m_1409bc380

// @f4 0x1409bc3c0
namespace f4m_1409bc3c0 {
void FUN_1408a0a00(void* target, void* controller);
float FUN_141b12e50(float first, float second);

extern long DAT_145c08e70;
extern float DAT_1437226a0;
extern float DAT_1437226b8;
extern float DAT_145ac7a08;

struct CombatVector {
    float x;
    float y;
    float z;
};

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual void Slot0();

    uint32_t refCount;
};

struct CombatZero {
    CombatZero()
    {
        value = 0;
    }

    int value;
};

class CombatViewController : public NiRefObject {
public:
    CombatViewController(void* target, int mode) : target(target), mode(mode)
    {
        FUN_1408a0a00(this->target, this);
    }

    virtual void Slot1();

    CombatVector position;
    char unknown1C[4];
    void* target;
    int mode;
    CombatZero unknown2C;
};

struct CombatGlanceState {
    CombatGlanceState()
    {
        unknown30 = 0;
        unknown34 = -3.402823466e+38f;
        unknown38 = -3.402823466e+38f;
    }

    int unknown30;
    float unknown34;
    float unknown38;
};

class CombatViewControllerGlance : public CombatViewController {
public:
    CombatViewControllerGlance(void* target, int mode, const CombatVector* start, float offset, float length);

    virtual void Slot2();

    CombatGlanceState state;
};

// src: RTTI
CombatViewControllerGlance::CombatViewControllerGlance(void* target, int mode, const CombatVector* start, float offset, float length)
    : CombatViewController(target, mode)
{
    position = *start;
    if (!(length > 0.0f)) {
        length = FUN_141b12e50(DAT_1437226a0, DAT_1437226b8);
    }
    state.unknown34 = DAT_145ac7a08 + offset - length;
    state.unknown38 = length;
}
}   // namespace f4m_1409bc3c0

// @f4 0x1409bc560
namespace f4m_1409bc560 {
// src: PC_PDB_2019 0x1409bc560  CombatViewControllerGlance::Update
extern "C" float DAT_145ac7a08;

struct CombatViewControllerGlance
{
    char pad00[0x20];           // 0x00
    void* owner;                // 0x20  pCombatController
    char pad28[4];              // 0x28
    uint32_t flags;             // 0x2c  Flags.Flags
    char pad30[4];              // 0x30
    float started;              // 0x34  Timer.fStartTime
    float duration;             // 0x38  Timer.fTargetTime

    void Update();  // src: PC_PDB_2019 0x1409bc560
};

extern "C" void FUN_1408a1090(void* pCombatController, void* pCombatObject);
extern "C" void FUN_1409bc730(CombatViewControllerGlance* glance);

void CombatViewControllerGlance::Update()
{
    float elapsed = DAT_145ac7a08 - started;
    if ((static_cast<uint8_t>(flags) & 1) != 0)
    {
        if (elapsed >= duration)
        {
            flags |= 2;
            FUN_1408a1090(owner, this);
        }
        else
        {
            FUN_1409bc730(this);
        }
    }
    else if (elapsed >= duration)
    {
        FUN_1409bc730(this);
        flags |= 1;
        float d = duration;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        float now = DAT_145ac7a08;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        duration = d;
        started = now;
    }
}
}   // namespace f4m_1409bc560

// @f4 0x1409bc670
namespace f4m_1409bc670 {
void FUN_14108b4c0(void* object, void* arg);
void FUN_140d06e20(void* arg, void* dest, uint32_t first, uint32_t second);
void FUN_1408ab020(void* dest, void* arg);
void FUN_140009f10(void* arg, void* dest);
void FUN_140e8f110(void* dest, void* arg);

struct GlanceViewState {
    char before[0x10];
    char array10[0x10];
    void* pointer20;
    uint32_t field28;
    uint32_t field2c;
    uint32_t field30;
    uint32_t field34;
};

void FUN_1409bc670(GlanceViewState* self, void* arg) {
    const uint32_t count = 4;
    FUN_14108b4c0(self, arg);
    self->pointer20 = 0;
    FUN_140d06e20(arg, &self->array10, count + 8, count);
    FUN_140d06e20(arg, &self->field28, count, count);
    FUN_1408ab020(&self->field2c, arg);
    FUN_140009f10(arg, &self->field30);
    FUN_140e8f110(&self->field34, arg);
}
}   // namespace f4m_1409bc670

// @f4 0x1409bc6f0
namespace f4m_1409bc6f0 {
extern uint32_t DAT_145a5d204;
extern const char DAT_142d10558[];
extern uint32_t DAT_145a5d200;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bc6f0()
{
    if ((DAT_145a5d204 & 1) == 0) {
        DAT_145a5d204 |= 1;
        DAT_145a5d200 = FUN_14108a550(DAT_142d10558);
    }
    return DAT_145a5d200;
}
}   // namespace f4m_1409bc6f0

// @f4 0x1409bc7b0
namespace f4m_1409bc7b0 {
struct CombatViewControllerPath;

struct CombatViewControllerPath
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    unsigned int m30; // +0x30
    unsigned int m34; // +0x34
};

struct StackObj20
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


extern int DAT_145a5ccec;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d10448[];
extern unsigned char DAT_142d10588[];
void FUN_14087a350(void*, int, void*);
void FUN_1408a0a00(void*, void*, int);
void FUN_1409b3be0(void*, void*);
void FUN_1409bced0();

void* FUN_1409bc7b0(CombatViewControllerPath* apThis, void* apCombatController, int aePriority)
{
    StackObj20 tmp;
    apThis->m0 = DAT_142c4cc38;
    apThis->m8 = 0;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    apThis->m20 = apCombatController;
    apThis->m28 = aePriority;
    apThis->m0 = DAT_142d10448;
    (&apThis->m2c)[0] = 0;
    FUN_1408a0a00(apThis->m20, apThis, aePriority);
    (&apThis->m0)[0] = DAT_142d10588;
    apThis->m30 = 0xff7fffff;
    apThis->m34 = 0xff7fffff;
    FUN_1409b3be0(&tmp, apThis);
    tmp.m10 = (void*)FUN_1409bced0;
    FUN_14087a350(apCombatController, DAT_145a5ccec, &tmp);
    apThis->m2c |= 2;
    return apThis;
}
}   // namespace f4m_1409bc7b0

// @f4 0x1409bc860
namespace f4m_1409bc860 {
extern uint32_t DAT_145a5ccec;

struct EventHandle_1409bc860
{
    void* data;
    void* extra;
};

class CombatViewControllerPath;

void FUN_1409b3be0(EventHandle_1409bc860* result, CombatViewControllerPath* path);
void FUN_14087ecd0(void* owner, uint32_t eventID, EventHandle_1409bc860* handle);
void FUN_1408a0a70(void* owner, void* controller);

class NiRefObject_FUN_14108a530
{
public:
    virtual ~NiRefObject_FUN_14108a530() throw();

    long refCount;
};

class CombatViewController : public NiRefObject_FUN_14108a530
{
public:
    virtual ~CombatViewController() throw()
    {
        if (owner)
            FUN_1408a0a70(owner, this);
    }

    char pad10[0x10];
    void* owner;              // 0x20
    uint32_t type;
    uint32_t state;
};

class CombatViewControllerPath : public CombatViewController
{
public:
    virtual ~CombatViewControllerPath() throw()
    {
        if (owner)
        {
            EventHandle_1409bc860 handle;
            FUN_1409b3be0(&handle, this);
            FUN_14087ecd0(owner, DAT_145a5ccec, &handle);
        }
    }

    void FUN_1409bc860();
};

void CombatViewControllerPath::FUN_1409bc860()
{
    this->CombatViewControllerPath::~CombatViewControllerPath();
}
}   // namespace f4m_1409bc860

// @f4 0x1409bca70
namespace f4m_1409bca70 {
extern "C" void FUN_1409b3be0(void* out, void* self);
extern "C" void FUN_14087ecd0(void* a, uint32_t b, void* c);
extern "C" uint32_t DAT_145a5ccec;

struct Cls_1409bca70 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern "C" void FUN_1409bca70(Cls_1409bca70* self)
{
    if (self->ptr20 != nullptr) {
        uint8_t local[0x10];
        FUN_1409b3be0(local, self);
        FUN_14087ecd0(self->ptr20, DAT_145a5ccec, local);
    }
    self->ptr20 = nullptr;
}
}   // namespace f4m_1409bca70

// @f4 0x1409bcb10
namespace f4m_1409bcb10 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x30.  src: reasoned name
struct Owner {
    char unknown000[0x30];
    Member member;

    void FUN_1409bcb10(Arg* arg);
};

void FUN_1409bbec0(Owner* owner, Arg* arg);
void FUN_140e8f060(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::FUN_1409bcb10(Arg* arg)
{
    FUN_1409bbec0(this, arg);
    FUN_140e8f060(&member, arg);
}
}   // namespace f4m_1409bcb10

// @f4 0x1409bcb50
namespace f4m_1409bcb50 {
struct LoadBuffer;

// A position.
struct Point3
{
    float x;
    float y;
    float z;
};

struct SavedHandle
{
    uint32_t value;
};

struct SavedPath
{
    uint64_t data;
};

// Combat view controller that follows a path.  src: RTTI (CombatViewControllerPath)
struct CombatViewControllerPath
{
    uint8_t unk00[0x10];
    Point3 position;     // 0x10
    uint8_t unk1c[0x4];
    void* cachedPath;    // 0x20
    float progress;      // 0x28
    SavedHandle target;  // 0x2c
    SavedPath path;      // 0x30

    void FUN_1409bcb50(LoadBuffer* buffer);
};

void FUN_14108b4c0(CombatViewControllerPath* controller, LoadBuffer* buffer);
void FUN_140d06e20(LoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);
void FUN_1408ab020(SavedHandle* handle, LoadBuffer* buffer);
void FUN_140e8f110(SavedPath* path, LoadBuffer* buffer);

// Loads the controller from a save: base data, position, progress, target and path.
void CombatViewControllerPath::FUN_1409bcb50(LoadBuffer* buffer)
{
    FUN_14108b4c0(this, buffer);
    cachedPath = 0;
    FUN_140d06e20(buffer, &position, sizeof(Point3), 4);
    FUN_140d06e20(buffer, &progress, 4, 4);
    FUN_1408ab020(&target, buffer);
    FUN_140e8f110(&path, buffer);
}
}   // namespace f4m_1409bcb50

// @f4 0x1409bcbc0
namespace f4m_1409bcbc0 {
extern "C" void FUN_1409b3be0(void* out, void* self);
extern "C" void FUN_14087a350(void* self, uint32_t id, void* out);
extern "C" void FUN_1409bced0();
extern "C" uint32_t DAT_145a5ccec;

struct FUN_1409bcbc0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_1409bcbc0(FUN_1409bcbc0_Struct* self)
{
    if (self->unk20 != nullptr) {
        uint8_t buffer[0x20];
        FUN_1409b3be0(buffer, self);
        uint32_t id = DAT_145a5ccec;
        void* target = self->unk20;
        *reinterpret_cast<void**>(buffer + 0x10) = reinterpret_cast<void*>(&FUN_1409bced0);
        FUN_14087a350(target, id, buffer);
    }
}
}   // namespace f4m_1409bcbc0

// @f4 0x1409bcc10
namespace f4m_1409bcc10 {
extern uint32_t DAT_145a5d20c;
extern const char DAT_142d105c8[];
extern uint32_t DAT_145a5d208;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bcc10()
{
    if ((DAT_145a5d20c & 1) == 0) {
        DAT_145a5d20c |= 1;
        DAT_145a5d208 = FUN_14108a550(DAT_142d105c8);
    }
    return DAT_145a5d208;
}
}   // namespace f4m_1409bcc10

// @f4 0x1409bcc60
namespace f4m_1409bcc60 {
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
bool FUN_1409bcc60(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409bcc60

// @f4 0x1409bcce0
namespace f4m_1409bcce0 {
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
bool FUN_1409bcce0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409bcce0

// @f4 0x1409bcd70
namespace f4m_1409bcd70 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1409bcd70(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409bcd70

// @f4 0x1409bcd90
namespace f4m_1409bcd90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409bcd90(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409bcd90

// @f4 0x1409bcde0
namespace f4m_1409bcde0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409bcde0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409bcde0

// @f4 0x1409bce30
namespace f4m_1409bce30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409bce30(ManagedObject* const& object)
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
}   // namespace f4m_1409bce30

// @f4 0x1409bcea0
namespace f4m_1409bcea0 {
void FUN_1409b3be0(void*);
void FUN_1409bced0(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_1409bcea0(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_1409bced0;
    return apArg1;
}
}   // namespace f4m_1409bcea0

// @f4 0x1409bced0
namespace f4m_1409bced0 {
struct StateHandle;

struct TransitionState
{
    uint32_t transitionState[11];
    uint32_t flags;
    float lowerLimit;
    float upperLimit;
};

struct StateChange
{
    uintptr_t eventState[2];
    uint32_t kind;
    uint32_t phase;
};

TransitionState* FUN_1409b3c20(const StateHandle* handle);

void FUN_1409bced0(const StateHandle* handle, const StateChange& change)
{
    TransitionState* state = FUN_1409b3c20(handle);
    const uint32_t phase = change.phase;
    const uint32_t kHasLimits = 2;
    if (phase == 2)
    {
        state->flags &= ~kHasLimits;
    }
    else if (change.kind - 1 <= 3 && phase >= 5)
    {
        float& lowerLimit = state->lowerLimit;
        float& upperLimit = state->upperLimit;
        lowerLimit = -FLT_MAX;
        upperLimit = -FLT_MAX;
        state->flags |= kHasLimits;
    }
}
}   // namespace f4m_1409bced0

// @f4 0x1409bcf30
namespace f4m_1409bcf30 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d10690;
extern char DAT_142d106d0;
extern unsigned int DAT_145a5d200;
extern unsigned int DAT_145a5d204;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1409bcf30(Registrant* object)
{
    if ((DAT_145a5d204 & 1) == 0) {
        DAT_145a5d204 |= 1;
        DAT_145a5d200 = FUN_14108a550("CombatViewControllerGlance");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d200;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d10690;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d106d0;
    return object;
}
}   // namespace f4m_1409bcf30
