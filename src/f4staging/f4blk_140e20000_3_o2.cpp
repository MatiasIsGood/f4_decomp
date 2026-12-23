// src/f4staging/f4blk_140e20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140e23000
namespace f4m_140e23000 {
// Sets the given bits of the move mode.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMovementState)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool FUN_140e23000(uint16_t bits);

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

bool ActorState::FUN_140e23000(uint16_t bits)
{
    moveMode |= bits;
    return true;
}
}   // namespace f4m_140e23000

// @f4 0x140e23020
namespace f4m_140e23020 {
// Clears the given bits of the move mode.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMovementState)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool FUN_140e23020(uint16_t bits);

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

bool ActorState::FUN_140e23020(uint16_t bits)
{
    moveMode &= ~bits;
    return true;
}
}   // namespace f4m_140e23020

// @f4 0x140e23040
namespace f4m_140e23040 {
struct Self140e23040 {
    void* f00;
    unsigned int value;
};

// src: reasoned — 14-bit field read
unsigned int FUN_140e23040(Self140e23040* self)
{
    return self->value & 0x3fff;
}
}   // namespace f4m_140e23040

// @f4 0x140e23050
namespace f4m_140e23050 {
struct FlaggedObject {
    uint64_t field_0;
    uint32_t flags;
};

bool FUN_140e23050(FlaggedObject* object, uint16_t mask) {
    return (object->flags & mask & 0x3fff) != 0;
}
}   // namespace f4m_140e23050

// @f4 0x140e23070
namespace f4m_140e23070 {
// True when all the given bits of the move mode are set.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMovementState)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool FUN_140e23070(uint16_t bits) const;

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

bool ActorState::FUN_140e23070(uint16_t bits) const
{
    return (moveMode & bits) == bits ? true : false;
}
}   // namespace f4m_140e23070

// @f4 0x140e23090
namespace f4m_140e23090 {
class Actor;

// src: RTTI (slot 38 of Actor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140e23090(Actor* object)
{
}
}   // namespace f4m_140e23090

// @f4 0x140e230a0
namespace f4m_140e230a0 {
struct Self140e230a0 {
    void* f00;
    unsigned int value;
};

// src: reasoned — flag bit 8 of the dword at 0x8
bool FUN_140e230a0(Self140e230a0* self)
{
    if ((self->value >> 8) & 1)
        return true;
    return false;
}
}   // namespace f4m_140e230a0

// @f4 0x140e230b0
namespace f4m_140e230b0 {
class TESForm;

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: RTTI (IMovementState)
class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 (ActorState)
class ActorState : public IMovementState
{
protected:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

public:
    uint32_t nMoveMode : 14;            // 08
    uint32_t nFlyState : 3;
    uint32_t nLifeState : 4;
    uint32_t nKnockState : 4;
    uint32_t nMeleeAttackState : 3;
    uint32_t bTalkingToPlayer : 1;
    uint32_t bForceRun : 1;
    uint32_t bForceSneak : 1;
    uint32_t bHeadTracking : 1;
    uint32_t bReanimating : 1;          // 0c
    uint32_t nWeaponState : 3;
    uint32_t bWantBlocking : 1;
    uint32_t bFlightBlocked : 1;
    uint32_t nRecoil : 2;
    uint32_t bAllowFlying : 1;
    uint32_t bStaggered : 1;
    uint32_t bInWrongProcessLevel : 1;
    uint32_t nStance : 3;
    uint32_t nGunState : 4;
    uint32_t nInteractingState : 2;
    uint32_t bHeadTrackRotation : 1;
    uint32_t bInSyncAnim : 1;
};

// src: PC_PDB_2019 0x140e230b0
void ActorState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    {
        uint16_t data = nMoveMode;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nFlyState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nLifeState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nKnockState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nMeleeAttackState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bTalkingToPlayer;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bForceRun;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bForceSneak;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bHeadTracking;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bReanimating;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nWeaponState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bWantBlocking;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nRecoil;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bAllowFlying;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bStaggered;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bFlightBlocked;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nStance;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nGunState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nInteractingState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bHeadTrackRotation;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bInSyncAnim;
        apSaveGameBuffer->Write(data);
    }
}
}   // namespace f4m_140e230b0

// @f4 0x140e234d0
namespace f4m_140e234d0 {
// Reads a packed settings block back from a save-game reader, one field per value; the last field only exists
// from format version 0x3C on.

// The save-game reader.
class Reader_140e234d0
{
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();
};

void FUN_140d06e20(Reader_140e234d0* reader, void* destination, uint32_t size, uint32_t align);

// Reads one value of the given type.
template <class T>
inline T Read(Reader_140e234d0* reader)
{
    T value;
    FUN_140d06e20(reader, &value, sizeof(T), sizeof(T));
    return value;
}

// Two words of packed settings.
struct PackedState_140e234d0
{
    void* owner;              // 00
    uint32_t primary0 : 14;   // 08
    uint32_t primary14 : 3;
    uint32_t primary17 : 4;
    uint32_t primary21 : 4;
    uint32_t primary25 : 3;
    uint32_t primary28 : 1;
    uint32_t primary29 : 1;
    uint32_t primary30 : 1;
    uint32_t primary31 : 1;
    uint32_t secondary0 : 1;  // 0C
    uint32_t secondary1 : 3;
    uint32_t secondary4 : 1;
    uint32_t secondary5 : 1;
    uint32_t secondary6 : 2;
    uint32_t secondary8 : 1;
    uint32_t secondary9 : 1;
    uint32_t secondary10 : 1;
    uint32_t secondary11 : 3;
    uint32_t secondary14 : 4;
    uint32_t secondary18 : 2;
    uint32_t secondary20 : 1;
    uint32_t secondary21 : 1;
};


void FUN_140e234d0(PackedState_140e234d0* state, Reader_140e234d0* reader)
{
    state->primary0 = Read<uint16_t>(reader);
    state->primary14 = Read<uint8_t>(reader);
    state->primary17 = Read<uint8_t>(reader);
    state->primary21 = Read<uint8_t>(reader);
    state->primary25 = Read<uint8_t>(reader);
    state->primary28 = Read<uint8_t>(reader);
    state->primary29 = Read<uint8_t>(reader);
    state->primary30 = Read<uint8_t>(reader);
    state->primary31 = Read<uint8_t>(reader);
    state->secondary0 = Read<uint8_t>(reader);
    state->secondary1 = Read<uint8_t>(reader);
    state->secondary4 = Read<uint8_t>(reader);
    state->secondary6 = Read<uint8_t>(reader);
    state->secondary8 = Read<uint8_t>(reader);
    state->secondary9 = Read<uint8_t>(reader);
    state->secondary5 = Read<uint8_t>(reader);
    state->secondary11 = Read<uint8_t>(reader);
    state->secondary14 = Read<uint8_t>(reader);
    state->secondary18 = Read<uint8_t>(reader);
    state->secondary20 = Read<uint8_t>(reader);
    if (reader->GetVersion() >= 0x3C)
        state->secondary21 = Read<uint8_t>(reader);
    else
        state->secondary21 = 0;
}
}   // namespace f4m_140e234d0

// @f4 0x140e23850
namespace f4m_140e23850 {
// Stand-in for the object whose pending-state bits are adjusted here.
struct PendingState {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};

// FUN_140e23850: signal the pending flag, normalise the state bits, and return them.
int FUN_140e23850(PendingState* self) {
    int bits = self->unk0c;
    self->unk08 = 0x80000000;
    bits = (bits & 0xffd00100) | 0x100100;
    self->unk0c = bits;
    return bits;
}
}   // namespace f4m_140e23850

// @f4 0x140e23870
namespace f4m_140e23870 {
struct DispatchObject140e23870 { const void* dispatch; };
extern const char DAT_142d3f208[];

DispatchObject140e23870* FUN_140e23870(DispatchObject140e23870* self)
{
    self->dispatch = DAT_142d3f208;
    return self;
}
}   // namespace f4m_140e23870

// @f4 0x140e23880
namespace f4m_140e23880 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { FUN_1424ef0d0(this); }

	void* FUN_140e23880(unsigned int flags);
};

void* IMovementState::FUN_140e23880(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e23880

// @f4 0x140e23970
namespace f4m_140e23970 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e23970(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e23970

// @f4 0x140e239c0
namespace f4m_140e239c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e239c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e239c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e239c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140e239c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140e239c0(void* context, Entry140e239c0** item)
{
    EntryManager140e239c0* manager = DAT_1458cd0a0;
    Entry140e239c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e239c0

// @f4 0x140e23a10
namespace f4m_140e23a10 {
struct Object;

class Member128_Object
{
public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35(unsigned int);
	char data[0x1d0];
};

struct Object
{
	char pad00[0x128];
	Member128_Object k128;
	unsigned __int64 u300;
};

unsigned int FUN_140db8920();
void FUN_140e749c0(unsigned __int64, Object*, unsigned int);

void FUN_140e23a10(Object* apThis, unsigned int auiArg1)
{
	if (apThis)
	{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned int r0 = FUN_140db8920();
	if ((int)((unsigned int)r0) <= 1)
	{
	FUN_140e749c0(v0, apThis, (unsigned int)auiArg1);
	return;
	}
	}
	apThis->k128.V35((unsigned int)auiArg1);
	}
}
}   // namespace f4m_140e23a10

// @f4 0x140e23a90
namespace f4m_140e23a90 {
struct BGSEquipIndex { unsigned int index; };

struct TESAmmo {
    char ammoData[0x16c];
    unsigned char flags;
};

struct TESObjectWEAP {
    char weapHeader[0x200];
    TESAmmo* defaultAmmo;
    char weapData[0x2cf - 0x208];
    unsigned char animType;
};

struct TBO_InstanceData {
    virtual void Destroy(unsigned flags);
    volatile long refCount;
    char instanceData[0x68 - 12];
    TESAmmo* ammo;
};

struct BGSObjectInstanceWeap {
    TESObjectWEAP* weapon;
    TBO_InstanceData* instanceData;

    void Release() {
        TBO_InstanceData* held = instanceData;
        if (held && !_InterlockedDecrement(&held->refCount)) {
            held->Destroy(1);
        }
    }

    TESAmmo* GetAmmo() const {
        return instanceData ? instanceData->ammo : weapon->defaultAmmo;
    }
};

struct Actor {
    char formHeader[0x1a];
    unsigned char formType;
    char refData[0x48 - 0x1b];
    void** graphMethods;
    void* graphState;
    void** valueMethods;
    char actorData[0x128 - 0x60];
    void** stateMethods;
    unsigned flags1;
    unsigned flags2;
    char processData[0x300 - 0x138];
    void* process;

    int WeaponState() const {
        return static_cast<int>((flags2 >> 1) & 7);
    }

    float GetActorValue(void* apAVInfo) {
        typedef float (*GetFn)(void*, void*);
        return reinterpret_cast<GetFn>(valueMethods[1])(&valueMethods, apAVInfo);
    }
};

struct PipboyManager {
    char stateData[0x1a8];
    unsigned pipboyMode;
    char flagsData[0x1c6 - 0x1ac];
    bool isOpen;
    bool isOpening;
};

extern PipboyManager* DAT_1459d9dd0;
extern Actor* DAT_1459d6fd0;
extern void* DAT_1458d0780;
extern void* DAT_143730c70;

extern void** FUN_14006b1f0();
extern void** FUN_14006b2a0();
extern void* FUN_140802c30();
extern void* FUN_140802c50();
extern bool FUN_140d8a160(Actor*);
extern bool FUN_140d741e0(Actor*);
extern bool FUN_140024370(Actor*);
extern bool FUN_140da8ad0(Actor*);
extern bool FUN_140d71ad0(Actor*);
extern bool FUN_140e23070(void*, unsigned);
extern void* FUN_140df7770(Actor*);
extern bool FUN_141b20d70(void*, unsigned);
extern bool FUN_141b20ce0(void*, unsigned);
extern BGSObjectInstanceWeap* FUN_140dffd00(Actor*, BGSObjectInstanceWeap*, BGSEquipIndex);
extern unsigned FUN_140e007c0(Actor*, BGSEquipIndex);
extern TESAmmo* FUN_140db4ea0(Actor*, BGSEquipIndex);
extern unsigned FUN_140d8ea40(Actor*, BGSEquipIndex);
extern void FUN_140ae1e90(void*, unsigned, bool, bool);

struct ReloadEquipVisitor {
    bool* pbCanReload;
    Actor** ppActor;
};

extern void FUN_140e25570(void*, unsigned char, ReloadEquipVisitor**);

class BGSActionData {
public:
    void* vftable;
    Actor* source;
    void* target;
    void* action;
    unsigned actionFlags;
    BGSEquipIndex equipIndex;
    char outputData[0x38 - 0x28];
    int result;
    char tailData[96 - 0x3c];

    bool IsDefaultAction(unsigned auiIndex) const {
        void* pAction = action;
        return pAction == FUN_14006b2a0()[auiIndex];
    }

    bool IsSpecialAction(void* (*apLookup)()) const {
        void* pAction = action;
        return pAction == apLookup();
    }
};

extern void FUN_140e24460(BGSActionData&);
extern void FUN_140e246e0(BGSActionData&, bool);

namespace ActorStateManager {
    // src: PC_PDB_2019 0x140e23a90
    bool TestAction(BGSActionData& arData);
}

bool ActorStateManager::TestAction(BGSActionData& arData) {
    bool bAllowed = true;
    if (arData.source) {
        Actor* pactor = arData.source->formType == 0x41 ? arData.source : 0;
        bool bSpecial = false;
        if (pactor && (FUN_140d8a160(pactor) || ((pactor->flags1 >> 21 & 15) - 5 <= 1))) {
            bSpecial = arData.IsDefaultAction(107) || arData.IsDefaultAction(110);
            if (!arData.IsDefaultAction(108) && !arData.IsDefaultAction(95) && !arData.IsDefaultAction(96) &&
                !arData.IsSpecialAction(FUN_140802c30) && !arData.IsSpecialAction(FUN_140802c50) && !bSpecial) {
                FUN_140e24460(arData);
                FUN_140e246e0(arData, false);
                bAllowed = false;
            }
        }
        bool bisGraphAnimated = false;
        if (pactor && (!FUN_140d8a160(pactor) || (bAllowed && !bSpecial)) &&
            !arData.IsSpecialAction(FUN_140802c30) && !arData.IsSpecialAction(FUN_140802c50)) {
            typedef bool (*GetGraphVarBoolFn)(void*, unsigned, bool*);
            if (reinterpret_cast<GetGraphVarBoolFn>(arData.source->graphMethods[17])(&arData.source->graphMethods, 7, &bisGraphAnimated) &&
                bisGraphAnimated && static_cast<bool>((pactor->flags2 >> 21) & 1)) {
                FUN_140e24460(arData);
                FUN_140e246e0(arData, false);
                bAllowed = false;
            }
        }
        if (pactor && pactor == DAT_1459d6fd0 && (DAT_1459d9dd0->isOpen || DAT_1459d9dd0->isOpening || DAT_1459d9dd0->pipboyMode) &&
            !arData.IsDefaultAction(127) && !arData.IsDefaultAction(128) && !arData.IsDefaultAction(129) && !arData.IsDefaultAction(130) &&
            !arData.IsDefaultAction(131) && !arData.IsDefaultAction(132) && !arData.IsDefaultAction(133) && !arData.IsDefaultAction(134) &&
            !arData.IsDefaultAction(135) && !arData.IsDefaultAction(136) && !arData.IsDefaultAction(137) && !arData.IsDefaultAction(138) &&
            !arData.IsDefaultAction(139) && !arData.IsDefaultAction(140) &&
            !arData.IsSpecialAction(FUN_140802c30) && !arData.IsSpecialAction(FUN_140802c50)) {
            FUN_140e24460(arData);
            FUN_140e246e0(arData, false);
            bAllowed = false;
        }
        if (pactor && bAllowed) {
            if (arData.IsDefaultAction(58)) {
                if (!(pactor->GetActorValue(FUN_140df7770(pactor)) > 0.0f) ||
                    (pactor && pactor == DAT_1459d6fd0 && (!FUN_141b20d70(DAT_1458d0780, 0x400) || !FUN_141b20ce0(DAT_1458d0780, 1)))) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(60)) {
                if (!FUN_140d741e0(pactor) && pactor->WeaponState() < 3) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(37)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                TESObjectWEAP* weapon = FUN_140dffd00(pactor, &selection, slot)->weapon;
                selection.Release();
                unsigned attackState = FUN_140e007c0(pactor, slot);
                float value = pactor->GetActorValue(FUN_14006b1f0()[1]);
                if (pactor == DAT_1459d6fd0 && weapon && weapon->animType == 7 && attackState && !(value > 0.0f)) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(41)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                TESObjectWEAP* weapon = FUN_140dffd00(pactor, &selection, slot)->weapon;
                selection.Release();
                if (weapon && weapon->animType == 7 && pactor->WeaponState() >= 3 && !FUN_140db4ea0(pactor, slot) && !static_cast<bool>((pactor->flags2 >> 4) & 1)) {
                    arData.result = -1;
                    bAllowed = false;
                    if (pactor == DAT_1459d6fd0) {
                        FUN_140ae1e90(DAT_143730c70, 0, true, true);
                    }
                }
            } else if (arData.IsDefaultAction(117) || arData.IsDefaultAction(120) || arData.IsDefaultAction(118) || arData.IsDefaultAction(119)) {
                BGSEquipIndex slot = arData.equipIndex;
                BGSObjectInstanceWeap selection;
                FUN_140dffd00(pactor, &selection, slot);
                TESAmmo* equipped = FUN_140db4ea0(pactor, slot);
                bool bCorrectType = selection.weapon && selection.weapon->animType == 9;
                bool bHasAmmo = selection.weapon && selection.GetAmmo();
                bool bSameAmmo = selection.weapon && equipped && selection.GetAmmo() == equipped;
                bool bHasCount = FUN_140d8ea40(pactor, slot) != 0;
                if (!bCorrectType || (bHasAmmo && (!bSameAmmo || !bHasCount))) {
                    arData.result = -1;
                    bAllowed = false;
                }
                if (pactor == DAT_1459d6fd0 && bCorrectType && bHasAmmo && !bSameAmmo &&
                    (static_cast<unsigned char>(~static_cast<unsigned char>(selection.GetAmmo()->flags >> 1)) & 1)) {
                    FUN_140ae1e90(DAT_143730c70, 0, true, true);
                }
                selection.Release();
            } else if (arData.IsDefaultAction(112) && pactor->process) {
                bool bcanReload = false;
                ReloadEquipVisitor visitor = { &bcanReload, &pactor };
                ReloadEquipVisitor* callback = &visitor;
                FUN_140e25570(pactor->process, 43, &callback);
                if (!bcanReload) {
                    arData.result = -1;
                    bAllowed = false;
                }
            } else if (arData.IsDefaultAction(52) && (pactor->flags2 & 0x3800) != 0x800 && (FUN_140024370(pactor) || FUN_140da8ad0(pactor))) {
                arData.result = -1;
                bAllowed = false;
            } else if (arData.IsDefaultAction(122) && FUN_140e23070(&pactor->stateMethods, 0x400) && !FUN_140d71ad0(pactor)) {
                arData.result = -1;
                bAllowed = false;
            }
        }
    } else {
        bAllowed = false;
    }
    return bAllowed;
}
}   // namespace f4m_140e23a90
