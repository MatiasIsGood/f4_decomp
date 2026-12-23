// src/f4staging/f4blk_1401c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1401c2420
namespace f4m_1401c2420 {
class NiNode;
class NiObjectNET;
class NiAVObject;
class BSLight;
class NiLight;
template <class T> class NiPointer;
class TESObjectREFR;
class BipedAnim;

enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);
    T* pPtr;
    operator bool() const { return pPtr != 0; }
};

class TESObjectLIGH
{
public:
    NiLight* GenDynamic(TESObjectREFR* apRefr, NiAVObject* apNode, bool abA, bool abB, bool abC, NiPointer<BSLight>* apOut, float afFade, bool abD);
};

class TESBoundObject
{
public:
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
};

struct BIPOBJECT
{
    TESBoundObject* pParent;        // 0x00
    char pad08[0x58 - 0x8];
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    bool Flag() const { return (iFlags >> 4) & 1; }
    char pad00[0x18];
    uint32_t iFlags;                // 0x18
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped();
    static bool AddAddonNodes(NiNode* apNode);
};

class BipedAnim
{
public:
    static void AddAddonNodes(NiNode* apClonedFrom, NiNode* apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped);

    int refCount;
    int pad04;
    NiNode* pRoot;                  // 0x08
    BIPOBJECT object[42];           // 0x10
};

// src: PC_PDB_2019 0x1401c2420
void BipedAnim::AddAddonNodes(NiNode* apClonedFrom, NiNode* apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester, BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& apBiped)
{
    BSXFlags* xflags = BSXFlags::Find((NiObjectNET*)apClonedFrom);
    if (xflags)
    {
        if (apRequester && aeAttachmentType != BIPED_OBJECT_NONE)
        {
            if (!apBiped)
                apBiped = apRequester->GetBiped();
            if (apBiped)
            {
                TESBoundObject* parent = apBiped.pPtr->object[aeAttachmentType].pParent;
                if (parent && parent->formType == 0x22)
                    ((TESObjectLIGH*)parent)->GenDynamic(apRequester, (NiAVObject*)apNode, true, true, false, 0, 0.0f, false);
            }
        }
        if (xflags->Flag())
            TESObjectREFR::AddAddonNodes(apNode);
    }
}
}   // namespace f4m_1401c2420

// @f4 0x1401c2510
namespace f4m_1401c2510 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t);
extern uint8_t DAT_146721908[];

int64_t * FUN_1401c2510(int64_t *argument1)



{

  int64_t *value1;

  int64_t value2;

  int64_t *value3;

  

  if (argument1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x40)))();

    if (value2 != 0) {

      value1 = (int64_t *)argument1[0x27];

      value3 = (int64_t *)0x0;

      if (value1 != (int64_t *)0x0) {

        value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1));

        if (value2 == reinterpret_cast<uintptr_t>(DAT_146721908)) {

          value3 = value1;

        }

      }

      return value3;

    }

  }

  return (int64_t *)0x0;

}
}   // namespace f4m_1401c2510

// @f4 0x1401c2570
namespace f4m_1401c2570 {
class NiRTTI;
extern NiRTTI DAT_146721908;

class NiObject
{
public:
    virtual void v00(); virtual void v01();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void* IsGeometry();

    char pad8[0x28];
    uint64_t m_uiFlags;
};

class NiAVObject : public NiObject
{
public:
    char pad38[0x138 - 0x38];
    NiObject* m_spSkinInstance;
};

namespace BipedAnim {
NiObject* GetSkinBipedObject(NiAVObject* apObj);

// src: PC_PDB_2019 0x1401c2570
NiObject* GetSkinBipedObject(NiAVObject* apObj)
{
    if (!apObj || !apObj->IsGeometry())
        return 0;
    NiObject* pSkin = apObj->m_spSkinInstance;
    if (!pSkin || pSkin->GetRTTI() != &DAT_146721908)
        return 0;
    if ((pSkin->m_uiFlags & 0x400) > 0 || (pSkin->m_uiFlags & 0x200000) > 0)
        return pSkin;
    return 0;
}
}
}   // namespace f4m_1401c2570

// @f4 0x1401c25e0
namespace f4m_1401c25e0 {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();
};

template <class T>
struct NiTObjectArray
{
    const void* const* vtable;
    T* data;
    uint16_t capacity;
    uint16_t size;

    uint16_t GetSize() const { return size; }
    T GetAt(uint32_t index) const { return data[index]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk08[0x118];
    NiTObjectArray<NiAVObject*> children;
};

void* FUN_1401c2570(NiAVObject* object);

// Collects flag 2 for every object in the subtree that FUN_1401c2570 accepts.
uint32_t FUN_1401c25e0(NiAVObject* object)
{
    if (!object)
        return 0;
    uint32_t result = 0;
    if (FUN_1401c2570(object))
        result = 2;
    NiNode* node = object->IsNode();
    if (node)
    {
        for (uint32_t i = 0; i < node->children.GetSize(); ++i)
            result |= FUN_1401c25e0(node->children.GetAt(i));
    }
    return result;
}
}   // namespace f4m_1401c25e0

// @f4 0x1401c2670
namespace f4m_1401c2670 {
void FUN_1401c6c50(void* apThis, bool** appResult);

bool FUN_1401c2670(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	FUN_1401c6c50(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_1401c2670

// @f4 0x1401c26a0
namespace f4m_1401c26a0 {
void FUN_1401c6930(void* object, uint64_t** output);

uint64_t FUN_1401c26a0(void* object)
{
    uint64_t result = 0;
    uint64_t* resultPointer = &result;
    FUN_1401c6930(object, &resultPointer);
    return result;
}
}   // namespace f4m_1401c26a0

// @f4 0x1401c2dd0
namespace f4m_1401c2dd0 {
struct Block64 {  // src: reasoned
    uint64_t u0, u1, u2, u3, u4, u5, u6, u7;
};

struct TESNPC {  // src: RTTI
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    Block64 blk020;
    Block64 blk060;
    Block64 blk0a0;
    Block64 blk0e0;
    Block64 blk120;
    Block64 blk160;
    Block64 blk1a0;
    Block64 blk1e0;
    Block64 blk220;
    Block64 blk260;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint32_t unk2c8;
    uint16_t unk2cc;
    uint8_t unk2ce;
    int8_t unk2cf;
};

struct ArgTag {  // src: reasoned
    int32_t value;
};

extern int32_t DAT_1436e5538[];

int32_t FUN_1403f5f00(void* ctx, const TESNPC* npc, ArgTag flag);

int32_t FUN_1401c2dd0(void* ctx, const TESNPC* npc, ArgTag flag) {  // src: reasoned
    if (npc && npc->formType == 0x2b) {
        if (flag.value != 0) {
            return FUN_1403f5f00(ctx, npc, flag);
        }
        return DAT_1436e5538[npc->unk2cf];
    }
    if (flag.value != 0) {
        return FUN_1403f5f00(ctx, npc, flag);
    }
    return 0x20;
}
}   // namespace f4m_1401c2dd0

// @f4 0x1401c2e20
namespace f4m_1401c2e20 {
extern uint32_t FUN_1403f5f00(void *object);
struct ObjectEqualityResult {
  ObjectEqualityResult(void *object, void *, uint32_t expected);
  uint32_t equal;
};

// src: reasoned construction of an object-property equality result.
ObjectEqualityResult::ObjectEqualityResult(void *object, void *,
                                           uint32_t expected)
    : equal(expected == FUN_1403f5f00(object)) {}
}   // namespace f4m_1401c2e20
