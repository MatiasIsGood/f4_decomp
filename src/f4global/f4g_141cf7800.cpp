#include "f4_common.h"
#include "Setting.h"

// src: RTTI (?ReadSetting@RegSettingCollection@@UEAA_NAEAVSetting@@@Z).
extern "C" __declspec(dllimport) long RegQueryValueExA(void* hKey, const char* name, uint32_t reserved,
                                                       uint32_t* type, uint8_t* data, uint32_t* size);
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);
void FUN_141c91f50(Setting* self, const char* value);

bool RegSettingCollection::ReadSetting(Setting& setting)
{
    bool ok = false;
    bool opened = false;
    const char* key = setting.pKey;
    if (!key)
        goto done;

    opened = (this->pHandle == 0);
    if (opened)
    {
        void** vt = *(void***)this;
        ((void(*)(void*, int))vt[5])(this, 0);
    }

    if (this->pHandle == 0)
        goto done;

    {
        uint32_t dataSize = setting.DataSize();
        int type = Setting::DataType(setting.pKey);
        uint32_t regType;
        switch (type) {
        case 0:  regType = 3; break;
        case 6:  regType = 1; break;
        default: regType = 4; break;
        }
        uint32_t outType = regType;

        char nameBuf[0x40];
        uint8_t dataBuf[0x104];
        const char* name;
        uint8_t* data;
        if (regType == 1)
        {
            strcpy_s(nameBuf, 0x40, key);
            nameBuf[0] = 's';
            name = nameBuf;
            dataBuf[0] = 0;
            dataSize = 0x104;
            data = dataBuf;
        }
        else
        {
            name = key;
            data = (uint8_t*)&setting.uValue;
        }

        long err = RegQueryValueExA(this->pHandle, name, 0, &outType, data, &dataSize);
        ok = (err == 0);
        if (ok && outType == 1)
            FUN_141c91f50(&setting, (const char*)dataBuf);
    }

done:
    if (opened)
    {
        void** vt = *(void***)this;
        ((void(*)(void*))vt[6])(this);
    }
    return ok;
}
