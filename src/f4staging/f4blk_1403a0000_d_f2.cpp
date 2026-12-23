// src/f4staging/f4blk_1403a0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403ad0e0
namespace f4m_1403ad0e0 {
// src: RTTI (TESObjectCELL, virtual slot 9 = Load). Reads a cell record from the
// plugin file chunk by chunk; most extra-data chunks go to the extra data list.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
    uint32_t unk2bc;
    uint32_t loadOrderIndex;     // +0x2c0
};

struct CellGameSettings
{
    uint8_t unk0000[0x100a];
    bool    keepFlag40;          // +0x100a
};

struct ExteriorData
{
    int32_t  cellX;              // +0x00
    int32_t  cellY;              // +0x04
    uint8_t* heights;            // +0x08
    void*    navData;            // +0x10
    float    maxHeight;          // +0x18
    float    worldX;             // +0x1c
    float    worldY;             // +0x20
    uint8_t  flags;              // +0x24
};

struct CellGrid
{
    int32_t x;
    int32_t y;
    uint8_t flags;
};

struct CellLighting
{
    uint32_t unk00[2];
    uint32_t ambient;            // +0x08
    uint32_t unk0c[15];
    uint32_t directional;        // +0x48
    uint32_t unk4c[3];
    uint32_t imageSpace;         // +0x58
    float    fogNear;            // +0x5c
    float    fogFar;             // +0x60
    uint32_t fogColorFar;        // +0x64
    uint32_t fogColorHigh;       // +0x68
    uint32_t unk6c[5];
    float    fogHighNear;        // +0x80
    float    fogHighFar;         // +0x84
    uint32_t unk88;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class ExtraDataList;

class TESForm
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class TESFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    bool FUN_1403ad0e0(TESFile* file);

    uint64_t       unk30[2];
    uint16_t       cellFlags;    // +0x40
    uint16_t       unk42;
    uint32_t       unk44;
    ExtraDataList* extraList;    // +0x48
    uint64_t       unk50[2];
    float          waterHeight;  // +0x60
    uint32_t       unk64;
    uint64_t       unk68[14];
    uint64_t       lightingTemplate; // +0xd8
    uint64_t       unke0;
    uint32_t       regionVis;    // +0xe8
    uint16_t       visibility;   // +0xec
    uint16_t       combinedMesh; // +0xee
};

uint8_t FUN_1401312a0(TESFile* file);
bool    FUN_140131f50(TESFile* file);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140154520(TESObjectCELL* form, TESFile* file);
void    FUN_140153d70(TESObjectCELL* form, uint32_t value);
void    FUN_140154230(TESObjectCELL* form, TESFile* file);
void    FUN_1401544d0(TESObjectCELL* form, TESFile* file);
void    FUN_1403aff30(TESObjectCELL* cell);
void    FUN_1403bba90(TESObjectCELL* cell, TESFile* file, uint32_t index);
ExteriorData* FUN_1403afeb0(TESObjectCELL* cell);
CellLighting* FUN_1403afed0(TESObjectCELL* cell);
void    FUN_140159870(TESFullName* fullName, TESFile* file);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1400828f0(ExtraDataList* list, TESFile* file, TESObjectCELL* owner);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
uint8_t* FUN_140042ee0(uint32_t size);
void*   AllocateDefaultAlignedBytes(size_t size);
void*   FUN_1407cb1a0(void* data, uint32_t value);
void    FUN_1407cb3a0(void* data, TESFile* file);
extern CellGameSettings* DAT_1458cf080;
extern bool DAT_1436e9c18;
extern const float DAT_142c87550;
extern const float DAT_142c4b1a0;

bool TESObjectCELL::FUN_1403ad0e0(TESFile* file)
{
    ContextSave context(0x67);
    if (FUN_1401312a0(file) != 0x3f) {
        context.Restore();
        return false;
    }
    uint32_t index = 0;
    if (FUN_140131f50(file))
        index = file->loadOrderIndex;
    FUN_140154520(this, file);
    do {
        switch (FUN_1401316e0(file)) {
        case 'ATAD':
            {
                uint8_t wasSet = (uint8_t)(cellFlags >> 4) & 1;
                if (file->chunkSize == 1) {
                    uint8_t value = 0;
                    FUN_1401317f0(file, &value, 1);
                    cellFlags = value;
                } else {
                    FUN_1401317f0(file, &cellFlags, 2);
                }
                if (!(cellFlags & 1))
                    cellFlags |= 2;
                if (wasSet)
                    cellFlags |= 0x10;
                else
                    cellFlags &= ~0x10;
                if (!DAT_1458cf080->keepFlag40)
                    cellFlags &= ~0x40;
                FUN_1403aff30(this);
                if ((cellFlags & 1) && index)
                    FUN_1403bba90(this, file, index);
            }
            break;
        case 'BMCP':
            if (DAT_1436e9c18 || FUN_140131f50(file))
                FUN_1401317f0(file, &combinedMesh, 2);
            break;
        case 'ISIV':
            if (DAT_1436e9c18 || FUN_140131f50(file))
                FUN_1401317f0(file, &visibility, 2);
            break;
        case 'CLCX':
            {
                ExteriorData* data = FUN_1403afeb0(this);
                if (data) {
                    CellGrid grid;
                    grid.x = data->cellX;
                    grid.y = data->cellY;
                    grid.flags = data->flags;
                    FUN_1401317f0(file, &grid, 12);
                    data->cellX = grid.x;
                    data->cellY = grid.y;
                    data->worldX = (float)(grid.x << 12);
                    data->worldY = (float)(grid.y << 12);
                    data->flags = grid.flags;
                }
            }
            break;
        case 'DAMV':
            FUN_140154230(this, file);
            break;
        case 'DIDE':
            {
                ContextSave inner(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                inner.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'LLUF':
            FUN_140159870(static_cast<TESFullName*>(this), file);
            break;
        case 'LLCX':
            {
                CellLighting* light = FUN_1403afed0(this);
                if (light) {
                    uint32_t size = file->chunkSize;
                    size = size < 0x8c ? size : 0x8c;
                    FUN_1401317f0(file, light, size);
                    if (!light->directional)
                        light->directional = light->ambient;
                    if (!light->fogColorFar)
                        light->fogColorFar = light->ambient;
                    if (!light->fogColorHigh)
                        light->fogColorHigh = light->directional;
                    if (light->fogHighNear == 0.0f && light->fogHighFar == 0.0f) {
                        light->fogHighNear = light->fogNear;
                        light->fogHighFar = light->fogFar;
                    }
                }
            }
            break;
        case 'MANL':
            if (FUN_1403afed0(this))
                FUN_1401317f0(file, &FUN_1403afed0(this)->imageSpace, 4);
            break;
        case 'PCTS':
            FUN_1401544d0(this, file);
            break;
        case 'PMTL':
            {
                uint32_t id = 0;
                FUN_1401317f0(file, &id, 4);
                lightingTemplate = id;
            }
            break;
        case 'SIVR':
            FUN_1401317f0(file, &regionVis, 4);
            break;
        case 'TDHM':
            {
                uint32_t size = file->chunkSize;
                FUN_1403afeb0(this)->heights = FUN_140042ee0(size);
                uint8_t* heights = FUN_1403afeb0(this)->heights;
                FUN_1401317f0(file, heights, size);
                if (heights) {
                    uint32_t highest = 0;
                    for (uint32_t i = 4; i < size; ++i) {
                        uint32_t h = (uint32_t)heights[i] << 7;
                        if (h > highest)
                            highest = h;
                    }
                    float height = (float)highest + *(float*)heights;
                    FUN_1403afeb0(this)->maxHeight = height;
                }
            }
            break;
        case 'TDVT':
            if (!(cellFlags & 1)) {
                if (!FUN_1403afeb0(this)->navData) {
                    void* mem = AllocateDefaultAlignedBytes(8);
                    void* nav;
                    if (mem)
                        nav = FUN_1407cb1a0(mem, 0);
                    else
                        nav = 0;
                    FUN_1403afeb0(this)->navData = nav;
                }
                FUN_1407cb3a0(FUN_1403afeb0(this)->navData, file);
            }
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 'WLCX':
            FUN_1401317f0(file, &waterHeight, 4);
            if (waterHeight < 2147483648.0f) {
                int32_t whole = (int32_t)waterHeight;
                float part = waterHeight - (float)whole;
                waterHeight = (float)(whole + (part >= 0.5f));
            }
            break;
        case 'PSIX':
            break;
        case '2SIX': case 'APPX': case 'AZCX': case 'BGRX': case 'BILX': case 'BLGX': case 'BMLX': case 'CMAX':
        case 'CNEX': case 'COLX': case 'CPSX': case 'CRMX': case 'CVFX': case 'CZCX': case 'DARX': case 'DDPX':
        case 'DESX': case 'DGCX': case 'DGRX': case 'DOLX': case 'DOPX': case 'DPAX': case 'DROX': case 'DRPX':
        case 'DSBX': case 'DSWX': case 'ESUX': case 'GFRX': case 'GHCX': case 'GILX': case 'GPWX': case 'GVIX':
        case 'ICPX': case 'IMEX': case 'IRCX': case 'IRPX': case 'IRTX': case 'KLPX': case 'KNRX': case 'KRMX':
        case 'LDEX': case 'LETX': case 'LLIX': case 'LOSX': case 'LSPX': case 'LTPX': case 'LVCX': case 'MANR':
        case 'MCCX': case 'MCLX': case 'MEWX': case 'MICX': case 'MITX': case 'MNTX': case 'MRPX': case 'MTRX':
        case 'NCLX': case 'NCWX': case 'NPWX': case 'NSPX': case 'NWOX': case 'NZEX': case 'OBMX': case 'ODRX':
        case 'OMCX': case 'OORX': case 'PBMX': case 'PCOX': case 'PDNX': case 'PLAX': case 'PLCX': case 'PLHX':
        case 'PSAX': case 'PSEX': case 'PSMX': case 'PTAX': case 'PVNX': case 'RBMX': case 'RCAX': case 'RCDX':
        case 'RDGX': case 'RKLX': case 'RLCX': case 'RMRX': case 'ROHX': case 'RPAX': case 'RTAX': case 'RVCX':
        case 'RWPX': case 'RYLX': case 'RZCX': case 'SACX': case 'SBIX': case 'SCWX': case 'SDRX': case 'SRHX':
        case 'TCAX': case 'TECX': case 'TKLX': case 'TLHX': case 'TLWX': case 'TMAX': case 'TNCX': case 'TNWX':
        case 'TRLX': case 'TWCX': case 'UCWX': case 'WLIX': case 'WTHX': case 'WTLX':
            FUN_1400828f0(extraList, file, this);
            break;
        }
    } while (FUN_140131730(file));
    FUN_140153d70(this, 0);
    context.Restore();
    return true;
}
}   // namespace f4m_1403ad0e0
