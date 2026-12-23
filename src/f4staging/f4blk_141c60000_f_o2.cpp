// src/f4staging/f4blk_141c60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x141c6f040
namespace f4m_141c6f040 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
};

void FUN_141c64e00();

void FUN_141c6f040(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	unsigned int v0 = apThis->u4c;
	apArg1->u4c = v0;
}
}   // namespace f4m_141c6f040

// @f4 0x141c6f090
namespace f4m_141c6f090 {
// NiPSysDragModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the drag object link, the drag axis, percentage, range and falloff.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysDragModifier
{
	char pad00[0x38];
	NiPoint3 dragAxis;  // +0x38
	float percentage;   // +0x44
	float range;        // +0x48
	float rangeFalloff; // +0x4C
};

void FUN_141c64e40(NiPSysDragModifier* self, NiStream* stream);

void FUN_141c6f090(NiPSysDragModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	FUN_141bb9fe0(stream);
	FUN_141b8f960(&self->dragAxis, stream);
	StreamRead(stream, &self->percentage, 4);
	StreamRead(stream, &self->range, 4);
	StreamRead(stream, &self->rangeFalloff, 4);
}
}   // namespace f4m_141c6f090

// @f4 0x141c6f130
namespace f4m_141c6f130 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

unsigned __int64 FUN_141c64ee0();
unsigned __int64 FUN_141bba1a0(unsigned __int64);

void FUN_141c6f130(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141c64ee0();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_141bba1a0(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u30 = v1;
}
}   // namespace f4m_141c6f130

// @f4 0x141c6f170
namespace f4m_141c6f170 {
void FUN_141c64f10();

void FUN_141c6f170(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c6f170

// @f4 0x141c6f180
namespace f4m_141c6f180 {
uint64_t FUN_141c64f60();
class DispatchInterface141c6f180_24 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_141b8f9f0(uint64_t, uint64_t);
class DispatchInterface141c6f180_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c6f180_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c6f180_86 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c6f180(uint64_t arg1, uint64_t arg2)
{
    FUN_141c64f60();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<DispatchInterface141c6f180_24*>(arg2)->Invoke(value3);
    FUN_141b8f9f0(arg1 + 0x38, arg2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c6f180_4a*>(value6)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult4);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c6f180_68*>(value10)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult5);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c6f180_86*>(value14)->Invoke(arg1 + 0x4c, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult6);
    return callResult6;
}
}   // namespace f4m_141c6f180

// @f4 0x141c6f380
namespace f4m_141c6f380 {
extern char DAT_142e29338[];

struct Vec3 {
    float x;
    float y;
    float z;
};

struct NiPSysDragModifier {
    void* vtbl;
    uint8_t pad8[0x28];
    void* parent;
    float axis[3];
    float percentage;
    float range;
    float rangeFalloff;
};

void* FUN_141b41d40(void* buf, const char* s);
void FUN_141b41e60(void* buf);
void* FUN_141c651d0(void* self, void* name, uint32_t order);

NiPSysDragModifier* FUN_141c6f380(NiPSysDragModifier* self, const char* name, void* p, const Vec3* ax, float a, float b, float c)
{
    void* s;
    FUN_141c651d0(self, FUN_141b41d40(&s, name), 0xfa0);
    FUN_141b41e60(&s);
    self->parent = p;
    ((void**)self)[0] = DAT_142e29338;
    self->axis[0] = ax->x;
    self->axis[1] = ax->y;
    self->axis[2] = ax->z;
    self->percentage = a;
    self->range = b;
    self->rangeFalloff = c;
    return self;
}
}   // namespace f4m_141c6f380

// @f4 0x141c6f8b0
namespace f4m_141c6f8b0 {
// NiPSysDragModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
void FUN_141c65080(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysDragModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void FUN_141c6f8b0(NiPSysDragModifier* self, NiCloningProcess* cloning)
{
    FUN_141c65080((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysDragModifier* dest = (NiPSysDragModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c6f8b0

// @f4 0x141c6f9c0
namespace f4m_141c6f9c0 {
// src: RTTI
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_1438487a0; // the default drag axis

class NiPSysDragModifier;

void FUN_141c65180(NiPSysDragModifier* modifier); // base class constructor

// The intermediate base: its inline constructor clears the pointer at 0x30.
class NiPSysModifierBase_141c6f9c0
{
public:
    NiPSysModifierBase_141c6f9c0() : unk30(NULL) {}
    virtual ~NiPSysModifierBase_141c6f9c0() {}

    uint8_t unk08[0x28];
    void*   unk30; // 0x30
};

// src: RTTI
class NiPSysDragModifier : public NiPSysModifierBase_141c6f9c0
{
public:
    NiPSysDragModifier() : dragAxis(DAT_1438487a0), percentage(0.05f), range(3.402823466e+38f), rangeFalloff(3.402823466e+38f) {}
    virtual ~NiPSysDragModifier() {}

    NiPSysDragModifier* FUN_141c6f9c0();

    NiPoint3 dragAxis;     // 0x38
    float    percentage;   // 0x44
    float    range;        // 0x48
    float    rangeFalloff; // 0x4C
};

// Constructor: the base, then the default drag settings.
NiPSysDragModifier* NiPSysDragModifier::FUN_141c6f9c0()
{
    FUN_141c65180(this);
    this->NiPSysDragModifier::NiPSysDragModifier();
    return this;
}
}   // namespace f4m_141c6f9c0

// @f4 0x141c6fa30
namespace f4m_141c6fa30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6f2f0();

void FUN_141c6fa30(void)
{
    FUN_141c6f2f0();
    return;
}
}   // namespace f4m_141c6fa30

// @f4 0x141c6fa50
namespace f4m_141c6fa50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c6fa50(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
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
}   // namespace f4m_141c6fa50

// @f4 0x141c6fab0
namespace f4m_141c6fab0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c078;

class NiPSysDragModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysDragModifier::GetRTTI() const
{
    return &DAT_145c0c078;
}
}   // namespace f4m_141c6fab0

// @f4 0x141c6fac0
namespace f4m_141c6fac0 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char header[0x200];
    unsigned fileVersion;
    char streamState[0x194];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class NiFloatKey;
struct NiAnimationKey {
    enum KeyType { NoInterp, Linear, Bezier, TCB, Euler, Step };
};
typedef NiAnimationKey::KeyType KeyType;
typedef NiFloatKey* (*CreateKeys)(NiStream&, unsigned);
typedef void (*FillKeys)(NiFloatKey*, unsigned, unsigned char);
extern unsigned char DAT_145c0b7e0[];
extern CreateKeys DAT_145c0aa60[];
extern FillKeys DAT_145c0b6c0[];
class NiObject {
public:
    virtual void LoadBinary(NiStream&);
    unsigned refCount;
};
class NiBoolKey;
typedef NiBoolKey* (*CreateBoolKeys)(NiStream&, unsigned);
typedef void (*FillBoolKeys)(NiBoolKey*, unsigned, unsigned char);
extern unsigned char DAT_145c0b7fe[];
extern CreateBoolKeys DAT_145c0ab50[];
extern FillBoolKeys DAT_145c0b7b0[];
class NiPSysEmitterCtlrData : public NiObject {
public:
    virtual void LoadBinary(NiStream& kStream);
};
extern void FUN_141b94a40(NiObject *self, class NiStream & __formal);
extern void FUN_141c70170(NiPSysEmitterCtlrData *self, class NiFloatKey * pkKeys, unsigned int uiNumKeys, int eType);
extern void FUN_141c70200(NiPSysEmitterCtlrData *self, class NiBoolKey * pkKeys, unsigned int uiNumKeys, int eType);

// src: PC_PDB_2019 0x141c6fac0
void NiPSysEmitterCtlrData::LoadBinary(NiStream& kStream)
{
    FUN_141b94a40(this, kStream);
    unsigned uiNumBirthRateKeys;
    kStream.Read(uiNumBirthRateKeys);
    if (uiNumBirthRateKeys > 0) {
        KeyType eBirthRateKeyType;
        kStream.Read(eBirthRateKeyType);
        unsigned char size = DAT_145c0b7e0[eBirthRateKeyType];
        auto create = DAT_145c0aa60[eBirthRateKeyType];
        NiFloatKey* keys = create(kStream, uiNumBirthRateKeys);
        DAT_145c0b6c0[eBirthRateKeyType](keys, uiNumBirthRateKeys, size);
        FUN_141c70170(this, keys, uiNumBirthRateKeys, eBirthRateKeyType);
    }
    unsigned uiNumEmitterActiveKeys;
    kStream.Read(uiNumEmitterActiveKeys);
    if (uiNumEmitterActiveKeys > 0) {
        KeyType eEmitterActiveKeyType = NiAnimationKey::Step;
        if (kStream.fileVersion >= 0x0a010068)
            kStream.Read(eEmitterActiveKeyType);
        unsigned char size = DAT_145c0b7fe[eEmitterActiveKeyType];
        auto create = DAT_145c0ab50[eEmitterActiveKeyType];
        NiBoolKey* keys = create(kStream, uiNumEmitterActiveKeys);
        DAT_145c0b7b0[eEmitterActiveKeyType](keys, uiNumEmitterActiveKeys, size);
        FUN_141c70200(this, keys, uiNumEmitterActiveKeys, eEmitterActiveKeyType);
    }
}
}   // namespace f4m_141c6fac0

// @f4 0x141c6fc40
namespace f4m_141c6fc40 {
void FUN_141b94a50();

void FUN_141c6fc40(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c6fc40

// @f4 0x141c6fc50
namespace f4m_141c6fc50 {
void FUN_141b94a60();

void FUN_141c6fc50(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c6fc50

// @f4 0x141c6fc60
namespace f4m_141c6fc60 {
struct InputStream
{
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

struct Archive
{
    InputStream& Input() const
    {
        return **reinterpret_cast<InputStream* const*>(reinterpret_cast<const char*>(this) + 0x3a0);
    }

    void ReadUInt32(void* value) { Input().ReadUInt32(value); }
};

struct SerializedBuffer
{
    uint32_t count;
    void* entries;
    int32_t type;
};

struct SerializedRecord
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t recordFlags;
    SerializedBuffer primary;
    SerializedBuffer secondary;
};

typedef void (*BufferReader)(Archive*, void*, uint32_t);

struct BufferReaders
{
    BufferReader primary[30];
    BufferReader secondary[30];
};

extern BufferReaders DAT_145c0b5a0;
void FUN_141b94a80(SerializedRecord* record, Archive* archive);

void FUN_141c6fc60(SerializedRecord* record, Archive* archive)
{
    FUN_141b94a80(record, archive);

    archive->ReadUInt32(&record->primary.count);
    if (record->primary.count > 0)
    {
        archive->ReadUInt32(&record->primary.type);
        DAT_145c0b5a0.primary[record->primary.type](archive, record->primary.entries, record->primary.count);
    }

    archive->ReadUInt32(&record->secondary.count);
    for (uint32_t index = 0; index < record->secondary.count; ++index)
    {
        if (record->secondary.count)
        {
            archive->ReadUInt32(&record->secondary.type);
            DAT_145c0b5a0.secondary[record->secondary.type](archive, record->secondary.entries, record->secondary.count);
        }
    }
}
}   // namespace f4m_141c6fc60

// @f4 0x141c6fd80
namespace f4m_141c6fd80 {
// NiPSysEmitterCtlrData::IsEqual (vtable slot 31): equal when the base object
// data matches, the key counts, key type and key size are the same, and every
// birth-rate and visibility key compares equal with the key type's equal function.

struct NiAnimationKey;

typedef bool (*KeyEqualFunction)(NiAnimationKey* key, NiAnimationKey* other);

extern KeyEqualFunction DAT_145c0b000[];

struct NiPSysEmitterCtlrData
{
	char pad00[0x10];
	uint32_t numBirthRateKeys;      // +0x10
	char pad14[4];
	char* birthRateKeys;            // +0x18
	int32_t birthRateKeyType;       // +0x20
	uint8_t birthRateKeySize;       // +0x24
	char pad25[3];
	uint32_t numVisibilityKeys;     // +0x28
	char pad2C[4];
	char* visibilityKeys;           // +0x30
	char pad38[4];
	uint8_t visibilityKeySize;      // +0x3C
};

bool FUN_141b94a90(NiPSysEmitterCtlrData* self, NiPSysEmitterCtlrData* other);

bool FUN_141c6fd80(NiPSysEmitterCtlrData* self, NiPSysEmitterCtlrData* other)
{
	if (!FUN_141b94a90(self, other))
		return false;
	if (other->numBirthRateKeys != self->numBirthRateKeys)
		return false;
	if (other->birthRateKeyType != self->birthRateKeyType)
		return false;
	if (other->numVisibilityKeys != self->numVisibilityKeys)
		return false;
	if (other->birthRateKeySize != self->birthRateKeySize)
		return false;
	KeyEqualFunction equal = DAT_145c0b000[self->birthRateKeyType];
	for (unsigned int i = 0; i < self->numBirthRateKeys; ++i) {
		unsigned int offset = self->birthRateKeySize * i;
		if (!equal((NiAnimationKey*)(other->birthRateKeys + offset), (NiAnimationKey*)(self->birthRateKeys + offset)))
			return false;
	}
	for (unsigned int i = 0; i < self->numVisibilityKeys; ++i) {
		unsigned int offset = self->visibilityKeySize * i;
		if (!equal((NiAnimationKey*)(other->visibilityKeys + offset), (NiAnimationKey*)(self->visibilityKeys + offset)))
			return false;
	}
	return true;
}
}   // namespace f4m_141c6fd80

// @f4 0x141c6ffb0
namespace f4m_141c6ffb0 {
// One dynamic array: element count followed by its heap block.
struct Array {
    BSTArrayBase base;
    BSTArrayHeapAllocator alloc;
};

struct Owner {
    uint8_t pad0[0x10];
    Array a;
    Array b;
};

void FUN_141c2c4b0(int group, uint32_t column, void* item, uint32_t* count, float f1, float f2);

// FUN_141c6ffb0: runs the shared dispatcher over both arrays of the object.
void FUN_141c6ffb0(Owner* obj, float f1, float f2)
{
    if (obj->a.base.size > 0) {
        void* item = obj->a.alloc.data;
        FUN_141c2c4b0(0, obj->a.alloc.capacity, &item, &obj->a.base.size, f1, f2);
        obj->a.alloc.data = item;
    }
    if (obj->b.base.size > 0) {
        void* item = obj->b.alloc.data;
        FUN_141c2c4b0(5, obj->b.alloc.capacity, &item, &obj->b.base.size, f1, f2);
    }
}
}   // namespace f4m_141c6ffb0
