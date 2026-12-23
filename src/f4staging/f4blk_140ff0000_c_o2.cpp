// src/f4staging/f4blk_140ff0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140ffc010
namespace f4m_140ffc010 {
class AreaReferenceLoadBuffer;
void FUN_1408c9d80(AreaReferenceLoadBuffer* buffer, void* value);       // reads the area's shape
void FUN_140d06bc0(AreaReferenceLoadBuffer* buffer, uint32_t* formID);  // reads a form ID
void FUN_140009f10(AreaReferenceLoadBuffer* buffer, uint32_t* handle);  // reads a reference handle
void FUN_140e8f110(void* value, AreaReferenceLoadBuffer* buffer);       // loads the member at +0xDC
void* FUN_140152c90(uint32_t formID);                                   // TESForm::GetFormByID

// src: RTTI (.?AVCombatAreaReference@@, a CombatArea); fields from this function
struct CombatAreaReferenceLoadView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0 (a form)
    uint32_t unkD8;       // D8 (a reference handle)
    uint8_t unkDC[8];     // DC
};

void FUN_140ffb490(CombatAreaReferenceLoadView* area, AreaReferenceLoadBuffer* buffer);  // CombatArea's load

// src: RTTI (slot 4 of CombatAreaReference's vtable); the function's name is not known. Loads the base area, the value
// at +0x30, the form at +0xD0 (as an ID), the handle at +0xD8 and the member at +0xDC.
void FUN_140ffc010(CombatAreaReferenceLoadView* area, AreaReferenceLoadBuffer* buffer)
{
    FUN_140ffb490(area, buffer);
    FUN_1408c9d80(buffer, area->unk30);
    {
        uint32_t formID = 0;
        FUN_140d06bc0(buffer, &formID);
        area->unkD0 = FUN_140152c90(formID);
    }
    FUN_140009f10(buffer, &area->unkD8);
    FUN_140e8f110(area->unkDC, buffer);
}
}   // namespace f4m_140ffc010

// @f4 0x140ffc090
namespace f4m_140ffc090 {
extern uint32_t DAT_145ad738c;
extern const char DAT_142d59c90[];
extern uint32_t DAT_145ad7388;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ffc090()
{
    if ((DAT_145ad738c & 1) == 0) {
        DAT_145ad738c |= 1;
        DAT_145ad7388 = FUN_14108a550(DAT_142d59c90);
    }
    return DAT_145ad7388;
}
}   // namespace f4m_140ffc090

// @f4 0x140ffc0d0
namespace f4m_140ffc0d0 {
extern uint8_t DAT_145a5cfb4;
extern float DAT_143724cb0;

// src: PC_PDB_2019 CombatController
class CombatController;
// src: RTTI
class TESForm;

struct NiPoint3_140ffc0d0
{
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 BGSWorldLocation
class BGSWorldLocation
{
public:
    NiPoint3_140ffc0d0 Point;
    TESForm* pSpace;
};

struct SphereData_140ffc0d0
{
    uint16_t type;
    uint8_t flag;
    uint8_t extra;
    NiPoint3_140ffc0d0 center;
    float radius;

    SphereData_140ffc0d0(const NiPoint3_140ffc0d0& arCenter, float afRadius)
        : type(0), flag(DAT_145a5cfb4), extra(0), center(arCenter), radius(afRadius)
    {
    }
};

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 CombatMathUtilities::GenericShape
    class GenericShape
    {
    public:
        uint8_t pBuffer[0xa0];

        // src: PC_PDB_2019 0x1408a3ca0
        template<class T>
        GenericShape(const T& s)
        {
            memcpy_s(pBuffer, sizeof(pBuffer), &s, sizeof(s));
        }
    };
}

// src: PC_PDB_2019 0x1408a70f0
class CombatAreaShape
{
public:
    CombatAreaShape(CombatController* apController, TESForm* apSpace, const CombatMathUtilities::GenericShape& arData);  // src: PC_PDB_2019 0x1408a70f0
    virtual ~CombatAreaShape();  // src: PC_PDB_2019 0x1408a82f0

    char pad08[0xd0];
};

// src: RTTI
class CombatAreaStandard : public CombatAreaShape
{
public:
    CombatAreaStandard(CombatController* apCombatController, const BGSWorldLocation& arWorldLoc);
    virtual ~CombatAreaStandard();  // src: PC_PDB_2019 0x141000a60

    float fBaseRadius;
};

// src: PC_PDB_2019 0x140ffc0d0
CombatAreaStandard::CombatAreaStandard(CombatController* apCombatController, const BGSWorldLocation& arWorldLoc)
    : CombatAreaShape(apCombatController, arWorldLoc.pSpace, CombatMathUtilities::GenericShape(SphereData_140ffc0d0(arWorldLoc.Point, DAT_143724cb0)))
{
    fBaseRadius = 0.0f;
}
}   // namespace f4m_140ffc0d0

// @f4 0x140ffc5c0
namespace f4m_140ffc5c0 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CombatAreaSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(CombatAreaSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CombatAreaWrite(CombatAreaSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void FUN_1408c9cb0(CombatAreaSaveBuffer* buffer, void* value);       // writes the area's shape
void FUN_140d09aa0(CombatAreaSaveBuffer* buffer, void* form, int unk);  // writes a form reference

// src: RTTI (.?AVCombatAreaStandard@@, a CombatArea); fields from this function
struct CombatAreaStandardSaveView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0
    float unkD8;          // D8
};

void FUN_140ffb3d0(CombatAreaStandardSaveView* area, CombatAreaSaveBuffer* buffer);  // CombatArea's save

// src: RTTI (slot 3 of CombatAreaStandard's vtable); the function's name is not known. Saves the base area, the value
// at +0x30, the form at +0xD0 and the float at +0xD8.
void FUN_140ffc5c0(CombatAreaStandardSaveView* area, CombatAreaSaveBuffer* buffer)
{
    FUN_140ffb3d0(area, buffer);
    FUN_1408c9cb0(buffer, area->unk30);
    FUN_140d09aa0(buffer, area->unkD0, 0);
    CombatAreaWrite(buffer, area->unkD8);
}
}   // namespace f4m_140ffc5c0

// @f4 0x140ffc640
namespace f4m_140ffc640 {
class AreaLoadBuffer;
void FUN_1408c9d80(AreaLoadBuffer* buffer, void* value);                                    // reads the area's shape
void FUN_140d06bc0(AreaLoadBuffer* buffer, uint32_t* formID);                               // reads a form ID
void FUN_140d06e20(AreaLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void* FUN_140152c90(uint32_t formID);                                                       // TESForm::GetFormByID

// src: RTTI (.?AVCombatAreaStandard@@, a CombatArea); fields from this function
struct CombatAreaStandardLoadView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0
    float unkD8;          // D8
};

void FUN_140ffb490(CombatAreaStandardLoadView* area, AreaLoadBuffer* buffer);  // CombatArea's load

// src: RTTI (slot 4 of CombatAreaStandard's vtable); the function's name is not known. Loads the base area, the value
// at +0x30, the form at +0xD0 (read as an ID and looked up) and the float at +0xD8.
void FUN_140ffc640(CombatAreaStandardLoadView* area, AreaLoadBuffer* buffer)
{
    FUN_140ffb490(area, buffer);
    FUN_1408c9d80(buffer, area->unk30);
    {
        uint32_t formID = 0;
        FUN_140d06bc0(buffer, &formID);
        area->unkD0 = FUN_140152c90(formID);
    }
    FUN_140d06e20(buffer, &area->unkD8, 4, 4);
}
}   // namespace f4m_140ffc640

// @f4 0x140ffc6b0
namespace f4m_140ffc6b0 {
extern uint32_t DAT_145ad7394;
extern const char DAT_142d59d30[];
extern uint32_t DAT_145ad7390;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ffc6b0()
{
    if ((DAT_145ad7394 & 1) == 0) {
        DAT_145ad7394 |= 1;
        DAT_145ad7390 = FUN_14108a550(DAT_142d59d30);
    }
    return DAT_145ad7390;
}
}   // namespace f4m_140ffc6b0

// @f4 0x140ffcdd0
namespace f4m_140ffcdd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct CombatAreaHoldPosition;

struct CombatAreaHoldPosition
{
    ~CombatAreaHoldPosition();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xd0];
    void* me8; // +0xe8
    uint8_t padf0[0x8];
    int mf8; // +0xf8
};

extern int DAT_145ad7398;
extern int DAT_145ad739c;
extern int DAT_145ad73a0;
extern unsigned char DAT_142d0e418[];
extern unsigned char DAT_142d59d58[];
void* FUN_14087ecd0(void*, int, void*);
void* FUN_1409b3be0(void*, CombatAreaHoldPosition*);
void FUN_14108a530(CombatAreaHoldPosition*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

// src: PC_PDB_2019 0x140ffcdd0
CombatAreaHoldPosition::~CombatAreaHoldPosition()
{
    this->m0 = DAT_142d59d58;
    {
        unsigned char tmp[16];
        if (this->m10 != 0)
        {
            FUN_1409b3be0(tmp, this);
            FUN_14087ecd0(this->m10, DAT_145ad7398, tmp);
            FUN_1409b3be0(tmp, this);
            FUN_14087ecd0(this->m10, DAT_145ad739c, tmp);
            FUN_1409b3be0(tmp, this);
            FUN_14087ecd0(this->m10, DAT_145ad73a0, tmp);
        }
    }
    if (this->me8 != 0)
    {
        FUN_141b111f0(&this->me8);
        this->mf8 = 0;
    }
    FUN_141b10fc0(&this->mf8);
    FUN_141b11250(&this->me8);
    this->m0 = DAT_142d0e418;
    FUN_14108a530(this);
}
}   // namespace f4m_140ffcdd0

// @f4 0x140ffcfa0
namespace f4m_140ffcfa0 {
// FUN_140ffcfa0: CombatAreaHoldPosition, virtual function slot 13: removes this area's entries
// from the three tracked lists of its owner, then forgets the owner.

class CombatAreaHoldPosition;

struct CombatAreaKey
{
    CombatAreaKey* FUN_1409b3be0(CombatAreaHoldPosition* a_area);

    unsigned char data[0x10];
};

struct CombatAreaOwner
{
    void FUN_14087ecd0(unsigned int a_list, CombatAreaKey* a_key);
};

extern unsigned int DAT_145ad7398;
extern unsigned int DAT_145ad739c;
extern unsigned int DAT_145ad73a0;

class CombatAreaHoldPosition
{
public:
    void FUN_140ffcfa0();

    unsigned char pad00[0x10];
    CombatAreaOwner* owner;
};

void CombatAreaHoldPosition::FUN_140ffcfa0()
{
    if (owner) {
        CombatAreaKey key;
        key.FUN_1409b3be0(this);
        owner->FUN_14087ecd0(DAT_145ad7398, &key);
        key.FUN_1409b3be0(this);
        owner->FUN_14087ecd0(DAT_145ad739c, &key);
        key.FUN_1409b3be0(this);
        owner->FUN_14087ecd0(DAT_145ad73a0, &key);
    }
    owner = 0;
}
}   // namespace f4m_140ffcfa0
