// src/f4staging/f4blk_141c20000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141c200d0
namespace f4m_141c200d0 {
extern float DAT_14384a538;
extern float DAT_14384a53c;
extern float DAT_14384a540;
extern uint32_t DAT_145c0a848;
extern uint32_t DAT_145c0a84c;
extern uint32_t DAT_145c0a850;
extern uint32_t DAT_145c0a854;
extern float DAT_142e1ce4c;

struct NiObjectBase_FUN_141c2cc50
{
    NiObjectBase_FUN_141c2cc50() throw();
    virtual void Unk00();
    char pad[0x10];
};

struct NiRefData_141c200d0
{
    void* vtable;
    long refCount;
};

struct NiQuatTransform_141c200d0
{
    NiQuatTransform_141c200d0() throw()
    {
        tx = DAT_14384a538;
        ty = DAT_14384a53c;
        tz = DAT_14384a540;
        qw = DAT_145c0a848;
        qx = DAT_145c0a84c;
        qy = DAT_145c0a850;
        qz = DAT_145c0a854;
        scale = DAT_142e1ce4c;
    }
    float tx, ty, tz;
    uint32_t qw, qx, qy, qz;
    float scale;
};

// src: RTTI (vtable ??_7NiTransformInterpolator@@6B@)
class NiTransformInterpolator : public NiObjectBase_FUN_141c2cc50
{
public:
    NiTransformInterpolator(NiRefData_141c200d0* d) throw();
    virtual void Unk08();

    NiQuatTransform_141c200d0 value;   // 0x18
    NiRefData_141c200d0* data;         // 0x38
    uint32_t f40;
    uint16_t f44;
    uint8_t f46;
};

NiTransformInterpolator::NiTransformInterpolator(NiRefData_141c200d0* d) throw()
{
    data = d;
    if (d)
        _InterlockedIncrement(&d->refCount);
    value.tx = -3.402823466e+38f;
    *(float*)&value.qx = -3.402823466e+38f;
    f40 = 0;
    f44 = 0;
    f46 = 0;
    value.scale = -3.402823466e+38f;
}
}   // namespace f4m_141c200d0

// @f4 0x141c20190
namespace f4m_141c20190 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned __int64 u38;
	unsigned int u40;
	unsigned short u44;
	unsigned char u46;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
};

extern void* DAT_142e1d5b8[];
void FUN_141c2cc50();

Object* FUN_141c20190(Object* apThis, Arg1* apArg1)
{
	FUN_141c2cc50();
	apThis->pVtable = DAT_142e1d5b8;
	apThis->u18 = apArg1->u0;
	apThis->u1c = apArg1->u4;
	apThis->u20 = apArg1->u8;
	apThis->u24 = apArg1->uc;
	apThis->u28 = apArg1->u10;
	apThis->u2c = apArg1->u14;
	apThis->u30 = apArg1->u18;
	unsigned int v0 = apArg1->u1c;
	apThis->u34 = v0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u44 = 0;
	apThis->u46 = 0;
	return apThis;
}
}   // namespace f4m_141c20190

// @f4 0x141c20470
namespace f4m_141c20470 {
class NiTransformInterpolator;

bool FUN_141c20470(const NiTransformInterpolator*)
{
    return true;
}
}   // namespace f4m_141c20470

// @f4 0x141c20480
namespace f4m_141c20480 {
class NiTransformInterpolator;

unsigned int FUN_141c20480(const NiTransformInterpolator*)
{
    return 3u;
}
}   // namespace f4m_141c20480

// @f4 0x141c20490
namespace f4m_141c20490 {
// The number of keys of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t FUN_141c20490(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint32_t NiTransformInterpolator::FUN_141c20490(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->numTranslationKeys;
    }
    else if (channel == 1)
    {
        if (data)
            return data->numRotationKeys;
    }
    else if (channel == 2 && data)
    {
        return data->numScaleKeys;
    }
    return 0;
}
}   // namespace f4m_141c20490

// @f4 0x141c204e0
namespace f4m_141c204e0 {
// The key type of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t FUN_141c204e0(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint32_t NiTransformInterpolator::FUN_141c204e0(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationType;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationType;
    }
    else if (channel == 2 && data)
    {
        return data->scaleType;
    }
    return 0;
}
}   // namespace f4m_141c204e0

// @f4 0x141c20530
namespace f4m_141c20530 {
// The kind of key content of a channel: 1 for channel 0, 2 for channel 1, 0 for channel 2 and 6 for any other.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTransformInterpolator)
class NiTransformInterpolator : public NiObject
{
public:
    uint32_t FUN_141c20530(uint16_t channel) const;
};

uint32_t NiTransformInterpolator::FUN_141c20530(uint16_t channel) const
{
    if (channel == 0)
        return 1;
    if (channel == 1)
        return 2;
    return channel == 2 ? 0 : 6;
}
}   // namespace f4m_141c20530

// @f4 0x141c20560
namespace f4m_141c20560 {
// The key array of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; null
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    void* FUN_141c20560(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

void* NiTransformInterpolator::FUN_141c20560(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationKeys;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationKeys;
    }
    else if (channel == 2 && data)
    {
        return data->scaleKeys;
    }
    return NULL;
}
}   // namespace f4m_141c20560

// @f4 0x141c205b0
namespace f4m_141c205b0 {
// The size of one key of a transform interpolator's data on a channel: 0 translation, 1 rotation, 2 scale; 0
// without data or on any other channel.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the key groups as the NIF format describes them (NifTools
// nif.xml: number of keys, key type, keys), with the size in bytes of one key.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
public:
    uint16_t numRotationKeys;
    uint16_t numTranslationKeys;
    uint16_t numScaleKeys;
    unsigned char unknown016[0x2];
    uint32_t rotationType;
    uint32_t translationType;
    uint32_t scaleType;
    uint8_t rotationKeySize;
    uint8_t translationKeySize;
    uint8_t scaleKeySize;
    unsigned char unknown027[0x1];
    void* rotationKeys;
    void* translationKeys;
    void* scaleKeys;
};

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiTransformInterpolator : public NiObject
{
public:
    uint8_t FUN_141c205b0(uint16_t channel) const;

    unsigned char unknown010[0x28];
    NiTransformData* data;
};

uint8_t NiTransformInterpolator::FUN_141c205b0(uint16_t channel) const
{
    if (channel == 0)
    {
        if (data)
            return data->translationKeySize;
    }
    else if (channel == 1)
    {
        if (data)
            return data->rotationKeySize;
    }
    else if (channel == 2 && data)
    {
        return data->scaleKeySize;
    }
    return 0;
}
}   // namespace f4m_141c205b0

// @f4 0x141c20b10
namespace f4m_141c20b10 {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTransformData)
class NiTransformData : public NiObject
{
};

// Makes a transform data's keys cover a time range.
void FUN_141c2f720(NiTransformData* data, float start, float end);

// src: RTTI (NiTransformInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools), Data).
class NiTransformInterpolator : public NiObject
{
public:
    void FUN_141c20b10(float start, float end);

    unsigned char unknown010[0x28];
    NiTransformData* data;   // 038
};

void NiTransformInterpolator::FUN_141c20b10(float start, float end)
{
    if (data)
        FUN_141c2f720(data, start, end);
}
}   // namespace f4m_141c20b10

// @f4 0x141c20c00
namespace f4m_141c20c00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c1ffb0();

void FUN_141c20c00(void)
{
    FUN_141c1ffb0();
    return;
}
}   // namespace f4m_141c20c00

// @f4 0x141c20c50
namespace f4m_141c20c50 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x38];
	NiRefObject* p38;
};
void FUN_141c2c9d0(Object* apThis);

void FUN_141c20c50(Object* apThis)
{
	if (NiRefObject* p38 = apThis->p38)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	FUN_141c2c9d0(apThis);
}
}   // namespace f4m_141c20c50

// @f4 0x141c20c80
namespace f4m_141c20c80 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c20c80(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141c20c80

// @f4 0x141c20cc0
namespace f4m_141c20cc0 {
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
RefCell42a* FUN_141c20cc0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c20cc0

// @f4 0x141c20e00
namespace f4m_141c20e00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x38];
	NiRefObject* p38;
};
void FUN_141c2c9d0(Object* apThis);

Object* FUN_141c20e00(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p38 = apThis->p38)
	{
		if (_InterlockedDecrement(&p38->m_uiRefCount) == 0)
			p38->DeleteThis();
	}
	FUN_141c2c9d0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141c20e00

// @f4 0x141c20f40
namespace f4m_141c20f40 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a8c8;

class NiTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTransformInterpolator::GetRTTI() const
{
    return &DAT_145c0a8c8;
}
}   // namespace f4m_141c20f40

// @f4 0x141c20f50
namespace f4m_141c20f50 {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;

struct Object
{
	char pad00[0x14];
	unsigned short u14;
	char pad16[0xa];
	unsigned int u20;
	char pad24[0x2];
	unsigned char u26;
	char pad27[0x11];
	unsigned __int64 u38;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned char u0;
};



unsigned __int64 FUN_141c20f50(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	apArg1->u0 = apThis->u14;
	apArg2->u0 = apThis->u20;
	apArg3->u0 = (unsigned char)apThis->u26;
	return apThis->u38;
}
}   // namespace f4m_141c20f50

// @f4 0x141c20f70
namespace f4m_141c20f70 {
uint64_t FUN_141c20f70(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x14);
        *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value2);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        *reinterpret_cast<uint32_t*>(arg3) = value4;
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value1 + 0x26);
        *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x38);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint32_t*>(arg3) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(value1);
    return value1;
}
}   // namespace f4m_141c20f70

// @f4 0x141c20fc0
namespace f4m_141c20fc0 {
// FUN_141c20fc0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c20fc0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c20fc0 {
    uint64_t unk00;  // 00

    void FUN_141c20fc0(Inner_141c20fc0* a_object);
};

void Object_141c20fc0::FUN_141c20fc0(Inner_141c20fc0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c20fc0

// @f4 0x141c20fe0
namespace f4m_141c20fe0 {
struct RefCountedObject {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct HolderWithRef_141c20fe0 {
    uint64_t unk00;
    uint64_t field08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    RefCountedObject* object;
    uint16_t flags;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
};

void FUN_141c20fe0(HolderWithRef_141c20fe0* holder, RefCountedObject* newObject)
{
    RefCountedObject* previous = holder->object;
    if (previous != newObject)
    {
        if (newObject != 0)
            _InterlockedIncrement(&newObject->refCount);
        holder->object = newObject;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
    *reinterpret_cast<uint32_t*>(&holder->unk42) = 0;
    holder->flags = 0;
}
}   // namespace f4m_141c20fe0
