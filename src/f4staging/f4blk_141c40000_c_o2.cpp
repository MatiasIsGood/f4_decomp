// src/f4staging/f4blk_141c40000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c4c1c0
namespace f4m_141c4c1c0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
    static void InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c1c0
void NiBezPosKey::InterpolateD1(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiBezPosKey* pBez0 = (NiBezPosKey*)pKey0;
    *(NiPoint3*)pResult = (pBez0->m_A * 2.0f + pBez0->m_B * (3.0f * fTime)) * fTime + pBez0->m_OutTan;
}
}   // namespace f4m_141c4c1c0

// @f4 0x141c4c260
namespace f4m_141c4c260 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
    static void InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult);
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c260
void NiBezPosKey::InterpolateD2(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey*, void* pResult)
{
    NiBezPosKey* pBez0 = (NiBezPosKey*)pKey0;
    *(NiPoint3*)pResult = pBez0->m_A * 2.0f + pBez0->m_B * (6.0f * fTime);
}
}   // namespace f4m_141c4c260

// @f4 0x141c4c370
namespace f4m_141c4c370 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
public:
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c370
void NiBezPosKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char)
{
    NiBezPosKey* pkBezKeys = (NiBezPosKey*)pkKeys;
    for (unsigned int i = 0; i < uiNumKeys - 1; i++) {
        NiBezPosKey* pkBez0 = &pkBezKeys[i];
        NiBezPosKey* pkBez1 = &pkBezKeys[i + 1];
        pkBez0->m_A = (pkBez1->m_Pos - pkBez0->m_Pos) * 3.0f - (pkBez0->m_OutTan * 2.0f + pkBez1->m_InTan);
        pkBez0->m_B = pkBez0->m_OutTan + pkBez1->m_InTan - (pkBez1->m_Pos - pkBez0->m_Pos) * 2.0f;
    }
}
}   // namespace f4m_141c4c370

// @f4 0x141c4c4a0
namespace f4m_141c4c4a0 {
extern int DAT_145c0bc38;
int FUN_141c4b570(void*);

void* FUN_141c4c4a0(void* apArg1)
{
    DAT_145c0bc38 = FUN_141c4b570(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4c4a0

// @f4 0x141c4c4f0
namespace f4m_141c4c4f0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* initState);
void FUN_141b0f2e0(HeapManager* manager, void* block, bool aligned);

struct HeapObject
{
    int unk00;

    void* FUN_141c4c4f0(unsigned int flags);
};

// Frees the object (or the array block that starts 4 bytes before it) on the game heap and returns the block.
void* HeapObject::FUN_141c4c4f0(unsigned int flags)
{
    if (flags & 2)
    {
        void* block = reinterpret_cast<char*>(this) - 4;
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
        }
        return block;
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141c4c4f0

// @f4 0x141c4c5f0
namespace f4m_141c4c5f0 {
extern uint8_t DAT_145c0bc4d;
extern unsigned char DAT_141c4c730[];
extern uint64_t DAT_145c0aad0;
extern unsigned char DAT_141c4c840[];
extern uint8_t DAT_145c0b7ee;
extern uint64_t DAT_145c0b610;
extern unsigned char DAT_141c4c8a0[];
extern uint64_t DAT_145c0abf0;
extern uint64_t DAT_145c0b190;
extern unsigned char DAT_141c4c8e0[];
extern uint64_t DAT_145c0ae30;
extern uint64_t DAT_145c0b2b0;
extern unsigned char DAT_141c4c9b0[];
extern uint64_t DAT_145c0af50;
extern uint64_t DAT_145c0b3d0;
extern unsigned char DAT_141c4cc50[];
extern uint64_t DAT_145c0ad10;
extern unsigned char DAT_141c4cc90[];
extern uint64_t DAT_145c0b070;
extern unsigned char DAT_141c4cd10[];
extern uint64_t DAT_145c0b730;
extern unsigned char DAT_141c4ca10[];
extern uint64_t DAT_145c0b4f0;

uint32_t FUN_141c4c5f0()
{
    const uint8_t value1 = DAT_145c0bc4d;
    if (!(value1 == 0)) {
        return 0;
    }
    DAT_145c0bc4d = 1;
    DAT_145c0aad0 = reinterpret_cast<uintptr_t>(DAT_141c4c730);
    DAT_145c0b7ee = 0x24;
    DAT_145c0b610 = reinterpret_cast<uintptr_t>(DAT_141c4c840);
    DAT_145c0abf0 = static_cast<uint64_t>(0);
    DAT_145c0b190 = reinterpret_cast<uintptr_t>(DAT_141c4c8a0);
    DAT_145c0ae30 = static_cast<uint64_t>(0);
    DAT_145c0b2b0 = reinterpret_cast<uintptr_t>(DAT_141c4c8e0);
    DAT_145c0af50 = static_cast<uint64_t>(0);
    DAT_145c0b3d0 = reinterpret_cast<uintptr_t>(DAT_141c4c9b0);
    DAT_145c0ad10 = reinterpret_cast<uintptr_t>(DAT_141c4cc50);
    DAT_145c0b070 = reinterpret_cast<uintptr_t>(DAT_141c4cc90);
    DAT_145c0b730 = reinterpret_cast<uintptr_t>(DAT_141c4cd10);
    DAT_145c0b4f0 = reinterpret_cast<uintptr_t>(DAT_141c4ca10);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace f4m_141c4c5f0

// @f4 0x141c4c6b0
namespace f4m_141c4c6b0 {
void FUN_141c4cc50(); void FUN_141c4cc90(); void FUN_141c4cd10(); void FUN_141c4ca10();
extern void* DAT_145c0aca0[6][6]; extern void* DAT_145c0ab80[6][6]; extern void* DAT_145c0b000[6][6]; extern void* DAT_145c0adc0[6][6]; extern void* DAT_145c0b6c0[6][6]; extern void* DAT_145c0aee0[6][6]; extern void* DAT_145c0b480[6][6];
void RegisterHandlerTable_141c4c6b0(int i, int j) { DAT_145c0aca0[i][j] = (void*)&FUN_141c4cc50; DAT_145c0ab80[i][j] = 0; DAT_145c0b000[i][j] = (void*)&FUN_141c4cc90; DAT_145c0adc0[i][j] = 0; DAT_145c0b6c0[i][j] = (void*)&FUN_141c4cd10; DAT_145c0aee0[i][j] = 0; DAT_145c0b480[i][j] = (void*)&FUN_141c4ca10; }
}   // namespace f4m_141c4c6b0

// @f4 0x141c4c840
namespace f4m_141c4c840 {
struct Entry36_141c4c840
{
    uint8_t unk00[0x24];
};

void FUN_141c2dd80(void* target, Entry36_141c4c840* entry);

void FUN_141c4c840(void* target, Entry36_141c4c840* entries, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Entry36_141c4c840* current = entries;
    do
    {
        FUN_141c2dd80(target, current);
        current = (Entry36_141c4c840*)((uint8_t*)current + 0x24);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141c4c840

// @f4 0x141c4c8a0
namespace f4m_141c4c8a0 {
// Same code as 0x1402a2c30 (matched). Original name unknown.
struct S_141c4c8a0 { uint32_t f0,f1,f2,f3,f4,f5,f6,f7,f8; };
void FUN_141c4c8a0(S_141c4c8a0* self, S_141c4c8a0* src)
{
    self->f0 = src->f0; self->f1 = src->f1; self->f2 = src->f2;
    self->f3 = src->f3; self->f4 = src->f4; self->f5 = src->f5;
    self->f6 = src->f6; self->f7 = src->f7; self->f8 = src->f8;
}
}   // namespace f4m_141c4c8a0

// @f4 0x141c4c9b0
namespace f4m_141c4c9b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c4c9b0(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c4c9b0

// @f4 0x141c4cc50
namespace f4m_141c4cc50 {
struct Arg2;
struct Arg1;

struct Member4_Arg2
{
	char data[0x10];
};

struct Member14_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x4];
	Member4_Arg2 k4;
	Member14_Arg2 k14;
};

struct Member4_Arg1
{
	char data[0x10];
};

struct Member14_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
	Member14_Arg1 k14;
};

void FUN_141ba9200(unsigned __int64, float, void*, void*, void*, void*);

void FUN_141c4cc50(float afArg0, Arg1* apArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	FUN_141ba9200(auiArg3, afArg0, &apArg1->k4, &apArg1->k14, &apArg2->k14, &apArg2->k4);
}
}   // namespace f4m_141c4cc50

// @f4 0x141c4cd10
namespace f4m_141c4cd10 {
// src: PC_PDB_2019 0x141ba8f50
class NiQuaternion {
public:
    static NiQuaternion Intermediate(const NiQuaternion& q0, const NiQuaternion& q1, const NiQuaternion& q2);  // src: PC_PDB_2019 0x141ba8f50

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 NiAnimationKey
class NiAnimationKey {
public:
    float m_fTime;
};

// src: PC_PDB_2019 0x141c2de90
class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;

protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);  // src: PC_PDB_2019 0x141c2de90
};

// src: PC_PDB_2019 NiBezRotKey
class NiBezRotKey : public NiRotKey {
public:
    NiQuaternion m_IntQuat;

    void SetIntQuat(const NiQuaternion& kQuat) { m_IntQuat = kQuat; }  // src: PC_PDB_2019 NiBezRotKey

protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);  // src: PC_PDB_2019 0x141c4cd10
};

// src: PC_PDB_2019 0x141c4cd10
void NiBezRotKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys < 2) {
        return;
    }

    NiRotKey::FillDerivedVals(pkKeys, uiNumKeys, ucSize);

    NiBezRotKey* pkBezKeys = static_cast<NiBezRotKey*>(pkKeys);
    pkBezKeys[0].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[0].m_quat, pkBezKeys[0].m_quat, pkBezKeys[1].m_quat));

    unsigned int uiLast = uiNumKeys - 1;
    for (unsigned int i = 1; i < uiLast; ++i) {
        pkBezKeys[i].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[i - 1].m_quat, pkBezKeys[i].m_quat, pkBezKeys[i + 1].m_quat));
    }

    pkBezKeys[uiLast].SetIntQuat(NiQuaternion::Intermediate(pkBezKeys[uiNumKeys - 2].m_quat, pkBezKeys[uiLast].m_quat, pkBezKeys[uiLast].m_quat));
}
}   // namespace f4m_141c4cd10

// @f4 0x141c4ce40
namespace f4m_141c4ce40 {
void FUN_141ba8a70(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* FUN_141c4ce40(Object* object)
{
    object->unknown000 = -1.0f;
    FUN_141ba8a70(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace f4m_141c4ce40

// @f4 0x141c4ce70
namespace f4m_141c4ce70 {
extern uint32_t DAT_145c0bc40;

struct Object_141c4ce70
{
    Object_141c4ce70* FUN_141c4ce70();
    uint32_t          FUN_141c4c5f0(); // registers the object
};

// Constructor: registers the object and records its id.
Object_141c4ce70* Object_141c4ce70::FUN_141c4ce70()
{
    DAT_145c0bc40 = FUN_141c4c5f0();
    return this;
}
}   // namespace f4m_141c4ce70

// @f4 0x141c4cea0
namespace f4m_141c4cea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c4cea0(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c4cea0

// @f4 0x141c4cf30
namespace f4m_141c4cf30 {
struct Record;
typedef int (*RecordComparator)(const Record* left, const Record* right);

int FUN_141c4d090(const Record* left, const Record* right);
int FUN_141c4d180(const Record* left, const Record* right);
int DAT_141c4d120(const Record* left, const Record* right);
int DAT_141c4d440(const Record* left, const Record* right);
int DAT_141c4d450(const Record* left, const Record* right);
int DAT_141c4d460(const Record* left, const Record* right);
int DAT_141c4d470(const Record* left, const Record* right);
int DAT_141c4d480(const Record* left, const Record* right);
int DAT_141c4d4a0(const Record* left, const Record* right);
int DAT_141c4d4b0(const Record* left, const Record* right);
int DAT_141c4d4c0(const Record* left, const Record* right);

extern bool DAT_145c0bc59;
extern uint8_t DAT_145c0b7fe;
extern RecordComparator DAT_145c0ab50;
extern RecordComparator DAT_145c0b570;
extern RecordComparator DAT_145c0b690;
extern RecordComparator DAT_145c0b210;
extern RecordComparator DAT_145c0b330;
extern RecordComparator DAT_145c0b450;
extern RecordComparator DAT_145c0ac70;
extern RecordComparator DAT_145c0ad90;
extern RecordComparator DAT_145c0aeb0;
extern RecordComparator DAT_145c0afd0;
extern RecordComparator DAT_145c0b0f0;
extern RecordComparator DAT_145c0b7b0;

int FUN_141c4cf30()
{
    if (DAT_145c0bc59)
    {
        return 0;
    }
    DAT_145c0bc59 = true;
    DAT_145c0b7fe = 8;
    DAT_145c0ab50 = FUN_141c4d090;
    DAT_145c0b570 = 0;
    DAT_145c0b690 = DAT_141c4d120;
    DAT_145c0b210 = DAT_141c4d450;
    DAT_145c0b330 = DAT_141c4d460;
    DAT_145c0b450 = DAT_141c4d470;
    DAT_145c0ac70 = DAT_141c4d440;
    DAT_145c0ad90 = DAT_141c4d4a0;
    DAT_145c0aeb0 = DAT_141c4d4b0;
    DAT_145c0afd0 = DAT_141c4d4c0;
    DAT_145c0b0f0 = FUN_141c4d180;
    DAT_145c0b7b0 = DAT_141c4d480;
    return 1;
}
}   // namespace f4m_141c4cf30
