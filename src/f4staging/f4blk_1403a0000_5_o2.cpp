// src/f4staging/f4blk_1403a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1403a5350
namespace f4m_1403a5350 {
// Reads a record of kind 5 from the source into a stack record (FUN_1403a2390) and, when that works, applies it with
// the two extra arguments (FUN_1403a53c0). Real names unknown.

struct Record1403a5350
{
    char data[0x50];
};

struct Reader1403a5350
{
    bool FUN_1403a2390(Record1403a5350* record, void* source, uint32_t kind);
    bool FUN_1403a53c0(Record1403a5350* record, void* a, void* b);
    bool FUN_1403a5350(void* source, void* a, void* b);
};

bool Reader1403a5350::FUN_1403a5350(void* source, void* a, void* b)
{
    Record1403a5350 record;
    if (!FUN_1403a2390(&record, source, 5))
        return false;
    return FUN_1403a53c0(&record, a, b);
}
}   // namespace f4m_1403a5350

// @f4 0x1403a5e10
namespace f4m_1403a5e10 {
// addr: 0x1403a5e10
// src: reasoned, PC_PDB_2019 0x1403a5e10
// TESObjectLAND VertexInRect, tests a cell relative vertex against a world rectangle


struct tagRECT_1403a5e10 {
    long left;
    long top;
    long right;
    long bottom;
};

class NiPoint3_1403a5e10 {
public:
    float x, y, z;
};

class TESObjectCELL_1403a5e10 {
public:
    int FUN_1403b1040() const;   // GetDataX
    int FUN_1403b1060() const;   // GetDataY
};

class LoadedLandData_1403a5e10 {
public:
    char pad[0x6560];
    int iX;
    int iY;
};

class TESObjectLAND_1403a5e10 {
public:
    bool FUN_1403a5e10(tagRECT_1403a5e10* apRect, const NiPoint3_1403a5e10& aPoint);
    char pad0[0x30];
    TESObjectCELL_1403a5e10* pParentCell;
    void* spQueuedTextures;
    LoadedLandData_1403a5e10* pLoadedData;
};

bool TESObjectLAND_1403a5e10::FUN_1403a5e10(tagRECT_1403a5e10* apRect, const NiPoint3_1403a5e10& aPoint)
{
    if (apRect) {
        int cellX, cellY;
        if (pLoadedData) cellY = pLoadedData->iY;
        else if (pParentCell) cellY = pParentCell->FUN_1403b1060();
        else cellY = 0;
        cellX = 0;
        if (pLoadedData) cellX = pLoadedData->iX;
        else if (pParentCell) cellX = pParentCell->FUN_1403b1040();
        float fX = (float)(cellX << 12) + 2048.0f + aPoint.x;
        float fY = (float)(cellY << 12) + 2048.0f + aPoint.y;
        if (fX > (float)apRect->right || fY > (float)apRect->top || !(fX >= (float)apRect->left) || !(fY >= (float)apRect->bottom)) return false;
    }
    return true;
}
}   // namespace f4m_1403a5e10

// @f4 0x1403a5f20
namespace f4m_1403a5f20 {
// src: REASONED tests whether any selected bits of the field are set.
bool ByteAt28HasMaskBitsWith27(const uint8_t* fields) {
    return (fields[40] & 0x27) != 0;
}
}   // namespace f4m_1403a5f20

// @f4 0x1403a5f30
namespace f4m_1403a5f30 {
struct Flags
{
	char pad00[0x28];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool FUN_1403a5f30(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1403a5f30

// @f4 0x1403a5f40
namespace f4m_1403a5f40 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt28Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[10] |= 0x8;
    } else {
        fields[10] &= ~0x8;
    }
}
}   // namespace f4m_1403a5f40

// @f4 0x1403a5f60
namespace f4m_1403a5f60 {
extern void* DAT_1459d6b78;

void* FUN_1403a5f60()
{
    return DAT_1459d6b78;
}
}   // namespace f4m_1403a5f60

// @f4 0x1403a5f70
namespace f4m_1403a5f70 {
extern void* DAT_1459d6b10;

void* FUN_1403a5f70()
{
    return DAT_1459d6b10;
}
}   // namespace f4m_1403a5f70

// @f4 0x1403a5f80
namespace f4m_1403a5f80 {
struct Object;
struct Arg1;
struct Localm18;

struct Object
{
	char pad00[0x28];
	unsigned char u28;
};

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
	float fc;
};

void FUN_1403a5fd0(float, void*, unsigned __int64, unsigned __int64);

void FUN_1403a5f80(Object* apThis, Arg1* apArg1, float afArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm18 kLocalm18;
	if ((apThis->u28 & 8))
	{
	float v0 = apArg1->f4;
	kLocalm18.f0 = apArg1->f0;
	float v1 = apArg1->f8;
	kLocalm18.f4 = v0;
	kLocalm18.f8 = v1;
	kLocalm18.fc = afArg2;
	FUN_1403a5fd0(v1, &kLocalm18, auiArg3, auiArg4);
	}
}
}   // namespace f4m_1403a5f80

// @f4 0x1403a5fd0
namespace f4m_1403a5fd0 {
extern float DAT_145c08da0;

struct NiBound
{
    NiPoint3 center;
    union
    {
        volatile float radius;
        volatile uint32_t radiusBits;
    };
};

struct GeometryBound
{
    float x;
    float y;
    float z;
    union
    {
        float radius;
        volatile uint32_t radiusBits;
    };
};

struct LoadedLandData
{
    void* blockGeometry[4];
};

class BSGeometry;

typedef void (__cdecl *GeometryEnumFunc)(BSGeometry*, void*);

bool FUN_141bb2000(float, const NiBound&, const NiPoint3&, const NiBound&, const NiPoint3&);
void FUN_1403a70e0(void*, int, const NiBound&, GeometryEnumFunc, void*);

class TESObjectLAND
{
public:
    void RunGeometryEnum(const NiBound& affectbound, GeometryEnumFunc EnumFunc, void* param);
};

void TESObjectLAND::RunGeometryEnum(const NiBound& affectbound, GeometryEnumFunc EnumFunc, void* param)
{
    if ((*(uint8_t*)((uint8_t*)this + 0x28) & 8) != 0)
    {
        int blockIndex = 0;
        do
        {
            LoadedLandData* pLoadedData = *(LoadedLandData**)((uint8_t*)this + 0x40);
            void* geometry = pLoadedData->blockGeometry[blockIndex];
            GeometryBound* geometryBound = (GeometryBound*)((uint8_t*)geometry + 0xb0);

            NiBound blockbound;
            blockbound.center.x = geometryBound->x;
            blockbound.center.y = geometryBound->y;
            blockbound.center.z = geometryBound->z;
            blockbound.radius = geometryBound->radius;
            blockbound.radiusBits = geometryBound->radiusBits;

            const NiPoint3& offset = *(const NiPoint3*)&DAT_145c08da0;
            if (FUN_141bb2000(0.0f, affectbound, offset, blockbound, offset))
            {
                FUN_1403a70e0(this, blockIndex, affectbound, EnumFunc, param);
            }

            ++blockIndex;
        } while (blockIndex < 4);
    }
}
}   // namespace f4m_1403a5fd0
