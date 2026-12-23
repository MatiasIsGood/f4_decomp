// src/f4staging/f4blk_140d60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140d6d020
namespace f4m_140d6d020 {
// Sub-object at 0x128 of the player object; slot 7 returns the current speed.
class TextureUpdateSource
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual float GetValue();
};

// The player object the stage follows; only the members this function reads.
struct PlayerObject
{
    char pad_0000[0xd0];        // 0x0
    NiPoint3 Location;          // 0xd0: the reference's world location
    char pad_00dc[0x4c];        // 0xdc
    TextureUpdateSource Source; // 0x128
    char pad_0130[0xcd0];       // 0x130
    unsigned char LoadingFlags; // 0xe00
};

extern PlayerObject* DAT_145aa4388;      // the player object
extern unsigned char DAT_145ac65ba;      // bRoundToggleS
extern unsigned int DAT_145ac65d4;       // uiFrameS
extern unsigned char DAT_145ac65dc;      // bNoUpgradeS
extern float DAT_145ac6638;              // WorldCenter.x
extern float DAT_145ac663c;              // WorldCenter.y
extern float DAT_145ac6640;              // WorldCenter.z
extern const float DAT_143791ea8;        // fTextureUpgradeDisabledMinSpeed
extern unsigned char DAT_145c08da0[];    // NiPoint3::ZERO

// The player pointer, handed out through a holder whose address the helper fills in.
struct PlayerSlot
{
    PlayerObject* Object;
};

inline void GetPlayerSlot(PlayerSlot* apSlot)
{
    apSlot->Object = DAT_145aa4388;
}

// The stage object: 8 bytes with a vtable; StartOver is its protected static entry point.
class TextureUpdateStage
{
public:
    virtual ~TextureUpdateStage();

protected:
    static void StartOver();
};

// src: PC_PDB_2019 0x140d6d020
void TextureUpdateStage::StartOver()
{
    DAT_145ac65ba = !DAT_145ac65ba;
    DAT_145ac65d4 = 0;

    // Q14: shaped for the bytes: the pointer comes in through the holder (its address is passed to the
    // helper), which keeps it in rax across the branches; a plain pointer local would be register-allocated
    // into rcx and the this-adjustment would become an add.
    PlayerSlot slot;
    GetPlayerSlot(&slot);
    NiPoint3* location = slot.Object ? &slot.Object->Location : (NiPoint3*)DAT_145c08da0;
    DAT_145ac6638 = location->x;
    DAT_145ac663c = location->y;
    DAT_145ac6640 = location->z;

    DAT_145ac65dc = (slot.Object->LoadingFlags & 0x10) != 0 || slot.Object->Source.GetValue() >= DAT_143791ea8;
}
}   // namespace f4m_140d6d020

// @f4 0x140d6d0b0
namespace f4m_140d6d0b0 {
namespace BSTextureStreamer {
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& batch);
}

extern "C" bool DAT_145ac65b9;  // Batch submitted.
extern "C" volatile uint32_t DAT_145ac65bc;  // Completed texture updates.
extern "C" BSTextureStreamer::TextureModifyBatch* DAT_145ac65c8;
extern "C" uint32_t DAT_145ac65d0;  // Queued texture updates.

class TextureUpdateStage {
public:
    static bool TestBatch();
};

// src: PC_PDB_2019 0x140d6d0b0
bool TextureUpdateStage::TestBatch() {
    bool finished = !DAT_145ac65b9 || DAT_145ac65bc >= DAT_145ac65d0;
    if (finished) {
        BSTextureStreamer::ReleaseBatch(*DAT_145ac65c8);
        DAT_145ac65d0 = DAT_145ac65bc = 0;
        DAT_145ac65b9 = false;
    }
    return finished;
}
}   // namespace f4m_140d6d0b0

// @f4 0x140d6d110
namespace f4m_140d6d110 {
extern unsigned char DAT_145ac65bc[];
extern void* DAT_145ac65c8;
extern unsigned char DAT_145ac65d0[];

void FUN_141caefa0(void*, void*, void*, void*, uint32_t);

void FUN_140d6d110(void* object, uint32_t value)
{
    FUN_141caefa0(DAT_145ac65c8, object, DAT_145ac65bc, DAT_145ac65d0, value);
}
}   // namespace f4m_140d6d110

// @f4 0x140d6d140
namespace f4m_140d6d140 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140d6c440(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140d6d140(BSTEventSink* sink);
};

void BSTEventSource::FUN_140d6d140(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140d6c440(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d6d140

// @f4 0x140d6d2e0
namespace f4m_140d6d2e0 {
class Player {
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
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void* GetTarget(bool secondary);
};

extern Player* DAT_145aa4388;
extern uint32_t DAT_145ac65d8;
extern uint32_t DAT_143791dd0;

class PickTracker {
public:
    virtual void Unk00();
    virtual int32_t GetState();

    uint64_t unk08;
    void* primary;
    void* secondary;
    uint32_t count;
};

// Captures the player's two targets; outside state 1, advances the shared counter, wrapping it at the limit.
bool FUN_140d6d2e0(PickTracker* tracker) {
    tracker->count = 0;
    tracker->primary = DAT_145aa4388->GetTarget(false);
    tracker->secondary = DAT_145aa4388->GetTarget(true);
    bool active = tracker->GetState() == 1;
    if (!active) {
        uint32_t counter = ++DAT_145ac65d8;
        if (DAT_143791dd0 && counter >= DAT_143791dd0) {
            DAT_145ac65d8 = counter % DAT_143791dd0;
        }
    }
    return active;
}
}   // namespace f4m_140d6d2e0

// @f4 0x140d6d370
namespace f4m_140d6d370 {
extern "C" void* DAT_145ac65c8;
extern "C" uint8_t DAT_145ac65b9;
extern "C" uint32_t DAT_145ac65d8;
extern "C" uint32_t DAT_143791dd0;
extern "C" bool FUN_141caefe0(void* self);
extern "C" void FUN_140d6d020();

extern "C" bool FUN_140d6d370()
{
    DAT_145ac65b9 |= static_cast<uint8_t>(FUN_141caefe0(DAT_145ac65c8));
    if (DAT_145ac65b9) {
        FUN_140d6d020();
        uint32_t count = DAT_145ac65d8 + 1;
        uint32_t limit = DAT_143791dd0;
        DAT_145ac65d8 = count;
        if (limit != 0 && count >= limit) {
            DAT_145ac65d8 = count % limit;
        }
    }
    return true;
}
}   // namespace f4m_140d6d370

// @f4 0x140d6d3c0
namespace f4m_140d6d3c0 {
// src: PC_PDB_2019 0x140d6d3c0

// Private stand-ins until include/ has the types.

namespace BSTextureStreamer
{
// src: PDB 1.10.155 (the type, ReleaseBatch and BeginBatch with their parameters)
struct TextureModifyBatch;
void ReleaseBatch(TextureModifyBatch& arBatch);
void BeginBatch(TextureModifyBatch& arBatch);
}

// src: PDB 1.10.155 (the class and Update)
class TextureUpdateStart
{
public:
    bool Update();
};

// globals the shared map does not name, read through their placeholders
extern bool DAT_145ac65b9;
// src: PDB 1.10.155 (this static member is declared volatile there)
extern volatile unsigned int DAT_145ac65bc;
extern BSTextureStreamer::TextureModifyBatch* DAT_145ac65c8;
extern unsigned int DAT_145ac65d0;
extern unsigned int DAT_145ac65d8;
extern unsigned int DAT_143791dd0;

bool TextureUpdateStart::Update()
{
    bool bResult = true;
    if (!(DAT_145ac65b9 && DAT_145ac65bc < DAT_145ac65d0))
    {
        BSTextureStreamer::ReleaseBatch(*DAT_145ac65c8);
        DAT_145ac65bc = 0;
        DAT_145ac65d0 = DAT_145ac65bc;
        DAT_145ac65b9 = false;
        BSTextureStreamer::BeginBatch(*DAT_145ac65c8);
        unsigned int uiNext = DAT_145ac65d8 + 1;
        DAT_145ac65d8 = uiNext;
        if (DAT_143791dd0 && uiNext >= DAT_143791dd0)
            DAT_145ac65d8 = uiNext % DAT_143791dd0;
        bResult = false;
    }
    return bResult;
}
}   // namespace f4m_140d6d3c0

// @f4 0x140d6d820
namespace f4m_140d6d820 {
char* FUN_141b41fe0(char*);
char* FUN_1405ab070(char*, char*);
extern char* DAT_1458d0aa0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d6d820(char* arg0)
{
    char* result1 = FUN_141b41fe0((arg0 + 0x28));
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>(result1);
        if (value2 != 0) {
            return true;
        }
        char* value3 = DAT_1458d0aa0;
        char* result4 = FUN_1405ab070(value3, arg0);
        bool value5 = result4 != 0;
        if (value5 == 0) {
            *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0xFFFFFFFF;
        }
        return value5;
    }
    char* value6 = DAT_1458d0aa0;
    char* result7 = FUN_1405ab070(value6, arg0);
    bool value8 = result7 != 0;
    if (value8 == 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0x38)) = 0xFFFFFFFF;
    }
    return value8;
}
}   // namespace f4m_140d6d820

// @f4 0x140d6d930
namespace f4m_140d6d930 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d6d930(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d6d930

// @f4 0x140d6d980
namespace f4m_140d6d980 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d6d980(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d6d980

// @f4 0x140d6d9d0
namespace f4m_140d6d9d0 {
struct ReferenceCollection;
struct ObjectReference;

ReferenceCollection* FUN_140dc5f30();
void FUN_140df0990(ReferenceCollection* collection, ObjectReference* reference);

void FUN_140d6d9d0(ObjectReference* reference)
{
    FUN_140df0990(FUN_140dc5f30(), reference);
}
}   // namespace f4m_140d6d9d0

// @f4 0x140d6da00
namespace f4m_140d6da00 {
struct Object;
struct Owner;
Owner* FUN_140dc5f30(Object* object);
void FUN_140df4490(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6da00(Object* object)
{
    FUN_140df4490(FUN_140dc5f30(object), object);
}
}   // namespace f4m_140d6da00

// @f4 0x140d6da30
namespace f4m_140d6da30 {
struct Object;
struct Owner;
Owner* FUN_140dc6010(Object* object);
void FUN_140df0b40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6da30(Object* object)
{
    FUN_140df0b40(FUN_140dc6010(object), object);
}
}   // namespace f4m_140d6da30

// @f4 0x140d6da60
namespace f4m_140d6da60 {
struct Object;
struct Owner;
Owner* FUN_140dc6010(Object* object);
void FUN_140df4630(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6da60(Object* object)
{
    FUN_140df4630(FUN_140dc6010(object), object);
}
}   // namespace f4m_140d6da60

// @f4 0x140d6da90
namespace f4m_140d6da90 {
struct Object;
struct Owner;
Owner* FUN_140dc6290(Object* object);
void FUN_140df0cf0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6da90(Object* object)
{
    FUN_140df0cf0(FUN_140dc6290(object), object);
}
}   // namespace f4m_140d6da90

// @f4 0x140d6dac0
namespace f4m_140d6dac0 {
struct Object;
struct Owner;
Owner* FUN_140dc6290(Object* object);
void FUN_140df47d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6dac0(Object* object)
{
    FUN_140df47d0(FUN_140dc6290(object), object);
}
}   // namespace f4m_140d6dac0

// @f4 0x140d6daf0
namespace f4m_140d6daf0 {
struct Object;
struct Owner;
Owner* FUN_140dc6360(Object* object);
void FUN_140df1560(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6daf0(Object* object)
{
    FUN_140df1560(FUN_140dc6360(object), object);
}
}   // namespace f4m_140d6daf0

// @f4 0x140d6db20
namespace f4m_140d6db20 {
struct Object;
struct Owner;
Owner* FUN_140dc6360(Object* object);
void FUN_140df4ff0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6db20(Object* object)
{
    FUN_140df4ff0(FUN_140dc6360(object), object);
}
}   // namespace f4m_140d6db20

// @f4 0x140d6db50
namespace f4m_140d6db50 {
struct Object;
struct Owner;
Owner* FUN_140dc6430(Object* object);
void FUN_140df13b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6db50(Object* object)
{
    FUN_140df13b0(FUN_140dc6430(object), object);
}
}   // namespace f4m_140d6db50

// @f4 0x140d6db80
namespace f4m_140d6db80 {
struct Object;
struct Owner;
Owner* FUN_140dc6430(Object* object);
void FUN_140df4e50(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6db80(Object* object)
{
    FUN_140df4e50(FUN_140dc6430(object), object);
}
}   // namespace f4m_140d6db80

// @f4 0x140d6dbb0
namespace f4m_140d6dbb0 {
struct Object;
struct Owner;
Owner* FUN_140dc60e0(Object* object);
void FUN_140df1050(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6dbb0(Object* object)
{
    FUN_140df1050(FUN_140dc60e0(object), object);
}
}   // namespace f4m_140d6dbb0

// @f4 0x140d6dbe0
namespace f4m_140d6dbe0 {
struct Object;
struct Owner;
Owner* FUN_140dc60e0(Object* object);
void FUN_140df4b10(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6dbe0(Object* object)
{
    FUN_140df4b10(FUN_140dc60e0(object), object);
}
}   // namespace f4m_140d6dbe0

// @f4 0x140d6dc10
namespace f4m_140d6dc10 {
struct Object;
struct Owner;
Owner* FUN_140dc61c0(Object* object);
void FUN_140df1200(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6dc10(Object* object)
{
    FUN_140df1200(FUN_140dc61c0(object), object);
}
}   // namespace f4m_140d6dc10

// @f4 0x140d6dc40
namespace f4m_140d6dc40 {
struct Object;
struct Owner;
Owner* FUN_140dc61c0(Object* object);
void FUN_140df4cb0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140d6dc40(Object* object)
{
    FUN_140df4cb0(FUN_140dc61c0(object), object);
}
}   // namespace f4m_140d6dc40

// @f4 0x140d6dc70
namespace f4m_140d6dc70 {
class Actor;
class AIProcess;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    char pad08[0x18 - 0x08];
};

enum WEAPON_STATE
{
    WEAPON_STATE_SHEATHED,
    WEAPON_STATE_WANT_TO_DRAW,
    WEAPON_STATE_DRAWING,
    WEAPON_STATE_DRAWN,
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25();
    virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30();
    virtual void Unk31(); virtual void Unk32();
    virtual void SetWeaponDrawn(bool abDrawn);   // slot 33, name is a guess

    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(uiWeaponState); }

    unsigned int uiFlags01;                  // +08
    unsigned int uiFlags02Low : 1;           // +0C
    unsigned int uiWeaponState : 3;
};

enum WEAPON_CULL_TYPE { WEAPON_CULL_DRAWN = 1, WEAPON_CULL_SHEATHED = 2 };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsOnMount() const;

    char pad138[0x300 - 0x138];
    AIProcess* pCurrentProcess;              // +300
};

typedef BSPointerHandle<Actor> ActorHandle;
extern "C" const ActorHandle DAT_1438cce04;   // the null actor handle

class AIProcess
{
public:
    bool SetWeaponBonesCulled(const Actor& arActor, bool abCulled, WEAPON_CULL_TYPE aeType);
    void SetProcessingForceEquip(bool abForce);
};

extern bool HasOptionalByteAt10Offset599(const unsigned char* const* apProcess);   // AIProcess::IsDoingCommand

struct WeaponDrawEquippedFunctor
{
    Actor* pActor;
    AIProcess** ppProcess;
};
struct WeaponDrawEquippedFunctorRef
{
    WeaponDrawEquippedFunctor* pFunctor;
};
void FUN_140dd7280(AIProcess* apProcess, unsigned char aeSlot, const WeaponDrawEquippedFunctorRef& arFunctor);   // AIProcess::ForEachEquippedItem<lambda>

class PlayerCharacter
{
public:
    void ShowShield();
    void EnableTorchLight();
};
extern "C" Actor* DAT_1459d6fd0;              // the player as an actor
extern "C" PlayerCharacter* DAT_145aa4388;    // PlayerCharacter singleton

class PlayerCamera
{
public:
    void ProcessWeaponDrawnChange(bool abDrawn);

    char pad00[0x64];
    ActorHandle hCameraTarget;               // +64
};
extern "C" PlayerCamera* DAT_1458ceb28;       // PlayerCamera::pinstanceS

namespace WeaponHandlerHelper
{
    void WeaponDrawHandler(Actor& arActor);
}

// src: PC_PDB_2019 0x140d6dc70
void WeaponHandlerHelper::WeaponDrawHandler(Actor& arActor)
{
    AIProcess* pprocess = arActor.pCurrentProcess;
    if (pprocess)
    {
        pprocess->SetWeaponBonesCulled(arActor, false, WEAPON_CULL_DRAWN);
        const bool bDoingCommand = HasOptionalByteAt10Offset599(reinterpret_cast<const unsigned char* const*>(pprocess));
        if (arActor.GetWeaponState() < WEAPON_STATE_DRAWN || bDoingCommand)
        {
            pprocess->SetWeaponBonesCulled(arActor, false, WEAPON_CULL_SHEATHED);
            if (bDoingCommand)
                pprocess->SetProcessingForceEquip(false);
        }
    }
    arActor.SetWeaponDrawn(true);
    if (pprocess)
    {
        {
            WeaponDrawEquippedFunctor functor = { &arActor, &pprocess };
            WeaponDrawEquippedFunctorRef functorRef = { &functor };
            FUN_140dd7280(pprocess, 0x2b, functorRef);
        }
        if (&arActor == DAT_1459d6fd0)
        {
            DAT_145aa4388->ShowShield();
            DAT_145aa4388->EnableTorchLight();
        }
        ActorHandle hActor;
        if (!(arActor.m_uiRefCount & 0x3ff))
            hActor = DAT_1438cce04;
        else
        {
            const ActorHandle hNew = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(&arActor);
            hActor = hNew;
        }
        if (hActor == DAT_1458ceb28->hCameraTarget || arActor.IsOnMount())
            DAT_1458ceb28->ProcessWeaponDrawnChange(true);
    }
}
}   // namespace f4m_140d6dc70

// @f4 0x140d6df10
namespace f4m_140d6df10 {
// src: reasoned name

extern unsigned char DAT_145ac6730[];
void* FUN_140df0ea0(void*, void*);

void* FUN_140d6df10(char* rcx)
{
    return FUN_140df0ea0(DAT_145ac6730, rcx);
}
}   // namespace f4m_140d6df10

// @f4 0x140d6df30
namespace f4m_140d6df30 {
extern char DAT_145ac6730;
void FUN_140df4970(void *registry, void *object);

void FUN_140d6df30(void *object)
{
    FUN_140df4970(&DAT_145ac6730, object);
}
}   // namespace f4m_140d6df30

// @f4 0x140d6df50
namespace f4m_140d6df50 {
// src: reasoned name

extern unsigned char DAT_145ac6730[];
void* FUN_140ded180(void*, void*);

void* FUN_140d6df50(char* rcx)
{
    return FUN_140ded180(DAT_145ac6730, rcx);
}
}   // namespace f4m_140d6df50

// @f4 0x140d6df70
namespace f4m_140d6df70 {
// src: PC_PDB_2019 0x140d6df70
// ActorSounds::PlayWeaponIdleSound

class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t objectHeader[0x98];
    NiPoint3 worldTranslate;
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    bool IsPlaying() const;
    bool Play();
    void SetObjectToFollow(NiAVObject* object);

    unsigned int soundID;
    bool assumeSuccess;
    uint8_t state;
};

bool FUN_141ac81f0(const BSSoundHandle* handle);

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
    void* pImpl;
};

class BSAudioManager
{
public:
    float GetListenerDistance(const NiPoint3& position) const;
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance, unsigned int flags, BSISoundDescriptor::ExtraResolutionData* extraData);
};

BSAudioManager* FUN_141ac9a70();

class AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex equipIndex, BSSoundHandle& handle) const;
    void SetWeaponIdleSound(BGSEquipIndex equipIndex, const BSSoundHandle& handle);
};

class Actor
{
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual NiAVObject* Get3D() const;

    uint8_t referenceState[0x2f8];
    AIProcess* currentProcess;
};

namespace ActorSounds
{
    void PlayWeaponIdleSound(const Actor& arActor, BGSEquipIndex aEquipIndex, const BGSSoundDescriptorForm& arIdleDesc);
}

class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int cameraState) const;

    friend void ActorSounds::PlayWeaponIdleSound(const Actor& arActor, BGSEquipIndex aEquipIndex, const BGSSoundDescriptorForm& arIdleDesc);
};

extern Actor* DAT_1459d6fd0;
extern Actor* DAT_145aa4388;
extern PlayerCamera* DAT_1458ceb28;

void ActorSounds::PlayWeaponIdleSound(const Actor& arActor, BGSEquipIndex aEquipIndex, const BGSSoundDescriptorForm& arIdleDesc)
{
    BSSoundHandle soundHandle;
    arActor.currentProcess->GetWeaponIdleSound(aEquipIndex, soundHandle);
    if (!FUN_141ac81f0(&soundHandle))
    {
        NiAVObject* root = arActor.Get3D();
        float distance;
        if (root && &arActor != DAT_1459d6fd0)
            distance = FUN_141ac9a70()->GetListenerDistance(root->worldTranslate);
        else
            distance = 0.0f;
        const unsigned int flags = (&arActor == DAT_145aa4388 && DAT_1458ceb28->QCameraEquals(0)) ? 0x400 : 0;
        const BSISoundDescriptor* descriptor = &arIdleDesc;
        FUN_141ac9a70()->GetSoundHandle(soundHandle, *descriptor, distance, flags, 0);
        soundHandle.assumeSuccess = true;
        soundHandle.SetObjectToFollow(root);
    }
    if (!soundHandle.IsPlaying())
    {
        soundHandle.Play();
        arActor.currentProcess->SetWeaponIdleSound(aEquipIndex, soundHandle);
    }
}
}   // namespace f4m_140d6df70
