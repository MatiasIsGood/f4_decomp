// src/f4staging/f4blk_140180000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1401817b0
namespace f4m_1401817b0 {
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class BSRenderPass;
class BSTempEffect;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

template <class T, class C>
class NiTFlags
{
public:
    T Flags;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTNewInterface;

template <class T, class A>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFadeNode : public NiNode
{
};

class NiProperty : public NiObjectNET
{
};

class NiShadeProperty : public NiProperty
{
};

class BSShaderProperty : public NiShadeProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList;
    };

    BSFadeNode* GetFadeNode() const { return pFadeNode; }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
};

class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* GetShaderProperty() const
    {
        return static_cast<BSShaderProperty*>(static_cast<NiProperty*>(spProperties[1]));
    }

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class BSTriShape : public BSGeometry
{
};

class BGSDecalNode : public NiNode
{
public:
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int& ruiCreationTime);
    void FadeSkinnedDecalAtIndex(unsigned int uiIndex);

    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> DecalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> DecalCreationFrameA;
    bool bSkinnedNode;
};

class DECAL_CREATION_DATA
{
public:
    NiMatrix3 kProjection;
    NiPoint3A pOrigin;
    NiPoint3A pDirection;
    NiPoint3A pSurfaceNormal;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObjRefr;
    NiPointer<NiAVObject> spAVObj;
};

// BGSDecalNode::ms_RTTI (no map entry).
extern "C" const NiRTTI DAT_1458d4668;
// BGSDecalManager::iMaxSkinDecalPerActor (map entry is not a valid C++ spelling).
extern SettingT<INISettingCollection> DAT_1436d8608;

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData);
    BGSDecalNode* FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
    BGSDecalNode* CreateDecalNode(NiNode* apRoot, bool abSkinnedNode);

private:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData, BGSDecalNode* apDecalNode, BSTriShape* apShape);
};

// src: PC_PDB_2019 0x1401817b0
void BGSDecalManager::InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData)
{
    BSTriShape* pShape = arDecalData.spAVObj->IsTriShape();
    BSShaderProperty* pShaderProp = pShape ? pShape->GetShaderProperty() : 0;
    // Q14: inline GetFadeNode() in the ternary preserves the unthreaded null check before the FindBGSDecalNode guard.
    NiNode* pRoot = pShaderProp ? pShaderProp->GetFadeNode() : 0;
    BGSDecalNode* pDecalNode = 0;
    if (pRoot)
        pDecalNode = FindBGSDecalNode(pRoot, true);
    if (!pDecalNode)
        pDecalNode = CreateDecalNode(pRoot, true);

    if (pDecalNode->m_kChildren.GetEffectiveSize() >= DAT_1436d8608.uValue.u)
    {
        unsigned int creationTime;
        pDecalNode->FadeSkinnedDecalAtIndex(pDecalNode->GetOldestSkinnedDecalCreationFrameIndex(creationTime));
    }

    const uint32_t uiPreviousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x21;
    InitializeSkinnedDecal(arDecalData, pDecalNode, pShape);
    DAT_146a8c9c0 = uiPreviousContext;
}

// @f4-second-body 0x140181a30
BGSDecalNode* BGSDecalManager::FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    BGSDecalNode* pDecalNode = 0;
    if (apRoot)
    {
        for (unsigned int i = 0; i < apRoot->m_kChildren.GetSize(); ++i)
        {
            if (pDecalNode)
                break;
            NiAVObject* pChild = apRoot->m_kChildren.GetAt(i);
            if (pChild && pChild->GetRTTI() == &DAT_1458d4668)
            {
                pDecalNode = static_cast<BGSDecalNode*>(pChild);
                if ((abSkinnedNode && !pDecalNode->bSkinnedNode) || (!abSkinnedNode && pDecalNode->bSkinnedNode))
                    pDecalNode = 0;
            }
        }
    }
    return pDecalNode;
}
}   // namespace f4m_1401817b0

// @f4 0x1401819f0
namespace f4m_1401819f0 {
struct Table_1401819f0
{
    char data[0x20];
};

struct Object_1401819f0
{
    char pad00[4];
    uint32_t first;                 // 0x04
    uint32_t second;                // 0x08
    char pad0c[0x2180 - 0x0c];
    Table_1401819f0 table;          // 0x2180
};

void FUN_140184800(Table_1401819f0* table, Object_1401819f0** out, bool flag) throw();
void FUN_140182880(Object_1401819f0* self) throw();

inline void Reset(Object_1401819f0* self)
{
    self->first = 0;
    self->second = 0;
    Object_1401819f0* result;
    FUN_140184800(&self->table, &result, true);
}

void FUN_1401819f0(Object_1401819f0* self)
{
    Reset(self);
    FUN_140182880(self);
}
}   // namespace f4m_1401819f0

// @f4 0x140181a30
namespace f4m_140181a30 {
// src: PC_PDB_2019 0x140181a30
extern "C" const char DAT_1458d4668[];

class NiAVObject {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual const void* GetRTTI() const;
};

class BGSDecalNode : public NiAVObject {
public:
    char pad[0x168];
    bool bSkinnedNode;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
    void* _vptr;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short _pad16;
};

class NiNode : public NiAVObject {
public:
    char pad[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BGSDecalManager {
public:
    BGSDecalNode* FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
};

BGSDecalNode* BGSDecalManager::FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    BGSDecalNode* result = 0;
    if (apRoot)
    {
        for (unsigned int i = 0; i < apRoot->m_kChildren.m_usESize && !result; ++i)
        {
            BGSDecalNode* node = (BGSDecalNode*)apRoot->m_kChildren.m_pBase[i].m_pObject;
            if (node && node->GetRTTI() == &DAT_1458d4668)
            {
                result = node;
                if ((abSkinnedNode && !node->bSkinnedNode) || (!abSkinnedNode && node->bSkinnedNode))
                    result = 0;
            }
        }
    }
    return result;
}
}   // namespace f4m_140181a30

// @f4 0x140181b10
namespace f4m_140181b10 {
class NiNode;
class BSTempEffect;
class BGSDecalEmitter;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* DAT_142c4a948[];

extern "C" void FUN_141b0f450(char* buffer, unsigned int* initFence);
extern "C" void* FUN_141b0efd0(char* buffer, size_t size, unsigned int alignment, bool zeroInit);
class BGSDecalNode;
extern "C" BGSDecalNode* FUN_14018a690(void* memory, NiNode* apRoot, bool abSkinnedNode);
extern "C" unsigned int FUN_141b10d80(void* array, void* allocatorFunctor, unsigned int capacity, unsigned int elementSize);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class BGSDecalNode : public NiRefObject
{
public:
    BGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
};

class BGSDecalManager
{
public:
    BGSDecalNode* CreateDecalNode(NiNode* apRoot, bool abSkinnedNode);

private:
    bool singletonInitialized;
    unsigned int uiDecalsThisFrame;
    unsigned int uiSkinnedDecalsThisFrame;
    unsigned int uiDecalCount;
    unsigned int uiSkinnedDecalCount;
    __declspec(align(128)) uint8_t PendingSkinnedDecalAttachQueue[8448];
    uint8_t DecalEmitterA[24];
    uint8_t DecalNodeA[24];
};

// src: PC_PDB_2019 0x140181b10
BGSDecalNode* BGSDecalManager::CreateDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(DAT_1438cc980, 384, 16, true);
    BGSDecalNode* node;
    if (memory)
    {
        node = FUN_14018a690(memory, apRoot, abSkinnedNode);
        if (node)
            node->IncRefCount();
    }
    else
    {
        node = nullptr;
    }

    uint8_t* array = (uint8_t*)&DecalNodeA;
    void* allocatorFunctor[2];
    allocatorFunctor[0] = DAT_142c4a948;
    allocatorFunctor[1] = array;
    unsigned int index = FUN_141b10d80(array + 0x10, allocatorFunctor, *(uint32_t*)(array + 8), 8);
    BGSDecalNode** slot = (BGSDecalNode**)(*(uint8_t**)array + (size_t)index * 8);
    if (slot)
    {
        *slot = node;
        if (node)
            node->IncRefCount();
        *slot = node;
    }
    if (node)
        node->DecRefCount();

    return node;
}
}   // namespace f4m_140181b10

// @f4 0x140181c00
namespace f4m_140181c00 {
extern void* DAT_145ac64f0;
void FUN_140d5cf30(void*);

void FUN_140181c00()
{
    FUN_140d5cf30(DAT_145ac64f0);
}
}   // namespace f4m_140181c00

// @f4 0x140181c20
namespace f4m_140181c20 {
struct Reference_140181c20;

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t* handle, Reference_140181c20* reference);
void* FUN_140480850(uint32_t* handle);

struct Reference_140181c20
{
    virtual void unk00(), unk08(), unk10(), unk18(), unk20(), unk28(), unk30(), unk38();
    virtual void unk40(), unk48(), unk50(), unk58(), unk60(), unk68(), unk70(), unk78();
    virtual void unk80(), unk88(), unk90(), unk98(), unka0(), unka8(), unkb0(), unkb8();
    virtual void unkc0(), unkc8(), unkd0(), unkd8(), unke0(), unke8(), unkf0(), unkf8();
    virtual void unk100(), unk108(), unk110(), unk118(), unk120(), unk128(), unk130(), unk138();
    virtual void unk140(), unk148(), unk150(), unk158(), unk160(), unk168(), unk170(), unk178();
    virtual void unk180(), unk188(), unk190(), unk198(), unk1a0(), unk1a8(), unk1b0(), unk1b8();
    virtual void unk1c0(), unk1c8(), unk1d0(), unk1d8(), unk1e0(), unk1e8(), unk1f0(), unk1f8();
    virtual void unk200(), unk208(), unk210(), unk218(), unk220(), unk228(), unk230(), unk238();
    virtual void unk240(), unk248(), unk250(), unk258(), unk260(), unk268(), unk270(), unk278();
    virtual void unk280(), unk288(), unk290(), unk298(), unk2a0(), unk2a8(), unk2b0(), unk2b8();
    virtual void unk2c0(), unk2c8(), unk2d0(), unk2d8(), unk2e0(), unk2e8(), unk2f0(), unk2f8();
    virtual void unk300(), unk308(), unk310(), unk318(), unk320(), unk328(), unk330(), unk338();
    virtual void unk340(), unk348(), unk350(), unk358(), unk360(), unk368(), unk370(), unk378();
    virtual void unk380(), unk388(), unk390(), unk398(), unk3a0(), unk3a8(), unk3b0(), unk3b8();
    virtual void unk3c0(), unk3c8(), unk3d0(), unk3d8(), unk3e0(), unk3e8(), unk3f0(), unk3f8();
    virtual void unk400(), unk408(), unk410(), unk418(), unk420(), unk428(), unk430(), unk438();
    virtual void unk440(), unk448(), unk450(), unk458();
    virtual void* unk460();
    uint8_t padding[0x20];
    uint32_t handleBits;
};

struct Holder_140181c20
{
    Reference_140181c20* reference;
};

struct Owner_140181c20
{
    uint8_t unk00[0x21b8];
    void* unk21b8;
};

struct HandlePair_140181c20
{
    void* first;
    void* second;
};

void FUN_140184a00(void* component, HandlePair_140181c20* pair, bool flag);

void FUN_140181c20(Owner_140181c20* owner, Holder_140181c20* holder)
{
    Reference_140181c20* ref = holder->reference;
    uint32_t handle;
    if (ref != 0 && (ref->handleBits & 0x3ff) == 0)
        handle = DAT_1438cce04;
    else
        FUN_14000a8a0(&handle, ref);

    HandlePair_140181c20 pair;
    pair.first = FUN_140480850(&handle);
    pair.second = holder->reference->unk460();

    FUN_140184a00(&owner->unk21b8, &pair, true);
}
}   // namespace f4m_140181c20

// @f4 0x140181ca0
namespace f4m_140181ca0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

extern "C" void FUN_140184280(__int64, __int64, unsigned char);
extern "C" void FUN_140184dc0(__int64, __int64);
extern "C" void FUN_140188630();
extern "C" void FUN_1401886a0(__int64);
extern "C" void FUN_141b111f0(__int64);
extern "C" __int64 FUN_1427d2570(__int64);
extern "C" bool FUN_1427d26b0(void*, unsigned int);
extern "C" void* memset(void*, int, size_t);

void FUN_140181ca0(__int64 a0, unsigned char a1)
{
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1025;
    __int64 v1039;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 v1062;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    unsigned int v1088;
    __int64 v1089;
    __int64 v1103;
    __int64 v1104;
    __int64 v1119;
    unsigned int v1120;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1137;
    __int64 v1153;
    __int64 v1154;
    __int64 v1168;
    __int64 v1182;
    unsigned int v1183;
    {
      unsigned int v1184;
      char v_lh1;
      char v_lh0;
      __int64 t11;
      int t13;
      __int64 t20;
      int t22;
      __int64 t29;
      int t31;
      v1007 = (unsigned int)((unsigned int)0);
      v1008 = (unsigned int)((unsigned char)(a1));
      v1009 = (__int64)((__int64)(a0));
      *(__int64*)((char*)((__int64)(a0)) + 4) = (__int64)(v1007);
      *(__int64*)((char*)((__int64)(a0)) + 12) = (__int64)(v1007);
      FUN_140188630();
      if ((unsigned char)(v1008) != (unsigned char)0) {
          v1023 = (__int64)(v1009 + (__int64)8600);
          v1024 = (__int64)((__int64)&v_lh1);
          v1025 = (unsigned char)((unsigned char)1);
          FUN_140184280((__int64)(v1023), (__int64)(v1024), (unsigned char)(v1025));
      } else {
          v1039 = (__int64)(v1009);
          FUN_1401886a0((__int64)(v1039));
          v1053 = (unsigned int)((unsigned int)(v1007));
          if ((unsigned int)*(int*)((char*)(v1009) + 8616) > (unsigned int)(v1007)) {
              do {
                  v1054 = (__int64)(*(__int64*)((char*)(v1009) + 8600));
                  v1055 = (unsigned int)(v1053);
                  v1056 = (__int64)(*(__int64*)((char*)(v1054) + (v1055)*8));
                  if (v1056 != (__int64)0) {
                      v1057 = (__int64)(*(__int64*)((char*)(v1056) + 40));
                      if (v1057 != (__int64)0) {
                          v1062 = (__int64)FUN_1427d2570((__int64)(v1057));
                          v1071 = (__int64)(v1062);
                          if (v1062 != (__int64)0) {
                              t11 = (__int64)((__int64)&*(int*)((char*)(v1062) + 8));
                              t13 = (int)_InterlockedIncrement((long*)(t11));
                          }
                          v1072 = (__int64)(*(__int64*)((char*)(v1056) + 40));
                          v1073 = (__int64)(v1056);
                          v1074 = (__int64)(*(__int64*)((char*)(v1072)));
                          ((vc0*)(v1072))->s61((__int64)(v1073));
                          if (v1071 != (__int64)0) {
                              *(__int64*)((char*)(v1071) + 264) &= (__int64)(-1073741825);
                              v1088 = (unsigned int)((int)(-1));
                              v1089 = (__int64)(v1071);
                              FUN_1427d26b0((void*)(v1089), 0xffffffffu);
                              t20 = (__int64)((__int64)&*(int*)((char*)(v1071) + 8));
                              t22 = (int)_InterlockedDecrement((long*)(t20));
                              if (t22 == (int)0) {
                                  v1103 = (__int64)(*(__int64*)((char*)(v1071)));
                                  v1104 = (__int64)(v1071);
                                  ((void (*)(__int64))(*(__int64*)((char*)(v1103) + 8)))((__int64)(v1104));
                              }
                          }
                      }
                  }
                  v1053 = (unsigned int)(v1053 + (unsigned int)1);
              } while (v1053 < (unsigned int)*(int*)((char*)(v1009) + 8616));
          }
          v1119 = (__int64)(*(__int64*)((char*)(v1009) + 8600));
          if (v1119 != (__int64)0) {
              v1120 = (unsigned int)(*(int*)((char*)(v1009) + 8616));
              if (v1120 != (unsigned int)0) {
                  v1121 = (unsigned int)(v1120);
                  do {
                      v1122 = (__int64)(*(__int64*)((char*)(v1119)));
                      if (v1122 != (__int64)0) {
                          t29 = (__int64)((__int64)&*(int*)((char*)(v1122) + 8));
                          t31 = (int)_InterlockedDecrement((long*)(t29));
                          if (t31 == (int)0) {
                              v1123 = (__int64)(*(__int64*)((char*)(v1122)));
                              ((vc1*)(v1122))->s1();
                          }
                      }
                      v1119 = (__int64)(v1119 + (__int64)8);
                      v1121 = (__int64)(v1121 - (__int64)1);
                  } while (v1121 != (__int64)0);
              }
              v1137 = (__int64)(v1009 + (__int64)8600);
              FUN_141b111f0((__int64)(v1137));
              *(int*)((char*)(v1009) + 8616) = (int)((unsigned int)(v1007));
          }
      }
      v1153 = (__int64)((__int64)&v_lh0);
      v1154 = (__int64)(v1009 + (__int64)8576);
      FUN_140184dc0((__int64)(v1154), (__int64)(v1153));
      if ((__int64)*(__int64*)((char*)(v1009) + 8576) != v1007) {
          v1168 = (__int64)(v1009 + (__int64)8576);
          FUN_141b111f0((__int64)(v1168));
          *(int*)((char*)(v1009) + 8592) = (int)((unsigned int)(v1007));
      }
      v1182 = (__int64)(v1009 + (__int64)8688);
      v1183 = (unsigned int)((unsigned int)0);
      v1184 = (unsigned int)((int)252);
    }
    memset((void*)(v1009 + 8688), 0, 0xfc);
}
}   // namespace f4m_140181ca0

// @f4 0x140181e20
namespace f4m_140181e20 {
class BGSDecalNode;

class NiNode
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* GetObjectOwner();         // slot 6

    char pad08[0x20];
    NiNode* pParent;                        // 0x28
};

struct Property_140181e20
{
    char pad00[0x48];
    void* pOwner;                           // 0x48
};

class BSGeometry : public NiNode
{
public:
    char pad30[0x138 - 0x30];
    Property_140181e20* pSkinProperty;      // 0x138
    void* spSkinInstance;                   // 0x140
};

void FUN_14018a920(BGSDecalNode* node, const BSGeometry* apGeom);

class BGSDecalManager
{
public:
    BGSDecalNode* FindBGSDecalNode(NiNode* apNode, bool abSkinned);
    void RemoveAllDecalsFrom3D(const BSGeometry* apGeom);
};

// src: PC_PDB_2019 0x140181e20
void BGSDecalManager::RemoveAllDecalsFrom3D(const BSGeometry* apGeom)
{
    if (apGeom)
    {
        bool bSkinned = apGeom->spSkinInstance != 0;
        NiNode* pNode;
        if (bSkinned)
        {
            void* pOwner = apGeom->pSkinProperty;
            if (pOwner)
                pOwner = apGeom->pSkinProperty->pOwner;
            pNode = apGeom->pParent;
            while (pNode && pNode->GetObjectOwner() != pOwner)
                pNode = pNode->pParent;
        }
        else
        {
            pNode = apGeom->pParent;
        }
        if (pNode)
        {
            BGSDecalNode* pDecalNode = FindBGSDecalNode(pNode, bSkinned);
            if (pDecalNode)
                FUN_14018a920(pDecalNode, apGeom);
        }
    }
}
}   // namespace f4m_140181e20

// @f4 0x140181ee0
namespace f4m_140181ee0 {
struct Local8;
struct Object;

struct Local8
{
	void* p0;
};

struct Member2180_Object
{
	char data[0x38];
};

struct Member21b8_Object
{
	char data[0x20];
};

struct Member21d8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x2180];
	Member2180_Object k2180;
	Member21b8_Object k21b8;
	Member21d8_Object k21d8;
};

void FUN_140184bd0(void*, void*, unsigned char);
void FUN_140184460(void*, void*, unsigned char);
void FUN_1401845f0(void*, void*, unsigned char);

void FUN_140181ee0(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	kLocal8.p0 = &auiArg1;
	FUN_140184bd0(&apThis->k21b8, &kLocal8, 1);
	kLocal8.p0 = &auiArg1;
	FUN_140184460(&apThis->k21d8, &kLocal8, 1);
	kLocal8.p0 = &auiArg1;
	FUN_1401845f0(&apThis->k2180, &kLocal8, 1);
}
}   // namespace f4m_140181ee0

// @f4 0x140181f60
namespace f4m_140181f60 {
struct Item_140181f60;

int FUN_14018acc0(Item_140181f60* item, uint32_t* key);
void FUN_14018ada0(Item_140181f60* item, int value);

struct Owner_140181f60 {
    char pad[0x2198];
    Item_140181f60** data;
    uint32_t capacity;
    uint32_t pad2;
    uint32_t size;

    Item_140181f60** begin() { return size == 0 ? 0 : data; }
    Item_140181f60** end() { return size == 0 ? 0 : data + size; }
};

void FUN_140181f60(Owner_140181f60* self) {
    Item_140181f60* best = 0;
    int bestValue = 0;
    uint32_t bestKey = 0xffffffff;
    Item_140181f60** it = self->begin();
    Item_140181f60** last = self->end();
    for (; it != last; ++it) {
        uint32_t key = 0xffffffff;
        int value = FUN_14018acc0(*it, &key);
        if (key < bestKey) {
            best = *it;
            bestKey = key;
            bestValue = value;
        }
    }
    if (best)
        FUN_14018ada0(best, bestValue);
}
}   // namespace f4m_140181f60
