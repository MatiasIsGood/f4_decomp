// src/f4staging/f4blk_1403a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"

// @f4 0x1403a61f0
namespace f4m_1403a61f0 {
// Creates the land's loaded data at the default height when it has none yet, filling the height, colour and
// normal arrays and clearing the texture arrays, in the terrain memory context.
// src: PC_PDB_2019 0x1403a61f0 (function name)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, layouts and the enumeration
// of the stand-in types; untouched ranges are gaps named by their offset)


// Private stand-ins until include/ has the types.
class BSTriShape;
class INISettingCollection;
class NiNode;
class QueuedFile;
class TESLandTexture;
class TESObjectCELL;
class TESWorldSpace;
struct FORM;
struct FORM_GROUP;
template <class T0> class SettingT;

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_TERRAIN = 0x69
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x4)
struct OBJ_LAND
{
    unsigned int iFlags;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x3)
struct CHAR_NORM
{
    char cX;
    char cY;
    char cZ;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<QueuedFile> (the parameter names are ours), the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>& arPtr);
    NiPointer(T0* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr);

    T0* m_pObject;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x8)
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PDB 1.10.155 (the destructor, virtual slot 1, the size, 0x8)
class TESChildCell
{
public:
    virtual ~TESChildCell();
    virtual TESObjectCELL* GetSaveParentCell() const = 0;
};

// src: PDB 1.10.155 (method with its parameter; a private stand-in until include/ has the type)
class TESWorldSpace
{
public:
    float GetDefaultLandHeight();
};

// src: PDB 1.10.155 (bases, the constructor, method GetDataXandY with its parameters, the members used at
// their offsets, the size, 0xf0, gaps named by their offset)
class TESObjectCELL : public TESForm
{
public:
    TESObjectCELL();

    void GetDataXandY(int& arX, int& arY) const;

    unsigned char unknown020[0x20];
    unsigned short sCellFlags;    // 40
    unsigned char unknown042[0x86];
    TESWorldSpace* pWorldSpace;    // c8
    unsigned char unknown0d0[0x20];
};

// src: PDB 1.10.155 (bases, the constructor, the overrides declared, members at their offsets, static members,
// the nested struct, the size, 0x48)
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData;

    TESObjectLAND();

    virtual ~TESObjectLAND();
    virtual TESObjectCELL* GetSaveParentCell() const;

    bool CreateLandscape();

    static bool bStaticsDefined;
    static int iLANDsinuse;
    static int iGrassEvalSize;
    static SettingT<INISettingCollection> sDefaultLandDiffuseTexture;
    static SettingT<INISettingCollection> sDefaultLandNormalTexture;
    static SettingT<INISettingCollection> sDefaultLandSpecularTexture;

    OBJ_LAND Data;                                  // 28
    TESObjectCELL* pParentCell;                     // 30
    NiPointer<QueuedFile> spQueuedTextures;         // 38
    TESObjectLAND::LoadedLandData* pLoadedData;     // 40
};

// src: PDB 1.10.155 (method, members at their offsets, the size, 0x6578)
struct TESObjectLAND::LoadedLandData
{
    static LoadedLandData* Request();

    NiNode* ppMesh[4];                                       // 0000
    float pfHeights[1156];                                   // 0020
    unsigned char pPercentArrays[4][289][12];                // 1230
    unsigned char pColors[4][289][3];                        // 4860
    CHAR_NORM pNormals[4][289];                              // 55ec
    unsigned char unknown6378[0x18];
    NiPointer<BSTriShape> spGeom[4];                         // 6390
    NiPointer<BSTriShape> spBorder;                          // 63b0
    NiPoint2 HeightExtents;                                  // 63b8
    TESLandTexture* pDefQuadTexture[4];                      // 63c0
    TESLandTexture* pQuadTextureArray[4][12];                // 63e0
    int iCellX;                                              // 6560
    int iCellY;                                              // 6564
    float fBaseHeight;                                       // 6568
    TESObjectLAND::LoadedLandData* pNext;                    // 6570
};

bool TESObjectLAND::CreateLandscape()
{
    AutoMemContext memContext(MC_GAME_TERRAIN, false, __FILE__, __LINE__);
    if (pLoadedData)
        return false;

    pLoadedData = LoadedLandData::Request();
    pParentCell->GetDataXandY(pLoadedData->iCellX, pLoadedData->iCellY);

    float fDefaultHeight = -2048.0f;
    if (pParentCell && (pParentCell->sCellFlags & 1) == 0 && pParentCell->pWorldSpace)
        fDefaultHeight = pParentCell->pWorldSpace->GetDefaultLandHeight();

    for (unsigned int uiQuad = 0; uiQuad < 4; ++uiQuad)
    {
        for (unsigned int uiVertex = 0; uiVertex < 289; ++uiVertex)
        {
            pLoadedData->pfHeights[uiQuad * 289 + uiVertex] = fDefaultHeight;
            pLoadedData->pNormals[uiQuad][uiVertex].cX = 0;
            pLoadedData->pNormals[uiQuad][uiVertex].cY = 0;
            pLoadedData->pNormals[uiQuad][uiVertex].cZ = 0x7f;
            pLoadedData->pColors[uiQuad][uiVertex][0] = 0xff;
            pLoadedData->pColors[uiQuad][uiVertex][1] = 0xff;
            pLoadedData->pColors[uiQuad][uiVertex][2] = 0xff;
            memset(pLoadedData->pPercentArrays, 0, sizeof(pLoadedData->pPercentArrays));
        }
        memset(pLoadedData->pQuadTextureArray[uiQuad], 0, sizeof(pLoadedData->pQuadTextureArray[uiQuad]));
    }

    return true;
}
}   // namespace f4m_1403a61f0

// @f4 0x1403a6d40
namespace f4m_1403a6d40 {
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_1403a8040(void* pLoadedData, unsigned int block);
__declspec(noalias) void FUN_1403a60e0(void* self, NiPoint3* out, int block);

class VTableMesh
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v52(int arg);
};

class LandMesh : public VTableMesh
{
public:
    char pad_0008[0x58];
    float x;
    float y;
    float z;
};

class LoadedLandData
{
public:
    uint8_t pad0[0x6390];
    LandMesh* pMeshes[4];
};

class TESObjectLAND
{
public:
    uint8_t pad0[0x40];
    LoadedLandData* pLoadedData;

    void MakeLandTriStrips(unsigned char aiBlock);
};

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x69; }
    ~TlsGuard() { DAT_146a8c9c0 = saved; }
};

void TESObjectLAND::MakeLandTriStrips(unsigned char aiBlock)
{
    TlsGuard guard;
    FUN_1403a8040(pLoadedData, aiBlock);
    if (aiBlock < 4 && pLoadedData != 0)
    {
        NiPoint3 blockcenter;
        FUN_1403a60e0(this, &blockcenter, aiBlock);
        float x = blockcenter.x;
        float y = blockcenter.y;
        LandMesh* pMesh = pLoadedData->pMeshes[aiBlock];
        pMesh->x = x;
        float z = blockcenter.z;
        pMesh->y = y;
        pMesh->z = z;
        pLoadedData->pMeshes[aiBlock]->v52(0);
        pLoadedData->pMeshes[aiBlock]->v52(0);
    }
}
}   // namespace f4m_1403a6d40
