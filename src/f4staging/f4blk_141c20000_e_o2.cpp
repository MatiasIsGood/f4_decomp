// src/f4staging/f4blk_141c20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c2e340
namespace f4m_141c2e340 {
// src: PC_PDB_2019 0x141c2e340
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) : m_fW(fW), m_fX(fX), m_fY(fY), m_fZ(fZ) {}

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiQuaternion::IDENTITY
extern const NiQuaternion DAT_145c0b868;

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    float GetTime() const { return m_fTime; }

    float m_fTime;
};

class NiRotKey : public NiAnimationKey
{
public:
    const NiQuaternion& GetQuaternion() const { return m_quat; }
    NiRotKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiRotKey*)((char*)this + uiIndex * ucKeySize);
    }

    static NiQuaternion GenInterp(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);
    static NiQuaternion GenInterpDefault(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);

    NiQuaternion m_quat;
};

NiQuaternion NiRotKey::GenInterpDefault(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
    unsigned char ucSize)
{
    if (uiNumKeys)
    {
        if (!(fTime >= pkKeys->GetTime()))
            return pkKeys->GetQuaternion();

        if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetQuaternion();

        unsigned int uiLastIdx = 0;
        return GenInterp(fTime, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
    }

    return DAT_145c0b868;
}
}   // namespace f4m_141c2e340

// @f4 0x141c2e420
namespace f4m_141c2e420 {
extern int DAT_145c0b858;
int FUN_141c2dbf0(void*);

void* FUN_141c2e420(void* apArg1)
{
    DAT_145c0b858 = FUN_141c2dbf0(apArg1);
    return apArg1;
}
}   // namespace f4m_141c2e420

// @f4 0x141c2e440
namespace f4m_141c2e440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2e440()
{
}
}   // namespace f4m_141c2e440

// @f4 0x141c2e450
namespace f4m_141c2e450 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int FUN_141c2e450()
{
    return 0;
}
}   // namespace f4m_141c2e450

// @f4 0x141c2e460
namespace f4m_141c2e460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2e460()
{
}
}   // namespace f4m_141c2e460

// @f4 0x141c2e480
namespace f4m_141c2e480 {
typedef void (*Handler_141c2e480)();

extern uint8_t DAT_145c0b89c;
extern uint8_t DAT_145c0b7e6;
extern void* DAT_145c0aa90;
extern void* DAT_145c0b4b0;
extern void* DAT_145c0b5d0;
extern void* DAT_145c0b150;
extern void* DAT_145c0b270;
extern void* DAT_145c0b390;
extern void* DAT_145c0abb0;
extern void* DAT_145c0acd0;
extern void* DAT_145c0adf0;
extern void* DAT_145c0af10;
extern void* DAT_145c0b030;
extern void* DAT_145c0b6f0;

int FUN_141c2e5e0();
void FUN_141c2e680();
extern uint8_t DAT_141c2e630[];
extern uint8_t DAT_141c2ed00[];
extern uint8_t DAT_141c2ed10[];
extern uint8_t DAT_141c2ed20[];
extern uint8_t DAT_141c2ecf0[];
extern uint8_t DAT_141c2ed70[];
extern uint8_t DAT_141c2eda0[];
extern uint8_t DAT_141c2edd0[];
extern uint8_t DAT_141c2ed30[];

// Fills the dispatch tables once; returns 1 when this call did the setup.
int FUN_141c2e480()
{
    if (DAT_145c0b89c)
        return 0;
    DAT_145c0b89c = 1;
    DAT_145c0b7e6 = 0x10;
    DAT_145c0aa90 = (void*)FUN_141c2e5e0;
    DAT_145c0b4b0 = 0;
    DAT_145c0b5d0 = DAT_141c2e630;
    DAT_145c0b150 = DAT_141c2ed00;
    DAT_145c0b270 = DAT_141c2ed10;
    DAT_145c0b390 = DAT_141c2ed20;
    DAT_145c0abb0 = DAT_141c2ecf0;
    DAT_145c0acd0 = DAT_141c2ed70;
    DAT_145c0adf0 = DAT_141c2eda0;
    DAT_145c0af10 = DAT_141c2edd0;
    DAT_145c0b030 = (void*)FUN_141c2e680;
    DAT_145c0b6f0 = DAT_141c2ed30;
    return 1;
}
}   // namespace f4m_141c2e480

// @f4 0x141c2e550
namespace f4m_141c2e550 {
extern void* DAT_145c0ab80[];
extern char DAT_141c2ecf0[];
extern unsigned __int64 DAT_145c0b480[];
extern void* DAT_145c0aca0[];
extern char DAT_141c2ed70[];
extern void* DAT_145c0adc0[];
extern char DAT_141c2eda0[];
extern void* DAT_145c0aee0[];
extern char DAT_141c2edd0[];
extern void* DAT_145c0b000[];
extern void* DAT_145c0b6c0[];
extern char DAT_141c2ed30[];
void FUN_141c2e680();

void FUN_141c2e550(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c2ecf0;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c2ed70;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c2eda0;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c2edd0;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c2e680;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c2ed30;
}
}   // namespace f4m_141c2e550

// @f4 0x141c2e5e0
namespace f4m_141c2e5e0 {
// Reports that no special handling is requested.
int FUN_141c2e5e0()
{
    return 0;
}
}   // namespace f4m_141c2e5e0

// @f4 0x141c2e5f0
namespace f4m_141c2e5f0 {
struct Object;

struct Member4_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
};

void FUN_141c2bf90();
void FUN_141b8f960(void*, unsigned __int64);

void FUN_141c2e5f0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141c2bf90();
	FUN_141b8f960(&apThis->k4, auiArg1);
}
}   // namespace f4m_141c2e5f0

// @f4 0x141c2e630
namespace f4m_141c2e630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2e630()
{
}
}   // namespace f4m_141c2e630

// @f4 0x141c2e640
namespace f4m_141c2e640 {
struct Arg1;

struct Member4_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
};

void FUN_141c2bfd0();
void FUN_141b8f9f0(void*, unsigned __int64);

void FUN_141c2e640(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_141c2bfd0();
	FUN_141b8f9f0(&apArg1->k4, auiArg0);
}
}   // namespace f4m_141c2e640

// @f4 0x141c2ebf0
namespace f4m_141c2ebf0 {
struct Vec3_141c2ebf0
{
    float x, y, z;
};

struct Key_141c2ebf0
{
    float time;
    float x, y, z;
};

extern float DAT_145c0b890;
extern float DAT_145c0b894;
extern float DAT_145c0b898;

Vec3_141c2ebf0* FUN_141c2e6f0(Vec3_141c2ebf0* out, float t, const char* keys, uint32_t a, uint32_t count, uint32_t* index, uint8_t stride);

Vec3_141c2ebf0* FUN_141c2ebf0(Vec3_141c2ebf0* out, float t, const char* keys, uint32_t a, uint32_t count, uint8_t stride)
{
    if (count != 0)
    {
        const Key_141c2ebf0* first = (const Key_141c2ebf0*)keys;
        if (!(t >= first->time))
        {
            out->x = first->x;
            out->y = first->y;
            out->z = first->z;
            return out;
        }
        uint32_t offset = (count - 1) * stride;
        if (t > ((const Key_141c2ebf0*)(keys + offset))->time)
        {
            out->x = ((const Key_141c2ebf0*)(keys + offset))->x;
            out->y = ((const Key_141c2ebf0*)(keys + offset))->y;
            out->z = ((const Key_141c2ebf0*)(keys + offset))->z;
            return out;
        }
        uint32_t index = 0;
        FUN_141c2e6f0(out, t, keys, a, count, &index, stride);
        return out;
    }
    out->x = DAT_145c0b890;
    out->y = DAT_145c0b894;
    out->z = DAT_145c0b898;
    return out;
}
}   // namespace f4m_141c2ebf0

// @f4 0x141c2ecd0
namespace f4m_141c2ecd0 {
extern int DAT_145c0b880;
int FUN_141c2e480(void*);

void* FUN_141c2ecd0(void* apArg1)
{
    DAT_145c0b880 = FUN_141c2e480(apArg1);
    return apArg1;
}
}   // namespace f4m_141c2ecd0

// @f4 0x141c2ecf0
namespace f4m_141c2ecf0 {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float FUN_141c2ecf0()
{
    return 0.0f;
}
}   // namespace f4m_141c2ecf0

// @f4 0x141c2ed00
namespace f4m_141c2ed00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2ed00()
{
}
}   // namespace f4m_141c2ed00

// @f4 0x141c2ed10
namespace f4m_141c2ed10 {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int FUN_141c2ed10()
{
    return 0;
}
}   // namespace f4m_141c2ed10

// @f4 0x141c2ed20
namespace f4m_141c2ed20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2ed20()
{
}
}   // namespace f4m_141c2ed20

// @f4 0x141c2ed30
namespace f4m_141c2ed30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c2ed30()
{
}
}   // namespace f4m_141c2ed30

// @f4 0x141c2ee00
namespace f4m_141c2ee00 {
// src: PC_PDB_2019 0x141c2ee00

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
    template<class T> void Read(T& value) { absoluteCurrentPos += DoRead(&value, sizeof(T)); }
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
    virtual void LoadBinary(NiStream& stream);
    void FUN_141b94a40(NiStream&);
    unsigned int refCount;
};
class NiAnimationKey
{
public:
    enum KeyType : int { NoKey };
    enum KeyContent { FloatKey, PosKey, RotKey };
    typedef NiAnimationKey* (*LoadFunction)(NiStream&, unsigned int);
    typedef void (*FillFunction)(NiAnimationKey*, unsigned int, unsigned char);
};
extern "C" NiAnimationKey::LoadFunction DAT_145c0aa60[][6];
extern "C" NiAnimationKey::FillFunction DAT_145c0b6c0[][6];
extern "C" unsigned char DAT_145c0b7e0[][6];
class NiRotKey : public NiAnimationKey {};
class NiPosKey : public NiAnimationKey {};
class NiFloatKey : public NiAnimationKey {};
class NiTransformData : public NiObject
{
public:
    virtual void LoadBinary(NiStream& stream);
    void ReplaceRotAnim(NiRotKey*, unsigned int, NiAnimationKey::KeyType);
    void ReplacePosAnim(NiPosKey*, unsigned int, NiAnimationKey::KeyType);
    void ReplaceScaleAnim(NiFloatKey*, unsigned int, NiAnimationKey::KeyType);
    unsigned short m_usNumRotKeys, m_usNumPosKeys, m_usNumScaleKeys;
    NiAnimationKey::KeyType m_eRotType, m_ePosType, m_eScaleType;
    unsigned char m_ucRotSize, m_ucPosSize, m_ucScaleSize;
    NiRotKey* m_pkRotKeys;
    NiPosKey* m_pkPosKeys;
    NiFloatKey* m_pkScaleKeys;
};
static_assert(sizeof(NiTransformData) == 64, "packet layout");

void NiTransformData::LoadBinary(NiStream& stream)
{
    NiObject::FUN_141b94a40(stream);
    unsigned int uiNumKeys;
    stream.m_pkIstr->Read(uiNumKeys);
    if (uiNumKeys > 0)
    {
        NiAnimationKey::KeyType eRotType;
        stream.m_pkIstr->Read(eRotType);
        const unsigned char keySize = DAT_145c0b7e0[NiAnimationKey::RotKey][eRotType];
        NiAnimationKey::LoadFunction loadKeys = DAT_145c0aa60[NiAnimationKey::RotKey][eRotType];
        NiRotKey* keys = static_cast<NiRotKey*>(loadKeys(stream, uiNumKeys));
        DAT_145c0b6c0[NiAnimationKey::RotKey][eRotType](keys, uiNumKeys, keySize);
        ReplaceRotAnim(keys, uiNumKeys, eRotType);
    }

    stream.m_pkIstr->Read(uiNumKeys);
    if (uiNumKeys > 0)
    {
        NiAnimationKey::KeyType ePosType;
        stream.m_pkIstr->Read(ePosType);
        const unsigned char keySize = DAT_145c0b7e0[NiAnimationKey::PosKey][ePosType];
        NiAnimationKey::LoadFunction loadKeys = DAT_145c0aa60[NiAnimationKey::PosKey][ePosType];
        NiPosKey* keys = static_cast<NiPosKey*>(loadKeys(stream, uiNumKeys));
        DAT_145c0b6c0[NiAnimationKey::PosKey][ePosType](keys, uiNumKeys, keySize);
        ReplacePosAnim(keys, uiNumKeys, ePosType);
    }

    stream.m_pkIstr->Read(uiNumKeys);
    if (uiNumKeys > 0)
    {
        NiAnimationKey::KeyType eScaleType;
        stream.m_pkIstr->Read(eScaleType);
        const unsigned char keySize = DAT_145c0b7e0[NiAnimationKey::FloatKey][eScaleType];
        NiAnimationKey::LoadFunction loadKeys = DAT_145c0aa60[NiAnimationKey::FloatKey][eScaleType];
        NiFloatKey* keys = static_cast<NiFloatKey*>(loadKeys(stream, uiNumKeys));
        DAT_145c0b6c0[NiAnimationKey::FloatKey][eScaleType](keys, uiNumKeys, keySize);
        ReplaceScaleAnim(keys, uiNumKeys, eScaleType);
    }
}
}   // namespace f4m_141c2ee00

// @f4 0x141c2efe0
namespace f4m_141c2efe0 {
void FUN_141b94a50();

void FUN_141c2efe0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c2efe0

// @f4 0x141c2eff0
namespace f4m_141c2eff0 {
void FUN_141b94a60();

void FUN_141c2eff0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c2eff0
