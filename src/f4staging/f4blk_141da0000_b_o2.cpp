// src/f4staging/f4blk_141da0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141dab2e0
namespace f4m_141dab2e0 {
struct FUN_141dab2e0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[0x30];
    uint8_t unk50[0x0c];
    uint32_t unk5c;
};

extern "C" FUN_141dab2e0_Struct* FUN_141dab2e0(FUN_141dab2e0_Struct* self, uint64_t a2, uint64_t a3, uint64_t a4, const uint8_t* src)
{
    self->unk00 = 0;
    self->unk08 = a2;
    self->unk10 = a3;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(src));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20 + 0x10), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20 + 0x20), v2);
    self->unk5c = 0x3F800000U;
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(src + 0x30));
    self->unk00 = a4;
    _mm_store_ps(reinterpret_cast<float*>(self->unk50), v3);
    return self;
}
}   // namespace f4m_141dab2e0

// @f4 0x141dab330
namespace f4m_141dab330 {
class NiAVObject;
struct hclInstantiationOutput;

// src: PDB 1.10.155
// Base of the free-list arena; only its address is passed on here.
struct BSTObjectArenaScrapAllocBase
{
    unsigned int uiTotalSize;            // 0x00
    unsigned int uiUsedSize;             // 0x04
};

void FUN_141b13830(BSTObjectArenaScrapAllocBase* apArena);

namespace BSClothUtils
{

struct BSInstantiationInput;

class BSInstantiationUtil
{
public:
    // src: PC_PDB_2019 0x141dab330
    BSInstantiationUtil(NiAVObject* apCloth3d, BSInstantiationInput& arInput, hclInstantiationOutput& arOutput) throw();
    virtual ~BSInstantiationUtil() throw();

    // src: PDB 1.10.155
    unsigned int m_memSizeAndRefCount;   // 0x08
    BSInstantiationInput* m_input;       // 0x10
    hclInstantiationOutput* m_output;    // 0x18
    NiAVObject* pCloth3d;                // 0x20

    // Scrapped arena plus the mesh free list that uses it.
    struct Mesh
    {
        BSTObjectArenaScrapAllocBase allocState;  // 0x28
        void* pHead;                              // 0x30
        void** ppTail;                            // 0x38
        void* pCurr;                              // 0x40
        void* pAvail;                             // 0x48
        void* pCurrAddPos;                        // 0x50
        void* pCurrHeadPos;                       // 0x58
        unsigned int Size;                        // 0x60
    };

    Mesh MeshA;                          // 0x28
};

}

BSClothUtils::BSInstantiationUtil::BSInstantiationUtil(NiAVObject* apCloth3d, BSClothUtils::BSInstantiationInput& arInput, hclInstantiationOutput& arOutput) throw()
{
    Mesh* mesh = &MeshA;

    m_memSizeAndRefCount = 0xFFFF0001;
    m_input = &arInput;
    m_output = &arOutput;
    pCloth3d = apCloth3d;
    FUN_141b13830(&mesh->allocState);
    mesh->pCurr = nullptr;
    mesh->pAvail = nullptr;
    mesh->pHead = nullptr;
    mesh->ppTail = &mesh->pHead;
    mesh->pCurrAddPos = nullptr;
    mesh->pCurrHeadPos = nullptr;
    mesh->Size = 0;
}
}   // namespace f4m_141dab330

// @f4 0x141dab3a0
namespace f4m_141dab3a0 {
void FUN_141dab720();

void FUN_141dab3a0(void)
{
    FUN_141dab720();
    return;
}
}   // namespace f4m_141dab3a0

// @f4 0x141dab3b0
namespace f4m_141dab3b0 {
void FUN_141dab720();

void FUN_141dab3b0(void)
{
    FUN_141dab720();
    return;
}
}   // namespace f4m_141dab3b0

// @f4 0x141dab3c0
namespace f4m_141dab3c0 {
void FUN_141dab3f0(void*);
void FUN_141e18c10(void*);

void FUN_141dab3c0(void* apArg1)
{
    FUN_141e18c10(apArg1);
    FUN_141dab3f0(apArg1);
}
}   // namespace f4m_141dab3c0

// @f4 0x141dab720
namespace f4m_141dab720 {
struct vc0 {
    virtual void s0();
    virtual __int64 s1(int);
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned char DAT_145b02960[];
void FUN_141b10d00(__int64);
void FUN_141db07a0(__int64, __int64);
void FUN_141db0a40(__int64, __int64);
void FUN_141db0be0(__int64, __int64);
__int64 FUN_141db1640(__int64, __int64, __int64);
__int64 FUN_141db2f70(__int64);

__int64 FUN_141dab720(__int64 a0, __int64 a1)
{
    struct { __int64 q[4]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v_lh0;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1027;
    __int64 v_lh2;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1045;
    __int64 v1046;
    __int64 v1051;
    __int64 v1060;
    __int64 v1061;
    __int64 v1075;
    __int64 v1076;
    unsigned int v1090;
    __int64 v1095;
    __int64 v1096;
    __int64 v1097;
    unsigned int v1098;
    void* v1103;
    unsigned int v1112;
    __int64 v1113;
    __int64 v1114;
    __int64 v1119;
    __int64 v1128;
    __int64 v1129;
    __int64 v1130;
    __int64 v1135;
    __int64 v1144;
    v1005 = (__int64)((__int64)(a0) + (__int64)40);
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1007);
    (&lframe.q[1])[0] = (__int64)((__int64)(a1));
    v_lh0 = (__int64)(v1010);
    FUN_141db07a0((__int64)(v1011), (__int64)(v1009));
    v1025 = (__int64)(v_lh0);
    if (v1025 == (__int64)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1006) + 16));
        v_lh1 = (__int64)(v1010);
        v1027 = (__int64)(v1026 & (__int64)(-2));
        v_lh2 = (__int64)(v1027);
        if (v1027 != (__int64)0) {
            v1028 = (__int64)(*(__int64*)((char*)(v1008) + 32));
            v1029 = (__int64)((__int64)&v_lh2);
            v1030 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
            v1031 = (__int64)((__int64)&v_lh1);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
            FUN_141db0a40((__int64)(v1028), (__int64)(v1030));
            v1045 = (__int64)(v_lh1);
            if (v1045 != (__int64)0) {
                v1046 = (__int64)(v1005);
                v1051 = (__int64)FUN_141db2f70((__int64)(v1046));
                v1060 = (__int64)(v1051);
                if (v1051 != (__int64)0) {
                    v1061 = (__int64)(v1051 + (__int64)32);
                    *(__int64*)((char*)(v1051) + 8) = (__int64)(v1010);
                    *(__int64*)((char*)(v1051) + 16) = (__int64)(v1010);
                    *(int*)((char*)(v1051) + 24) = (int)((unsigned int)(v1010));
                    FUN_141b10d00((__int64)(v1061));
                } else {
                    v1060 = (__int64)(v1010);
                }
                v1075 = (__int64)((__int64)&lframe + (__int64)16);
                v1076 = (__int64)(v1045);
                v_lh0 = (__int64)(v1060);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1060);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
                FUN_141db0be0((__int64)(v1076), (__int64)(v1075));
            }
            v1025 = (__int64)(v_lh0);
            if (v1025 != (__int64)0) goto L141dab805;
        }
        v1090 = (unsigned int)((unsigned int)0);
        return (__int64)((int)(v1090));
    }
    L141dab805:;
    v1095 = (unsigned int)(*(int*)((char*)(v1006) + 28));
    v1096 = (__int64)(*(__int64*)((char*)(v1025) + 16));
    v1097 = (__int64)(*(__int64*)((char*)(v1096) + (v1095)*8));
    v1098 = (unsigned int)((int)(*(int*)DAT_145b02960));
    v1103 = TlsGetValue(v1098);
    v1112 = (unsigned int)((int)320);
    v1113 = (__int64)(*(__int64*)((char*)v1103 + 88));
    v1114 = (__int64)(*(__int64*)(v1113));
    v1119 = (__int64)((vc0*)(v1113))->s1((int)((int)(v1112)));
    if (v1119 != (__int64)0) {
        v1128 = (__int64)(v1006);
        v1129 = (__int64)(v1097);
        v1130 = (__int64)(v1119);
        v1135 = (__int64)FUN_141db1640((__int64)(v1130), (__int64)(v1129), (__int64)(v1128));
        v1010 = (__int64)(v1135);
    }
    v1144 = (__int64)(v1010);
    return (__int64)(v1144);
}
}   // namespace f4m_141dab720
