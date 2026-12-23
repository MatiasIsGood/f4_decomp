// src/f4staging/f4blk_141b30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <type_traits>

// @f4 0x141b34020
namespace f4m_141b34020 {
// Three one-byte settings stored together.
struct ByteTriple
{
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Object found by id; only the settings this function forwards are named.
struct IdObject
{
    uint8_t headerData[0x23b0];
    ByteTriple settings;  // 0x23b0
};

IdObject* FUN_141b354b0(uint32_t id, int flags);
int FUN_141b35680(IdObject* object);
int FUN_141b34340(uint32_t id, ByteTriple* settings);

// Re-applies the object's settings for id; 0x8001002D when there is no such object.
int FUN_141b34020(uint32_t id)
{
    IdObject* object = FUN_141b354b0(id, 0);
    if (!object)
        return 0x8001002d;

    int result = FUN_141b35680(object);
    if (result != 0)
        return result;

    ByteTriple settings;
    settings.first = object->settings.first;
    settings.second = object->settings.second;
    settings.third = object->settings.third;
    return FUN_141b34340(id, &settings);
}
}   // namespace f4m_141b34020

// @f4 0x141b34090
namespace f4m_141b34090 {
extern "C" __int64 FUN_141b354b0(int aHandle, bool aRefresh);
extern "C" int FUN_141b384c0(int aHandle, void* apReport, unsigned short aSize, void (*apCallback)(int, int, int));
extern "C" __int64 FUN_141b35040();
extern "C" void FUN_141b346a0(int, int, int);

struct OutputReport
{
    unsigned char type;
    unsigned char flags;
    unsigned short reserved;
    unsigned char largeMotor;
    unsigned char smallMotor;
    unsigned char rest[26];
};

// Starts a dual-shock rumble effect on the device. // src: PDB 1.10.155 (_libpadRumbleStartDualShockEffect2)
extern "C" int FUN_141b34090(int aHandle, unsigned char aLarge, unsigned char aSmall)
{
    unsigned int result = 0;
    __int64 device = FUN_141b354b0(aHandle, 0);
    if (device == 0)
        return 0x8001002d;

    if (*(unsigned char*)device != 0)
    {
        __int64 first = *(__int64*)(device + 0x2390);
        __int64 report;
        bool fresh;

        if (first == 0)
        {
            report = device + 0x2350;
            *(__int64*)(device + 0x2390) = report;
            memset((void*)report, 0, 32);
            fresh = true;
        }
        else
        {
            report = *(__int64*)(device + 0x2398);
            if (report == 0)
            {
                report = device + 0x2350;
                if (first == device + 0x2350)
                    report = device + 0x2370;
                *(__int64*)(device + 0x2398) = report;
            }
            fresh = false;
        }

        if (report == 0)
            return 0x80010004;

        OutputReport* out = (OutputReport*)report;
        if (fresh)
        {
            memset(out, 0, 32);
            out->type = 5;
            out->flags = 1;
            out->largeMotor = aLarge;
            out->smallMotor = aSmall;
            result = FUN_141b384c0(*(unsigned int*)(device + 8), out, 32, FUN_141b346a0);
        }
        else
        {
            out->flags |= 1;
            out->type = 5;
            out->largeMotor = aLarge;
            out->smallMotor = aSmall;
        }

        if (aLarge != 0 || aSmall != 0)
        {
            *(unsigned char*)(device + 0x23a0) = 1;
            *(__int64*)(device + 0x23a8) = FUN_141b35040();
        }
        else
        {
            *(unsigned char*)(device + 0x23a0) = aSmall;
        }
    }

    return result;
}
}   // namespace f4m_141b34090

// @f4 0x141b34340
namespace f4m_141b34340 {
struct Command_141b34340
{
    uint8_t type;
    uint8_t flags;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t unk09;
    uint16_t unk0A;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
};

struct Device_141b34340
{
    typedef Command_141b34340 Command;

    Command* AcquireCommand(bool& isNew)
    {
        Command* command = currentCommand;
        if (!command) {
            command = &commandBuffer0;
            currentCommand = command;
            memset(command, 0, sizeof(Command));
            isNew = true;
        } else {
            Command* current = command;
            command = pendingCommand;
            if (!command) {
                command = (current == &commandBuffer0) ? &commandBuffer1 : &commandBuffer0;
                pendingCommand = command;
            }
            isNew = false;
        }
        return command;
    }

    bool active;
    uint8_t unk01;
    uint16_t unk02;
    uint32_t unk04;
    uint32_t handle;
    uint32_t unk0C;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    uint64_t unk2018;
    uint64_t unk2020;
    uint64_t unk2028;
    uint64_t unk2030;
    uint64_t unk2038;
    uint64_t unk2040;
    uint64_t unk2048;
    uint64_t unk2050;
    uint64_t unk2058;
    uint64_t unk2060;
    uint64_t unk2068;
    uint64_t unk2070;
    uint64_t unk2078;
    uint64_t unk2080;
    uint64_t unk2088;
    uint64_t unk2090;
    uint64_t unk2098;
    uint64_t unk20A0;
    uint64_t unk20A8;
    uint64_t unk20B0;
    uint64_t unk20B8;
    uint64_t unk20C0;
    uint64_t unk20C8;
    uint64_t unk20D0;
    uint64_t unk20D8;
    uint64_t unk20E0;
    uint64_t unk20E8;
    uint64_t unk20F0;
    uint64_t unk20F8;
    uint64_t unk2100;
    uint64_t unk2108;
    uint64_t unk2110;
    uint64_t unk2118;
    uint64_t unk2120;
    uint64_t unk2128;
    uint64_t unk2130;
    uint64_t unk2138;
    uint64_t unk2140;
    uint64_t unk2148;
    uint64_t unk2150;
    uint64_t unk2158;
    uint64_t unk2160;
    uint64_t unk2168;
    uint64_t unk2170;
    uint64_t unk2178;
    uint64_t unk2180;
    uint64_t unk2188;
    uint64_t unk2190;
    uint64_t unk2198;
    uint64_t unk21A0;
    uint64_t unk21A8;
    uint64_t unk21B0;
    uint64_t unk21B8;
    uint64_t unk21C0;
    uint64_t unk21C8;
    uint64_t unk21D0;
    uint64_t unk21D8;
    uint64_t unk21E0;
    uint64_t unk21E8;
    uint64_t unk21F0;
    uint64_t unk21F8;
    uint64_t unk2200;
    uint64_t unk2208;
    uint64_t unk2210;
    uint64_t unk2218;
    uint64_t unk2220;
    uint64_t unk2228;
    uint64_t unk2230;
    uint64_t unk2238;
    uint64_t unk2240;
    uint64_t unk2248;
    uint64_t unk2250;
    uint64_t unk2258;
    uint64_t unk2260;
    uint64_t unk2268;
    uint64_t unk2270;
    uint64_t unk2278;
    uint64_t unk2280;
    uint64_t unk2288;
    uint64_t unk2290;
    uint64_t unk2298;
    uint64_t unk22A0;
    uint64_t unk22A8;
    uint64_t unk22B0;
    uint64_t unk22B8;
    uint64_t unk22C0;
    uint64_t unk22C8;
    uint64_t unk22D0;
    uint64_t unk22D8;
    uint64_t unk22E0;
    uint64_t unk22E8;
    uint64_t unk22F0;
    uint64_t unk22F8;
    uint64_t unk2300;
    uint64_t unk2308;
    uint64_t unk2310;
    uint64_t unk2318;
    uint64_t unk2320;
    uint64_t unk2328;
    uint64_t unk2330;
    uint64_t unk2338;
    uint64_t unk2340;
    uint64_t unk2348;
    Command commandBuffer0;
    Command commandBuffer1;
    Command* currentCommand;
    Command* pendingCommand;
    uint64_t unk23A0;
    uint64_t unk23A8;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};

Device_141b34340* FUN_141b354b0(void* owner, uint32_t index);
uint32_t FUN_141b384c0(uint32_t handle, Command_141b34340* command, uint32_t size, void* callback);
void FUN_141b346a0();

uint32_t FUN_141b34340(void* owner, const uint8_t* color)
{
    uint32_t result = 0;
    Device_141b34340* device = FUN_141b354b0(owner, 0);
    if (!device)
        return 0x8001002D;
    if (device->active) {
        bool isNew;
        Command_141b34340* command = device->AcquireCommand(isNew);
        if (!command)
            return 0x80010004;
        if (isNew) {
            memset(command, 0, sizeof(Command_141b34340));
            command->type = 5;
            command->flags = 2;
            command->red = color[0];
            command->green = color[1];
            command->blue = color[2];
            result = FUN_141b384c0(device->handle, command, sizeof(Command_141b34340), (void*)FUN_141b346a0);
        } else {
            command->flags |= 2;
            command->type = 5;
            command->red = color[0];
            command->green = color[1];
            command->blue = color[2];
        }
    }
    device->red = color[0];
    device->green = color[1];
    device->blue = color[2];
    return result;
}
}   // namespace f4m_141b34340

// @f4 0x141b34490
namespace f4m_141b34490 {
extern const uint8_t DAT_142e0e950[];
extern const uint8_t DAT_142e0e9d0[];
extern const uint8_t DAT_142e0ea50[];

struct PadOutputReport {
    uint8_t data[0x20];
};

struct PadControllerContext {
    uint8_t isConnected;            // 0x0000
    uint8_t pad01[7];               // 0x0001
    uint32_t deviceHandle;          // 0x0008
    uint8_t pad0c[0x2350 - 0x0c];   // 0x000c
    PadOutputReport slot0;          // 0x2350
    PadOutputReport slot1;          // 0x2370
    PadOutputReport* activeReport;  // 0x2390
    PadOutputReport* pendingReport; // 0x2398
};

struct PadLightColorParam {
    uint8_t red;
    uint8_t green;
    uint8_t unused;
    uint8_t blue;
};

PadControllerContext* FUN_141b354b0(int32_t handle, int32_t flags);
int32_t FUN_141b384c0(uint32_t deviceHandle, PadOutputReport* report, uint32_t length, void (*callback)());
void FUN_141b346a0();

int32_t FUN_141b34490(int32_t handle, const PadLightColorParam* param) {
    int32_t result = 0;
    PadControllerContext* ctx = FUN_141b354b0(handle, 0);
    if (!ctx) {
        return (int32_t)0x80920007;
    }
    if (ctx->isConnected != 0) {
        PadOutputReport* report = 0;
        bool sendNow = false;
        if (ctx->activeReport == 0) {
            report = &ctx->slot0;
            ctx->activeReport = report;
            memset(report, 0, sizeof(PadOutputReport));
            sendNow = true;
        } else {
            report = ctx->pendingReport;
            if (report == 0) {
                report = (ctx->activeReport == &ctx->slot0) ? &ctx->slot1 : &ctx->slot0;
                ctx->pendingReport = report;
            }
            sendNow = false;
        }

        if (!report) {
            return (int32_t)0x80010004;
        }

        if (sendNow) {
            memset(report, 0, sizeof(PadOutputReport));
            report->data[0] = 5;
            if (param->red != 0xff) {
                report->data[1] |= 0x80;
                report->data[0x16] = DAT_142e0e9d0[param->red];
            }
            if (param->green != 0xff) {
                report->data[1] |= 0x30;
                report->data[0x13] = DAT_142e0e950[param->green];
                report->data[0x14] = DAT_142e0e950[param->green];
            }
            if (param->blue != 0xff) {
                report->data[1] |= 0x40;
                report->data[0x15] = DAT_142e0ea50[param->blue];
            }
            result = FUN_141b384c0(ctx->deviceHandle, report, sizeof(PadOutputReport), FUN_141b346a0);
        } else {
            report->data[0] = 5;
            if (param->red != 0xff) {
                report->data[1] |= 0x80;
                report->data[0x16] = DAT_142e0e9d0[param->red];
            }
            if (param->green != 0xff) {
                report->data[1] |= 0x30;
                report->data[0x13] = DAT_142e0e950[param->green];
                report->data[0x14] = DAT_142e0e950[param->green];
            }
            if (param->blue != 0xff) {
                report->data[1] |= 0x40;
                report->data[0x15] = DAT_142e0ea50[param->blue];
            }
        }
    }
    return result;
}
}   // namespace f4m_141b34490

// @f4 0x141b346a0
namespace f4m_141b346a0 {
struct Object_141b346a0 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
};

struct Context_141b346a0 {
    uint64_t unk00;                   
    uint32_t unk08;                   
    uint8_t unk0C[0x2384];            
    Object_141b346a0* pending;        
    Object_141b346a0* nextBuffer;     
};

int FUN_141b357e0(void* context, void* param, uint32_t index);
Context_141b346a0* FUN_141b35480(uint32_t index);
int FUN_141b35810();

typedef int (*Handler_141b346a0)(void*, void*, uint32_t);
void FUN_141b384c0(uint32_t owner, Object_141b346a0* buffer, uint32_t size, Handler_141b346a0 handler);

extern uint8_t DAT_141b346a0;

int FUN_141b346a0(void* context, void* param, uint32_t index)
{
    int status = FUN_141b357e0(context, param, index);
    if (status != 0)
        return status;

    Context_141b346a0* obj = FUN_141b35480(index);
    if (obj != 0)
    {
        Object_141b346a0* buffer = obj->pending;
        if (buffer != 0)
            memset(buffer, 0, sizeof(Object_141b346a0));

        Object_141b346a0* next = obj->nextBuffer;
        if (next != 0)
        {
            obj->pending = next;
            obj->nextBuffer = 0;
        }
        else
        {
            obj->pending = 0;
        }

        Object_141b346a0* remaining = obj->pending;
        if (remaining != 0)
            FUN_141b384c0(obj->unk08, remaining, 0x20, reinterpret_cast<Handler_141b346a0>(&DAT_141b346a0));
    }

    return FUN_141b35810();
}
}   // namespace f4m_141b346a0

// @f4 0x141b34740
namespace f4m_141b34740 {
// src: reasoned; reads a little-endian 16-bit value. Name unknown.
unsigned int FUN_141b34740(const unsigned char* bytes)
{
    return (bytes[1] << 8) | bytes[0];
}
}   // namespace f4m_141b34740

// @f4 0x141b34750
namespace f4m_141b34750 {
// src: reasoned; reads a little-endian 32-bit value. Name unknown.
unsigned int FUN_141b34750(const unsigned char* bytes)
{
    return (((((bytes[3] << 8) | bytes[2]) << 8) | bytes[1]) << 8) | bytes[0];
}
}   // namespace f4m_141b34750

// @f4 0x141b34770
namespace f4m_141b34770 {
struct PadDevice
{
    uint8_t m00;
    uint8_t pad01[7];
    int32_t m08;
    uint8_t pad0c[0x138 - 0xc];
    int32_t m138;
    int32_t m13c;
    int32_t m140;
    uint8_t pad144[4];
    void* m148;
};

extern unsigned char DAT_145b65ce0[];
extern unsigned char DAT_145b5ce00[];

int FUN_141b357e0(void);
void FUN_141b35810(void);
void FUN_141b35a90(void*, void*, void*);

extern "C" void* memset(void*, int, size_t);

void FUN_141b34770(int a1, uint64_t* a2)
{
    if (FUN_141b357e0() != 0)
        return;

    PadDevice* pc4 = (PadDevice*)DAT_145b5ce00;
    PadDevice* end = (PadDevice*)DAT_145b65ce0;

    do
    {
        if (pc4->m00 != 0 && pc4->m08 == a1)
        {
            char* _Dst = (char*)pc4 + (int64_t)pc4->m140 * 0x88 + 0x150;
            memset(_Dst, 0, 0x88);

            uint64_t tmp_val = *a2;
            int r9d = 0;
            *(uint64_t*)_Dst = tmp_val;
            *(uint32_t*)(_Dst + 0xc) = *(uint32_t*)((int64_t)a2 + 0xc);
            _Dst[0x10] = *(char*)(a2 + 2);
            _Dst[0x11] = *(char*)((int64_t)a2 + 0x11);
            _Dst[0x12] = *(char*)((int64_t)a2 + 0x12);
            _Dst[0x13] = *(char*)((int64_t)a2 + 0x13);
            _Dst[0x14] = *(char*)((int64_t)a2 + 0x14);
            _Dst[0x15] = *(char*)((int64_t)a2 + 0x15);
            _Dst[0x16] = *(char*)(a2 + 1);
            _Dst[0x80] = *(int8_t*)((int64_t)a2 + 9);
            _Dst[0x17] = *(char*)((int64_t)a2 + 0x26);

            signed char val27 = *(signed char*)((int64_t)a2 + 0x27);
            if (val27 >= 0)
            {
                r9d = 1;
                _Dst[0x1a] = val27 & 0x7f;
                *(uint16_t*)(_Dst + 0x1c) = *(uint16_t*)((int64_t)a2 + 0x2a);
                *(uint16_t*)(_Dst + 0x1e) = *(uint16_t*)((int64_t)a2 + 0x2c);
            }

            unsigned char val5 = *(unsigned char*)(a2 + 5);
            if ((signed char)val5 >= 0)
            {
                int u3 = r9d;
                int64_t l1 = (int64_t)u3 * 6;
                (&_Dst[l1 + 0x1a])[0] = val5 & 0x7f;
                r9d++;
                *(uint16_t*)(_Dst + l1 + 0x1c) = *(uint16_t*)((int64_t)a2 + 0x2e);
                *(uint16_t*)(_Dst + (int64_t)u3 * 6 + 0x1e) = *(uint16_t*)(a2 + 6);
            }

            _Dst[0x18] = 0;
            _Dst[0x19] = (char)r9d;
            FUN_141b35a90(pc4, _Dst, a2);

            if ((&pc4->m138)[0] < 0x40)
            {
                pc4->m140 = (pc4->m140 + 1) % 0x40;
                (&pc4->m138)[0]++;
            }
            else
            {
                pc4->m140 = (pc4->m140 + 1) % 0x40;
                pc4->m13c = pc4->m140;
            }
            pc4->m148 = _Dst;
            break;
        }
        pc4 = (PadDevice*)((char*)pc4 + 0x23b8);
    } while ((int64_t)pc4 < (int64_t)end);

    FUN_141b35810();
}
}   // namespace f4m_141b34770

// @f4 0x141b34910
namespace f4m_141b34910 {
// The motion-device table record, as in the submitted sibling 0x141b34b50 (same table, 4 records of 0x23b8 bytes).
struct MotionDeviceInfo {
    unsigned char identification[0x22];
    unsigned short firmware;
    unsigned char capabilities[0x0c];
};
struct Indicator { unsigned char red, green, blue, reserved; };
struct MotionDevice {
    unsigned char active, generation;
    int moveHandle, padHandle, userIndex, version;
    MotionDeviceInfo info;
    int connection, portInfo;
    unsigned char calibration[0x38];
    unsigned char tracker[0x94];
    unsigned char filter[0x10];
    int samples, mode, timing;
    unsigned char inputChannel, outputChannel;
    unsigned char transferState[0x227a];
    Indicator indicator;
    int reserved;
};
extern MotionDevice DAT_145b5ce00[4];
extern unsigned char DAT_145b65ce0;   // handle generation counter (the byte after the table)
extern void FUN_141b35680(MotionDevice*);
extern void FUN_141b351c0(MotionDevice*);

// src: device table, from the submitted sibling 0x141b34b50 (no PDB name)
int FUN_141b34910(int userIndex, int* pHandle)
{
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = DAT_145b5ce00[index];
        if (device.padHandle && !device.moveHandle) {
            if (++DAT_145b65ce0 == 0)
                DAT_145b65ce0 = 1;
            device.moveHandle = *pHandle = (DAT_145b65ce0 << 8) + userIndex;
            device.userIndex = userIndex;
            device.portInfo = 9;
            FUN_141b35680(&device);
            FUN_141b351c0(&device);
            return 0;
        }
    }
    for (int index = 0; index < 4; ++index) {
        MotionDevice& device = DAT_145b5ce00[index];
        if (!device.moveHandle) {
            if (++DAT_145b65ce0 == 0)
                DAT_145b65ce0 = 1;
            device.moveHandle = *pHandle = (DAT_145b65ce0 << 8) + userIndex;
            device.userIndex = userIndex;
            device.portInfo = 9;
            switch (userIndex) {
            case 0:   // its own exit: the listing tests 0 before the 1..4 chain (an empty case 0 is folded into default)
                FUN_141b351c0(&device);
                return 0;
            case 1:
                device.indicator.red = 0;
                device.indicator.green = 0;
                device.indicator.blue = 0x40;
                break;
            case 2:
                device.indicator.red = 0x40;
                device.indicator.green = 0;
                device.indicator.blue = 0;
                break;
            case 3:
                device.indicator.red = 0;
                device.indicator.green = 0x40;
                device.indicator.blue = 0;
                break;
            case 4:
                device.indicator.red = 0x20;
                device.indicator.green = 0;
                device.indicator.blue = 0x20;
                break;
            }
            FUN_141b351c0(&device);
            return 0;
        }
    }
    return 0x8001002d;
}
}   // namespace f4m_141b34910

// @f4 0x141b34a90
namespace f4m_141b34a90 {
// src: reasoned; the four 0x23b8-byte controller slots at 0x145b5ce00 (in-use flag, handle, id)
struct ControllerSlot_145b5ce00 {
    bool used;            // 00
    char pad01[3];
    int handle;           // 04
    int id;               // 08
    char rest[0x23ac];
};

extern ControllerSlot_145b5ce00 DAT_145b5ce00[4];

// src: reasoned; 0 when a slot has the handle, else 0x80010002 (not found). Name unknown.
unsigned int FUN_141b34a90(int handle)
{
    if (handle > 0) {
        for (int i = 0; i < 4; ++i) {
            if (DAT_145b5ce00[i].handle == handle) {
                return 0;
            }
        }
    }
    return 0x80010002;
}
}   // namespace f4m_141b34a90

// @f4 0x141b34ac0
namespace f4m_141b34ac0 {
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

int FUN_141b357e0();
int FUN_141b35810();
int FUN_141b34090(int handle, int largeMotorSpeed, int smallMotorSpeed);

// src: reasoned from the device lookup and vibration timeout.
struct LibpadDeviceSlot
{
    bool inUse;
    int handle;
    int deviceId;
    std::aligned_storage<0x2394, 4>::type deviceState;
    bool vibrating;
    volatile int64_t vibrationStartTime;  // src: reasoned from the device timestamp read.
    std::aligned_storage<8, 8>::type deviceStateTail;
};

extern LibpadDeviceSlot DAT_145b5ce00[4];

// src: reasoned from the millisecond clock and microsecond device timer.
struct LibpadClockSample
{
    int64_t microseconds;

    int64_t ElapsedSince(const volatile int64_t& startMicroseconds) const
    {
        return microseconds - startMicroseconds;
    }
};

// src: PDB 1.10.155 (_libpadCheckVibrationTimeOut).
int _libpadCheckVibrationTimeOut(int deviceId)
{
    const int lockResult = FUN_141b357e0();
    if (lockResult != 0)
    {
        return lockResult;
    }

    for (int index = 0; index < 4; ++index)
    {
        const LibpadDeviceSlot& device = DAT_145b5ce00[index];
        if (device.inUse && device.deviceId == deviceId)
        {
            if (device.vibrating)
            {
                const int64_t microsecondsPerMillisecond = 1000;
                const int64_t vibrationTimeoutMicroseconds = 5000000;
                const LibpadClockSample now = {static_cast<int64_t>(timeGetTime()) * microsecondsPerMillisecond};
                if (now.ElapsedSince(device.vibrationStartTime) > vibrationTimeoutMicroseconds)
                {
                    FUN_141b34090(device.handle, 0, 0);
                }
            }
            return FUN_141b35810();
        }
    }
    return FUN_141b35810();
}
}   // namespace f4m_141b34ac0

// @f4 0x141b34db0
namespace f4m_141b34db0 {
struct Slot_141b34db0
{
    bool used;              // 0x00
    char pad01[0x8 - 0x1];
    uint32_t id;            // 0x08
    char pad0C[0x23B8 - 0xC];
};

extern Slot_141b34db0 DAT_145b5ce00[4];

int FUN_141b357e0();        // locks the slots (0 on success)
void FUN_141b35810();       // unlocks them

// Frees the slot holding the id.
void FUN_141b34db0(uint32_t id)
{
    if (FUN_141b357e0())
        return;
    for (int i = 0; i < 4; ++i)
    {
        Slot_141b34db0& slot = DAT_145b5ce00[i];
        if (slot.used && slot.id == id)
        {
            slot.id = 0;
            slot.used = false;
            break;
        }
    }
    FUN_141b35810();
}
}   // namespace f4m_141b34db0

// @f4 0x141b34e10
namespace f4m_141b34e10 {
struct VoiceSlot {
    uint8_t unk00;
    bool active;
    uint8_t unk02[2];
    uint32_t id;
    uint32_t unk08;
    uint32_t state;
    uint8_t unk10[0x23a8];
};

extern VoiceSlot DAT_145b5ce00[4];
void FUN_141b353e0(VoiceSlot* slot);

// Stops the voice with the id; 0x8001002d when none has it.
int32_t FUN_141b34e10(uint32_t id) {
    for (int32_t i = 0; i < 4; ++i) {
        VoiceSlot* slot = &DAT_145b5ce00[i];
        if (slot->id == id) {
            FUN_141b353e0(slot);
            slot->active = false;
            slot->id = 0;
            slot->state = 0;
            return 0;
        }
    }
    return static_cast<int32_t>(0x8001002d);
}
}   // namespace f4m_141b34e10

// @f4 0x141b34e60
namespace f4m_141b34e60 {
// Converts a four-digit binary-coded decimal value to an integer; a nibble above 9 counts as 9.  src: reasoned name
unsigned int BcdToDecimal(unsigned short bcd)
{
    unsigned int ones = (bcd & 0xF) > 9 ? 9 : bcd & 0xF;
    unsigned int tens = (bcd & 0xF0) > 0x90 ? 9 : (bcd >> 4) & 0xF;
    unsigned int hundreds = (bcd & 0xF00) > 0x900 ? 9 : (bcd >> 8) & 0xF;
    unsigned int thousands = (bcd & 0xF000) > 0x9000 ? 9 : bcd >> 12;
    return ((thousands * 10 + hundreds) * 10 + tens) * 10 + ones;
}
}   // namespace f4m_141b34e60

// @f4 0x141b34f10
namespace f4m_141b34f10 {
// Packs 1 to 9999 as four binary-coded decimal digits.
uint16_t FUN_141b34f10(int aiValue)
{
    if (aiValue <= 0 || aiValue >= 10000) {
        return 0;
    }
    uint16_t result = (uint16_t)(aiValue / 1000) * 0x1000;
    aiValue %= 1000;
    result += (uint16_t)(aiValue / 100) * 0x100;
    aiValue %= 100;
    result += (uint16_t)(aiValue / 10) * 0x10;
    aiValue %= 10;
    return result + aiValue;
}
}   // namespace f4m_141b34f10

// @f4 0x141b34fa0
namespace f4m_141b34fa0 {
// Slot record of a fixed-size table; only the leading key is read here.
struct SlotRecord {
    int key;
    unsigned char reserved[0x23b4];
};

extern SlotRecord DAT_145b5ce0c[4];

int FUN_141b34910(int index, void* context);

// Looks up the requested slot key (clamped to 4). A registered key reports
// a fixed status code; otherwise the call is forwarded and its result is
// reduced to a non-positive value.
int FUN_141b34fa0(int index, void* context)
{
    if (index > 4) {
        index = 4;
    }
    for (int i = 0; i < 4; ++i) {
        if (DAT_145b5ce0c[i].key == index) {
            return static_cast<int>(0x80010001);
        }
    }
    int result = FUN_141b34910(index, context);
    return result < 0 ? result : 0;
}
}   // namespace f4m_141b34fa0

// @f4 0x141b34ff0
namespace f4m_141b34ff0 {
struct Entry_141b34ff0
{
    uint8_t active;              
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint32_t id;                 
    uint8_t pad08[0x23b8 - 8];
};

extern Entry_141b34ff0 DAT_145b5ce00[];
extern Entry_141b34ff0 DAT_145b65ce0;

int FUN_141b34ff0(uint32_t id, Entry_141b34ff0** out, uint8_t requireActive)
{
    Entry_141b34ff0* entry = DAT_145b5ce00;

    while (true)
    {
        if (!(requireActive && entry->active == 0))
        {
            if (entry->id == id)
                break;
        }
        entry += 1;
        if ((intptr_t)entry >= (intptr_t)&DAT_145b65ce0)
        {
            entry = 0;
            break;
        }
    }

    *out = entry;
    return entry != 0 ? 0 : 0x8001002d;
}
}   // namespace f4m_141b34ff0
