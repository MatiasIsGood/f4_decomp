// src/f4staging/f4blk_140070000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140078040
namespace f4m_140078040 {
struct Part_140078040 { char pad0[0x73]; uint8_t flags; char pad1[0x6c]; void* extra; };
struct Entry_140078040 { char pad[0x10]; Part_140078040* part; };
float FUN_14006d3b0(const void* entry, void* context);   // GetAdjustedNonnegativeAmount

class Owner_140078040 {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual int Mode();
    char pad[0x98 - 8];
    Entry_140078040** entries;
    char pad2[0x8];
    uint32_t count;
    char pad3[0xb8 - 0xac];
    Part_140078040* cached;          // 0xb8
    Part_140078040* FUN_140078040();
};

// Returns the cached part, first picking the entry with the largest adjusted amount (skipping flagged parts and,
// in mode 2, parts without extra data).
Part_140078040* Owner_140078040::FUN_140078040()
{
    if (!cached)
    {
        Entry_140078040* best = 0;
        int bestAmount = 0x80000000;
        bool mode2 = Mode() == 2;
        for (uint32_t i = 0; i < count; ++i)
        {
            int amount = (int)FUN_14006d3b0(entries[i], 0);
            Part_140078040* p = entries[i]->part;
            if (!(p->flags & 1) && amount > bestAmount && (!mode2 || p->extra != 0))
            {
                best = entries[i];
                bestAmount = amount;
            }
        }
        cached = best ? best->part : 0;
    }
    return cached;
}
}   // namespace f4m_140078040

// @f4 0x140078140
namespace f4m_140078140 {
extern const unsigned char DAT_142c4ff20[];
extern const unsigned char DAT_142c4ff38[];
extern const unsigned char DAT_142c4ff50[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned DAT_1467347b4;
extern "C" __declspec(thread) int DAT_146a8c9c0;

// Saves the thread-local allocation tag for the duration of the preload.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
};

extern "C" {
// MagicItem::GetAVEffect  // src: PC_PDB_2019 0x140078040
void* FUN_140078040(void* aItem);
// MagicItem::ForAllPreloadables  // src: PC_PDB_2019 0x1400783c0
void FUN_1400783c0(void* aItem, void* aVisitor);
// `anonymous namespace'::QueuedMagicItem::QueuedMagicItem  // src: PC_PDB_2019 0x14007a000
void* FUN_14007a000(void* aMemory, void* aItem, void* aEffect);
// MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
void FUN_141b0f450(void* aBuffer, void* aFence);
// QueuedFile::QueueMe  // src: PC_PDB_2019 0x141ca7d50
void FUN_141ca7d50(void* aFile);
}

struct QueuedFile {
    virtual void Release(int) = 0;   // vtable slot 0
    unsigned char pad08[7];
    unsigned char priority;          // 0x0f
    unsigned char pad10[0x20];
    volatile long iRefCount;         // 0x30
};

struct PreloadCountVisitor {
    const unsigned char* vftable;    // 0x00
    unsigned int uiCount;            // 0x08
};

struct PreloadModelsVisitor {
    const unsigned char* vftable;    // 0x00
    void* pQueued;                   // 0x08
};

struct QueuedResourceCollection {
    const unsigned char* vftable;    // 0x00
    QueuedFile* pCollection;         // 0x08
    void* pParent;                   // 0x10
    int ePriority;                   // 0x18
};

struct MagicItem {
    unsigned char pad[0xc0];
    volatile long uiPreloadCount;    // 0xc0
    unsigned char pad2[4];           // 0xc4
    QueuedFile* pPreloadedItem;      // 0xc8

    void Preload();  // src: PC_PDB_2019 0x140078140
};


void MagicItem::Preload()
{
    PreloadCountVisitor counter;
    PreloadModelsVisitor visitor;
    QueuedResourceCollection queued;

    counter.vftable = DAT_142c4ff20;
    counter.uiCount = 0;
    FUN_1400783c0(this, &counter);

    if (counter.uiCount != 0)
    {
        _InterlockedIncrement(&this->uiPreloadCount);
        if (this->pPreloadedItem == nullptr)
        {
            AllocationTagScope scope(0x57);

            void* aveEffect = FUN_140078040(this);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            void* memory = FUN_141b0efd0(DAT_1438cc980, 0xf0, 0, false);
            QueuedFile* queuedFile;
            if (memory != nullptr)
                queuedFile = (QueuedFile*)FUN_14007a000(memory, this, aveEffect);
            else
                queuedFile = nullptr;

            queued.pCollection = queuedFile;
            queued.vftable = DAT_142c4ff50;
            if (queuedFile != nullptr)
                _InterlockedIncrement(&queuedFile->iRefCount);

            QueuedFile* previous = this->pPreloadedItem;
            queued.pParent = nullptr;
            queued.ePriority = queuedFile->priority;
            if (queuedFile != previous)
            {
                _InterlockedIncrement(&queuedFile->iRefCount);
                this->pPreloadedItem = queuedFile;
                if (previous != nullptr)
                {
                    long remaining = _InterlockedDecrement(&previous->iRefCount);
                    if (remaining == 0)
                        previous->Release(1);
                }
            }

            visitor.vftable = DAT_142c4ff38;
            visitor.pQueued = &queued;
            FUN_1400783c0(this, &visitor);

            queued.vftable = DAT_142c4ff50;
            if (queued.pCollection != nullptr)
            {
                FUN_141ca7d50(queued.pCollection);
                QueuedFile* released = queued.pCollection;
                if (released != nullptr)
                {
                    long remaining = _InterlockedDecrement(&released->iRefCount);
                    if (remaining == 0)
                        released->Release(1);
                }
            }

            DAT_146a8c9c0 = scope.saved;
        }
    }
}
}   // namespace f4m_140078140

// @f4 0x140078300
namespace f4m_140078300 {
uint8_t FUN_140078300(void* self) {
    void* p = *(void**)((char*)self + 0xc8);
    if (p) return *(int*)((char*)p + 0x34) == 5;
    return 0;
}
}   // namespace f4m_140078300

// @f4 0x140078320
namespace f4m_140078320 {
bool FUN_140078320(void* self) {
    void* p = *(void**)((char*)self + 0xc8);
    return p == nullptr ? false : *(int*)((char*)p + 0x34) != 5;
}
}   // namespace f4m_140078320

// @f4 0x140078340
namespace f4m_140078340 {
struct InterlockedWord4Atc0 {
    uint8_t precedingFields[192];
    volatile long value;
};
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface140078340_65 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_141ca3420(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145fff088;

struct ObservedLayout1 {
    uint8_t unknown0[192];
    uint32_t fieldc0;
    uint8_t unknownc4[4];
    uint64_t fieldc8;
};

void FUN_140078340(ObservedLayout1* typed1)
{
    const uint32_t value61 = typed1->fieldc0;
    if (!(value61 <= 0)) {
        const uint32_t atomicValue181 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4Atc0*>(reinterpret_cast<uintptr_t>(typed1))->value));
        if (!(atomicValue181 != 0)) {
            const uint64_t value321 = typed1->fieldc8;
            if (!(value321 == 0)) {
                const uint64_t value441 = DAT_145fff088;
                if (!(value441 == 0)) {
                    FUN_141ca3420(value441, value321, 0);
                }
                const uint64_t value641 = typed1->fieldc8;
                if (!(value641 == 0)) {
                    typed1->fieldc8 = 0;
                    const uint32_t atomicValue871 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value641)->value));
                    if (!(atomicValue871 != 0)) {
                        const uint64_t value931 = *reinterpret_cast<const uint64_t*>(value641);
                        reinterpret_cast<DispatchInterface140078340_65*>(value641)->Invoke(1);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140078340

// @f4 0x1400783c0
namespace f4m_1400783c0 {
struct ModelName {
  const char *text;
};
struct TESModel {
  void *methods;
  ModelName path;
};
struct ArtBase {
  char formAndKeywords[0x88];
};
struct BGSArtObject : ArtBase, TESModel {};
struct BoundBase {
  char boundAndName[0x78];
};
struct BoundModel : BoundBase, TESModel {};
struct AssociatedForm {
  char header[0x1a];
  unsigned char type;
  char boundState[0x65];
  ModelName path;
};
struct ReferenceEffect {
  char form[0x20];
  BGSArtObject *art;
};
struct DualCastData {
  char form[0x68];
  BoundModel *projectile;
  BoundModel *explosion;
  void *effectShader;
  BGSArtObject *hitArt;
};
struct EffectSetting {
  char formAndComponents[0x70];
  unsigned flags;
  float baseCost;
  AssociatedForm *associatedForm;
  char effectParameters[0x50];
  int archetype;
  void *primaryAV;
  BoundModel *projectile;
  BoundModel *explosion;
  int casting, delivery;
  void *secondaryAV;
  BGSArtObject *castingArt;
  BGSArtObject *hitArt;
  void *impact;
  float skillMultiplier;
  DualCastData *dualCast;
  float dualScale;
  BGSArtObject *enchantArt;
  ReferenceEffect *hitVisuals;
  bool usesAssociatedModel() const { return ((flags >> 18) & 1) != 0; }
  BGSArtObject *visual() const { return hitVisuals ? hitVisuals->art : hitArt; }
};
struct EffectItem {
  float magnitude;
  int area, duration;
  EffectSetting *setting;
};
struct MagicItem;
struct MagicMethods {
  void (*formMethods[0x67])();
  unsigned (*getSpellType)(MagicItem *);
  void (*castingMethods[3])();
  unsigned (*getDelivery)(MagicItem *);
};
struct MagicItem {
  MagicMethods *methods;
  char formData[0x90];
  EffectItem **effects;
  size_t capacity;
  unsigned count;
};
struct ModelVisitor {
  virtual void visit(TESModel *) = 0;
  virtual void visitForm(AssociatedForm *) = 0;
};
extern EffectSetting *FUN_140078040(MagicItem *);
extern bool FUN_140078b20(MagicItem *);
extern unsigned FUN_141b42170(const ModelName *);
extern int FUN_14006c410(int);
void FUN_1400783c0(MagicItem *magic, ModelVisitor *visitor) {
  EffectSetting *main = FUN_140078040(magic);
  unsigned type = magic->methods->getSpellType(magic);
  bool restricted = type == 1 || type == 4 || type == 10;
  bool explosion = FUN_140078b20(magic);
  bool aimed = magic->methods->getDelivery(magic) == 2;
  if (main) {
    if (main->visual() && FUN_141b42170(&main->visual()->path))
      visitor->visit(main->visual());
    if (!restricted) {
      if (main->castingArt && FUN_141b42170(&main->castingArt->path))
        visitor->visit(main->castingArt);
      if (aimed && main->projectile)
        visitor->visit(main->projectile);
      if (explosion && main->explosion)
        visitor->visit(main->explosion);
      if (main->dualCast) {
        if (aimed && main->dualCast->projectile)
          visitor->visit(main->dualCast->projectile);
        if (explosion && main->dualCast->explosion)
          visitor->visit(main->dualCast->explosion);
        if (main->dualCast->hitArt &&
            FUN_141b42170(&main->dualCast->hitArt->path))
          visitor->visit(main->dualCast->hitArt);
      }
    }
  }
  if (!restricted)
    for (unsigned i = 0; i < magic->count; ++i) {
      EffectSetting *e = magic->effects[i]->setting;
      if (FUN_14006c410(e->archetype)) {
        AssociatedForm *form = e->associatedForm;
        if (form && e->usesAssociatedModel() && form->type == 0x2b &&
            FUN_141b42170(&form->path))
          visitor->visitForm(form);
      }
    }
}
}   // namespace f4m_1400783c0

// @f4 0x140078670
namespace f4m_140078670 {
// Always false (a trivial override).
bool FUN_140078670()
{
    return false;
}
}   // namespace f4m_140078670

// @f4 0x140078680
namespace f4m_140078680 {
class BSTArrayHeapAllocator {  // src: RTTI
public:
    void** data;
    uint32_t capacity;
};

struct BSTArrayBase {  // src: RTTI
    struct IAllocatorFunctor {  // src: RTTI
        virtual bool Allocate(uint32_t count, uint32_t elemSize) = 0;
    };

    uint32_t size;
};

template <typename Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor {  // src: RTTI
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* alloc) : allocator(alloc) {}

    virtual bool Allocate(uint32_t, uint32_t) {
        return false;
    }
};

uint32_t FUN_141b10d80(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t elemSize);
bool FUN_14006d310(void* item);
void* FUN_140079000(void* owner);
bool FUN_14006d2f0(void* item);

struct ItemArray {  // src: reasoned
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct Block64 {  // src: reasoned
    uint64_t u0, u1, u2, u3, u4, u5, u6, u7;
};

struct OwnerObj {  // src: reasoned
    Block64 blk00;
    Block64 blk40;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    ItemArray items;
    uint32_t unkB0;
    uint32_t unkB4;
    uint64_t unkB8;

    void FUN_140078680(void* item);  // src: reasoned
};

void OwnerObj::FUN_140078680(void* item) {
    if (!item) {
        return;
    }
    if (FUN_14006d310(item) && FUN_140079000(this) != nullptr) {
        return;
    }
    if (items.base.size >= 0xff) {
        return;
    }
    ItemArray* arr = &items;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arr->alloc);
    uint32_t idx = FUN_141b10d80(&arr->base, &functor, arr->alloc.capacity, sizeof(void*));
    if (idx != static_cast<uint32_t>(-1)) {
        void** slot = &arr->alloc.data[idx];
        if (slot) {
            *slot = item;
        }
    }
    if (FUN_14006d2f0(item)) {
        ++unkB0;
    }
    unkB8 = 0;
}
}   // namespace f4m_140078680

// @f4 0x140078870
namespace f4m_140078870 {
bool FUN_140078870(void* self) {
    uint32_t n = *(uint32_t*)((char*)self + 0xa8);
    for (uint32_t i = 0; i < n; i++) {
        void* e = (*(void***)((char*)self + 0x98))[i];
        if (e) {
            void* obj = *(void**)((char*)e + 0x10);
            if (*(uint8_t*)((char*)obj + 0x73) & 1) return true;
        }
    }
    return false;
}
}   // namespace f4m_140078870

// @f4 0x1400788b0
namespace f4m_1400788b0 {
// src: RTTI
class EffectSetting;

// One effect of a magic item: magnitude, area, duration and the base effect.  src: RTTI (class name)
struct EffectItem
{
    float magnitude;               // 00
    uint32_t area;                 // 04
    uint32_t duration;             // 08
    EffectSetting* effectSetting;  // 10
};

// Return value of the traversal functors: stop or go on with the next effect.
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: RTTI (vtable)
class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : result() {}

    // Slot 0 is the scalar deleting destructor. It is modelled as a plain virtual: a virtual destructor would give the
    // stack functor below an unwind frame that the game's code does not have.
    virtual MagicItemTraversalFunctor* DeleteThis(uint32_t flags);
    virtual ForEachResult operator()(EffectItem* effect) throw() = 0;

    struct Result
    {
        int32_t index;  // 00
        uint32_t unk04; // 04
    };
    Result result;  // 08
};

// Visits effects until IsMatch says yes and remembers the index of that effect.  src: RTTI (vtable)
class MagicItemFindFunctor : public MagicItemTraversalFunctor
{
public:
    MagicItemFindFunctor() : currentIndex(0) { result.index = -1; }
    virtual ForEachResult operator()(EffectItem* effect) throw();
    virtual bool IsMatch(EffectItem* effect) = 0;

    bool Found() const { return (uint32_t)result.index < 0xFFFFFFFF; }

    uint32_t currentIndex;  // 10
};

// Finds one given effect item.  src: RTTI (vtable)
class FindEqualsFunctor : public MagicItemFindFunctor
{
public:
    FindEqualsFunctor(EffectItem* effect) : effect(effect) {}
    virtual bool IsMatch(EffectItem* item);

    EffectItem* effect;  // 18
};

// Base effect (src: RTTI). The flag tested here is bit 24 of the flags word at +0x70 (byte +0x73, bit 0).
class EffectSetting
{
public:
    bool IsFlagSet() const { return (*((const uint8_t*)this + 0x73) & 1) != 0; }
};

// src: RTTI
class MagicItem
{
public:
    bool HasEffectItem(EffectItem* effect);
};

// src: reasoned name. Returns whether the effect item is in this item's effect list (BSTArray<EffectItem*> at +0x98) searched with FindEqualsFunctor
bool MagicItem::HasEffectItem(EffectItem* effect)
{
    if (effect->effectSetting->IsFlagSet())
        return false;

    FindEqualsFunctor finder(effect);
    MagicItemTraversalFunctor& visitor = finder;
    BSTArrayHeapAllocator& effects = *(BSTArrayHeapAllocator*)((char*)this + 0x98);
    BSTArrayBase& effectCount = *(BSTArrayBase*)((char*)this + 0xA8);

    EffectItem** it = !effectCount.size ? 0 : (EffectItem**)effects.data;
    EffectItem** end = !effectCount.size ? 0 : (EffectItem**)effects.data + effectCount.size;
    for (; it != end; ++it) {
        if (visitor(*it) != kContinue)
            break;
    }
    return finder.Found();
}
}   // namespace f4m_1400788b0

// @f4 0x140078970
namespace f4m_140078970 {
struct Obj {
    char unk00[0x73];
    uint8_t flags;
};

struct Entry {
    char unk00[0x10];
    Obj* obj;
};

class Owner {
public:
    char unk00[0x98];
    Entry** entries;
    char unkA0[8];
    uint32_t count;

    // src: named from layout; searches the array for the given object
    bool FUN_140078970(Obj* a2);
};

bool Owner::FUN_140078970(Obj* a2) {
    bool found = false;
    uint32_t n = count;
    for (uint32_t i = 0; i < n && !found; ++i) {
        Entry* e = entries[i];
        if (e) {
            Obj* o = e->obj;
            if (o == a2 && !(o->flags & 1))
                found = true;
        }
    }
    return found;
}
}   // namespace f4m_140078970

// @f4 0x1400789e0
namespace f4m_1400789e0 {
bool FUN_1400789e0(void* self, uint32_t mask) {
    uint32_t n = *(uint32_t*)((char*)self + 0xa8);
    for (uint32_t i = 0; i < n; i++) {
        void* e = (*(void***)((char*)self + 0x98))[i];
        if (e) {
            void* obj = *(void**)((char*)e + 0x10);
            uint32_t flags = *(uint32_t*)((char*)obj + 0x70);
            uint8_t hi = (uint8_t)(flags >> 24);
            if ((flags & mask) != 0 && !(hi & 1)) return true;
        }
    }
    return false;
}
}   // namespace f4m_1400789e0

// @f4 0x140078a30
namespace f4m_140078a30 {
bool FUN_140078a30(void* self, int id) {
    uint32_t n = *(uint32_t*)((char*)self + 0xa8);
    for (uint32_t i = 0; i < n; i++) {
        void* e = (*(void***)((char*)self + 0x98))[i];
        if (e) {
            void* obj = *(void**)((char*)e + 0x10);
            if (*(int*)((char*)obj + 0xd0) == id) return true;
        }
    }
    return false;
}
}   // namespace f4m_140078a30

// @f4 0x140078a80
namespace f4m_140078a80 {
// src: PC_PDB_2019 0x140078a80 (declaration types; members are read and written at byte offsets)

class Script;

class EffectSetting140078a80 {
public:
    uint8_t unk00[0x70];
    uint32_t flags;  // 70

    bool GetFlag24() const { return (flags & 0x1000000) != 0; }
};

class EffectItem {
public:
    uint8_t unk00[0x10];
    EffectSetting140078a80* effectSetting;  // 10

    Script* GetScript();
};

// BSTArray<EffectItem*>
struct EffectArray140078a80 : BSTArrayHeapAllocator, BSTArrayBase
{
    EffectItem** GetItems() { return static_cast<EffectItem**>(data); }
    EffectItem*& operator[](uint32_t index) { return GetItems()[index]; }
};

class MagicItem {
public:
    bool HasScript(Script* script);

    uint8_t unk00[0x98];
    EffectArray140078a80 listOfEffects;  // 98
};

bool MagicItem::HasScript(Script* script)
{
    for (uint32_t i = 0; i < listOfEffects.size; ++i) {
        if (listOfEffects[i] && listOfEffects[i]->GetScript() == script && !listOfEffects[i]->effectSetting->GetFlag24()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140078a80

// @f4 0x140078b20
namespace f4m_140078b20 {
// src: PC_PDB_2019 0x140078b20 (declaration types; members are read and written at byte offsets)

class EffectSetting140078b20 {
public:
    uint8_t unk00[0x70];
    uint32_t flags;  // 70

    bool GetFlag24() const { return (flags & 0x1000000) != 0; }
};

class EffectItem {
public:
    uint8_t unk00[0x10];
    EffectSetting140078b20* effectSetting;  // 10

    int32_t GetArea() const;
};

// BSTArray<EffectItem*>
struct EffectArray140078b20 : BSTArrayHeapAllocator, BSTArrayBase
{
    EffectItem** GetItems() { return static_cast<EffectItem**>(data); }
    EffectItem*& operator[](uint32_t index) { return GetItems()[index]; }
};

class MagicItem {
public:
    bool HasAreaEffect();

    uint8_t unk00[0x98];
    EffectArray140078b20 listOfEffects;  // 98
};

bool MagicItem::HasAreaEffect()
{
    for (uint32_t i = 0; i < listOfEffects.size; ++i) {
        if (listOfEffects[i] && listOfEffects[i]->GetArea() > 0 && !listOfEffects[i]->effectSetting->GetFlag24()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140078b20

// @f4 0x140078bb0
namespace f4m_140078bb0 {
extern "C" bool FUN_14006c3c0(uint32_t a, int b);

struct Cls_140078bb0 {
    uint8_t unk00[0x98];
    void** unk98;
    uint8_t unk_a0[8];
    uint32_t unk_a8;
};

struct Sub_140078bb0 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Inner_140078bb0 {
    uint8_t unk00[0x73];
    uint8_t unk73;
    uint8_t unk74[0x64];
    void* unk_d8;
    uint8_t unk_e0[0x18];
    void* unk_f8;
};

extern "C" bool FUN_140078bb0(Cls_140078bb0* self, void* target)
{
    uint32_t i = 0;
    if (self->unk_a8 > 0) {
        do {
            void** arr = self->unk98;
            Sub_140078bb0* sub = static_cast<Sub_140078bb0*>(arr[i]);
            if (sub != nullptr) {
                Inner_140078bb0* inner = reinterpret_cast<Inner_140078bb0*>(sub->unk10);
                if (FUN_14006c3c0(*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(inner) + 0xd0), 2)) {
                    void** arr2 = self->unk98;
                    Sub_140078bb0* sub2 = static_cast<Sub_140078bb0*>(arr2[i]);
                    Inner_140078bb0* inner2 = reinterpret_cast<Inner_140078bb0*>(sub2->unk10);
                    if ((inner2->unk73 & 1) == 0) {
                        if (target == inner2->unk_d8 || target == inner2->unk_f8) {
                            return true;
                        }
                    }
                }
            }
            ++i;
        } while (i < self->unk_a8);
    }
    return false;
}
}   // namespace f4m_140078bb0

// @f4 0x140078c70
namespace f4m_140078c70 {
extern "C" uint32_t FUN_14006c410(uint32_t value);

// src: reasoned name from the classification of each non-null entry's associated object.
bool HasEntryOfType2D(const void* owner)
{
    const uint8_t* bytes = static_cast<const uint8_t*>(owner);
    const BSTArrayHeapAllocator* allocator =
        reinterpret_cast<const BSTArrayHeapAllocator*>(bytes + 0x98);
    const BSTArrayBase* array =
        reinterpret_cast<const BSTArrayBase*>(bytes + 0xA8);

    for (uint32_t index = 0; index < array->size; ++index) {
        const uint8_t* entry = static_cast<const uint8_t* const*>(allocator->data)[index];
        if (entry) {
            const uint8_t* object = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            if (object && FUN_14006c410(*reinterpret_cast<const uint32_t*>(object + 0xD0)) == 0x2D)
                return true;
        }
    }

    return false;
}
}   // namespace f4m_140078c70

// @f4 0x140078cf0
namespace f4m_140078cf0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

struct EffectItem;

extern void FUN_14006cda0(EffectItem* effect);
extern void FUN_141b0f450(char* buffer, uint32_t* initFence);
extern void FUN_141b0f2e0(char* buffer, void* memory, bool aligned);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }

    void Clear()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct TESBoundObject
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

struct TESFullName
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BGSKeywordForm
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm
{
public:
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;

    void RemoveAllEffects();
};

// src: PC_PDB_2019 0x140078cf0
void MagicItem::RemoveAllEffects()
{
    for (uint32_t i = 0; i < listOfEffects.size; ++i)
    {
        EffectItem* effect = listOfEffects[i];
        if (effect)
        {
            FUN_14006cda0(effect);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, effect, false);
        }
    }
    listOfEffects.Clear();
}
}   // namespace f4m_140078cf0

// @f4 0x140078da0
namespace f4m_140078da0 {
// src: PC_PDB_2019 0x140078da0

class Actor;
class TESForm;

// The per-effect mist flags that live in the setting's flag dword.
struct EffectSettingFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int noDuration : 1;
    unsigned int noMagnitude : 1;
    unsigned int noArea : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int noCost : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

class EffectSetting
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    EffectSettingFlags flags;  // 0x70
};

struct EffectItemData
{
    float fMagnitude;
    int iArea;
    int iDuration;
};

class EffectItem
{
public:
    EffectItemData data;
    uint32_t unk0C;
    EffectSetting* pEffectSetting;  // 0x10
};

// What MagicItem::GetData exposes.
class MagicItemData
{
public:
    int iCost;
    unsigned int uiFlags;
};

class TESForm
{
public:
    virtual void Unk00() {}

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t aiIndex) const { return Data()[aiIndex]; }
    T* Data() const { return static_cast<T*>(Allocator::data); }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;  // 0x08
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);

    TESForm* pForm;                   // 0x00
    TBO_InstanceData* spInstance;     // 0x08
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kEntryPoint_Cost = 0x26
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

float GetAdjustedNonnegativeAmount(const void* apEffect, void* apActor);

class MagicItem : public TESForm
{
public:
    typedef int (__fastcall* GetTypeFn)(const MagicItem*);
    typedef MagicItemData* (__fastcall* GetDataFn)(const MagicItem*);
    typedef void (__fastcall* AdjustCostFn)(const MagicItem*, float*, Actor*);

    float GetCost(Actor* apActor) const;

    int GetType() const
    {
        return (*reinterpret_cast<GetTypeFn const* const*>(this))[0x338 / 8](this);
    }

    MagicItemData* GetData() const
    {
        return (*reinterpret_cast<GetDataFn const* const*>(this))[0x400 / 8](this);
    }

    void AdjustCost(float* apResult, Actor* apActor) const
    {
        (*reinterpret_cast<AdjustCostFn const* const*>(this))[0x3B8 / 8](this, apResult, apActor);
    }

    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;  // 0x98
};

float MagicItem::GetCost(Actor* apActor) const
{
    float resultcost = 0.0f;

    Actor* instance = apActor;
    int32_t type = GetType();
    if (type == 2 || type == 3)
        instance = 0;

    if (GetData()->uiFlags & 1)
    {
        resultcost = (float)GetData()->iCost;
        AdjustCost(&resultcost, instance);
    }
    else
    {
        for (uint32_t i = 0; i < listOfEffects.size; ++i)
        {
            if (!listOfEffects[i]->pEffectSetting->flags.noCost)
                resultcost += GetAdjustedNonnegativeAmount(listOfEffects[i], instance);
        }
    }

    if (apActor)
    {
        BGSObjectInstance instanceData(const_cast<TESForm*>(static_cast<const TESForm*>(this)), 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kEntryPoint_Cost, apActor, &instanceData, &resultcost);

        TBO_InstanceData* pInstance = instanceData.spInstance;
        if (pInstance && _InterlockedDecrement(&pInstance->refCount) == 0)
            delete pInstance;
    }

    return resultcost > 0.0f ? resultcost : 0.0f;
}
}   // namespace f4m_140078da0

// @f4 0x140078ee0
namespace f4m_140078ee0 {
// Does nothing (an empty override or callback).
void FUN_140078ee0()
{
}
}   // namespace f4m_140078ee0
