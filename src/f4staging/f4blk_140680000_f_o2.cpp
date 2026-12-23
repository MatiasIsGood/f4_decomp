// src/f4staging/f4blk_140680000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x14068f050
namespace f4m_14068f050 {
struct ID_14068f050
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Result_14068f050
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Object_14068f050
{
    uint8_t unk00[0x108];
    const char* name;
};

void FUN_141c95d10(Object_14068f050* buffer, const void* source);
ID_14068f050* FUN_141b6f0e0(ID_14068f050* id, const char* name);
void FUN_141c95d50(Object_14068f050* buffer);

void FUN_14068f050(void* unused, Result_14068f050* result, const uint8_t* source)
{
    if (*source == 0)
    {
        result->unk08 = 0;
        result->unk00 = 0;
        result->unk04 = 0;
        return;
    }

    Object_14068f050 buffer;
    FUN_141c95d10(&buffer, source);

    ID_14068f050 id;
    ID_14068f050* built = FUN_141b6f0e0(&id, buffer.name);

    result->unk08 = built->unk08;
    uint64_t combined = ((uint64_t)built->unk04 << 32) | built->unk00;
    result->unk00 = (uint32_t)combined;
    result->unk04 = (uint32_t)(combined >> 32);

    FUN_141c95d50(&buffer);
}
}   // namespace f4m_14068f050

// @f4 0x14068f0d0
namespace f4m_14068f0d0 {
struct BSResourceId
{
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
};

struct BSTextureDBNameContext
{
    uint8_t data[0x118];
};

extern "C" BSResourceId* FUN_141b6f0e0(BSResourceId* result, const char* name);
extern "C" BSTextureDBNameContext* FUN_141c95d10(BSTextureDBNameContext* context, const char* name);
extern "C" void FUN_141c95d50(BSTextureDBNameContext* context);

// src: PC_PDB_2019 0x14068f0d0
void FUN_14068f0d0(BSResourceId* arID, const char* apName)
{
    if (*apName == 0)
    {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(arID) + 4) = 0;
        arID->field0 = 0;
        return;
    }

    BSTextureDBNameContext context;
    BSTextureDBNameContext* nameContext = reinterpret_cast<BSTextureDBNameContext*>(reinterpret_cast<uint8_t*>(&context) + 0x10);
    FUN_141c95d10(nameContext, apName);
    BSResourceId* id = FUN_141b6f0e0(reinterpret_cast<BSResourceId*>(reinterpret_cast<uint8_t*>(&context)), *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(&context) + 0x118));
    arID->field8 = id->field8;
    uint64_t value = static_cast<uint64_t>(id->field4) << 0x20;
    value |= static_cast<uint64_t>(id->field0);
    arID->field0 = static_cast<uint32_t>(value);
    arID->field4 = static_cast<uint32_t>(value >> 0x20);
    FUN_141c95d50(nameContext);
}
}   // namespace f4m_14068f0d0

// @f4 0x14068f1b0
namespace f4m_14068f1b0 {
int FUN_1402a4560(int);
__int64 FUN_1404c3690(__int64);
__int64 FUN_1405b4270(__int64, __int64, int);
float FUN_1405b4470(__int64, int);
__int64 FUN_140604140(__int64, int, __int64);
void FUN_14068ede0(__int64);
void FUN_14068eec0(__int64);
__int64 FUN_141b41fe0(__int64);
__int64 FUN_141b6f0e0(__int64, __int64);
void FUN_141c95d10(__int64, __int64);
void FUN_141c95d50(__int64);
unsigned char FUN_141c97350(__int64);
unsigned char FUN_1427bcf70(__int64, int, __int64);

int FUN_14068f1b0(__int64 a0, __int64 a1)
{
    struct { __int64 q[38]; } lframe;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1016;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1033;
    __int64 v1042;
    unsigned int v1043;
    unsigned int v1048;
    __int64 v1057;
    __int64 v1062;
    __int64 v1071;
    __int64 v1072;
    __int64 v1086;
    __int64 v1087;
    __int64 v1092;
    __int64 v1101;
    __int64 v1102;
    __int64 v1116;
    __int64 v1117;
    __int64 v1122;
    unsigned int v1131;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    __int64 v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v1151;
    unsigned char v1156;
    __int64 v1166;
    unsigned int v1167;
    __int64 v1168;
    __int64 v1169;
    __int64 v1170;
    __int64 v1171;
    __int64 v1172;
    __int64 v1173;
    __int64 v1174;
    __int64 v1175;
    __int64 v1176;
    unsigned int v1177;
    __int64 v1178;
    float v1186;
    __int64 v1192;
    __int64 v1193;
    __int64 v1194;
    __int64 v1195;
    __int64 v1196;
    unsigned int v1197;
    __int64 v1198;
    unsigned char v1203;
    __int64 v1212;
    unsigned char v1217;
    __int64 v1226;
    __int64 v1227;
    __int64 v1228;
    __int64 v1229;
    __int64 v1230;
    __int64 v1231;
    __int64 v1232;
    __int64 v1233;
    unsigned int v1234;
    __int64 v1235;
    __int64 v1236;
    __int64 v1237;
    __int64 v1238;
    __int64 v1239;
    __int64 v1240;
    __int64 v1241;
    unsigned int v1242;
    __int64 v1243;
    unsigned char v1248;
    __int64 v1257;
    unsigned char v1262;
    __int64 v1271;
    __int64 v1272;
    __int64 v1273;
    __int64 v1274;
    unsigned int v1275;
    __int64 v1276;
    __int64 v1277;
    __int64 v1278;
    __int64 v1279;
    __int64 v1280;
    __int64 v1281;
    __int64 v1282;
    unsigned int v1283;
    __int64 v1284;
    unsigned char v1289;
    __int64 v1298;
    unsigned char v1303;
    __int64 v1312;
    __int64 v1313;
    __int64 v1314;
    __int64 v1315;
    __int64 v1316;
    unsigned int v1317;
    __int64 v1318;
    __int64 v1319;
    __int64 v1320;
    __int64 v1321;
    __int64 v1322;
    __int64 v1323;
    __int64 v1337;
    unsigned int v1339;
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a1));
    v1016 = (__int64)FUN_1405b4270((__int64)(v1009), (__int64)((__int64)(a1)), (int)((int)(v1010)));
    v1025 = (__int64)(v1016);
    if (v1016 == (__int64)0) goto L14068f46e;
    v1026 = (__int64)(*(__int64*)((char*)(v1008)));
    v1027 = (unsigned int)(*(unsigned short*)((char*)(v1011) + 56));
    v1028 = (__int64)(*(__int64*)((char*)(v1026) + 440));
    v1033 = (__int64)FUN_140604140((__int64)(v1028), (int)((int)(v1027)), (__int64)(v1026));
    v1042 = (__int64)(v1033);
    if (v1033 == (__int64)0) goto L14068f46e;
    v1043 = (unsigned int)(*(int*)((char*)(v1033) + 24));
    v1048 = (int)FUN_1402a4560((int)((int)(v1043)));
    if (v1048 != (unsigned int)0) goto L14068f46e;
    v1057 = (__int64)(*(__int64*)((char*)(v1025) + 16));
    if (v1057 == (__int64)0) goto L14068f46e;
    v1062 = (__int64)FUN_1404c3690((__int64)(v1057));
    v1071 = (__int64)(v1062);
    if (v1062 != (__int64)0) {
        v1072 = (__int64)(*(__int64*)((char*)(v1008) + 8));
        FUN_14068ede0((__int64)(v1072));
        v1086 = (unsigned int)((unsigned int)0);
        v1087 = (__int64)(v1042 + (__int64)32);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1086);
        *(int*)((char*)((__int64)&lframe) + 8) = (int)((unsigned int)(v1086));
        v1092 = (__int64)FUN_141b41fe0((__int64)(v1087));
        if ((unsigned char)*(unsigned char*)((char*)(v1092)) == (unsigned char)(v1086)) {
            *(__int64*)((char*)((__int64)&lframe) + 4) = (__int64)(v1086);
            *(int*)((char*)((__int64)&lframe)) = (int)((unsigned int)(v1086));
        } else {
            v1101 = (__int64)((__int64)&lframe + (__int64)32);
            v1102 = (__int64)(v1092);
            FUN_141c95d10((__int64)(v1101), (__int64)(v1102));
            v1116 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 296));
            v1117 = (__int64)((__int64)&lframe + (__int64)16);
            v1122 = (__int64)FUN_141b6f0e0((__int64)(v1117), (__int64)(v1116));
            v1131 = (unsigned int)(*(int*)((char*)(v1122) + 8));
            *(int*)((char*)((__int64)&lframe) + 8) = (int)(v1131);
            v1132 = (unsigned int)(*(int*)((char*)(v1122) + 4));
            v1133 = (unsigned int)(*(int*)((char*)(v1122)));
            v1134 = (__int64)(v1132 << (unsigned char)32);
            v1135 = (__int64)(v1134 | v1133);
            *(int*)((char*)((__int64)&lframe)) = (int)((unsigned int)(v1135));
            v1136 = (__int64)((unsigned __int64)(v1135) >> (unsigned char)32);
            *(int*)((char*)((__int64)&lframe) + 4) = (int)((unsigned int)(v1136));
            v1137 = (__int64)((__int64)&lframe + (__int64)32);
            FUN_141c95d50((__int64)(v1137));
        }
        v1151 = (__int64)((__int64)&lframe);
        v1156 = (unsigned char)FUN_141c97350((__int64)(v1151));
        if (v1156 != (unsigned char)0) {
            v1166 = (__int64)(*(__int64*)((char*)(v1008) + 24));
            v1167 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
            *(int*)((char*)(v1166) + 8) = (int)(v1167);
            v1168 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            v1169 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 4));
            v1170 = (__int64)(v1169 << (unsigned char)32);
            v1171 = (__int64)(v1170 | v1168);
            *(int*)((char*)(v1166)) = (int)((unsigned int)(v1171));
            v1172 = (__int64)((unsigned __int64)(v1171) >> (unsigned char)32);
            *(int*)((char*)(v1166) + 4) = (int)((unsigned int)(v1172));
            v1173 = (__int64)(*(__int64*)((char*)(v1008) + 40));
            v1174 = (unsigned int)(*(int*)((char*)(v1173)));
            v1175 = (__int64)(*(__int64*)((char*)(v1008) + 32));
            v1176 = (__int64)(*(__int64*)((char*)(v1175)));
            *(int*)((char*)(v1176) + (v1174)*4) |= (int)1;
            v1177 = (unsigned int)(*(int*)((char*)(v1025) + 28));
            v1178 = (__int64)(*(__int64*)((char*)(v1008)));
            v1186 = (float)FUN_1405b4470((__int64)(v1178), (int)((int)(v1177)));
            v1192 = (__int64)(*(__int64*)((char*)(v1008) + 40));
            v1193 = (__int64)((__int64)&lframe);
            v1194 = (unsigned int)(*(int*)((char*)(v1192)));
            v1195 = (__int64)(*(__int64*)((char*)(v1008) + 48));
            v1196 = (__int64)(*(__int64*)((char*)(v1195)));
            *(float*)((char*)(v1196) + (v1194)*4) = (float)(v1186);
            v1197 = (unsigned int)((unsigned int)0);
            v1198 = (__int64)(v1071);
            v1203 = (unsigned char)FUN_1427bcf70((__int64)(v1198), (int)((int)(v1197)), (__int64)(v1193));
            if (v1203 != (unsigned char)0) {
                v1212 = (__int64)((__int64)&lframe);
                v1217 = (unsigned char)FUN_141c97350((__int64)(v1212));
                if (v1217 != (unsigned char)0) {
                    v1226 = (__int64)(*(__int64*)((char*)(v1008) + 40));
                    v1227 = (unsigned int)(*(int*)((char*)(v1226)));
                    v1228 = (__int64)(*(__int64*)((char*)(v1008) + 32));
                    v1229 = (__int64)(*(__int64*)((char*)(v1228)));
                    *(int*)((char*)(v1229) + (v1227)*4) |= (int)2;
                    v1230 = (__int64)(*(__int64*)((char*)(v1008) + 40));
                    v1231 = (unsigned int)(*(int*)((char*)(v1230)));
                    v1232 = (__int64)(*(__int64*)((char*)(v1008) + 32));
                    v1233 = (__int64)(*(__int64*)((char*)(v1232)));
                    *(int*)((char*)(v1233) + (v1231)*4) |= (int)128;
                    v1234 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
                    v1235 = (__int64)(*(__int64*)((char*)(v1008) + 24));
                    *(int*)((char*)(v1235) + 20) = (int)(v1234);
                    v1236 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 4));
                    v1237 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
                    v1238 = (__int64)(v1236 << (unsigned char)32);
                    v1239 = (__int64)(v1238 | v1237);
                    *(int*)((char*)(v1235) + 12) = (int)((unsigned int)(v1239));
                    v1240 = (__int64)((unsigned __int64)(v1239) >> (unsigned char)32);
                    *(int*)((char*)(v1235) + 16) = (int)((unsigned int)(v1240));
                }
            }
            v1241 = (__int64)((__int64)&lframe);
            v1242 = (unsigned int)((int)1);
            v1243 = (__int64)(v1071);
            v1248 = (unsigned char)FUN_1427bcf70((__int64)(v1243), (int)((int)(v1242)), (__int64)(v1241));
            if (v1248 != (unsigned char)0) {
                v1257 = (__int64)((__int64)&lframe);
                v1262 = (unsigned char)FUN_141c97350((__int64)(v1257));
                if (v1262 != (unsigned char)0) {
                    v1271 = (__int64)(*(__int64*)((char*)(v1008) + 40));
                    v1272 = (unsigned int)(*(int*)((char*)(v1271)));
                    v1273 = (__int64)(*(__int64*)((char*)(v1008) + 32));
                    v1274 = (__int64)(*(__int64*)((char*)(v1273)));
                    *(int*)((char*)(v1274) + (v1272)*4) |= (int)4;
                    v1275 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
                    v1276 = (__int64)(*(__int64*)((char*)(v1008) + 24));
                    *(int*)((char*)(v1276) + 32) = (int)(v1275);
                    v1277 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 4));
                    v1278 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
                    v1279 = (__int64)(v1277 << (unsigned char)32);
                    v1280 = (__int64)(v1279 | v1278);
                    *(int*)((char*)(v1276) + 24) = (int)((unsigned int)(v1280));
                    v1281 = (__int64)((unsigned __int64)(v1280) >> (unsigned char)32);
                    *(int*)((char*)(v1276) + 28) = (int)((unsigned int)(v1281));
                }
            }
            v1282 = (__int64)((__int64)&lframe);
            v1283 = (unsigned int)((int)7);
            v1284 = (__int64)(v1071);
            v1289 = (unsigned char)FUN_1427bcf70((__int64)(v1284), (int)((int)(v1283)), (__int64)(v1282));
            if (v1289 != (unsigned char)0) {
                v1298 = (__int64)((__int64)&lframe);
                v1303 = (unsigned char)FUN_141c97350((__int64)(v1298));
                if (v1303 != (unsigned char)0) {
                    v1312 = (__int64)(*(__int64*)((char*)(v1008) + 40));
                    v1313 = (unsigned int)(*(int*)((char*)(v1312)));
                    v1314 = (__int64)(*(__int64*)((char*)(v1008) + 32));
                    v1315 = (__int64)(*(__int64*)((char*)(v1314)));
                    *(int*)((char*)(v1315) + (v1313)*4) |= (int)8;
                    v1316 = (__int64)(*(__int64*)((char*)(v1008) + 24));
                    v1317 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
                    *(int*)((char*)(v1316) + 44) = (int)(v1317);
                    v1318 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 4));
                    v1319 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
                    v1320 = (__int64)(v1318 << (unsigned char)32);
                    v1321 = (__int64)(v1320 | v1319);
                    *(int*)((char*)(v1316) + 36) = (int)((unsigned int)(v1321));
                    v1322 = (__int64)((unsigned __int64)(v1321) >> (unsigned char)32);
                    *(int*)((char*)(v1316) + 40) = (int)((unsigned int)(v1322));
                }
            }
            v1323 = (__int64)(*(__int64*)((char*)(v1008) + 56));
            FUN_14068eec0((__int64)(v1323));
            v1337 = (__int64)(*(__int64*)((char*)(v1008) + 40));
            *(int*)((char*)(v1337)) += (int)1;
        }
    }
    v1339 = (unsigned int)((int)1);
    L14068f45a:;
    return (int)((int)(v1339));
    L14068f46e:;
    v1339 = (unsigned int)((int)1);
    goto L14068f45a;
}
}   // namespace f4m_14068f1b0

// @f4 0x14068f480
namespace f4m_14068f480 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" int (*DAT_142c18038)(const char* a, const char* b);
extern "C" char DAT_142cebb30[];

extern "C" bool FUN_14068f480(void** self, void** other)
{
    bool result = (*self == *other);
    if (!result) {
        const char* name = static_cast<const char*>(FUN_141b41fe0(other));
        char buffer[0x100];
        FUN_1400431d0(buffer, 0x100, DAT_142cebb30, name);
        const char* selfName = static_cast<const char*>(FUN_141b41fe0(self));
        result = (DAT_142c18038(selfName, buffer) == 0);
    }
    return result;
}
}   // namespace f4m_14068f480

// @f4 0x14068f4f0
namespace f4m_14068f4f0 {
struct Object;
struct Arg;
struct Third;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    Object* object;
    Arg** arg;
    Third* third;
};

void FUN_1406929f0(Target* target, Pack* pack);

// Runs the worker on the target with the captured values.
void FUN_14068f4f0(Object* object, Arg* arg, Third* third, Target* target)
{
    Pack pack = { object, &arg, third };
    FUN_1406929f0(target, &pack);
}
}   // namespace f4m_14068f4f0

// @f4 0x14068f550
namespace f4m_14068f550 {
int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

class BSFixedString  // src: RTTI
{
public:
	const char* FUN_141b41fe0() const;  // c_str

	bool operator==(const BSFixedString& a_rhs) const { return data == a_rhs.data ? true : false; }

	const char* data;  // 00
};

struct ApplyParams
{
	void* first;   // 00
	void* second;  // 08
};

class SceneObject
{
public:
	void FUN_140692930(const ApplyParams& a_params);

	uint8_t       unk00[0x10];
	BSFixedString name;  // 10
};

inline bool NamesEqual(const char* a_lhs, const char* a_rhs)
{
	return _stricmp(a_lhs, a_rhs) == 0 ? true : false;
}

struct SkinNameVisitor
{
	uint32_t FUN_14068f550(SceneObject* a_object);

	const BSFixedString* name;    // 00
	void*                first;   // 08
	void*                second;  // 10
};

uint32_t SkinNameVisitor::FUN_14068f550(SceneObject* a_object)
{
	bool matched = a_object->name == *name;
	if (!matched) {
		char buffer[0x100];
		FormatTextBuffer(buffer, sizeof(buffer), "skin_%s", name->FUN_141b41fe0());
		matched = NamesEqual(a_object->name.FUN_141b41fe0(), buffer);
	}
	if (!matched)
		return 0;
	ApplyParams params;
	params.first = first;
	params.second = second;
	a_object->FUN_140692930(params);
	return 1;
}
}   // namespace f4m_14068f550

// @f4 0x14068f620
namespace f4m_14068f620 {
uint64_t FUN_141b41ed0(uint64_t, uint64_t, uint32_t, uint64_t);

uint32_t FUN_14068f620(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    *reinterpret_cast<uint32_t*>(value1) = static_cast<uint32_t>(static_cast<uint64_t>(value3) + 0x1);
    FUN_141b41ed0(value4 + (static_cast<uint64_t>(value3) * 8), (arg2 + 16), value3, value1);
    return 0;
}
}   // namespace f4m_14068f620

// @f4 0x14068f660
namespace f4m_14068f660 {
extern "C" void* DAT_145a01298;
extern "C" void FUN_141b97a60(void* self, void* arg);

struct Target_14068f660 {
    uint8_t unk00[0x2c];
    int32_t unk2c;
    uint8_t unk30;
};

struct Owner_14068f660 {
    uint8_t unk00[0x138];
    Target_14068f660* unk138;
};

extern "C" int32_t FUN_14068f660(void* arg, Owner_14068f660* self)
{
    Target_14068f660* target = self->unk138;
    if (target != nullptr && (target->unk30 & 2) > 0) {
        FUN_141b97a60(self, &DAT_145a01298);
        target->unk2c = 0x7FFFFFFF;
    }
    return 0;
}
}   // namespace f4m_14068f660

// @f4 0x14068f6a0
namespace f4m_14068f6a0 {
uint64_t FUN_141b97a60(uint64_t, uint64_t);

extern unsigned char DAT_145a01298[];

uint32_t FUN_14068f6a0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (value1 == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x30);
    if ((value2 & 2) <= 0) {
        return 0;
    }
    FUN_141b97a60(arg1, reinterpret_cast<uintptr_t>(DAT_145a01298));
    *reinterpret_cast<uint32_t*>(value1 + 0x2c) = 0x7fffffff;
    return 0;
}
}   // namespace f4m_14068f6a0

// @f4 0x14068f710
namespace f4m_14068f710 {
struct Captures_14068f710
{
    void* first;
    void* second;
    void** root;
};

struct Visitor_14068f710
{
    Visitor_14068f710(const void* a_name, void** a_first, void* a_second) :
        name(a_name), first(a_first), second(a_second)
    {}

    const void* name;
    void** first;
    void* second;
};

void FUN_1406929f0(void* a_root, const Visitor_14068f710& a_visitor);

int FUN_14068f710(const Captures_14068f710* a_captures, const void* a_name, void*)
{
    void* root = *a_captures->root;
    void* first = a_captures->first;
    FUN_1406929f0(root, Visitor_14068f710(a_name, &first, a_captures->second));
    return 1;
}
}   // namespace f4m_14068f710

// @f4 0x14068f780
namespace f4m_14068f780 {
extern BSFixedString DAT_145a01298;

class NiExtraData : public NiRefObject {
};

class NiIntegersExtraData : public NiExtraData {
public:
    NiIntegersExtraData(uint32_t count, const int32_t* values);
};

class NiObjectNET {
public:
    uint64_t unk00;
    uint64_t unk08;
    BSFixedString m_kName;

    bool AddExtraData(const BSFixedString& name, NiExtraData* extra);
    bool RemoveExtraData(const BSFixedString& name);
};

class BSShaderMaterial {
public:
    virtual uint32_t unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual uint32_t unk10() = 0;
    virtual uint32_t unk18() = 0;
    virtual uint32_t unk20() = 0;
    virtual uint32_t GetFeature() = 0;
    virtual uint32_t GetType() = 0;
};

class BSShaderProperty {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int32_t iFadeNode;
    uint64_t ulFlags;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSShaderMaterial* pMaterial;

    bool HasFlag(uint64_t flag) const { return (ulFlags & flag) > 0; }
};

class NiSkinInstance {
public:
    uint64_t unk00;
    uint64_t unk08;
    NiObjectNET** ppkBones;
    uint64_t unk18;
    uint32_t uiBoneCount;
};

class BSGeometry : public NiObjectNET {
public:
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    BSShaderProperty* pShaderProperty;
    NiSkinInstance* pSkinInstance;
};

const char* FUN_141b41fe0(const BSFixedString* name);
int BSsprintf(char* buffer, size_t size, const char* format, ...);
void* FUN_1400030d0(size_t size);
void* FUN_141bc4790(void* memory, uint32_t count, const int32_t* values);

static inline bool MatchBoneName(const BSFixedString& skinName, const BSFixedString& boneName)
{
    bool same = (boneName.pData == skinName.pData);
    if (!same) {
        char buffer[0x100];
        BSsprintf(buffer, 0x100, "skin_%s", FUN_141b41fe0(&skinName));
        same = _stricmp(FUN_141b41fe0(&boneName), buffer) == 0;
    }
    return same;
}

enum BSVisitControl {
    BSVisitControl_Continue = 0
};

struct BSFaceGenUtilsBoneIndexFunctor {
    uint32_t* pBoneNameCount;
    BSFixedString* pBoneNames;

    BSVisitControl operator()(BSGeometry* apGeometry) const;
};

// src: PC_PDB_2019 0x14068f780
BSVisitControl BSFaceGenUtilsBoneIndexFunctor::operator()(BSGeometry* apGeometry) const
{
    BSShaderMaterial* pRawMaterial = apGeometry->pShaderProperty ? apGeometry->pShaderProperty->pMaterial : 0;
    BSShaderProperty* pShaderProperty = apGeometry->pShaderProperty;
    BSShaderMaterial* pMaterial = (pRawMaterial && pRawMaterial->GetType() == 2) ? pRawMaterial : 0;

    if (pShaderProperty && pShaderProperty->HasFlag(2) && !pShaderProperty->HasFlag(0x40000) && pMaterial && pMaterial->GetFeature() != 6) {
        apGeometry->RemoveExtraData(DAT_145a01298);

        NiSkinInstance* pSkin = apGeometry->pSkinInstance;
        uint32_t uiBoneCount = pSkin->uiBoneCount;
        uint32_t uiMatched = 0;
        int32_t pindices[128];

        for (uint32_t i = 0; i < uiBoneCount; ++i) {
            for (uint32_t j = 0; j < *this->pBoneNameCount; ++j) {
                NiObjectNET* pBone = pSkin->ppkBones[i];
                if (!pBone)
                    continue;

                if (MatchBoneName(this->pBoneNames[j], pBone->m_kName))
                    pindices[uiMatched++] = (int32_t)i;
            }
        }

        if (uiMatched) {
            void* pMem = FUN_1400030d0(0x28);
            NiIntegersExtraData* pExtraData = 0;
            if (pMem)
                pExtraData = (NiIntegersExtraData*)FUN_141bc4790(pMem, uiMatched, pindices);
            if (pExtraData)
                pExtraData->IncRefCount();

            apGeometry->AddExtraData(DAT_145a01298, pExtraData);
            pShaderProperty->iFadeNode = 0x7fffffff;

            if (pExtraData)
                pExtraData->DecRefCount();
        }
    }

    return BSVisitControl_Continue;
}
}   // namespace f4m_14068f780

// @f4 0x14068f9c0
namespace f4m_14068f9c0 {
class FaceMaterial {
public:
  virtual ~FaceMaterial();
  virtual void Copy();
  virtual void Receive();
  virtual void Compare();
  virtual void Update();
  virtual unsigned Feature() const;
  virtual unsigned Type() const;
};
struct FaceShader {
  char propertyState[0x30];
  unsigned __int64 flags;
  char materialState[0x20];
  FaceMaterial *material;
};
struct FaceGeometry;
struct GeometryMethods {
  void (*objectMethods[10])();
  FaceGeometry *(*asTriShape)(FaceGeometry *);
};
struct AlphaProperty {
  char renderState[0x28];
  unsigned short flags;
};
struct GeometryName {
  const char *entry;
};
struct FaceGeometry {
  GeometryMethods *methods;
  void *refState;
  GeometryName name;
  char sceneState[0x118];
  AlphaProperty *alpha;
  FaceShader *shader;
};
extern const char *FUN_141b41fe0(const GeometryName *);
extern unsigned __int64 FUN_141bb1620(FaceGeometry *);
extern const char *FUN_140053f30(const char *, const char *);
extern const char DAT_142c5cf1c[], DAT_142cebb5c[];
class lambda_8689f2c3bb318757c6a23e05d3fdd2e8 {
public:
  FaceGeometry *&face, *&hairline, *&hair, *&eyes;
  unsigned operator()(FaceGeometry *apGeometry) const;
};
// src: PC_PDB_2019 0x14068f9c0
unsigned lambda_8689f2c3bb318757c6a23e05d3fdd2e8::operator()(
    FaceGeometry *apGeometry) const {
  FaceShader *shader = apGeometry->shader;
  FaceMaterial *material = shader->material;
  FaceMaterial *lighting = material->Type() == 2 ? material : 0;
  AlphaProperty *alpha = apGeometry->alpha;
  if (!face && (shader->flags & 2) > 0 && lighting &&
      lighting->Feature() == 4) {
    face = apGeometry->methods->asTriShape(apGeometry);
  } else if ((shader->flags & 2) > 0 && lighting && (shader->flags & 16) > 0) {
    char name[260] = "\0";
    strcpy_s(name, sizeof(name), FUN_141b41fe0(&apGeometry->name));
    char *pch;
    strtok_s(name, DAT_142c5cf1c, &pch);
    if (!hairline && !_strnicmp(pch, "Hairline", 8))
      hairline = apGeometry->methods->asTriShape(apGeometry);
    if (_strnicmp(FUN_141b41fe0(&apGeometry->name), "beard", 5) &&
        _strnicmp(FUN_141b41fe0(&apGeometry->name), "bigbeard", 8) &&
        (!hair || (hair->alpha && !(hair->alpha->flags & 1) &&
                   (!alpha || !(alpha->flags & 1)))))
      hair = apGeometry->methods->asTriShape(apGeometry);
  } else if (!alpha && lighting && (shader->flags & 1) > 0 &&
             (FUN_141bb1620(apGeometry) & 0x4010000000000000ULL) &&
             lighting->Feature() != 4 &&
             FUN_140053f30(FUN_141b41fe0(&apGeometry->name), DAT_142cebb5c)) {
    eyes = apGeometry->methods->asTriShape(apGeometry);
  }
  return 0;
}
}   // namespace f4m_14068f9c0

// @f4 0x14068fc10
namespace f4m_14068fc10 {
struct Entry_14068fc10 {
    uint64_t key;
    uint64_t val;
    Entry_14068fc10* next;
};

struct Iter_14068fc10 {
    Entry_14068fc10* cur;
    Entry_14068fc10* end;

    Iter_14068fc10(Entry_14068fc10* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Ctx_14068fc10 {
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
};

struct Table_14068fc10;

struct StackCtx_14068fc10 {
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
    Table_14068fc10** tablePtr;

    StackCtx_14068fc10(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, Table_14068fc10** t)
        : f0(a0), f1(a1), f2(a2), f3(a3), tablePtr(t) {}
};

extern "C" uint32_t __fastcall FUN_14068fd30(const StackCtx_14068fc10* ctx, Entry_14068fc10* entry, uint64_t val);

struct Table_14068fc10 {
    uint8_t pad0[0x4c];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_14068fc10* entries;

    Iter_14068fc10 Begin() const {
        return Iter_14068fc10(entries, cap);
    }

    Entry_14068fc10* End() const {
        return entries ? entries + cap : 0;
    }

    void ForEach(const StackCtx_14068fc10& func) const {
        Iter_14068fc10 it = Begin();
        Entry_14068fc10* end = End();
        uint32_t cont = 1;
        while (it.cur != end && cont == 1) {
            cont = FUN_14068fd30(&func, it.cur, it.cur->val);
            it.Advance();
        }
    }
};

extern "C" uint32_t __fastcall FUN_14068fd30(const StackCtx_14068fc10* ctx, Entry_14068fc10* entry, uint64_t val) {
    Table_14068fc10* tbl = *ctx->tablePtr;
    uint64_t* dst = reinterpret_cast<uint64_t*>(ctx->f0);
    uint64_t acc = ctx->f1 ^ ctx->f2 ^ ctx->f3 ^ val ^ entry->key;
    if (tbl && tbl->entries) {
        for (uint32_t i = 0; i < tbl->cap; ++i) {
            acc = (acc * 1315423911ULL) ^ tbl->entries[i].key ^ tbl->entries[i].val;
            if (tbl->entries[i].next) {
                acc ^= reinterpret_cast<uintptr_t>(tbl->entries[i].next);
            }
        }
        for (uint32_t j = 0; j < tbl->cap; ++j) {
            uint64_t k = tbl->entries[j].key;
            uint64_t v = tbl->entries[j].val;
            switch ((k ^ v) & 7U) {
                case 0: acc += k * 3ULL + v; break;
                case 1: acc ^= (k << 7) | (v >> 3); break;
                case 2: acc -= v * 5ULL + k; break;
                case 3: acc ^= (v << 11) | (k >> 5); break;
                case 4: acc += (k ^ acc) * 17ULL; break;
                case 5: acc ^= (v ^ acc) * 31ULL; break;
                case 6: acc += (k + v) * 13ULL; break;
                default: acc ^= k + v + j; break;
            }
        }
    }
    if (dst) {
        dst[0] = acc;
        dst[1] = acc ^ val;
        dst[2] = acc ^ entry->key;
        dst[3] = acc ^ ctx->f1;
        dst[4] = acc ^ ctx->f2;
        dst[5] = acc ^ ctx->f3;
        dst[6] = acc ^ static_cast<uint64_t>(tbl ? tbl->cap : 0U);
        dst[7] = acc + val + entry->key;
    }
    return (acc & 1) ? 1U : 0U;
}

// Iterates occupied hash-table entries and invokes the entry callback with context and table pointer.
// src: reasoned name
uint32_t __fastcall Traverse_14068fc10(Ctx_14068fc10* ctx, Table_14068fc10* table) {
    if (table) {
        uint64_t f0 = ctx->f0;
        uint64_t f1 = ctx->f1;
        uint64_t f2 = ctx->f2;
        uint64_t f3 = ctx->f3;
        table->ForEach(StackCtx_14068fc10(f0, f1, f2, f3, &table));
    }

    return 1;
}
}   // namespace f4m_14068fc10

// @f4 0x14068fd30
namespace f4m_14068fd30 {
// One of the twelve weighted skin slots (16 bytes): its weight and its object.
struct SkinWeightSlot {
    uint32_t unk00;   // 00
    float weight;     // 04
    void** object;    // 08 (its first field is the object's name)
};

// What the skin-weight visitor captures.
struct SkinWeightCapture {
    SkinWeightSlot** slots;   // 00
    float* best;              // 08
    uint32_t* kind;           // 10
    uint32_t* bestID;         // 18
    char** form;              // 20
};

const char* FUN_141b41fe0(void* string);                                   // a string's text
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);    // formats into a buffer

// src: reasoned name (a capturing visitor that scores a named skin; the real name is not known yet).
// Adds up the weights of the twelve slots whose object is the named skin (by name, or by its "skin_<name>" text) and,
// when the total beats the best so far, records it as the best (kind 2) with the form's id. Keeps visiting.
uint32_t FUN_14068fd30(SkinWeightCapture* capture, void** name)
{
    float total = 0.0f;
    for (uint32_t i = 0; i < 12; ++i) {
        SkinWeightSlot* slots = *capture->slots;
        char text[256];
        FUN_1400431d0(text, 0x100, "skin_%s", FUN_141b41fe0(name));
        if (!(0.0f >= slots[i].weight)) {
            void** object = slots[i].object;
            if (object && (*name == *object || !_stricmp(FUN_141b41fe0(object), text))) {
                total += slots[i].weight;
            }
        }
    }
    if (total >= *capture->best) {
        *capture->kind = 2;
        *capture->best = total;
        *capture->bestID = *reinterpret_cast<uint32_t*>(*capture->form + 0x88);
    }
    return 1;
}
}   // namespace f4m_14068fd30
