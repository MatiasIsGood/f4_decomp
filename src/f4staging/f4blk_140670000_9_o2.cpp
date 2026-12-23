// src/f4staging/f4blk_140670000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140679010
namespace f4m_140679010 {
extern "C" bool FUN_1405c0110(void* self);
extern "C" void* FUN_1405c0230(void* self);
extern "C" uint32_t FUN_1405c02e0(void* self);
extern "C" void FUN_140679160(void* a, void* b, void* c, void* d, float e);
extern "C" void* DAT_1458d0880;

struct Cls_140679010 {
    uint8_t unk00[0x2d0];
    void** unk2d0;
    uint8_t unk2d8[0x10];
    uint8_t unk2e8;
};

extern "C" void FUN_140679010(void* a, void* b, Cls_140679010* self, void* d, float e)
{
    void** rbx = self->unk2d0;
    uint64_t rdi = self->unk2e8;
    void* rbp = d;
    void* r14 = b;
    if (FUN_1405c0110(self)) {
        rbx = static_cast<void**>(FUN_1405c0230(self));
        rdi = FUN_1405c02e0(self);
    }
    if ((uint32_t)rdi != 0) {
        do {
            void* r8 = *rbx;
            if (r8 != nullptr) {
                FUN_140679160(DAT_1458d0880, r14, r8, rbp, e);
            }
            ++rbx;
            --rdi;
        } while (rdi != 0);
    }
}
}   // namespace f4m_140679010

// @f4 0x1406790d0
namespace f4m_1406790d0 {
struct TESForm;

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESForm** begin()
    {
        TESForm** first = 0;
        if (size)
            first = static_cast<TESForm**>(data);
        return first;
    }

    TESForm** end()
    {
        TESForm** last = 0;
        if (size)
            last = static_cast<TESForm**>(data) + size;
        return last;
    }
};

struct ItemList
{
    const void* const* vtable;
    ItemArray items;
};

struct ItemManager
{
    void FUN_140679160(void* target, TESForm* item, void* context, float value);
};

extern ItemManager* DAT_1458d0880;

struct ItemVisitor
{
    void FUN_1406790d0(ItemList* list, void* target, void* unused, void* context, float value);
};

void ItemVisitor::FUN_1406790d0(ItemList* list, void* target, void* unused, void* context, float value)
{
    for (TESForm* item : list->items)
    {
        if (item)
            DAT_1458d0880->FUN_140679160(target, item, context, value);
    }
}
}   // namespace f4m_1406790d0

// @f4 0x140679160
namespace f4m_140679160 {
struct RefObject_140679160 {
    void** vtbl;             
    long refCount;           
};

static inline void AddRef_140679160(RefObject_140679160* object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}

static inline void ReleaseRef_140679160(RefObject_140679160* object)
{
    if (object) {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            ((void (*)(RefObject_140679160*))object->vtbl[1])(object);
    }
}

struct Provider_140679160 {
    void** vtbl;             
};

typedef RefObject_140679160* (*GetRefFn_140679160)(void* self);

struct RefSource_140679160 {
    void** vtbl;             
};

struct Nested_140679160 {
    uint8_t unk00[8];        
    uint64_t lock130;        
};

struct Target_140679160 {
    uint8_t unk00[0x30];           
    RefSource_140679160 refSource; 
    uint64_t lock38;               
    uint8_t unk40[0xe8];           
    Nested_140679160 nested128;    
    uint8_t unk138[0x38];          
    uint64_t unk170;               
};

struct Source_140679160 {
    void** vtbl;             
};

typedef Provider_140679160* (*GetProviderFn_140679160)(Source_140679160* self, void* arg);

struct Locals_140679160 {
    RefObject_140679160* local;  
    RefObject_140679160* ref2;   
};

int FUN_141b42170(void* state);
void FUN_1406788d0(void* controller, RefObject_140679160* ref, int mode,
                   RefObject_140679160** out, bool flag1, bool flag2, bool flag3, void* extra);
void FUN_14067ef30(RefObject_140679160* effect, void* argument, Nested_140679160* nested,
                   RefObject_140679160** ref, float value, bool flag);

void FUN_140679160(void* controller, Source_140679160* source, Target_140679160* target,
                   void* argument, float value)
{
    if (target == 0)
        return;

    if (!FUN_141b42170(&target->lock38))
        return;

    if (source == 0)
        return;

    Provider_140679160* provider = ((GetProviderFn_140679160)source->vtbl[0x2e])(source, &target->unk170);
    if (provider == 0)
        return;

    Locals_140679160 state;
    state.ref2 = ((GetRefFn_140679160)provider->vtbl[0x0a])(provider);
    AddRef_140679160(state.ref2);

    state.local = 0;
    RefObject_140679160* ref1 = ((GetRefFn_140679160)target->refSource.vtbl[0x07])(&target->refSource);
    FUN_1406788d0(controller, ref1, 0, &state.local, true, false, false, 0);

    if (state.local != 0) {
        Nested_140679160* nested = &target->nested128;
        if (nested == 0)
            goto cleanup;
        if (FUN_141b42170(&nested->lock130))
            FUN_14067ef30(state.local, argument, nested, &state.ref2, value, true);
    }

cleanup:
    ReleaseRef_140679160(state.local);
    ReleaseRef_140679160(state.ref2);
}
}   // namespace f4m_140679160

// @f4 0x1406792a0
namespace f4m_1406792a0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0xa0.  src: reasoned name
struct Part {
    char unknown000[0xa0];
    Member member;
};

// An object with an optional part at +0x34a8.  src: reasoned name
struct Owner {
    char unknown000[0x34a8];
    Part* part;

    Member* FUN_1406792a0() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_1406792a0() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_1406792a0

// @f4 0x140679b20
namespace f4m_140679b20 {
class TESFile {
public:
    bool GetMaster() const;
    unsigned char GetCompileIndex();
    char padToFilename[0x70];
    char cFilename[260];
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    char padToFormID[0x14 - sizeof(void*)];
    unsigned int formID;
    char padToKeywords[0x160 - 0x18];
};

class BGSKeyword;
class TBO_InstanceData;
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class TESNPC : public TESForm, public BGSKeywordForm {
public:
    char padToFaceNPC[0x270 - 0x168];
    TESNPC* pFaceNPC;
};

struct BGSChangeFlags { unsigned int flags; };
class BGSSaveLoadGame {
public:
    bool GetChange(TESForm*, BGSChangeFlags);
};
class BSGameDataSystemUtility {
public:
    static bool IsDLCMasterOrCCFile(const char*);
};

extern TESNPC* DAT_1459dad98;
extern TESNPC* DAT_1459dad60;
extern BGSKeyword* DAT_1459dadd0;
extern BGSSaveLoadGame* DAT_145a73360;

class BSFaceGenManager {
public:
    static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC);
};

// src: PC_PDB_2019 0x140679b20
bool BSFaceGenManager::CheckNPCUsesPreCalcFace(TESNPC* apNPC)
{
    const BGSChangeFlags appearanceChange = { 0x800 };
    while (apNPC && apNPC->pFaceNPC)
        apNPC = apNPC->pFaceNPC;

    bool usePreCalc = apNPC && apNPC->formID != 7 && apNPC != DAT_1459dad98 &&
        apNPC != DAT_1459dad60 && !apNPC->HasKeyword(DAT_1459dadd0, 0) &&
        !DAT_145a73360->GetChange(apNPC, appearanceChange);

    TESFile* file = apNPC ? apNPC->GetFile(-1) : 0;
    if (usePreCalc && file)
        usePreCalc = file->GetMaster() && (!file->GetCompileIndex() ||
            BSGameDataSystemUtility::IsDLCMasterOrCCFile(file->cFilename));
    return usePreCalc;
}
}   // namespace f4m_140679b20

// @f4 0x140679c10
namespace f4m_140679c10 {
// FUN_140679c10: per-frame update of a queued actor appearance request. Under the manager's lock and a global
// spin lock it steps a small state machine: starts the next request (copies the actor's tints and hands them to
// the builder), waits for the build, finishes it, or works through an indexed list of actors.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern long DAT_145a00e54;

struct TintEntry {
    virtual ~TintEntry();
};

struct TintArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void FUN_141b10fd0(BSTArrayHeapAllocator* p);
void FUN_141b10d00(BSTArrayBase* p);
void FUN_141b10fc0(BSTArrayBase* p);
void FUN_141b11250(BSTArrayHeapAllocator* p);

struct Actor {
    uint8_t unk000[0x300];
    TintArray* tints;                // +0x300
};

struct PlayerData {
    uint8_t unk000[0xd00];
    TintArray* tints;                // +0xd00
};
extern PlayerData* DAT_145aa4388;
Actor* FUN_140da4320(PlayerData* p);
void FUN_1402a4740(TintArray* dst, TintArray* src);
void* FUN_1405bde40(Actor* actor);
void FUN_1402a48e0(TintArray* dst, void* src);

struct RequestOwner {
    uint8_t unk00[0x83];
    bool active;                     // +0x83
};

struct Request {
    Actor* actor;                    // +0x00
    void* unk08;                     // +0x08
    RequestOwner* owner;             // +0x10
    void (*callback)(void* arg);     // +0x18
    void* callbackArg;               // +0x20
    uint16_t unk28;                  // +0x28
    bool merged;                     // +0x2a
    void* builder;                   // +0x30
    Request() : actor(0), unk08(0), owner(0), callback(0), callbackArg(0), unk28(0), merged(false), builder(0) {}
};
void FUN_14067a470(Request* dst, Request* src);
void FUN_14067a3d0(Request* p);

bool FUN_14068aa60(void* builder);
void FUN_14068aae0(void* builder, void* target);
void FUN_1406899a0(Actor* actor, TintArray* tints, void* a, void* b);
bool FUN_140689bb0(Actor* actor, TintArray* tints, void* builder, void* target, uint32_t flags, bool queued);
void FUN_1400244d0(BSSpinLock* lock, uint32_t unk);
void FUN_140687a00(void* p);

struct AppearanceManager;
struct ManagerRef {
    AppearanceManager* manager;
};
bool FUN_14067b830(ManagerRef* ref, Request* request);

struct AppearanceManager {
    uint8_t unk0000[0x80];
    uint8_t unk0080[0x3130];         // +0x80
    uint32_t extraCount;             // +0x31b0
    uint32_t unk31b4;
    Request current;                 // +0x31b8
    Request next;                    // +0x31f0
    BSSpinLock lock;                 // +0x3228
    void* target;                    // +0x3230
    uint8_t unk3238[0x240];          // +0x3238
    void* listBuilder;               // +0x3478
    Actor** actors;                  // +0x3480
    uint8_t unk3488[0x10];
    int32_t index;                   // +0x3498
    uint32_t unk349c;
    uint32_t state;                  // +0x34a0
    uint8_t unk34a4[0x55];
    bool isPlayer;                   // +0x34f9

    void FUN_140679c10();
};
bool FUN_14067a7e0(AppearanceManager* p);
void FUN_14067aaf0(AppearanceManager* p, Request* request);
int32_t FUN_14067aba0(AppearanceManager* p, int32_t index);
uint32_t FUN_14067e340(void* p);

struct ContextSave {
    explicit ContextSave(uint32_t value) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct TintIterator {
    TintEntry** p;
    TintIterator(TintEntry** at) : p(at) {}
    bool operator!=(const TintIterator& other) const { return p != other.p; }
    void operator++() { ++p; }
    TintEntry* operator*() const { return *p; }
};

static inline void ClearTints(TintArray* a)
{
    if (a->data) {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void InitTints(TintArray* a)
{
    FUN_141b10fd0(a);
    FUN_141b10d00(a);
    a->size = 0;
}

static inline void GatherTints(TintArray* tints, Actor* actor)
{
    TintArray* src = actor == FUN_140da4320(DAT_145aa4388) ? DAT_145aa4388->tints : actor->tints;
    if (src)
        FUN_1402a4740(tints, src);
    FUN_1402a48e0(tints, FUN_1405bde40(actor));
}

static inline void CancelRequest(Request* r)
{
    if (r->owner)
        r->owner->active = false;
    if (r->callback)
        r->callback(r->callbackArg);
}

void AppearanceManager::FUN_140679c10()
{
    ContextSave context(0x4e);

    BSSpinLock* held = &lock;
    FUN_1400244d0(held, 0);
    uint32_t spins = 0;
    if (_InterlockedCompareExchange(&DAT_145a00e54, 1, 0) != 0) {
        do {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&DAT_145a00e54, 1, 0) != 0);
    }
    _mm_mfence();
    switch (state) {
    case 0: {
        ManagerRef ref = { this };
        if (next.actor && next.unk08) {
            FUN_14067a470(&current, &next);
            Request empty;
            FUN_14067a470(&next, &empty);
            FUN_14067a3d0(&empty);
        } else if (!FUN_14067b830(&ref, &current)) {
            goto list;
        }
        if (current.actor && current.unk08) {
            if (current.merged) {
                uint32_t extra = extraCount;
                for (uint32_t n = FUN_14067e340(unk0080) + extra; n; --n) {
                    if (!FUN_14067b830(&ref, &next))
                        break;
                    if (next.actor != current.actor)
                        break;
                    FUN_14067a470(&current, &next);
                    Request empty;
                    FUN_14067a470(&next, &empty);
                    FUN_14067a3d0(&empty);
                    current.merged = true;
                }
            }
            TintArray tints;
            InitTints(&tints);
            Actor* actor = current.actor;
            GatherTints(&tints, actor);
            if (current.merged) {
                FUN_1406899a0(current.actor, &tints, 0, 0);
                FUN_14067aaf0(this, &current);
                Request empty;
                FUN_14067a470(&current, &empty);
                FUN_14067a3d0(&empty);
            } else if (FUN_140689bb0(current.actor, &tints, current.builder, target, 0, false)) {
                state = 1;
                isPlayer = current.actor == FUN_140da4320(DAT_145aa4388);
            } else {
                CancelRequest(&current);
                Request empty;
                FUN_14067a470(&current, &empty);
                FUN_14067a3d0(&empty);
            }
            {
                TintIterator it(tints.size == 0 ? 0 : (TintEntry**)tints.data);
                TintIterator end(tints.size == 0 ? 0 : (TintEntry**)tints.data + tints.size);
                auto destroy = [&]() {
                    if (*it)
                        delete *it;
                };
                for (; it != end; ++it)
                    destroy();
                ClearTints(&tints);
                ClearTints(&tints);
                FUN_141b10fc0(&tints);
                FUN_141b11250(&tints);
            }
            break;
        }
    list:
        if (index != -1) {
            index = FUN_14067aba0(this, index);
            if (index != -1) {
                Actor* actor = actors[(uint32_t)index];
                TintArray tints;
                InitTints(&tints);
                GatherTints(&tints, actor);
                FUN_140689bb0(actor, &tints, listBuilder, target, 0, true);
                state = 3;
                {
                TintIterator it(tints.size == 0 ? 0 : (TintEntry**)tints.data);
                TintIterator end(tints.size == 0 ? 0 : (TintEntry**)tints.data + tints.size);
                auto destroy = [&]() {
                    if (*it)
                        delete *it;
                };
                for (; it != end; ++it)
                    destroy();
                ClearTints(&tints);
                ClearTints(&tints);
                FUN_141b10fc0(&tints);
                FUN_141b11250(&tints);
            }
            }
        } else {
            FUN_140687a00(unk3238);
        }
        break;
    }
    case 1:
        if (!current.builder) {
            state = 0;
        } else if (FUN_14068aa60(current.builder)) {
            FUN_14068aae0(current.builder, target);
            state = 2;
        }
        break;
    case 2: {
        if (!FUN_14067a7e0(this)) {
            FUN_14067aaf0(this, &current);
            FUN_140687a00(unk3238);
        } else {
            CancelRequest(&current);
        }
        Request empty;
        FUN_14067a470(&current, &empty);
        FUN_14067a3d0(&empty);
        state = 0;
        isPlayer = false;
        break;
    }
    case 3:
        if (!listBuilder || FUN_14068aa60(listBuilder))
            state = 0;
        break;
    }
    held->Unlock();
    _mm_mfence();
    _InterlockedExchange(&DAT_145a00e54, 0);
    context.Restore();
}
}   // namespace f4m_140679c10
