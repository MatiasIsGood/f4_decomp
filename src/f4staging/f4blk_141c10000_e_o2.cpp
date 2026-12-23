// src/f4staging/f4blk_141c10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141c1e030
namespace f4m_141c1e030 {
// Always true (a trivial override).
bool FUN_141c1e030()
{
    return true;
}
}   // namespace f4m_141c1e030

// @f4 0x141c1e040
namespace f4m_141c1e040 {
class RefCountedObject
{
public:
    virtual void unk00();
    virtual void unk08();

    int32_t refCount;
};

class FloatHolder_141c1e040
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t unk10;
    float value;
    RefCountedObject* object;
};

void FUN_141c1e040(FloatHolder_141c1e040* self, float value)
{
    RefCountedObject* object = self->object;
    if (object)
    {
        self->object = 0;
        if (_InterlockedDecrement((long*)&object->refCount) == 0)
            object->unk08();
    }
    self->value = value;
}
}   // namespace f4m_141c1e040

// @f4 0x141c1e090
namespace f4m_141c1e090 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_141c1e090()
{
    return 1;
}
}   // namespace f4m_141c1e090

// @f4 0x141c1e0a0
namespace f4m_141c1e0a0 {
// Returns the number of keys of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint32_t FUN_141c1e0a0(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

uint32_t NiFloatInterpolator::FUN_141c1e0a0(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->numKeys;
}
}   // namespace f4m_141c1e0a0

// @f4 0x141c1e0c0
namespace f4m_141c1e0c0 {
// Returns the key type of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint32_t FUN_141c1e0c0(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

uint32_t NiFloatInterpolator::FUN_141c1e0c0(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->interpolation;
}
}   // namespace f4m_141c1e0c0

// @f4 0x141c1e0e0
namespace f4m_141c1e0e0 {
// Virtual function slot 63 of the NiFloatInterpolator vtable (RTTI): returns zero.
int FUN_141c1e0e0()
{
    return 0;
}
}   // namespace f4m_141c1e0e0

// @f4 0x141c1e0f0
namespace f4m_141c1e0f0 {
// Returns the key array of the float interpolator's data (any channel), or null when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    void* FUN_141c1e0f0(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

void* NiFloatInterpolator::FUN_141c1e0f0(uint16_t channel) const
{
    if (data == NULL)
        return NULL;
    return data->keys;
}
}   // namespace f4m_141c1e0f0

// @f4 0x141c1e110
namespace f4m_141c1e110 {
// Returns the size of one key of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint8_t FUN_141c1e110(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

uint8_t NiFloatInterpolator::FUN_141c1e110(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->keySize;
}
}   // namespace f4m_141c1e110

// @f4 0x141c1e240
namespace f4m_141c1e240 {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// Makes a float data's keys cover a time range.
void FUN_141c1d690(NiFloatData* data, float start, float end);

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiFloatInterpolator : public NiObject
{
public:
    void FUN_141c1e240(float start, float end);

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

void NiFloatInterpolator::FUN_141c1e240(float start, float end)
{
    if (data)
        FUN_141c1d690(data, start, end);
}
}   // namespace f4m_141c1e240

// @f4 0x141c1e260
namespace f4m_141c1e260 {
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

template <class T> class NiPointer_141c1e260 {
public:
    NiPointer_141c1e260() : m_pObject(0) {}
    ~NiPointer_141c1e260()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer_141c1e260& operator=(const NiPointer_141c1e260& ptr)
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

class NiFloatData_c1e260 : public NiObject {
public:
    void GetSequenceData(float aStartTime, float aEndTime, NiPointer_141c1e260<NiFloatData_c1e260>& spnewFloatData) throw();
};

class NiInterpolator : public NiObject {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fLastTime;
};

class NiFloatInterpolator : public NiInterpolator {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fFloatValue;
    NiPointer_141c1e260<NiFloatData_c1e260> m_spFloatData;
    unsigned int m_uiLastIdx;
};

void FUN_141c1d6e0(NiFloatData_c1e260* data, float aStartTime, float aEndTime, NiPointer_141c1e260<NiFloatData_c1e260>* spnewFloatData) throw();

// src: PC_PDB_2019 0x141c1e260
NiInterpolator* NiFloatInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) throw()
{
    NiFloatInterpolator* interp = static_cast<NiFloatInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spFloatData && interp) {
        NiPointer_141c1e260<NiFloatData_c1e260> spnewFloatData;
        FUN_141c1d6e0(m_spFloatData.operator->(), aStartTime, aEndTime, &spnewFloatData);
        interp->m_spFloatData = spnewFloatData;
        interp->m_uiLastIdx = 0;
    }
    return interp;
}
}   // namespace f4m_141c1e260

// @f4 0x141c1e320
namespace f4m_141c1e320 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c1de10();

void FUN_141c1e320(void)
{
    FUN_141c1de10();
    return;
}
}   // namespace f4m_141c1e320

// @f4 0x141c1e330
namespace f4m_141c1e330 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141c2c9d0(void* apThis);

void FUN_141c1e330(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x20);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_141c2c9d0(apThis);
}
}   // namespace f4m_141c1e330

// @f4 0x141c1e360
namespace f4m_141c1e360 {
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
RefCell42a* FUN_141c1e360(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c1e360

// @f4 0x141c1e3b0
namespace f4m_141c1e3b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void FUN_141c2c9d0(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiFloatInterpolatorMemberRef {
public:
    virtual ~NiFloatInterpolatorMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiFloatInterpolator@@); the reference it holds at +0x20
struct NiFloatInterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    NiFloatInterpolatorMemberRef* member;  // 20
};

// src: RTTI (slot 0 of NiFloatInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x20 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFloatInterpolatorDtorView* object, unsigned int flags)
{
    NiFloatInterpolatorMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141c2c9d0(reinterpret_cast<NiKeyBasedInterpolator*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c1e3b0

// @f4 0x141c1e480
namespace f4m_141c1e480 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a880;

class NiFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatInterpolator::GetRTTI() const
{
    return &DAT_145c0a880;
}
}   // namespace f4m_141c1e480

// @f4 0x141c1e490
namespace f4m_141c1e490 {
// NiFloatInterpolator virtual slot 58: returns zero.
int FUN_141c1e490()
{
    return 0;
}
}   // namespace f4m_141c1e490

// @f4 0x141c1e4a0
namespace f4m_141c1e4a0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Holder
{
    uint8_t unknown000[0x20];
    RefCounted* object;
};

void FUN_141c1e4a0(Holder* holder, RefCounted* object)
{
    RefCounted* oldObject = holder->object;
    if (oldObject != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        holder->object = object;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
                oldObject->unknown008();
        }
    }
}
}   // namespace f4m_141c1e4a0

// @f4 0x141c1e4e0
namespace f4m_141c1e4e0 {
void FUN_141c2bd80();

void FUN_141c1e4e0(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c1e4e0

// @f4 0x141c1e4f0
namespace f4m_141c1e4f0 {
void FUN_141c2bd70();

void FUN_141c1e4f0(void)
{
    FUN_141c2bd70();
    return;
}
}   // namespace f4m_141c1e4f0

// @f4 0x141c1e500
namespace f4m_141c1e500 {
void FUN_141c2bd90();

void FUN_141c1e500(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c1e500

// @f4 0x141c1e510
namespace f4m_141c1e510 {
void FUN_141c2bd60();

void FUN_141c1e510(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c1e510

// @f4 0x141c1e520
namespace f4m_141c1e520 {
void FUN_141c2bd40();

void FUN_141c1e520(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c1e520

// @f4 0x141c1e530
namespace f4m_141c1e530 {
// src: modding community (NiBinaryStream: Read is slot 5, the count so far at +8)
class ColorDataBinaryStream {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);   // slot 5

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct ColorDataStream {
    uint8_t unk000[0x398];
    ColorDataBinaryStream* input;   // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void ColorDataLoadBinary(ColorDataStream& stream, T& value)
{
    ColorDataBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

typedef void* (*ColorKeyLoader)(ColorDataStream& stream, uint32_t count);
extern ColorKeyLoader DAT_145c0aaf0[];   // NiAnimationKey's per-type key loaders

struct NiColorDataView;
void FUN_141b94a40(NiColorDataView* data, ColorDataStream& stream);                       // NiObject::LoadBinary
void FUN_141c1e860(NiColorDataView* data, void* keys, uint32_t count, int32_t type);     // NiColorData::ReplaceAnim

// src: RTTI (.?AVNiColorData@@)
struct NiColorDataView {
    uint8_t unk00[8];
};

// src: RTTI (slot 27 of NiColorData's vtable) and Gamebryo (NiColorData::LoadBinary): the base object, the key count
// and, when there are keys, their type and the keys read by that type's loader.
void LoadBinary(NiColorDataView* data, ColorDataStream& stream)
{
    FUN_141b94a40(data, stream);
    uint32_t count;
    ColorDataLoadBinary(stream, count);
    if (count > 0) {
        int32_t type;
        ColorDataLoadBinary(stream, type);
        ColorKeyLoader loader = DAT_145c0aaf0[type];
        void* keys = loader(stream, count);
        FUN_141c1e860(data, keys, count, type);
    }
}
}   // namespace f4m_141c1e530

// @f4 0x141c1e5e0
namespace f4m_141c1e5e0 {
void FUN_141b94a50();

void FUN_141c1e5e0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c1e5e0

// @f4 0x141c1e5f0
namespace f4m_141c1e5f0 {
void FUN_141b94a60();

void FUN_141c1e5f0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c1e5f0

// @f4 0x141c1e600
namespace f4m_141c1e600 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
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

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (Gamebryo NiAnimationKey: keys of one type saved through a per-type function)
struct NiColorDataSaveKey;
typedef void (*NiColorDataKeySave)(PairStream& stream, NiColorDataSaveKey* keys, unsigned int count);

extern NiColorDataKeySave DAT_145c0b630[];  // the save function for each key type

// src: RTTI (.?AVNiColorData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiColorDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiColorDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void FUN_141b94a80(NiColorDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiColorData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiColorDataSaveView* data, PairStream& stream)
{
    FUN_141b94a80(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        DAT_145c0b630[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace f4m_141c1e600

// @f4 0x141c1e6b0
namespace f4m_141c1e6b0 {
typedef bool (*KeyEqual_141c1e6b0)(const void* left, const void* right);

// Key comparison functions, by key type.
extern KeyEqual_141c1e6b0 DAT_145c0b090[];

// src: RTTI
class NiColorData
{
public:
    bool FUN_141b94a90(NiColorData* other); // base class IsEqual
    bool FUN_141c1e6b0(NiColorData* other);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t keyCount; // 0x10
    uint8_t* keys;     // 0x18
    int32_t  keyType;  // 0x20
    uint8_t  keySize;  // 0x24
};

// IsEqual: the same number, type and size of keys, each comparing equal.
bool NiColorData::FUN_141c1e6b0(NiColorData* other)
{
    if (!FUN_141b94a90(other))
    {
        return false;
    }
    if (keyCount != other->keyCount || keyType != other->keyType || keySize != other->keySize)
    {
        return false;
    }
    KeyEqual_141c1e6b0 equal = DAT_145c0b090[keyType];
    for (uint32_t i = 0; i < keyCount; ++i)
    {
        if (!equal(keys + keySize * i, other->keys + keySize * i))
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c1e6b0

// @f4 0x141c1e860
namespace f4m_141c1e860 {
class NiColorData;
class NiColorKey;
namespace NiAnimationKey {
enum KeyType {};
}
class NiColorData {
public:
    void ReplaceAnim(NiColorKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern uint8_t DAT_145c0b3f0;
extern uint8_t DAT_145c0b7f2;

// src: PC_PDB_2019 0x141c1e860
void NiColorData::ReplaceAnim(NiColorKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkKeys;
    uint32_t a3 = (uint32_t)eType;
    struct { uint8_t v; } w_NVar1;

    if (*(int64_t *)(self + 0x18) != 0) {
        (*(void (**)(int64_t))(&DAT_145c0b3f0 + (int64_t)*(int *)(self + 0x20) * 8))(*(int64_t *)(self + 0x18));
    }
    if (!((a1 == (uint8_t *)0x0) || (uiNumKeys == 0))) {
        w_NVar1.v = *(uint8_t *)(&DAT_145c0b7f2 + (int)a3);
        *(uint32_t *)(self + 0x10) = uiNumKeys;
        *(uint8_t **)(self + 0x18) = a1;
        *(uint32_t *)(self + 0x20) = a3;
    }
    else {
        w_NVar1.v = (uint8_t)0x0;
        *(uint32_t *)(self + 0x10) = 0;
        *(uint64_t *)(self + 0x18) = 0;
        *(uint32_t *)(self + 0x20) = 0;
    }
    self[0x24] = w_NVar1.v;
    return;
}
}   // namespace f4m_141c1e860

// @f4 0x141c1e930
namespace f4m_141c1e930 {
uint64_t FUN_141c2c4b0(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void FUN_141c1e930(uint64_t arg1, float arg2, float arg3)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    outputValue1 = value2;
    FUN_141c2c4b0(3, value3, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10, arg2, arg3);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace f4m_141c1e930

// @f4 0x141c1e980
namespace f4m_141c1e980 {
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

extern "C" void FUN_141b94d80(void*, void*, float, void*);
extern "C" void FUN_141c1e860(void*, void*, int, int);
extern "C" void FUN_141c2c070(int, int, void*, int, float, float, void*, void*);

void FUN_141c1e980(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    tmp = 0;
    FUN_141b94d80(apArg1, &tmp, apArg3, apArg4);
    Object4* value8 = (Object4*)tmp;
    if (tmp != 0)
    {
        _InterlockedIncrement((long*)&tmp->m8);
    }
    if (apArg1->m10 != 0)
    {
        int value2 = apArg1->m10;
        void* value3 = apArg1->m18;
        int value4 = apArg1->m20;
        tmp3 = 0;
        tmp2 = 0;
        FUN_141c2c070(3, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        FUN_141c1e860(value8, tmp3, tmp2, apArg1->m20);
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
        apArg4->m0 = (Object5*)value8;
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
    if (tmp != 0)
    {
        Object4* value12 = (Object4*)tmp;
        if (_InterlockedDecrement((long*)&tmp->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace f4m_141c1e980

// @f4 0x141c1eab0
namespace f4m_141c1eab0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c1e750();

void FUN_141c1eab0(void)
{
    FUN_141c1e750();
    return;
}
}   // namespace f4m_141c1eab0

// @f4 0x141c1eb00
namespace f4m_141c1eb00 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c1eb00(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141c1eb00

// @f4 0x141c1ed20
namespace f4m_141c1ed20 {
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

class NiColorInterpolator;
struct NiColorData;

class NiKeyBasedInterpolator
{
public:
    void FUN_141c2c970(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiColorInterpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    NiPointer<NiColorData> m_spColorData;
    uint32_t m_uiLastIdx;
};

struct NiColorData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c1ed20 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiColorInterpolator::CopyMembers(NiColorInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::FUN_141c2c970(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->unknown01c = this->unknown01c;
    dest->unknown020 = this->unknown020;
    dest->unknown024 = this->unknown024;
    dest->m_spColorData = this->m_spColorData;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace f4m_141c1ed20

// @f4 0x141c1ed90
namespace f4m_141c1ed90 {
// Reads a color interpolator: its base class's data, its constant color, then the link to its color data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    // NiRefObject's reference count (src: CommonLibF4 NiRefObject.h).
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
    unsigned char unknown00C[0x4];
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

class NiStream
{
public:
    NiObject* FUN_141bba130();   // the next linked object of the stream being loaded
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void FUN_141ba9bc0(NiStream& stream);   // reads the color
    void FUN_141ba9c70(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void FUN_141c2c980(NiStream& stream);   // NiKeyBasedInterpolator::LoadBinary, the base class's own
};

// src: RTTI (NiColorData)
class NiColorData : public NiObject
{
};

// src: RTTI (NiColorInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void FUN_141c1ed90(NiStream& stream);

    unsigned char unknown010[0x8];
    NiColorA value;
    NiPointer<NiColorData> data;
};

void NiColorInterpolator::FUN_141c1ed90(NiStream& stream)
{
    NiKeyBasedInterpolator::FUN_141c2c980(stream);
    value.FUN_141ba9bc0(stream);
    data = static_cast<NiColorData*>(stream.FUN_141bba130());
}
}   // namespace f4m_141c1ed90

// @f4 0x141c1ee00
namespace f4m_141c1ee00 {
void FUN_141c2c990();

void FUN_141c1ee00(void)
{
    FUN_141c2c990();
    return;
}
}   // namespace f4m_141c1ee00

// @f4 0x141c1ee10
namespace f4m_141c1ee10 {
// Registers a color interpolator with the stream: its base class's objects, then its color data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool FUN_141c2c9a0(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiColorData)
class NiColorData : public NiObject
{
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    bool FUN_141c1ee10(NiStream& stream);

    unsigned char unknown010[0x18];
    NiColorData* data;
};

bool NiColorInterpolator::FUN_141c1ee10(NiStream& stream)
{
    if (!NiKeyBasedInterpolator::FUN_141c2c9a0(stream))
        return false;
    if (data)
        data->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c1ee10

// @f4 0x141c1ee60
namespace f4m_141c1ee60 {
// Writes a color interpolator: its base class's data, its constant color, then a link to its color data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void FUN_141ba9bc0(NiStream& stream);   // reads the color
    void FUN_141ba9c70(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void FUN_141c2c9b0(NiStream& stream);   // NiKeyBasedInterpolator::SaveBinary, the base class's own
};

// src: RTTI (NiColorData)
class NiColorData : public NiObject
{
};

// src: RTTI (NiColorInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void FUN_141c1ee60(NiStream& stream);

    unsigned char unknown010[0x8];
    NiColorA value;
    NiColorData* data;
};

void NiColorInterpolator::FUN_141c1ee60(NiStream& stream)
{
    NiKeyBasedInterpolator::FUN_141c2c9b0(stream);
    value.FUN_141ba9c70(stream);
    stream.SaveLinkID(data);
}
}   // namespace f4m_141c1ee60

// @f4 0x141c1ef40
namespace f4m_141c1ef40 {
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
    kColorInterpolator = 0x74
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

static_assert(sizeof(NiKeyBasedInterpolator) == 24, "layout");

struct NiColorA
{
    float r, g, b, a;
};

extern const NiColorA DAT_14384aa70;

class NiColorData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    __forceinline __declspec(nothrow) NiColorInterpolator()
        : m_kColorValue(DAT_14384aa70), m_spColorData(nullptr), m_uiLastIdx(0)
    {
    }

    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiColorInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c1ef40
NiObject* NiColorInterpolator::CreateObject()
{
    AutoMemContext context(kColorInterpolator);
    return new NiColorInterpolator;
}
}   // namespace f4m_141c1ef40
