// src/f4staging/f4blk_1425a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425ab7c0
namespace f4m_1425ab7c0 {
int FUN_14259b780(const void* first, const void* second);

// Comparison functor: answers whether the first held value orders before the second (FUN_14259b780 is negative).
bool FUN_1425ab7c0(const void* functor, void* const* first, void* const* second)
{
    return FUN_14259b780(*first, *second) < 0;
}
}   // namespace f4m_1425ab7c0

// @f4 0x1425ab7e0
namespace f4m_1425ab7e0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_1425ab850(void* self, const char* src, size_t count);
}

void FUN_1425ab7e0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_1425ab850(self, src, len);
}
}   // namespace f4m_1425ab7e0

// @f4 0x1425ab850
namespace f4m_1425ab850 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 39;
    }

    void FUN_1425ab850(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[40];
};

void FixedString::FUN_1425ab850(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425ab850

// @f4 0x1425aba80
namespace f4m_1425aba80 {
// Does nothing (an empty override or callback).
void FUN_1425aba80()
{
}
}   // namespace f4m_1425aba80

// @f4 0x1425aba90
namespace f4m_1425aba90 {
// Does nothing (an empty override or callback).
void FUN_1425aba90()
{
}
}   // namespace f4m_1425aba90

// @f4 0x1425abaa0
namespace f4m_1425abaa0 {
// Returns the two-letter country code for the platform region index.
const char* FUN_1425abaa0(int region) {
    switch (region) {
    case 0: return "AF";
    case 1: return "AX";
    case 2: return "AL";
    case 3: return "DZ";
    case 4: return "AS";
    case 5: return "AD";
    case 6: return "AO";
    case 7: return "AI";
    case 8: return "AG";
    case 9: return "AR";
    case 10: return "AM";
    case 11: return "AW";
    case 12: return "AU";
    case 13: return "AT";
    case 14: return "AZ";
    case 15: return "BS";
    case 16: return "BH";
    case 17: return "BD";
    case 18: return "BB";
    case 19: return "BY";
    case 20: return "BE";
    case 21: return "BZ";
    case 22: return "BJ";
    case 23: return "BM";
    case 24: return "BT";
    case 25: return "BO";
    case 26: return "BQ";
    case 27: return "BA";
    case 28: return "BW";
    case 29: return "BR";
    case 30: return "IO";
    case 31: return "VG";
    case 32: return "BN";
    case 33: return "BG";
    case 34: return "BF";
    case 35: return "BI";
    case 36: return "KH";
    case 37: return "CM";
    case 38: return "CA";
    case 39: return "CV";
    case 40: return "KY";
    case 41: return "CF";
    case 42: return "TD";
    case 43: return "CL";
    case 44: return "CN";
    case 45: return "CX";
    case 46: return "CC";
    case 47: return "CO";
    case 48: return "KM";
    case 49: return "CK";
    case 50: return "CR";
    case 51: return "CI";
    case 52: return "HR";
    case 53: return "CW";
    case 54: return "CY";
    case 55: return "CZ";
    case 56: return "CD";
    case 57: return "DK";
    case 58: return "DJ";
    case 59: return "DM";
    case 60: return "DO";
    case 61: return "TL";
    case 62: return "EC";
    case 63: return "EG";
    case 64: return "SV";
    case 65: return "GQ";
    case 66: return "ER";
    case 67: return "EE";
    case 68: return "ET";
    case 69: return "FK";
    case 70: return "FO";
    case 71: return "FJ";
    case 72: return "FI";
    case 73: return "FR";
    case 74: return "PF";
    case 75: return "TF";
    case 76: return "GA";
    case 77: return "GE";
    case 78: return "DE";
    case 79: return "GH";
    case 80: return "GI";
    case 81: return "GR";
    case 82: return "GL";
    case 83: return "GD";
    case 84: return "GP";
    case 85: return "GU";
    case 86: return "GT";
    case 87: return "GG";
    case 88: return "GN";
    case 89: return "GW";
    case 90: return "GY";
    case 91: return "HT";
    case 92: return "HM";
    case 93: return "HN";
    case 94: return "HK";
    case 95: return "HU";
    case 96: return "IS";
    case 97: return "IN";
    case 98: return "ID";
    case 99: return "IQ";
    case 100: return "IE";
    case 101: return "IM";
    case 102: return "IL";
    case 103: return "IT";
    case 104: return "JM";
    case 105: return "JP";
    case 106: return "JE";
    case 107: return "JO";
    case 108: return "KZ";
    case 109: return "KE";
    case 110: return "KI";
    case 111: return "KW";
    case 112: return "KG";
    case 113: return "LA";
    case 114: return "LV";
    case 115: return "LB";
    case 116: return "LS";
    case 117: return "LR";
    case 118: return "LY";
    case 119: return "LI";
    case 120: return "LT";
    case 121: return "LU";
    case 122: return "MO";
    case 123: return "MK";
    case 124: return "MG";
    case 125: return "MW";
    case 126: return "MY";
    case 127: return "MV";
    case 128: return "ML";
    case 129: return "MT";
    case 130: return "MH";
    case 131: return "MQ";
    case 132: return "MR";
    case 133: return "MU";
    case 134: return "YT";
    case 135: return "MX";
    case 136: return "FM";
    case 137: return "MD";
    case 138: return "MC";
    case 139: return "MN";
    case 140: return "ME";
    case 141: return "MS";
    case 142: return "MA";
    case 143: return "MZ";
    case 144: return "MM";
    case 145: return "NA";
    case 146: return "NR";
    case 147: return "NP";
    case 148: return "NL";
    case 149: return "NC";
    case 150: return "NZ";
    case 151: return "NI";
    case 152: return "NE";
    case 153: return "NG";
    case 154: return "NU";
    case 155: return "NF";
    case 156: return "MP";
    case 157: return "NO";
    case 158: return "OM";
    case 159: return "PK";
    case 160: return "PW";
    case 161: return "PS";
    case 162: return "PA";
    case 163: return "PG";
    case 164: return "PY";
    case 165: return "PE";
    case 166: return "PH";
    case 167: return "PN";
    case 168: return "PL";
    case 169: return "PT";
    case 170: return "PR";
    case 171: return "QA";
    case 172: return "CG";
    case 173: return "GM";
    case 174: return "RO";
    case 175: return "RU";
    case 176: return "RW";
    case 177: return "BL";
    case 178: return "SH";
    case 179: return "KN";
    case 180: return "LC";
    case 181: return "PM";
    case 182: return "VC";
    case 183: return "MF";
    case 184: return "WS";
    case 185: return "SM";
    case 186: return "ST";
    case 187: return "SA";
    case 188: return "SN";
    case 189: return "RS";
    case 190: return "SC";
    case 191: return "SL";
    case 192: return "SG";
    case 193: return "SX";
    case 194: return "SK";
    case 195: return "SI";
    case 196: return "SB";
    case 197: return "SO";
    case 198: return "ZA";
    case 199: return "GS";
    case 200: return "KR";
    case 201: return "ES";
    case 202: return "LK";
    case 203: return "SR";
    case 204: return "SJ";
    case 205: return "SZ";
    case 206: return "SE";
    case 207: return "CH";
    case 208: return "TW";
    case 209: return "TJ";
    case 210: return "TZ";
    case 211: return "TH";
    case 212: return "TG";
    case 213: return "TK";
    case 214: return "TO";
    case 215: return "TT";
    case 216: return "TN";
    case 217: return "TR";
    case 218: return "TM";
    case 219: return "TC";
    case 220: return "TV";
    case 221: return "VI";
    case 222: return "UG";
    case 223: return "UA";
    case 224: return "AE";
    case 225: return "GB";
    case 226: return "US";
    case 227: return "UY";
    case 228: return "UZ";
    case 229: return "VU";
    case 230: return "VA";
    case 231: return "VE";
    case 232: return "VN";
    case 233: return "WF";
    case 234: return "YE";
    case 235: return "ZM";
    case 236: return "ZW";
    default: return "";
    }
}
}   // namespace f4m_1425abaa0
