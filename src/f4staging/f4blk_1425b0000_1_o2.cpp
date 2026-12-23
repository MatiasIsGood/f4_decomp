// src/f4staging/f4blk_1425b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// @f4 0x1425b1060
namespace f4m_1425b1060 {
// Does nothing (an empty override or callback).
void FUN_1425b1060()
{
}
}   // namespace f4m_1425b1060

// @f4 0x1425b1070
namespace f4m_1425b1070 {
// src: reasoned name
struct Object {
    char unknown000[0x80];
    uint32_t mode;

    void FUN_1425b1070(uint32_t index);
};

// Sets the mode from a three-entry table.
void Object::FUN_1425b1070(uint32_t index)
{
    uint32_t modes[3] = { 1, 2, 3 };
    mode = modes[index];
}
}   // namespace f4m_1425b1070

// @f4 0x1425b10b0
namespace f4m_1425b10b0 {
uint64_t FUN_1425b1340(uint64_t, uint32_t);
uint64_t FUN_1425b1510(uint64_t);
uint64_t FUN_1425b1600(uint32_t, uint64_t, uint64_t);
uint64_t FUN_1425b1ad0(uint64_t, uint64_t, uint32_t);
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143043450[];
extern unsigned char DAT_142c4bb83[];

uint64_t FUN_1425b10b0(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x84);
    if (!(value61 == 0)) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x84) = 0;
        FUN_1425b1ad0(arg1, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
        FUN_1425b1ad0(arg1 + 0x38, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
        FUN_140044040(arg1 + 0x70, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x84) = 1;
    FUN_1425b1340(arg1, 0);
    FUN_1425b1510(arg1 + 0x38);
    return FUN_1425b1600(0, arg1, reinterpret_cast<uintptr_t>(DAT_143043450));
}
}   // namespace f4m_1425b10b0

// @f4 0x1425b1140
namespace f4m_1425b1140 {
extern "C" void FUN_1425b1ad0(void* self, void* str, uint32_t flags);
extern "C" void FUN_140044040(void* self, void* str, uint32_t flags);
extern "C" char DAT_142c4bb83;

struct Cls_1425b1140 {
    uint8_t unk00[0x38];
    uint8_t unk38[0x38];
    uint8_t unk70[0x14];
    uint8_t unk84;
};

extern "C" void FUN_1425b1140(Cls_1425b1140* self)
{
    self->unk84 = 0;
    FUN_1425b1ad0(self, &DAT_142c4bb83, 0);
    FUN_1425b1ad0(self->unk38, &DAT_142c4bb83, 0);
    FUN_140044040(self->unk70, &DAT_142c4bb83, 0);
}
}   // namespace f4m_1425b1140

// @f4 0x1425b1190
namespace f4m_1425b1190 {
extern "C" void FUN_1425b1340(void* self, uint32_t val);
extern "C" void FUN_1425b1510(void* self);
extern "C" void FUN_1425b1600(uint32_t a, void* b, const char* c);
extern "C" const char DAT_143043478[];

struct Cls_1425b1190 {
    uint8_t unk00[0x30];
    uint16_t f30;
    uint8_t unk32[0x36];
    uint16_t f68;
    uint8_t unk6a[0x1a];
    uint8_t f84;
};

extern "C" void FUN_1425b1190(Cls_1425b1190* self, uint8_t flag)
{
    if (self->f84 == 0 || flag != 0) {
        return;
    }
    if (self->f30 == 0) {
        FUN_1425b1340(self, 0);
    }
    if (self->f68 == 0) {
        FUN_1425b1510(&self->unk32[6]);
    }
    FUN_1425b1600(1, self, DAT_143043478);
}
}   // namespace f4m_1425b1190

// @f4 0x1425b11f0
namespace f4m_1425b11f0 {
const char* FUN_1425b11f0(uint32_t index)
{
    const char* names[4] = { "legacy_login", "legacy_login", "legacy_login", "legacy_login" };
    return names[index];
}
}   // namespace f4m_1425b11f0

// @f4 0x1425b1220
namespace f4m_1425b1220 {
extern const char DAT_142db9548[];
extern const char DAT_143043360[];
extern const char DAT_143043370[];

const char* FUN_1425b1220(uint32_t index)
{
    const char* names[3];
    names[0] = DAT_142db9548;
    names[1] = DAT_143043360;
    names[2] = DAT_143043370;
    return names[index];
}
}   // namespace f4m_1425b1220

// @f4 0x1425b1260
namespace f4m_1425b1260 {
uint32_t FUN_1425b1260(uint32_t index)
{
    uint32_t values[4] = { 2, 3, 1, 1 };
    return values[index];
}
}   // namespace f4m_1425b1260

// @f4 0x1425b12a0
namespace f4m_1425b12a0 {
uint32_t FUN_1425b12a0(uint32_t index)
{
    uint32_t values[4];
    values[0] = 3;
    values[1] = 3;
    values[2] = 1;
    values[3] = 2;
    return values[index];
}
}   // namespace f4m_1425b12a0

// @f4 0x1425b12e0
namespace f4m_1425b12e0 {
// Reasoned: maps an index 0-2 to the values 1-3.
int32_t FUN_1425b12e0(uint32_t index)
{
    int32_t values[3] = { 1, 2, 3 };
    return values[index];
}
}   // namespace f4m_1425b12e0

// @f4 0x1425b1310
namespace f4m_1425b1310 {
// Maps a kind (0-3) to its group.
int32_t FUN_1425b1310(uint32_t kind)
{
    int32_t groups[4] = { 0, 0, 1, 2 };
    return groups[kind];
}
}   // namespace f4m_1425b1310

// @f4 0x1425b1340
namespace f4m_1425b1340 {
typedef void (*Callback)(__int64);
typedef __int64 (*Callback2)(__int64, unsigned char);
typedef __int64 (*Callback3)(__int64);
extern __int64 DAT_142c185d8;
extern unsigned char DAT_143043380[];
extern unsigned char DAT_1438b0b88[];
extern int DAT_1438b0b90;
extern unsigned char DAT_1438b0ba0[];
extern int DAT_1438b0ba8;
extern unsigned char DAT_1438b0bb8[];
extern int DAT_1438b0bc0;
extern unsigned char DAT_1438b0bd0[];
extern int DAT_1438b0bd8;
extern __int64 DAT_145b5be58;
void FUN_14010a0a0();
void FUN_141c91e10(__int64);
__int64 FUN_1425b1aa0(__int64, __int64, int, int, int, int, int, int);

__int64 FUN_1425b1340(__int64 value, unsigned char flag)
{
    struct Locals {
        int first;
        unsigned short second;
        unsigned short third;
        unsigned char fourth;
        unsigned char fifth;
        unsigned char sixth;
        unsigned char seventh;
        unsigned char eighth;
        unsigned char ninth;
        unsigned char tenth;
        unsigned char eleventh;
        int twelfth;
        int item13;
        int item14;
        int item15;
    } locals;
    __int64 ptr;
    ((Callback)DAT_142c185d8)((__int64)&locals);
    unsigned int value2 = locals.third;
    unsigned int value3 = locals.second;
    unsigned int value4 = locals.fourth;
    unsigned int value5 = locals.eighth;
    unsigned int value6 = locals.first;
    unsigned int value7 = value4 << 8;
    unsigned int value8 = value5 << 8;
    unsigned int value9 = (value3 << 16) | value2;
    unsigned int value10 = locals.fifth;
    unsigned int value11 = value6;
    unsigned int value12 = value7 | value10;
    unsigned int value13 = locals.sixth;
    unsigned int value14 = value9;
    unsigned int value15 = value12 << 8;
    unsigned int value16 = value14 >> 16;
    locals.item13 = value9;
    unsigned int value17 = ((value15 | value13) << 8) | (unsigned int)locals.seventh;
    unsigned int value18 = value8 | (unsigned int)locals.ninth;
    unsigned int value19 = locals.tenth;
    unsigned int value20 = value17;
    unsigned int value21 = value18 << 8;
    unsigned int value22 = value20 >> 16;
    unsigned int value23 = (unsigned short)value17;
    unsigned int value24 = value21 | value19;
    unsigned int value25 = locals.eleventh;
    locals.item14 = value17;
    unsigned int value26 = (value24 << 8) | value25;
    __int64 result = FUN_1425b1aa0(value, (__int64)DAT_143043380, value11, value16, (unsigned int)(unsigned short)value9, value22, value23, value26);
    if ((unsigned char)(unsigned int)flag != 0) {
        DAT_1438b0b90 = value6;
        FUN_141c91e10((__int64)DAT_1438b0b88);
        DAT_1438b0ba8 = value9;
        FUN_141c91e10((__int64)DAT_1438b0ba0);
        DAT_1438b0bc0 = value17;
        FUN_141c91e10((__int64)DAT_1438b0bb8);
        DAT_1438b0bd8 = value26;
        FUN_141c91e10((__int64)DAT_1438b0bd0);
        FUN_14010a0a0();
        ptr = DAT_145b5be58;
        result = ptr + 8;
        if (result != 0) {
            result = ((Callback2)*(__int64*)((char*)*(__int64*)ptr + 0x28))(ptr, 1);
            if ((unsigned char)result != 0) {
                ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x40))(ptr);
                result = ((Callback3)*(__int64*)((char*)*(__int64*)ptr + 0x30))(ptr);
            }
        }
    }
    return result;
}
}   // namespace f4m_1425b1340

// @f4 0x1425b14b0
namespace f4m_1425b14b0 {
extern int DAT_1438b0b90;
extern int DAT_1438b0ba8;
extern int DAT_1438b0bc0;
extern int DAT_1438b0bd8;
extern unsigned char DAT_1438b0b88[];
extern unsigned char DAT_1438b0ba0[];
extern unsigned char DAT_1438b0bb8[];
extern unsigned char DAT_1438b0bd0[];
void FUN_141c91e10(void*);

void FUN_1425b14b0()
{
    DAT_1438b0b90 = 0;
    FUN_141c91e10(DAT_1438b0b88);
    DAT_1438b0ba8 = 0;
    FUN_141c91e10(DAT_1438b0ba0);
    DAT_1438b0bc0 = 0;
    FUN_141c91e10(DAT_1438b0bb8);
    DAT_1438b0bd8 = 0;
    FUN_141c91e10(DAT_1438b0bd0);
}
}   // namespace f4m_1425b14b0

// @f4 0x1425b1510
namespace f4m_1425b1510 {
extern char DAT_142c4bb83[];
extern "C" {
extern uint8_t DAT_1438b0b88;
extern uint32_t DAT_1438b0b90;
extern uint8_t DAT_1438b0ba0;
extern uint32_t DAT_1438b0ba8;
extern uint16_t DAT_1438b0baa;
extern uint8_t DAT_1438b0bb8;
extern uint32_t DAT_1438b0bc0;
extern uint16_t DAT_1438b0bc2;
extern uint8_t DAT_1438b0bd0;
extern uint32_t DAT_1438b0bd8;
extern const char DAT_143043380;

void* FUN_1414813f0(void* obj);
bool FUN_14292c6d0(void* value);
void FUN_141c91e10(void* cache);
void FUN_1425b1ad0(void* obj, const char* text, uint32_t arg);
void FUN_1425b1340(void* obj, bool value);
void FUN_1425b1aa0(void* obj, const char* format, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);
}

void FUN_1425b1510(void* obj)
{
    if (!FUN_14292c6d0(FUN_1414813f0(obj)))
    {
        DAT_1438b0b90 = 0;
        FUN_141c91e10(&DAT_1438b0b88);
        DAT_1438b0ba8 = 0;
        FUN_141c91e10(&DAT_1438b0ba0);
        DAT_1438b0bc0 = 0;
        FUN_141c91e10(&DAT_1438b0bb8);
        DAT_1438b0bd8 = 0;
        FUN_141c91e10(&DAT_1438b0bd0);
        return FUN_1425b1ad0(obj, reinterpret_cast<const char*>(DAT_142c4bb83), 0);
    }

    uint32_t formattedId = DAT_1438b0b90;
    if (formattedId == 0)
        return FUN_1425b1340(obj, true);

    uint32_t part7 = (uint16_t)DAT_1438b0bc0;
    uint32_t part6 = (uint16_t)DAT_1438b0bc2;
    uint32_t part8 = DAT_1438b0bd8;
    uint32_t part5 = (uint16_t)DAT_1438b0ba8;
    uint32_t part4 = (uint16_t)DAT_1438b0baa;
    return FUN_1425b1aa0(obj, &DAT_143043380, formattedId, part4, part5, part6, part7, part8);
}
}   // namespace f4m_1425b1510

// @f4 0x1425b1600
namespace f4m_1425b1600 {
class BSString {
public:
  char *pData;
  unsigned short usDataLen, usBufferLen;
  BSString() : pData(0), usDataLen(0), usBufferLen(0) {}
};
extern bool FUN_140044040(void *, const char *, size_t);
extern int FUN_1400431d0(char *, size_t, const char *, ...);
extern int FUN_14006e490(void *, const char *, ...);
namespace BSPlatform {
struct BSEventLogInfo {
  int eEventType;
  __int64 iTimestamp;
  BSString sSessionId, sBizIntEventType, sPayload;
  BSEventLogInfo() : eEventType(99), iTimestamp(0) {}
  ~BSEventLogInfo();
};
struct BSStaticString40 {
  char storage[40];
  BSString string;
};
class BSBizIntEventManager {
public:
  BSStaticString40 sSessionUuid, sPersistentUuid;
  BSString sAccountId;
  unsigned eMenuTypeOn;
};
void LogEventToBNet(BSEventLogInfo const &, const char *);
} // namespace BSPlatform
namespace {
enum InternalEventType : unsigned {
  EventLogin,
  EventLogout,
  EventStart,
  EventStop
};
inline const char *EventName(InternalEventType type) {
  const char *names[] = {"legacy_login", "legacy_login", "legacy_login",
                         "legacy_login"};
  return names[type];
}
inline unsigned EcosystemIndex(unsigned menu) {
  unsigned indices[] = {0, 0, 1, 2};
  return indices[menu];
}
inline const char *Ecosystem(unsigned menu) {
  unsigned index = EcosystemIndex(menu);
  const char *names[] = {"null", "\"creators club\"", "\"mods menu\""};
  return names[index];
}
inline unsigned Reason(InternalEventType type) {
  unsigned reasons[] = {3, 3, 1, 2};
  return reasons[type];
}
inline unsigned Action(InternalEventType type) {
  unsigned actions[] = {2, 3, 1, 1};
  return actions[type];
}
// src: PC_PDB_2019 0x1425b1600
void LogClientEventToBNet(
    InternalEventType aeInternalEventType,
    const BSPlatform::BSBizIntEventManager &aBizIntEventManager,
    const char *apFormat, ...) {
  char szBuffer[1024] = "";
  va_list args;
  va_start(args, apFormat);
  vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
  va_end(args);
  BSPlatform::BSEventLogInfo logEventInfo;
  FUN_140044040(&logEventInfo.sBizIntEventType, EventName(aeInternalEventType),
                0);
  const char *session = aBizIntEventManager.sSessionUuid.string.pData;
  FUN_140044040(&logEventInfo.sSessionId, session ? session : "", 0);
  char szPersistentUuid[260] = "null";
  const char *uuid = aBizIntEventManager.sPersistentUuid.string.pData;
  if (uuid && *uuid)
    FUN_1400431d0(szPersistentUuid, sizeof(szPersistentUuid), "\"%s\"", uuid);
  char szAccountId[260] = "null";
  const char *account = aBizIntEventManager.sAccountId.pData;
  if (account && *account)
    FUN_1400431d0(szAccountId, sizeof(szAccountId), "\"%s\"", account);
  FUN_14006e490(&logEventInfo.sPayload,
                "{ \"account_id\": %s, \"action_type\": %u, \"reason\": %u, "
                "\"ecosystem\": %s, \"persistent_uuid\": %s }",
                szAccountId, Action(aeInternalEventType),
                Reason(aeInternalEventType),
                Ecosystem(aBizIntEventManager.eMenuTypeOn), szPersistentUuid);
  BSPlatform::LogEventToBNet(logEventInfo, szBuffer);
}

} // namespace
}   // namespace f4m_1425b1600

// @f4 0x1425b1870
namespace f4m_1425b1870 {
// FUN_1425b1870: returns the constant 10.
// src: reasoned â€” immediate-return shape.
int FUN_1425b1870(void* self) { return 10; }
}   // namespace f4m_1425b1870

// @f4 0x1425b1880
namespace f4m_1425b1880 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned int u38;
};



Object* FUN_1425b1880(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = (unsigned int)auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_1425b1880

// @f4 0x1425b18b0
namespace f4m_1425b18b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* manager, unsigned* state);
void FUN_141b0f2e0(unsigned char* manager, void* block, bool aligned);

namespace BSPlatform
{

struct BSEventLogInfo
{
    int eEventType;
    __int64 iTimestamp;
    struct String
    {
        char* data;
        unsigned short length;
        unsigned short capacity;
        ~String()
        {
            char* block = data;
            if (block) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, block, false);
                data = nullptr;
            }
        }
    } sSessionId, sBizIntEventType, sPayload;

    ~BSEventLogInfo();
};

} // namespace BSPlatform

// src: PC_PDB_2019 0x1425b18b0
BSPlatform::BSEventLogInfo::~BSEventLogInfo()
{
}
}   // namespace f4m_1425b18b0

// @f4 0x1425b19a0
namespace f4m_1425b19a0 {
// src: PC_PDB_2019 0x1425b19a0
// Case-insensitive string comparison; a null argument equals only an empty string.
struct BSStringT
{
    char* data;
    uint16_t length;
    uint16_t capacity;

    const char* Text() const { return data ? data : ""; }

    int Compare(const char* other) const
    {
        const char* text = Text();
        if (other)
            return _stricmp(text, other);
        return data != 0;
    }

    bool FUN_1425b19a0(const char* other) const;
};

bool BSStringT::FUN_1425b19a0(const char* other) const
{
    return Compare(other) != 0;
}
}   // namespace f4m_1425b19a0

// @f4 0x1425b1aa0
namespace f4m_1425b1aa0 {
void FUN_1425b1bd0(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of FUN_1425b1bd0: it packs its arguments into a va_list and forwards them).
void FUN_1425b1aa0(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_1425b1bd0(target, format, args);
    va_end(args);
}
}   // namespace f4m_1425b1aa0

// @f4 0x1425b1ad0
namespace f4m_1425b1ad0 {
struct _1425b1ad0_StaticString {
    char buf[0x28];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_1425b1ad0(const char* src, size_t maxLen);
};


bool _1425b1ad0_StaticString::Set_1425b1ad0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x28;
        if (maxLen > 0x28) {
            maxLen = 0x28;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_1425b1ad0

// @f4 0x1425b1bd0
namespace f4m_1425b1bd0 {
struct FixedString_1425b1bd0 {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint64_t b020;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int FUN_1425b1bd0(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_1425b1bd0::FUN_1425b1bd0(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 40;
        if (needed > 40) {
            needed = 40;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_1425b1bd0

// @f4 0x1425b1cf0
namespace f4m_1425b1cf0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18And20And28And30And38And40And44And48And4CAnd50And58And60And68(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 56) = 0;
    *reinterpret_cast<uint32_t*>(fields + 64) = 0;
    fields[68] = 0;
    *reinterpret_cast<uint32_t*>(fields + 72) = 0;
    *reinterpret_cast<uint16_t*>(fields + 76) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint32_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint32_t*>(fields + 104) = 0;
    return fields;
}
}   // namespace f4m_1425b1cf0

// @f4 0x1425b1d40
namespace f4m_1425b1d40 {
struct ServiceConfiguration;
void FUN_1425b23b0(ServiceConfiguration *, bool);
void FUN_1425b1fa0(ServiceConfiguration *, bool);
void FUN_1425b2070(ServiceConfiguration *, bool);
void FUN_1425b2140(ServiceConfiguration *, bool);
void FUN_1425b2210(ServiceConfiguration *, bool);
void FUN_1425b22e0(ServiceConfiguration *, bool);
void FUN_1425b2480(ServiceConfiguration *);

void FUN_1425b1d40(ServiceConfiguration *configuration, const char *name,
                   bool refresh, bool save) {
  if (_stricmp(name, "Auto") == 0)
    FUN_1425b23b0(configuration, save);
  else if (_stricmp(name, "Dev") == 0 || _stricmp(name, "Development") == 0 ||
           _stricmp(name, "Sandbox") == 0)
    FUN_1425b1fa0(configuration, save);
  else if (_stricmp(name, "Test") == 0 || _stricmp(name, "Testing") == 0 ||
           _stricmp(name, "QA") == 0)
    FUN_1425b2070(configuration, save);
  else if (_stricmp(name, "Int") == 0 || _stricmp(name, "Integration") == 0 ||
           _stricmp(name, "BGS") == 0)
    FUN_1425b2140(configuration, save);
  else if (_stricmp(name, "Stage") == 0 || _stricmp(name, "Staging") == 0)
    FUN_1425b2210(configuration, save);
  else if (_stricmp(name, "Cert") == 0 || _stricmp(name, "CertB") == 0 ||
           _stricmp(name, "Certification") == 0)
    FUN_1425b22e0(configuration, save);
  else if (_stricmp(name, "Prod") == 0 || _stricmp(name, "Production") == 0 ||
           _stricmp(name, "Live") == 0)
    FUN_1425b23b0(configuration, save);
  if (refresh)
    FUN_1425b2480(configuration);
}
}   // namespace f4m_1425b1d40

// @f4 0x1425b1f90
namespace f4m_1425b1f90 {
// Returns the fixed value 0x190; what the value means is not known yet.
int FUN_1425b1f90()
{
    return 0x190;
}
}   // namespace f4m_1425b1f90

// @f4 0x1425b1fa0
namespace f4m_1425b1fa0 {
// A string member (16 bytes), set from a C string.
struct FUN_1425b1fa0_String
{
    void FUN_140044040(const char* text, uint32_t length); // assigns (length 0: measure it)
    uint8_t data[0x10];
};

extern const char* DAT_1438b0be8;
extern const char* DAT_1438b0bf0;
extern const char* DAT_1438b0bf8;
extern const char* DAT_1438b0c00;
extern const char* DAT_1438b0c10;
extern const char* DAT_1438b0c18;
extern bool        DAT_1438b0c08;
extern bool        DAT_1438b0c09;
extern uint32_t    DAT_1438b0c0c;
extern bool        DAT_1465a3260;

// Reasoned: a block of default settings, filled from the global defaults.
struct FUN_1425b1fa0_Settings
{
    void FUN_1425b1fa0(bool alternate);

    uint32_t             version;  // 0x00
    uint32_t             unk04;
    FUN_1425b1fa0_String name;     // 0x08
    FUN_1425b1fa0_String path;     // 0x18
    uint32_t             unk28;    // 0x28
    uint32_t             unk2C;    // 0x2c
    FUN_1425b1fa0_String format;   // 0x30
    uint32_t             unk40;    // 0x40
    bool                 unk44;    // 0x44
    uint8_t              unk45[3];
    uint32_t             unk48;    // 0x48
    bool                 unk4C;    // 0x4c
    bool                 unk4D;    // 0x4d
    uint8_t              unk4E[2];
    FUN_1425b1fa0_String extra1;   // 0x50
    FUN_1425b1fa0_String extra2;   // 0x60
};

void FUN_1425b1fa0_Settings::FUN_1425b1fa0(bool alternate)
{
    version = 1;
    name.FUN_140044040(alternate ? DAT_1438b0bf0 : DAT_1438b0be8, 0);
    path.FUN_140044040(DAT_1438b0bf8, 0);
    unk28 = 5;
    unk2C = 6;
    format.FUN_140044040(DAT_1438b0c00, 0);
    unk40 = 1;
    unk44 = DAT_1438b0c08;
    unk48 = DAT_1438b0c0c;
    unk4C = DAT_1438b0c09;
    unk4D = DAT_1465a3260;
    extra1.FUN_140044040(DAT_1438b0c10, 0);
    extra2.FUN_140044040(DAT_1438b0c18, 0);
}
}   // namespace f4m_1425b1fa0
