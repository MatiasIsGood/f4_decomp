// src/f4staging/f4blk_140f40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x140f435a0
namespace f4m_140f435a0 {
// The lock that guards the pending list.  src: reasoned name
extern "C" BSSpinLock DAT_145ad4280;

// Takes the spin lock.  src: traced callee
extern "C" void FUN_141b10930(BSSpinLock* pLock);
// Releases the spin lock.  src: traced callee
extern "C" void FUN_141b10bf0(BSSpinLock* pLock);

// One queued entry: the pending flag at +0x20 and the touched flag at +0x21.
// src: reasoned name
struct PendingEntry {
    uint8_t m_pad00[0x20];
    uint8_t m_uc20;  // +0x20
    uint8_t m_uc21;  // +0x21
};

// The owner of the list.  src: reasoned name
struct PendingOwner {
    uint8_t m_pad000[0x8d];
    uint8_t m_uc8d;             // +0x08d
    uint8_t m_pad8e[0x1a];      // +0x08e
    PendingEntry** m_ppA8;      // +0x0a8
    uint8_t m_padB0[0x08];      // +0x0b0
    uint32_t m_uiB8;            // +0x0b8
    uint8_t m_padBC[0x194];     // +0x0bc
    uint8_t m_uc250;            // +0x250
};

// Marks every queued entry that is pending as touched.
// src: reasoned name
void FUN_140f435a0(PendingOwner* self)
{
    if (self->m_uc250 == 0)
    {
        BSSpinLock* pLock = &DAT_145ad4280;
        FUN_141b10930(pLock);

        PendingEntry** pEnd = NULL;
        PendingEntry** pBegin = NULL;
        if (self->m_uiB8 != 0)
            pBegin = self->m_ppA8;
        if (self->m_uiB8 != 0)
            pEnd = self->m_ppA8 + self->m_uiB8;

        for (PendingEntry** p = pBegin; p != pEnd; ++p)
        {
            PendingEntry* pEntry = *p;
            if (pEntry->m_uc20 != 0)
                pEntry->m_uc21 = 1;
        }

        FUN_141b10bf0(pLock);
        return;
    }

    self->m_uc8d = 1;
}
}   // namespace f4m_140f435a0

// @f4 0x140f437a0
namespace f4m_140f437a0 {
struct FUN_140f437a0_Data
{
    uint8_t  unk00[0x30];
    uint8_t  value;  // 0x30
    uint8_t  value2; // 0x31
};

// Reasoned: clears the flag at 0x8a and the data's value (0x238 -> 0x30).
struct FUN_140f437a0_Object
{
    void FUN_140f437a0();

    uint8_t             unk000[0x8a];
    bool                flag; // 0x8a
    uint8_t             unk08B[0x1ad];
    FUN_140f437a0_Data* data; // 0x238
};

void FUN_140f437a0_Object::FUN_140f437a0()
{
    FUN_140f437a0_Data* d = data;
    flag = false;
    if (d)
    {
        d->value = 0;
        d->value2 = 0;
    }
}
}   // namespace f4m_140f437a0

// @f4 0x140f437d0
namespace f4m_140f437d0 {
struct Object;

struct Object
{
	char pad00[0x254];
	float f254;
	float f258;
};



void FUN_140f437d0(Object* apThis, float afArg1, float afArg2)
{
	apThis->f254 = afArg1;
	apThis->f258 = afArg2;
}
}   // namespace f4m_140f437d0

// @f4 0x140f43bf0
namespace f4m_140f43bf0 {
// The part's setting at +0x60.  src: reasoned name
struct Part {
    char unknown000[0x60];
    uint32_t setting;
};

// An object with an optional part at +0x220.  src: reasoned name
struct Owner {
    char unknown000[0x220];
    Part* part;

    void FUN_140f43bf0();
};

// Sets the part's setting to 3212836864, if there is a part.
void Owner::FUN_140f43bf0()
{
    if (part)
        part->setting = 3212836864;
}
}   // namespace f4m_140f43bf0

// @f4 0x140f43c10
namespace f4m_140f43c10 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x60.  src: reasoned name
struct Part {
    char unknown000[0x60];
    float value;
};

// An object with an optional part at +0x220.  src: reasoned name
struct Owner {
    char unknown000[0x220];
    Part* part;

    float FUN_140f43c10() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140f43c10() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140f43c10

// @f4 0x140f43c40
namespace f4m_140f43c40 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x64.  src: reasoned name
struct Part {
    char unknown000[0x64];
    float value;
};

// An object with an optional part at +0x220.  src: reasoned name
struct Owner {
    char unknown000[0x220];
    Part* part;

    float FUN_140f43c40() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140f43c40() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140f43c40

// @f4 0x140f43c70
namespace f4m_140f43c70 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt220Offset73(const uint8_t* const* fields) {
    const uint8_t* values = fields[68];
    if (values && values[115]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140f43c70

// @f4 0x140f43c90
namespace f4m_140f43c90 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt220Offset72(const uint8_t* const* fields) {
    const uint8_t* values = fields[68];
    if (values && values[114]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140f43c90

// @f4 0x140f43cb0
namespace f4m_140f43cb0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of handles.  src: reasoned name
class IdArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10

    inline void Append(uint32_t const& id)
    {
        HeapAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(uint32_t));
        if (index != UINT32_MAX)
        {
            uint32_t* slot = static_cast<uint32_t*>(data) + index;
            if (slot)
                *slot = id;
        }
    }
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);

// Holds the handles of one collection.  src: reasoned name
class EntryCollection {
public:
    uint8_t unk0000[0x1C0];   // 0x000, fields this function does not touch
    IdArray ids;              // 0x1C0
    BSSpinLock lock;          // 0x1D8
};

// Holds the spin lock for the length of one operation.  src: reasoned name
class LockScope {
public:
    BSSpinLock* lock;

    inline void Enter(BSSpinLock& target)
    {
        lock = &target;
        FUN_1400244d0(lock, 0);
    }

    inline void Leave()
    {
        if (lock)
        {
            long* count = (long*)&lock->lockCount;
            long depth = *count;
            long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owningThread = static_cast<uint32_t>(remaining);
                _mm_mfence();
                _InterlockedCompareExchange(count, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(count);
            }
        }
    }
};

void FUN_140f43cb0(EntryCollection* collection, uint32_t const& id)
{
    LockScope scope;
    scope.Enter(collection->lock);
    collection->ids.Append(id);
    scope.Leave();
}
}   // namespace f4m_140f43cb0

// @f4 0x140f43e60
namespace f4m_140f43e60 {
// src: PC_PDB_2019 0x140f43e60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, member; the size, 0x28)
class HeldStateHandler
{
public:
    virtual ~HeldStateHandler();

    uint8_t unknown008[0x18];
    bool bHeldStateActive;
    uint8_t unknown021[0x7];
};

// src: PDB 1.10.155 (base)
struct SprintHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (base)
struct AttackBlockHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (base)
struct RunHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x260)
class PlayerControls
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x1F0];
    SprintHandler* pSprintHandler;
    uint8_t unknown1f8[0x28];
    AttackBlockHandler* pAttackHandler;
    RunHandler* pRunHandler;
    uint8_t unknown230[0x30];
};

// Saves whether the sprint, attack and run inputs are held. The metadata argument is unused by these writes and the
// game's code shows no value for it: written 0.
void PlayerControls::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    bool bflag = pSprintHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
    bflag = pAttackHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
    bflag = pRunHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
}
}   // namespace f4m_140f43e60

// @f4 0x140f43f30
namespace f4m_140f43f30 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
class DispatchInterface140f43f30_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140f43f30_5d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140f43f30_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_140f435a0(uint64_t);

uint64_t FUN_140f43f30(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    FUN_140d06e20(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1f0);
    const uint8_t value3 = outputValue1;
    reinterpret_cast<DispatchInterface140f43f30_35*>(value2)->Invoke(static_cast<uint32_t>(value3));
    FUN_140d06e20(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x220);
    const uint8_t value8 = outputValue1;
    reinterpret_cast<DispatchInterface140f43f30_5d*>(value7)->Invoke(static_cast<uint32_t>(value8));
    FUN_140d06e20(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg1 + 0x228);
    const uint8_t value13 = outputValue1;
    reinterpret_cast<DispatchInterface140f43f30_85*>(value12)->Invoke(static_cast<uint32_t>(value13));
    const uint64_t callResult7 = FUN_140f435a0(arg1);
    return callResult7;
}
}   // namespace f4m_140f43f30

// @f4 0x140f43fe0
namespace f4m_140f43fe0 {
// FUN_140f43fe0: sets a bool flag at far offset 0x8c.
// src: reasoned â€” immediate byte store to an unknown owner (Q4).
void FUN_140f43fe0(void* self) { *(bool*)((char*)self + 0x8c) = true; }
}   // namespace f4m_140f43fe0

// @f4 0x140f43ff0
namespace f4m_140f43ff0 {
struct Object;
class Type1_1f0;
class Type2_220;
class Type3_228;

struct Object
{
	char pad00[0x1f0];
	Type1_1f0* p1f0;
	char pad1f8[0x28];
	Type2_220* p220;
	Type3_228* p228;
};

class Type1_1f0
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
	virtual void V11(unsigned int);
};

class Type2_220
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
	virtual void V11(unsigned int);
};

class Type3_228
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
	virtual void V11(unsigned int);
};



void FUN_140f43ff0(Object* apThis)
{
	apThis->p1f0->V11(0);
	apThis->p220->V11(0);
	apThis->p228->V11(0);
}
}   // namespace f4m_140f43ff0
