// src/f4staging/f4blk_141f70000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f73b70
namespace f4m_141f73b70 {
enum hkbNodeType { HKB_NODE_TYPE_REVERSE_SPINE = 0x78 };

class hkbNode : public hkReferencedObject {
public:
    char pad_hkbNode[0x50 - sizeof(hkReferencedObject)];
    hkbNode(hkbNodeType type);
};

class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkBool m_enable;
    char pad51[7];
    hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}
};

unsigned char* InitializeFields0And8And10_141f73a20(unsigned char* p);

struct Spring_f73b70 {
    unsigned char m_data[0x18];
    Spring_f73b70() {
        InitializeFields0And8And10_141f73a20(m_data);
    }
};

class BSReverseSpineTwistModifier : public hkbModifier {
public:
    hkBool m_58;
    char pad59;
    hkInt16 m_5a;
    hkInt16 m_5c;
    char pad5e[2];
    hkVector4f m_60;
    hkQuaternionf m_70;
    hkInt16 m_80;
    char pad82[14];
    hkVector4f m_90;
    hkQuaternionf m_a0;
    hkInt16 m_b0;
    char padb2[2];
    float m_b4;
    float m_b8;
    float m_bc;
    float m_c0;
    float m_c4;
    float m_c8;
    int m_cc;
    Spring_f73b70 m_d0;
    hkArray<int> m_e8;

    BSReverseSpineTwistModifier();
    virtual ~BSReverseSpineTwistModifier();
};

BSReverseSpineTwistModifier::BSReverseSpineTwistModifier()
    : hkbModifier(HKB_NODE_TYPE_REVERSE_SPINE)
    , m_58(true)
    , m_5a(-1)
    , m_5c(-1)
    , m_60(0.0f, 0.0f, 0.0f, 0.0f)
    , m_70(0.0f, 0.0f, 0.0f, 1.0f)
    , m_80(-1)
    , m_90(0.0f, 0.0f, 0.0f, 0.0f)
    , m_a0(0.0f, 0.0f, 0.0f, 1.0f)
    , m_b0(-1)
    , m_b4(400.0f)
    , m_b8(80.0f)
    , m_bc(30.0f)
    , m_c0(30.0f)
    , m_c4(90.0f)
    , m_c8(90.0f)
    , m_cc(0)
{
}
}   // namespace f4m_141f73b70

// @f4 0x141f73cd0
namespace f4m_141f73cd0 {
// src: PC_PDB_2019 0x141f741a0
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class HavokReference{public:static unsigned ReferenceCount(long bits){return (unsigned short)bits;}virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);PackedReferenceCount finalCount;finalCount.bits=after;if(finalCount.fields.references==0)DeleteThis();}}};
class hkaSkeleton:public HavokReference{public:void*f10;short*parents;int parentCount;unsigned unk24;void*f28;void*f30;void*referencePose;};
template<class T>class hkRefPtr{public:T*p;hkRefPtr(T*value=0):p(value){if(p)p->Add();}hkRefPtr(const hkRefPtr&other){if(other.p)other.p->Add();p=other.p;}~hkRefPtr(){if(p)p->Drop();}};
class hkbCharacterSetup{public:void*f0;void*f8;void*f10;void*f18;hkRefPtr<hkaSkeleton>m_skeleton;};class hkbCharacter{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70; hkbCharacterSetup*m_setup;};
class hkbContext{public:hkbCharacter*m_character;};
extern unsigned char DAT_14382a4d0;void FUN_1414d7140(unsigned*,void*,void*,int,int);void FUN_1414d7200(void*,void*,int);
struct ShortArray{short*data;int size,capacity;void Append(short value){if(size==(capacity&0x3fffffff))FUN_1414d7200(&DAT_14382a4d0,this,2);data[size++]=value;}};
class BSReverseSpineTwistModifier{public:virtual void activate(const hkbContext&);void*unk8;void*unk10;void*unk18;void*unk20;void*unk28;void*unk30;void*unk38;void*unk40;void*unk48;void*unk50;bool m_isAdditive;unsigned char unk59;short m_COMIndex,m_Bone0Index;unsigned short unk5e;float m_Bone0Translate[4],m_Bone0Rotate[4];short m_Bone1Index;unsigned short unk82;unsigned unk84;void*unk88;float m_Bone1Translate[4],m_Bone1Rotate[4];short m_Bone2Index;unsigned short unkb2;float m_RunSpeed,m_WalkSpeed,m_MaxZRotationRun,m_MaxZRotationWalk,m_MaxTurnDeltaRun,m_MaxTurnDeltaWalk,m_IN_Speed;float m_SpringZ[6];ShortArray m_parentOfBone0ToCOMIndices;};
// src: PC_PDB_2019 0x141f73cd0
void BSReverseSpineTwistModifier::activate(const hkbContext&context){unsigned result;hkaSkeleton*skeleton=(context.m_character&&context.m_character->m_setup?context.m_character->m_setup->m_skeleton:hkRefPtr<hkaSkeleton>()).p;if(skeleton){int count=skeleton->parentCount;if(m_COMIndex>=0&&m_Bone0Index>=0&&m_Bone1Index>=0&&m_Bone2Index>=0&&m_COMIndex<count&&m_Bone0Index<count&&m_Bone1Index<count&&m_Bone2Index<count){int parent=skeleton->parents[m_Bone0Index];ShortArray&array=m_parentOfBone0ToCOMIndices;int cap=array.capacity&0x3fffffff;if(cap<count)FUN_1414d7140(&result,&DAT_14382a4d0,&array,count<cap*2?cap*2:count,2);while(parent!=m_COMIndex&&parent>-1){if(array.size==(array.capacity&0x3fffffff))FUN_1414d7200(&DAT_14382a4d0,&array,2);array.data[array.size++]=(short)parent;parent=skeleton->parents[parent];}}}}
}   // namespace f4m_141f73cd0
