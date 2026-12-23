// src/f4staging/f4blk_142450000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14245d0e0
namespace f4m_14245d0e0 {
extern const char DAT_14302a188[];
extern const char DAT_14302a7f8[];

struct PngStruct
{
    char pad0[0x154];
    unsigned int mode;
    unsigned int flags;
    char pad15c[0x428 - 0x15c];
    int mngFeaturesPermitted;
};

struct PngColor8
{
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char gray;
};

struct PngUnknownChunk
{
    unsigned char name[5];
    char pad5[3];
    const unsigned char* data;
    unsigned __int64 size;
    unsigned char location;
    char pad19[7];
};

struct PngInfo
{
    unsigned int width;
    unsigned int height;
    unsigned int valid;
    char pad0c[0x24 - 0x0c];
    unsigned char bitDepth;
    unsigned char colorType;
    unsigned char compressionType;
    unsigned char filterType;
    unsigned char interlaceType;
    char pad29[0x34 - 0x29];
    unsigned int gamma;
    unsigned char srgbIntent;
    char pad39[0x58 - 0x39];
    PngColor8 sigBit;
    char pad5c[0xa0 - 0x5c];
    unsigned int xWhite;
    unsigned int yWhite;
    unsigned int xRed;
    unsigned int yRed;
    unsigned int xGreen;
    unsigned int yGreen;
    unsigned int xBlue;
    unsigned int yBlue;
    char padc0[0xe8 - 0xc0];
    PngUnknownChunk* unknownChunks;
    int unknownChunksNum;
    char padf4[0xf8 - 0xf4];
    const char* iccpName;
    const unsigned char* iccpProfile;
    unsigned int iccpProfileLen;
};

extern "C" void FUN_14247ec50(PngStruct* png_ptr);
extern "C" void FUN_14245f8e0(PngStruct* png_ptr, const char* message);
extern "C" void FUN_14247f7c0(PngStruct* png_ptr, unsigned int width, unsigned int height,
    int bitDepth, int colorType, int compressionType, int filterType, int interlaceType);
extern "C" void FUN_14247ff40(PngStruct* png_ptr, unsigned int gamma);
extern "C" void FUN_14247fff0(PngStruct* png_ptr, int intent);
extern "C" void FUN_142481e70(PngStruct* png_ptr, const char* name, unsigned int compressionType,
    const unsigned char* profile, int profileLen);
extern "C" void FUN_1424800a0(PngStruct* png_ptr, const PngColor8* sigBit, int colorType);
extern "C" void FUN_142480170(PngStruct* png_ptr, unsigned int xWhite, unsigned int yWhite,
    unsigned int xRed, unsigned int yRed, unsigned int xGreen, unsigned int yGreen,
    unsigned int xBlue, unsigned int yBlue);
extern "C" int FUN_142459480(PngStruct* png_ptr, const unsigned char* name);
extern "C" void FUN_14247ef30(PngStruct* png_ptr, const unsigned char* name,
    const unsigned char* data, unsigned __int64 size);

void FUN_14245d0e0(PngStruct* png_ptr, PngInfo* info_ptr) // png_write_info_before_PLTE // src: PDB 1.10.155
{
    if (png_ptr == nullptr || info_ptr == nullptr)
        return;

    const unsigned int& keepUnsafe = png_ptr->flags;

    if ((png_ptr->mode & 0x400u) == 0)
    {
        FUN_14247ec50(png_ptr);

        if ((png_ptr->mode & 0x1000u) != 0 && png_ptr->mngFeaturesPermitted != 0)
        {
            FUN_14245f8e0(png_ptr, DAT_14302a188);
            png_ptr->mngFeaturesPermitted = 0;
        }

        FUN_14247f7c0(png_ptr, info_ptr->width, info_ptr->height, info_ptr->bitDepth,
            info_ptr->colorType, info_ptr->compressionType, info_ptr->filterType,
            info_ptr->interlaceType);

        if ((info_ptr->valid & 0x1u) != 0)
            FUN_14247ff40(png_ptr, info_ptr->gamma);

        if ((info_ptr->valid & 0x800u) != 0)
            FUN_14247fff0(png_ptr, (int)info_ptr->srgbIntent);

        if ((info_ptr->valid & 0x1000u) != 0)
            FUN_142481e70(png_ptr, info_ptr->iccpName, 0, info_ptr->iccpProfile,
                (int)info_ptr->iccpProfileLen);

        if ((info_ptr->valid & 0x2u) != 0)
            FUN_1424800a0(png_ptr, &info_ptr->sigBit, info_ptr->colorType);

        if ((info_ptr->valid & 0x4u) != 0)
            FUN_142480170(png_ptr, info_ptr->xWhite, info_ptr->yWhite, info_ptr->xRed,
                info_ptr->yRed, info_ptr->xGreen, info_ptr->yGreen, info_ptr->xBlue,
                info_ptr->yBlue);

        if (info_ptr->unknownChunksNum != 0)
        {
            PngUnknownChunk* up;

            for (up = info_ptr->unknownChunks;
                 up < info_ptr->unknownChunks + info_ptr->unknownChunksNum;
                 ++up)
            {
                int keep = FUN_142459480(png_ptr, up->name);

                if (keep != 1 &&
                    up->location != 0 &&
                    (up->location & 0x2u) == 0 &&
                    (up->location & 0x4u) == 0 &&
                    (up->location & 0x8u) == 0 &&
                    ((up->name[3] & 0x20u) != 0 || keep == 3 ||
                     (keepUnsafe & 0x10000u) != 0))
                {
                    if (up->size == 0)
                        FUN_14245f8e0(png_ptr, DAT_14302a7f8);

                    FUN_14247ef30(png_ptr, up->name, up->data, up->size);
                }
            }
        }

        png_ptr->mode |= 0x400u;
    }
}
}   // namespace f4m_14245d0e0

// @f4 0x14245d8b0
namespace f4m_14245d8b0 {
// The C runtime's broken-down time and its UTC conversion (declared here: <time.h> marks it deprecated).
struct tm
{
	int tm_sec;
	int tm_min;
	int tm_hour;
	int tm_mday;
	int tm_mon;
	int tm_year;
	int tm_wday;
	int tm_yday;
	int tm_isdst;
};

extern "C" tm* _gmtime64(const int64_t* a_time);

// Fills a compact UTC date-time (year, month 1-12, day, hour, minute, second) from a 64-bit time value.

struct DateTime
{
	uint16_t year;   // 00
	uint8_t month;   // 02
	uint8_t day;     // 03
	uint8_t hour;    // 04
	uint8_t minute;  // 05
	uint8_t second;  // 06
};

void FUN_14245d8b0(DateTime* a_out, int64_t a_time)
{
	tm* utc = _gmtime64(&a_time);
	a_out->year = (uint16_t)(utc->tm_year + 1900);
	a_out->month = (uint8_t)(utc->tm_mon + 1);
	a_out->day = (uint8_t)utc->tm_mday;
	a_out->hour = (uint8_t)utc->tm_hour;
	a_out->minute = (uint8_t)utc->tm_min;
	a_out->second = (uint8_t)utc->tm_sec;
}
}   // namespace f4m_14245d8b0

// @f4 0x14245dc80
namespace f4m_14245dc80 {
struct PngState {
    uint8_t padding_0[0x200];
    size_t rowBytes;
    uint8_t padding_208[0x10];
    uint8_t* previousRow;
    uint8_t* currentRow;
    uint8_t* subRow;
    uint8_t* upRow;
    uint8_t* averageRow;
    uint8_t* paethRow;
    uint8_t padding_248[0x26];
    uint8_t filterMask;
    uint8_t padding_26f[0x1b9];
    uint32_t mngFeatures;
};

void FUN_14245f8e0(PngState* state, const char* message);
__declspec(noreturn) void FUN_14245fc40(PngState* state, const char* message);
uint8_t* FUN_142479690(PngState* state, size_t size);

void FUN_14245dc80(PngState* state, int method, int filters)
{
    if (state == 0)
        return;
    if ((state->mngFeatures & 4) != 0 && method == 0x40)
        method = 0;
    if (method != 0)
        FUN_14245fc40(state, "Unknown custom filter method");
    switch (static_cast<uint8_t>(filters)) {
    case 5:
    case 6:
    case 7:
        FUN_14245f8e0(state, "Unknown row filter for method 0");
    case 0:
        state->filterMask = 8;
        break;
    case 1:
        state->filterMask = 0x10;
        break;
    case 2:
        state->filterMask = 0x20;
        break;
    case 3:
        state->filterMask = 0x40;
        break;
    case 4:
        state->filterMask = 0x80;
        break;
    default:
        state->filterMask = static_cast<uint8_t>(filters);
        break;
    }
    if (state->currentRow != 0) {
        if ((state->filterMask & 0x10) != 0 && state->subRow == 0) {
            state->subRow = FUN_142479690(state, state->rowBytes + 1);
            state->subRow[0] = 1;
        }
        if ((state->filterMask & 0x20) != 0 && state->upRow == 0) {
            if (state->previousRow == 0) {
                FUN_14245f8e0(state, "Can't add Up filter after starting");
                state->filterMask &= 0xdf;
            } else {
                state->upRow = FUN_142479690(state, state->rowBytes + 1);
                state->upRow[0] = 2;
            }
        }
        if ((state->filterMask & 0x40) != 0 && state->averageRow == 0) {
            if (state->previousRow == 0) {
                FUN_14245f8e0(state, "Can't add Average filter after starting");
                state->filterMask &= 0xbf;
            } else {
                state->averageRow = FUN_142479690(state, state->rowBytes + 1);
                state->averageRow[0] = 3;
            }
        }
        if ((state->filterMask & 0x80) != 0 && state->paethRow == 0) {
            if (state->previousRow == 0) {
                FUN_14245f8e0(state, "Can't add Paeth filter after starting");
                state->filterMask &= 0x7f;
            } else {
                state->paethRow = FUN_142479690(state, state->rowBytes + 1);
                state->paethRow[0] = 4;
            }
        }
        if (state->filterMask == 0)
            state->filterMask = 8;
    }
}
}   // namespace f4m_14245dc80

// @f4 0x14245de80
namespace f4m_14245de80 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x3a8];
    uint8_t m3a8;
    uint8_t m3a8_hi; // +0x3a8
    uint8_t pad3aa[0x6];
    void* m3b0; // +0x3b0
    void* m3b8; // +0x3b8
    void* m3c0; // +0x3c0
};

void FUN_1424796f0(Object*, void*);

void FUN_14245de80(Object* apArg1, Tag)
{
    void* value = apArg1->m3b0;
    apArg1->m3a8 = 0x1; apArg1->m3a8_hi = 0x0;
    if (value != 0)
    {
        apArg1->m3b0 = 0;
        FUN_1424796f0(apArg1, value);
    }
    if (apArg1->m3b8 != 0)
    {
        void* value2 = apArg1->m3b8;
        apArg1->m3b8 = 0;
        FUN_1424796f0(apArg1, value2);
    }
    if (apArg1->m3c0 != 0)
    {
        void* value3 = apArg1->m3c0;
        apArg1->m3c0 = 0;
        FUN_1424796f0(apArg1, value3);
    }
}
}   // namespace f4m_14245de80
