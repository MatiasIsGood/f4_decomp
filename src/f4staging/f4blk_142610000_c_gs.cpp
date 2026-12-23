// src/f4staging/f4blk_142610000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <vector>

// @f4 0x14261ca70
namespace f4m_14261ca70 {
extern "C" void FUN_142936cc0();
extern "C" void __security_check_cookie(uint64_t cookie);
extern uint64_t DAT_1438cc190;

struct OverflowBuffer_14261ca70 {
    uint8_t* data;
    uint8_t* dataEnd;
    uint64_t unk10;
    uint64_t bufferedSize;
    uint8_t inlineData[8];
};

struct StreamState_14261ca70 {
    void* output;
    void* context;
};

struct State_14261ca70 {
    uint8_t unk000[0x290];
    uint8_t* outputBuffer;
    uint64_t outputCapacity;
    uint64_t outputOffset;
    uint8_t unk2a8[0x1218];
    StreamState_14261ca70 stream;
    uint8_t* streamData;
    uint64_t streamSize;
    uint8_t unk14e0[0x28];
    OverflowBuffer_14261ca70 overflow;
    uint8_t unk1530[0x1003f8];
    uint64_t flushFlag;
};

extern "C" void FUN_14261ee00(OverflowBuffer_14261ca70* buffer, uint64_t size);
extern "C" void FUN_14261eea0(OverflowBuffer_14261ca70* buffer, int mode);
extern "C" uint32_t FUN_14264b560(StreamState_14261ca70* stream, bool initial, void* buffer, size_t capacity);

uint64_t FUN_14261ca70(State_14261ca70* state, void* output, void* context)
{
    state->stream.output = output;
    state->stream.context = context;

    OverflowBuffer_14261ca70* overflow = &state->overflow;
    if (overflow->data != overflow->dataEnd) {
        FUN_14261eea0(overflow, 0);
        overflow->bufferedSize = overflow->dataEnd - overflow->data;
    } else {
        overflow->bufferedSize = 0;
    }

    uint8_t scratch[0x20000];
    state->flushFlag = 0;

    bool initial = true;
    for (;;) {
        uint64_t overflowSize = 0;
        uint32_t status = FUN_14264b560(&state->stream, initial, &scratch[0], 0x20000);
        initial = false;
        if (status != 0)
            return 0x16000000000000ULL;

        uint64_t available = state->outputCapacity - state->outputOffset;
        uint64_t incoming = state->streamSize;
        if (incoming > available) {
            overflowSize = incoming - available;
            uint64_t buffered = state->overflow.bufferedSize;
            uint8_t* source = state->streamData + available;
            uint64_t reserveSize = buffered + overflowSize;
            incoming -= overflowSize;
            FUN_14261ee00(overflow, reserveSize);
            uint8_t* destination = overflow->data;
            if (destination == overflow->dataEnd)
                destination = overflow->inlineData;
            memcpy_s(destination + buffered, overflowSize, source, overflowSize);
        }
        memcpy_s(state->outputBuffer + state->outputOffset, available, state->streamData, incoming);
        state->outputOffset += incoming;
        if (incoming != 0)
            continue;
        if (overflowSize != 0)
            continue;
        return 0;
    }
}
}   // namespace f4m_14261ca70

// @f4 0x14261cd30
namespace f4m_14261cd30 {
namespace bnet
{
// src: reasoned from the virtual query used to compute the total bytes.
class DownloadSink
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t GetBytesWritten();
};

// src: reasoned from the transfer storage and one-time start flag.
struct DownloadRequest
{
    unsigned char transferBuffer[1024 * 1024];

    // The request metadata layout between the transfer buffer and start flag is unknown.
    uint64_t unknown100000;
    uint64_t unknown100008;
    uint64_t unknown100010;
    uint64_t unknown100018;
    uint64_t unknown100020;
    uint64_t unknown100028;
    uint64_t unknown100030;
    uint64_t unknown100038;
    uint64_t unknown100040;
    uint64_t unknown100048;
    uint64_t unknown100050;
    uint64_t unknown100058;
    uint64_t unknown100060;
    uint64_t unknown100068;
    uint64_t unknown100070;
    uint64_t unknown100078;
    uint64_t unknown100080;
    uint64_t unknown100088;
    uint64_t unknown100090;
    uint64_t unknown100098;
    uint64_t unknown1000A0;
    uint64_t unknown1000A8;
    uint64_t unknown1000B0;
    uint64_t unknown1000B8;
    uint64_t unknown1000C0;
    uint64_t unknown1000C8;
    uint64_t unknown1000D0;
    uint64_t unknown1000D8;
    uint64_t unknown1000E0;
    uint64_t unknown1000E8;
    uint64_t unknown1000F0;
    uint64_t unknown1000F8;
    uint64_t unknown100100;
    uint64_t unknown100108;
    uint64_t unknown100110;
    uint64_t unknown100118;
    uint64_t unknown100120;
    uint64_t unknown100128;
    uint64_t unknown100130;
    uint64_t unknown100138;
    uint64_t unknown100140;
    uint64_t unknown100148;
    uint64_t unknown100150;
    uint64_t unknown100158;
    uint64_t unknown100160;
    uint64_t unknown100168;
    uint64_t unknown100170;
    uint64_t unknown100178;
    uint64_t unknown100180;
    uint64_t unknown100188;
    uint64_t unknown100190;
    uint64_t unknown100198;
    uint64_t unknown1001A0;
    uint64_t unknown1001A8;
    uint64_t unknown1001B0;
    uint64_t unknown1001B8;
    uint64_t unknown1001C0;
    uint64_t unknown1001C8;
    uint64_t unknown1001D0;
    uint64_t unknown1001D8;
    uint64_t unknown1001E0;
    uint64_t unknown1001E8;
    uint64_t unknown1001F0;
    uint64_t unknown1001F8;
    uint64_t unknown100200;
    uint64_t unknown100208;
    uint64_t unknown100210;
    uint64_t unknown100218;
    uint64_t unknown100220;
    uint64_t unknown100228;
    uint64_t unknown100230;
    uint64_t unknown100238;
    uint64_t unknown100240;
    uint64_t unknown100248;
    uint64_t unknown100250;
    uint64_t unknown100258;
    uint64_t unknown100260;
    uint64_t unknown100268;
    uint64_t unknown100270;
    uint64_t unknown100278;
    uint64_t unknown100280;
    uint64_t unknown100288;
    uint64_t unknown100290;
    uint64_t unknown100298;
    uint64_t unknown1002A0;
    uint64_t unknown1002A8;
    uint64_t unknown1002B0;
    uint64_t unknown1002B8;
    uint64_t unknown1002C0;
    uint64_t unknown1002C8;
    uint64_t unknown1002D0;
    uint64_t unknown1002D8;
    uint64_t unknown1002E0;
    uint64_t unknown1002E8;
    uint64_t unknown1002F0;
    uint64_t unknown1002F8;
    uint64_t unknown100300;
    uint64_t unknown100308;
    uint64_t unknown100310;
    uint64_t unknown100318;
    uint64_t unknown100320;
    uint64_t unknown100328;
    uint64_t unknown100330;
    uint64_t unknown100338;
    uint64_t unknown100340;
    uint64_t unknown100348;
    uint64_t unknown100350;
    uint64_t unknown100358;
    uint64_t unknown100360;
    uint64_t unknown100368;
    uint64_t unknown100370;
    uint64_t unknown100378;
    uint64_t unknown100380;
    uint64_t unknown100388;
    uint64_t unknown100390;
    uint64_t unknown100398;
    uint64_t unknown1003A0;
    uint64_t unknown1003A8;
    uint64_t unknown1003B0;
    uint64_t unknown1003B8;
    uint64_t unknown1003C0;
    uint64_t unknown1003C8;
    uint64_t unknown1003D0;
    uint64_t unknown1003D8;
    uint64_t unknown1003E0;
    uint64_t unknown1003E8;
    uint64_t unknown1003F0;
    uint64_t unknown1003F8;
    bool started;

    struct StartResult
    {
        bool started;
    };

    StartResult TryStart()
    {
        if (started)
        {
            const StartResult result = {};
            return result;
        }

        started = true;
        const StartResult result = {true};
        return result;
    }
};

// src: reasoned from the length and terminator of each diagnostic string.
struct DownloadDiagnosticText
{
    size_t length;
    static const size_t MaxLength = 512;
    char text[MaxLength + 1];
};

// src: reasoned from the default identifier and the two empty diagnostic strings.
struct DownloadDiagnostic
{
    int64_t identifier;
    uint64_t unknown08;
    DownloadDiagnosticText message;
    DownloadDiagnosticText detail;
};

// src: RTTI
class DownloadFlow
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual DownloadSink* GetDownloadSink();

private:
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t bytesInOverflow;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    uint64_t unknownC0;
    uint64_t unknownC8;
    uint64_t unknownD0;
    uint64_t unknownD8;
    uint64_t unknownE0;
    uint64_t unknownE8;
    uint64_t unknownF0;
    uint64_t unknownF8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    DownloadRequest* request;
    bool requestStarted;
    bool requestPending;
    unsigned short unknown1BA;
    uint32_t unknown1BC;
    // src: CopyToOverflow and the request's inferred transfer capacity.
    unsigned char overflowBuffer[1024 * 1024];

    // The transfer metadata layout between the overflow buffer and completion flag is unknown.
    uint64_t unknown1001C0;
    uint64_t unknown1001C8;
    uint64_t unknown1001D0;
    uint64_t unknown1001D8;
    uint64_t unknown1001E0;
    uint64_t unknown1001E8;
    uint64_t unknown1001F0;
    uint64_t unknown1001F8;
    uint64_t unknown100200;
    uint64_t unknown100208;
    uint64_t unknown100210;
    uint64_t unknown100218;
    uint64_t unknown100220;
    uint64_t unknown100228;
    uint64_t unknown100230;
    uint64_t unknown100238;
    uint64_t unknown100240;
    uint64_t unknown100248;
    uint64_t unknown100250;
    uint64_t unknown100258;
    uint64_t unknown100260;
    uint64_t unknown100268;
    uint64_t unknown100270;
    uint64_t unknown100278;
    uint64_t unknown100280;
    uint64_t unknown100288;
    uint64_t unknown100290;
    uint64_t unknown100298;
    uint64_t unknown1002A0;
    uint64_t unknown1002A8;
    uint64_t unknown1002B0;
    uint64_t unknown1002B8;
    uint64_t unknown1002C0;
    uint64_t unknown1002C8;
    uint64_t unknown1002D0;
    uint64_t unknown1002D8;
    uint64_t unknown1002E0;
    uint64_t unknown1002E8;
    uint64_t unknown1002F0;
    uint64_t unknown1002F8;
    uint64_t unknown100300;
    uint64_t unknown100308;
    uint64_t unknown100310;
    uint64_t unknown100318;
    uint64_t unknown100320;
    uint64_t unknown100328;
    uint64_t unknown100330;
    uint64_t unknown100338;
    uint64_t unknown100340;
    uint64_t unknown100348;
    uint64_t unknown100350;
    uint64_t unknown100358;
    uint64_t unknown100360;
    uint64_t unknown100368;
    uint64_t unknown100370;
    uint64_t unknown100378;
    uint64_t unknown100380;
    uint64_t unknown100388;
    uint64_t unknown100390;
    uint64_t unknown100398;
    uint64_t unknown1003A0;
    uint64_t unknown1003A8;
    uint64_t unknown1003B0;
    uint64_t unknown1003B8;
    uint64_t unknown1003C0;
    uint64_t unknown1003C8;
    uint64_t unknown1003D0;
    uint64_t unknown1003D8;
    uint64_t unknown1003E0;
    uint64_t unknown1003E8;
    uint64_t unknown1003F0;
    uint64_t unknown1003F8;
    uint64_t unknown100400;
    uint64_t unknown100408;
    uint64_t unknown100410;
    uint64_t unknown100418;
    uint64_t unknown100420;
    uint64_t unknown100428;
    uint64_t unknown100430;
    uint64_t unknown100438;
    uint64_t unknown100440;
    uint64_t unknown100448;
    uint64_t unknown100450;
    uint64_t unknown100458;
    uint64_t unknown100460;
    uint64_t unknown100468;
    uint64_t unknown100470;
    uint64_t unknown100478;
    uint64_t unknown100480;
    uint64_t unknown100488;
    uint64_t unknown100490;
    uint64_t unknown100498;
    uint64_t unknown1004A0;
    uint64_t unknown1004A8;
    uint64_t unknown1004B0;
    uint64_t unknown1004B8;
    uint64_t unknown1004C0;
    uint64_t unknown1004C8;
    uint64_t unknown1004D0;
    uint64_t unknown1004D8;
    uint64_t unknown1004E0;
    uint64_t unknown1004E8;
    uint64_t unknown1004F0;
    uint64_t unknown1004F8;
    uint64_t unknown100500;
    uint64_t unknown100508;
    uint64_t unknown100510;
    uint64_t unknown100518;
    uint64_t unknown100520;
    uint64_t unknown100528;
    uint64_t unknown100530;
    uint64_t unknown100538;
    uint64_t unknown100540;
    uint64_t unknown100548;
    uint64_t unknown100550;
    uint64_t unknown100558;
    uint64_t unknown100560;
    uint64_t unknown100568;
    uint64_t unknown100570;
    uint64_t unknown100578;
    uint64_t unknown100580;
    uint64_t unknown100588;
    uint64_t unknown100590;
    uint64_t unknown100598;
    uint64_t unknown1005A0;
    uint64_t unknown1005A8;
    uint64_t unknown1005B0;
    uint64_t unknown1005B8;
    uint64_t unknown1005C0;
    uint64_t unknown1005C8;
    uint64_t unknown1005D0;
    uint64_t unknown1005D8;
    uint64_t unknown1005E0;
    uint64_t unknown1005E8;
    uint64_t unknown1005F0;
    uint64_t unknown1005F8;
    uint64_t unknown100600;
    uint64_t unknown100608;
    uint64_t unknown100610;
    uint64_t unknown100618;
    uint64_t unknown100620;
    uint64_t unknown100628;
    uint64_t unknown100630;
    uint64_t unknown100638;
    uint64_t unknown100640;
    uint64_t unknown100648;
    uint64_t unknown100650;
    uint64_t unknown100658;
    uint64_t unknown100660;
    uint64_t unknown100668;
    uint64_t unknown100670;
    uint64_t unknown100678;
    uint64_t unknown100680;
    uint64_t unknown100688;
    uint64_t unknown100690;
    uint64_t unknown100698;
    uint64_t unknown1006A0;
    uint64_t unknown1006A8;
    uint64_t unknown1006B0;
    uint64_t unknown1006B8;
    uint64_t unknown1006C0;
    uint64_t unknown1006C8;
    uint64_t unknown1006D0;
    uint64_t unknown1006D8;
    uint64_t unknown1006E0;
    uint64_t unknown1006E8;
    uint64_t unknown1006F0;
    uint64_t unknown1006F8;
    uint64_t unknown100700;
    uint64_t unknown100708;
    uint64_t unknown100710;
    uint64_t unknown100718;
    uint64_t unknown100720;
    uint64_t unknown100728;
    uint64_t unknown100730;
    uint64_t unknown100738;
    uint64_t unknown100740;
    uint64_t unknown100748;
    uint64_t unknown100750;
    uint64_t unknown100758;
    uint64_t unknown100760;
    uint64_t unknown100768;
    uint64_t unknown100770;
    uint64_t unknown100778;
    uint64_t unknown100780;
    uint64_t unknown100788;
    uint64_t unknown100790;
    uint64_t unknown100798;
    uint64_t unknown1007A0;
    uint64_t unknown1007A8;
    uint64_t unknown1007B0;
    uint64_t unknown1007B8;
    uint64_t unknown1007C0;
    uint64_t unknown1007C8;
    uint64_t unknown1007D0;
    uint64_t unknown1007D8;
    uint64_t unknown1007E0;
    uint64_t unknown1007E8;
    uint64_t unknown1007F0;
    uint64_t unknown1007F8;
    uint64_t unknown100800;
    uint64_t unknown100808;
    uint64_t unknown100810;
    uint64_t unknown100818;
    uint64_t unknown100820;
    uint64_t unknown100828;
    uint64_t unknown100830;
    uint64_t unknown100838;
    uint64_t unknown100840;
    uint64_t unknown100848;
    uint64_t unknown100850;
    uint64_t unknown100858;
    uint64_t unknown100860;
    uint64_t unknown100868;
    uint64_t unknown100870;
    uint64_t unknown100878;
    uint64_t unknown100880;
    uint64_t unknown100888;
    uint64_t unknown100890;
    uint64_t unknown100898;
    uint64_t unknown1008A0;
    uint64_t unknown1008A8;
    uint64_t unknown1008B0;
    uint64_t unknown1008B8;
    uint64_t unknown1008C0;
    uint64_t unknown1008C8;
    uint64_t unknown1008D0;
    uint64_t unknown1008D8;
    uint64_t unknown1008E0;
    uint64_t unknown1008E8;
    uint64_t unknown1008F0;
    uint64_t unknown1008F8;
    uint64_t unknown100900;
    uint64_t unknown100908;
    uint64_t unknown100910;
    uint64_t unknown100918;
    uint64_t unknown100920;
    uint64_t unknown100928;
    uint64_t unknown100930;
    uint64_t unknown100938;
    uint64_t unknown100940;
    uint64_t unknown100948;
    uint64_t unknown100950;
    uint64_t unknown100958;
    uint64_t unknown100960;
    uint64_t unknown100968;
    uint64_t unknown100970;
    uint64_t unknown100978;
    uint64_t unknown100980;
    uint64_t unknown100988;
    uint64_t unknown100990;
    uint64_t unknown100998;
    uint64_t unknown1009A0;
    uint64_t unknown1009A8;
    uint64_t unknown1009B0;
    uint64_t unknown1009B8;
    uint64_t unknown1009C0;
    uint64_t unknown1009C8;
    uint64_t unknown1009D0;
    uint64_t unknown1009D8;
    uint64_t unknown1009E0;
    uint64_t unknown1009E8;
    uint64_t unknown1009F0;
    uint64_t unknown1009F8;
    uint64_t unknown100A00;
    uint64_t unknown100A08;
    uint64_t unknown100A10;
    uint64_t unknown100A18;
    uint64_t unknown100A20;
    uint64_t unknown100A28;
    uint64_t unknown100A30;
    uint64_t unknown100A38;
    uint64_t unknown100A40;
    uint64_t unknown100A48;
    uint64_t unknown100A50;
    uint64_t unknown100A58;
    uint64_t unknown100A60;
    uint64_t unknown100A68;
    uint64_t unknown100A70;
    uint64_t unknown100A78;
    uint64_t unknown100A80;
    uint64_t unknown100A88;
    uint64_t unknown100A90;
    uint64_t unknown100A98;
    uint64_t unknown100AA0;
    uint64_t unknown100AA8;
    uint64_t unknown100AB0;
    uint64_t unknown100AB8;
    uint64_t unknown100AC0;
    uint64_t unknown100AC8;
    uint64_t unknown100AD0;
    uint64_t unknown100AD8;
    uint64_t unknown100AE0;
    uint64_t unknown100AE8;
    uint64_t unknown100AF0;
    uint64_t unknown100AF8;
    uint64_t unknown100B00;
    uint64_t unknown100B08;
    uint64_t unknown100B10;
    uint64_t unknown100B18;
    uint64_t unknown100B20;
    uint64_t unknown100B28;
    uint64_t unknown100B30;
    uint64_t unknown100B38;
    uint64_t unknown100B40;
    uint64_t unknown100B48;
    uint64_t unknown100B50;
    uint64_t unknown100B58;
    uint64_t unknown100B60;
    uint64_t unknown100B68;
    uint64_t unknown100B70;
    uint64_t unknown100B78;
    uint64_t unknown100B80;
    uint64_t unknown100B88;
    uint64_t unknown100B90;
    uint64_t unknown100B98;
    uint64_t unknown100BA0;
    uint64_t unknown100BA8;
    uint64_t unknown100BB0;
    uint64_t unknown100BB8;
    uint64_t unknown100BC0;
    uint64_t unknown100BC8;
    uint64_t unknown100BD0;
    uint64_t unknown100BD8;
    uint64_t unknown100BE0;
    uint64_t unknown100BE8;
    uint64_t unknown100BF0;
    uint64_t unknown100BF8;
    uint64_t unknown100C00;
    uint64_t unknown100C08;
    uint64_t unknown100C10;
    uint64_t unknown100C18;
    uint64_t unknown100C20;
    uint64_t unknown100C28;
    uint64_t unknown100C30;
    uint64_t unknown100C38;
    uint64_t unknown100C40;
    uint64_t unknown100C48;
    uint64_t unknown100C50;
    uint64_t unknown100C58;
    uint64_t unknown100C60;
    uint64_t unknown100C68;
    uint64_t unknown100C70;
    uint64_t unknown100C78;
    uint64_t unknown100C80;
    uint64_t unknown100C88;
    uint64_t unknown100C90;
    uint64_t unknown100C98;
    uint64_t unknown100CA0;
    uint64_t unknown100CA8;
    uint64_t unknown100CB0;
    uint64_t unknown100CB8;
    uint64_t unknown100CC0;
    uint64_t unknown100CC8;
    uint64_t unknown100CD0;
    uint64_t unknown100CD8;
    uint64_t unknown100CE0;
    uint64_t unknown100CE8;
    uint64_t unknown100CF0;
    uint64_t unknown100CF8;
    uint64_t unknown100D00;
    uint64_t unknown100D08;
    uint64_t unknown100D10;
    uint64_t unknown100D18;
    uint64_t unknown100D20;
    uint64_t unknown100D28;
    uint64_t unknown100D30;
    uint64_t unknown100D38;
    uint64_t unknown100D40;
    uint64_t unknown100D48;
    uint64_t unknown100D50;
    uint64_t unknown100D58;
    uint64_t unknown100D60;
    uint64_t unknown100D68;
    uint64_t unknown100D70;
    uint64_t unknown100D78;
    uint64_t unknown100D80;
    uint64_t unknown100D88;
    uint64_t unknown100D90;
    uint64_t unknown100D98;
    uint64_t unknown100DA0;
    uint64_t unknown100DA8;
    uint64_t unknown100DB0;
    uint64_t unknown100DB8;
    uint64_t unknown100DC0;
    uint64_t unknown100DC8;
    uint64_t unknown100DD0;
    uint64_t unknown100DD8;
    uint64_t unknown100DE0;
    uint64_t unknown100DE8;
    uint64_t unknown100DF0;
    uint64_t unknown100DF8;
    uint64_t unknown100E00;
    uint64_t unknown100E08;
    uint64_t unknown100E10;
    uint64_t unknown100E18;
    uint64_t unknown100E20;
    uint64_t unknown100E28;
    uint64_t unknown100E30;
    uint64_t unknown100E38;
    uint64_t unknown100E40;
    uint64_t unknown100E48;
    uint64_t unknown100E50;
    uint64_t unknown100E58;
    uint64_t unknown100E60;
    uint64_t unknown100E68;
    uint64_t unknown100E70;
    uint64_t unknown100E78;
    uint64_t unknown100E80;
    uint64_t unknown100E88;
    uint64_t unknown100E90;
    uint64_t unknown100E98;
    uint64_t unknown100EA0;
    uint64_t unknown100EA8;
    uint64_t unknown100EB0;
    uint64_t unknown100EB8;
    uint64_t unknown100EC0;
    uint64_t unknown100EC8;
    uint64_t unknown100ED0;
    uint64_t unknown100ED8;
    uint64_t unknown100EE0;
    uint64_t unknown100EE8;
    uint64_t unknown100EF0;
    uint64_t unknown100EF8;
    uint64_t unknown100F00;
    uint64_t unknown100F08;
    uint64_t unknown100F10;
    uint64_t unknown100F18;
    uint64_t unknown100F20;
    uint64_t unknown100F28;
    uint64_t unknown100F30;
    uint64_t unknown100F38;
    uint64_t unknown100F40;
    uint64_t unknown100F48;
    uint64_t unknown100F50;
    uint64_t unknown100F58;
    uint64_t unknown100F60;
    uint64_t unknown100F68;
    uint64_t unknown100F70;
    uint64_t unknown100F78;
    uint64_t unknown100F80;
    uint64_t unknown100F88;
    uint64_t unknown100F90;
    uint64_t unknown100F98;
    uint64_t unknown100FA0;
    uint64_t unknown100FA8;
    uint64_t unknown100FB0;
    uint64_t unknown100FB8;
    uint64_t unknown100FC0;
    uint64_t unknown100FC8;
    uint64_t unknown100FD0;
    uint64_t unknown100FD8;
    uint64_t unknown100FE0;
    uint64_t unknown100FE8;
    uint64_t unknown100FF0;
    uint64_t unknown100FF8;
    uint64_t unknown101000;
    uint64_t unknown101008;
    uint64_t unknown101010;
    uint64_t unknown101018;
    uint64_t unknown101020;
    uint64_t unknown101028;
    uint64_t unknown101030;
    uint64_t unknown101038;
    uint64_t unknown101040;
    uint64_t unknown101048;
    uint64_t unknown101050;
    uint64_t unknown101058;
    uint64_t unknown101060;
    uint64_t unknown101068;
    uint64_t unknown101070;
    uint64_t unknown101078;
    uint64_t unknown101080;
    uint64_t unknown101088;
    uint64_t unknown101090;
    uint64_t unknown101098;
    uint64_t unknown1010A0;
    uint64_t unknown1010A8;
    uint64_t unknown1010B0;
    uint64_t unknown1010B8;
    uint64_t unknown1010C0;
    uint64_t unknown1010C8;
    uint64_t unknown1010D0;
    uint64_t unknown1010D8;
    uint64_t unknown1010E0;
    uint64_t unknown1010E8;
    uint64_t unknown1010F0;
    uint64_t unknown1010F8;
    uint64_t unknown101100;
    uint64_t unknown101108;
    uint64_t unknown101110;
    uint64_t unknown101118;
    uint64_t unknown101120;
    uint64_t unknown101128;
    uint64_t unknown101130;
    uint64_t unknown101138;
    uint64_t unknown101140;
    uint64_t unknown101148;
    uint64_t unknown101150;
    uint64_t unknown101158;
    uint64_t unknown101160;
    uint64_t unknown101168;
    uint64_t unknown101170;
    uint64_t unknown101178;
    uint64_t unknown101180;
    uint64_t unknown101188;
    uint64_t unknown101190;
    uint64_t unknown101198;
    uint64_t unknown1011A0;
    uint64_t unknown1011A8;
    uint64_t unknown1011B0;
    uint64_t unknown1011B8;
    uint64_t unknown1011C0;
    uint64_t unknown1011C8;
    uint64_t unknown1011D0;
    uint64_t unknown1011D8;
    uint64_t unknown1011E0;
    uint64_t unknown1011E8;
    uint64_t unknown1011F0;
    uint64_t unknown1011F8;
    uint64_t unknown101200;
    uint64_t unknown101208;
    uint64_t unknown101210;
    uint64_t unknown101218;
    uint64_t unknown101220;
    uint64_t unknown101228;
    uint64_t unknown101230;
    uint64_t unknown101238;
    uint64_t unknown101240;
    uint64_t unknown101248;
    uint64_t unknown101250;
    uint64_t unknown101258;
    uint64_t unknown101260;
    uint64_t unknown101268;
    uint64_t unknown101270;
    uint64_t unknown101278;
    uint64_t unknown101280;
    uint64_t unknown101288;
    uint64_t unknown101290;
    uint64_t unknown101298;
    uint64_t unknown1012A0;
    uint64_t unknown1012A8;
    uint64_t unknown1012B0;
    uint64_t unknown1012B8;
    uint64_t unknown1012C0;
    uint64_t unknown1012C8;
    uint64_t unknown1012D0;
    uint64_t unknown1012D8;
    uint64_t unknown1012E0;
    uint64_t unknown1012E8;
    uint64_t unknown1012F0;
    uint64_t unknown1012F8;
    uint64_t unknown101300;
    uint64_t unknown101308;
    uint64_t unknown101310;
    uint64_t unknown101318;
    uint64_t unknown101320;
    uint64_t unknown101328;
    uint64_t unknown101330;
    uint64_t unknown101338;
    uint64_t unknown101340;
    uint64_t unknown101348;
    uint64_t unknown101350;
    uint64_t unknown101358;
    uint64_t unknown101360;
    uint64_t unknown101368;
    uint64_t unknown101370;
    uint64_t unknown101378;
    uint64_t unknown101380;
    uint64_t unknown101388;
    uint64_t unknown101390;
    uint64_t unknown101398;
    uint64_t unknown1013A0;
    uint64_t unknown1013A8;
    uint64_t unknown1013B0;
    uint64_t unknown1013B8;
    uint64_t unknown1013C0;
    uint64_t unknown1013C8;
    uint64_t unknown1013D0;
    uint64_t unknown1013D8;
    uint64_t unknown1013E0;
    uint64_t unknown1013E8;
    uint64_t unknown1013F0;
    uint64_t unknown1013F8;
    uint64_t unknown101400;
    uint64_t unknown101408;
    uint64_t unknown101410;
    uint64_t unknown101418;
    uint64_t unknown101420;
    uint64_t unknown101428;
    uint64_t unknown101430;
    uint64_t unknown101438;
    uint64_t unknown101440;
    uint64_t unknown101448;
    uint64_t unknown101450;
    uint64_t unknown101458;
    uint64_t unknown101460;
    uint64_t unknown101468;
    uint64_t unknown101470;
    uint64_t unknown101478;
    uint64_t unknown101480;
    uint64_t unknown101488;
    uint64_t unknown101490;
    uint64_t unknown101498;
    uint64_t unknown1014A0;
    uint64_t unknown1014A8;
    uint64_t unknown1014B0;
    uint64_t unknown1014B8;
    uint64_t unknown1014C0;
    uint64_t unknown1014C8;
    uint64_t unknown1014D0;
    uint64_t unknown1014D8;
    uint64_t unknown1014E0;
    uint64_t unknown1014E8;
    uint64_t unknown1014F0;
    uint64_t unknown1014F8;
    uint64_t unknown101500;
    uint64_t unknown101508;
    uint64_t unknown101510;
    uint64_t unknown101518;
    uint64_t unknown101520;
    uint64_t unknown101528;
    uint64_t unknown101530;
    uint64_t unknown101538;
    uint64_t unknown101540;
    uint64_t unknown101548;
    uint64_t unknown101550;
    uint64_t unknown101558;
    uint64_t unknown101560;
    uint64_t unknown101568;
    uint64_t unknown101570;
    uint64_t unknown101578;
    uint64_t unknown101580;
    uint64_t unknown101588;
    uint64_t unknown101590;
    uint64_t unknown101598;
    uint64_t unknown1015A0;
    uint64_t unknown1015A8;
    uint64_t unknown1015B0;
    uint64_t unknown1015B8;
    uint64_t unknown1015C0;
    uint64_t unknown1015C8;
    uint64_t unknown1015D0;
    uint64_t unknown1015D8;
    uint64_t unknown1015E0;
    uint64_t unknown1015E8;
    uint64_t unknown1015F0;
    uint64_t unknown1015F8;
    uint64_t unknown101600;
    uint64_t unknown101608;
    uint64_t unknown101610;
    uint64_t unknown101618;
    uint64_t unknown101620;
    uint64_t unknown101628;
    uint64_t unknown101630;
    uint64_t unknown101638;
    uint64_t unknown101640;
    uint64_t unknown101648;
    uint64_t unknown101650;
    uint64_t unknown101658;
    uint64_t unknown101660;
    uint64_t unknown101668;
    uint64_t unknown101670;
    uint64_t unknown101678;
    uint64_t unknown101680;
    uint64_t unknown101688;
    uint64_t unknown101690;
    uint64_t unknown101698;
    uint64_t unknown1016A0;
    uint64_t unknown1016A8;
    uint64_t unknown1016B0;
    uint64_t unknown1016B8;
    uint64_t unknown1016C0;
    uint64_t unknown1016C8;
    uint64_t unknown1016D0;
    uint64_t unknown1016D8;
    uint64_t unknown1016E0;
    uint64_t unknown1016E8;
    uint64_t unknown1016F0;
    uint64_t unknown1016F8;
    uint64_t unknown101700;
    uint64_t unknown101708;
    uint64_t unknown101710;
    uint64_t unknown101718;
    uint64_t unknown101720;
    uint64_t unknown101728;
    uint64_t unknown101730;
    uint64_t unknown101738;
    uint64_t unknown101740;
    uint64_t unknown101748;
    uint64_t unknown101750;
    uint64_t unknown101758;
    uint64_t unknown101760;
    uint64_t unknown101768;
    uint64_t unknown101770;
    uint64_t unknown101778;
    uint64_t unknown101780;
    uint64_t unknown101788;
    uint64_t unknown101790;
    uint64_t unknown101798;
    uint64_t unknown1017A0;
    uint64_t unknown1017A8;
    uint64_t unknown1017B0;
    uint64_t unknown1017B8;
    uint64_t unknown1017C0;
    uint64_t unknown1017C8;
    uint64_t unknown1017D0;
    uint64_t unknown1017D8;
    uint64_t unknown1017E0;
    uint64_t unknown1017E8;
    uint64_t unknown1017F0;
    uint64_t unknown1017F8;
    uint64_t unknown101800;
    uint64_t unknown101808;
    uint64_t unknown101810;
    uint64_t unknown101818;
    uint64_t unknown101820;
    uint64_t unknown101828;
    uint64_t unknown101830;
    uint64_t unknown101838;
    uint64_t unknown101840;
    uint64_t unknown101848;
    uint64_t unknown101850;
    uint64_t unknown101858;
    uint64_t unknown101860;
    uint64_t unknown101868;
    uint64_t unknown101870;
    uint64_t unknown101878;
    uint64_t unknown101880;
    uint64_t unknown101888;
    uint64_t unknown101890;
    uint64_t unknown101898;
    uint64_t unknown1018A0;
    uint64_t unknown1018A8;
    uint64_t unknown1018B0;
    uint64_t unknown1018B8;
    uint64_t unknown1018C0;
    uint64_t unknown1018C8;
    uint64_t unknown1018D0;
    uint64_t unknown1018D8;
    uint64_t unknown1018E0;
    uint64_t unknown1018E8;
    uint64_t unknown1018F0;
    uint64_t unknown1018F8;
    uint64_t unknown101900;
    uint64_t unknown101908;
    uint64_t unknown101910;
    uint64_t unknown101918;
    uint64_t unknown101920;
    uint64_t unknown101928;
    uint64_t unknown101930;
    bool checkForEmptyDownload;
};
}

extern "C" void FUN_1426427e0(bnet::DownloadFlow* flow);
extern "C" void FUN_14261c780(bnet::DownloadFlow* flow, uint64_t error,
                            const bnet::DownloadDiagnostic& diagnostic);
extern "C" void FUN_1426175e0(bnet::DownloadFlow* flow);
extern "C" void FUN_14261ce40(bnet::DownloadFlow* flow);

// src: reasoned from the pending request dispatch and the related LogoutFlow::Update.
void bnet::DownloadFlow::Update()
{
    if (checkForEmptyDownload)
    {
        FUN_1426427e0(this);
        DownloadSink* sink = GetDownloadSink();
        const uint64_t overflowBytes = bytesInOverflow;
        if (overflowBytes + sink->GetBytesWritten() == 0)
        {
            const uint64_t emptyDownloadError = 0x3000000000008ULL;
            DownloadDiagnostic diagnostic;
            diagnostic.identifier = -1;
            diagnostic.message.length = 0;
            diagnostic.message.text[0] = '\0';
            diagnostic.detail.length = 0;
            diagnostic.detail.text[0] = '\0';
            FUN_14261c780(this, emptyDownloadError, diagnostic);
        }
    }

    FUN_1426175e0(this);
    if (!requestPending)
        return;

    if (!requestStarted)
    {
        const bool started = request->TryStart().started;
        requestStarted = started;
        if (!started)
            return;
    }

    if (requestPending)
    {
        requestPending = false;
        FUN_14261ce40(this);
    }
}
}   // namespace f4m_14261cd30

// @f4 0x14261ce40
namespace f4m_14261ce40 {
extern void *(*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void *);
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern const char DAT_143038368[], DAT_1430383c0[], DAT_142d38368[], DAT_142c4c18c[];
extern void FUN_142577820(int, const char *, ...);
extern void FUN_142594e60(void *, const char *, size_t);
extern size_t FUN_14259b740(const char *);

namespace bnet {
class CallbackBase { public: virtual ~CallbackBase() {} };
class FileChunk;
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*destroy)(T *);
  UniquePtr() : ptr(0), destroy(0) {}
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
  }
};
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, code;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), code(-1) {}
};

template <class Result, class Info> class Callback : public CallbackBase {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
template <class T> class HeapAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef HeapAllocator<U> other;
  };
  HeapAllocator() {}
  template <class U> HeapAllocator(const HeapAllocator<U> &) {}
  T *allocate(size_t count);
  void deallocate(T *memory, size_t) { DAT_1465a34c0(memory); }
};

template <unsigned N> struct FixedString {
    std::vector<char, HeapAllocator<char> > heap;
    size_t length;
    char local[N];
    FixedString() : length(0) { local[0] = 0; heap.clear(); }
    explicit FixedString(const char *text) : length(0) {
        local[0] = 0;
        heap.clear();
        append(text);
    }
    const char *data() const { return heap.capacity() ? heap.data() : local; }
    void append(const char *text) {
        if (!text) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
                FUN_142577820(4, DAT_1430383c0, DAT_143038368);
            return;
        }
        FUN_142594e60(this, text, FUN_14259b740(text));
    }
};

struct ChunkInfo {
    size_t length, offset;
    FixedString<64> name;
};
struct Manifest {
    unsigned version, fileId;
    char description[0x88];
    FixedString<224> basePath;
    ChunkInfo *first, *last, *limit;
    size_t count;
    ChunkInfo local[1];
};
struct Job { virtual ~Job(); char state[16]; };
struct JobHandle {
    void *ptr;
    void (*destroy)(void *);
};
struct IJobCollection { virtual void Add(JobHandle &&); };
struct Service {
    virtual void Release();
    virtual void Start();
    virtual void Stop();
    virtual void *GetContext();
};
class DownloadFlow : public Job, public IJobCollection {
public:
    char state[0x190];
    void *buffer;
    bool ownsBuffer, waiting;
    Service *service;
    char context[0x208-0x1c8];
    FixedString<128> prefix;
    char requestState[0x2c8-0x2a8];
    Manifest *manifest;
    char transferState[0x14a8-0x2d0];
    size_t chunkIndex;
    void *file;
    void FUN_14261d930();
    void FUN_14261ce40();
};
typedef CallbackBind<Callback<UniquePtr<FileChunk>, HttpResponseInfo>, DownloadFlow> ChunkCallback;
struct ChunkRequest_FUN_14261f260 {
    char state[0x408];
    ChunkRequest_FUN_14261f260(const char *, void *, unsigned, size_t, const CallbackBase &, void *const &, void *);
    static void *operator new(size_t, void *storage) { return storage; }
};
extern void FUN_1425de0f0(void *, void *, unsigned);
extern unsigned long long FUN_14261e470(DownloadFlow *);
extern void FUN_14261c780(DownloadFlow *, unsigned long long, const HttpResponseInfo &);
extern void FUN_1425e5c50(FixedString<32> *, const char *, ...);
extern JobHandle *FUN_1425aed20(JobHandle *, ChunkRequest_FUN_14261f260 *);

static __forceinline void QueueChunk(DownloadFlow *flow, const char *url, void *buffer, size_t count,
                             const ChunkCallback &callback) {
    void *options = 0;
    void *context = flow->service->GetContext();
    ChunkRequest_FUN_14261f260 *request = new (DAT_1465a34b8(sizeof(ChunkRequest_FUN_14261f260)))
        ChunkRequest_FUN_14261f260(url, buffer, 0x100400, count, callback, options, context);
    JobHandle storage;
    JobHandle *owned = FUN_1425aed20(&storage, request);
    flow->Add(static_cast<JobHandle &&>(*owned));
}

// src: RTTI bnet::DownloadFlow
void DownloadFlow::FUN_14261ce40() {
    if (!ownsBuffer) {
        waiting = true;
        return;
    }
    if (file) {
        FUN_1425de0f0(file, buffer, 0x100400);
        return;
    }
    if (unsigned long long error = FUN_14261e470(this)) {
        HttpResponseInfo info;
        FUN_14261c780(this, error, info);
        return;
    }
    Manifest *metadata = manifest;
    size_t index = chunkIndex;
    const ChunkInfo &chunk = metadata->first != metadata->last ?
        metadata->first[index] : metadata->local[index];
    const char *basePath = metadata->basePath.data();
    FixedString<128> path(basePath);
    FUN_142594e60(&path, prefix.data(), prefix.length);
    path.append(DAT_142d38368);
    FixedString<32> id;
    FUN_1425e5c50(&id, DAT_142c4c18c, manifest->fileId);
    path.append(id.data());
    path.append(DAT_142d38368);
    path.append(chunk.name.data());
    ChunkCallback::Method method = &DownloadFlow::FUN_14261d930;
    size_t count = chunk.length;
    void *destination = buffer;
    const char *url = path.data();
    QueueChunk(this, url, destination, count, ChunkCallback(this, method));
}
}
}   // namespace f4m_14261ce40
