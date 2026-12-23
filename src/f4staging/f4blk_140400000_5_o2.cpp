// src/f4staging/f4blk_140400000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140405a70
namespace f4m_140405a70 {

struct CountedObject
{
    virtual void Slot00();
    virtual void Destroy();
    uint32_t refCount;
};

struct Slot
{
    uint64_t unk00;
    CountedObject* object;
};

struct Detail
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint32_t unk040;
    uint8_t kind;
};

struct Owner
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual bool IsLocked();
    uint64_t unk08;
    uint32_t flags;
    uint32_t id;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    Detail* detail;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    Slot* slot;
};

void FUN_142809160(uint32_t id, CountedObject* object);
void FUN_140401810(Owner* owner);
void FUN_140412130(Owner* owner);
void FUN_140401640(Owner* owner);
bool FUN_140405b90(Owner* owner);
void FUN_140436aa0(uint32_t id, bool flag);
void FUN_141ba5830(CountedObject** object);
void FUN_140412240(Owner* owner);

void FUN_140405a70(Owner* owner, CountedObject* replacement)
{
    if (!(bool)((owner->flags >> 14) & 1) && !owner->IsLocked())
        FUN_142809160(owner->id, replacement);
    if (owner->slot && owner->slot->object)
        FUN_140401810(owner);
    if (replacement)
    {
        FUN_140412130(owner);
        Slot* slot = owner->slot;
        CountedObject* old = slot->object;
        if (old != replacement)
        {
            _InterlockedIncrement((long*)&replacement->refCount);
            slot->object = replacement;
            if (old)
            {
                uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
                if (remaining == 0)
                    old->Destroy();
            }
        }
        FUN_140401640(owner);
        if (FUN_140405b90(owner) && owner->detail && owner->detail->kind == 8)
            FUN_140436aa0(owner->id, true);
    }
    else if (owner->slot)
    {
        CountedObject* current = owner->slot->object;
        if (current)
            _InterlockedIncrement((long*)&current->refCount);
        FUN_141ba5830(&current);
        CountedObject* held = current;
        if (held)
        {
            uint32_t remaining = _InterlockedDecrement((long*)&held->refCount);
            if (remaining == 0)
                held->Destroy();
        }
        FUN_140412240(owner);
    }
}
}   // namespace f4m_140405a70

// @f4 0x140405b90
namespace f4m_140405b90 {
// FUN_140405b90: unless the object or its base form has flag bit 22 set, requires flag 0x88 on
// the shared data (checked under the data's read lock). Then reports whether the data lacks
// state 4.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void FUN_141b10930(ReadWriteLock* a_lock) throw();
void FUN_141b10bf0(ReadWriteLock* a_lock) throw();

struct ScopedReadLock
{
    explicit ScopedReadLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedReadLock() throw()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    ReadWriteLock* lock;
};

struct FlagSet
{
    unsigned char pad00[0x18];
};

bool FUN_140080710(FlagSet* a_flags, unsigned char a_flag) throw();

struct SharedData
{
    void* unk00;
    FlagSet flags;
    ReadWriteLock lock;
};

bool FUN_140098530(SharedData* a_data, unsigned int a_state) throw();

struct BaseForm
{
    unsigned char pad00[0x10];
    unsigned int formFlags;
};

struct FlaggedObject
{
    bool FUN_140405b90();

    unsigned char pad000[0x10];
    unsigned int formFlags;
    unsigned char pad014[0xcc];
    BaseForm* baseForm;
    unsigned char pad0e8[0x18];
    SharedData* data;
};

inline bool HasFlag88(SharedData* a_data) throw()
{
    ScopedReadLock locker(&a_data->lock);
    return FUN_140080710(&a_data->flags, 0x88);
}

bool FlaggedObject::FUN_140405b90()
{
    if (((static_cast<unsigned char>(formFlags >> 22) & 1) ||
         (static_cast<unsigned char>(baseForm->formFlags >> 22) & 1) || HasFlag88(data)) &&
        !FUN_140098530(data, 4)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140405b90

// @f4 0x140405c30
namespace f4m_140405c30 {
// Whether the reference's 3D should be cloned in the background: asks FUN_1400f73a0 of the object at DAT_145aa4288 about the parent cell.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESObjectCELL;

extern void* DAT_145aa4288;
bool FUN_1400f73a0(void* owner, TESObjectCELL* cell, bool value);

// src: RTTI (TESObjectREFR), parentCell after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    bool ShouldBackgroundClone() const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 89; vtable from the f4decomp symbol map)

    unsigned char unknown008[0xB0];
    TESObjectCELL* parentCell;   // 0B8
};

bool TESObjectREFR::ShouldBackgroundClone() const
{
    return FUN_1400f73a0(DAT_145aa4288, parentCell, false);
}
}   // namespace f4m_140405c30

// @f4 0x140405c50
namespace f4m_140405c50 {
class TESObjectREFR;

bool FUN_140405c50(const TESObjectREFR*)
{
    return true;
}
}   // namespace f4m_140405c50

// @f4 0x140405e50
namespace f4m_140405e50 {
// The object's 3D: this thread's override 3D when this is the thread's override reference, else the root node of
// its loaded data, or none when it is not loaded.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; loadedData after CommonLibF4 TESObjectREFRs.h, rootNode after
// F4SE GameReferences.h.
class NiAVObject
{
};

class NiNode : public NiAVObject
{
};

struct LOADED_REF_DATA
{
    unsigned char unknown00[0x8];
    NiNode* rootNode;
};

class TESObjectREFR;

extern __declspec(thread) TESObjectREFR* DAT_146a8c720;   // the reference whose 3D this thread overrides
extern __declspec(thread) NiAVObject* DAT_146a8c718;      // the 3D that stands in for it

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    NiAVObject* FUN_140405e50() const;

    unsigned char unknown008[0xE8];
    LOADED_REF_DATA* loadedData;
};

NiAVObject* TESObjectREFR::FUN_140405e50() const
{
    if (this == DAT_146a8c720)
        return DAT_146a8c718;
    if (loadedData)
        return loadedData->rootNode;
    return 0;
}
}   // namespace f4m_140405e50

// @f4 0x140405ea0
namespace f4m_140405ea0 {
// The part's value at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    void* value;
};

// An object with an optional part at +0xf0.  src: reasoned name
struct Owner {
    char unknown000[0xf0];
    Part* part;

    void* FUN_140405ea0() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140405ea0() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140405ea0

// @f4 0x140405ec0
namespace f4m_140405ec0 {
// The interface held at 0x48 (virtual 0x30).
class FUN_140405ec0_Interface
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();    virtual void Run();
};

// Reasoned: forwards to the interface member at 0x48.
struct FUN_140405ec0_Owner
{
    void FUN_140405ec0();

    uint8_t           unk00[0x48];
    FUN_140405ec0_Interface part; // 0x48
};

void FUN_140405ec0_Owner::FUN_140405ec0()
{
    part.Run();
}
}   // namespace f4m_140405ec0
