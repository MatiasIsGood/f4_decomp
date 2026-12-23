// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

// src: PDB 1.10.155 (member layout)
struct NV_HYBRID_APP_INFO
{
    unsigned long version;
    char appName[256];
    char friendlyName[256];
};

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467355c8;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14294e260
extern "C" _NvAPI_Status NvAPI_Hybrid_IsAppMigrationStateChangeable(NV_HYBRID_APP_INFO app, unsigned long* allowed)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467355c8 == 0 && DAT_146734da8 != 0)
        DAT_1467355c8 = DAT_146734da8(0x584CB0B6);
    if (DAT_1467355c8 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NV_HYBRID_APP_INFO, unsigned long*) = (_NvAPI_Status (*)(NV_HYBRID_APP_INFO, unsigned long*))DAT_1467355c8;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x584CB0B6, &callStart);
    retCode = cast(app, allowed);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x584CB0B6, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
