// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_PATH_DATATYPE { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735820;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142954d20
extern "C" _NvAPI_Status NvAPI_D3D9_CreatePathNV(unsigned long context, _NV_PATH_DATATYPE datatype, unsigned long numCommands, const unsigned char* commands, unsigned long* path)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735820 == 0 && DAT_146734da8 != 0)
        DAT_146735820 = DAT_146734da8(0x71329DF3);
    if (DAT_146735820 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, _NV_PATH_DATATYPE, unsigned long, const unsigned char*, unsigned long*) = (_NvAPI_Status (*)(unsigned long, _NV_PATH_DATATYPE, unsigned long, const unsigned char*, unsigned long*))DAT_146735820;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x71329DF3, &callStart);
    retCode = cast(context, datatype, numCommands, commands, path);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x71329DF3, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
