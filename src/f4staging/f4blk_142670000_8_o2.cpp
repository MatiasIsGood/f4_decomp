// src/f4staging/f4blk_142670000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426780d0
namespace f4m_1426780d0 {
struct InternetErrorMapper {
    uint64_t FUN_1426780d0(int error);
};

uint64_t InternetErrorMapper::FUN_1426780d0(int error) {
    const uint64_t internetError = uint64_t(6) << 48;
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 12000: result = internetError | 0; break;
        case 12001: result = internetError | 1; break;
        case 12002: result = internetError | 2; break;
        case 12003: result = internetError | 3; break;
        case 12004: result = internetError | 4; break;
        case 12005: result = internetError | 5; break;
        case 12006: result = internetError | 6; break;
        case 12007: result = internetError | 7; break;
        case 12008: result = internetError | 8; break;
        case 12009: result = internetError | 9; break;
        case 12010: result = internetError | 10; break;
        case 12011: result = internetError | 11; break;
        case 12012: result = internetError | 12; break;
        case 12013: result = internetError | 13; break;
        case 12014: result = internetError | 14; break;
        case 12015: result = internetError | 15; break;
        case 12016: result = internetError | 16; break;
        case 12017: result = internetError | 17; break;
        case 12018: result = internetError | 18; break;
        case 12019: result = internetError | 19; break;
        case 12020: result = internetError | 20; break;
        case 12021: result = internetError | 21; break;
        case 12022: result = internetError | 22; break;
        case 12023: result = internetError | 23; break;
        case 12024: result = internetError | 24; break;
        case 12025: result = internetError | 25; break;
        case 12026: result = internetError | 26; break;
        case 12027: result = internetError | 27; break;
        case 12028: result = internetError | 28; break;
        case 12029: result = internetError | 29; break;
        case 12030: result = internetError | 30; break;
        case 12031: result = internetError | 31; break;
        case 12032: result = internetError | 32; break;
        case 12033: result = internetError | 33; break;
        case 12034: result = internetError | 34; break;
        case 12035: result = internetError | 35; break;
        case 12036: result = internetError | 36; break;
        case 12037: result = internetError | 37; break;
        case 12038: result = internetError | 38; break;
        case 12039: result = internetError | 39; break;
        case 12040: result = internetError | 40; break;
        case 12041: result = internetError | 41; break;
        case 12042: result = internetError | 42; break;
        case 12043: result = internetError | 43; break;
        case 12044: result = internetError | 44; break;
        case 12045: result = internetError | 45; break;
        case 12046: result = internetError | 26; break;
        case 12047: result = internetError | 46; break;
        case 12048: result = internetError | 47; break;
        case 12049: result = internetError | 48; break;
        case 12050: result = internetError | 49; break;
        case 12051: result = internetError | 50; break;
        case 12052: result = internetError | 51; break;
        case 12053: result = internetError | 52; break;
        case 12054: result = internetError | 53; break;
        case 12055: result = internetError | 54; break;
        case 12056: result = internetError | 55; break;
        case 12057: result = internetError | 56; break;
        case 12058: result = internetError | 57; break;
        case 12059: result = internetError | 58; break;
        case 12060: result = internetError | 59; break;
        case 12061: result = internetError | 60; break;
        case 12062: result = internetError | 61; break;
        case 12063: result = internetError | 62; break;
        case 12064: result = internetError | 63; break;
        case 12065: result = internetError | 64; break;
        case 12066: result = internetError | 65; break;
        case 12067: result = internetError | 66; break;
        case 12068: result = internetError | 67; break;
        case 12069: result = internetError | 68; break;
        case 12070: result = internetError | 69; break;
        case 12071: result = internetError | 70; break;
        case 12072: result = internetError | 71; break;
        case 12073: result = internetError | 72; break;
        case 12074: result = internetError | 73; break;
        case 12075: result = internetError | 74; break;
        case 12076: result = internetError | 75; break;
        case 12077: result = internetError | 76; break;
        case 12078: result = internetError | 77; break;
        case 12079: result = internetError | 78; break;
        case 12080: result = internetError | 79; break;
        case 12081: result = internetError | 80; break;
        case 12082: result = internetError | 81; break;
        case 12083: result = internetError | 82; break;
        case 12084: result = internetError | 83; break;
        }
    }
    return result;
}
}   // namespace f4m_1426780d0

// @f4 0x142678700
namespace f4m_142678700 {
struct ServiceErrorMapper {
    uint64_t FUN_142678700(int error);
};

uint64_t ServiceErrorMapper::FUN_142678700(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 15000: result = (uint64_t(9) << 48) | 0; break;
        case 15001: result = (uint64_t(9) << 48) | 1; break;
        case 15002: result = (uint64_t(9) << 48) | 2; break;
        case 15003: result = (uint64_t(9) << 48) | 3; break;
        case 15004: result = (uint64_t(9) << 48) | 4; break;
        case 15005: result = (uint64_t(9) << 48) | 5; break;
        case 15006: result = (uint64_t(9) << 48) | 6; break;
        case 15007: result = (uint64_t(9) << 48) | 7; break;
        case 15008: result = (uint64_t(9) << 48) | 8; break;
        case 15009: result = (uint64_t(9) << 48) | 9; break;
        case 15010: result = (uint64_t(9) << 48) | 10; break;
        case 15011: result = (uint64_t(9) << 48) | 11; break;
        case 15012: result = (uint64_t(9) << 48) | 12; break;
        case 15013: result = (uint64_t(9) << 48) | 13; break;
        case 15014: result = (uint64_t(9) << 48) | 14; break;
        case 15015: result = (uint64_t(9) << 48) | 15; break;
        case 15016: result = (uint64_t(9) << 48) | 16; break;
        case 15017: result = (uint64_t(9) << 48) | 17; break;
        case 15018: result = (uint64_t(9) << 48) | 18; break;
        case 15019: result = (uint64_t(9) << 48) | 19; break;
        case 15020: result = (uint64_t(9) << 48) | 20; break;
        case 15021: result = (uint64_t(9) << 48) | 21; break;
        case 15022: result = (uint64_t(9) << 48) | 22; break;
        case 15023: result = (uint64_t(9) << 48) | 23; break;
        case 15024: result = (uint64_t(9) << 48) | 24; break;
        case 15025: result = (uint64_t(9) << 48) | 25; break;
        case 15027: result = (uint64_t(9) << 48) | 26; break;
        case 15028: result = (uint64_t(9) << 48) | 27; break;
        case 15029: result = (uint64_t(9) << 48) | 28; break;
        case 15030: result = (uint64_t(9) << 48) | 29; break;
        case 15031: result = (uint64_t(9) << 48) | 30; break;
        case 15032: result = (uint64_t(9) << 48) | 31; break;
        case 15033: result = (uint64_t(9) << 48) | 32; break;
        case 15034: result = (uint64_t(9) << 48) | 33; break;
        case 15035: result = (uint64_t(9) << 48) | 34; break;
        case 15036: result = (uint64_t(9) << 48) | 35; break;
        case 15037: result = (uint64_t(9) << 48) | 36; break;
        case 15038: result = (uint64_t(9) << 48) | 37; break;
        case 15039: result = (uint64_t(9) << 48) | 38; break;
        case 15041: result = (uint64_t(9) << 48) | 39; break;
        case 15042: result = (uint64_t(9) << 48) | 40; break;
        case 15043: result = (uint64_t(9) << 48) | 41; break;
        case 15045: result = (uint64_t(9) << 48) | 42; break;
        case 15046: result = (uint64_t(9) << 48) | 43; break;
        case 15047: result = (uint64_t(9) << 48) | 44; break;
        case 15048: result = (uint64_t(9) << 48) | 45; break;
        case 15049: result = (uint64_t(9) << 48) | 46; break;
        case 15050: result = (uint64_t(9) << 48) | 47; break;
        case 15051: result = (uint64_t(9) << 48) | 48; break;
        case 15052: result = (uint64_t(9) << 48) | 49; break;
        case 15053: result = (uint64_t(9) << 48) | 50; break;
        case 15054: result = (uint64_t(9) << 48) | 51; break;
        case 15055: result = (uint64_t(9) << 48) | 52; break;
        case 15056: result = (uint64_t(9) << 48) | 53; break;
        case 15057: result = (uint64_t(9) << 48) | 54; break;
        case 15058: result = (uint64_t(9) << 48) | 55; break;
        case 15059: result = (uint64_t(9) << 48) | 56; break;
        case 15060: result = (uint64_t(9) << 48) | 57; break;
        case 15061:
        case 15062: result = (uint64_t(9) << 48) | 58; break;
        case 15063: result = (uint64_t(9) << 48) | 59; break;
        case 15064: result = (uint64_t(9) << 48) | 60; break;
        case 15065: result = (uint64_t(9) << 48) | 61; break;
        case 15066: result = (uint64_t(9) << 48) | 62; break;
        case 15067: result = (uint64_t(9) << 48) | 63; break;
        case 15068: result = (uint64_t(9) << 48) | 64; break;
        case 15082: result = (uint64_t(9) << 48) | 65; break;
        case 16001:
        case 16002:
        case 16003:
        case 16004:
        case 16005:
        case 16006:
        case 16008:
        case 16011: result = (uint64_t(10) << 48) | 1; break;
        case 16009: result = (uint64_t(10) << 48) | 3; break;
        case 16010: result = (uint64_t(10) << 48) | 4; break;
        case 16012: result = (uint64_t(10) << 48) | 5; break;
        case 16013: result = (uint64_t(10) << 48) | 6; break;
        }
    }
    return result;
}
}   // namespace f4m_142678700

// @f4 0x142678cc0
namespace f4m_142678cc0 {
extern "C" uint64_t FUN_142678cc0(uint32_t input, uint32_t comparison)
{
    uint64_t result = 0x1000000000000ULL;

    if (comparison == 0x4650)
    {
        result = 0;
    }

    return result;
}
}   // namespace f4m_142678cc0

// @f4 0x142678ce0
namespace f4m_142678ce0 {
// src: reasoned from disassembly
uint64_t FUN_142678ce0(int unused, int32_t code) {
    if (code) {
        switch (code) {
        case 0x4a3c:
            return 0xd000000000000ULL;
        case 0x4aa5:
            return 0xd000000000001ULL;
        case 0x4aa7:
            return 0xd000000000002ULL;
        case 0x4aa8:
            return 0xd000000000003ULL;
        case 0x4aaa:
            return 0xd000000000004ULL;
        case 0x4e21:
            return 0ULL;
        }
    }
    return 0x1000000000000ULL;
}
}   // namespace f4m_142678ce0

// @f4 0x142678d60
namespace f4m_142678d60 {
struct ServiceErrorMapper {
    uint64_t FUN_142678d60(int error);
};

uint64_t ServiceErrorMapper::FUN_142678d60(int error) {
    uint64_t result = uint64_t(1) << 48;
    if (error) {
        switch (error) {
        case 5007: result = (uint64_t(7) << 48) | 0; break;
        case 5008: result = (uint64_t(7) << 48) | 1; break;
        case 5009: result = (uint64_t(7) << 48) | 2; break;
        case 5050: result = (uint64_t(7) << 48) | 3; break;
        case 5051: result = (uint64_t(7) << 48) | 4; break;
        case 5052: result = (uint64_t(7) << 48) | 5; break;
        case 5054:
        case 5056: result = (uint64_t(7) << 48) | 6; break;
        case 5055: result = (uint64_t(7) << 48) | 7; break;
        case 5058: result = (uint64_t(7) << 48) | 8; break;
        case 5059: result = (uint64_t(7) << 48) | 9; break;
        case 5060: result = (uint64_t(7) << 48) | 10; break;
        case 5061: result = (uint64_t(7) << 48) | 11; break;
        case 5062: result = (uint64_t(7) << 48) | 12; break;
        case 13001:
        case 13007:
        case 13013:
        case 13017:
        case 13020: result = (uint64_t(7) << 48) | 14; break;
        case 13002: result = (uint64_t(7) << 48) | 15; break;
        case 13004:
        case 13010: result = (uint64_t(7) << 48) | 16; break;
        case 13005:
        case 13008:
        case 13037: result = (uint64_t(7) << 48) | 17; break;
        case 13011:
        case 13021:
        case 13024:
        case 13029:
        case 13033: result = (uint64_t(7) << 48) | 18; break;
        case 13014:
        case 13018: result = (uint64_t(7) << 48) | 19; break;
        case 13015: result = (uint64_t(7) << 48) | 20; break;
        case 13019: result = (uint64_t(7) << 48) | 21; break;
        case 13023: result = (uint64_t(7) << 48) | 22; break;
        case 13025:
        case 13030: result = (uint64_t(7) << 48) | 23; break;
        case 13026: result = (uint64_t(7) << 48) | 24; break;
        case 13028: result = (uint64_t(7) << 48) | 25; break;
        case 13032: result = (uint64_t(7) << 48) | 26; break;
        case 13034: result = (uint64_t(7) << 48) | 27; break;
        case 13036: result = (uint64_t(7) << 48) | 28; break;
        case 13039: result = (uint64_t(7) << 48) | 29; break;
        case 13040: result = (uint64_t(7) << 48) | 30; break;
        case 13042: result = (uint64_t(7) << 48) | 31; break;
        case 13043: result = (uint64_t(7) << 48) | 32; break;
        case 13044: result = (uint64_t(7) << 48) | 33; break;
        case 13045: result = (uint64_t(7) << 48) | 34; break;
        case 13046: result = (uint64_t(7) << 48) | 35; break;
        case 13047: result = (uint64_t(7) << 48) | 36; break;
        case 13048: result = (uint64_t(7) << 48) | 37; break;
        case 13049: result = (uint64_t(7) << 48) | 38; break;
        case 13050: result = (uint64_t(7) << 48) | 39; break;
        case 13051: result = (uint64_t(7) << 48) | 40; break;
        case 13052: result = (uint64_t(7) << 48) | 41; break;
        case 13053: result = (uint64_t(7) << 48) | 42; break;
        case 13054: result = (uint64_t(7) << 48) | 43; break;
        case 13055: result = (uint64_t(7) << 48) | 44; break;
        case 13056: result = (uint64_t(7) << 48) | 45; break;
        case 13057: result = (uint64_t(7) << 48) | 46; break;
        case 13058: result = (uint64_t(7) << 48) | 47; break;
        case 13061: result = (uint64_t(7) << 48) | 48; break;
        case 13062: result = (uint64_t(7) << 48) | 49; break;
        case 13063: result = (uint64_t(7) << 48) | 50; break;
        case 13064: result = (uint64_t(7) << 48) | 51; break;
        case 13065: result = (uint64_t(7) << 48) | 52; break;
        case 13066: result = (uint64_t(7) << 48) | 53; break;
        case 13067: result = (uint64_t(7) << 48) | 54; break;
        case 13068: result = (uint64_t(7) << 48) | 55; break;
        case 13069: result = (uint64_t(7) << 48) | 56; break;
        case 13070: result = (uint64_t(7) << 48) | 57; break;
        case 13071: result = (uint64_t(7) << 48) | 58; break;
        case 13072: result = (uint64_t(7) << 48) | 59; break;
        case 13073: result = (uint64_t(7) << 48) | 60; break;
        case 13074: result = (uint64_t(7) << 48) | 61; break;
        case 13075: result = (uint64_t(7) << 48) | 62; break;
        case 13076: result = (uint64_t(7) << 48) | 63; break;
        case 13077: result = (uint64_t(7) << 48) | 64; break;
        case 13078: result = (uint64_t(7) << 48) | 65; break;
        case 13079: result = (uint64_t(7) << 48) | 66; break;
        case 13080: result = (uint64_t(7) << 48) | 67; break;
        case 13081: result = (uint64_t(7) << 48) | 68; break;
        case 13082: result = (uint64_t(7) << 48) | 69; break;
        case 13083: result = (uint64_t(7) << 48) | 70; break;
        case 13084: result = (uint64_t(7) << 48) | 71; break;
        case 13085: result = (uint64_t(7) << 48) | 72; break;
        case 13086: result = (uint64_t(7) << 48) | 73; break;
        case 13087: result = (uint64_t(7) << 48) | 74; break;
        case 13088: result = (uint64_t(7) << 48) | 75; break;
        case 13089: result = (uint64_t(7) << 48) | 76; break;
        case 13090: result = (uint64_t(7) << 48) | 77; break;
        case 13091: result = (uint64_t(7) << 48) | 78; break;
        case 13092: result = (uint64_t(7) << 48) | 79; break;
        case 13093: result = (uint64_t(7) << 48) | 80; break;
        case 13094: result = (uint64_t(7) << 48) | 81; break;
        case 13095: result = (uint64_t(7) << 48) | 82; break;
        case 13096: result = (uint64_t(7) << 48) | 83; break;
        case 13097: result = (uint64_t(7) << 48) | 84; break;
        case 13098: result = (uint64_t(7) << 48) | 85; break;
        case 13101: result = (uint64_t(7) << 48) | 86; break;
        case 13102: result = (uint64_t(7) << 48) | 87; break;
        case 13103: result = (uint64_t(7) << 48) | 88; break;
        case 13106: result = (uint64_t(7) << 48) | 89; break;
        case 13500: result = (uint64_t(7) << 48) | 90; break;
        case 13000:
        case 13003:
        case 13006:
        case 13009:
        case 13012:
        case 13016:
        case 13022:
        case 13027:
        case 13031:
        case 13035:
        case 13038:
        case 13041:
        case 13501: result = (uint64_t(7) << 48) | 13; break;
        case 13502: result = (uint64_t(7) << 48) | 91; break;
        case 13503: result = (uint64_t(7) << 48) | 92; break;
        case 13504: result = (uint64_t(7) << 48) | 93; break;
        case 13563: result = (uint64_t(7) << 48) | 94; break;
        case 13567: result = (uint64_t(7) << 48) | 95; break;
        case 13568: result = (uint64_t(7) << 48) | 96; break;
        case 13569: result = (uint64_t(7) << 48) | 97; break;
        case 13571: result = (uint64_t(7) << 48) | 98; break;
        case 13572: result = (uint64_t(7) << 48) | 99; break;
        case 13573: result = (uint64_t(7) << 48) | 100; break;
        case 13574: result = (uint64_t(7) << 48) | 101; break;
        case 14034: result = (uint64_t(7) << 48) | 102; break;
        }
    }
    return result;
}
}   // namespace f4m_142678d60
