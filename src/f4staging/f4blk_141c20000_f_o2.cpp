// src/f4staging/f4blk_141c20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x141c2f000
namespace f4m_141c2f000 {
// src: PC_PDB_2019 0x141c2f000

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiAnimationKey
{
public:
    enum KeyType : int { NoKey };
    enum KeyContent { FloatKey, PosKey, RotKey };
    typedef void (*SaveFunction)(NiStream&, NiAnimationKey*, unsigned int);
};
extern "C" NiAnimationKey::SaveFunction DAT_145c0b5a0[][6];
class NiRotKey : public NiAnimationKey {};
class NiPosKey : public NiAnimationKey {};
class NiFloatKey : public NiAnimationKey {};
class NiTransformData : public NiObject
{
public:
    virtual void SaveBinary(NiStream& stream);
    unsigned short m_usNumRotKeys, m_usNumPosKeys, m_usNumScaleKeys;
    NiAnimationKey::KeyType m_eRotType, m_ePosType, m_eScaleType;
    unsigned char m_ucRotSize, m_ucPosSize, m_ucScaleSize;
    NiRotKey* m_pkRotKeys;
    NiPosKey* m_pkPosKeys;
    NiFloatKey* m_pkScaleKeys;
};
static_assert(sizeof(NiTransformData) == 64, "packet layout");

void NiTransformData::SaveBinary(NiStream& stream)
{
    NiObject::SaveBinary(stream);
    unsigned int uiNumKeys;
    uiNumKeys = m_usNumRotKeys;
    stream.m_pkOstr->Write(uiNumKeys);
    if (m_usNumRotKeys > 0)
    {
        stream.m_pkOstr->Write(m_eRotType);
        uiNumKeys = m_usNumRotKeys;
        DAT_145c0b5a0[NiAnimationKey::RotKey][m_eRotType](stream, m_pkRotKeys, uiNumKeys);
    }

    uiNumKeys = m_usNumPosKeys;
    stream.m_pkOstr->Write(uiNumKeys);
    if (m_usNumPosKeys > 0)
    {
        stream.m_pkOstr->Write(m_ePosType);
        uiNumKeys = m_usNumPosKeys;
        DAT_145c0b5a0[NiAnimationKey::PosKey][m_ePosType](stream, m_pkPosKeys, uiNumKeys);
    }

    uiNumKeys = m_usNumScaleKeys;
    stream.m_pkOstr->Write(uiNumKeys);
    if (m_usNumScaleKeys > 0)
    {
        stream.m_pkOstr->Write(m_eScaleType);
        uiNumKeys = m_usNumScaleKeys;
        DAT_145c0b5a0[NiAnimationKey::FloatKey][m_eScaleType](stream, m_pkScaleKeys, uiNumKeys);
    }
}
}   // namespace f4m_141c2f000

// @f4 0x141c2f170
namespace f4m_141c2f170 {
// src: PC_PDB_2019 0x141c2f170

// Base of the scene-graph objects; no data of its own.
class NiObject : public NiRefObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class NiAnimationKey
{
public:
    enum KeyType
    {
        LINEARKEY = 0,
        QUADRATICKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        CONSTKEY,
        NUMKEYTYPES
    };
};

class NiRotKey;
class NiPosKey;
class NiFloatKey;

// Comparison routine for one key type; the table holds one row of them per key array kind
// (float/scalar keys, position keys, rotation keys).
typedef bool (*NiKeyEqualFunc)(const void* pkKey0, const void* pkKey1);
extern NiKeyEqualFunc DAT_145c0b000[3][6];

class NiTransformData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    unsigned short m_usNumRotKeys;              // 0x10
    unsigned short m_usNumPosKeys;              // 0x12
    unsigned short m_usNumScaleKeys;            // 0x14
    NiAnimationKey::KeyType m_eRotType;         // 0x18
    NiAnimationKey::KeyType m_ePosType;         // 0x1c
    NiAnimationKey::KeyType m_eScaleType;       // 0x20
    unsigned char m_ucRotSize;                  // 0x24
    unsigned char m_ucPosSize;                  // 0x25
    unsigned char m_ucScaleSize;                // 0x26
    NiRotKey* m_pkRotKeys;                      // 0x28
    NiPosKey* m_pkPosKeys;                      // 0x30
    NiFloatKey* m_pkScaleKeys;                  // 0x38
};

// Two transform data blocks are equal when the animation description and every key match.
bool NiTransformData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiTransformData* pkOther = (NiTransformData*) pkObject;

    if (m_usNumRotKeys != pkOther->m_usNumRotKeys ||
        m_eRotType != pkOther->m_eRotType ||
        m_usNumPosKeys != pkOther->m_usNumPosKeys ||
        m_ePosType != pkOther->m_ePosType ||
        m_usNumScaleKeys != pkOther->m_usNumScaleKeys ||
        m_eScaleType != pkOther->m_eScaleType ||
        m_ucRotSize != pkOther->m_ucRotSize ||
        m_ucPosSize != pkOther->m_ucPosSize ||
        m_ucScaleSize != pkOther->m_ucScaleSize)
    {
        return false;
    }

    // The keys are packed arrays whose element size is only known at run time.
    NiKeyEqualFunc pfnRotEqual = DAT_145c0b000[2][m_eRotType];
    for (unsigned int uiIndex = 0; uiIndex < m_usNumRotKeys; uiIndex++)
    {
        if (!pfnRotEqual((const char*) m_pkRotKeys + uiIndex * m_ucRotSize,
                         (const char*) pkOther->m_pkRotKeys + uiIndex * m_ucRotSize))
            return false;
    }

    NiKeyEqualFunc pfnPosEqual = DAT_145c0b000[1][m_ePosType];
    for (unsigned int uiIndex = 0; uiIndex < m_usNumPosKeys; uiIndex++)
    {
        if (!pfnPosEqual((const char*) m_pkPosKeys + uiIndex * m_ucPosSize,
                         (const char*) pkOther->m_pkPosKeys + uiIndex * m_ucPosSize))
            return false;
    }

    NiKeyEqualFunc pfnScaleEqual = DAT_145c0b000[0][m_eScaleType];
    for (unsigned int uiIndex = 0; uiIndex < m_usNumScaleKeys; uiIndex++)
    {
        if (!pfnScaleEqual((const char*) m_pkScaleKeys + uiIndex * m_ucScaleSize,
                         (const char*) pkOther->m_pkScaleKeys + uiIndex * m_ucScaleSize))
            return false;
    }

    return true;
}
}   // namespace f4m_141c2f170

// @f4 0x141c2f3a0
namespace f4m_141c2f3a0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	unsigned short u14;
	char pad16[0x2];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned short u24;
	unsigned char u26;
	char pad27[0x1];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};
extern void* DAT_142e1f7e8[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c2f3a0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e1f7e8;
	apThis->u10 = 0;
	apThis->u28 = 0;
	apThis->u18 = 0;
	apThis->u24 = 0;
	apThis->u30 = 0;
	apThis->u14 = 0;
	apThis->u38 = 0;
	apThis->u20 = 0;
	apThis->u26 = 0;
	return apThis;
}
}   // namespace f4m_141c2f3a0

// @f4 0x141c2f3f0
namespace f4m_141c2f3f0 {
extern "C" {
extern void* DAT_142e1f7e8[];           // vtable of the transform data class
extern void* DAT_142c4cc38[];           // vtable of the reference-counted base
extern long DAT_145c08e70;              // live object counter
extern void (*DAT_145c0b360[])(void*);  // per-key-type dispatch table
void FUN_141c4e180(void* keys);
}

struct NiTransformData {
    void* vtable;                // 0x00
    uint8_t unk08[0x10];         // 0x08
    int rotationType;            // 0x18
    int translationType;         // 0x1c
    int scaleType;               // 0x20
    uint8_t unk24[0x04];         // 0x24
    void* rotationKeys;          // 0x28
    void* translationKeys;       // 0x30
    void* scaleKeys;             // 0x38
};

extern "C" void FUN_141c2f3f0(NiTransformData* self)
{
    void* rotationKeys = self->rotationKeys;
    self->vtable = DAT_142e1f7e8;
    if (rotationKeys) {
        if (self->rotationType == 4) {
            FUN_141c4e180(rotationKeys);
        }
        DAT_145c0b360[self->rotationType + 12](rotationKeys);
    }
    if (self->translationKeys) {
        DAT_145c0b360[self->translationType + 6](self->translationKeys);
    }
    if (self->scaleKeys) {
        DAT_145c0b360[self->scaleType](self->scaleKeys);
    }
    self->vtable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_141c2f3f0

// @f4 0x141c2f480
namespace f4m_141c2f480 {
struct Obj_141c2f480 {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[0x6];
    int32_t unk18;
    uint8_t unk1c[0x8];
    uint8_t unk24;
    uint8_t unk25[0x3];
    void* unk28;
};

typedef void (*FreeFn_141c2f480)(void*);
extern FreeFn_141c2f480 DAT_145c0b3c0[];
extern uint8_t DAT_145c0b7ec[];

void FUN_141c4e180(void* p);

void FUN_141c2f480(Obj_141c2f480* obj, void* data, uint32_t size, int32_t type)
{
    void* old = obj->unk28;
    if (old)
    {
        if (obj->unk18 == 4)
            FUN_141c4e180(old);
        DAT_145c0b3c0[obj->unk18](old);
    }

    uint8_t result;
    if (data && size)
    {
        obj->unk10 = (uint16_t)size;
        obj->unk28 = data;
        obj->unk18 = type;
        result = DAT_145c0b7ec[type];
    }
    else
    {
        result = 0;
        obj->unk10 = 0;
        obj->unk28 = 0;
        obj->unk18 = 0;
    }
    obj->unk24 = result;
}
}   // namespace f4m_141c2f480

// @f4 0x141c2f560
namespace f4m_141c2f560 {
typedef void (*ReleaseStorage)(void* storage);
extern ReleaseStorage const DAT_145c0b390[];
extern uint8_t const DAT_145c0b7e6[];

struct TypedStorage
{
    std::aligned_storage<0x10, 8>::type header;
    uint16_t storageFlags;
    uint16_t count;
    uint32_t capacity;
    uint32_t stride;
    int32_t format;
    uint32_t storageOffset;
    uint8_t storageKind;
    uint8_t elementSize;
    void* allocator;
    void* data;

    void FUN_141c2f560(void* replacement, uint32_t size, int32_t replacementFormat);
};

void TypedStorage::FUN_141c2f560(void* replacement, uint32_t size, int32_t replacementFormat)
{
    if (data)
    {
        DAT_145c0b390[format](data);
    }
    uint8_t newElementSize;
    if (replacement && size != 0)
    {
        count = static_cast<uint16_t>(size);
        data = replacement;
        format = replacementFormat;
        newElementSize = DAT_145c0b7e6[replacementFormat];
    }
    else
    {
        count = 0;
        data = 0;
        format = 0;
        newElementSize = 0;
    }
    elementSize = newElementSize;
}
}   // namespace f4m_141c2f560

// @f4 0x141c2f600
namespace f4m_141c2f600 {
// Position-key row of NiAnimationKey::ms_keysizes: bytes per key for each key type.
extern unsigned char DAT_145c0b7e6[];

struct NiPosKey;

// src: PDB 1.10.155
struct NiTransformData
{
	unsigned char pad00[0x12];
	unsigned __int16 m_usNumPosKeys;   // 0x12
	unsigned char pad14[0x08];
	int m_ePosType;                    // 0x1c
	unsigned char pad20[0x05];
	unsigned __int8 m_ucPosSize;       // 0x25
	unsigned char pad26[0x0a];
	NiPosKey *m_pkPosKeys;             // 0x30

	void SetPosAnim(NiPosKey *pkKeys, unsigned int uiNumKeys, int eType);
};

void NiTransformData::SetPosAnim(NiPosKey *pkKeys, unsigned int uiNumKeys, int eType)
{
	if (pkKeys != nullptr && uiNumKeys != 0)
	{
		m_pkPosKeys = pkKeys;
		m_usNumPosKeys = static_cast<unsigned __int16>(uiNumKeys);
		m_ePosType = eType;
		m_ucPosSize = DAT_145c0b7e6[eType];
	}
	else
	{
		m_usNumPosKeys = 0;
		m_pkPosKeys = nullptr;
		m_ePosType = 0;
		m_ucPosSize = 0;
	}
}
}   // namespace f4m_141c2f600

// @f4 0x141c2f640
namespace f4m_141c2f640 {
extern void (*DAT_145c0b360[])(void*);
extern uint8_t DAT_145c0b7e0[];

struct Block_141c2f640
{
    char pad00[0x14];
    uint16_t count;         // 0x14
    char pad16[0xa];
    int type;               // 0x20
    char pad24[2];
    uint8_t flag;           // 0x26
    char pad27[0x11];
    void* data;             // 0x38

    void FUN_141c2f640(void* newData, int newCount, int newType);
};

void Block_141c2f640::FUN_141c2f640(void* newData, int newCount, int newType)
{
    if (data)
        DAT_145c0b360[type](data);
    uint8_t f;
    if (newData && newCount)
    {
        count = newCount;
        data = newData;
        type = newType;
        f = DAT_145c0b7e0[newType];
    }
    else
    {
        f = 0;
        count = 0;
        data = 0;
        type = 0;
    }
    flag = f;
}
}   // namespace f4m_141c2f640

// @f4 0x141c2f6e0
namespace f4m_141c2f6e0 {
extern unsigned char DAT_145c0b7e0[];

struct Object
{
    uint8_t unknown000[0x14];
    uint16_t value;
    uint8_t unknown016[0xa];
    uint32_t index;
    uint8_t unknown024[0x2];
    uint8_t selection;
    uint8_t unknown027[0x11];
    void* pointer;
};

void FUN_141c2f6e0(Object* object, void* pointer, uint32_t value, int32_t index)
{
    if (pointer != nullptr && value != 0)
    {
        object->pointer = pointer;
        object->value = value;
        object->index = index;
        object->selection = DAT_145c0b7e0[index];
        return;
    }
    object->value = 0;
    object->pointer = nullptr;
    object->index = 0;
    object->selection = 0;
}
}   // namespace f4m_141c2f6e0

// @f4 0x141c2f720
namespace f4m_141c2f720 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NiTransformData;

struct NiTransformData
{
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
    unsigned short m14; // +0x14
    uint8_t pad16[0x2];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
};

void FUN_141c2c4b0(int, int, void*, void*, float, float);

// src: PC_PDB_2019 0x141c2f720
void NiTransformData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    int tmp;
    void* tmp2;
    if (this->m10 != 0)
    {
        int value = this->m18;
        tmp = this->m10;
        tmp2 = this->m28;
        FUN_141c2c4b0(2, value, &tmp2, &tmp, fStartTime, fEndTime);
        this->m10 = (*(unsigned short*)&tmp);
        this->m28 = tmp2;
    }
    if (this->m12 != 0)
    {
        int value2 = this->m1c;
        tmp = this->m12;
        tmp2 = this->m30;
        FUN_141c2c4b0(1, value2, &tmp2, &tmp, fStartTime, fEndTime);
        this->m12 = (*(unsigned short*)&tmp);
        this->m30 = tmp2;
    }
    if (this->m14 != 0)
    {
        int value3 = this->m20;
        tmp = this->m14;
        tmp2 = this->m38;
        FUN_141c2c4b0(0, value3, &tmp2, &tmp, fStartTime, fEndTime);
        this->m14 = (*(unsigned short*)&tmp);
        this->m38 = tmp2;
    }
}
}   // namespace f4m_141c2f720

// @f4 0x141c2f840
namespace f4m_141c2f840 {
// rewrite: frame (insights hand-0x142105bb0)

// src: PC_PDB_2019 0x141c2f840 (declaration types; members are read and written at byte offsets)

void FUN_141b94d80(uint8_t*, uint8_t*);
void FUN_141c2c070(int32_t, int32_t, uint8_t*, uint32_t, float, float, uint8_t*, uint8_t*);
void FUN_141c2f480(uint8_t*, uint8_t*, uint32_t, int32_t);
void FUN_141c2f560(uint8_t*, uint8_t*, uint32_t, int32_t);
void FUN_141c2f640(uint8_t*, uint8_t*, uint32_t, int32_t);

void FUN_141c2f840(uint8_t* self, float a1, float a2, uint8_t* a3)
{
    uint64_t l38;
    uint64_t l30[1];
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint16_t t1;
    uint64_t t2;
    int32_t r3;
    int32_t r4;
    uint64_t t5;
    int32_t r6;
    *(uint64_t*)((uint8_t*)l30) = (uint64_t)0;
    FUN_141b94d80(self, ((uint8_t*)l30));
    t0 = *(uint64_t*)((uint8_t*)l30);
    if ((t0 != (uint64_t)0)) {
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = *(uint16_t*)(self + 0x10);
    l38 = (uint64_t)0;
    h8 = 0;
    if (((uint16_t)t1 != (uint16_t)0x0)) {
        FUN_141c2c070(2, (int32_t)*(uint32_t*)(self + 0x18), (uint8_t*)*(uint64_t*)(self + 0x28), (uint32_t)(uint16_t)t1, a1, a2, (uint8_t*)(uint8_t*)&l38, (uint8_t*)(uint8_t*)&h8);
        FUN_141c2f480((uint8_t*)v0, (uint8_t*)l38, h8, (int32_t)*(uint32_t*)(self + 0x18));
    }
    if (((uint16_t)*(uint16_t*)(self + 0x12) != (uint16_t)0x0)) {
        FUN_141c2c070(1, (int32_t)*(uint32_t*)(self + 0x1c), (uint8_t*)*(uint64_t*)(self + 0x30), (uint32_t)(uint16_t)*(uint16_t*)(self + 0x12), a1, a2, (uint8_t*)(uint8_t*)&l38, (uint8_t*)(uint8_t*)&h8);
        FUN_141c2f560((uint8_t*)v0, (uint8_t*)l38, h8, (int32_t)*(uint32_t*)(self + 0x1c));
    }
    if (((uint16_t)*(uint16_t*)(self + 0x14) != (uint16_t)0x0)) {
        FUN_141c2c070(0, (int32_t)*(uint32_t*)(self + 0x20), (uint8_t*)*(uint64_t*)(self + 0x38), (uint32_t)(uint16_t)*(uint16_t*)(self + 0x14), a1, a2, (uint8_t*)(uint8_t*)&l38, (uint8_t*)(uint8_t*)&h8);
        FUN_141c2f640((uint8_t*)v0, (uint8_t*)l38, h8, (int32_t)*(uint32_t*)(self + 0x20));
    }
    t2 = *(uint64_t*)(a3);
    if ((t2 != v0)) {
        if ((v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)v0 + 0x8));
            v1 = v0;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(a3) = v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))(t2);
            }
        }
        v2 = v1;
    } else {
        v2 = v0;
    }
    if ((v2 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)v2 + 0x8));
        if ((r4 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v2) + 0x8))(v2);
        }
        v3 = v2;
    } else {
        v3 = (uint64_t)0;
    }
    t5 = *(uint64_t*)((uint8_t*)l30);
    if ((t5 != (uint64_t)0)) {
        r6 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8));
        if ((r6 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5) + 0x8))(t5);
        }
        v4 = t5;
    } else {
        v4 = (uint64_t)0;
    }
}
}   // namespace f4m_141c2f840

// @f4 0x141c2fa20
namespace f4m_141c2fa20 {
typedef void (*StoredCallback1)(uint64_t);
extern uint8_t DAT_145c0b3c0[];
void FUN_141c4e180(uint64_t);

void FUN_141c2fa20(int64_t argument1,int64_t argument2,uint64_t argument3,int argument4)



{

  if (argument2 != 0) {

    if (argument4 == 4) {

      FUN_141c4e180((uint64_t)(argument2));

    }

    (*reinterpret_cast<const StoredCallback1*>(((int64_t)*(int *)(argument1 + 0x18) * 8 + reinterpret_cast<uintptr_t>(DAT_145c0b3c0))))((uint64_t)(argument2));

  }

  return;

}
}   // namespace f4m_141c2fa20

// @f4 0x141c2fa70
namespace f4m_141c2fa70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2f2d0();

void FUN_141c2fa70(void)
{
    FUN_141c2f2d0();
    return;
}
}   // namespace f4m_141c2fa70

// @f4 0x141c2fa80
namespace f4m_141c2fa80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c2f3f0(void*, int);

void* FUN_141c2fa80(void* apArg1, int apArg2)
{
    FUN_141c2f3f0(apArg1, apArg2);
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
}   // namespace f4m_141c2fa80

// @f4 0x141c2fb70
namespace f4m_141c2fb70 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b8a8;

class NiTransformData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTransformData::GetRTTI() const
{
    return &DAT_145c0b8a8;
}
}   // namespace f4m_141c2fb70

// @f4 0x141c2fb80
namespace f4m_141c2fb80 {
extern void* DAT_145c0b5d0[];

void* FUN_141c2fb80(int32_t index)
{
    return DAT_145c0b5d0[index];
}
}   // namespace f4m_141c2fb80

// @f4 0x141c2fb90
namespace f4m_141c2fb90 {
extern void* DAT_145c0b600[];

void* FUN_141c2fb90(int32_t index)
{
    return DAT_145c0b600[index];
}
}   // namespace f4m_141c2fb90

// @f4 0x141c2fba0
namespace f4m_141c2fba0 {
class StreamReader_141c2fba0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141c2fba0 {
public:
    uint64_t unk000[115];
    StreamReader_141c2fba0* reader;
};

typedef void* (*MakeFunc_141c2fba0)(Stream_141c2fba0*, uint32_t);
typedef void (*FillFunc_141c2fba0)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t DAT_145c0b7e6;
extern void* DAT_145c0aa90;
extern void* DAT_145c0b6f0;

void FUN_141b94a40(void* self, Stream_141c2fba0* stream);

struct Value_141c2fba0 {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void FUN_141c2fef0(Value_141c2fba0* value, void* data, int count, int type);

static inline void ReadBytes_141c2fba0(Stream_141c2fba0* stream, void* buffer, uint32_t size)
{
    StreamReader_141c2fba0* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void FUN_141c2fba0(Value_141c2fba0* self, Stream_141c2fba0* stream)
{
    int type;
    uint32_t count;

    FUN_141b94a40(self, stream);
    ReadBytes_141c2fba0(stream, &count, 4);
    if (count > 0) {
        ReadBytes_141c2fba0(stream, &type, 4);
        self->unk24 = (&DAT_145c0b7e6)[type];
        MakeFunc_141c2fba0 make = reinterpret_cast<MakeFunc_141c2fba0*>(&DAT_145c0aa90)[type];
        void* data = make(stream, count);
        reinterpret_cast<FillFunc_141c2fba0*>(&DAT_145c0b6f0)[type](data, count, self->unk24);
        FUN_141c2fef0(self, data, count, type);
    }
}
}   // namespace f4m_141c2fba0

// @f4 0x141c2fc70
namespace f4m_141c2fc70 {
void FUN_141b94a50();

void FUN_141c2fc70(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c2fc70

// @f4 0x141c2fc80
namespace f4m_141c2fc80 {
void FUN_141b94a60();

void FUN_141c2fc80(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c2fc80

// @f4 0x141c2fc90
namespace f4m_141c2fc90 {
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
struct NiPosDataSaveKey;
typedef void (*NiPosDataKeySave)(PairStream& stream, NiPosDataSaveKey* keys, unsigned int count);

extern NiPosDataKeySave DAT_145c0b5d0[];  // the save function for each key type

// src: RTTI (.?AVNiPosData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiPosDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiPosDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void FUN_141b94a80(NiPosDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiPosData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiPosDataSaveView* data, PairStream& stream)
{
    FUN_141b94a80(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        DAT_145c0b5d0[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace f4m_141c2fc90

// @f4 0x141c2fd40
namespace f4m_141c2fd40 {
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiPosDataKey;
typedef bool (*NiPosDataKeyEqual)(const NiPosDataKey& key, const NiPosDataKey& other);

extern NiPosDataKeyEqual DAT_145c0b030[];  // NiPosKey's equality function for each key type

// src: RTTI (.?AVNiPosData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiPosDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool FUN_141b94a90(NiPosDataView* data, NiPosDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiPosDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiPosDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiPosData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiPosDataView* data, NiPosDataView* other)
{
    if (!FUN_141b94a90(data, other)) {
        return false;
    }
    if (data->numKeys != other->numKeys || data->keyType != other->keyType || data->keySize != other->keySize) {
        return false;
    }
    NiPosDataKeyEqual equal = DAT_145c0b030[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(other->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c2fd40

// @f4 0x141c2fde0
namespace f4m_141c2fde0 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

struct NiPosData {
    void* vtable;
    void* base;
    uint32_t a;
    uint8_t pad14[0x4];
    uint64_t b;
    uint32_t c;
    uint8_t d;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142e1d818[];
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_141b94ee0(void*) throw();
void FUN_141b0f450(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

void* FUN_141c2fde0()
{
    ContextGuard guard(0x74);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    NiPosData* obj = (NiPosData*)DAT_1438cc980.Allocate(0x28, 0, false);
    if (obj)
    {
        FUN_141b94ee0(obj);
        ((void**)obj)[0] = (void*)DAT_142e1d818;
        obj->a = 0;
        obj->b = 0;
        obj->c = 0;
        obj->d = 0;
        return obj;
    }
    return obj;
}
}   // namespace f4m_141c2fde0

// @f4 0x141c2fef0
#pragma push_macro("ms_deletes")
#pragma push_macro("ms_keysizes")
namespace f4m_141c2fef0 {
// NiPosData::ReplaceAnim // src: PC_PDB_2019 0x141c2fef0
// Replaces the position key array of the data block. The per-key-type delete helpers and key sizes are
// static tables of NiAnimationKey, addressed relative to the module base.

extern "C" char __ImageBase;

// src: PDB 1.10.155
class NiAnimationKey
{
public:
    enum KeyType : int
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };
};

// src: PDB 1.10.155
struct NiPosKey;

// src: PDB 1.10.155
struct NiRefObject
{
    void* m_pkVTable;
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155
struct NiObject : NiRefObject
{
};

// src: PDB 1.10.155
struct NiPosData : NiObject
{
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned __int8 m_ucKeySize;

    void ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

typedef void (*KeyDeleteFunc)(NiPosKey*);

// NiAnimationKey::ms_deletes / ms_keysizes: one delete helper (stride 8) and one key size per key type
#define ms_deletes ((KeyDeleteFunc*)((char*)&__ImageBase + 0x5C0B390))
#define ms_keysizes ((const unsigned char*)&__ImageBase + 0x5C0B7E6)

void NiPosData::ReplaceAnim(NiPosKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkKeys)
        ms_deletes[m_eType](m_pkKeys);

    if (pkKeys && uiNumKeys)
    {
        m_ucKeySize = ms_keysizes[eType];
        m_uiNumKeys = uiNumKeys;
        m_pkKeys = pkKeys;
        m_eType = eType;
    }
    else
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = NiAnimationKey::NOINTERP;
        m_ucKeySize = 0;
    }
}
}   // namespace f4m_141c2fef0
#pragma pop_macro("ms_deletes")
#pragma pop_macro("ms_keysizes")

// @f4 0x141c2ff80
namespace f4m_141c2ff80 {
// src: RTTI (NiPosData vtable in the neighbouring destructor); Gamebryo NiPosData::SetAnim
// Key size in bytes for each NiAnimationKey::KeyType.
extern const unsigned char DAT_145c0b7e6[];

class NiPosData : public NiRefObject
{
public:
    void SetAnim(void* pkKeys, unsigned int uiNumKeys, int eType);

    unsigned int m_uiNumKeys;    // 10
    void* m_pkKeys;              // 18
    int m_eType;                 // 20
    unsigned char m_ucKeySize;   // 24
};

void NiPosData::SetAnim(void* pkKeys, unsigned int uiNumKeys, int eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumKeys = 0;
        m_pkKeys = 0;
        m_eType = 0;
        m_ucKeySize = 0;
        return;
    }

    m_ucKeySize = DAT_145c0b7e6[eType];
    m_uiNumKeys = uiNumKeys;
    m_pkKeys = pkKeys;
    m_eType = eType;
}
}   // namespace f4m_141c2ff80

// @f4 0x141c2ffc0
namespace f4m_141c2ffc0 {
uint64_t FUN_141c2c4b0(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

void FUN_141c2ffc0(uint64_t arg1, float arg2, float arg3)
{
    uint64_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 <= 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    outputValue1 = value2;
    FUN_141c2c4b0(1, value3, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10, arg2, arg3);
    const uint64_t value6 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value6;
    return;
}
}   // namespace f4m_141c2ffc0
