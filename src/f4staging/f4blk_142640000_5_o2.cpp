// src/f4staging/f4blk_142640000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <assert.h>
#include <new>

// @f4 0x142645050
namespace f4m_142645050 {
// Logging switches and the category tag the string code reports under.
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return DAT_1465a22c8 != 0 && DAT_1438b09d4 <= level && DAT_1438b09d8 >= 0;
}

// A wide string with room for 128 characters in place; longer contents move to a heap block.
struct FixedString128
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x80];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x80 - 1;
    }
};

void FUN_142610b40(FixedString128* string, size_t capacity);

// Appends count characters from source.
void FUN_142645050(FixedString128* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                FUN_142610b40(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        FUN_142577820(4, &DAT_1430383c0, DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_142645050

// @f4 0x1426453a0
namespace f4m_1426453a0 {
// src: string in the exe ("server < BNetServer::Count" assertion in src\network\ConnectionInfo.cpp)
namespace BNetServer
{
    enum Type
    {
        Count = 20
    };
}

struct ServerEndpoint;

size_t FUN_14259b740(const char* string);                                              // string length
void FUN_142645630(void* buffer, const char* string, size_t size);                   // copies a string into a buffer
void FUN_1426458d0(const char* url, uint16_t port, const char* extra, ServerEndpoint* endpoint);  // parses the URL into the endpoint

extern const wchar_t DAT_143042840[];  // L"static_cast< int >( server ) >= 0 && server < BNetServer::Count"
extern const wchar_t DAT_143057ea0[];  // L"src\\network\\ConnectionInfo.cpp"

// src: string in the exe (src\network\ConnectionInfo.cpp)
class ConnectionInfo
{
public:
    void SetServer(BNetServer::Type server, const char* url, const char* name, uint16_t port, const char* extra);
};

// One 0xA68-byte endpoint record per server.
struct ServerEndpoint
{
    void* GetName() { return (char*)this + 0x120; }
};

// reasoned name: fills in the endpoint record of one Bethesda.net server
void ConnectionInfo::SetServer(BNetServer::Type server, const char* url, const char* name, uint16_t port, const char* extra)
{
    if (!(static_cast< int >( server ) >= 0 && server < BNetServer::Count))
        _wassert(DAT_143042840, DAT_143057ea0, 195);
    ServerEndpoint* endpoint = (ServerEndpoint*)((char*)this + (ptrdiff_t)server * 0xA68);
    FUN_142645630(endpoint->GetName(), name, FUN_14259b740(name) + 1);
    FUN_1426458d0(url, port, extra, endpoint);
}
}   // namespace f4m_1426453a0

// @f4 0x142645430
namespace f4m_142645430 {
size_t FUN_14259b740(const char* text);

// A text buffer filled by FUN_142645630.
struct TextBuffer {
    void FUN_142645630(const char* text, size_t size);
};

// What is known about one of the servers.
struct ServerInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    TextBuffer address;
    uint8_t unk121;
    uint16_t unk122;
    uint32_t unk124;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
};

struct Connector;
void* FUN_142645ad0(Connector* connector, uint16_t port, uint32_t options, void* context, ServerInfo* server);

// The servers of the online service, by number.
struct ConnectionInfo {
    enum { ServerCount = 20 };

    void* FUN_142645430(int32_t server, Connector* connector, const char* address, uint16_t port, uint32_t options,
                        void* context);

    ServerInfo servers[ServerCount];
};

// Records the address of one of the servers and starts connecting to it.
void* ConnectionInfo::FUN_142645430(int32_t server, Connector* connector, const char* address, uint16_t port,
                                    uint32_t options, void* context)
{
    (void)((static_cast<int>(server) >= 0 && server < ServerCount)
           || (_wassert(L"static_cast< int >( server ) >= 0 && server < BNetServer::Count",
                        L"src\\network\\ConnectionInfo.cpp", 200),
               0));
    ServerInfo* info = &servers[server];
    info->address.FUN_142645630(address, FUN_14259b740(address) + 1);
    return FUN_142645ad0(connector, port, options, context, info);
}
}   // namespace f4m_142645430

// @f4 0x1426454e0
namespace f4m_1426454e0 {
enum class BNetServer : int32_t
{
    Count = 20
};

struct ConnectionInfo
{
    uint8_t connectionState[0xa68];
};

ConnectionInfo* FUN_1426454e0(ConnectionInfo* entries, BNetServer server)
{
    if (!(static_cast<int32_t>(server) >= 0 && server < BNetServer::Count))
    {
        _wassert(L"static_cast< int >( server ) >= 0 && server < BNetServer::Count", L"src\\network\\ConnectionInfo.cpp", 136);
    }
    return entries + static_cast<int32_t>(server);
}
}   // namespace f4m_1426454e0

// @f4 0x142645560
namespace f4m_142645560 {
extern "C" void* DAT_142c17b18;
extern "C" const char DAT_143057ea0[];
extern "C" const char DAT_143042840[];

extern "C" uint8_t* FUN_142645560(uint8_t* self, int32_t index)
{
    int32_t idx = index;
    if ((uint32_t)idx > 0x13) {
        typedef void (__cdecl *WassertFn)(const char*, const char*, uint32_t);
        reinterpret_cast<WassertFn>(DAT_142c17b18)(DAT_143042840, DAT_143057ea0, 0x83);
    }
    return self + (int64_t)idx * 0xA68;
}
}   // namespace f4m_142645560

// @f4 0x1426455f0
namespace f4m_1426455f0 {
uint64_t FUN_14259b740(void* source);
uint64_t FUN_142645630(void* object, void* source, uint64_t count);

uint64_t FUN_1426455f0(void* object, void* source)
{
    uint64_t count = FUN_14259b740(source);
    return FUN_142645630(object, source, count + 1);
}
}   // namespace f4m_1426455f0

// @f4 0x1426457d0
namespace f4m_1426457d0 {
extern "C" uint64_t FUN_14259b740(void* self);
extern "C" void FUN_142645630(void* self, void* a, uint64_t b);
extern "C" void FUN_1426458d0(void* self, uint16_t a, void* b, void* c);

extern "C" void FUN_1426457d0(void* self, void* a, uint16_t b, void* c, void* d)
{
    uint64_t len = FUN_14259b740(a);
    FUN_142645630(static_cast<uint8_t*>(d) + 0x120, a, len + 1);
    FUN_1426458d0(self, b, c, d);
}
}   // namespace f4m_1426457d0

// @f4 0x142645850
namespace f4m_142645850 {
struct FormatArguments;
struct FormatBuffer
{
    char* begin;
    char* end;
    char* limit;
    size_t length;
    char inlineStorage[256];
};

struct FormatState
{
    FormatBuffer output;
    FormatBuffer source;
};

size_t FUN_14259b740(const char* text);
void FUN_142645630(FormatBuffer* buffer, const char* text, size_t count);
void FUN_142645ad0(const char* format, uint16_t flags, uint32_t mode,
                  const FormatArguments* arguments, FormatState* state);

void FUN_142645850(const char* format, const char* source, uint16_t flags,
                  uint32_t mode, const FormatArguments* arguments, FormatState* state)
{
    const size_t length = FUN_14259b740(source);
    FUN_142645630(&state->source, source, length + 1);
    return FUN_142645ad0(format, flags, mode, arguments, state);
}
}   // namespace f4m_142645850

// @f4 0x1426458d0
namespace f4m_1426458d0 {

extern void* DAT_1438b8f88;
extern void* DAT_1438b8f90;
extern void* DAT_1438b8f98;
extern void* DAT_1438b8fa0;

extern "C" uint64_t FUN_14259b740(uint64_t obj);
extern "C" uint32_t FUN_14259b790(uint64_t obj, const void* key, uint32_t size);
extern "C" void FUN_1426b6270(void* dst, void* src);
extern "C" void FUN_1426b6390(void* dst, void* src);
extern "C" void FUN_142644df0(void* obj, uint64_t value);
extern "C" void FUN_142645630(uint64_t obj, uint64_t a2, uint64_t a3);

// The sub-object at +0x248 that FUN_142644df0 fills; fields are named by their offsets.
struct FUN_1426458d0_Block
{
    uint64_t field00;
    uint64_t field08;
    uint8_t pad10[8];
    uint64_t field18;
    uint8_t field20;
};

struct FUN_1426458d0_Target
{
    uint8_t pad00[0x240];
    uint16_t field240;
    uint8_t field242;
    uint8_t pad243;
    uint32_t field244;
    FUN_1426458d0_Block block248;
};

// src: PC_PDB_2019 0x1426458d0
void FUN_1426458d0(uint64_t obj, uint16_t value, uint64_t arg3, FUN_1426458d0_Target* target)
{
    uint64_t result[2];
    uint64_t count;
    uint32_t status;

    {
        uint64_t pair[2];
        pair[0] = obj;
        pair[1] = FUN_14259b740(obj);
        FUN_1426b6390(result, pair);
    }
    count = result[1];

    if (count == 0)
    {
        FUN_1426458d0_Block* block = &target->block248;
        target->field240 = value;
        target->field244 = (uint32_t)count;
        target->field242 = (uint8_t)count;
        block->field18 = count;
        block->field20 = (uint8_t)count;
        block->field08 = block->field00;
        FUN_142644df0(block, arg3);

        status = FUN_14259b790(obj, DAT_1438b8f90, 8);
        if (status == 0)
            target->field242 = 1;

        uint64_t pair[2];
        pair[0] = obj;
        pair[1] = FUN_14259b740(obj);
        uint64_t out[2];
        FUN_1426b6270(out, pair);
        FUN_142645630((uint64_t)target, out[0], out[1]);
        return;
    }

    if (count >= 4)
    {
        status = FUN_14259b790(result[0], DAT_1438b8f88, 4);
        if (status != 0)
            count = result[1];
        else
        {
            FUN_1426458d0_Block* block = &target->block248;
            target->field240 = value;
            target->field244 = 0;
            target->field242 = 0;
            block->field18 = 0;
            block->field20 = 0;
            block->field08 = block->field00;
            FUN_142644df0(block, arg3);
            status = FUN_14259b790(obj, DAT_1438b8f90, 8);
            if (status == 0)
                target->field242 = 1;

            uint64_t pair[2];
            uint64_t src[2];
            src[0] = obj;
            src[1] = FUN_14259b740(obj);
            FUN_1426b6270(pair, src);
            FUN_142645630((uint64_t)target, pair[0], pair[1]);
            return;
        }
    }

    if (count >= 2)
    {
        status = FUN_14259b790(result[0], DAT_1438b8f98, 2);
        if (status == 0)
        {
            FUN_1426458d0_Block* block = &target->block248;
            target->field242 = (uint8_t)status;
            target->field240 = value;
            target->field244 = 1;
            block->field18 = 0;
            block->field20 = 0;
            block->field08 = block->field00;
            FUN_142644df0(block, arg3);
            status = FUN_14259b790(obj, DAT_1438b8fa0, 6);
            if (status == 0)
                target->field242 = 1;

            uint64_t pair[2];
            uint64_t src[2];
            src[0] = obj;
            src[1] = FUN_14259b740(obj);
            FUN_1426b6270(pair, src);
            FUN_142645630((uint64_t)target, pair[0], pair[1]);
        }
    }
}
}   // namespace f4m_1426458d0

// @f4 0x142645ad0
namespace f4m_142645ad0 {
struct Target_142645ad0 {
    uint8_t unk000[0x240];
    uint16_t field240;          
    uint8_t field242;           
    uint8_t unk243;
    uint32_t field244;          
    uint8_t unk248[0x18];
    uint64_t field260;          
    uint8_t field268;           
};

struct Object_142645ad0 {
    uint64_t first;
    uint64_t second;
};

extern void* DAT_1438b8fa0;
extern void* DAT_1438b8f90;

void FUN_142644df0(void* part, void* arg);
int FUN_14259b790(void* obj, void* str, int len);
void* FUN_14259b740(void* obj);
void FUN_1426b6270(Object_142645ad0* out, Object_142645ad0* in);
void FUN_142645630(Target_142645ad0* target, uint64_t a, uint64_t b);

void FUN_142645ad0(void* obj, uint16_t a, int mode, void* arg, Target_142645ad0* target)
{
    void* part = &target->unk248[0];

    target->field240 = a;
    target->field244 = mode;
    target->field242 = 0;

    uint64_t* header = (uint64_t*)part;
    header[3] = 0;
    ((uint8_t*)part)[0x20] = 0;
    header[1] = header[0];

    FUN_142644df0(part, arg);

    switch (mode) {
    case 0:
        if (!FUN_14259b790(obj, DAT_1438b8f90, 8))
            target->field242 = 1;
        break;
    case 1:
        if (!FUN_14259b790(obj, DAT_1438b8fa0, 6))
            target->field242 = 1;
        break;
    }

    Object_142645ad0 in;
    in.first = (uint64_t)obj;
    in.second = (uint64_t)FUN_14259b740(obj);

    Object_142645ad0 out;
    FUN_1426b6270(&out, &in);
    FUN_142645630(target, out.first, out.second);
}
}   // namespace f4m_142645ad0

// @f4 0x142645c90
namespace f4m_142645c90 {
struct WideBuffer;
void FUN_142610b40(WideBuffer* buffer, size_t capacity);

struct WideBuffer
{
    wchar_t* heapBegin;
    wchar_t* heapEnd;
    wchar_t* heapCapacity;
    size_t length;
    wchar_t inlineText[128];

    void FUN_142645c90(size_t newLength);
};

void WideBuffer::FUN_142645c90(size_t newLength)
{
    if (static_cast<size_t>(heapCapacity - heapBegin) > 0)
    {
        FUN_142610b40(this, newLength + 1);
        length = newLength;
    }
    else if (newLength > 127)
    {
        FUN_142610b40(this, newLength + 1);
        memcpy(heapBegin, inlineText, length + 1);
        length = newLength;
    }
    else if (newLength > length)
    {
        memset(inlineText + length, 0, newLength - length + 1);
        length = newLength;
    }
    else
    {
        inlineText[newLength] = L'\0';
        length = newLength;
    }
}
}   // namespace f4m_142645c90

// @f4 0x142645d70
namespace f4m_142645d70 {
struct FUN_142645d70_Object;
void FUN_1425f5a30(FUN_142645d70_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct FUN_142645d70_Ptr
{
    FUN_142645d70_Object* object;
    void FUN_142645d70();
};

void FUN_142645d70_Ptr::FUN_142645d70()
{
    if (object)
        FUN_1425f5a30(object);
}
}   // namespace f4m_142645d70

// @f4 0x142645d80
namespace f4m_142645d80 {
// An optional 32-bit value.
struct FUN_142645d80_Optional
{
    uint32_t value;   // 0x00
    bool     engaged; // 0x04
};

// Reasoned: whether a value differs from an optional (an empty optional differs from everything).
bool FUN_142645d80(const uint32_t* value, const FUN_142645d80_Optional* optional)
{
    if (optional->engaged)
        return *value != optional->value;
    return true;
}
}   // namespace f4m_142645d80

// @f4 0x142645da0
namespace f4m_142645da0 {
struct ServiceState;
struct RequestState;
void FUN_14267d1d0(RequestState*);
void FUN_1425f24f0(ServiceState*);
struct ServiceState {
    char serviceData[0xa68];
    ~ServiceState() { FUN_1425f24f0(this); }
};
struct RequestState {
    void* request;
    ~RequestState() { FUN_14267d1d0(this); }
};
struct ServiceRequest {
    ServiceState service;
    RequestState request;
};
void FUN_142645da0(ServiceRequest* item) {
    if (item) item->~ServiceRequest();
}
}   // namespace f4m_142645da0

// @f4 0x142645de0
namespace f4m_142645de0 {
void FUN_142643f80(void*, void*);
void FUN_14267d190(void*, void*);
void FUN_cleanup_base(void*);
void FUN_cleanup_member(void*);

struct Base
{
    Base(void* source) { FUN_142643f80(this, source); }
    ~Base() { FUN_cleanup_base(this); }
};

struct Member
{
    Member(void* target, void* source) { FUN_14267d190(target, source); }
    ~Member() { FUN_cleanup_member(this); }
};

struct Connection
{
    Base base;
    uint8_t pad[0xa67];
    Member member;

    Connection(Connection* target, Connection* source) : base(source), member(&target->member, &source->member) {}
};

int64_t FUN_142645de0(int64_t a1, int64_t a2)
{
    return (int64_t)::new ((void*)a1) Connection((Connection*)a1, (Connection*)a2);
}
}   // namespace f4m_142645de0

// @f4 0x142645e40
namespace f4m_142645e40 {
void FUN_14267d1d0(void*);
void FUN_1425f24f0(void*);

struct ConnectionPart0 {
	char data[0xa68];
	~ConnectionPart0() { FUN_1425f24f0(this); }
};

struct ConnectionPart1 {
	char data[0x18];
	~ConnectionPart1() { FUN_14267d1d0(this); }
};

struct Connection_142645e40 {
	ConnectionPart0 part0;
	ConnectionPart1 part1;
};

void FUN_142645e40(Connection_142645e40* first, Connection_142645e40* last)
{
	for (Connection_142645e40* current = first; current != last; ++current) {
		if (current)
			current->~Connection_142645e40();
	}
}
}   // namespace f4m_142645e40

// @f4 0x142645ea0
namespace f4m_142645ea0 {
void FUN_14267d1d0(void* part);
void FUN_1425f24f0(void* base);

struct Base_142645ea0
{
    uint64_t unk00[0x14d];

    ~Base_142645ea0()
    {
        FUN_1425f24f0(this);
    }
};

struct Part_142645ea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    ~Part_142645ea0()
    {
        FUN_14267d1d0(this);
    }
};

struct Element_142645ea0 : Base_142645ea0
{
    Part_142645ea0 part;
};

// src: reasoned name 0x142645ea0
void FUN_142645ea0(Element_142645ea0* first, Element_142645ea0* last)
{
    for (; first != last; ++first)
    {
        if (first != 0)
        {
            first->~Element_142645ea0();
        }
    }
}
}   // namespace f4m_142645ea0

// @f4 0x142645f10
namespace f4m_142645f10 {
class Member_FUN_14267d1d0
{
public:
    ~Member_FUN_14267d1d0();
    char data[0x10];
};

class Base_FUN_1425f24f0
{
public:
    ~Base_FUN_1425f24f0();
    char data[0xa68];
};

class Derived : public Base_FUN_1425f24f0
{
public:
    Member_FUN_14267d1d0 member;
};

void FUN_142645f10(void* unused1, void* unused2, Derived* p)
{
    if (p)
        p->~Derived();
}
}   // namespace f4m_142645f10

// @f4 0x142645f50
namespace f4m_142645f50 {
void FUN_142643f80(void*, void*);
void FUN_14267d190(void*, void*);
void FUN_cleanup_base(void*);
void FUN_cleanup_member(void*);

struct Base
{
    Base(void* source) { FUN_142643f80(this, source); }
    ~Base() { FUN_cleanup_base(this); }
};

struct Member
{
    Member(void* target, void* source) { FUN_14267d190(target, source); }
    ~Member() { FUN_cleanup_member(this); }
};

struct Connection
{
    Base base; // +0x0
    uint8_t pad[0xa67]; // +0x8
    Member member; // +0xa68

    Connection(Connection* target, Connection* source) : base(source), member(&target->member, &source->member) {}
};

void FUN_142645f50(int, void*, Connection* target, Connection* source)
{
    ::new (target) Connection(target, source);
}
}   // namespace f4m_142645f50

// @f4 0x142645fc0
namespace f4m_142645fc0 {
struct Tag
{
};
void FUN_142646000(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142645fc0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142646000(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142645fc0
