// src/f4staging/f4blk_1403b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>

// @f4 0x1403bc430
namespace f4m_1403bc430 {
extern uint32_t DAT_1436e9b40;

uint32_t FUN_1403bc430()
{
    return DAT_1436e9b40;
}
}   // namespace f4m_1403bc430

// @f4 0x1403bc440
namespace f4m_1403bc440 {
extern uint64_t DAT_1459d6ca8;
extern uint32_t DAT_1436e9b58;

uint32_t FUN_1403bc440()
{
    const uint64_t value1 = DAT_1459d6ca8;
    const uint32_t value2 = DAT_1436e9b58;
    if (value1 == 0) {
        return value2;
    }
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x30);
    return static_cast<uint32_t>(static_cast<int64_t>((static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2))) * value3)));
}
}   // namespace f4m_1403bc440

// @f4 0x1403bc470
namespace f4m_1403bc470 {
extern uint64_t DAT_1459d6ca8;
extern uint32_t DAT_1436e9b70;
extern uint64_t DAT_1459d6ce0;

uint32_t FUN_1403bc470()
{
    const uint64_t value1 = DAT_1459d6ca8;
    const uint32_t value2 = DAT_1436e9b70;
    if (value1 == 0) {
        return value2;
    }
    const uint64_t value3 = DAT_1459d6ce0;
    const float value4 = *reinterpret_cast<const float*>(value3 + 0x30);
    return static_cast<uint32_t>(static_cast<int64_t>((static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2))) * value4)));
}
}   // namespace f4m_1403bc470

// @f4 0x1403bc4b0
namespace f4m_1403bc4b0 {
struct UnkStruct_1403af4d0 {
    uint8_t unk00[0x134];
    uint8_t unk134;
};

extern "C" UnkStruct_1403af4d0* FUN_1403af4d0();

extern "C" uint8_t FUN_1403bc4b0()
{
    UnkStruct_1403af4d0* ptr = FUN_1403af4d0();

    if (ptr != nullptr)
    {
        return ptr->unk134;
    }

    return 0;
}
}   // namespace f4m_1403bc4b0

// @f4 0x1403bc4e0
namespace f4m_1403bc4e0 {
struct SettingValue_1403bc4e0
{
    char pad00[0x30];
    float fValue;               // 0x30
};

extern SettingValue_1403bc4e0* DAT_1459d6ca8;
extern SettingValue_1403bc4e0* DAT_1459d6ce0;
extern uint32_t DAT_1436e9b70;
extern uint32_t DAT_1436e9b58;

struct TESObjectCELL
{
    static bool CheckShouldReset(uint32_t auiCurrentTime, uint32_t auiLastSeenTime, bool abCleared);
};

// src: PC_PDB_2019 0x1403bc4e0
bool TESObjectCELL::CheckShouldReset(uint32_t auiCurrentTime, uint32_t auiLastSeenTime, bool abCleared)
{
    if (auiLastSeenTime - 1 <= 0xfffffffd) {
    uint32_t threshold;
    if (abCleared) {
        threshold = DAT_1436e9b70;
        if (DAT_1459d6ca8)
            threshold = (uint32_t)((float)threshold * DAT_1459d6ce0->fValue);
    } else {
        threshold = DAT_1436e9b58;
        if (DAT_1459d6ca8)
            threshold = (uint32_t)((float)threshold * DAT_1459d6ca8->fValue);
    }
    if (auiCurrentTime > auiLastSeenTime && auiCurrentTime - auiLastSeenTime > threshold)
        return true;
    return false;
    }
    return true;
}
}   // namespace f4m_1403bc4e0

// @f4 0x1403bc550
namespace f4m_1403bc550 {
class DynamicMemoryManagementPol {};

template <typename T, int N, typename Allocator>
class BSStringT {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const char* apString, size_t auiSize);
};

class TESFile {
public:
    char pad00[0x70];
    char cFilename[260];
};

class TESForm {
public:
    TESFile* GetFile(int aiIndex);
};

class TESObjectCELL : public TESForm {
public:
    void GetLocalMapTexturePath(BSStringT<char, -1, DynamicMemoryManagementPol>& aString);
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
extern const char DAT_142c4bc50[];

// src: PC_PDB_2019 0x1403bc550
void TESObjectCELL::GetLocalMapTexturePath(BSStringT<char, -1, DynamicMemoryManagementPol>& aString) {
    char ppath[260];
    TESFile* pFile = GetFile(0);
    if (pFile) {
        FormatTextBuffer(ppath, 260, "%s%s", ".\\Data\\Textures\\Maps\\", pFile->cFilename);
        ppath[strlen(ppath) - 4] = '\0';
        strcat_s(ppath, 260, DAT_142c4bc50);
    } else {
        FormatTextBuffer(ppath, 260, ".\\Data\\Textures\\Maps\\");
    }
    aString.Set(ppath, 0);
}
}   // namespace f4m_1403bc550

// @f4 0x1403bc600
namespace f4m_1403bc600 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct Out_FUN_14006e150;

struct Pair_1403bc600
{
    uint32_t first;     // 0x00
    uint32_t second;    // 0x04
};

class Named_1403bc600
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

class Entry_1403bc600
{
public:
    void FUN_1403bc600(Out_FUN_14006e150* out);
    void FUN_1403bc550(Out_FUN_14006e150* out);

    bool IsEmpty() const { return (flags & 1) != 0; }
    uint32_t GetSecond() const { return (!IsEmpty() && indices) ? indices->second : 0; }
    uint32_t GetFirst() const { return (!IsEmpty() && indices) ? indices->first : 0; }

    char pad00[0x40];
    uint8_t flags;                  // 0x40
    char pad41[0x50 - 0x41];
    Pair_1403bc600* indices;        // 0x50
    char pad58[0xc8 - 0x58];
    Named_1403bc600* named;         // 0xC8
};

void FUN_14006e150(Out_FUN_14006e150* out, const char* text);

extern const char DAT_142c59088[];   // "NONE"
extern const char DAT_142c87288[];   // "%s.%02i.%02i.dds"

void Entry_1403bc600::FUN_1403bc600(Out_FUN_14006e150* out)
{
    if (IsEmpty())
        return;
    FUN_1403bc550(out);
    const char* name = (!IsEmpty() && named) ? named->GetName() : DAT_142c59088;
    char path[0x104];
    FormatTextBuffer(path, sizeof(path), DAT_142c87288, name, GetFirst(), GetSecond());
    FUN_14006e150(out, path);
}
}   // namespace f4m_1403bc600

// @f4 0x1403bc6c0
namespace f4m_1403bc6c0 {
struct TextureName;
struct TextureSource;

struct TextureSourceDispatch {
    void (*inheritedMethods[58])();
    const char* (*GetTextureStem)(TextureSource*);
};

extern void FUN_1403bc550(TextureSource* source);
extern int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);
extern void FUN_14006e150(TextureName* name, const char* text);

struct TextureSource {
    TextureSourceDispatch* dispatch;
    uint8_t inheritedState[0x38];
    uint8_t textureFlags;

    void FUN_1403bc6c0(TextureName* name);
};

void TextureSource::FUN_1403bc6c0(TextureName* name) {
    if (textureFlags & 1) {
        FUN_1403bc550(this);
        char path[260];
        FUN_1400431d0(path, sizeof(path), "%s.dds", dispatch->GetTextureStem(this));
        FUN_14006e150(name, path);
    }
}
}   // namespace f4m_1403bc6c0

// @f4 0x1403bc9d0
namespace f4m_1403bc9d0 {
namespace region3102 {
struct RegionData;struct RegionQuery;struct RegionDataRecord;
struct RegionBoundary {unsigned FUN_1402972c0();unsigned GetNext(){return FUN_1402972c0();}float FUN_1402984f0(void*,float);};
struct BoundaryNode {RegionBoundary* item;BoundaryNode* next;RegionBoundary* GetItem(){return item;}BoundaryNode* GetNext(){return next;}};
struct DataList {RegionData* FUN_14028da80(int);};
struct RegionEntry{unsigned char prefix[0x10];unsigned flags;unsigned char pad[12];DataList* data;BoundaryNode* boundary;bool IsDisabled(){return (flags>>5)&1;}DataList* GetData(){return data;}BoundaryNode* GetBoundaries(){return boundary;}};
struct RegionNode{RegionEntry* item;RegionNode* next;RegionEntry* GetItem(){return item;}RegionNode* GetNext(){return next;}};
struct RegionData{virtual void v0();virtual void v1();virtual void v2();virtual int GetType();virtual void v4();virtual void v5();virtual void v6();virtual bool IsValid();bool overrideFlag;unsigned char unk,priority,last;bool IsOverride(){return overrideFlag;}unsigned char GetPriority(){return priority;}};
struct RegionQueryForm{unsigned char prefix[0x14];unsigned id;unsigned GetId(){return id;}};
struct RegionQuery{virtual void v0();virtual int GetType();virtual RegionQueryForm* GetForm();virtual RegionQueryForm* GetSecondary();};
struct QueryHandler{bool FUN_140295e30(RegionQuery*,bool,bool);};struct PairHandler{void* FUN_140291990(unsigned,unsigned);};
struct RegionDataRecord{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual PairHandler* GetPairs();virtual QueryHandler* GetQueries();};
struct RegionDataManager{virtual void v0();virtual void v1();virtual void v2();virtual RegionDataRecord* GetRecord2(RegionData*);virtual void v4();virtual void v5();virtual void v6();virtual RegionDataRecord* GetRecord6(RegionData*);};
struct RegionLoadHandler{unsigned char prefix[0x1018];RegionDataManager* manager;RegionDataManager* GetRegionDataManager(){return manager;}};extern RegionLoadHandler* DAT_1458cf080;
struct RegionListHeader{void* header;};struct RegionList:RegionListHeader,RegionNode{};
struct RegionCell{unsigned char prefix[0x40];unsigned char flags;RegionList* FUN_1403b4bb0(bool);RegionList* GetRegionList(bool b){return FUN_1403b4bb0(b);}bool IsInterior(){return flags&1;}float FUN_1403bc9d0(void*,int,RegionQuery*);};
inline float MaximumWeight(float a,float b){return a>b?a:b;}
inline float MinimumWeight(float a,float b){return a<b?a:b;}
float RegionCell::FUN_1403bc9d0(void* point, int kind, RegionQuery* query)
{
    RegionNode* a = GetRegionList(true);
    if (IsInterior() || !a)
        return 0.0f;
    int eb = -1;
    float f = 3.402823466e+38F;
    float s;
    float h;
    RegionData* i;
    BoundaryNode* p;
    RegionDataRecord* cf;
    RegionDataRecord* b;
    RegionQuery* q;
    while (a && a->GetItem())
    {
        if (a->GetItem()->IsDisabled())
        {
            a = a->GetNext();
            continue;
        }
        s = 0.0f;
        i = a->GetItem()->GetData()->FUN_14028da80(kind);
        if (!i || !i->IsValid())
        {
            a = a->GetNext();
            continue;
        }
        if (i->IsOverride())
        {
            if (i->GetPriority() <= eb)
            {
                a = a->GetNext();
                continue;
            }
        }
        else if (eb >= 0)
        {
            a = a->GetNext();
            continue;
        }
        p = a->GetItem()->GetBoundaries();
        while (p && p->GetItem())
        {
            if (s > 0.0)
                break;
            h = p->GetItem()->FUN_1402984f0(point, (float)p->GetItem()->GetNext());
            if (h > 1.0)
                h = 1.0f;
            s = MaximumWeight(s, h);
            p = p->GetNext();
        }
        if (!(s > 0.0f))
        {
            a = a->GetNext();
            continue;
        }
        if (i->IsOverride())
        {
            f = 3.402823466e+38F;
            eb = i->GetPriority();
        }
        if (i->GetType() == 2 && query && query->GetForm() && query->GetType() == 0)
        {
            cf = ((RegionLoadHandler*)DAT_1458cf080)->GetRegionDataManager()->GetRecord2(i);
            if (!cf->GetQueries()->FUN_140295e30(query, true, false))
            {
                a = a->GetNext();
                continue;
            }
        }
        else if (i->GetType() == 6 && query && query->GetForm() && query->GetType() == 1)
        {
            b = ((RegionLoadHandler*)DAT_1458cf080)->GetRegionDataManager()->GetRecord6(i);
            q = query;
            if (!b->GetPairs()->FUN_140291990(q->GetForm()->GetId(), q->GetSecondary() ? q->GetSecondary()->GetId() : -1))
            {
                a = a->GetNext();
                continue;
            }
        }
        while (p && p->GetItem())
        {
            h = p->GetItem()->FUN_1402984f0(point, (float)p->GetItem()->GetNext());
            if (h > 1.0)
                h = 1.0f;
            s = MaximumWeight(s, h);
            p = p->GetNext();
        }
        if(f >= s) f=s;
        a = a->GetNext();
    }
    if (!(f >= 0.0f))
        f = 0.0f;
    if (f > 1.0)
        f = 0.0f;
    return f;
}

}
}   // namespace f4m_1403bc9d0

// @f4 0x1403bce30
namespace f4m_1403bce30 {
// Cell-grid coordinates of a map cell (4096 world units per cell).
// src: reasoned name (the grid PackCellBlockCoordinates in this unit uses)
struct CellGridCoordinates
{
    int32_t x;
    int32_t y;
};

// The object that tests a world position against a cell-grid coordinate pair.
struct CellCoordinateVolume
{
    uint64_t vtable;                  // +0x00
    uint64_t unk08;                   // +0x08
    uint32_t flags;                   // +0x10
    uint32_t unk14;                   // +0x14
    uint32_t unk18;                   // +0x18
    uint32_t unk1c;                   // +0x1c
    uint32_t unk20;                   // +0x20
    uint32_t unk24;                   // +0x24
    uint32_t unk28;                   // +0x28
    uint32_t unk2c;                   // +0x2c
    uint32_t unk30;                   // +0x30
    uint32_t unk34;                   // +0x34
    uint32_t unk38;                   // +0x38
    uint32_t unk3c;                   // +0x3c
    uint8_t byte40;                   // +0x40
    uint8_t unk41;                    // +0x41
    uint16_t unk42;                   // +0x42
    uint32_t unk44;                   // +0x44
    uint32_t unk48;                   // +0x48
    uint32_t unk4c;                   // +0x4c
    CellGridCoordinates* coordinates; // +0x50

    // src: reasoned name (the callers reject references outside the cell grid)
    bool ContainsPosition(const float* position);
};

// Rounds a value down to the nearest integer.
static inline int32_t FloorToInt(float value)
{
    float base = (float)(int32_t)value;
    if (value - base >= 0.0f)
        return (int32_t)base;
    return (int32_t)(base - 1.0f);
}

// True when the world position lies in the cell grid position the object records.
static __forceinline bool IsPositionInCellGrid(CellCoordinateVolume* self, const float* position)
{
    if (self->byte40 & 1)
        return false;

    unsigned char inRange = (unsigned char)(self->flags >> 13);
    if (inRange & 1)
        return true;

    int32_t cellX;
    int32_t cellY;
    CellGridCoordinates* coordinates = self->coordinates;
    if (coordinates != nullptr)
    {
        cellX = coordinates->x;
        cellY = coordinates->y;
    }
    else
    {
        cellX = cellY = 0;
    }

    if ((FloorToInt(position[0]) >> 12) != cellX)
        return false;
    return (FloorToInt(position[1]) >> 12) == cellY;
}

bool CellCoordinateVolume::ContainsPosition(const float* position)
{
    return IsPositionInCellGrid(this, position);
}
}   // namespace f4m_1403bce30

// @f4 0x1403bced0
namespace f4m_1403bced0 {
// Always true (a trivial override).
bool FUN_1403bced0()
{
    return true;
}
}   // namespace f4m_1403bced0

// @f4 0x1403bcee0
namespace f4m_1403bcee0 {
// Whether a form type is one a cell holds as a child: the reference types (REFR to PHZD), LAND and NAVM.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Form types after CommonLibF4 TESForms.h (ENUM_FORM_ID).
enum ENUM_FORM_ID
{
    kREFR = 0x40,
    kACHR = 0x41,
    kPMIS = 0x42,
    kPARW = 0x43,
    kPGRE = 0x44,
    kPBEA = 0x45,
    kPFLA = 0x46,
    kPCON = 0x47,
    kPBAR = 0x48,
    kPHZD = 0x49,
    kWRLD = 0x4A,
    kLAND = 0x4B,
    kNAVM = 0x4C
};

// src: RTTI (TESObjectCELL)
class TESObjectCELL
{
public:
    virtual ~TESObjectCELL();
    bool FUN_1403bcee0(uint8_t formType);
};

bool TESObjectCELL::FUN_1403bcee0(uint8_t formType)
{
    switch (formType)
    {
    case kREFR:
    case kACHR:
    case kPMIS:
    case kPARW:
    case kPGRE:
    case kPBEA:
    case kPFLA:
    case kPCON:
    case kPBAR:
    case kPHZD:
    case kLAND:
    case kNAVM:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_1403bcee0

// @f4 0x1403bcf00
namespace f4m_1403bcf00 {
// src: reasoned from TESWorldSpace::IsFormTypeChild and the cell record ranges.
bool IsCellChildFormType(unsigned char type)
{
    return (type >= 0x40 && type <= 0x49) || (type >= 0x4b && type <= 0x4c);
}
}   // namespace f4m_1403bcf00

// @f4 0x1403bcf20
namespace f4m_1403bcf20 {
// Maps the form type.  src: reasoned name
extern "C" int FUN_1401537f0(int aType);

// The form type of the base.  src: reasoned name
extern "C" int DAT_1436d6810;

// The object.  src: reasoned name
struct Self
{
    int m_i0;    // 0x00
    char pad004[8];
    int m_i0c;   // 0x0c
};

// Tests whether the object is one of the accepted forms.
// src: reasoned name
bool FUN_1403bcf20(Self* self)
{
    if (self == NULL)
        return false;

    if (self->m_i0 == DAT_1436d6810)
    {
        int v = self->m_i0c;
        if (v == 6 || v == 8 || v == 9)
            return true;
        return false;
    }

    int t = FUN_1401537f0(self->m_i0);
    if ((unsigned char)(t - 0x40) <= 9 || (unsigned char)(t - 0x4b) <= 1)
        return true;

    return false;
}
}   // namespace f4m_1403bcf20

// @f4 0x1403bcf70
namespace f4m_1403bcf70 {
struct Object;
class Type1_c8;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x2c];
	unsigned char u40;
	char pad41[0x87];
	Type1_c8* pc8;
};

class Type1_c8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual unsigned int V41(unsigned char);
};

void FUN_140153d90();

unsigned int FUN_1403bcf70(Object* apThis)
{
	FUN_140153d90();
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 0xe) & 1))
	{
	if (((unsigned char)(v0 >> 1) & 1))
	{
	if (!(apThis->u40 & 1))
	{
	Type1_c8* v1 = apThis->pc8;
	if (v1)
	{
	return v1->V41(1);

	}
	}
	}
	}
	return v0 >> 0xe;
}
}   // namespace f4m_1403bcf70
