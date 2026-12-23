// src/f4staging/f4blk_142250000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422571a0
namespace f4m_1422571a0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_display {

class DisplayObjectContainer
{
public:
    void areInaccessibleObjectsUnderPoint(bool& result, fl_geom::Point*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method DisplayObjectContainer::areInaccessibleObjectsUnderPoint() is not implemented"
void DisplayObjectContainer::areInaccessibleObjectsUnderPoint(bool&, fl_geom::Point*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObjectContainer::areInaccessibleObjectsUnderPoint() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422571a0

// @f4 0x1422571d0
namespace f4m_1422571d0 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display { class InteractiveObject; }
namespace fl_display {

class Stage
{
public:
    void assignFocus(const Value& result, fl_display::InteractiveObject*, const ASString&);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method Stage::assignFocus() is not implemented"
void Stage::assignFocus(const Value&, fl_display::InteractiveObject*, const ASString&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method Stage::assignFocus() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422571d0

// @f4 0x142257200
namespace f4m_142257200 {
namespace Scaleform {
namespace GFx {

// The running movie.
class MovieImpl
{
public:
    bool AutoOrients() const { return (movieFlags >> 14) & 1; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68, unk1B70, unk1B78;
    uint64_t unk1B80, unk1B88, unk1B90, unk1B98, unk1BA0, unk1BA8, unk1BB0, unk1BB8;
    uint64_t unk1BC0, unk1BC8, unk1BD0, unk1BD8, unk1BE0, unk1BE8, unk1BF0, unk1BF8;
    uint64_t unk1C00, unk1C08, unk1C10, unk1C18, unk1C20, unk1C28, unk1C30, unk1C38;
    uint64_t unk1C40, unk1C48, unk1C50, unk1C58, unk1C60, unk1C68, unk1C70, unk1C78;
    uint64_t unk1C80, unk1C88, unk1C90, unk1C98, unk1CA0, unk1CA8, unk1CB0, unk1CB8;
    uint64_t unk1CC0, unk1CC8, unk1CD0, unk1CD8, unk1CE0, unk1CE8, unk1CF0, unk1CF8;
    uint64_t unk1D00, unk1D08, unk1D10, unk1D18, unk1D20, unk1D28, unk1D30, unk1D38;
    uint64_t unk1D40, unk1D48, unk1D50, unk1D58, unk1D60, unk1D68, unk1D70, unk1D78;
    uint64_t unk1D80, unk1D88, unk1D90, unk1D98, unk1DA0, unk1DA8, unk1DB0, unk1DB8;
    uint64_t unk1DC0, unk1DC8, unk1DD0, unk1DD8, unk1DE0, unk1DE8, unk1DF0, unk1DF8;
    uint64_t unk1E00, unk1E08, unk1E10, unk1E18, unk1E20, unk1E28, unk1E30, unk1E38;
    uint64_t unk1E40, unk1E48, unk1E50, unk1E58, unk1E60, unk1E68, unk1E70, unk1E78;
    uint64_t unk1E80, unk1E88, unk1E90, unk1E98, unk1EA0, unk1EA8, unk1EB0, unk1EB8;
    uint64_t unk1EC0, unk1EC8, unk1ED0, unk1ED8, unk1EE0, unk1EE8, unk1EF0, unk1EF8;
    uint64_t unk1F00, unk1F08, unk1F10, unk1F18, unk1F20, unk1F28, unk1F30, unk1F38;
    uint64_t unk1F40, unk1F48, unk1F50, unk1F58, unk1F60, unk1F68, unk1F70, unk1F78;
    uint64_t unk1F80, unk1F88, unk1F90, unk1F98, unk1FA0, unk1FA8, unk1FB0, unk1FB8;
    uint64_t unk1FC0, unk1FC8, unk1FD0, unk1FD8, unk1FE0, unk1FE8, unk1FF0, unk1FF8;
    uint64_t unk2000, unk2008, unk2010, unk2018, unk2020, unk2028, unk2030, unk2038;
    uint64_t unk2040, unk2048, unk2050, unk2058, unk2060, unk2068, unk2070, unk2078;
    uint64_t unk2080, unk2088, unk2090, unk2098, unk20A0, unk20A8, unk20B0, unk20B8;
    uint64_t unk20C0, unk20C8, unk20D0, unk20D8, unk20E0, unk20E8, unk20F0, unk20F8;
    uint64_t unk2100, unk2108, unk2110, unk2118, unk2120, unk2128, unk2130, unk2138;
    uint64_t unk2140, unk2148, unk2150, unk2158, unk2160, unk2168, unk2170, unk2178;
    uint64_t unk2180, unk2188, unk2190, unk2198, unk21A0, unk21A8, unk21B0, unk21B8;
    uint64_t unk21C0, unk21C8, unk21D0, unk21D8, unk21E0, unk21E8, unk21F0, unk21F8;
    uint64_t unk2200, unk2208, unk2210, unk2218, unk2220, unk2228, unk2230, unk2238;
    uint64_t unk2240, unk2248, unk2250, unk2258, unk2260, unk2268, unk2270, unk2278;
    uint64_t unk2280, unk2288, unk2290, unk2298, unk22A0, unk22A8, unk22B0, unk22B8;
    uint64_t unk22C0, unk22C8, unk22D0, unk22D8, unk22E0, unk22E8, unk22F0, unk22F8;
    uint64_t unk2300, unk2308, unk2310, unk2318, unk2320, unk2328, unk2330, unk2338;
    uint64_t unk2340, unk2348, unk2350, unk2358, unk2360, unk2368, unk2370, unk2378;
    uint64_t unk2380, unk2388, unk2390, unk2398, unk23A0, unk23A8, unk23B0, unk23B8;
    uint64_t unk23C0, unk23C8, unk23D0, unk23D8, unk23E0, unk23E8, unk23F0, unk23F8;
    uint64_t unk2400, unk2408, unk2410, unk2418, unk2420, unk2428, unk2430, unk2438;
    uint64_t unk2440, unk2448, unk2450, unk2458, unk2460, unk2468, unk2470, unk2478;
    uint64_t unk2480, unk2488, unk2490, unk2498, unk24A0, unk24A8, unk24B0, unk24B8;
    uint64_t unk24C0, unk24C8, unk24D0, unk24D8, unk24E0, unk24E8, unk24F0, unk24F8;
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    uint64_t unk2540, unk2548, unk2550, unk2558, unk2560, unk2568, unk2570, unk2578;
    uint64_t unk2580, unk2588, unk2590, unk2598, unk25A0, unk25A8, unk25B0, unk25B8;
    uint64_t unk25C0, unk25C8, unk25D0, unk25D8, unk25E0, unk25E8, unk25F0, unk25F8;
    uint64_t unk2600, unk2608, unk2610, unk2618, unk2620, unk2628, unk2630, unk2638;
    uint64_t unk2640, unk2648, unk2650, unk2658, unk2660, unk2668, unk2670, unk2678;
    uint64_t unk2680, unk2688, unk2690, unk2698, unk26A0, unk26A8, unk26B0, unk26B8;
    uint64_t unk26C0, unk26C8, unk26D0, unk26D8, unk26E0, unk26E8, unk26F0, unk26F8;
    uint64_t unk2700, unk2708, unk2710, unk2718, unk2720, unk2728, unk2730, unk2738;
    uint64_t unk2740, unk2748, unk2750, unk2758, unk2760, unk2768, unk2770, unk2778;
    uint64_t unk2780, unk2788, unk2790, unk2798, unk27A0, unk27A8, unk27B0, unk27B8;
    uint64_t unk27C0, unk27C8, unk27D0, unk27D8, unk27E0, unk27E8, unk27F0, unk27F8;
    uint64_t unk2800, unk2808, unk2810, unk2818, unk2820, unk2828, unk2830, unk2838;
    uint64_t unk2840, unk2848, unk2850, unk2858, unk2860, unk2868, unk2870, unk2878;
    uint64_t unk2880, unk2888, unk2890, unk2898, unk28A0, unk28A8, unk28B0, unk28B8;
    uint64_t unk28C0, unk28C8, unk28D0, unk28D8, unk28E0, unk28E8, unk28F0, unk28F8;
    uint64_t unk2900, unk2908, unk2910, unk2918, unk2920, unk2928, unk2930, unk2938;
    uint64_t unk2940, unk2948, unk2950, unk2958, unk2960, unk2968, unk2970, unk2978;
    uint64_t unk2980, unk2988, unk2990, unk2998, unk29A0, unk29A8, unk29B0, unk29B8;
    uint64_t unk29C0, unk29C8, unk29D0, unk29D8, unk29E0, unk29E8, unk29F0, unk29F8;
    uint64_t unk2A00, unk2A08, unk2A10, unk2A18, unk2A20, unk2A28, unk2A30, unk2A38;
    uint64_t unk2A40, unk2A48, unk2A50, unk2A58, unk2A60, unk2A68, unk2A70, unk2A78;
    uint64_t unk2A80, unk2A88, unk2A90, unk2A98, unk2AA0, unk2AA8, unk2AB0, unk2AB8;
    uint64_t unk2AC0, unk2AC8, unk2AD0, unk2AD8, unk2AE0, unk2AE8, unk2AF0, unk2AF8;
    uint64_t unk2B00, unk2B08, unk2B10, unk2B18, unk2B20, unk2B28, unk2B30, unk2B38;
    uint64_t unk2B40, unk2B48, unk2B50, unk2B58, unk2B60, unk2B68, unk2B70, unk2B78;
    uint64_t unk2B80, unk2B88, unk2B90, unk2B98, unk2BA0, unk2BA8, unk2BB0, unk2BB8;
    uint64_t unk2BC0, unk2BC8, unk2BD0, unk2BD8, unk2BE0, unk2BE8, unk2BF0, unk2BF8;
    uint64_t unk2C00, unk2C08, unk2C10, unk2C18, unk2C20, unk2C28, unk2C30, unk2C38;
    uint64_t unk2C40, unk2C48, unk2C50, unk2C58, unk2C60, unk2C68, unk2C70, unk2C78;
    uint64_t unk2C80, unk2C88, unk2C90, unk2C98, unk2CA0, unk2CA8, unk2CB0, unk2CB8;
    uint64_t unk2CC0, unk2CC8, unk2CD0, unk2CD8, unk2CE0, unk2CE8, unk2CF0, unk2CF8;
    uint64_t unk2D00, unk2D08, unk2D10, unk2D18, unk2D20, unk2D28, unk2D30, unk2D38;
    uint64_t unk2D40, unk2D48, unk2D50, unk2D58, unk2D60, unk2D68, unk2D70, unk2D78;
    uint64_t unk2D80, unk2D88, unk2D90, unk2D98, unk2DA0, unk2DA8, unk2DB0, unk2DB8;
    uint64_t unk2DC0, unk2DC8, unk2DD0, unk2DD8, unk2DE0, unk2DE8, unk2DF0, unk2DF8;
    uint64_t unk2E00, unk2E08, unk2E10, unk2E18, unk2E20, unk2E28, unk2E30, unk2E38;
    uint64_t unk2E40, unk2E48, unk2E50, unk2E58, unk2E60, unk2E68, unk2E70, unk2E78;
    uint64_t unk2E80, unk2E88, unk2E90, unk2E98, unk2EA0, unk2EA8, unk2EB0, unk2EB8;
    uint64_t unk2EC0, unk2EC8, unk2ED0, unk2ED8, unk2EE0, unk2EE8, unk2EF0, unk2EF8;
    uint64_t unk2F00, unk2F08, unk2F10, unk2F18, unk2F20, unk2F28, unk2F30, unk2F38;
    uint64_t unk2F40, unk2F48, unk2F50, unk2F58, unk2F60, unk2F68, unk2F70, unk2F78;
    uint32_t movieFlags;
};

namespace AS3 {

class MovieRoot
{
public:
    uint64_t unk00, unk08;
    MovieImpl* pMovieImpl;
};

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8;
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class Stage
{
public:
    void autoOrientsGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "autoOrients" (property getter of the ActionScript class flash.display.Stage)
void Stage::autoOrientsGet(bool& result)
{
    result = pTraits->pVM->pMovieRoot->pMovieImpl->AutoOrients();
}

}
}
}
}
}
}   // namespace f4m_142257200

// @f4 0x142257350
namespace f4m_142257350 {
// src: PC_PDB_2019 0x142257350 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base class, Ptr's member and operator->)
namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            // src: PC_PDB_2019 0x1421e84a0
            void SetDirtyFlag();
            // src: PC_PDB_2019 0x1421e71b0
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class DrawingContext
        {
        public:
            // src: PC_PDB_2019 0x142265e10
            void BeginSolidFill(unsigned int);
            // src: PC_PDB_2019 0x1422658b0
            bool AcquirePath(bool);
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::DrawingContext>
    {
    public:
        GFx::DrawingContext* operator->() const { return pObject; }

        GFx::DrawingContext* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl_display
                {
                    class Graphics
                    {
                    public:
                        void beginFill(const Value& result, unsigned long color, double alpha);

                        uint8_t unknown000[0x40];
                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::beginFill(const Value& result, unsigned long color, double alpha)
                    {
                        pDispObj->SetDirtyFlag();
                        pDispObj->InvalidateHitResult();
                        pDrawing->AcquirePath(true);
                        pDrawing->BeginSolidFill(((unsigned int)(alpha * 255.0) << 24) | color);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142257350

// @f4 0x1422573b0
namespace f4m_1422573b0 {
extern void FUN_14224f7a0(uint64_t, uint32_t, uint64_t, uint64_t);
extern void FUN_142265dd0(uint64_t);
extern uint64_t FUN_1422665e0(uint64_t);

void FUN_1422573b0(int64_t argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)
{
  uint64_t value1;

  value1 = FUN_1422665e0((uint64_t)(*(uint64_t *)(argument1 + 0x40)));
  FUN_14224f7a0((uint64_t)(argument1), (uint32_t)(argument3), (uint64_t)(argument4), (uint64_t)(value1));
  FUN_142265dd0((uint64_t)(*(uint64_t *)(argument1 + 0x40)));
  return;
}
}   // namespace f4m_1422573b0

// @f4 0x142257400
namespace f4m_142257400 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142257420(void*, Object*);

void* FUN_142257400(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142257420(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142257400

// @f4 0x142257420
namespace f4m_142257420 {
struct BitmapData
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint32_t RefCount;
};

struct SPtr
{
    BitmapData* pObject;
};

struct DisplayObject
{
    uint64_t base0;
    uint64_t base8;
    uint64_t base10;
    uint64_t base18;
    uint64_t base20;
    uint64_t base28;
    uint64_t base30;
    uint64_t base38;
    uint64_t base40;
    uint64_t base48;
    uint64_t base50;
    uint64_t base58;
    uint64_t base60;
    uint64_t base68;
};

void FUN_1420c6790(BitmapData*);

struct Bitmap
{
    DisplayObject base;
    SPtr pBitmapData;

    void FUN_142257420(SPtr& result);
};

void Bitmap::FUN_142257420(SPtr& result)
{
    SPtr* source = &pBitmapData;
    if (source == &result)
        return;

    BitmapData* sourceObject = source->pObject;
    if (sourceObject != 0)
        sourceObject->RefCount = (sourceObject->RefCount + 1) & 0x8fbfffffu;

    BitmapData* resultObject = result.pObject;
    if (resultObject != 0)
    {
        if (((uintptr_t)resultObject & 1) != 0)
            result.pObject = (BitmapData*)((uintptr_t)resultObject - 1);
        else if ((resultObject->RefCount & 0x3fffffu) != 0)
        {
            resultObject->RefCount = resultObject->RefCount - 1;
            FUN_1420c6790(resultObject);
        }
    }

    result.pObject = source->pObject;
}
}   // namespace f4m_142257420

// @f4 0x1422574a0
namespace f4m_1422574a0 {
struct SubObject_1422574a0 {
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
    void* unk60;
    uint64_t unk68;
    void* unk70;
};

void FUN_1420d1750(void* target, void* arg);
void FUN_1420d2160(void* a, void* b);
void FUN_1420c45c0(void* p);

void FUN_1422574a0(SubObject_1422574a0* obj, void* unused, void* arg)
{
    FUN_1420d1750((char*)obj + 0x70, arg);

    void* p60 = obj->unk60;
    if (p60) {
        void* p70 = obj->unk70;
        if (p70)
            p70 = *(void**)((char*)p70 + 0x50);
        FUN_1420d2160(p60, p70);
    }

    void* p60b = obj->unk60;
    if (p60b)
        FUN_1420c45c0(p60b);
}
}   // namespace f4m_1422574a0

// @f4 0x1422574f0
namespace f4m_1422574f0 {
namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef int              SInt32;

namespace GFx
{

struct ASStringNode;
class ASStringManager;

// One buffer of the interned string table: the node's own bookkeeping comes
// first, its reference count sits at 0x18.
struct ASStringNode
{
    char   Pad00[0x18];
    SInt32 RefCount;        // 18

    void ReleaseNode();
};

// The interned string table: hands out the node that holds a constant string's
// bytes, and keeps a reference on it.
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt size, unsigned long flags);
};

class ASStringNodeHolder
{
public:
    ASStringNode* pNode;    // 00
};

// A counted string: the node it points at is released once its last user lets go.
class ASConstString : public ASStringNodeHolder
{
};

class ASString : public ASConstString
{
public:
    // Points str at the node of the constant bytes: the table's reference and the
    // string's own are taken before the previous node is let go.
    __forceinline static void SetConstString(ASString& str, ASStringManager* pmgr,
                                             const char* text, UPInt size)
    {
        ASStringNode* pnode = pmgr->CreateConstStringNode(text, size, 0);
        pnode->RefCount += 2;
        ASStringNode* pold = str.pNode;
        if (--pold->RefCount == 0)
            pold->ReleaseNode();
        str.pNode = pnode;
        if (--pnode->RefCount == 0)
            pnode->ReleaseNode();
    }
};

template<class T>
class Ptr
{
public:
    T* pObject;             // 00

    T* operator->() const { return pObject; }
};

// The display object a movie character draws: the virtual table is the one the
// AS side reads the mode through.
class DisplayObject
{
public:
    enum BlendModeType
    {
        Blend_None = 0,
        Blend_Normal,
        Blend_Layer,
        Blend_Multiply,
        Blend_Screen,
        Blend_Lighten,
        Blend_Darken,
        Blend_Difference,
        Blend_Add,
        Blend_Subtract,
        Blend_Invert,
        Blend_Alpha,
        Blend_Erase,
        Blend_Overlay,
        Blend_HardLight
    };

    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70();

    virtual BlendModeType GetBlendMode() const;     // 78
};

namespace AS3
{

class VM;

// The AS3 string manager of a movie: the interned string table hangs off it.
class StringManager
{
public:
    ASStringManager* GetASStringManager() const { return pASStringManager; }

    char             Pad00[0x208];
    ASStringManager* pASStringManager;      // 208
};

// The AS3 virtual machine: keeps the string manager the movie was made with.
class VM
{
public:
    char            Pad00[0x10];
    StringManager&  StringManagerRef;       // 10
};

// The AS3 runtime of one movie: owns the VM.
class ASVM
{
public:
    char Pad00[0x80];
    VM*  pVM;                               // 80
};

namespace Instances
{
namespace fl_events
{

// Base of every AS3 object that can dispatch an event: the movie's runtime comes
// first, then the class traits.
class EventDispatcher
{
public:
    char  Pad00[0x28];
    ASVM* pASVM;                            // 28
    char  Pad30[0x28];
};

} // namespace fl_events

namespace fl_display
{

class DisplayObject : public fl_events::EventDispatcher
{
public:
    char                     Pad58[0x08];   // pLoaderInfo
    Ptr<GFx::DisplayObject>  pDispObj;      // 60
    char                     Pad68[0x08];   // pReleaseProxy

    // The string manager of the movie this object lives in.
    ASStringManager* GetStringManager() const
    {
        return pASVM->pVM->StringManagerRef.GetASStringManager();
    }

    void blendModeGet(ASString& result);
};

// src: PC_PDB_2019 0x1422574f0
// The blend mode of the character as the AS3 name of that mode. A mode outside the
// enumerated set leaves the result untouched.
void DisplayObject::blendModeGet(ASString& result)
{
    const char* text;
    UPInt       size;

    switch (pDispObj->GetBlendMode())
    {
    case GFx::DisplayObject::Blend_None:
    case GFx::DisplayObject::Blend_Normal:
        size = 6;
        text = "normal";
        break;
    case GFx::DisplayObject::Blend_Layer:
        size = 5;
        text = "layer";
        break;
    case GFx::DisplayObject::Blend_Multiply:
        size = 8;
        text = "multiply";
        break;
    case GFx::DisplayObject::Blend_Screen:
        size = 6;
        text = "screen";
        break;
    case GFx::DisplayObject::Blend_Lighten:
        size = 7;
        text = "lighten";
        break;
    case GFx::DisplayObject::Blend_Darken:
        size = 6;
        text = "darken";
        break;
    case GFx::DisplayObject::Blend_Difference:
        size = 10;
        text = "difference";
        break;
    case GFx::DisplayObject::Blend_Add:
        size = 3;
        text = "add";
        break;
    case GFx::DisplayObject::Blend_Subtract:
        size = 8;
        text = "subtract";
        break;
    case GFx::DisplayObject::Blend_Invert:
        size = 6;
        text = "invert";
        break;
    case GFx::DisplayObject::Blend_Alpha:
        size = 5;
        text = "alpha";
        break;
    case GFx::DisplayObject::Blend_Erase:
        size = 5;
        text = "erase";
        break;
    case GFx::DisplayObject::Blend_Overlay:
        size = 7;
        text = "overlay";
        break;
    case GFx::DisplayObject::Blend_HardLight:
        size = 9;
        text = "hardlight";
        break;
    default:
        return;
    }

    ASString::SetConstString(result, GetStringManager(), text, size);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422574f0

// @f4 0x1422576a0
namespace f4m_1422576a0 {
struct Table_1422576a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void (*unk80)(void* inner, int value);
};

struct Inner_1422576a0
{
    Table_1422576a0* table;
};

struct Owner_1422576a0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    Inner_1422576a0* inner;
};

uint32_t FUN_142251800(void* arg);

void FUN_1422576a0(Owner_1422576a0* owner, void* arg1, void* arg2)
{
    Inner_1422576a0* inner = owner->inner;
    Table_1422576a0* table = inner->table;

    uint32_t value = FUN_142251800(arg2);
    table->unk80(inner, (int)value);
}
}   // namespace f4m_1422576a0

// @f4 0x1422576e0
namespace f4m_1422576e0 {
namespace Scaleform {
namespace GFx {

// The ActionScript part of a sprite, stored behind the object on the stage.
class AvmSprite
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t buttonFlags;
};

// The object on the stage that belongs to the ActionScript object.
class DisplayObject
{
public:
    const AvmSprite* GetSprite() const { return reinterpret_cast<const AvmSprite*>(reinterpret_cast<const uint32_t*>(this) + avmObjectOffset); }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint32_t unk68;
    uint8_t unk6C;
    uint8_t avmObjectOffset;
};

namespace AS3 {

namespace Instances {
namespace fl_display {

class Sprite
{
public:
    void buttonModeGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObject* pDispObj;
};

// src: STRING "buttonMode" (property getter of the ActionScript class flash.display.Sprite)
void Sprite::buttonModeGet(bool& result)
{
    if (!pDispObj)
    {
        result = false;
        return;
    }
    result = (pDispObj->GetSprite()->buttonFlags & 1) != 0;
}

}
}
}
}
}
}   // namespace f4m_1422576e0

// @f4 0x142257700
namespace f4m_142257700 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142257700;
struct Object2_142257700;
struct Object3_142257700;

struct Object_142257700
{
    uint8_t pad0[0x60];
    Object2_142257700* m60; // +0x60
};

struct Object2_142257700
{
    uint8_t pad0[0x6d];
    unsigned char m6d; // +0x6d
};

struct Object3_142257700
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};


void* FUN_142257700(Object_142257700* apArg1, void* apArg2, unsigned char apArg3)
{
    Object3_142257700* value;
    if (apArg1->m60 == 0)
    {
        value = 0;
    }
    else
    {
        value = (Object3_142257700*)((uint8_t*)apArg1->m60 + ((unsigned __int64)(unsigned int)apArg1->m60->m6d) * 4);
    }
    if (apArg3 != 0)
    {
        value->m68 |= 1;
        return value;
    }
    value->m68 &= -2;
    return value;
}
}   // namespace f4m_142257700

// @f4 0x142257730
namespace f4m_142257730 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_utils { class ByteArray; } } 

struct StringConst { char d[8]; };
extern StringConst DAT_142edd6e0;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class LoaderInfo {
public:
    SPtr<fl_utils::ByteArray> bytesGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_utils::ByteArray> LoaderInfo::bytesGet()
{
    SPtr<fl_utils::ByteArray> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &DAT_142edd6e0);
    return result;
}

}}

}}}
}   // namespace f4m_142257730

// @f4 0x142257770
namespace f4m_142257770 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_utils { class ByteArray; }
namespace fl_display {

class LoaderInfo
{
public:
    void bytesGet(SPtr<fl_utils::ByteArray>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::bytesGet() is not implemented"
void LoaderInfo::bytesGet(SPtr<fl_utils::ByteArray>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::bytesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142257770

// @f4 0x1422577a0
namespace f4m_1422577a0 {
struct SubObject_1422577a0
{
    uint8_t unk00[0xf4];
    uint32_t value;                  
};

struct Object_1422577a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual Object_1422577a0* unk210();

    uint8_t field08[0x30];
    SubObject_1422577a0* sub;       
};

struct Source_1422577a0
{
    uint8_t unk00[0x58];
    uint32_t value;                 
};

void *FUN_1420a3c00(void *arg);

void FUN_1422577a0(void *arg, uint32_t *out)
{
    if (FUN_1420a3c00(arg) != 0)
    {
        Object_1422577a0 *obj = (Object_1422577a0 *)FUN_1420a3c00(arg);
        Object_1422577a0 *result = obj->unk210();
        *out = result->sub->value;
    }
    else
    {
        *out = ((Source_1422577a0 *)arg)->value;
    }
}
}   // namespace f4m_1422577a0

// @f4 0x142257800
namespace f4m_142257800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual Object2* vf66();
};

struct Object2
{
    uint8_t pad0[0x38];
    Object3* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    Object5* m40; // +0x40
};

struct Object5
{
    uint8_t pad0[0x50];
    int m50; // +0x50
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x5c];
    int m5c; // +0x5c
};

Object* FUN_1420a3c00(void*);

void FUN_142257800(Object7* apArg1, Object6* apArg2)
{
    Object* result = (Object*)FUN_1420a3c00(apArg1);
    if (result != 0)
    {
        Object* result2 = (Object*)FUN_1420a3c00(apArg1);
        Object2* result3 = (Object2*)result2->vf66();
        apArg2->m0 = result3->m38->m18->m40->m50;
        return;
    }
    apArg2->m0 = apArg1->m5c;
}
}   // namespace f4m_142257800

// @f4 0x142257860
namespace f4m_142257860 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void* unknown1c8();
};

struct DisplayObject
{
    uint8_t unknown000[0x60];
    SubObject* unknown060;
};

void FUN_142257860(DisplayObject* object, bool& result)
{
    result = object->unknown060->unknown1c8() != nullptr;
}
}   // namespace f4m_142257860

// @f4 0x142257890
namespace f4m_142257890 {
namespace Scaleform {
namespace GFx {

// The object on the stage that belongs to the ActionScript object.
class DisplayObjectBase
{
public:
    virtual void unkSlot00(); virtual void unkSlot01(); virtual void unkSlot02(); virtual void unkSlot03();
    virtual void unkSlot04(); virtual void unkSlot05(); virtual void unkSlot06(); virtual void unkSlot07();
    virtual void unkSlot08(); virtual void unkSlot09(); virtual void unkSlot0A(); virtual void unkSlot0B();
    virtual void unkSlot0C(); virtual void unkSlot0D(); virtual void unkSlot0E(); virtual void unkSlot0F();
    virtual void unkSlot10(); virtual void unkSlot11(); virtual void unkSlot12(); virtual void unkSlot13();
    virtual void unkSlot14(); virtual void unkSlot15(); virtual void unkSlot16(); virtual void unkSlot17();
    virtual void unkSlot18(); virtual void unkSlot19(); virtual void unkSlot1A(); virtual void unkSlot1B();
    virtual void unkSlot1C(); virtual void unkSlot1D(); virtual void unkSlot1E(); virtual void unkSlot1F();
    virtual void unkSlot20(); virtual void unkSlot21(); virtual void unkSlot22(); virtual void unkSlot23();
    virtual void unkSlot24(); virtual void unkSlot25(); virtual void unkSlot26(); virtual void unkSlot27();
    virtual void unkSlot28(); virtual void unkSlot29(); virtual void unkSlot2A(); virtual void unkSlot2B();
    virtual void unkSlot2C(); virtual void unkSlot2D(); virtual void unkSlot2E(); virtual void unkSlot2F();
    virtual void unkSlot30(); virtual void unkSlot31(); virtual void unkSlot32(); virtual void unkSlot33();
    virtual void unkSlot34(); virtual void unkSlot35(); virtual void unkSlot36();
    virtual void SetCacheAsBitmap(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void cacheAsBitmapSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObjectBase* pDispObj;
};

// src: STRING "cacheAsBitmap" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::cacheAsBitmapSet(const Value&, bool value)
{
    pDispObj->SetCacheAsBitmap(value);
}

}
}
}
}
}
}   // namespace f4m_142257890

// @f4 0x1422578b0
namespace f4m_1422578b0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void childAllowsParentGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childAllowsParentGet() is not implemented"
void LoaderInfo::childAllowsParentGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childAllowsParentGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422578b0

// @f4 0x1422578e0
namespace f4m_1422578e0 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_display {

class LoaderInfo
{
public:
    void childSandboxBridgeGet(SPtr<fl::Object>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childSandboxBridgeGet() is not implemented"
void LoaderInfo::childSandboxBridgeGet(SPtr<fl::Object>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childSandboxBridgeGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1422578e0

// @f4 0x142257910
namespace f4m_142257910 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_display {

class LoaderInfo
{
public:
    void childSandboxBridgeSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method LoaderInfo::childSandboxBridgeSet() is not implemented"
void LoaderInfo::childSandboxBridgeSet(const Value&, const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method LoaderInfo::childSandboxBridgeSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142257910

// @f4 0x142257940
namespace f4m_142257940 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    void* m48; // +0x48
};

void FUN_1421e71b0(void*);
void FUN_1421e84a0(void*);
void FUN_142266080(void*);

void FUN_142257940(Object* apArg1)
{
    FUN_142266080(apArg1->m40);
    FUN_1421e71b0(apArg1->m48);
    FUN_1421e84a0(apArg1->m48);
}
}   // namespace f4m_142257940

// @f4 0x142257970
namespace f4m_142257970 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142257990(void*, Object*);

void* FUN_142257970(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142257990(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142257970

// @f4 0x142257990
namespace f4m_142257990 {
// src: PC_PDB_2019 0x142257990 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142edb450[];
uint8_t* FUN_142080150(uint8_t*);
void FUN_1420c6790(uint8_t*);
void FUN_142166f40(uint8_t*, uint8_t*);

void FUN_142257990(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    t0 = *(uint64_t*)(self + 0x28);
    r1 = FUN_142080150((uint8_t*)t0);
    if (((uint64_t)r1 != (uint64_t)0)) {
        FUN_142166f40(r1, (uint8_t*)t0);
        *(uint64_t*)(r1) = (uint64_t)DAT_142edb450;
        *(uint64_t*)(r1 + 0x40) = (uint64_t)0;
        *(uint64_t*)(r1 + 0x48) = (uint64_t)0;
        *(uint64_t*)(r1 + 0x50) = (uint64_t)0;
        *(uint64_t*)(r1 + 0x58) = (uint64_t)0;
        ((uint8_t*)(r1 + 0x60))[0] = (uint8_t)0x1;
        *(uint32_t*)(r1 + 0x64) = 0;
        v0 = 0;
        v1 = r1;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t2 = *(uint64_t*)(a1);
    if (((uint64_t)v1 != t2)) {
        if ((t2 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t2 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(a1) = (t2 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) - 1);
                    FUN_1420c6790((uint8_t*)t2);
                }
            }
        }
        *(uint64_t*)(a1) = (uint64_t)v1;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x58) = *(uint32_t*)(self + 0x58);
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x5c) = *(uint32_t*)(self + 0x5c);
    *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x60) = (uint8_t)*(uint8_t*)(self + 0x60);
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x64) = *(uint32_t*)(self + 0x64);
}
}   // namespace f4m_142257990

// @f4 0x142257a60
namespace f4m_142257a60 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142257a60;
struct Object2_142257a60;
struct Object3_142257a60;

struct Object_142257a60
{
    uint8_t pad0[0x28];
    Object2_142257a60* m28; // +0x28
};

struct Object2_142257a60
{
    uint8_t pad0[0x80];
    Object3_142257a60* m80; // +0x80
};

struct Object3_142257a60
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void FUN_1420da0c0(void*, Object_142257a60*, int, int);

void FUN_142257a60(Object_142257a60* apArg1)
{
    FUN_1420da0c0(apArg1->m28->m80->m2d0, apArg1, 0, 0);
}
}   // namespace f4m_142257a60

// @f4 0x142257e00
namespace f4m_142257e00 {
struct ContextHolder_142257e00
{
    uint8_t unk00[0x80];                  
    void* unk80;                          
};

struct Manager_142257e00
{
    uint8_t unk00[0x28];                  
    ContextHolder_142257e00* holder;      
    uint8_t unk30[0x30];                  
    void* unk60;                          
};

struct Source_142257e00
{
    uint8_t unk00[0x60];                  
    void* unk60;                          
};

struct RefCounted_142257e00
{
    uint8_t unk00[0x18];                  
    int32_t refCount;                     
};

struct Local_142257e00
{
    uint8_t unk00[8];                     
    RefCounted_142257e00* refCounted;     
};

void* FUN_14205fb80(Local_142257e00* local, int id, void* context);
void FUN_1420d8800(void* context, void* data);
void FUN_1421aca00(RefCounted_142257e00* ref);
bool FUN_142208dc0(void* a, void* b);

void FUN_142257e00(Manager_142257e00* manager, bool* result, Source_142257e00* source)
{
    if (source == 0)
    {
        Local_142257e00 local;
        void* context = manager->holder->unk80;
        void* data = FUN_14205fb80(&local, 0x7d7, context);
        FUN_1420d8800(context, data);
        RefCounted_142257e00* ref = local.refCounted;
        if (--ref->refCount == 0)
            FUN_1421aca00(ref);
    }
    else
    {
        *result = FUN_142208dc0(manager->unk60, source->unk60);
    }
}
}   // namespace f4m_142257e00

// @f4 0x142257e60
namespace f4m_142257e60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x60];
    Object3* m60; // +0x60
};

struct Object3
{
    uint8_t pad0[0xe0];
    unsigned int me0; // +0xe0
};

void FUN_14225c390(Object2*, Object*, int);

Object* FUN_142257e60(Object2* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    if (apArg1->m60->me0 > 0)
    {
        FUN_14225c390(apArg1, apArg2, 0);
    }
    return apArg2;
}
}   // namespace f4m_142257e60

// @f4 0x142257e90
namespace f4m_142257e90 {
// src: PC_PDB_2019 0x142257e90

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned int N>
class RefCountBaseGC {
    unsigned char pad_[0x20];
    unsigned int refCount_;
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_display {

class DisplayObject;
class DisplayObjectContainer;
class Loader;

} // namespace fl_display
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;

    ~SPtr() {
        T* p = pObject;
        if (!p)
            return;
        if ((uintptr_t)p & 1) {
            pObject = (T*)((unsigned char*)p - 1);
            return;
        }
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }

    void Clear() {
        if (pObject) {
            this->~SPtr();
            pObject = 0;
        }
    }
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {
};

struct CharObj {
    char pad_[0xe0];
    unsigned int numChildren;
};

class DisplayObjectContainer {
public:
    char pad_[0x60];
    CharObj* pDispObj;

    void getChildAt(SPtr<DisplayObject>& result, long index);
};

class Loader : public DisplayObjectContainer {
public:
    void contentGet(SPtr<DisplayObject>& result);
};

void Loader::contentGet(SPtr<DisplayObject>& result) {
    if (pDispObj->numChildren > 0) {
        getChildAt(result, 0);
    } else {
        result.Clear();
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142257e90

// @f4 0x142257f00
namespace f4m_142257f00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142257f20(void*, Object*);

void* FUN_142257f00(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142257f20(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142257f00

// @f4 0x142257f20
namespace f4m_142257f20 {
struct RefCounted_142257f20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;  
};

struct Holder_142257f20
{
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
    RefCounted_142257f20* ptr;  
};

void FUN_1420c6790(RefCounted_142257f20* object);

void FUN_142257f20(Holder_142257f20* holder, RefCounted_142257f20** target)
{
    RefCounted_142257f20* const* slot = &holder->ptr;
    if (slot == target)
        return;

    RefCounted_142257f20* old = holder->ptr;
    if (old != 0)
        old->flags = (old->flags + 1) & 0x8fbfffff;

    RefCounted_142257f20* incoming = *target;
    if (incoming != 0)
    {
        if ((uintptr_t)incoming & 1)
        {
            *target = (RefCounted_142257f20*)((uintptr_t)incoming - 1);
        }
        else if ((incoming->flags & 0x3fffff) != 0)
        {
            incoming->flags = incoming->flags - 1;
            FUN_1420c6790(incoming);
        }
    }

    *target = holder->ptr;
}
}   // namespace f4m_142257f20

// @f4 0x142257fa0
namespace f4m_142257fa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142257fc0(void*, Object*);

void* FUN_142257fa0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142257fc0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142257fa0

// @f4 0x142257fc0
namespace f4m_142257fc0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() throw()
    {
        RefCount++;
        RefCount &= 0x8fbfffff;
    }
private:
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    uint32_t RefCount;       // 0x20
};
typedef RefCountBaseGC<328> RefObject;

template <class T>
class SPtr
{
public:
    void Release() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((char*)p - 1);
            else
            {
                uint32_t bits = p->RefCount;
                if (bits & 0x3fffff)
                {
                    p->RefCount = bits - 1;
                    p->ReleaseInternal();
                }
            }
        }
    }
    SPtr& operator=(const SPtr& other) throw()
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};

namespace Instances { namespace fl_display {

class LoaderInfo : public RefObject
{
};

class DisplayObjectContainer
{
public:
    char pad[0x78];
};

class Loader : public DisplayObjectContainer
{
public:
    void contentLoaderInfoGet(SPtr<LoaderInfo>& result);
    SPtr<LoaderInfo> pContentLoaderInfo;    // 0x78
};

// src: PC_PDB_2019 0x142257fc0
void Loader::contentLoaderInfoGet(SPtr<LoaderInfo>& result)
{
    result = pContentLoaderInfo;
}

} }

}}}
}   // namespace f4m_142257fc0
