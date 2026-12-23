// src/f4staging/f4blk_141c00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141c05190
namespace f4m_141c05190 {
// src: PC_PDB_2019 0x141c05190 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts, virtual slots)
class NiOBBRoot;
class NiAVObject;
class NiPick;

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 DAT_145c08da0;

// src: PDB 1.10.155 (members, constructor and its parameter)
class NiOBBox
{
public:
    // An empty box: both centres at the origin, the axes and extents of the model and world boxes zero. The memset
    // destinations are untyped, as the game's code shows: each block is zeroed on its own.
    NiOBBox(NiOBBRoot* pRoot = 0) : m_center(DAT_145c08da0), m_wCenter(DAT_145c08da0), m_pRoot(pRoot)
    {
        memset((void*)m_basis, 0, sizeof(m_basis));
        memset((void*)m_extent, 0, sizeof(m_extent));
        memset((void*)m_wBasis, 0, sizeof(m_wBasis));
        memset((void*)m_wExtent, 0, sizeof(m_wExtent));
    }

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PDB 1.10.155 (members, the default constructor, virtual slots 0 to 4 and their names)
class NiOBBNode
{
public:
    NiOBBNode();
    virtual ~NiOBBNode();

    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode*, NiAVObject*, NiAVObject*, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode*, NiAVObject*, NiAVObject*, NiAVObject*, NiAVObject*, int, int, unsigned int,
                               unsigned int, bool&);
    virtual int FindIntersections(const NiPoint3&, const NiPoint3&, NiPick&, bool&, NiAVObject*, unsigned int);

private:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// A node of a bounding-box tree with an empty box, no children and no change stamp yet.
NiOBBNode::NiOBBNode() : m_pLeft(0), m_pRight(0), m_uiChangeStamp(0)
{
}
}   // namespace f4m_141c05190

// @f4 0x141c05240
namespace f4m_141c05240 {
// src: PC_PDB_2019 0x141c05240 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts)
class NiOBBRoot;

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 DAT_145c08da0;

// src: PDB 1.10.155 (members, constructor and its parameter)
class NiOBBox
{
public:
    NiOBBox(NiOBBRoot* pRoot = 0);

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// An empty box: both centres at the origin, the axes and extents of the model and world boxes zero. The memset
// destinations are untyped, as the game's code shows: each block is zeroed on its own.
NiOBBox::NiOBBox(NiOBBRoot* pRoot) : m_center(DAT_145c08da0), m_wCenter(DAT_145c08da0), m_pRoot(pRoot)
{
    memset((void*)m_basis, 0, sizeof(m_basis));
    memset((void*)m_extent, 0, sizeof(m_extent));
    memset((void*)m_wBasis, 0, sizeof(m_wBasis));
    memset((void*)m_wExtent, 0, sizeof(m_wExtent));
}
}   // namespace f4m_141c05240

// @f4 0x141c052d0
namespace f4m_141c052d0 {
// Scalar deleting destructor of NiOBBNode. src: RTTI (??_7NiOBBNode@@6B@, vftable slot 0).
extern "C" {
    extern int  DAT_1438cce00;
    extern char DAT_1438cc980;
    void FUN_141b0f450(void* heap, int* flag);
    void FUN_141b0f2e0(void* heap, void* block, bool aligned);
}

// Owned child node: slot 0 is the scalar deleting destructor. src: RTTI
struct IBoundsNode {
    virtual ~IBoundsNode();
};

class NiOBBNode {
public:
    virtual ~NiOBBNode()
    {
        if (m_firstChild) {
            delete m_firstChild;
            if (m_secondChild)
                delete m_secondChild;
        }
    }

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

private:
    int unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24;
    int unk28, unk2C, unk30, unk34, unk38, unk3C, unk40, unk44;
    int unk48, unk4C, unk50, unk54, unk58, unk5C, unk60, unk64;
    int unk68, unk6C, unk70, unk74, unk78, unk7C, unk80, unk84;
    IBoundsNode* m_firstChild;   // 0x88
    IBoundsNode* m_secondChild;  // 0x90
};

NiOBBNode g_node;
}   // namespace f4m_141c052d0

// @f4 0x141c053f0
namespace f4m_141c053f0 {
class NiOBBNode;

bool FUN_141c053f0(const NiOBBNode*)
{
    return false;
}
}   // namespace f4m_141c053f0

// @f4 0x141c05400
namespace f4m_141c05400 {
struct Obj {
    char m_pad[0x98];
    int m_value;
};

void FUN_141c05400(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_141c05400

// @f4 0x141c05410
namespace f4m_141c05410 {
// mov qword ptr [rcx + 0x78], rdx. // src: reasoned name

void FUN_141c05410(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x78) = a2;
}
}   // namespace f4m_141c05410

// @f4 0x141c05420
namespace f4m_141c05420 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141c07eb0(void*);

void FUN_141c05420(Object* apArg1)
{
    FUN_141c07eb0(&apArg1->m8);
}
}   // namespace f4m_141c05420

// @f4 0x141c05b50
namespace f4m_141c05b50 {
struct Bounds
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int FUN_141c08120(Bounds* other);
    void FUN_141c07eb0(void* p);
};

struct CollisionNode
{
    virtual bool vfn0();
    virtual bool vfn1();
    virtual bool vfn2(void* a, void* b, void* c, unsigned d, unsigned e, int f, int g);
    Bounds sub;
    void* unk80;
    void* unk84;
    int unk88;
    bool S_try(void* p, void* a2, void* a3, unsigned a4, unsigned n, int k1, int k2)
    {
        return vfn2(p, a2, a3, a4, n, k1, k2);
    }
    bool FUN_141c05b50(CollisionNode* other, unsigned char* a2, unsigned char* a3, unsigned a4, unsigned count, int k1,
                      int k2);
};

bool CollisionNode::FUN_141c05b50(CollisionNode* other, unsigned char* pDataA, unsigned char* pDataB, unsigned a4,

                                  unsigned count, int k1, int k2)

{

    if (k1 != unk88)

    {

        sub.FUN_141c07eb0(pDataA + 0x70);

        unk88 = k1;

    }

    if (k2 != other->unk88)

    {

        other->sub.FUN_141c07eb0(pDataB + 0x70);

        other->unk88 = k2;

    }

    if (!sub.FUN_141c08120(&other->sub))

        return false;

    if (other->vfn1() || count == 0 || (!other->unk80 && !other->unk84))

        return true;

    return S_try(other->unk80, pDataA, pDataB, a4, count - 1, k1, k2) ||

           S_try(other->unk84, pDataA, pDataB, a4, count - 1, k1, k2);

}
}   // namespace f4m_141c05b50

// @f4 0x141c05ca0
namespace f4m_141c05ca0 {
struct Transform;
struct Body {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    Transform* unused;
};
struct Bounds {
    float field00;
    float field04;
    float field08;
    float field0c;
    float field10;
    float field14;
    float field18;
    float field1c;
    float field20;
    float field24;
    float field28;
    float field2c;
    float field30;
    float field34;
    float field38;
    float field3c;
    float field40;
    float field44;
    float field48;
    float field4c;
    float field50;
    float field54;
    float field58;
    float field5c;
    float field60;
    float field64;
    float field68;
    float field6c;
    float field70;
    float field74;
    float field78;
    float field7c;
    void FUN_141c07eb0(const Transform& transform);
    int FUN_141c08120(const Bounds& other);
};
struct Node {
    virtual void slot0();
    virtual bool isLeaf();
    virtual void slot2();
    virtual int FUN_141c05ca0(Node* other,void* a1,void* a2,Body* bodyA,Body* bodyB,int a5,int depth,int stampA,int stampB,void* a9);
    int FUN_141c07460(Node*,void*,void*,Body*,Body*,void*);
    int FUN_141c04fe0(Node*,void*,void*,Body*,Body*,void*);
    Bounds bounds;
    Node* childA;
    Node* childB;
    int stamp;
};
int Node::FUN_141c05ca0(Node* other,void* a1,void* a2,Body* bodyA,Body* bodyB,int a5,int depth,int stampA,int stampB,void* a9)
{
    if(stampA!=stamp) {bounds.FUN_141c07eb0(*reinterpret_cast<Transform*>(&bodyA->unused));stamp=stampA;}
    if(stampB!=other->stamp) {other->bounds.FUN_141c07eb0(*reinterpret_cast<Transform*>(&bodyB->unused));other->stamp=stampB;}
    if(!bounds.FUN_141c08120(other->bounds))return 0;
    if(!other->isLeaf()) {
        if(depth && (other->childA || other->childB)) {
            int result=FUN_141c05ca0(other->childA,a1,a2,bodyA,bodyB,a5,depth-1,stampA,stampB,a9);
            if(result>=1)return result;
            result=FUN_141c05ca0(other->childB,a1,a2,bodyA,bodyB,a5,depth-1,stampA,stampB,a9);
            if(result>=1)return result;
            return 0;
        }
        return FUN_141c04fe0(other,a1,a2,bodyA,bodyB,a9);
    }
    if(a5<0 && depth<0)return FUN_141c07460(other,a1,a2,bodyA,bodyB,a9);
    return FUN_141c04fe0(other,a1,a2,bodyA,bodyB,a9);
}
}   // namespace f4m_141c05ca0
