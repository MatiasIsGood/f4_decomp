#include "f4_common.h"

#include <stdlib.h>
#include <windows.h>
extern "C" {
#include <hidsdi.h>
}

// src: reasoned names from the pad lookup and HID handle use.
struct PadRecordPrefix
{
    const void* context;
    uint32_t padId;
    HANDLE hidDevice;
};

extern unsigned char DAT_145b65d60[];
extern unsigned char DAT_145b66ca0[];
extern void* (*DAT_145b67288)(size_t);
extern void (*DAT_145b67280)(void*);
extern uint32_t FUN_141b358a0(unsigned char prefix, const unsigned char* report, int length);

// src: reasoned name from the pad lookup and HID feature report call.
unsigned int FUN_141b38080(uint32_t padId, const unsigned char* report, unsigned short length)
{
    const unsigned char* cursor = DAT_145b65d60;
    // Q14: Keep the table bound in the signed address comparison.
    const intptr_t end = reinterpret_cast<intptr_t>(DAT_145b66ca0);
    HANDLE device = NULL;
    do
    {
        const PadRecordPrefix& entry = *reinterpret_cast<const PadRecordPrefix*>(cursor);
        if (entry.context && entry.padId == padId)
        {
            device = entry.hidDevice;
            break;
        }
        cursor += 0x1e8;
    } while (reinterpret_cast<intptr_t>(cursor) < end);

    unsigned int result;
    if (!device)
        result = 0x8001002d;
    else
    {
        PHIDP_PREPARSED_DATA preparsed;
        if (HidD_GetPreparsedData(device, &preparsed))
        {
            HIDP_CAPS caps;
            memset(&caps, 0, sizeof(caps));
            if (HidP_GetCaps(preparsed, &caps) != HIDP_STATUS_SUCCESS)
            {
                HidD_FreePreparsedData(preparsed);
                return 0x8001002b;
            }
            const unsigned int capacity = caps.FeatureReportByteLength;
            if (capacity >= length)
            {
                const size_t allocationSize = capacity;
                unsigned char* buffer;
                if (DAT_145b67288)
                    buffer = static_cast<unsigned char*>(DAT_145b67288(allocationSize));
                else
                    buffer = static_cast<unsigned char*>(malloc(allocationSize));
                if (buffer)
                {
                    // Q14: Assign both checksum flag values before filling the report.
                    bool needsChecksum;
                    if (capacity > 0x40)
                        needsChecksum = true;
                    else
                        needsChecksum = false;
                    memset(buffer, 0, allocationSize);
                    memcpy(buffer, report, length);
                    if (needsChecksum)
                    {
                        const uint32_t checksum = FUN_141b358a0(0x53, buffer, length);
                        const unsigned int offset = length - 4;
                        memcpy(&buffer[offset], &checksum, sizeof(checksum));
                    }
                    const BOOLEAN sent = HidD_SetFeature(device, buffer, length);
                    result = sent ? 0 : 0x8001002b;
                    GetLastError();
                    if (DAT_145b67280)
                        DAT_145b67280(buffer);
                    else
                        free(buffer);
                }
                else
                    result = 0x80010004;
            }
            else
                result = 0x80010028;
            HidD_FreePreparsedData(preparsed);
        }
        else
            result = 0x8001002b;
    }
    return result;
}
