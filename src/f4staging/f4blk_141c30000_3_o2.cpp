// src/f4staging/f4blk_141c30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c33420
namespace f4m_141c33420 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c32dc0();

void FUN_141c33420(void)
{
    FUN_141c32dc0();
    return;
}
}   // namespace f4m_141c33420

// @f4 0x141c33440
namespace f4m_141c33440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2a070(void*, int);

void* FUN_141c33440(void* apArg1, int apArg2)
{
    FUN_141c2a070(apArg1, apArg2);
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
}   // namespace f4m_141c33440

// @f4 0x141c334a0
namespace f4m_141c334a0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b908;

class NiBlendQuaternionInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendQuaternionInterpolator::GetRTTI() const
{
    return &DAT_145c0b908;
}
}   // namespace f4m_141c334a0

// @f4 0x141c334b0
namespace f4m_141c334b0 {
void FUN_141c2bd50();

void FUN_141c334b0(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c334b0

// @f4 0x141c334c0
namespace f4m_141c334c0 {
void FUN_141c2bd80();

void FUN_141c334c0(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c334c0

// @f4 0x141c334d0
namespace f4m_141c334d0 {
void FUN_141c2bd70();

void FUN_141c334d0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c334d0

// @f4 0x141c334e0
namespace f4m_141c334e0 {
void FUN_141c2bd90();

void FUN_141c334e0(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c334e0

// @f4 0x141c334f0
namespace f4m_141c334f0 {
void FUN_141c2bd40();

void FUN_141c334f0(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c334f0

// @f4 0x141c33500
namespace f4m_141c33500 {
class NiBinaryStream
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual uint64_t DoRead(void* pvBuffer, uint32_t uiBytes);

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    uint8_t m_aucData[0x398];
    NiBinaryStream* m_pkIstr;
};

struct NiAnimationKey
{
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
};

class NiBoolKey;
typedef NiBoolKey* (*NiBoolKeyCreateFunction)(NiStream& kStream, unsigned int uiNumKeys);
typedef void (*NiBoolKeyFillDerivedFunction)(NiBoolKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);

extern NiBoolKeyCreateFunction DAT_145c0ab50[NiAnimationKey::NUMKEYTYPES];
extern NiBoolKeyFillDerivedFunction DAT_145c0b7b0[NiAnimationKey::NUMKEYTYPES];
extern unsigned char DAT_145c0b7fe[NiAnimationKey::NUMKEYTYPES];

void FUN_141b94a40(void* pkObject, NiStream& kStream);

class NiBoolData
{
public:
    virtual void Slot00();
    void ReplaceAnim(NiBoolKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void LoadBinary(NiStream& kStream);

    uint32_t m_uiRefCount;
    uint64_t m_pkUnused10;
    NiBoolKey* m_pkKeys;
    uint32_t m_uiNumKeys;
    uint8_t m_ucKeySize;
};

static inline void LoadBinaryBytes(NiStream& kStream, void* pvBuffer, uint32_t uiBytes)
{
    NiBinaryStream* pkStream = kStream.m_pkIstr;
    pkStream->m_uiAbsoluteCurrentPos += pkStream->DoRead(pvBuffer, uiBytes);
}

// src: PC_PDB_2019 0x141c33500
void NiBoolData::LoadBinary(NiStream& kStream)
{
    FUN_141b94a40(this, kStream);

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eBoolType = NiAnimationKey::STEPKEY;
    LoadBinaryBytes(kStream, &uiNumKeys, 4);
    if (uiNumKeys > 0)
    {
        LoadBinaryBytes(kStream, &eBoolType, 4);
        m_ucKeySize = DAT_145c0b7fe[eBoolType];
        NiBoolKeyCreateFunction pfnCreate = DAT_145c0ab50[eBoolType];
        NiBoolKey* pkKeys = pfnCreate(kStream, uiNumKeys);
        NiBoolKeyFillDerivedFunction pfnFill = DAT_145c0b7b0[eBoolType];
        pfnFill(pkKeys, uiNumKeys, m_ucKeySize);
        ReplaceAnim(pkKeys, uiNumKeys, eBoolType);
    }
}
}   // namespace f4m_141c33500

// @f4 0x141c335e0
namespace f4m_141c335e0 {
void FUN_141b94a50();

void FUN_141c335e0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c335e0

// @f4 0x141c335f0
namespace f4m_141c335f0 {
// src: PC_PDB_2019 0x141c335f0
class NiStream;

class NiObject
{
public:
    virtual bool RegisterStreamables(NiStream& stream);
};

class NiBoolData : public NiObject
{
public:
    virtual bool RegisterStreamables(NiStream& stream) override;
};

// src: PC_PDB_2019 0x141c335f0
bool NiBoolData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}
}   // namespace f4m_141c335f0

// @f4 0x141c33600
namespace f4m_141c33600 {
struct InputStream {
    virtual void Close();
    virtual bool IsOpen() const;
    virtual bool AtEnd() const;
    virtual size_t Length() const;
    virtual bool Seek(size_t position);
    virtual void Flush();
    virtual size_t Read(void* data, size_t bytes);

    size_t position;

    void ReadUInt32(void* value)
    {
        position += Read(value, sizeof(uint32_t));
    }
};

struct Archive {
    unsigned char archiveState[0x3a0];
    InputStream* input;

    void ReadUInt32(void* value) { input->ReadUInt32(value); }
};

struct SerializedBuffer {
    uint32_t count;
    void* entries;
    int32_t type;
};

struct SerializedRecord {
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t recordFlags;
    SerializedBuffer buffer;
};

typedef void (*BufferReader)(Archive*, void*, uint32_t);

extern "C" {
    extern BufferReader DAT_145c0b690[];
    void FUN_141b94a80(SerializedRecord*, Archive*);
}

void FUN_141c33600(SerializedRecord* record, Archive* archive)
{
    FUN_141b94a80(record, archive);
    archive->ReadUInt32(&record->buffer.count);
    if (record->buffer.count > 0) {
        archive->ReadUInt32(&record->buffer.type);
        DAT_145c0b690[record->buffer.type](archive, record->buffer.entries, record->buffer.count);
    }
}
}   // namespace f4m_141c33600

// @f4 0x141c336b0
namespace f4m_141c336b0 {
typedef bool (__cdecl* KeyCompare)(void*, void*);
extern KeyCompare DAT_145c0b0f0[];
struct NiFloatData {
    uintptr_t unk00, unk08;
    unsigned int m_uiNumKeys;
    void* m_pKeyArray;
    int m_eRequestType;
    unsigned char m_ucKeyDataSize;
    bool FUN_141b94a90(NiFloatData* other);
    bool Equals(NiFloatData* other);
};
// src: New Vegas NiFloatData equality twin.
bool NiFloatData::Equals(NiFloatData* other)
{
    if (!FUN_141b94a90(other))
    {
        return false;
    }
    if (m_uiNumKeys != other->m_uiNumKeys)
    {
        return false;
    }
    if (m_eRequestType != other->m_eRequestType)
    {
        return false;
    }
    if (m_ucKeyDataSize != other->m_ucKeyDataSize)
    {
        return false;
    }
    KeyCompare cmp = DAT_145c0b0f0[m_eRequestType];
    unsigned int iKeyIndex = 0;
    if (m_uiNumKeys > 0)
    {
        do
        {
            void* a = (char*)other->m_pKeyArray + (unsigned int)m_ucKeyDataSize * iKeyIndex;
            void* n = (char*)m_pKeyArray + (unsigned int)m_ucKeyDataSize * iKeyIndex;
            if (!cmp(n, a))
            {
                return false;
            }
            ++iKeyIndex;
        } while (iKeyIndex < m_uiNumKeys);
    }
    return true;
}
}   // namespace f4m_141c336b0

// @f4 0x141c33750
namespace f4m_141c33750 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext_141c33750
{
    explicit ScopedMemoryContext_141c33750(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c33750() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiObject_FUN_141b94ee0
{
public:
    NiObject_FUN_141b94ee0() throw();
    virtual void Slot0();
    long references;
    char unknown0c[4];
};

class NiBoolData : public NiObject_FUN_141b94ee0
{
public:
    NiBoolData() throw() : count(0), keys(0), keyType(0), flag(0) {}
    virtual void Slot0();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    uint32_t count;
    uint32_t pad14;
    void* keys;
    uint32_t keyType;
    uint8_t flag;
};

NiBoolData* FUN_141c33750()
{
    ScopedMemoryContext_141c33750 context(0x74);
    return new NiBoolData;
}
}   // namespace f4m_141c33750

// @f4 0x141c33890
namespace f4m_141c33890 {
typedef void(*DeleteKeys)(void*);extern DeleteKeys DAT_145c0b450[];extern unsigned char DAT_145c0b7fe[];struct Track{void* field00;void* field08;unsigned count,field14;void* keys;int type;unsigned char stride;void FUN_141c33890(void*,unsigned,int);};void Track::FUN_141c33890(void* input,unsigned n,int t){if(keys)DAT_145c0b450[type](keys);if(input&&n){unsigned char s=DAT_145c0b7fe[t];stride=s;count=n;keys=input;type=t;}else{count=0;keys=0;type=0;stride=0;}}
}   // namespace f4m_141c33890

// @f4 0x141c33960
namespace f4m_141c33960 {
uint64_t FUN_141c2c4b0(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void FUN_141c33960(uint64_t arg1, float arg2, float arg3)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    outputValue1 = value2;
    FUN_141c2c4b0(5, value3, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10, arg2, arg3);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace f4m_141c33960

// @f4 0x141c339b0
namespace f4m_141c339b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    int m20;
};

struct Object3
{
    Object5* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern "C" void* FUN_141b94d80(void*, void*, float, void*);
extern "C" void* FUN_141c2c070(int, int, void*, int, float, float, void*, void*);
extern "C" void* FUN_141c33890(void*, void*, int, int);

void FUN_141c339b0(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    (&tmp)[0] = 0;
    FUN_141b94d80(apArg1, &tmp, apArg3, apArg4);
    Object4* value8 = (Object4*)tmp;
    if (tmp != 0)
    {
        _InterlockedIncrement((long*)&value8->m8);
    }
    if (apArg1->m10 != 0)
    {
        int value2 = apArg1->m10;
        void* value3 = apArg1->m18;
        int value4 = apArg1->m20;
        (&tmp3)[0] = 0;
        (&tmp2)[0] = 0;
        FUN_141c2c070(5, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        FUN_141c33890(value8, tmp3, tmp2, apArg1->m20);
    }
    if ((void*)apArg4->m0 != (void*)value8)
    {
        Object5* value10 = apArg4->m0;
        if (value8 != 0)
        {
            void* value9 = apArg4->m0;
            _InterlockedIncrement((long*)&value8->m8);
            value10 = (Object5*)value9;
        }
        (&apArg4->m0)[0] = (Object5*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m8);
            if (count0 == 0)
            {
                value10->vf1();
            }
        }
    }
    if (value8 != 0)
    {
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
    Object* value12 = tmp;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace f4m_141c339b0

// @f4 0x141c33ae0
namespace f4m_141c33ae0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c33750();

void FUN_141c33ae0(void)
{
    FUN_141c33750();
    return;
}
}   // namespace f4m_141c33ae0

// @f4 0x141c33b10
namespace f4m_141c33b10 {
struct Base_FUN_141b94ee0
{
    virtual void slot0();
    virtual void slot1();
    long referenceCount;
    Base_FUN_141b94ee0() throw();
};
struct NiBoolData : Base_FUN_141b94ee0
{
    unsigned int count;
    void* keys;
    int type;
    unsigned char typeByte;
    NiBoolData() throw();
};
// src: RTTI vtable.
NiBoolData::NiBoolData() throw()
{
    count = 0;
    keys = 0;
    type = 0;
    typeByte = 0;
}
}   // namespace f4m_141c33b10

// @f4 0x141c33b70
namespace f4m_141c33b70 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c33b70(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141c33b70

// @f4 0x141c33bc0
namespace f4m_141c33bc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c33bc0(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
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
}   // namespace f4m_141c33bc0

// @f4 0x141c33c50
namespace f4m_141c33c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c33810(void*, int);

void* FUN_141c33c50(void* apArg1, int apArg2)
{
    FUN_141c33810(apArg1, apArg2);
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
}   // namespace f4m_141c33c50

// @f4 0x141c33d20
namespace f4m_141c33d20 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b918;

class NiBoolData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBoolData::GetRTTI() const
{
    return &DAT_145c0b918;
}
}   // namespace f4m_141c33d20

// @f4 0x141c33d30
namespace f4m_141c33d30 {
extern void* DAT_145c0b690[];

void* FUN_141c33d30(int32_t index)
{
    return DAT_145c0b690[index];
}
}   // namespace f4m_141c33d30

// @f4 0x141c33d40
namespace f4m_141c33d40 {
// FUN_141c33d40: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c33d40 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c33d40 {
    uint64_t unk00;  // 00

    void FUN_141c33d40(Inner_141c33d40* a_object);
};

void Object_141c33d40::FUN_141c33d40(Inner_141c33d40* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c33d40

// @f4 0x141c33e70
namespace f4m_141c33e70 {
class NiCloningProcess;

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

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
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

class NiBoolInterpolator;
struct NiBoolData;

class NiKeyBasedInterpolator
{
public:
    void FUN_141c2c970(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiBoolInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiBoolInterpolator*, NiCloningProcess&);

    uint8_t m_bBoolValue;
    uint8_t unknown019[0x7];
    NiPointer<NiBoolData> m_spBoolData;
    uint32_t m_uiLastIdx;
};

struct NiBoolData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c33e70 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiBoolInterpolator::CopyMembers(NiBoolInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::FUN_141c2c970(dest, cloning);
    dest->m_bBoolValue = this->m_bBoolValue;
    dest->m_spBoolData = this->m_spBoolData;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace f4m_141c33e70

// @f4 0x141c33ed0
namespace f4m_141c33ed0 {
uint64_t FUN_141c2c980();
class DispatchInterface141c33ed0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141bba130(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c33ed0_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c33ed0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2c980();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult491 = reinterpret_cast<DispatchInterface141c33ed0_31*>(value261)->Invoke(arg1 + 0x18, 1);
    *reinterpret_cast<uint64_t*>(value261 + 0x8) = (*reinterpret_cast<const uint64_t*>(value261 + 0x8) + callResult491);
    const uint64_t callResult591 = FUN_141bba130(arg2);
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value641 == callResult591) {
        return callResult591;
    } else {
        if (!(callResult591 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult591)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = callResult591;
        if (value641 == 0) {
            return callResult591;
        } else {
            const uint32_t atomicValue911 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (atomicValue911 != 0) {
                return callResult591;
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value641);
                const uint64_t callResult1001 = reinterpret_cast<DispatchInterface141c33ed0_64*>(value641)->Invoke();
                return callResult1001;
            }
        }
    }
}
}   // namespace f4m_141c33ed0

// @f4 0x141c33f50
namespace f4m_141c33f50 {
void FUN_141c2c990();

void FUN_141c33f50(void)
{
    FUN_141c2c990();
    return;
}
}   // namespace f4m_141c33f50

// @f4 0x141c33f60
namespace f4m_141c33f60 {
extern "C" bool FUN_141c2c9a0(void* self);

typedef void (*FUN_VTABLE_FUNC_141c33f60)(void*, void*);

struct Object_141c33f60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" bool FUN_141c33f60(Object_141c33f60* self, void* param_rdx)
{
    if (!FUN_141c2c9a0(self)) {
        return false;
    }
    void* obj = self->unk20;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        FUN_VTABLE_FUNC_141c33f60 func =
            reinterpret_cast<FUN_VTABLE_FUNC_141c33f60>(vtable[0x1d]);
        func(obj, param_rdx);
    }
    return true;
}
}   // namespace f4m_141c33f60

// @f4 0x141c33fb0
namespace f4m_141c33fb0 {
struct NiBoolInterpolator;
struct Stream;
struct LinkWriter;

struct LinkWriter
{
    struct Dispatch
    {
        void* streamOperations[6];
        size_t (*Write)(LinkWriter*, const void*, size_t);
    };

    Dispatch* dispatch;
    size_t bytesWritten;

    void Write(const void* data, size_t size)
    {
        bytesWritten += dispatch->Write(this, data, size);
    }
};

struct Stream
{
    struct Dispatch
    {
        void* streamOperations[11];
        void (*SaveLink)(Stream*, const void*);
    };

    Dispatch* dispatch;
    uint64_t streamState[115];
    LinkWriter* writer;
};

struct NiBoolInterpolator
{
    void* vtable;
    uint64_t interpolatorState[2];
    bool value;
    const void* data;

    void FUN_141c33fb0(Stream* stream);
};

void FUN_141c2c9b0(NiBoolInterpolator* interpolator, Stream* stream);

void NiBoolInterpolator::FUN_141c33fb0(Stream* stream)
{
    FUN_141c2c9b0(this, stream);
    stream->writer->Write(&value, sizeof(value));
    return stream->dispatch->SaveLink(stream, data);
}
}   // namespace f4m_141c33fb0
