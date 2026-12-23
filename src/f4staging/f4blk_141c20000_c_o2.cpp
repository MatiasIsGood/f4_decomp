// src/f4staging/f4blk_141c20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c2c060
namespace f4m_141c2c060 {
// Does nothing (an empty override or callback).
void FUN_141c2c060()
{
}
}   // namespace f4m_141c2c060

// @f4 0x141c2c610
namespace f4m_141c2c610 {
// Base of every animation keyframe: keys of one type are stored back to back,
// each ucSize bytes long, starting with the key time.
class NiAnimationKey
{
public:
    float GetTime() const { return m_fTime; }

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    static bool OkayToInsert(float fTime, NiAnimationKey const* pkKeys,
        unsigned int uiNumKeys, unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// Finds where a key at fTime would go in the sorted key array; refuses a
// time that is already present.
// src: PC_PDB_2019 0x141c2c610
bool NiAnimationKey::OkayToInsert(float fTime, NiAnimationKey const* pkKeys,
    unsigned int uiNumKeys, unsigned int& uiInsertAt, unsigned char ucSize)
{
    bool bOkay = true;
    for (uiInsertAt = 0; uiInsertAt < uiNumKeys; uiInsertAt++)
    {
        NiAnimationKey* pkKey = pkKeys->GetKeyAt(uiInsertAt, ucSize);
        if (fTime > pkKey->GetTime())
            continue;
        if (fTime >= pkKey->GetTime())
            bOkay = false;
        break;
    }
    return bOkay;
}
}   // namespace f4m_141c2c610

// @f4 0x141c2c670
namespace f4m_141c2c670 {
struct NiFloatKey;
struct NiQuaternion
{
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion(float fW, float fX, float fY, float fZ);
};

class NiEulerRotKey
{
    float m_fPad;
    NiQuaternion m_kRot;
    unsigned int m_uiNumKeys[3];
    unsigned int m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
public:
    NiEulerRotKey();
};

// src: PC_PDB_2019 0x141c2c670
NiEulerRotKey::NiEulerRotKey() : m_fPad(-1.0f), m_kRot(0.0f, 0.0f, 0.0f, 0.0f)
{
    m_uiNumKeys[0] = 0;
    m_uiNumKeys[1] = 0;
    m_uiNumKeys[2] = 0;
    m_eType[0] = 0;
    m_apkKeys[0] = 0;
    m_apkKeys[1] = 0;
    m_apkKeys[2] = 0;
    m_eType[1] = 0;
    m_eType[2] = 0;
    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;
    m_ucSizes[0] = 0;
    m_ucSizes[1] = 0;
    m_ucSizes[2] = 0;
}
}   // namespace f4m_141c2c670

// @f4 0x141c2c6d0
namespace f4m_141c2c6d0 {
void FUN_141ba8a70(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* FUN_141c2c6d0(Object* object)
{
    object->unknown000 = -1.0f;
    FUN_141ba8a70(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace f4m_141c2c6d0

// @f4 0x141c2c720
namespace f4m_141c2c720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c2c720(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)apArg1 - 8, 0);
        }
        return (uint8_t*)apArg1 - 8;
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
}   // namespace f4m_141c2c720

// @f4 0x141c2c840
namespace f4m_141c2c840 {
extern "C" unsigned char DAT_145c0b7e0[];

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
    static unsigned char GetKeySize(KeyType eType) { return DAT_145c0b7e0[eType]; }
    float m_fValue;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;
};

class NiEulerRotKey : public NiRotKey {
public:
    void Initialize(NiFloatKey* pkX, unsigned int uiNumX, NiAnimationKey::KeyType eTypeX,
        NiFloatKey* pkY, unsigned int uiNumY, NiAnimationKey::KeyType eTypeY,
        NiFloatKey* pkZ, unsigned int uiNumZ, NiAnimationKey::KeyType eTypeZ);
    void CleanUp();

    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c2c840
void NiEulerRotKey::Initialize(NiFloatKey* pkX, unsigned int uiNumX, NiAnimationKey::KeyType eTypeX,
    NiFloatKey* pkY, unsigned int uiNumY, NiAnimationKey::KeyType eTypeY,
    NiFloatKey* pkZ, unsigned int uiNumZ, NiAnimationKey::KeyType eTypeZ)
{
    CleanUp();

    m_uiNumKeys[0] = uiNumX;
    m_apkKeys[0] = pkX;
    m_eType[0] = eTypeX;
    m_uiNumKeys[1] = uiNumY;
    m_apkKeys[1] = pkY;
    m_eType[1] = eTypeY;
    m_uiNumKeys[2] = uiNumZ;
    m_apkKeys[2] = pkZ;
    m_eType[2] = eTypeZ;

    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;

    for (unsigned char uc = 0; uc < 3; uc++) {
        if (m_uiNumKeys[uc])
            m_ucSizes[uc] = NiFloatKey::GetKeySize(m_eType[uc]);
        else
            m_ucSizes[uc] = 0;
    }
}
}   // namespace f4m_141c2c840

// @f4 0x141c2c970
namespace f4m_141c2c970 {
void FUN_141c2bcc0();

void FUN_141c2c970(void)
{
    FUN_141c2bcc0();
    return;
}
}   // namespace f4m_141c2c970

// @f4 0x141c2c980
namespace f4m_141c2c980 {
void FUN_141c2bcd0();

void FUN_141c2c980(void)
{
    FUN_141c2bcd0();
    return;
}
}   // namespace f4m_141c2c980

// @f4 0x141c2c990
namespace f4m_141c2c990 {
// src: PC_PDB_2019 0x141c2c990
class NiStream;

class NiInterpolator
{
public:
    virtual void LinkObject(NiStream& kStream);
};

class NiKeyBasedInterpolator : public NiInterpolator
{
public:
    virtual void SaveBinary(NiStream& kStream);
};

// src: PC_PDB_2019 0x141c2c990
void NiKeyBasedInterpolator::SaveBinary(NiStream& kStream)
{
    NiInterpolator::LinkObject(kStream);
}
}   // namespace f4m_141c2c990

// @f4 0x141c2c9a0
namespace f4m_141c2c9a0 {
void FUN_141c2bcf0();

void FUN_141c2c9a0(void)
{
    FUN_141c2bcf0();
    return;
}
}   // namespace f4m_141c2c9a0

// @f4 0x141c2c9b0
namespace f4m_141c2c9b0 {
void FUN_141c2bd00();

void FUN_141c2c9b0(void)
{
    FUN_141c2bd00();
    return;
}
}   // namespace f4m_141c2c9b0

// @f4 0x141c2c9c0
namespace f4m_141c2c9c0 {
void FUN_141c2bd10();

void FUN_141c2c9c0(void)
{
    FUN_141c2bd10();
    return;
}
}   // namespace f4m_141c2c9c0

// @f4 0x141c2c9d0
namespace f4m_141c2c9d0 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142e1f558;
extern "C" void FUN_141c2bd20(Obj*);
void FUN_141c2c9d0(Obj* self) { self->m_value = &DAT_142e1f558; FUN_141c2bd20(self); }
}   // namespace f4m_141c2c9d0

// @f4 0x141c2c9f0
namespace f4m_141c2c9f0 {
// Returns the number of bytes the keys of one channel of a key-based interpolator occupy.

// Key data returned for channels of key type 4: three sub-arrays, each a count and a per-item size.
struct UnkKeyData {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t counts[3];
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t sizes[3];
};

// src: PC_PDB_2019 (class name)
class NiKeyBasedInterpolator {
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
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual uint16_t GetKeyChannelCount() const;
    virtual uint32_t GetKeyCount(uint16_t channel) const;
    virtual uint32_t GetKeyType(uint16_t channel) const;
    virtual uint32_t GetKeyContent(uint16_t channel) const;
    virtual UnkKeyData* GetKeyArray(uint16_t channel) const;
    virtual uint8_t GetKeyStride(uint16_t channel) const;

    uint32_t GetAllocatedSize(uint16_t channel) const;
};

// src: PC_PDB_2019 0x141c2c9f0
uint32_t NiKeyBasedInterpolator::GetAllocatedSize(uint16_t channel) const
{
    if (GetKeyType(channel) == 4) {
        UnkKeyData* data = GetKeyArray(channel);
        uint32_t size = 0;
        if (data) {
            size = 0x58;
            for (uint8_t i = 0; i < 3; ++i) {
                size += data->sizes[i] * data->counts[i];
            }
        }
        return size;
    }
    return GetKeyStride(channel) * GetKeyCount(channel);
}
}   // namespace f4m_141c2c9f0

// @f4 0x141c2caa0
namespace f4m_141c2caa0 {
// The address of one key: the channel's key array (slot 0x40) plus the index times the channel's key size (slot
// 0x41, read first).
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-in until include/ has the type; its name is our own word, the virtual slots are named by their
// offsets.
class KeyOwner
{
public:
    virtual ~KeyOwner();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual uint8_t* unknown200(uint16_t channel) const;
    virtual uint8_t unknown208(uint16_t channel) const;

    uint8_t* FUN_141c2caa0(uint32_t index, uint16_t channel) const;
};

uint8_t* KeyOwner::FUN_141c2caa0(uint32_t index, uint16_t channel) const
{
    const uint8_t keySize = unknown208(channel);
    return unknown200(channel) + index * keySize;
}
}   // namespace f4m_141c2caa0

// @f4 0x141c2cb00
namespace f4m_141c2cb00 {
class Obj_141c2cb00
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual int GetA(uint16_t k);   // 61
    virtual int GetB(uint16_t k);   // 62
    virtual int GetC(uint16_t k);   // 63
    virtual void* GetPtr(uint16_t k);   // 64
    virtual uint8_t GetFlag(uint16_t k);   // 65

    int FUN_141c2cb00(uint16_t k);
};

extern int (*DAT_145c0b6c0[])(void* p, int a, uint8_t flag);

int Obj_141c2cb00::FUN_141c2cb00(uint16_t k)
{
    int a = GetA(k);
    int b = GetB(k);
    uint8_t flag = GetFlag(k);
    void* p = GetPtr(k);
    int c = GetC(k);
    return DAT_145c0b6c0[b + (int64_t)c * 6](p, a, flag);
}
}   // namespace f4m_141c2cb00

// @f4 0x141c2cbc0
namespace f4m_141c2cbc0 {
struct Iface_141c2cbc0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual uint32_t Get1e8(uint16_t id);
    virtual uint32_t Get1f0(uint16_t id);
    virtual void v63a();
    virtual uint32_t Get200(uint16_t id);
    virtual uint8_t Get208(uint16_t id);
};

uint32_t FUN_141c2cbc0(Iface_141c2cbc0* self, uint32_t* a, uint32_t* b, uint8_t* c, uint16_t id)
{
    *a = self->Get1e8(id);
    *b = self->Get1f0(id);
    *c = self->Get208(id);
    return self->Get200(id);
}
}   // namespace f4m_141c2cbc0

// @f4 0x141c2cc50
namespace f4m_141c2cc50 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e1f558[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c2cc50();
};
// Base class constructor.
void FUN_141c2bee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c2cc50()
{
    FUN_141c2bee0(this);
    vftable = DAT_142e1f558;
    return this;
}
}   // namespace f4m_141c2cc50

// @f4 0x141c2cc80
namespace f4m_141c2cc80 {
// Vertex data provider: per-channel count, format, data and stride.
class VertexSource
{
public:
    virtual ~VertexSource();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual uint32_t GetVertexCount(uint16_t channel);
    virtual uint32_t GetChannelFormat(uint16_t channel);
    virtual void Slot63();
    virtual const uint8_t* GetChannelData(uint16_t channel);
    virtual uint8_t GetChannelStride(uint16_t channel);

    // Address of vertex index in channel.
    const uint8_t* GetElement(uint16_t channel, uint32_t index)
    {
        uint8_t stride = GetChannelStride(channel);
        return GetChannelData(channel) + index * stride;
    }

    void FUN_141c2cc80(uint16_t channel, float* minValue, float* maxValue);
};

void FUN_141c4e270(const uint8_t* first, float* minValue, float* maxValue);

// Range of a channel: the first and last vertex values (format 4 is decoded separately); stays inverted when empty.
void VertexSource::FUN_141c2cc80(uint16_t channel, float* minValue, float* maxValue)
{
    *minValue = 3.402823466e+38f;
    *maxValue = -3.402823466e+38f;
    uint32_t count = GetVertexCount(channel);
    if (count)
    {
        const uint8_t* first = GetElement(channel, 0);
        const uint8_t* last = GetElement(channel, count - 1);
        if (first && last)
        {
            if (GetChannelFormat(channel) == 4)
            {
                FUN_141c4e270(first, minValue, maxValue);
            }
            else
            {
                *minValue = *reinterpret_cast<const float*>(first);
                *maxValue = *reinterpret_cast<const float*>(last);
            }
        }
    }
}
}   // namespace f4m_141c2cc80

// @f4 0x141c2cef0
namespace f4m_141c2cef0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

extern const void* DAT_142e1f558[];

struct NiKeyBasedInterpolator
{
    const void* dispatch;
    NiKeyBasedInterpolator* FUN_141c2cef0(uint32_t flags);
};

void FUN_141c2bd20(NiKeyBasedInterpolator* interpolator);

NiKeyBasedInterpolator* NiKeyBasedInterpolator::FUN_141c2cef0(uint32_t flags)
{
    dispatch = DAT_142e1f558;
    FUN_141c2bd20(this);
    if (flags & 1)
        FreeAllocation(this);
    return this;
}
}   // namespace f4m_141c2cef0

// @f4 0x141c2cf60
namespace f4m_141c2cf60 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b818;

class NiKeyBasedInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiKeyBasedInterpolator::GetRTTI() const
{
    return &DAT_145c0b818;
}
}   // namespace f4m_141c2cf60

// @f4 0x141c2cf70
namespace f4m_141c2cf70 {
extern uint8_t DAT_145c0b831;
extern unsigned char DAT_141c2d0a0[];
extern uint64_t DAT_145c0aa60;
extern unsigned char DAT_141c2d100[];
extern uint8_t DAT_145c0b7e0;
extern uint64_t DAT_145c0b5a0;
extern unsigned char DAT_141c2d430[];
extern uint64_t DAT_145c0ab80;
extern uint64_t DAT_145c0b120;
extern unsigned char DAT_141c2d440[];
extern uint64_t DAT_145c0adc0;
extern uint64_t DAT_145c0b240;
extern unsigned char DAT_141c2d450[];
extern uint64_t DAT_145c0aee0;
extern uint64_t DAT_145c0b360;
extern unsigned char DAT_141c2d160[];
extern uint64_t DAT_145c0b480;
extern uint64_t DAT_145c0aca0;
extern unsigned char DAT_141c2d170[];
extern uint64_t DAT_145c0b000;
extern unsigned char DAT_141c2d460[];
extern uint64_t DAT_145c0b6c0;

uint32_t FUN_141c2cf70()
{
    const uint8_t value1 = DAT_145c0b831;
    if (!(value1 == 0)) {
        return 0;
    }
    DAT_145c0b831 = 1;
    DAT_145c0aa60 = reinterpret_cast<uintptr_t>(DAT_141c2d0a0);
    DAT_145c0b7e0 = 8;
    DAT_145c0b5a0 = reinterpret_cast<uintptr_t>(DAT_141c2d100);
    DAT_145c0ab80 = static_cast<uint64_t>(0);
    DAT_145c0b120 = reinterpret_cast<uintptr_t>(DAT_141c2d430);
    DAT_145c0adc0 = static_cast<uint64_t>(0);
    DAT_145c0b240 = reinterpret_cast<uintptr_t>(DAT_141c2d440);
    DAT_145c0aee0 = static_cast<uint64_t>(0);
    DAT_145c0b360 = reinterpret_cast<uintptr_t>(DAT_141c2d450);
    DAT_145c0b480 = static_cast<uint64_t>(0);
    DAT_145c0aca0 = reinterpret_cast<uintptr_t>(DAT_141c2d160);
    DAT_145c0b000 = reinterpret_cast<uintptr_t>(DAT_141c2d170);
    DAT_145c0b6c0 = reinterpret_cast<uintptr_t>(DAT_141c2d460);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c2cf70
