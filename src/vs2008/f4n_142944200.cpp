// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum NV_GPS_PS_STATUS { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735240;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142944200
extern "C" _NvAPI_Status NvAPI_GPS_SetPowerSteeringStatus(NV_GPS_PS_STATUS PowerSteeringStatus)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735240 == 0 && DAT_146734da8 != 0)
        DAT_146735240 = DAT_146734da8(0x9723D3A2);
    if (DAT_146735240 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NV_GPS_PS_STATUS) = (_NvAPI_Status (*)(NV_GPS_PS_STATUS))DAT_146735240;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x9723D3A2, &callStart);
    retCode = cast(PowerSteeringStatus);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x9723D3A2, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
