// src/f4staging/f4blk_1403a0000_0_f5_mnipoint2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>
#include "BSTArray_inst.h"

// @f4 0x1403a09e0
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace f4m_1403a09e0 {
#define NIPOINT2_SPECIAL_MEMBERS

template<class T> class hkRefPtr;
class hknpShape;
// Our local typedef name for the BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> field.
typedef BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> ShapeArray;

extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Our local RAII guard name for the thread-local memory allocation context.
struct MemoryContext {
    unsigned int uiPrevious;
    explicit MemoryContext(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContext() { DAT_146a8c9c0 = uiPrevious; }
};

// Our local enumerator name IO_TASK_PRIORITY_5 for priority 5.
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_5 = 5 };
class QueuedFile {
public:
    void IncRefCount();
    void DecRefCount();
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    char task[0x40];
    unsigned int eContext;
    NiPointer<QueuedFile> spParent;
    class QueuedChildren* pChildren;
    unsigned int uiState;
};

// Our local enum name for landscape subrecord chunk IDs.
enum LandChunk {
    CHUNK_ATXT = 0x54585441,
    CHUNK_BTXT = 0x54585442,
    CHUNK_DATA = 0x41544144,
    CHUNK_MPCD = 0x4443504d,
    CHUNK_VCLR = 0x524c4356,
    CHUNK_VHGT = 0x54474856,
    CHUNK_VNML = 0x4c4d4e56,
    CHUNK_VTXT = 0x54585456
};

class TESFile {
public:
    char pad_0000[0x2b8];
    unsigned int m_actualChunkSize; // 0x2b8
    char pad_02bc[0x2c0 - 0x2bc];
    unsigned int m_fileoffset; // 0x2c0

    unsigned int GetActualChunkSize() const { return m_actualChunkSize; }
    unsigned int GetFileOffset() const { return m_fileoffset; }
    TESFile* GetThreadSafeFile(unsigned int auiBufferSize);
    bool FindForm(TESForm* apForm);
    ENUM_FORM_ID GetTESForm();
    bool SetOffset(unsigned int newoffset);
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
    bool NextChunk();
};

class TESWorldSpace {
public:
    bool FindLandDataInFile(int aiX, int aiY, TESFile*& apOutFile, unsigned int& aiOutOffset);
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class TESLandTexture : public TESForm {
public:
    // Our local inline helper name for the TESForm flag bit test.
    bool TestFormFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }
    void QueueTexture(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
};

class TESObjectCELL {
public:
    char pad_0000[0x40];
    unsigned short sCellFlags; // 0x40
    char pad_0042[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace; // 0xc8
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldspace() const { return IsInteriorCell() ? 0 : pWorldSpace; }
    int GetDataX() const;
    int GetDataY() const;
};

class CellHfCollision {
public:
    static void LoadChunkData(TESFile& arFile, ShapeArray& arLoadHfDataA);
};

extern TESFile* FUN_140153690(const TESForm* self, int aiIndex); // TESForm::GetFile
extern void FUN_1401549f0(unsigned int& aiID, TESFile* apFile); // TESForm::AddCompileIndex
extern TESForm* FUN_140152c90(unsigned int aiSearchID); // TESForm::GetFormByNumericID
extern NiPointer<QueuedFile>& FUN_1400d4500(NiPointer<QueuedFile>* self, QueuedFile* apObject);
extern void* ourMalloc(unsigned __int64 aSize);
extern void ourFree(void* apPtr);
extern TESLandTexture* DAT_1459d6b78; // the default land texture

struct CHAR_NORM {
    signed char x, y, z;
};
struct HEIGHT_DATA {
    float fOffset;
    signed char cData[33 * 33];
    char pad[3];
};
// Q14: union with uint64_t gives 8-byte alignment so memset zeros with one qword store and lets tempdata share ilayer's slot.
union TEXTURE_DATA {
    uint64_t packed;
    struct {
        unsigned int iFormID;
        unsigned char cQuadrant;
        unsigned char unused;
        unsigned short sLayer;
    };
};
struct VERTEX_TEXTURE {
    unsigned short sPosition;
    unsigned short pad;
    float fOpacity;
};
struct OBJ_LAND {
    unsigned int iFlags;
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    struct LoadedLandData {
        void* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        // Our local struct name for the 3-byte RGB vertex color element.
        struct LandColor { unsigned char r, g, b; } pColors[4][289];
        CHAR_NORM pNormals[4][289];
        ShapeArray SaveLoadHfDataA;
        void* spGeom[4];
        void* spBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX;
        int iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };
    OBJ_LAND Data;
    // Our local inline helper name for the OBJ_LAND flag bit test.
    bool TestDataFlag(unsigned int auiBit) const { return (Data.iFlags >> auiBit) & 1; }
    // Our local helper name (matches the inline texture-queue block in TESObjectLAND::Load).
    __forceinline void QueueLandTexture(TESLandTexture* apTexture) {
        if (!spQueuedTextures)
            FUN_1400d4500(&spQueuedTextures, new QueuedFile(IO_TASK_PRIORITY_5, 0, true));
        apTexture->QueueTexture(IO_TASK_PRIORITY_5, spQueuedTextures);
    }
    TESObjectCELL* pParentCell; // 0x30
    NiPointer<QueuedFile> spQueuedTextures; // 0x38
    LoadedLandData* pLoadedData; // 0x40

    int GetCellX() const
    {
        if (pLoadedData)
            return pLoadedData->iCellX;
        if (pParentCell)
            return pParentCell->GetDataX();
        return 0;
    }
    int GetCellY() const
    {
        if (pLoadedData)
            return pLoadedData->iCellY;
        if (pParentCell)
            return pParentCell->GetDataY();
        return 0;
    }
    void SetTexturePercent(unsigned char acBlock, unsigned short asVertIndex, unsigned short asTexIndex, float afPercent);
    void AdjustTextureArrays();
    bool LoadVerticesIntoArrays();
};

// src: PC_PDB_2019 0x1403a09e0
bool TESObjectLAND::LoadVerticesIntoArrays()
{
    MemoryContext context(0x69);
    if (Data.iFlags & 8)
        return true;
    TESFile* pfindfile = 0;
    int iquadrant = -1;
    int ilayer = -1;
    unsigned int ifindoffset = 0;
    if (!TestDataFlag(10)) {
        if (!(Data.iFlags & 0x27))
            return true;
        pfindfile = FUN_140153690(this, -1)->GetThreadSafeFile(0x4000);
        if (!pfindfile->FindForm(this) || static_cast<unsigned char>(pfindfile->GetTESForm()) != 0x4b)
            return false;
        ifindoffset = pfindfile->GetFileOffset();
    } else {
        if (!pParentCell)
            return true;
        TESWorldSpace* pworld = pParentCell->GetWorldspace();
        if (!pworld || !pworld->FindLandDataInFile(GetCellX(), GetCellY(), pfindfile, ifindoffset))
            return true;
    }
    // Q14: register-held copy of address-taken pfindfile for the chunk loop (the PDB omits all register-only locals here).
    TESFile* const pfile = pfindfile;
    if (!pfile->SetOffset(ifindoffset))
        return false;
    bool bfix = false;
    do {
        switch (pfile->GetTESChunk()) {
        case CHUNK_VCLR:
            if (Data.iFlags & 2) {
                LoadedLandData::LandColor clrarray[33 * 33];
                pfile->GetChunkData(clrarray, sizeof(clrarray));
                for (int q = 0; q < 4; ++q) {
                    // Q14: declare v before ioffset so v gets a lower symbol key than ioffset (same add order as TESObjectLAND::Load).
                    int v = 0;
                    int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
                    for (; v < 289; ++v) {
                        int i = ioffset + v / 17 * 33 + v % 17;
                        pLoadedData->pColors[q][v].r = clrarray[i].r;
                        pLoadedData->pColors[q][v].g = clrarray[i].g;
                        pLoadedData->pColors[q][v].b = clrarray[i].b;
                    }
                }
            }
            break;
        case CHUNK_VNML:
            if (Data.iFlags & 1) {
                CHAR_NORM norms[33 * 33];
                pfile->GetChunkData(norms, sizeof(norms));
                for (int q = 0; q < 4; ++q) {
                    // Q14: declare v before ioffset so v gets a lower symbol key than ioffset.
                    int v = 0;
                    int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
                    for (; v < 289; ++v)
                        pLoadedData->pNormals[q][v] = norms[ioffset + v / 17 * 33 + v % 17];
                }
            }
            break;
        case CHUNK_MPCD: {
            MemoryContext collisionContext(0x32);
            if (pLoadedData)
                CellHfCollision::LoadChunkData(*pfile, pLoadedData->SaveLoadHfDataA);
            break;
        }
        case CHUNK_DATA:
            if (TestDataFlag(10)) {
                OBJ_LAND tempdata;
                pfile->GetChunkData(&tempdata, sizeof(tempdata));
                Data.iFlags &= ~0x27;
                Data.iFlags |= tempdata.iFlags &= 0x27;
            }
            break;
        case CHUNK_VHGT:
            if (Data.iFlags & 1) {
                HEIGHT_DATA hgts;
                pfile->GetChunkData(&hgts, sizeof(hgts));
                pLoadedData->HeightExtents = NiPoint2(FLT_MAX, -FLT_MAX);
                float verts[33 * 33];
                float fcurrent = hgts.fOffset;
                for (int i = 0; i < 33 * 33; ++i) {
                    verts[i] = hgts.cData[i] + fcurrent;
                    fcurrent = verts[i];
                    if ((i + 1) % 33 == 0)
                        fcurrent = verts[i - 32];
                }
                for (int q = 0; q < 4; ++q) {
                    int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
                    for (int v = 0; v < 289; ++v) {
                        // Q14: named index local (same idiom as VCLR) places the following base-height loop keys in the original SIB order.
                        int i = ioffset + v / 17 * 33 + v % 17;
                        float fheight = (float)((int)verts[i] * 8);
                        if (fheight < pLoadedData->HeightExtents.x)
                            pLoadedData->HeightExtents.x = fheight;
                        else if (fheight > pLoadedData->HeightExtents.y)
                            pLoadedData->HeightExtents.y = fheight;
                        pLoadedData->pfHeights[q][v] = fheight;
                    }
                }
                pLoadedData->fBaseHeight = (pLoadedData->HeightExtents.y + pLoadedData->HeightExtents.x) * 0.5f;
                for (int q = 0; q < 4; ++q) {
                    for (int v = 0; v < 289; ++v)
                        pLoadedData->pfHeights[q][v] -= pLoadedData->fBaseHeight;
                }
            }
            break;
        case CHUNK_BTXT:
            if (Data.iFlags & 4) {
                TEXTURE_DATA texdata;
                memset(&texdata, 0, sizeof(texdata));
                pfile->GetChunkData(&texdata, sizeof(texdata));
                FUN_1401549f0(texdata.iFormID, pfile);
                pLoadedData->pDefQuadTexture[texdata.cQuadrant] = dynamic_cast<TESLandTexture*>(FUN_140152c90(texdata.iFormID));
                TESLandTexture* ptexture = pLoadedData->pDefQuadTexture[texdata.cQuadrant];
                if (!ptexture) {
                    bfix = true;
                } else if (ptexture->TestFormFlag(3)) {
                    QueueLandTexture(ptexture);
                }
            }
            break;
        case CHUNK_ATXT:
            if (Data.iFlags & 4) {
                TEXTURE_DATA tempdata;
                memset(&tempdata, 0, sizeof(tempdata));
                pfile->GetChunkData(&tempdata, sizeof(tempdata));
                if (tempdata.sLayer > 11) {
                    tempdata.sLayer = 11;
                    bfix = true;
                }
                TESLandTexture* ptexture;
                if (tempdata.iFormID) {
                    FUN_1401549f0(tempdata.iFormID, pfile);
                    ptexture = dynamic_cast<TESLandTexture*>(FUN_140152c90(tempdata.iFormID));
                    if (!ptexture)
                        bfix = true;
                } else {
                    ptexture = DAT_1459d6b78;
                }
                pLoadedData->pQuadTextureArray[tempdata.cQuadrant][tempdata.sLayer] = ptexture;
                if (ptexture && ptexture->TestFormFlag(3)) {
                    QueueLandTexture(ptexture);
                }
                iquadrant = tempdata.cQuadrant;
                ilayer = tempdata.sLayer;
            }
            break;
        case CHUNK_VTXT:
            if (Data.iFlags & 4) {
                if (iquadrant >= 0 && ilayer >= 0) {
                    unsigned int uisize = pfile->GetActualChunkSize();
                    if (!(uisize & 7)) {
                        VERTEX_TEXTURE* pdata = (VERTEX_TEXTURE*)ourMalloc(uisize);
                        pfile->GetChunkData(pdata, uisize);
                        for (unsigned int i = 0; i < uisize / 8; ++i)
                            SetTexturePercent((unsigned char)iquadrant, pdata[i].sPosition, (unsigned short)ilayer, pdata[i].fOpacity);
                        ourFree(pdata);
                    } else {
                        bfix = true;
                    }
                }
                iquadrant = -1;
                ilayer = -1;
            }
            break;
        }
    } while (pfile->NextChunk());
    if (bfix)
        AdjustTextureArrays();
    return true;
}
}   // namespace f4m_1403a09e0
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
