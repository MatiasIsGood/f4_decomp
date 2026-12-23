// src/f4staging/f4blk_141160000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <cstring>
#include "BSTArray.h"

// @f4 0x14116d020
namespace f4m_14116d020 {
extern "C" {
    void FUN_1410c50d0(void* param);
    void FUN_14108bbf0(void* param1, void* param2);
}

struct TargetObject {
    void* vtable;
    void* unk_field_8;
};

void FUN_14116d020(TargetObject* self, void* param_rdx) {
    void* param_rdi = param_rdx;
    TargetObject* param_rbx = self;

    FUN_1410c50d0(self);

    void* arg_rdx = param_rbx->unk_field_8;
    FUN_14108bbf0(param_rdi, arg_rdx);
}
}   // namespace f4m_14116d020

// @f4 0x14116d060
namespace f4m_14116d060 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_14108b190(LoadSource* a_source);

class LoadedObject_14116d060;

void FUN_1410c50e0(LoadedObject_14116d060* a_object, LoadSource* a_source);

// Loads the first part through FUN_1410c50e0, then the object pointer at +0x8 from the source.
class LoadedObject_14116d060
{
public:
	void FUN_14116d060(LoadSource* a_source);

	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
};

void LoadedObject_14116d060::FUN_14116d060(LoadSource* a_source)
{
	FUN_1410c50e0(this, a_source);
	m_object = FUN_14108b190(a_source);
}
}   // namespace f4m_14116d060

// @f4 0x14116d260
namespace f4m_14116d260 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_14116d260(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116d260

// @f4 0x14116d3c0
namespace f4m_14116d3c0 {
// Forward declarations (not in shared headers yet, flagged Q5)
struct BGSSaveGameBuffer;
struct CombatAimController;

// Callees
void FUN_140d0a110(BGSSaveGameBuffer* apBuffer, unsigned int auiNewSize); // BGSSaveGameBuffer::ExpandBuffer
extern "C" void FUN_14108bbf0(void* apSaveBuffer, unsigned __int64 aObject); // CombatObjectT<...>::Save

// BGSSaveGameBuffer layout (offsets from disassembly)
struct BGSSaveGameBuffer
{
    char pad_0[8];                 // +0x00
    void* pBuffer;                 // +0x08
    unsigned int iBufferSize;      // +0x10
    unsigned int iBufferPosition;  // +0x14
};

// CombatBehaviorFaceAngle layout (from PDB 1.10.155)
struct CombatBehaviorFaceAngle
{
    CombatAimController* spAimController; // 0x00
    float fAngle;                          // 0x08
};

// CombatBehaviorFaceAngle::SaveGame  // src: PDB 1.10.155
void FUN_14116d3c0(CombatBehaviorFaceAngle* aThis, BGSSaveGameBuffer* apSaveGameBuffer)
{
    float fAngle = aThis->fAngle;
    unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 4;

    if (newPosition > apSaveGameBuffer->iBufferSize)
    {
        FUN_140d0a110(apSaveGameBuffer, newPosition);
    }

    *(float*)((char*)apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = fAngle;
    apSaveGameBuffer->iBufferPosition = newPosition;
    FUN_14108bbf0(apSaveGameBuffer, (unsigned __int64)aThis->spAimController);
}
}   // namespace f4m_14116d3c0

// @f4 0x14116d430
namespace f4m_14116d430 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

void FUN_140d06e20(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
NiRefObject* FUN_14108b190(LoadSource* a_source);

// Loads a four-byte value at +0x8, then the object pointer at +0x0 from the source.
class LoadedObject_14116d430
{
public:
	void FUN_14116d430(LoadSource* a_source);

	NiPointer<NiRefObject> m_object;  // 00
	int                    m_value;   // 08
};

void LoadedObject_14116d430::FUN_14116d430(LoadSource* a_source)
{
	FUN_140d06e20(a_source, &m_value, 4, 4);
	m_object = FUN_14108b190(a_source);
}
}   // namespace f4m_14116d430

// @f4 0x14116d4a0
namespace f4m_14116d4a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct ProcessLists
{
    uint8_t unk00[0x68];
    void* unk68;

    void* GetOwner() const { return unk68; }
};

struct ThreadData
{
    uint8_t unk000[0x158];
    ProcessLists* unk158;
};

extern __declspec(thread) ThreadData* DAT_146a8c8f0;

struct PackedArg
{
    uint16_t first;
    uint16_t second;

    PackedArg() : first(0), second(0) {}
};

class PackageObject
{
public:
    virtual ~PackageObject();
    virtual void DeleteThis();

    long refCount;

    PackageObject* FUN_140ff4bc0(void* owner, uint32_t value, PackedArg target);
};

template <class T>
class NiPointer
{
public:
    T* object;

    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

inline void* PoolAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct PackageHolder
{
    NiPointer<PackageObject> package;

    PackageHolder* FUN_14116d4a0(uint32_t value);
};

PackageHolder* PackageHolder::FUN_14116d4a0(uint32_t value)
{
    package.object = 0;
    void* memory = PoolAllocate(0x40);
    PackageObject* created = 0;
    if (memory)
        created = static_cast<PackageObject*>(memory)->FUN_140ff4bc0(DAT_146a8c8f0->unk158->GetOwner(), value, PackedArg());
    package = created;
    return this;
}
}   // namespace f4m_14116d4a0

// @f4 0x14116d5b0
namespace f4m_14116d5b0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct ObjectHolder
{
    RefCounted* object;
};

RefCounted* FUN_14108b190(void* source);

void FUN_14116d5b0(ObjectHolder* holder, void* source)
{
    RefCounted* newObject = FUN_14108b190(source);
    RefCounted* oldObject = holder->object;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->refCount);
    holder->object = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown008();
    }
}
}   // namespace f4m_14116d5b0

// @f4 0x14116d600
namespace f4m_14116d600 {
unsigned __int64* FUN_14116d600(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_14116d600

// @f4 0x14116d610
namespace f4m_14116d610 {
class CombatBlackboardFlag
{
public:
    uint64_t sName;
    uint32_t uiFlag;
};

class CombatBlackboard
{
public:
    uint8_t pad00[0x48];
    uint32_t uiFlags;
};

class CombatGroup
{
public:
    uint8_t pad00[0x58];
    CombatBlackboard* pBlackboard;
};

class CombatController
{
public:
    uint8_t pad00[0x68];
    CombatGroup* pCombatGroup;
};

class CombatBehaviorThread
{
public:
    void Descend(uint32_t auiChild);

    uint8_t pad00[0x158];
    CombatController* pCombatController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorBranch
{
};

class CombatBehaviorEnableBlackboardFlag : public CombatBehaviorBranch
{
public:
    void Enter();
    const CombatBlackboardFlag* pFlag;
};

// Sets or clears a blackboard flag.
inline void SetBlackboardFlag(const CombatBlackboardFlag& kFlag, CombatBlackboard* pBlackboard, bool abValue)
{
    if (abValue)
        pBlackboard->uiFlags |= kFlag.uiFlag;
    else
        pBlackboard->uiFlags &= ~kFlag.uiFlag;
}

// src: PC_PDB_2019 0x14116d610
void CombatBehaviorEnableBlackboardFlag::Enter()
{
    SetBlackboardFlag(*pFlag, DAT_146a8c8f0->pCombatController->pCombatGroup->pBlackboard, true);
    DAT_146a8c8f0->Descend(0);
}
}   // namespace f4m_14116d610

// @f4 0x14116d660
namespace f4m_14116d660 {
extern __declspec(thread) uint64_t DAT_146a8c8f0;

void FUN_14116d660(uint64_t arg1)
{
    const uint64_t value251 = DAT_146a8c8f0;
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(value251 + 0x158);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value291 + 0x68);
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value401 + 0x8);
    const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value361 + 0x58);
    *reinterpret_cast<uint32_t*>(value461 + 0x48) = (*reinterpret_cast<const uint32_t*>(value461 + 0x48) & (~value431));
}
}   // namespace f4m_14116d660

// @f4 0x14116d6a0
namespace f4m_14116d6a0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const unsigned int* source, unsigned int size, unsigned int elementCount = 1)
    {
        if (size != sizeof(*source)) {
            SaveDataEndian(source, size, sizeof(*source), elementCount);
            return;
        }
        const unsigned int value = *source;
        const unsigned int end = position + size;
        if (end > capacity)
            ExpandBuffer(end);
        std::memcpy(buffer + position, &value, sizeof(value));
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class CombatBlackboardFlag {
public:
    unsigned int GetMask() const { return mask; }

private:
    const char* name;
    unsigned int mask;
};

class CombatBehaviorEnableBlackboardFlag {
public:
    void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    const CombatBlackboardFlag* flag;
};

// src: PC_PDB_2019 0x14116d6a0
void CombatBehaviorEnableBlackboardFlag::SaveGame(BGSSaveFormBuffer* buffer) const
{
    const unsigned int mask = flag->GetMask();
    buffer->SaveData(&mask, sizeof(mask));
}
}   // namespace f4m_14116d6a0

// @f4 0x14116d700
namespace f4m_14116d700 {
extern "C" void FUN_140d06e20(void* self, uint32_t* out, uint32_t a, uint32_t b);
extern "C" void* FUN_14088d9d0();
extern "C" void* FUN_141001c10(void* self, uint32_t value);

extern "C" void FUN_14116d700(void** out, void* self)
{
    uint32_t value = 0;
    FUN_140d06e20(self, &value, 4, 4);
    void* obj = FUN_14088d9d0();
    *out = FUN_141001c10(obj, value);
}
}   // namespace f4m_14116d700

// @f4 0x14116d750
namespace f4m_14116d750 {
extern __declspec(thread) int64_t DAT_146a8c8f0;

uint64_t FUN_14116d750(uint64_t argument1,int64_t argument2,char argument3)

{
  uint32_t *destination1;
  int64_t value2;
  value2 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)
               (DAT_146a8c8f0 + 0x158) + 0x68) + 0x58);
  if (argument3 != '\0') {
    destination1 = (uint32_t *)(value2 + 0x48);
    *destination1 = *destination1 | *(uint32_t *)(argument2 + 8);
    return argument1;
  }
  destination1 = (uint32_t *)(value2 + 0x48);
  *destination1 = *destination1 & ~*(uint32_t *)(argument2 + 8);
  return argument1;
}
}   // namespace f4m_14116d750

// @f4 0x14116d7a0
namespace f4m_14116d7a0 {
extern void FUN_141173dd0(void* p);
extern void FUN_141173d50(void* p);
extern char DAT_1437dff54;

struct F4Holder80 {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    void* vtbl20;
    int unk28;
    int unk2c;
    void* unk30;
    void* unk38;
    float unk40;
    float unk44;
    int unk48;

    F4Holder80* FUN_14116d7a0();
};

F4Holder80* F4Holder80::FUN_14116d7a0()
{
    FUN_141173dd0(reinterpret_cast<char*>(this) + 1);
    FUN_141173d50(reinterpret_cast<char*>(this) + 2);
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk30 = nullptr;
    unk38 = nullptr;
    vtbl20 = &DAT_1437dff54;
    float* r = &unk40;
    r[0] = -3.402823466e+38f; r[1] = -3.402823466e+38f;
    unk48 = 0;
    return this;
}
}   // namespace f4m_14116d7a0

// @f4 0x14116d8f0
namespace f4m_14116d8f0 {
class Actor;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern "C" const float DAT_145ac7a08;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int GetHashValue() const { return handle; }

private:
    unsigned int handle;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class AITimeStamp {
public:
    explicit AITimeStamp(float value) : time(value) {}

private:
    float time;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned char tableState[0x20];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* storage, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.GetHashValue(), 0);
        const unsigned int keyHash = hash;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, keyHash, key, value, previousValue)) {
            Rehash();
        }
    }

private:
    void Rehash();
};

typedef BSTScatterTableEntry<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage> UnreachableTargetEntry;
typedef BSTScatterTableTraits<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<UnreachableTargetEntry>, 8> UnreachableTargetTraits;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
    unsigned int GetSize() const { return size; }
};

class CombatUnreachableTarget {
public:
    ActorHandle GetHandle() const { return handle; }

private:
    ActorHandle handle;
    unsigned char locationAndDistance[0x24];
};

class CombatState {
public:
    BSTArray<CombatUnreachableTarget> unreachableTargets;
};

class CombatController {
public:
    unsigned char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController {
public:
    unsigned char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    unsigned char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorCheckUnreachableTarget {
public:
    void Enter();

private:
    unsigned char behaviorState[0x10];
    BSTScatterTableBase<UnreachableTargetTraits> UnreachableTargetMap;
};

// src: PC_PDB_2019 0x14116d8f0
void CombatBehaviorCheckUnreachableTarget::Enter()
{
    const CombatState* state = DAT_146a8c8f0->behaviorController->combatController->state;
    for (unsigned int index = 0; index < state->unreachableTargets.GetSize(); ++index) {
        const ActorHandle handle = state->unreachableTargets[index].GetHandle();
        const AITimeStamp stamp(DAT_145ac7a08);
        UnreachableTargetMap.SetAt(handle, stamp);
    }
}
}   // namespace f4m_14116d8f0
