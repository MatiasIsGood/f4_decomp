#include "f4_common.h"
#include <windows.h>

enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_ERROR = -1 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
void InitCriticalSection();
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern CRITICAL_SECTION DAT_146734d80;
extern int DAT_146734df0;
extern int DAT_146734e00;

// src: PC_PDB_2019 0x142938380
extern "C" _NvAPI_Status NvAPI_Initialize() {
    InitCriticalSection();
    EnterCriticalSection(&DAT_146734d80);
    ++DAT_146734df0;
    int prevRefCount = DAT_146734e00;
    _NvAPI_Status status = ValidateModuleHandle(NVAPI_MODULE_DEFAULT);
    if (status == NVAPI_OK)
        DAT_146734e00 = prevRefCount + 1;
    --DAT_146734df0;
    LeaveCriticalSection(&DAT_146734d80);
    return status;
}
