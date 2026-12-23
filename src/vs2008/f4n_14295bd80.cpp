// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum NVAPI_CREATE_PIXEL_SHADER_FLAGS { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735a90;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295bd80
extern "C" _NvAPI_Status NvAPI_D3D11_CreatePixelShaderEx(unsigned long* pDevice, const void* pShaderBytecode, unsigned __int64 BytecodeLength, unsigned long* pClassLinkage, NVAPI_CREATE_PIXEL_SHADER_FLAGS flags, unsigned long** ppPixelShader)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735a90 == 0 && DAT_146734da8 != 0)
        DAT_146735a90 = DAT_146734da8(0xD1747D38);
    if (DAT_146735a90 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, const void*, unsigned __int64, unsigned long*, NVAPI_CREATE_PIXEL_SHADER_FLAGS, unsigned long**) = (_NvAPI_Status (*)(unsigned long*, const void*, unsigned __int64, unsigned long*, NVAPI_CREATE_PIXEL_SHADER_FLAGS, unsigned long**))DAT_146735a90;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xD1747D38, &callStart);
    retCode = cast(pDevice, pShaderBytecode, BytecodeLength, pClassLinkage, flags, ppPixelShader);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xD1747D38, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
