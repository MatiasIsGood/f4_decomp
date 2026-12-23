// src/f4staging/f4blk_140190000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"

// @f4 0x14019c020
namespace f4m_14019c020 {
void FUN_140033750();

void FUN_14019c020(void)
{
    FUN_140033750();
    return;
}
}   // namespace f4m_14019c020

// @f4 0x14019c030
namespace f4m_14019c030 {
struct AnimationGraphManager;
struct SubgraphFilter;
struct SubgraphProperties;
struct ScrapHeap;
struct FixedString
{
    const char* text;
};

template <class Entry>
struct ScrapAllocator
{
    ScrapHeap* heap;
    Entry* entries;
    uint32_t capacity;
};

template <class Entry>
struct ScrapArray
{
    ScrapAllocator<Entry> allocator;
    uint32_t count;
};

struct CollectedSubgraph
{
    ScrapArray<FixedString> conditions;
    FixedString name;
    SubgraphProperties* properties;
};

struct CollectSubgraphs
{
    const void* vtable;
    SubgraphFilter* filter;
    ScrapArray<FixedString> names;
    SubgraphProperties* properties;
    ScrapArray<FixedString>* output;
    ScrapArray<CollectedSubgraph> collected;
    uint32_t matchedGraphs;
    bool found;
};

extern AnimationGraphManager* DAT_1458ced70;

void FUN_1401a00d0(CollectSubgraphs* collector, SubgraphFilter* filter,
                   SubgraphProperties* properties, ScrapArray<FixedString>* output);
void FUN_140030e20(AnimationGraphManager* manager, uint32_t graphId, uint32_t* flags,
                   bool includeInactive, CollectSubgraphs* collector);
void FUN_14019e650(ScrapArray<FixedString>* output, const FixedString& name);
void FUN_1401a06a0(ScrapArray<CollectedSubgraph>* collected);
void FUN_141b114b0(ScrapAllocator<FixedString>* allocator);
void FUN_141b10fc0(uint32_t* count);

bool FUN_14019c030(uint32_t graphId, uint32_t flags, bool includeInactive, SubgraphFilter* filter,
                   SubgraphProperties* properties, ScrapArray<FixedString>* output)
{
    CollectSubgraphs collector;
    FUN_1401a00d0(&collector, filter, properties, output);
    FUN_140030e20(DAT_1458ced70, graphId, &flags, includeInactive, &collector);

    for (uint32_t index = 0; index < collector.collected.count; ++index)
        FUN_14019e650(collector.output, collector.collected.allocator.entries[index].name);

    const bool found = collector.found;
    FUN_1401a06a0(&collector.collected);
    if (collector.names.allocator.entries)
    {
        FUN_141b114b0(&collector.names.allocator);
        collector.names.count = 0;
    }
    FUN_141b10fc0(&collector.names.count);
    return found;
}
}   // namespace f4m_14019c030

// @f4 0x14019c9d0
namespace f4m_14019c9d0 {
// src: PC_PDB_2019 0x14019c9d0 (function name, parameters and locals)
// src: PDB 1.10.155 (stand-in types and their members)

// The empty string the string helpers fall back to.
extern const char DAT_142c4bb83[];

// src: PDB 1.10.155 - a subgraph is identified by the number at the end of its file name.
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// src: PDB 1.10.155 - the animation event name of an idle form, at 0x50.
struct TESIdleForm
{
    unsigned char unknown[0x50];
    BSFixedString animationEventName;   // 0x50
};

// src: PDB 1.10.155 - one idle that qualified, with the pieces the interaction data needs.
struct CollectQualifyingIdlesHelperData
{
    SubgraphIdentifier subgraphIdentifier;   // 0x00
    BSFixedString eventName;                 // 0x08
    BSFixedString animationName;             // 0x10
    TESIdleForm* pIdleForm;                  // 0x18
};

// src: PDB 1.10.155 - the interaction data of one idle.
struct InteractionData
{
    unsigned char data[0x38];
};

// src: PDB 1.10.155 - BSScrapArray<T> = the scrap heap allocator plus the element count.
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    T* pBuffer() const { return static_cast<T*>(BSScrapArrayAllocator::data); }
    T& operator[](uint32_t auiIndex) { return pBuffer()[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return pBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 - the fixed-length string the path helpers fill in: a 260 character buffer,
// the pointer to the part in use and its length. 16 byte aligned, the way the helpers expect it.
struct __declspec(align(16)) BSStaticStringT_260;

// src: PC_PDB_2019 0x14003b0a0 - BSStringT<char,260,FixedLengthMemoryManagementPol>::Set
void FUN_14003b0a0(BSStaticStringT_260* apString, const char* apText, unsigned __int64 auiMaxLen);

struct __declspec(align(16)) BSStaticStringT_260
{
    char sBuffer[0x104];       // 0x000
    char* pString;            // 0x108
    unsigned short sLen;      // 0x110
    unsigned short sMaxLen;   // 0x112

    BSStaticStringT_260() : pString(nullptr), sLen(0), sMaxLen(0) {}
    void Clear()
    {
        pString = nullptr;
        sLen = 0;
        sMaxLen = 0;
    }
    void Set(const char* apText, unsigned __int64 auiMaxLen) { FUN_14003b0a0(this, apText, auiMaxLen); }
    const char* QString() const { return pString ? pString : DAT_142c4bb83; }
};

// src: PC_PDB_2019 0x141b41ca0 - BSFixedString::BSFixedString
void FUN_141b41ca0(BSFixedString* apString);
// src: PC_PDB_2019 0x141b41d40 - BSFixedString::BSFixedString(const char*)
BSFixedString* FUN_141b41d40(BSFixedString* apString, const char* apText);
// src: PC_PDB_2019 0x141b41e60 - BSFixedString::~BSFixedString
void FUN_141b41e60(BSFixedString* apString);
// src: PC_PDB_2019 0x141b41fe0 - BSFixedString::QString
const char* FUN_141b41fe0(const BSFixedString* apString);
// src: PC_PDB_2019 0x14002aec0 - AnimationEventLookupSingleton::GetClipGeneratorForEvent
bool FUN_14002aec0(const BSFixedString* apEventName, const BSFixedString* apIdleName, BSFixedString* apClipGeneratorName);
// src: PC_PDB_2019 0x14019e3e0 - BSTArray<InteractionData,BSScrapArrayAllocator>::Add
uint32_t FUN_14019e3e0(BSScrapArray<InteractionData>* apArray, const TESIdleForm* apIdleForm,
                      const BSFixedString* apAnimationName, const SubgraphIdentifier* apSubgraphIdentifier);
// src: PC_PDB_2019 0x1401a23f0 - BSTArray<InteractionData,BSScrapArrayAllocator>::Remove
void FUN_1401a23f0(BSScrapArray<InteractionData>* apArray, uint32_t auiIndex, uint32_t auiCount);
// src: PC_PDB_2019 0x140801950 - AnimationSystemUtils::CreateAnimationClipInfoFromStoredData
bool FUN_140801950(const SubgraphIdentifier* apSubgraphIdentifier, const BSFixedString* apClipGeneratorName,
                   const BSFixedString* apAnimationName, InteractionData* apInteractionData);
// src: PC_PDB_2019 0x141b458a0 - FilePathUtilities::SplitExt
bool FUN_141b458a0(const char* apPath, BSStaticStringT_260* apFile, BSStaticStringT_260* apExt);

// src: PC_PDB_2019 0x14019c9d0
namespace
{
    bool CreateInteractionDataForIdles(const BSScrapArray<CollectQualifyingIdlesHelperData>& arIdleA,
                                       BSScrapArray<InteractionData>& arEntryDataA)
    {
        bool bResult = false;
        for (uint32_t i = 0; i < arIdleA.size; ++i)
        {
            BSFixedString clipGeneratorName;
            FUN_141b41ca0(&clipGeneratorName);
            const TESIdleForm* pIdleForm = arIdleA[i].pIdleForm;
            if (FUN_14002aec0(&arIdleA[i].eventName, &pIdleForm->animationEventName, &clipGeneratorName))
            {
                uint32_t uiIndex = FUN_14019e3e0(&arEntryDataA, arIdleA[i].pIdleForm, &arIdleA[i].animationName,
                                                 &arIdleA[i].subgraphIdentifier);

                const char* pAnimName = FUN_141b41fe0(&arIdleA[i].animationName);
                BSStaticStringT_260 animName;
                animName.Set(pAnimName, 0);

                BSStaticStringT_260 temp;
                FUN_141b458a0(animName.QString(), &animName, &temp);

                BSFixedString animClipName;
                bool bFailed = !FUN_140801950(&arIdleA[i].subgraphIdentifier, &clipGeneratorName,
                                              FUN_141b41d40(&animClipName, animName.QString()),
                                              &arEntryDataA[uiIndex]);
                FUN_141b41e60(&animClipName);
                if (bFailed)
                    FUN_1401a23f0(&arEntryDataA, uiIndex, 1);
                else
                    bResult = true;
            }
            FUN_141b41e60(&clipGeneratorName);
        }
        return bResult;
    }
}
}   // namespace f4m_14019c9d0

// @f4 0x14019ccf0
namespace f4m_14019ccf0 {
extern unsigned char DAT_142c49db8[];
unsigned char FUN_14019c380(__int64, int, __int64, __int64);
unsigned char FUN_14019c530(__int64, __int64, int, __int64, __int64, __int64, unsigned char, __int64);
bool FUN_14019c9d0(__int64, __int64);
void FUN_141b10d00(__int64);
void FUN_141b10d50(__int64, __int64, int, int);
void FUN_141b10fc0(__int64);
void FUN_141b114b0(__int64);
void FUN_141b41e60(__int64);

int FUN_14019ccf0(__int64 a0, int a1, int a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7)
{
    struct { __int64 q[11]; } lframe;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1014;
    unsigned int v1015;
    bool v1016;
    __int64 v1030;
    __int64 v1031;
    unsigned int v1032;
    unsigned int v1033;
    __int64 v1034;
    __int64 v1035;
    __int64 v1049;
    __int64 v1063;
    unsigned int v1064;
    __int64 v1065;
    __int64 v1066;
    unsigned int v1067;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1083;
    __int64 v1084;
    unsigned char v1089;
    unsigned int v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    __int64 v1104;
    unsigned int v1105;
    unsigned char v1110;
    __int64 v1119;
    __int64 v1120;
    bool v1125;
    __int64 v1134;
    unsigned int v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v1138;
    __int64 v1152;
    __int64 v1166;
    __int64 v1180;
    __int64 v1194;
    unsigned int v1195;
    __int64 v1196;
    __int64 v1197;
    __int64 v1211;
    __int64 v1225;
    __int64 v1239;
    __int64 v1253;
    __int64 v1255;
    __int64 v1256;
    __int64 v1257;
    __int64 v_l40;
    __int64 v_w_rsp;
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(a0));
    v1012 = (__int64)((__int64)&lframe + (__int64)80);
    v1013 = (__int64)((__int64)(a3));
    v1014 = (unsigned int)((unsigned int)(a2));
    v1015 = (unsigned int)((unsigned int)(a1));
    v1016 = false;
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1010);
    *(int*)((char*)((__int64)&lframe) + 72) = (int)((unsigned int)(v1010));
    FUN_141b10d00((__int64)(v1012));
    v1030 = (__int64)((__int64)&lframe + (__int64)56);
    v1031 = (__int64)((__int64)DAT_142c49db8);
    v1032 = (unsigned int)((unsigned int)(v1010) + (unsigned int)32);
    v1033 = (unsigned int)((unsigned int)(v1010) + (unsigned int)16);
    v1034 = (__int64)((__int64)&lframe + (__int64)8);
    v1035 = (__int64)((__int64)&lframe + (__int64)80);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1030);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    FUN_141b10d50((__int64)(v1035), (__int64)(v1034), (int)((int)(v1033)), (int)((int)(v1032)));
    v1049 = (__int64)((__int64)&lframe + (__int64)48);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1010);
    *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1010));
    FUN_141b10d00((__int64)(v1049));
    v1063 = (__int64)((__int64)&lframe + (__int64)24);
    v1064 = (unsigned int)((int)32);
    v1065 = (__int64)((__int64)&lframe + (__int64)8);
    v1066 = (__int64)((__int64)&lframe + (__int64)48);
    v1067 = (unsigned int)(v1064);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1063);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    FUN_141b10d50((__int64)(v1066), (__int64)(v1065), (int)((int)(v1067)), (int)((int)(v1064)));
    v1081 = (__int64)((__int64)(a6));
    v1082 = (__int64)((__int64)&lframe + (__int64)56);
    v1083 = (unsigned int)(v1015);
    v1084 = (__int64)(v1011);
    v1089 = (unsigned char)FUN_14019c380((__int64)(v1084), (int)((int)(v1083)), (__int64)(v1081), (__int64)(v1082));
    if (v1089 != (unsigned char)0) {
        v1098 = (unsigned int)(*(int*)((char*)(v1011) + 20));
        v1099 = (__int64)((__int64)&lframe);
        v1100 = (__int64)((__int64)&lframe + (__int64)56);
        *(int*)((char*)((__int64)&lframe)) = (int)(v1098);
        v1101 = (__int64)((__int64)&lframe + (__int64)24);
        v1102 = (__int64)(v1013);
        v1103 = (__int64)((__int64)(a5));
        v1104 = (__int64)((__int64)(a4));
        v1105 = (unsigned int)(v1014);
        v1110 = (unsigned char)FUN_14019c530((__int64)(v1100), (__int64)(v1099), (int)((int)(v1105)), (__int64)(v1102), (__int64)(v1104), (__int64)(v1103), (unsigned char)(false), (__int64)(v1101));
        if (v1110 != (unsigned char)0) {
            v1119 = (__int64)((__int64)(a7));
            v1120 = (__int64)((__int64)&lframe + (__int64)24);
            v1125 = FUN_14019c9d0((__int64)(v1120), (__int64)(v1119));
            v1016 = v1125;
        }
    }
    v1134 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 32));
    if (v1134 != (__int64)0) {
        v1135 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 48));
        if (v1135 != (unsigned int)0) {
            v1136 = (__int64)(v1134 + (__int64)8);
            v1137 = (unsigned int)(v1135);
            do {
                v1138 = (__int64)(v1136 + (__int64)8);
                FUN_141b41e60((__int64)(v1138));
                v1152 = (__int64)(v1136);
                FUN_141b41e60((__int64)(v1152));
                v1136 = (__int64)(v1136 + (__int64)32);
                v1137 = (__int64)(v1137 - (__int64)1);
            } while (v1137 != (__int64)0);
        }
        v1166 = (__int64)((__int64)&lframe + (__int64)24);
        FUN_141b114b0((__int64)(v1166));
        *(int*)((char*)((__int64)&lframe) + 48) = (int)((unsigned int)(v1010));
    }
    v1180 = (__int64)((__int64)&lframe + (__int64)48);
    FUN_141b10fc0((__int64)(v1180));
    v1194 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 64));
    if (v1194 != (__int64)0) {
        v1195 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 80));
        if (v1195 != (unsigned int)0) {
            v1196 = (unsigned int)(v1195);
            do {
                v1197 = (__int64)(v1194 + (__int64)8);
                FUN_141b41e60((__int64)(v1197));
                v1211 = (__int64)(v1194);
                FUN_141b41e60((__int64)(v1211));
                v1194 = (__int64)(v1194 + (__int64)32);
                v1196 = (__int64)(v1196 - (__int64)1);
            } while (v1196 != (__int64)0);
        }
        v1225 = (__int64)((__int64)&lframe + (__int64)56);
        FUN_141b114b0((__int64)(v1225));
        *(int*)((char*)((__int64)&lframe) + 80) = (int)((unsigned int)(v1010));
    }
    v1239 = (__int64)((__int64)&lframe + (__int64)80);
    FUN_141b10fc0((__int64)(v1239));
    v1253 = (__int64)((__int64)&v_l40);
    v1255 = (__int64)(*(__int64*)((char*)(v1253) + 48));
    v1256 = (__int64)(*(__int64*)((char*)(v1253) + 56));
    v1257 = (__int64)(*(__int64*)((char*)(v1253) + 64));
    v_w_rsp = (__int64)(v1253);
    return (int)(v1016);
}
}   // namespace f4m_14019ccf0

// @f4 0x14019ced0
namespace f4m_14019ced0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Member8_Arg1
{
	char data[0x8];
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	Member10_Arg1 k10;
};

void FUN_14019e4a0(unsigned __int64, unsigned __int64, void*, unsigned __int64, void*);

unsigned int FUN_14019ced0(Object* apThis, Arg1* apArg1)
{
	FUN_14019e4a0(apThis->u0, apThis->u8, &apArg1->k8, apThis->u10, &apArg1->k10);
	return 1;
}
}   // namespace f4m_14019ced0
