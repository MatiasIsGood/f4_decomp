// src/f4staging/f4blk_141c50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141c55020
namespace f4m_141c55020 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiExtraData {
public:
    virtual ~NiExtraData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual bool IsEqual(NiExtraData* other);
};

// src: RTTI (.?AVNiExtraDataController@@); fields from this function, names from the modding community (Gamebryo)
class NiExtraDataController {
public:
    virtual ~NiExtraDataController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    const char* extraDataName;  // 50 (BSFixedString)
    NiExtraData* extraData;     // 58
};

bool FUN_141c1f950(NiExtraDataController* controller, NiExtraDataController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiExtraDataController) and RTTI. Equal when the
// base is equal, both or neither hold extra data (and held data is equal), and both name the same extra data.
bool IsEqual(NiExtraDataController* controller, NiExtraDataController* other)
{
    if (!FUN_141c1f950(controller, other)) {
        return false;
    }
    if ((controller->extraData && !other->extraData) || (!controller->extraData && other->extraData)) {
        return false;
    }
    if (controller->extraData && other->extraData && !controller->extraData->IsEqual(other->extraData)) {
        return false;
    }
    if (other->extraDataName != controller->extraDataName) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c55020

// @f4 0x141c55110
namespace f4m_141c55110 {
uint64_t FUN_141ba69f0(uint64_t, uint64_t);
uint64_t FUN_141b97a10(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c55110_73 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141c55110_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint8_t unknown0[56];
    uint64_t field38;
    uint8_t unknown40[24];
    uint64_t field58;
};

uint64_t FUN_141c55110(ObservedLayout1* typed1, uint64_t arg2)
{
    const uint64_t value181 = typed1->field58;
    if (!(value181 == 0)) {
        typed1->field58 = 0;
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
        if (!(atomicValue381 != 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value181);
            reinterpret_cast<DispatchInterface141c55110_2f*>(value181)->Invoke();
        }
    }
    const uint64_t callResult561 = FUN_141ba69f0(reinterpret_cast<uintptr_t>(typed1), arg2);
    const uint64_t value611 = typed1->field38;
    if (value611 == 0) {
        return callResult561;
    } else {
        const uint64_t callResult741 = FUN_141b97a10(value611, reinterpret_cast<uintptr_t>(typed1) + 0x50);
        const uint64_t value791 = typed1->field58;
        if (value791 == callResult741) {
            return callResult741;
        } else {
            if (!(callResult741 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult741)->value);
            }
            typed1->field58 = callResult741;
            if (value791 == 0) {
                return callResult741;
            } else {
                const uint32_t atomicValue1061 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value791)->value));
                if (atomicValue1061 != 0) {
                    return callResult741;
                } else {
                    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(value791);
                    const uint64_t callResult1151 = reinterpret_cast<DispatchInterface141c55110_73*>(value791)->Invoke();
                    return callResult1151;
                }
            }
        }
    }
}
}   // namespace f4m_141c55110

// @f4 0x141c551a0
namespace f4m_141c551a0 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_refCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_refCount;
};

class NiObject : public NiRefObject
{
};

class NiExtraData : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_object; }

    NiPointer& operator=(T* object)
    {
        T* previous = m_object;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_object = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_object;
};

class NiCloneMap
{
public:
    bool GetAt(NiObject* const& key, NiObject*& object) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* entry = FindEntry(hash, key);
        if (!entry)
            return false;
        object = entry->value;
        return true;
    }

private:
    struct Entry
    {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    const Entry* FindEntry(unsigned int hash, NiObject* const& key) const
    {
        const Entry* found = nullptr;
        if (m_entries) {
            const Entry* entry = &m_entries[(m_capacity - 1) & static_cast<size_t>(hash)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return found;
    }

    unsigned char m_policyState[12];
    unsigned int m_capacity;
    unsigned int m_freeCount;
    unsigned int m_lastFree;
    const Entry* m_sentinel;
    void* m_allocatorState;
    Entry* m_entries;
};

class NiCloningProcess
{
public:
    NiCloneMap m_kCloneMap;
};

class NiObjectNET;
class NiTimeController : public NiObject
{
protected:
    unsigned short m_flags;
    float m_frequency, m_phase, m_lowKeyTime, m_highKeyTime;
    float m_startTime, m_lastTime, m_weightedLastTime, m_scaledTime;
    NiObjectNET* m_target;
    NiTimeController* m_next;
};

class NiInterpController : public NiTimeController
{
};

class NiInterpolator;
class NiSingleInterpController : public NiInterpController
{
public:
    virtual void ProcessClone(NiCloningProcess& cloning);

protected:
    NiInterpolator* m_interpolator;
};

struct BSStringPoolEntry;
class NiExtraDataController : public NiSingleInterpController
{
public:
    virtual void ProcessClone(NiCloningProcess& cloning);

private:
    BSStringPoolEntry* m_extraDataName;
    NiPointer<NiExtraData> m_extraData;
};

// src: PC_PDB_2019 0x141c551a0
void NiExtraDataController::ProcessClone(NiCloningProcess& cloning)
{
    NiSingleInterpController::ProcessClone(cloning);

    NiObject* clonedObject;
    cloning.m_kCloneMap.GetAt(this, clonedObject);
    NiExtraDataController* clone = static_cast<NiExtraDataController*>(clonedObject);

    if (m_target && clone->m_target) {
        NiObject* clonedExtraData;
        cloning.m_kCloneMap.GetAt(m_extraData, clonedExtraData);
        clone->m_extraData = static_cast<NiExtraData*>(clonedExtraData);
    }
}
}   // namespace f4m_141c551a0

// @f4 0x141c552e0
namespace f4m_141c552e0 {
struct NiExtraData
{
    virtual ~NiExtraData();
    virtual void DeleteThis();

    long references;
};

struct NiObjectNET;
struct NiInterpolator;
struct NiFixedString
{
    const char* text;
};

struct NiTimeController
{
    void* vtable;
    long references;
    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    bool updateScaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

struct NiFloatExtraDataController : NiTimeController
{
    NiInterpolator* interpolator;
    NiFixedString extraDataName;
    NiExtraData* extraData;

    void FUN_141c552e0(NiObjectNET* object);
};

void FUN_141b94e70(NiTimeController* controller, NiObjectNET* object);
NiExtraData* FUN_141b97a10(NiObjectNET* object, const NiFixedString* name);

void NiFloatExtraDataController::FUN_141c552e0(NiObjectNET* object)
{
    FUN_141b94e70(this, object);
    if (target)
    {
        NiExtraData* replacement = FUN_141b97a10(target, &extraDataName);
        NiExtraData* previous = extraData;
        if (previous != replacement)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            extraData = replacement;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
            {
                previous->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_141c552e0

// @f4 0x141c55340
namespace f4m_141c55340 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void* FUN_141b41fe0(void*);

void FUN_141c55340(Object* apArg1)
{
    FUN_141b41fe0(&apArg1->m50);
}
}   // namespace f4m_141c55340

// @f4 0x141c55350
namespace f4m_141c55350 {
extern const unsigned char DAT_142e24fb8[];

struct BSStringPoolEntry;
struct BSFixedString
{
    BSStringPoolEntry* pData;
};

void FUN_141c1fb10(void* p);
void FUN_141b41ca0(BSFixedString* p);
void FUN_141b41ed0(BSFixedString* p, const BSFixedString* src);

// NiExtraDataController  // src: PDB 1.10.155
struct NiExtraDataController
{
    const unsigned char* vftable;    // 0x00
    char pad08[0x48];                // 0x08..0x50
    BSFixedString m_kExtraDataName;  // 0x50
    void* m_spExtraData;             // 0x58
};

// NiExtraDataController::NiExtraDataController  // src: PDB 1.10.155
NiExtraDataController* FUN_141c55350(NiExtraDataController* self, const BSFixedString* name)
{
    FUN_141c1fb10(self);
    self->vftable = DAT_142e24fb8;
    FUN_141b41ca0(&self->m_kExtraDataName);
    self->m_spExtraData = nullptr;
    FUN_141b41ed0(&self->m_kExtraDataName, name);
    return self;
}
}   // namespace f4m_141c55350

// @f4 0x141c553b0
namespace f4m_141c553b0 {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
	unsigned __int64 u58;
};
void FUN_141c1fb10(Object* apThis);
extern void* DAT_142e24fb8[];
void FUN_141b41ca0(void* apThis);

Object* FUN_141c553b0(Object* apThis)
{
	FUN_141c1fb10(apThis);
	apThis->pVtable = DAT_142e24fb8;
	FUN_141b41ca0(&apThis->k50);
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141c553b0

// @f4 0x141c553f0
namespace f4m_141c553f0 {
namespace BSStringPool { struct Entry; }

// src: PC_PDB_2019 (layout)
class BSFixedString {
public:
    // src: BSFixedString::operator!
    bool FUN_141b42010() const;
    bool operator!() const { return FUN_141b42010(); }
    bool operator==(const BSFixedString& right) const { return pData == right.pData; }

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock {
public:
    // src: BSReadWriteLock::LockForRead
    void FUN_141b10930();
    // src: BSReadWriteLock::UnlockRead
    void FUN_141b10bf0();

    uint32_t uiWriterThread;
    int32_t uiLock;
};

// Holds a read-write lock for reading while in scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->FUN_141b10bf0();
    }
    BSReadWriteLock* pLock;
};

// Run-time type info: a class name and its base class's info.
class NiRTTI {
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// NiObjectNET::ms_RTTI
extern const NiRTTI DAT_145c08ea8;

class NiExtraData {
public:
    // src: NiExtraData::GetName
    const BSFixedString& FUN_141b966b0() const;
};

// The extra data of an object: an array and its size, guarded by a read-write lock.
class NiExtraDataContainer {
public:
    NiExtraData** ppData;
    uint8_t unk08[8];
    unsigned int uiSize;           // 10
    uint8_t pad14[4];
    BSReadWriteLock kLock;         // 18
};

// src: PC_PDB_2019 (layout, 0x28 bytes)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void Unk01();
    virtual const NiRTTI* GetRTTI() const;

    unsigned int GetExtraDataSize() const
    {
        NiExtraDataContainer* container = pExtra;
        if (!container)
            return 0;
        BSAutoReadLock lock(&container->kLock);
        return container->uiSize;
    }
    NiExtraData* GetExtraDataAt(unsigned short index) const
    {
        NiExtraDataContainer* container = pExtra;
        if (container) {
            BSAutoReadLock lock(&container->kLock);
            return container->ppData[index];
        }
        return 0;
    }

    uint8_t unk08[8];
    BSFixedString m_kName;           // 10
    void* m_spControllers;           // 18
    NiExtraDataContainer* pExtra;    // 20
};

inline bool IsKindOfNiObjectNET(const NiObjectNET* object)
{
    if (!object)
        return false;
    for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->m_pkBaseRTTI) {
        if (rtti == &DAT_145c08ea8)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 (layout, 0x60 bytes)
class NiExtraDataController {
public:
    bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;

    uint8_t unk00[0x50];
    BSFixedString m_kExtraDataName;   // 50
    void* m_spExtraData;              // 58
};

// The target fits when it is an NiObjectNET that carries extra data with this controller's name.
// src: PC_PDB_2019 0x141c553f0
bool NiExtraDataController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!IsKindOfNiObjectNET(pkTarget) || !m_kExtraDataName)
        return false;
    for (unsigned short i = 0; i < (unsigned short)pkTarget->GetExtraDataSize(); ++i) {
        if (pkTarget->GetExtraDataAt(i)->FUN_141b966b0() == m_kExtraDataName)
            return true;
    }
    return false;
}
}   // namespace f4m_141c553f0

// @f4 0x141c55510
namespace f4m_141c55510 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c55510(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c55510

// @f4 0x141c55550
namespace f4m_141c55550 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    Object3* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e24fb8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_141ba6950(void*);

void* FUN_141c55550(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e24fb8;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    FUN_141b41e60(&apArg1->m50);
    if (apArg1->m48 != 0)
    {
        Object3* value4 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value4->vf1();
        }
    }
    FUN_141ba6950(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c55550

// @f4 0x141c555f0
namespace f4m_141c555f0 {
struct RefCountedObject;

void* FUN_141b97a10(void* owner, void* key);

struct RefCountedObject {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct Holder {
    uint8_t unk00[0x38];
    void* owner;
    uint8_t unk40[0x10];
    void* key;
    RefCountedObject* object;
};

void FUN_141c555f0(Holder* holder)
{
    RefCountedObject* found = (RefCountedObject*)FUN_141b97a10(holder->owner, &holder->key);
    RefCountedObject* previous = holder->object;

    if (previous != found)
    {
        if (found != 0)
            _InterlockedIncrement(&found->refCount);

        holder->object = found;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
}
}   // namespace f4m_141c555f0

// @f4 0x141c55640
namespace f4m_141c55640 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bce8;

class NiExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiExtraDataController::GetRTTI() const
{
    return &DAT_145c0bce8;
}
}   // namespace f4m_141c55640

// @f4 0x141c55650
namespace f4m_141c55650 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_141b41ed0(void*);

void FUN_141c55650(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m50);
}
}   // namespace f4m_141c55650

// @f4 0x141c55660
namespace f4m_141c55660 {
void FUN_141c1f7e0();

void FUN_141c55660(void)
{
    FUN_141c1f7e0();
    return;
}
}   // namespace f4m_141c55660

// @f4 0x141c55670
namespace f4m_141c55670 {
void FUN_141c1f850();

void FUN_141c55670(void)
{
    FUN_141c1f850();
    return;
}
}   // namespace f4m_141c55670

// @f4 0x141c55680
namespace f4m_141c55680 {
void FUN_141c1f8b0();

void FUN_141c55680(void)
{
    FUN_141c1f8b0();
    return;
}
}   // namespace f4m_141c55680

// @f4 0x141c55690
namespace f4m_141c55690 {
void FUN_141c1f8c0();

void FUN_141c55690(void)
{
    FUN_141c1f8c0();
    return;
}
}   // namespace f4m_141c55690

// @f4 0x141c556a0
namespace f4m_141c556a0 {
class NiObject;

// src: PC_PDB_2019 0x141c1f950
class NiSingleInterpController
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class NiBoolInterpController : public NiSingleInterpController
{
public:
    virtual bool IsEqual(NiObject* pkObject) override;
};

// The symbol map labels the forwarding destination as SaveBinary.
extern bool FUN_141c1f910(NiSingleInterpController* controller, NiObject* pkObject);

// src: PC_PDB_2019 0x141c556a0
bool NiBoolInterpController::IsEqual(NiObject* pkObject)
{
    return FUN_141c1f910(this, pkObject);
}
}   // namespace f4m_141c556a0

// @f4 0x141c556b0
namespace f4m_141c556b0 {
void FUN_141c1f950();

void FUN_141c556b0(void)
{
    FUN_141c1f950();
    return;
}
}   // namespace f4m_141c556b0

// @f4 0x141c55730
namespace f4m_141c55730 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t DAT_145c0b928[];
void FUN_141c342f0(uint64_t, uint64_t);

void FUN_141c55730(int64_t *argument1,int64_t *argument2)

{
  bool value1;
  int64_t value2;
  int64_t *value3;
  uint8_t auStackX_8 [8];
  
  if (argument2 == (int64_t *)0x0) {
    value3 = (int64_t *)0x0;
  }
  else {
    for (value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2)); value2 != 0;
        value2 = *(int64_t *)(value2 + 8)) {
      if (value2 == reinterpret_cast<uintptr_t>(DAT_145c0b928)) {
        value1 = true;
        goto finish;
      }
    }
    value1 = false;
finish:
    value3 = (int64_t *)0x0;
    if (value1) {
      value3 = argument2;
    }
  }
  (*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x200)))((uint64_t)(argument1), (uint64_t)(auStackX_8));
  FUN_141c342f0((uint64_t)(value3),(uint64_t)(auStackX_8[0]));
  return;
}
}   // namespace f4m_141c55730

// @f4 0x141c557c0
namespace f4m_141c557c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);
void* FUN_141b0efd0(MemoryManager* pool, int size, int flags, int reserved);
void FUN_141c31560(void* slot, uint8_t flag, float value, uint8_t extra);

void FUN_141c557c0(void* object, uint32_t index, uint8_t flag, void* context, float value, uint8_t extra)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* slot = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, 0);
    if (slot != NULL)
        FUN_141c31560(slot, flag, value, extra);
}
}   // namespace f4m_141c557c0

// @f4 0x141c55830
namespace f4m_141c55830 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141c1fb10(ConstructedObject* object);

extern const char DAT_142e251e8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141c55830(ConstructedObject* object)
{
    FUN_141c1fb10(object);
    object->vtable = &DAT_142e251e8;
    return object;
}
}   // namespace f4m_141c55830

// @f4 0x141c55860
namespace f4m_141c55860 {
// FUN_141c55860: calls virtual function 46 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c55860 {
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
    virtual void Unk2E();  // 170
};

struct Object_141c55860 {
    uint64_t unk00;  // 00

    void FUN_141c55860(Inner_141c55860* a_object);
};

void Object_141c55860::FUN_141c55860(Inner_141c55860* a_object)
{
    a_object->Unk2E();
}
}   // namespace f4m_141c55860

// @f4 0x141c55870
namespace f4m_141c55870 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiInterpController;

void FUN_141ba6950(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiBoolInterpControllerMemberRef {
public:
    virtual ~NiBoolInterpControllerMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiBoolInterpController@@); the reference it holds at +0x48
struct NiBoolInterpControllerDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiBoolInterpControllerMemberRef* member;  // 48
};

// src: RTTI (slot 0 of NiBoolInterpController's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x48 (an NiPointer), runs NiInterpController's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiBoolInterpControllerDtorView* object, unsigned int flags)
{
    NiBoolInterpControllerMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141ba6950(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c55870

// @f4 0x141c558e0
namespace f4m_141c558e0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bcf8;

class NiBoolInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolInterpController::GetRTTI() const
{
    return &DAT_145c0bcf8;
}
}   // namespace f4m_141c558e0

// @f4 0x141c558f0
namespace f4m_141c558f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    Object3* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    Object4* m20; // +0x20
    Object6* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


Object5* FUN_141b94c30(void*, void*);
void* FUN_141c2bcc0(void*, void*, void*);

void FUN_141c558f0(Object* apArg1, Object2* apArg2, void* apArg3)
{
    FUN_141c2bcc0(apArg1, apArg2, apArg3);
    apArg2->m1c = apArg1->m1c;
    (&apArg2->m18)[0] = apArg1->m18;
    if ((void*)apArg2->m20 != (void*)apArg1->m20)
    {
        void* value4 = apArg1->m20;
        Object4* value5 = apArg2->m20;
        if (apArg1->m20 != 0)
        {
            void* value2 = apArg1->m20;
            void* value3 = apArg2->m20;
            _InterlockedIncrement((long*)&apArg1->m20->m8);
            value4 = value2;
            value5 = (Object4*)value3;
        }
        apArg2->m20 = (Object4*)value4;
        if (value5 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value5->m8);
            if (count0 == 0)
            {
                value5->vf1();
            }
        }
    }
    if (apArg1->m28 != 0)
    {
        Object5* result3 = (Object5*)(FUN_141b94c30(apArg1->m28, apArg3));
        if ((void*)apArg2->m28 != (void*)result3)
        {
            Object6* value9 = apArg2->m28;
            if (result3 != 0)
            {
                void* value8 = apArg2->m28;
                _InterlockedIncrement((long*)&result3->m8);
                value9 = (Object6*)value8;
            }
            apArg2->m28 = (Object6*)result3;
            if (value9 != 0)
            {
                if (_InterlockedDecrement((long*)&value9->m8) == 0)
                {
                    value9->vf1();
                }
            }
        }
    }
}
}   // namespace f4m_141c558f0

// @f4 0x141c559a0
namespace f4m_141c559a0 {
// src: PC_PDB_2019 0x141c559a0 (declaration types; members are read and written at byte offsets)

bool FUN_141c2bcd0(uint8_t*, uint8_t*);
uint8_t* FUN_141bba130(uint8_t*);

void FUN_141c559a0(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint8_t* r6;
    uint64_t t7;
    int32_t r8;
    uint8_t* r9;
    uint64_t t10;
    int32_t r11;
    FUN_141c2bcd0(self, a1);
    t0 = *(uint64_t*)(a1 + 0x398);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (self + 0x18), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    t3 = *(uint64_t*)(a1 + 0x398);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x28))(t3, (self + 0x1c), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + r5);
    r6 = FUN_141bba130(a1);
    t7 = *(uint64_t*)(self + 0x20);
    if ((t7 != (uint64_t)r6)) {
        if (((uint64_t)r6 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r6 + 0x8));
            v0 = r6;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self + 0x20) = (uint64_t)v0;
        if ((t7 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    r9 = FUN_141bba130(a1);
    t10 = *(uint64_t*)(self + 0x28);
    if ((t10 != (uint64_t)r9)) {
        if (((uint64_t)r9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r9 + 0x8));
            v1 = r9;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x28) = (uint64_t)v1;
        if ((t10 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
}
}   // namespace f4m_141c559a0

// @f4 0x141c55a70
namespace f4m_141c55a70 {
void FUN_141c2bce0();

void FUN_141c55a70(void)
{
    FUN_141c2bce0();
    return;
}
}   // namespace f4m_141c55a70

// @f4 0x141c55a80
namespace f4m_141c55a80 {
struct Object;
class Type1_20;
class Type2_28;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
	Type2_28* p28;
};

class Type1_20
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
	virtual void V29(unsigned __int64);
};

class Type2_28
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
	virtual void V29(unsigned __int64);
};

unsigned char FUN_141c2bcf0();

unsigned char FUN_141c55a80(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_141c2bcf0();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	Type1_20* v0 = apThis->p20;
	if (v0)
	{
	v0->V29(auiArg1);
	}
	Type2_28* v1 = apThis->p28;
	if (v1)
	{
	v1->V29(auiArg1);
	}
	return 1;
}
}   // namespace f4m_141c55a80

// @f4 0x141c55af0
namespace f4m_141c55af0 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class SplineBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: Gamebryo (NiStream: slot 11 saves an object's link ID; its input stream at +0x398, output stream at +0x3A0)
class SplineStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SaveLinkID(const void* object);   // slot 11

    uint8_t unk008[0x390];
    SplineBinaryStream* input;    // 398
    SplineBinaryStream* output;   // 3A0
};

// src: modding community (NiStreamSaveBinary, inlined)
template <class T>
inline void SplineSaveBinary(SplineStream& stream, const T& value)
{
    SplineBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBSplineInterpolator@@); the fields this function streams
struct NiBSplineInterpolatorStreamView {
    uint8_t unk00[0x18];
    float startTime;      // 18
    float endTime;        // 1C
    void* splineData;     // 20
    void* basisData;      // 28
};

void FUN_141c2bd00(NiBSplineInterpolatorStreamView* interpolator, SplineStream& stream);  // NiInterpolator::SaveBinary

// src: RTTI (slot 30 of NiBSplineInterpolator's vtable) and Gamebryo (NiBSplineInterpolator::SaveBinary): the base
// interpolator, the start and end times, then the links to the spline data and the basis data.
void SaveBinary(NiBSplineInterpolatorStreamView* interpolator, SplineStream& stream)
{
    FUN_141c2bd00(interpolator, stream);
    SplineSaveBinary(stream, interpolator->startTime);
    SplineSaveBinary(stream, interpolator->endTime);
    stream.SaveLinkID(interpolator->splineData);
    stream.SaveLinkID(interpolator->basisData);
}
}   // namespace f4m_141c55af0

// @f4 0x141c55c40
namespace f4m_141c55c40 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiObject_Stub
{
public:
    virtual ~NiObject_Stub();
    char pad[8];
};

struct NiRefObj
{
    virtual ~NiRefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
struct NiPtr
{
    T* p;
    NiPtr() throw() : p(0) {}
    ~NiPtr() throw()
    {
        T* object = p;
        if (object && AtomicDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
};

class NiBSplineData : public NiRefObj {};
class NiBSplineBasisData : public NiRefObj {};

// src: RTTI
class NiInterpolator_FUN_141c2bd20 : public NiObject_Stub
{
public:
    virtual ~NiInterpolator_FUN_141c2bd20();
    char pad2[8];
};

// src: PC_PDB_2019 0x141c55c40
class NiBSplineInterpolator : public NiInterpolator_FUN_141c2bd20
{
public:
    virtual ~NiBSplineInterpolator();

    float m_fStartTime;
    float m_fEndTime;
    NiPtr<NiBSplineData> m_spData;
    NiPtr<NiBSplineBasisData> m_spBasisData;
};

NiBSplineInterpolator::~NiBSplineInterpolator()
{
}
}   // namespace f4m_141c55c40

// @f4 0x141c55ca0
namespace f4m_141c55ca0 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t FUN_141c35110(uint64_t);

uint32_t FUN_141c55ca0(int64_t *argument1,uint16_t argument2)

{
  uint16_t value1;
  int value2;
  uint32_t *value3;
  
  value1 = (uint16_t)((*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x1e0)))((uint64_t)(argument1)));
  if ((argument2 < value1) && (argument1[4] != 0)) {
    value2 = (int)((*reinterpret_cast<const StoredCallback2*>((*argument1 + 0x218)))((uint64_t)(argument1), (uint64_t)(argument2)));
    if (value2 != 0xffff) {
      value3 = (uint32_t *)FUN_141c35110((uint64_t)(argument1[5]));
      return *value3;
    }
  }
  return 0;
}
}   // namespace f4m_141c55ca0

// @f4 0x141c55d10
namespace f4m_141c55d10 {
class NiBSplineColorInterpolator;

bool FUN_141c55d10(const NiBSplineColorInterpolator*)
{
    return false;
}
}   // namespace f4m_141c55d10

// @f4 0x141c55d20
namespace f4m_141c55d20 {
// src: PC_PDB_2019 0x141c55d20
class NiBSplineInterpolator
{
private:
    // src: Virtual slot order inferred from the calls below.
    virtual void UnidentifiedVirtualSlot00();
    virtual void UnidentifiedVirtualSlot01();
    virtual void UnidentifiedVirtualSlot02();
    virtual void UnidentifiedVirtualSlot03();
    virtual void UnidentifiedVirtualSlot04();
    virtual void UnidentifiedVirtualSlot05();
    virtual void UnidentifiedVirtualSlot06();
    virtual void UnidentifiedVirtualSlot07();
    virtual void UnidentifiedVirtualSlot08();
    virtual void UnidentifiedVirtualSlot09();
    virtual void UnidentifiedVirtualSlot10();
    virtual void UnidentifiedVirtualSlot11();
    virtual void UnidentifiedVirtualSlot12();
    virtual void UnidentifiedVirtualSlot13();
    virtual void UnidentifiedVirtualSlot14();
    virtual void UnidentifiedVirtualSlot15();
    virtual void UnidentifiedVirtualSlot16();
    virtual void UnidentifiedVirtualSlot17();
    virtual void UnidentifiedVirtualSlot18();
    virtual void UnidentifiedVirtualSlot19();
    virtual void UnidentifiedVirtualSlot20();
    virtual void UnidentifiedVirtualSlot21();
    virtual void UnidentifiedVirtualSlot22();
    virtual void UnidentifiedVirtualSlot23();
    virtual void UnidentifiedVirtualSlot24();
    virtual void UnidentifiedVirtualSlot25();
    virtual void UnidentifiedVirtualSlot26();
    virtual void UnidentifiedVirtualSlot27();
    virtual void UnidentifiedVirtualSlot28();
    virtual void UnidentifiedVirtualSlot29();
    virtual void UnidentifiedVirtualSlot30();
    virtual void UnidentifiedVirtualSlot31();
    virtual void UnidentifiedVirtualSlot32();
    virtual void UnidentifiedVirtualSlot33();
    virtual void UnidentifiedVirtualSlot34();
    virtual void UnidentifiedVirtualSlot35();
    virtual void UnidentifiedVirtualSlot36();
    virtual void UnidentifiedVirtualSlot37();
    virtual void UnidentifiedVirtualSlot38();
    virtual void UnidentifiedVirtualSlot39();
    virtual void UnidentifiedVirtualSlot40();
    virtual void UnidentifiedVirtualSlot41();
    virtual void UnidentifiedVirtualSlot42();
    virtual void UnidentifiedVirtualSlot43();
    virtual void UnidentifiedVirtualSlot44();
    virtual void UnidentifiedVirtualSlot45();
    virtual void UnidentifiedVirtualSlot46();
    virtual void UnidentifiedVirtualSlot47();
    virtual void UnidentifiedVirtualSlot48();
    virtual void UnidentifiedVirtualSlot49();
    virtual void UnidentifiedVirtualSlot50();
    virtual void UnidentifiedVirtualSlot51();
    virtual void UnidentifiedVirtualSlot52();
    virtual void UnidentifiedVirtualSlot53();
    virtual void UnidentifiedVirtualSlot54();
    virtual void UnidentifiedVirtualSlot55();
    virtual void UnidentifiedVirtualSlot56();
    virtual void UnidentifiedVirtualSlot57();
    virtual void UnidentifiedVirtualSlot58();
    virtual void UnidentifiedVirtualSlot59();
    virtual void UnidentifiedVirtualSlot60();

    // src: Reasoned names for the factors in the channel size.
    virtual unsigned int GetControlPointDimension(unsigned short usChannel) const;
    virtual unsigned int GetControlPointCount(unsigned short usChannel) const;

    virtual void UnidentifiedVirtualSlot63();
    virtual void UnidentifiedVirtualSlot64();

    // src: Reasoned name for the choice of control point storage.
    virtual bool IsCompressed() const;

public:
    virtual unsigned int GetAllocatedSize(unsigned short usChannel) const;
};

// src: PC_PDB_2019 0x141c55d20
unsigned int NiBSplineInterpolator::GetAllocatedSize(unsigned short usChannel) const
{
    if (IsCompressed())
    {
        return static_cast<unsigned int>(sizeof(short) * (GetControlPointCount(usChannel) * GetControlPointDimension(usChannel)));
    }

    return static_cast<unsigned int>(sizeof(float) * (GetControlPointCount(usChannel) * GetControlPointDimension(usChannel)));
}
}   // namespace f4m_141c55d20

// @f4 0x141c55dc0
namespace f4m_141c55dc0 {
class NiBSplineColorInterpolator;

void FUN_141c55dc0(NiBSplineColorInterpolator*)
{
}
}   // namespace f4m_141c55dc0

// @f4 0x141c55dd0
namespace f4m_141c55dd0 {
struct Self141c55dd0 {
    long long unk00, unk08, unk10, unk18;
    long long value;
};

// src: reasoned - trivial 8-byte field getter at offset 0x20
long long FUN_141c55dd0(Self141c55dd0* self)
{
    return self->value;
}
}   // namespace f4m_141c55dd0

// @f4 0x141c55de0
namespace f4m_141c55de0 {
// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct NiBSplineInterpolator;
class NiBSplineData;
class NiBSplineBasisData;

struct NiBSplineInterpolator
{
    void SetData(NiBSplineData*, NiBSplineBasisData*);

    uint8_t unknown000[0x20];
    NiPointer<NiBSplineData> m_spData;
    NiPointer<NiBSplineBasisData> m_spBasisData;
};

class NiBSplineData : public NiRefObject
{
public:
};

class NiBSplineBasisData : public NiRefObject
{
public:
};

// src: PC_PDB_2019 0x141c55de0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types)
void NiBSplineInterpolator::SetData(NiBSplineData* data, NiBSplineBasisData* basisData)
{
    this->m_spData = data;
    this->m_spBasisData = basisData;
}
}   // namespace f4m_141c55de0

// @f4 0x141c55e90
namespace f4m_141c55e90 {
class NiBSplineColorInterpolator;

void FUN_141c55e90(NiBSplineColorInterpolator*)
{
}
}   // namespace f4m_141c55e90

// @f4 0x141c55ea0
namespace f4m_141c55ea0 {
class NiBSplineColorInterpolator;

int FUN_141c55ea0(const NiBSplineColorInterpolator*)
{
    return 0;
}
}   // namespace f4m_141c55ea0

// @f4 0x141c55eb0
namespace f4m_141c55eb0 {
void FUN_141c2bee0(void* self);

extern char DAT_142e25418;

struct Object_141c55eb0 {
    void* vtable;
    long refCount;
};

// src: RTTI
struct NiBSplineInterpolator {
    void* vtable;
    char unk08[0x10];
    float minValue;
    float maxValue;
    Object_141c55eb0* first;
    Object_141c55eb0* second;
};

NiBSplineInterpolator* FUN_141c55eb0(NiBSplineInterpolator* self, Object_141c55eb0* first, Object_141c55eb0* second)
{
    FUN_141c2bee0(self);
    self->vtable = &DAT_142e25418;
    self->minValue = 3.402823466e+38f;
    self->maxValue = -3.402823466e+38f;
    self->first = first;
    if (first)
        _InterlockedIncrement(&first->refCount);
    self->second = second;
    if (second)
        _InterlockedIncrement(&second->refCount);
    return self;
}
}   // namespace f4m_141c55eb0

// @f4 0x141c55f20
namespace f4m_141c55f20 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};



void FUN_141c55f20(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->u18;
	unsigned int v0 = apThis->u1c;
	apArg2->u0 = v0;
}
}   // namespace f4m_141c55f20

// @f4 0x141c55f30
namespace f4m_141c55f30 {
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** FUN_141c55f30(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}
}   // namespace f4m_141c55f30

// @f4 0x141c55f50
namespace f4m_141c55f50 {
struct RefObj { void* vt; volatile long refCount; };
struct RefCountedPtr_141c55f50 { RefObj* p; RefCountedPtr_141c55f50(RefObj* o); };
RefCountedPtr_141c55f50::RefCountedPtr_141c55f50(RefObj* o) : p(o) { if (p) _InterlockedIncrement(&p->refCount); }
}   // namespace f4m_141c55f50

// @f4 0x141c55f70
namespace f4m_141c55f70 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141c55f70(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141c55f70

// @f4 0x141c55f90
namespace f4m_141c55f90 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141c55f90(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_141c55f90

// @f4 0x141c55fb0
namespace f4m_141c55fb0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c55fb0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c55fb0

// @f4 0x141c55ff0
namespace f4m_141c55ff0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c55ff0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c55ff0
