// src/f4staging/f4blk_140490000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdlib.h>

// @f4 0x140492160
namespace f4m_140492160 {
// src: PC_PDB_2019 0x140492160

extern "C" const uint32_t DAT_1436eb230;
extern uint32_t MaskDwordAt334By1(const uint32_t* p);

class BSFile {
public:
    bool Prefetch(uint64_t offset, uint64_t size, uint32_t priority);
};

class TESFile {
public:
    uint8_t unk00[0x50];
    BSFile* pFile; // +0x50

    TESFile* GetThreadSafeFile(uint32_t flags);
};

struct TESFormSourceFiles_140492160 {
    uint64_t unk00;
    uint32_t count; // +0x08
};

class TESForm {
public:
    uint8_t unk00[0x08];
    TESFormSourceFiles_140492160* pSourceFiles; // +0x08

    TESFile* GetFile(int index);
};

class TESWorldSpace : public TESForm {
public:
    struct OFFSET_DATA {
        uint32_t* pCellFileOffsets; // +0x00
        uint32_t* pCellFileSizes;   // +0x08
        uint64_t OffsetMinCoords;   // +0x10
        uint64_t OffsetMaxCoords;   // +0x18
        uint32_t iFileOffset;       // +0x20
    };

protected:
    OFFSET_DATA* GetOffsetData(TESFile* file);
public:
    int GetIndexForCellCoord(TESFile* file, int aiX, int aiY);
    void PrefetchCellData(int aiX, int aiY, uint32_t aPriority);
};

void TESWorldSpace::PrefetchCellData(int aiX, int aiY, uint32_t aPriority)
{
    uint32_t count = pSourceFiles ? pSourceFiles->count : 0;
    for (uint32_t i = 0; i < count; ++i) {
        TESFile* tsFile = GetFile(static_cast<int>(i))->GetThreadSafeFile(0x4000);
        if (!tsFile) {
            continue;
        }
        if (!static_cast<uint8_t>(MaskDwordAt334By1(reinterpret_cast<const uint32_t*>(tsFile)))) {
            continue;
        }
        OFFSET_DATA* od = GetOffsetData(tsFile);
        if (!od || !od->pCellFileOffsets) {
            continue;
        }
        int idx = GetIndexForCellCoord(tsFile, aiX, aiY);
        if (idx == -1) {
            continue;
        }
        uint32_t off = od->pCellFileOffsets[idx];
        if (!off) {
            continue;
        }
        uint32_t sz = od->pCellFileSizes ? od->pCellFileSizes[idx] : DAT_1436eb230;
        tsFile->pFile->Prefetch(off + od->iFileOffset, sz, aPriority);
    }
}
}   // namespace f4m_140492160

// @f4 0x140492270
#pragma push_macro("OFFSET_DATA_140492270")
#pragma push_macro("TESWorldSpace_140492270")
namespace f4m_140492270 {
// addr: 0x140492270
// src: reasoned from PC_PDB_2019 0x140492270

#define TESWorldSpace_140492270 TESWorldSpace
#define OFFSET_DATA_140492270 OFFSET_DATA

class TESFile;

class TESWorldSpace_140492270
{
public:
    // Bounds of the offset data, in world units.
    struct OFFSET_DATA_140492270
    {
        unsigned long long unk00;
        unsigned long long unk08;
        float fMinX;
        float fMinY;
        float fMaxX;
        float fMaxY;
    };

    int FUN_140492270(TESFile* apFile, int aiX, int aiY);

protected:
    OFFSET_DATA_140492270* GetOffsetData(TESFile* apFile);
};

// Rounds toward negative infinity.
inline float FloorF_140492270(float afValue)
{
    float fTrunc = (float)(int)afValue;
    return afValue - fTrunc >= 0.0f ? fTrunc : fTrunc - 1.0f;
}

// Returns the linear index of cell (aiX, aiY) within the file's offset grid, or -1.
int TESWorldSpace_140492270::FUN_140492270(TESFile* apFile, int aiX, int aiY)
{
    OFFSET_DATA_140492270* pData = GetOffsetData(apFile);
    if (!pData)
        return -1;

    int iMinX = (int)FloorF_140492270(pData->fMinX) >> 12;
    int iMinY = (int)FloorF_140492270(pData->fMinY) >> 12;
    int iMaxX = (int)FloorF_140492270(pData->fMaxX) >> 12;
    int iMaxY = (int)FloorF_140492270(pData->fMaxY) >> 12;
    if (aiX <= iMaxX && aiX >= iMinX && aiY <= iMaxY && aiY >= iMinY)
        return (iMaxX - iMinX + 1) * (aiY - iMinY) - iMinX + aiX;
    return -1;
}
}   // namespace f4m_140492270
#pragma pop_macro("OFFSET_DATA_140492270")
#pragma pop_macro("TESWorldSpace_140492270")

// @f4 0x140492370
namespace f4m_140492370 {
// src: PC_PDB_2019 0x140492370
class TESFile;extern const float DAT_142c48d60;
struct GridOffsets{unsigned*offsets;void*field8;float minX,minY,maxX,maxY;unsigned base;};
inline int Coordinate(float value){float integer=(float)(int)value;return(int)(value-integer>=0.f?integer:integer-1.f)>>12;}
class TESWorldSpace{public:GridOffsets*FUN_1404981f0(TESFile*);int FUN_140492270(TESFile*,int,int);void AdjustCellOffsets(TESFile*,int);};
void TESWorldSpace::AdjustCellOffsets(TESFile*apFile,int aiDelta){GridOffsets*grid=FUN_1404981f0(apFile);if(grid&&grid->offsets&&aiDelta){int startX=Coordinate(grid->minX),startY=Coordinate(grid->minY),endX=Coordinate(grid->maxX),endY=Coordinate(grid->maxY);for(int x=startX;x<=endX;++x){for(int y=startY;y<=endY;++y){int index=FUN_140492270(apFile,x,y);if(index<0)continue;unsigned offset=grid->offsets[index];if(offset)grid->offsets[index]=offset+aiDelta;}}}}
}   // namespace f4m_140492370

// @f4 0x1404924d0
namespace f4m_1404924d0 {
struct FormRecord
{
    unsigned char formState[0x20];
    uint32_t formId;
};

struct LoadedObject
{
    unsigned char loadState[0x2a8];
    uint32_t expectedId;
};

struct ObjectCondition
{
    unsigned char conditionState[0x14];
    uint32_t expectedId;

    bool FUN_1404924d0(LoadedObject* object);
};

extern uint8_t DAT_1436d6ec0;

FormRecord* FUN_1404981f0(ObjectCondition* condition, LoadedObject* object);
bool FUN_140131f50(LoadedObject* object);
bool FUN_140131330(LoadedObject* object, uint32_t formId);
uint32_t FUN_1401312a0(LoadedObject* object);

bool ObjectCondition::FUN_1404924d0(LoadedObject* object)
{
    const FormRecord* form = FUN_1404981f0(this, object);
    if (object && FUN_140131f50(object) && form && form->formId &&
        FUN_140131330(object, form->formId) && FUN_1401312a0(object) == DAT_1436d6ec0 &&
        object->expectedId == expectedId)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1404924d0

// @f4 0x140492cc0
namespace f4m_140492cc0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* FUN_1404968a0(void* self);
extern "C" bool FUN_1400f73a0(void* self, void* ptr, uint32_t flags);
extern "C" void FUN_140113b30(void* self, void* cell);

extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145aa4288;
extern "C" void* DAT_1458cf080;

struct Cls_140492cc0 {
    uint8_t unk00[0x2c8];
    void* unk_2c8;
};

extern "C" void FUN_140492cc0(Cls_140492cc0* self)
{
    void* rdi = self->unk_2c8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
    self->unk_2c8 = nullptr;
    void* rbx = FUN_1404968a0(self);
    if (rbx != nullptr) {
        if (FUN_1400f73a0(DAT_145aa4288, rbx, 0)) {
            FUN_140113b30(DAT_1458cf080, rbx);
        }
    }
}
}   // namespace f4m_140492cc0

// @f4 0x140492d60
namespace f4m_140492d60 {
// src: PC_PDB_2019 0x140492d60 (function name)
// src: PDB 1.10.155 (class, enumeration, member, method and parameter names, bases, layouts and sizes of the
// stand-in types; untouched ranges are gaps named by their offset)

class TESFile;

// src: PDB 1.10.155 (the class template, the used members and their offsets, the size)
template <class TStaticArrayElem>
class BSStaticArray
{
public:
    unsigned int QNumElements() const { return uiNumElements; }

    TStaticArrayElem* pElements;
    unsigned int uiNumElements;
};

// src: PDB 1.10.155 (the class and its base)
class TESFileArray : public BSStaticArray<TESFile*>
{
};

// src: PDB 1.10.155 (the class, the member, GetFileCount with its parameter; the kit's TESFileContainer header
// lacks the method, so this private stand-in carries it)
class TESFileContainer
{
public:
    unsigned int GetFileCount() const { return pArray ? pArray->QNumElements() : 0; }

    const TESFileArray* pArray;
};

// src: PDB 1.10.155 (base, the constructor, the members used at their offsets, the size, 0x20; the kit's TESForm
// header is flag-only and lacks GetFile and GetFileCount, so this private stand-in carries them)
class TESForm : public BaseFormComponent
{
public:
    TESForm();

    TESFile* GetFile(int aiIndex) const;
    unsigned int GetFileCount() { return SourceFiles.GetFileCount(); }

    TESFileContainer SourceFiles;
    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (base, virtual slots 7 to 8, the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    unsigned char unknown008[0x8];
};

template <class TStringElem, int TStringSize, template <class, class> class TStringPolicy> class BSStringT;
template <class TMemPolicyElem, class TMemPolicySize> class DynamicMemoryManagementPol;

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 7 to 9, the size, 0x10)
class TESTexture : public BaseFormComponent
{
public:
    TESTexture();

    virtual ~TESTexture();
    virtual unsigned int GetMaxAllowedSize();
    virtual const char* GetAsNormalFile(BSStringT<char, -1, DynamicMemoryManagementPol>& aOutFilename) const;
    virtual const char* GetDefaultPath() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (the members used at their offsets, the constructor, methods GetOffset and
// GetThreadSafeFile with their parameters, the size, 0x3c0)
class TESFile
{
public:
    unsigned int GetOffset() { return m_fileoffset; }
    TESFile* GetThreadSafeFile(unsigned int auiBufferSize);

    unsigned char unknown000[0x2c0];
    unsigned int m_fileoffset;
    unsigned char unknown2c4[0xfc];
};

// src: PDB 1.10.155 (bases, the constructor, the size, 0xf0, gaps named by their offset)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    TESObjectCELL();

    static bool FindLandDataInFile(TESFile* apFile);

    unsigned char unknown030[0xc0];
};

// src: PDB 1.10.155 (the class, its bases, the members used at their offsets and the size)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum PARENT_USE_FLAG
    {
        PU_LAND = 0,
        PU_LOD = 1,
        PU_MAP = 2,
        PU_WATER = 3,
        PU_CLIMATE = 4,
        PU_UNUSED = 5,
        PU_SKYCELL = 6,
        PU_COUNT = 7
    };

    TESWorldSpace();

    bool FindCellInFile(TESFile* apFile, int aiX, int aiY);
    bool FindLandDataInFile(int aiX, int aiY, TESFile*& apOutFile, unsigned int& aiOutOffset);
    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const;
    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld && (unsigned int)aeFlags <= PU_SKYCELL &&
            (sParentUseFlags & static_cast<unsigned char>(1 << aeFlags)) == 0)
            return 0;
        return pParentWorld;
    }

    unsigned char unknown040[0x4a];
    unsigned short sParentUseFlags;
    unsigned char unknown08c[0xfc];
    TESWorldSpace* pParentWorld;
    unsigned char unknown190[0x140];
};

bool TESWorldSpace::FindLandDataInFile(int aiX, int aiY, TESFile*& apOutFile, unsigned int& aiOutOffset)
{
    apOutFile = 0;
    aiOutOffset = 0;

    bool bFound = false; // Q14: carried result flag, kept for the bytes (the PDB lists no such local); 295 B with it, 249 B with direct returns (does not match)
    if (!GetParentWorld(PU_LAND))
    {
        unsigned int uiFileCount = GetFileCount();
        if (uiFileCount != 0)
        {
            for (int iIndex = static_cast<int>(uiFileCount) - 1; iIndex >= 0; --iIndex)
            {
                TESFile* pThreadSafeFile = GetFile(iIndex)->GetThreadSafeFile(0x4000);
                if (pThreadSafeFile && FindCellInFile(pThreadSafeFile, aiX, aiY) &&
                    TESObjectCELL::FindLandDataInFile(pThreadSafeFile))
                {
                    apOutFile = pThreadSafeFile;
                    aiOutOffset = pThreadSafeFile->GetOffset();
                    bFound = true;
                    break;
                }
            }
        }
    }
    else
    {
        bFound = GetParentWorld(PU_LAND)->FindLandDataInFile(aiX, aiY, apOutFile, aiOutOffset);
    }
    return bFound;
}
}   // namespace f4m_140492d60

// @f4 0x140492f70
namespace f4m_140492f70 {
extern const float DAT_142c48d60;   // the floor's step of one (a shared float constant)
extern int32_t DAT_1436d9b50;       // the fixed world's size in cells (its name is not known)

// src: PC_PDB_2019 (layout)
class TESWorldSpace : public TESForm {
public:
    struct ShortPoint {
        short x;
        short y;
    };

    bool IsCoordValidForFixedWorld(const NiPoint3& arCoord) const;

    void* pFullNameVtable;          // 0x20 TESFullName
    const char* pFullName;          // 0x28
    void* pTextureVtable;           // 0x30 TESTexture
    const char* pTextureName;       // 0x38
    void* CellMap[6];               // 0x40 BSTHashMap<int, TESObjectCELL*>
    void* pPersistentCell;          // 0x70
    void* pTerrainManager;          // 0x78
    void* pClimate;                 // 0x80
    unsigned char cFlags;           // 0x88
    unsigned short sParentUseFlags; // 0x8a
    unsigned char cWorldFlags;      // 0x8c
    ShortPoint FixedCenter;         // 0x8e
};

// Rounds down to a whole number.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (afValue - fResult >= 0.0f)
        return fResult;
    return fResult - DAT_142c48d60;
}

// src: PC_PDB_2019 0x140492f70
bool TESWorldSpace::IsCoordValidForFixedWorld(const NiPoint3& arCoord) const
{
    bool bValid = true;
    if (cFlags & 0x40) {
        const int iCellX = (int)FloorFloat(arCoord.x) >> 12;
        const int iCellY = (int)FloorFloat(arCoord.y) >> 12;
        const int iHalfGrid = DAT_1436d9b50 >> 1;
        bValid = abs(iCellX - FixedCenter.x) <= iHalfGrid && abs(iCellY - FixedCenter.y) <= iHalfGrid;
    }
    return bValid;
}
}   // namespace f4m_140492f70
