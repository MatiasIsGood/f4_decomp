// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct _NV_MOSAIC_GRID_TOPO_V2;
struct _NV_RECT;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467356e0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429513c0
extern "C" _NvAPI_Status NvAPI_Mosaic_GetMosaicViewports(_NV_MOSAIC_GRID_TOPO_V2* pGridTopology, unsigned long baseWidth, unsigned long baseHeight, unsigned char bezelCorrected, unsigned long* totalWidth, unsigned long* totalHeight, _NV_RECT* viewports)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467356e0 == 0 && DAT_146734da8 != 0)
        DAT_1467356e0 = DAT_146734da8(0x7EBA036);
    if (DAT_1467356e0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(_NV_MOSAIC_GRID_TOPO_V2*, unsigned long, unsigned long, unsigned char, unsigned long*, unsigned long*, _NV_RECT*) = (_NvAPI_Status (*)(_NV_MOSAIC_GRID_TOPO_V2*, unsigned long, unsigned long, unsigned char, unsigned long*, unsigned long*, _NV_RECT*))DAT_1467356e0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x7EBA036, &callStart);
    retCode = cast(pGridTopology, baseWidth, baseHeight, bezelCorrected, totalWidth, totalHeight, viewports);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x7EBA036, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
