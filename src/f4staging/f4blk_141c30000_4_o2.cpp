// src/f4staging/f4blk_141c30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>

// @f4 0x141c34010
namespace f4m_141c34010 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiBoolData {
public:
    virtual ~NiBoolData();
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
    virtual bool IsEqual(NiBoolData* other);
};

// src: RTTI (.?AVNiBoolInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBoolInterpolator {
public:
    virtual ~NiBoolInterpolator();

    void* unk08;
    void* unk10;
    bool value;          // 18
    NiBoolData* boolData;  // 20
};

bool FUN_141c2c9c0(NiBoolInterpolator* interpolator, NiBoolInterpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBoolInterpolator) and RTTI. Equal when the base
// is equal, the constant value matches and both hold equal key data or neither holds any.
bool IsEqual(NiBoolInterpolator* interpolator, NiBoolInterpolator* other)
{
    if (!FUN_141c2c9c0(interpolator, other)) {
        return false;
    }
    if (interpolator->value != other->value) {
        return false;
    }
    if ((interpolator->boolData && !other->boolData) || (!interpolator->boolData && other->boolData)) {
        return false;
    }
    if (interpolator->boolData && !interpolator->boolData->IsEqual(other->boolData)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c34010

// @f4 0x141c34090
namespace f4m_141c34090 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_142e1f308;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBoolInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};

class NiBoolData;

template <class T>
class NiPointer
{
public:
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBoolInterpolator();

private:
    NiBoolInterpolator()
        : m_bBoolValue(DAT_142e1f308), m_spBoolData(nullptr), m_uiLastIdx(0) {}

    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

// src: PC_PDB_2019 0x141c34090
NiObject* NiBoolInterpolator::CreateObject()
{
    AutoMemContext context(kBoolInterpolator);
    return new NiBoolInterpolator;
}
}   // namespace f4m_141c34090

// @f4 0x141c34160
namespace f4m_141c34160 {
extern uint8_t DAT_142e1f308;
extern uint8_t DAT_142e20318[];
void FUN_141c2cc50();

uint64_t * FUN_141c34160(uint64_t *argument1,int64_t argument2)

{
  FUN_141c2cc50();
  *argument1 = (uint64_t)DAT_142e20318;
  *(uint8_t *)(argument1 + 3) = DAT_142e1f308;
  argument1[4] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  *(uint32_t *)(argument1 + 5) = 0;
  return argument1;
}
}   // namespace f4m_141c34160

// @f4 0x141c341c0
namespace f4m_141c341c0 {
// The derived interpolator built here.  src: RTTI
struct NiBoolInterpolator {
    void* vtable;        // +0x00
    char pad08[0x10];
    uint8_t value;       // +0x18
    char pad19[7];
    void* field20;       // +0x20
    uint32_t field28;    // +0x28
    char pad2c[4];
};

// The interpolator's vtable.  src: RTTI
extern "C" char DAT_142e20318[];

extern "C" void FUN_141c2cc50(NiBoolInterpolator* self);

// Constructs a boolean interpolator.  src: RTTI
NiBoolInterpolator* FUN_141c341c0(NiBoolInterpolator* self, uint8_t value)
{
    FUN_141c2cc50(self);

    self->vtable = DAT_142e20318;
    self->value = value;
    self->field20 = NULL;
    self->field28 = 0;

    return self;
}
}   // namespace f4m_141c341c0

// @f4 0x141c342e0
namespace f4m_141c342e0 {
class NiBoolInterpolator;

bool FUN_141c342e0(const NiBoolInterpolator*)
{
    return true;
}
}   // namespace f4m_141c342e0

// @f4 0x141c342f0
namespace f4m_141c342f0 {
class DispatchInterface141c342f0_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141c342f0(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(arg2));
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(arg2));
        return;
    }
    reinterpret_cast<DispatchInterface141c342f0_2a*>(value1)->Invoke();
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(arg2));
    return;
}
}   // namespace f4m_141c342f0

// @f4 0x141c34340
namespace f4m_141c34340 {
class NiBoolInterpolator;

unsigned int FUN_141c34340(const NiBoolInterpolator*)
{
    return 1u;
}
}   // namespace f4m_141c34340

// @f4 0x141c34350
namespace f4m_141c34350 {
struct Data_141c34350 {
    char unk00[0x10];
    unsigned int value;  // 10
};

struct Object_141c34350 {
    char unk00[0x20];
    Data_141c34350* data;  // 20
};

// src: reasoned; the data +0x10 value, or 0 without data. Name unknown.
unsigned int FUN_141c34350(const Object_141c34350* object)
{
    Data_141c34350* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace f4m_141c34350

// @f4 0x141c34370
namespace f4m_141c34370 {
struct Data_141c34370 {
    char unk00[0x20];
    unsigned int value;  // 20
};

struct Object_141c34370 {
    char unk00[0x20];
    Data_141c34370* data;  // 20
};

// src: reasoned; the data +0x20 value, or 0 without data. Name unknown.
unsigned int FUN_141c34370(const Object_141c34370* object)
{
    Data_141c34370* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace f4m_141c34370

// @f4 0x141c34390
namespace f4m_141c34390 {
class NiBoolInterpolator;

unsigned int FUN_141c34390(const NiBoolInterpolator*)
{
    return 5u;
}
}   // namespace f4m_141c34390

// @f4 0x141c343a0
namespace f4m_141c343a0 {
struct Data_141c343a0 {
    char unk00[0x18];
    void* value;  // 18
};

struct Object_141c343a0 {
    char unk00[0x20];
    Data_141c343a0* data;  // 20
};

// src: reasoned; the data +0x18 pointer, or null without data. Name unknown.
void* FUN_141c343a0(const Object_141c343a0* object)
{
    Data_141c343a0* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace f4m_141c343a0

// @f4 0x141c343c0
namespace f4m_141c343c0 {
struct Data_141c343c0 {
    char unk00[0x24];
    unsigned char value;  // 24
};

struct Object_141c343c0 {
    char unk00[0x20];
    Data_141c343c0* data;  // 20
};

// src: reasoned; the data +0x24 byte, or 0 without data. Name unknown.
unsigned long long FUN_141c343c0(const Object_141c343c0* object)
{
    Data_141c343c0* data = object->data;
    if (!data) {
        return 0;
    }
    return data->value;
}
}   // namespace f4m_141c343c0

// @f4 0x141c343e0
namespace f4m_141c343e0 {
// Posed (any channel) when there is no key data and the value differs from the invalid value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern bool DAT_142e1f308;   // the value that marks an interpolator's bool as invalid

// Private stand-ins until include/ has the types; fields named in our own words.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBoolData)
class NiBoolData : public NiObject
{
};

// src: RTTI (NiBoolInterpolator)
class NiBoolInterpolator : public NiObject
{
public:
    bool FUN_141c343e0(uint16_t channel) const;

    unsigned char unknown010[0x8];
    bool value;
    unsigned char unknown019[0x7];
    NiBoolData* data;
};

bool NiBoolInterpolator::FUN_141c343e0(uint16_t channel) const
{
    if (data != NULL)
        return false;
    if (value == DAT_142e1f308)
        return false;
    return true;
}
}   // namespace f4m_141c343e0

// @f4 0x141c34400
namespace f4m_141c34400 {
// src: PC_PDB_2019 0x141c34400 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, enumerators)

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the assignment, Acquire, Release and their parameters); the assignment takes the new
// object, stores it, then releases the old one, as the game does
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the key types with their literal values, member)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GetBool, GetKeyAt and its parameters); keys of one array are ucKeySize bytes apart
class NiBoolKey : public NiAnimationKey
{
public:
    const bool GetBool() const { return m_bBool; }
    NiBoolKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return reinterpret_cast<NiBoolKey*>(reinterpret_cast<char*>(this) + uiIndex * ucKeySize);
    }

private:
    bool m_bBool;
};

// src: PDB 1.10.155 (base, members, GetAnim and its parameters)
class NiBoolData : public NiRefObject
{
public:
    NiBoolKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    unsigned int m_uiNumKeys;
    NiBoolKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

// NiInterpolator::INVALID_BOOL (src: PDB 1.10.155), a static member the shared map does not name
extern const unsigned char DAT_142e1f308;

// src: PDB 1.10.155 (members, Collapse)
class NiBoolInterpolator
{
public:
    void Collapse();

private:
    uint8_t unknown000[0x18];
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
};

// Drops the keys when they cannot change the value: without keys the value is invalid; with one key, or linear or step
// keys that all hold the first key's value, that value is kept as the pose.
void NiBoolInterpolator::Collapse()
{
    if (m_spBoolData)
    {
        unsigned int keyCount;
        NiAnimationKey::KeyType keyType;
        unsigned char keySize;
        NiBoolKey* keys = m_spBoolData->GetAnim(keyCount, keyType, keySize);
        if (keyCount == 0)
        {
            m_spBoolData = 0;
            m_bBoolValue = DAT_142e1f308;
        }
        else
        {
            bool firstValue = keys->GetKeyAt(0, keySize)->GetBool();

            bool posed = false;
            if (keyCount == 1)
            {
                posed = true;
            }
            else if (keyType == NiAnimationKey::LINKEY || keyType == NiAnimationKey::STEPKEY)
            {
                posed = true;
                for (unsigned int index = 1; posed && index < keyCount; index++)
                {
                    if (keys->GetKeyAt(index, keySize)->GetBool() != firstValue)
                    {
                        posed = false;
                    }
                }
            }

            if (posed)
            {
                m_spBoolData = 0;
                m_bBoolValue = firstValue;
            }
        }
    }
}
}   // namespace f4m_141c34400

// @f4 0x141c344f0
namespace f4m_141c344f0 {
void FUN_141c33960(void* data);

struct Object_141c344f0 {
    char unk00[0x20];
    void* data;  // 20
};

// src: reasoned; FUN_141c33960 on the data when there is some. Name unknown.
void FUN_141c344f0(const Object_141c344f0* object)
{
    void* data = object->data;
    if (data) {
        FUN_141c33960(data);
    }
}
}   // namespace f4m_141c344f0

// @f4 0x141c34510
namespace f4m_141c34510 {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        T* pObject = ptr.m_pObject;
        T* old = m_pObject;
        if (old != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiBoolData : public NiObject {
public:
    void GetSequenceData(float aStartTime, float aEndTime, NiPointer<NiBoolData>& spnewBoolData) throw();
};

class NiInterpolator : public NiObject {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fLastTime;
};

class NiBoolInterpolator : public NiInterpolator {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};



// src: PC_PDB_2019 0x141c34510
NiInterpolator* NiBoolInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) throw()
{
    NiBoolInterpolator* interp = static_cast<NiBoolInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spBoolData && interp) {
        NiPointer<NiBoolData> spnewBoolData;
        m_spBoolData->GetSequenceData(aStartTime,aEndTime,spnewBoolData);
        interp->m_spBoolData = spnewBoolData;
        interp->m_uiLastIdx = 0;
    }
    return interp;
}
}   // namespace f4m_141c34510

// @f4 0x141c345d0
namespace f4m_141c345d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c34090();

void FUN_141c345d0(void)
{
    FUN_141c34090();
    return;
}
}   // namespace f4m_141c345d0

// @f4 0x141c345e0
namespace f4m_141c345e0 {
extern "C" {
    void FUN_141c2c9d0(void* param);
}

struct RefCounted {
    void* vtable;
    int32_t refCount;
    uint32_t pad;
};

struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void FUN_141c345e0(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    FUN_141c2c9d0(self);
}
}   // namespace f4m_141c345e0

// @f4 0x141c34610
namespace f4m_141c34610 {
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
RefCell42a* FUN_141c34610(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c34610

// @f4 0x141c34660
namespace f4m_141c34660 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141c2c9d0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141c34660(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_141c2c9d0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141c34660

// @f4 0x141c34740
namespace f4m_141c34740 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b928;

class NiBoolInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolInterpolator::GetRTTI() const
{
    return &DAT_145c0b928;
}
}   // namespace f4m_141c34740

// @f4 0x141c34750
namespace f4m_141c34750 {
class NiBoolInterpolator;

NiBoolInterpolator* FUN_141c34750(NiBoolInterpolator* self)
{
    return self;
}
}   // namespace f4m_141c34750

// @f4 0x141c34760
namespace f4m_141c34760 {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};

extern "C" void FUN_140313390_Destructor(void* self);

extern "C" void FUN_141c34760(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace f4m_141c34760

// @f4 0x141c34790
namespace f4m_141c34790 {
void FUN_141c2bd50();

void FUN_141c34790(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c34790

// @f4 0x141c347a0
namespace f4m_141c347a0 {
void FUN_141c2bd80();

void FUN_141c347a0(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c347a0

// @f4 0x141c347b0
namespace f4m_141c347b0 {
void FUN_141c2bd70();

void FUN_141c347b0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c347b0

// @f4 0x141c347c0
namespace f4m_141c347c0 {
void FUN_141c2bd90();

void FUN_141c347c0(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c347c0

// @f4 0x141c347d0
namespace f4m_141c347d0 {
void FUN_141c2bd60();

void FUN_141c347d0(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c347d0

// @f4 0x141c348d0
namespace f4m_141c348d0 {
void FUN_141c33ed0();

void FUN_141c348d0(void)
{
    FUN_141c33ed0();
    return;
}
}   // namespace f4m_141c348d0

// @f4 0x141c348e0
namespace f4m_141c348e0 {
void FUN_141c33f50();

void FUN_141c348e0(void)
{
    FUN_141c33f50();
    return;
}
}   // namespace f4m_141c348e0

// @f4 0x141c348f0
namespace f4m_141c348f0 {
void FUN_141c33f60();

void FUN_141c348f0(void)
{
    FUN_141c33f60();
    return;
}
}   // namespace f4m_141c348f0

// @f4 0x141c34900
namespace f4m_141c34900 {
void FUN_141c33fb0();

void FUN_141c34900(void)
{
    FUN_141c33fb0();
    return;
}
}   // namespace f4m_141c34900

// @f4 0x141c34910
namespace f4m_141c34910 {
void FUN_141c34010();

void FUN_141c34910(void)
{
    FUN_141c34010();
    return;
}
}   // namespace f4m_141c34910

// @f4 0x141c34920
namespace f4m_141c34920 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct NiBoolTimelineInterpolator {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t m30;
    uint8_t m34;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e20548[];
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_141c34160(void*, void*) throw();
void FUN_141b0f450(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

NiBoolTimelineInterpolator* FUN_141c34920()
{
    ContextGuard guard(0x74);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    NiBoolTimelineInterpolator* obj = (NiBoolTimelineInterpolator*)DAT_1438cc980.Allocate(0x38, 0, false);
    if (obj)
    {
        FUN_141c34160(obj, 0);
        ((void**)obj)[0] = (void*)DAT_142e20548;
        obj->m30 = 0;
        obj->m34 = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141c34920

// @f4 0x141c349e0
namespace f4m_141c349e0 {
extern "C" uint8_t DAT_142e20548[];

extern "C" void FUN_141c34160(void* self);

// src: RTTI (??_7NiBoolTimelineInterpolator@@6B@)
struct NiBoolTimelineInterpolator
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[0x28];
    uint32_t m_uField30;  // 0x30
    uint8_t m_uField34;   // 0x34
};

// src: reasoned name — initialises the interpolator.
NiBoolTimelineInterpolator* FUN_141c349e0(NiBoolTimelineInterpolator* self)
{
    FUN_141c34160(self);
    self->m_pVtable = DAT_142e20548;
    self->m_uField30 = 0;
    self->m_uField34 = 0;
    return self;
}
}   // namespace f4m_141c349e0

// @f4 0x141c34a20
namespace f4m_141c34a20 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned char u34;
};
extern void* DAT_142e20548[];
void FUN_141c341c0(Object* apThis);

Object* FUN_141c34a20(Object* apThis)
{
	FUN_141c341c0(apThis);
	apThis->pVtable = DAT_142e20548;
	apThis->u30 = 0;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace f4m_141c34a20

// @f4 0x141c34c20
namespace f4m_141c34c20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c34920();

void FUN_141c34c20(void)
{
    FUN_141c34920();
    return;
}
}   // namespace f4m_141c34c20

// @f4 0x141c34c30
namespace f4m_141c34c30 {
extern "C" {
    void FUN_141c2c9d0(void* param);
}

struct RefCounted {
    void* vtable;
    int32_t refCount;
    uint32_t pad;
};

struct RefCountedVTable {
    void* unk_0;
    void (*Release)(RefCounted* self);
};

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    RefCounted* refCounted;
};

void FUN_141c34c30(TargetObject* self) {
    RefCounted* rc = self->refCounted;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->refCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    FUN_141c2c9d0(self);
}
}   // namespace f4m_141c34c30

// @f4 0x141c34c60
namespace f4m_141c34c60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141c2c9d0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141c34c60(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_141c2c9d0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141c34c60

// @f4 0x141c34cd0
namespace f4m_141c34cd0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b938;

class NiBoolTimelineInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolTimelineInterpolator::GetRTTI() const
{
    return &DAT_145c0b938;
}
}   // namespace f4m_141c34cd0

// @f4 0x141c34ce0
namespace f4m_141c34ce0 {
void FUN_141c2bd50();

void FUN_141c34ce0(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c34ce0

// @f4 0x141c34cf0
namespace f4m_141c34cf0 {
void FUN_141c2bd80();

void FUN_141c34cf0(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c34cf0

// @f4 0x141c34d00
namespace f4m_141c34d00 {
void FUN_141c2bd70();

void FUN_141c34d00(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c34d00

// @f4 0x141c34d10
namespace f4m_141c34d10 {
void FUN_141c2bd90();

void FUN_141c34d10(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c34d10

// @f4 0x141c34d20
namespace f4m_141c34d20 {
void FUN_141c2bd60();

void FUN_141c34d20(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c34d20

// @f4 0x141c34d30
namespace f4m_141c34d30 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x10.  src: reasoned name
struct Record {
    char unknown000[0x10];
    uint32_t value;

    void FUN_141c34d30(File* file);
};

void FUN_141b94a40(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c34d30(File* file)
{
    FUN_141b94a40(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c34d30

// @f4 0x141c34d80
namespace f4m_141c34d80 {
void FUN_141b94a50();

void FUN_141c34d80(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c34d80

// @f4 0x141c34d90
namespace f4m_141c34d90 {
void FUN_141b94a60();

void FUN_141c34d90(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c34d90

// @f4 0x141c34da0
namespace f4m_141c34da0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x10.  src: reasoned name
struct Record {
    char unknown000[0x10];
    uint32_t value;

    void FUN_141c34da0(File* file);
};

void FUN_141b94a80(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c34da0(File* file)
{
    FUN_141b94a80(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c34da0

// @f4 0x141c34df0
namespace f4m_141c34df0 {
// IsEqual-style compare: equal when the base data matches and both hold the
// same 32-bit value at +0x10.

struct Obj_141c34df0
{
	char pad00[0x10];
	uint32_t value;  // +0x10
};

bool FUN_141b94a90(Obj_141c34df0* self, Obj_141c34df0* other);

bool FUN_141c34df0(Obj_141c34df0* self, Obj_141c34df0* other)
{
	if (!FUN_141b94a90(self, other))
		return false;
	return other->value == self->value;
}
}   // namespace f4m_141c34df0

// @f4 0x141c34e30
namespace f4m_141c34e30 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBSplineBasisData = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    __declspec(nothrow) NiObject();
};

template <class T, unsigned int DIM>
class NiBSplineBasis
{
public:
    NiBSplineBasis() : m_uiPoints(0), m_fMin(T(-1)), m_fMax(T(0)), m_uiColumns(DIM) {}

private:
    unsigned int m_uiPoints;
    char padding[16];
    T m_fMin;
    T m_fMax;
    unsigned int m_uiColumns;
};

class NiBSplineBasisData : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiBSplineBasisData();

private:
    NiBSplineBasisData() : m_kBasisDegree3() {}

    NiBSplineBasis<float, 3> m_kBasisDegree3;
};

// src: PC_PDB_2019 0x141c34e30
NiObject* NiBSplineBasisData::CreateObject()
{
    AutoMemContext context(kBSplineBasisData);
    NiBSplineBasisData* object = new NiBSplineBasisData;
    return object;
}
}   // namespace f4m_141c34e30

// @f4 0x141c34ef0
namespace f4m_141c34ef0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_142e20768[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141b94ee0(void* mem);
void FUN_141b949a0(void* self, void* dst, void* arg);
}

extern "C" extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct TlsGuard_141c34ef0 {
    uint32_t prev;
    TlsGuard_141c34ef0(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~TlsGuard_141c34ef0() { DAT_146a8c9c0 = prev; }
};

struct Basis_141c34ef0 {
    uint32_t uiQuantity;
    float fBasis[4];
    float fLast;
    uint32_t uiMin;
    uint32_t uiMax;
};

struct BaseObj_141c34ef0 {
    void* vtbl;
    uint64_t pad08;
    BaseObj_141c34ef0() { FUN_141b94ee0(this); }
};

struct Obj_141c34ef0 : public BaseObj_141c34ef0 {
    Basis_141c34ef0 basis;
    Obj_141c34ef0() {
        vtbl = DAT_142e20768;
    }
};

// Clones a NiBSplineBasisData instance under TLS category 0x74 and copies its basis state.
// src: PC_PDB_2019 0x141c34ef0
Obj_141c34ef0* CreateClone_141c34ef0(Obj_141c34ef0* self, void* arg) {
    TlsGuard_141c34ef0 guard(0x74);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x30, 0, false);
    Obj_141c34ef0* obj = mem ? new (mem) Obj_141c34ef0() : 0;
    if (obj) {
        obj->basis.uiQuantity = 0;
        obj->basis.fLast = -1.0f;
        obj->basis.uiMin = 0;
        obj->basis.uiMax = 3;
    }
    FUN_141b949a0(self, obj, arg);
    obj->basis = self->basis;
    return obj;
}
}   // namespace f4m_141c34ef0
