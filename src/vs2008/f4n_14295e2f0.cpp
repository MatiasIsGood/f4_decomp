// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct ID3D11MultiGPUDevice_V1;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735b60;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295e2f0
extern "C" _NvAPI_Status NvAPI_D3D11_CreateMultiGPUDevice(unsigned long* pDevice, unsigned long version, unsigned long* currentVersion, ID3D11MultiGPUDevice_V1** ppD3D11MultiGPUDevice, unsigned int maxGpus)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735b60 == 0 && DAT_146734da8 != 0)
        DAT_146735b60 = DAT_146734da8(0xBDB20007);
    if (DAT_146735b60 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long, unsigned long*, ID3D11MultiGPUDevice_V1**, unsigned int) = (_NvAPI_Status (*)(unsigned long*, unsigned long, unsigned long*, ID3D11MultiGPUDevice_V1**, unsigned int))DAT_146735b60;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xBDB20007, &callStart);
    retCode = cast(pDevice, version, currentVersion, ppD3D11MultiGPUDevice, maxGpus);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xBDB20007, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
