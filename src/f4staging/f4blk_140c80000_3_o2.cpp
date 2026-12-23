// src/f4staging/f4blk_140c80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140c83030
namespace f4m_140c83030 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c83030 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c83030 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c83030* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c83030* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c83030(void* context, Entry140c83030** item)
{
    EntryManager140c83030* manager = DAT_1458cd0a0;
    Entry140c83030* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c83030

// @f4 0x140c83080
namespace f4m_140c83080 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned int mb0; // +0xb0
    uint8_t mb4;
    uint8_t mb4_hi; // +0xb4
    uint8_t padb6[0x2];
    int mb8; // +0xb8
    unsigned char mbc; // +0xbc
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern Object3* DAT_1458d0898;
extern unsigned char DAT_142d32258[];
extern unsigned char DAT_142d32338[];
void FUN_1405d12a0(void*, Object2*);
void FUN_140c7eb90(void*);

void* FUN_140c83080(Object* apArg1)
{
    FUN_140c7eb90(apArg1);
    apArg1->m0 = DAT_142d32258;
    Object2* sub = (Object2*)&apArg1->ma8;
    sub->m0 = DAT_142d32338;
    apArg1->mb0 = 0xffffffff;
    apArg1->mb4 = 0x0; apArg1->mb4_hi = 0x0;
    apArg1->mb8 = 0;
    apArg1->mbc = 0;
    FUN_1405d12a0(&DAT_1458d0898->m18, sub);
    return apArg1;
}
}   // namespace f4m_140c83080

// @f4 0x140c830f0
namespace f4m_140c830f0 {
extern "C" void* DAT_142d32258;
extern "C" void* DAT_142d32338;
extern "C" void* DAT_142cb9d28;
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1458e2a30;
extern "C" float DAT_142c48d60;
extern "C" void FUN_1405d3ad0(void* self, void* sink);
extern "C" void FUN_140fe39f0(void* self, float a, float b);
extern "C" void FUN_140c7ebe0(void* self);

struct SlowTimeEffect_140c830f0 {
    void* vtable;
    uint8_t unk08[0xa0];
    void* vtableA8;
};

extern "C" void FUN_140c830f0(SlowTimeEffect_140c830f0* self)
{
    self->vtable = &DAT_142d32258;
    self->vtableA8 = &DAT_142d32338;
    FUN_1405d3ad0(static_cast<uint8_t*>(DAT_1458d0898) + 0x18, &self->vtableA8);
    FUN_140fe39f0(DAT_1458e2a30, 0.0f, DAT_142c48d60);
    self->vtableA8 = &DAT_142cb9d28;
    FUN_140c7ebe0(self);
}
}   // namespace f4m_140c830f0

// @f4 0x140c83170
namespace f4m_140c83170 {
// Base-class handler forwarded to when this override is inactive.
void FUN_140c4ee40(void* self);

// State used by this override: an activity byte and a cached value.
struct SlowTimeEffectData {
    unsigned char pad00[0x88];
    unsigned int value;
    unsigned char pad8C[0x30];
    unsigned char active;
};

void FUN_140c83170(SlowTimeEffectData* self) {
    if (self->active) {
        self->value = 0;
        return;
    }
    FUN_140c4ee40(self);
}
}   // namespace f4m_140c83170

// @f4 0x140c83190
namespace f4m_140c83190 {
extern float DAT_1438457d0;  // the global time multiplier the slowdown divides by

// src: RTTI (.?AVSlowTimeEffect@@, an ActiveEffect); fields from this function
struct SlowTimeEffectView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    float elapsedSeconds;     // 78
    uint32_t unk7C;
    void* unk80;
    uint32_t unk88;           // 88
    uint8_t unk8C[0xb8 - 0x8c];
    volatile long pendingState;  // B8 1 or 2, taken (and reset to 0) by the update
};

bool FUN_140c4f2c0(SlowTimeEffectView* effect);                       // whether the effect's time is not scaled
void FUN_140c4f010(SlowTimeEffectView* effect, float value, bool flag);  // ActiveEffect slot taken when the state was 2
void FUN_140c7ee60(SlowTimeEffectView* effect, float elapsed);       // the base effect's update

// src: modding community (ActiveEffect::Update, slot 5, overridden by SlowTimeEffect) and RTTI. Counts the effect's
// elapsed time in real seconds while the world is slowed, handles a pending state change, then runs the base update.
void Update(SlowTimeEffectView* effect, float elapsed)
{
    if (!FUN_140c4f2c0(effect) && DAT_1438457d0 > 0.0f) {
        effect->elapsedSeconds = effect->elapsedSeconds - elapsed + elapsed / DAT_1438457d0;
    }
    if (_InterlockedCompareExchange(&effect->pendingState, 0, 1) == 1) {
        effect->unk88 = 0;
    } else if (_InterlockedCompareExchange(&effect->pendingState, 0, 2) == 2) {
        FUN_140c4f010(effect, 0.0f, true);
    }
    FUN_140c7ee60(effect, elapsed);
}
}   // namespace f4m_140c83190

// @f4 0x140c83340
namespace f4m_140c83340 {
struct Event_140c83340
{
    void* source; // 0x00
    bool  flag;   // 0x08
};

struct Object_140c83340;
void** FUN_14204c870(Object_140c83340* object, const Event_140c83340* event);

struct Object_140c83340
{
    int FUN_140c83340(const Event_140c83340* event);

    uint8_t       unk00[0x10];
    volatile long state; // 0x10
    bool          flag;  // 0x14
};

int Object_140c83340::FUN_140c83340(const Event_140c83340* event)
{
    if (event->source == *FUN_14204c870(this, event))
    {
        bool f = event->flag;
        flag = f;
        _InterlockedExchange(&state, f ? 1 : 2);
    }
    return 0;
}
}   // namespace f4m_140c83340

// @f4 0x140c83390
namespace f4m_140c83390 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const long* source, unsigned int size, unsigned int elementCount = 1)
    {
        if (size != sizeof(*source)) {
            SaveDataEndian(source, size, sizeof(*source), elementCount);
            return;
        }
        const long value = *source;
        const uint32_t end = position + sizeof(value);
        if (end > capacity) {
            ExpandBuffer(end);
        }
        memcpy(buffer + position, &value, sizeof(value));
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize,
                        unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class ActiveEffect {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    uint8_t effectData[0x98 - sizeof(void*)];
};

class ScriptEffect : public ActiveEffect {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    uint8_t scriptData[0x10];
};

struct MenuOpenCloseEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

class SlowTimeEffect : public ScriptEffect, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    BSSoundHandle activeSound;
    long pendingMenuChange;
    bool vatsMenuOpen;
};

// src: PC_PDB_2019 0x140c83390
void SlowTimeEffect::SaveGame(BGSSaveFormBuffer* buffer) const
{
    ScriptEffect::SaveGame(buffer);
    const long change = pendingMenuChange;
    buffer->SaveData(&change, sizeof(change));
}
}   // namespace f4m_140c83390

// @f4 0x140c833f0
namespace f4m_140c833f0 {
extern "C" void FUN_140c7ef50(void* self);
extern "C" void FUN_140d06e20(void* self, void* out, uint32_t a, uint32_t b);

struct Cls_140c833f0 {
    uint8_t unk00[0xb8];
    uint32_t field0b8;
};

extern "C" void FUN_140c833f0(Cls_140c833f0* self, void* obj)
{
    FUN_140c7ef50(self);
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = reinterpret_cast<Fn>(vtbl[1])(obj);
    if (result >= 0xc) {
        uint32_t out = 0;
        FUN_140d06e20(obj, &out, 4, 4);
        self->field0b8 = out;
    }
}
}   // namespace f4m_140c833f0

// @f4 0x140c83450
namespace f4m_140c83450 {
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* DAT_14372da90;

void* FUN_140c83450()
{
    return DAT_14372da90;
}
}   // namespace f4m_140c83450

// @f4 0x140c83460
namespace f4m_140c83460 {
extern "C" float DAT_143726978;
extern "C" void* DAT_1458e2a30;
extern "C" const char DAT_142d32348[];

struct RefCountedHandle_140c83460
{
    virtual void unk00(int flags) = 0;
    long refCount;                          
};

struct EffectData_140c83460
{
    uint64_t unk00;                         
    RefCountedHandle_140c83460* handle;     
};

struct ShoutState_140c83460
{
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
    uint64_t unk40;                         
    void* source;                           
    uint64_t unk50;                         
    void* target;                           
    uint64_t unk60;                         
    uint64_t unk68;                         
    uint64_t unk70;                         
    uint64_t unk78;                         
    uint64_t unk80;                         
    uint64_t unk88;                         
    uint64_t unk90;                         
    uint64_t unk98;                         
    uint64_t unkA0;                         
    uint64_t unkA8;                         
    uint8_t effect[0x40];                   
};

void FUN_1402f7b50(EffectData_140c83460* data, void* source, int zero);
void* FUN_140c6cc60(void* target);
void FUN_140560d00(int id, void* ptr, EffectData_140c83460* data, float* scale);
float FUN_140c4eb90(ShoutState_140c83460* state);
void FUN_140fe39f0(void* global, float first, float second);
void* FUN_141ac9a70();
void FUN_141aca530(void* source, void* effect, const char* name, float value, uint32_t flags, void* unused);
void FUN_141ac8040(void* effect);
void FUN_140c7ed60(ShoutState_140c83460* state);

void FUN_140c83460(ShoutState_140c83460* state)
{
    float scale = DAT_143726978;
    EffectData_140c83460 data;

    FUN_1402f7b50(&data, state->source, 0);

    void* ptr = FUN_140c6cc60(state->target);
    FUN_140560d00(0x46, ptr, &data, &scale);

    void* global = DAT_1458e2a30;
    float adjustment = FUN_140c4eb90(state);
    FUN_140fe39f0(global, adjustment, scale);

    void* result = FUN_141ac9a70();
    FUN_141aca530(result, state->effect, DAT_142d32348, 0.0f, 0x802, 0);

    FUN_141ac8040(state->effect);
    FUN_140c7ed60(state);

    RefCountedHandle_140c83460* handle = data.handle;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->unk00(1);
}
}   // namespace f4m_140c83460

// @f4 0x140c83540
namespace f4m_140c83540 {
extern const float DAT_142c48d60;

struct BSSoundHandle
{
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
    bool FUN_141ac8110();
    bool FUN_141ac88c0(bool value);
    bool FUN_141ac8040();
};

struct BSAudioManager
{
    bool FUN_141aca530(BSSoundHandle& handle, const char* editorID, float value, uint32_t flags, void* extra);
};

BSAudioManager* FUN_141ac9a70();

struct TimeMultiplier
{
    void FUN_140fe39f0(float from, float to);
};

extern TimeMultiplier* DAT_1458e2a30;

// Slow-time magic effect.  src: RTTI
class SlowTimeEffect
{
public:
    uint8_t unk00[0xb0];
    BSSoundHandle loopSound;

    void FUN_140c7edc0();
    void FUN_140c83540();
};

void SlowTimeEffect::FUN_140c83540()
{
    loopSound.FUN_141ac8110();
    loopSound.FUN_141ac88c0(true);
    DAT_1458e2a30->FUN_140fe39f0(0.0f, DAT_142c48d60);
    BSSoundHandle sound;
    FUN_141ac9a70()->FUN_141aca530(sound, "MAGShoutSlowTimeOut", 0.0f, 0x12, 0);
    sound.FUN_141ac8040();
    FUN_140c7edc0();
}
}   // namespace f4m_140c83540

// @f4 0x140c83650
namespace f4m_140c83650 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c83650(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c83650

// @f4 0x140c836d0
namespace f4m_140c836d0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c836d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c836d0

// @f4 0x140c83760
namespace f4m_140c83760 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c83760(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c83760

// @f4 0x140c83780
namespace f4m_140c83780 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c83780(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c83780

// @f4 0x140c837d0
namespace f4m_140c837d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c837d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c837d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c837d0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c837d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c837d0(void* context, Entry140c837d0** item)
{
    EntryManager140c837d0* manager = DAT_1438ccfd0;
    Entry140c837d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c837d0

// @f4 0x140c83820
namespace f4m_140c83820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c83820(ManagedObject* const& object)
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
}   // namespace f4m_140c83820

// @f4 0x140c83890
namespace f4m_140c83890 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class SlowTimeEffect;

void FUN_140c830f0(SlowTimeEffect* object);  // SlowTimeEffect's destructor

// src: RTTI (slot 0 of SlowTimeEffect's vtable, .?AVSlowTimeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SlowTimeEffect* object, unsigned int flags)
{
    FUN_140c830f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c83890

// @f4 0x140c83920
namespace f4m_140c83920 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1459d6fd0;
unsigned __int64 FUN_140c6cc60(unsigned __int64);

unsigned char FUN_140c83920(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140c6cc60(v0);
	if (r0)
	{
	unsigned __int64 r1 = FUN_140c6cc60(apThis->u0);
	unsigned __int64 v1 = r1;
	if (v1 == DAT_1459d6fd0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c83920

// @f4 0x140c839d0
namespace f4m_140c839d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c839d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c839d0

// @f4 0x140c83a20
namespace f4m_140c83a20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c83a20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c83a20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c83a20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c83a20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c83a20(void* context, Entry140c83a20** item)
{
    EntryManager140c83a20* manager = DAT_1458cd0a0;
    Entry140c83a20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c83a20

// @f4 0x140c83a70
namespace f4m_140c83a70 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d324a8[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c4e360(void* mem, void* a, void* b, void* c);
}

struct _140c83a70_Tls {
    uint32_t prev;
    _140c83a70_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c83a70_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c83a70_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c83a70(void* a, void* b, void* c) {
    _140c83a70_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c83a70_Obj* obj = (_140c83a70_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->vtbl = DAT_142d324a8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c83a70

// @f4 0x140c83b30
namespace f4m_140c83b30 {
// src: PC_PDB_2019 0x140c83b30 (SoulTrapEffect::CheckTarget); stand-in types are private.

struct Actor_140c83b30;
extern Actor_140c83b30* DAT_1459d6fd0;        // the player

struct ActorHandle_140c83b30 {
    ActorHandle_140c83b30() : handle(0) {}
    ActorHandle_140c83b30(const ActorHandle_140c83b30& other) : handle(other.handle) {}
    uint32_t handle;
};

struct MagicTarget_140c83b30 {
    uint64_t unk00;
};

struct HandleRefObject_140c83b30 {
    struct VTable { void* unk00; void (*DeleteThis)(HandleRefObject_140c83b30* self); };
    VTable* vtable;
    long refCount;
};

struct Actor_140c83b30 {
    bool IsPlayerRef() const { return this == DAT_1459d6fd0; }
    ActorHandle_140c83b30 FUN_140d89690();   // Actor::GetActorHandle
    void** vtable;
    uint64_t unk08, unk10, unk18;
    HandleRefObject_140c83b30 handleRef;  // +0x20
    uint64_t unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128;
    uint32_t flags;                       // +0x130
};

struct CheckTargetArgs_140c83b30 {
    MagicTarget_140c83b30* target;
    Actor_140c83b30* caster;
};

struct NiPointer_140c83b30 {
    Actor_140c83b30* m_pObject;
    NiPointer_140c83b30() : m_pObject(0) {}
    operator Actor_140c83b30*() const { return m_pObject; }
};

typedef bool (*IsDead_140c83b30)(Actor_140c83b30* self, bool arg);

extern ActorHandle_140c83b30 DAT_1438cce04;   // the invalid handle
extern Actor_140c83b30* DAT_1459d6fd0;        // the player

Actor_140c83b30* FUN_140c6cc60(MagicTarget_140c83b30* target);                 // MagicTarget::GetTargetAsActor
bool FUN_140023870(const ActorHandle_140c83b30& handle, NiPointer_140c83b30& out); // GetSmartPointer
bool FUN_140d71fa0(Actor_140c83b30* actor, bool arg);                           // Actor::GetEssential
int FUN_140e15540(Actor_140c83b30* actor);                                      // Actor::GetSoulLevel

bool FUN_140c83b30(CheckTargetArgs_140c83b30* args)
{
    Actor_140c83b30* target = args->target ? FUN_140c6cc60(args->target) : 0;
    ActorHandle_140c83b30 casterHandle = args->caster ? ActorHandle_140c83b30(args->caster->FUN_140d89690()) : DAT_1438cce04;

    NiPointer_140c83b30 found;
    FUN_140023870(casterHandle, found);
    NiPointer_140c83b30 caster = found;

    bool result = target != 0
        && caster != 0
        && target != DAT_1459d6fd0
        && !((IsDead_140c83b30)target->vtable[0xc0])(target, false)
        && (target->flags & 0x1e0000) != 0x20000
        && !FUN_140d71fa0(target, !caster.m_pObject->IsPlayerRef())
        && FUN_140e15540(target) != 0;

    if (caster != 0) {
        HandleRefObject_140c83b30* ref = &caster.m_pObject->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->vtable->DeleteThis(ref);
    }

    return result;
}
}   // namespace f4m_140c83b30

// @f4 0x140c83c40
namespace f4m_140c83c40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x1c];
    void* m58;
};

struct Object2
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* FUN_140023870(void*, void*);
void* FUN_140c4ede0(void*, int);
Object2* FUN_140c6cc60(void*);

void FUN_140c83c40(Object* apArg1, float delta)
{
    void* tmp;
    int tmp2;
    Object4* value10;
    Object2* result;
    int value3;
    void* result2;
    void* value8;
    Object3* value5;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    Object5* sub;
    long result6;
    void* result7;
    Object2* value2;
    if (apArg1->m58 != 0)
    {
        result = (Object2*)FUN_140c6cc60(apArg1->m58);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    tmp2 = apArg1->m38;
    value3 = apArg1->m38;
    tmp = 0;
    result2 = FUN_140023870(&tmp2, &tmp);
    value8 = tmp;
    if (value2 != 0)
    {
        value5 = (Object3*)tmp;
        result3 = value2->vf192(0);
        if (result3 == 0 && value5 != 0)
        {
            result4 = value5->vf192(0);
            if (result4 == 0)
            {
                value10 = (Object4*)value5;
                goto L_83;
            }
        }
        value8 = value5;
    }
    result5 = FUN_140c4ede0(apArg1, 0);
    value10 = (Object4*)value8;
L_83: ;
    if (value10 != 0)
    {
        sub = (Object5*)&value10->m20;
        result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            result7 = sub->vf1();
        }
    }
}
}   // namespace f4m_140c83c40

// @f4 0x140c83d00
namespace f4m_140c83d00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38; // +0x38
    uint8_t pad3c[0x1c];
    void* m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_140023870(void*, void*);
void* FUN_140c6cc60(void*);
void* FUN_140e155a0(void*, void*);

void FUN_140c83d00(Object* apArg1)
{
    void* tmp;
    int tmp2;
    void* value2;
    if (apArg1->m58 != 0)
    {
        void* result = FUN_140c6cc60(apArg1->m58);
        value2 = result;
    }
    else
    {
        value2 = 0;
    }
    tmp2 = apArg1->m38;
    tmp = 0;
    FUN_140023870(&tmp2, &tmp);
    void* value11 = tmp;
    if (tmp != 0)
    {
        Object2* value7 = (Object2*)tmp;
        if (value2 != 0)
        {
            void* value5 = tmp;
            FUN_140e155a0(tmp, value2);
            value7 = (Object2*)value5;
        }
        Object3* sub = (Object3*)&value7->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value7;
    }
}
}   // namespace f4m_140c83d00

// @f4 0x140c83da0
namespace f4m_140c83da0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c83da0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c83da0

// @f4 0x140c83e20
namespace f4m_140c83e20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c83e20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c83e20

// @f4 0x140c83eb0
namespace f4m_140c83eb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c83eb0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c83eb0

// @f4 0x140c83f00
namespace f4m_140c83f00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c83f00(ManagedObject* const& object)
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
}   // namespace f4m_140c83f00

// @f4 0x140c83f80
namespace f4m_140c83f80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c83f80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c83f80

// @f4 0x140c83fa0
namespace f4m_140c83fa0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c83fa0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c83fa0

// @f4 0x140c83fd0
namespace f4m_140c83fd0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_140c4e360(ConstructedObject* object);

extern const char DAT_142d324a8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_140c83fd0(ConstructedObject* object)
{
    FUN_140c4e360(object);
    object->vtable = &DAT_142d324a8;
    return object;
}
}   // namespace f4m_140c83fd0
