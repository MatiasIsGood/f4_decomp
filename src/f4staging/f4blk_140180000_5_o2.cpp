// src/f4staging/f4blk_140180000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140185020
namespace f4m_140185020 {
class Unknown140185020Node;
class Unknown140185020Leaf;

// A scene-graph object: slot 4 returns it as a node with children, slot 8 as a leaf.
class Unknown140185020Object {
public:
    virtual ~Unknown140185020Object();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Unknown140185020Node* AsNode();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual Unknown140185020Leaf* AsLeaf();
};

typedef unsigned short ChildCount;
typedef Unknown140185020Object* ChildPointer;

// A node with an array of children and a 16-bit child count.
class Unknown140185020Node {
public:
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
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    ChildPointer* unk128;
    short unk130;
    ChildCount unk132;
};

// Called for every leaf; a result of 1 stops the walk.
int FUN_140183b50(void* context, Unknown140185020Leaf* leaf);

// Visits every leaf under object; stops as soon as a visit returns 1.
int FUN_140185020(Unknown140185020Object* object, void* context)
{
    int result = 0;
    if (object) {
        Unknown140185020Leaf* leaf = object->AsLeaf();
        if (leaf) {
            result = FUN_140183b50(context, leaf);
        } else {
            Unknown140185020Node* node = object->AsNode();
            if (node) {
                unsigned int count = node->unk132;
                for (unsigned int i = 0; i < count && result != 1; ++i) {
                    Unknown140185020Object* child = node->unk128[i];
                    result = FUN_140185020(child, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140185020

// @f4 0x1401850e0
namespace f4m_1401850e0 {
struct Node_1401850e0;
struct Leaf_1401850e0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401850e0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401850e0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401850e0* AsLeaf();
};

struct Node_1401850e0 {
    uint8_t unk00[0x128];
    Object_1401850e0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_140183ac0(void* visitor, Leaf_1401850e0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1401850e0(Object_1401850e0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401850e0* leaf = object->AsLeaf()) {
            result = FUN_140183ac0(visitor, leaf);
        } else if (Node_1401850e0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401850e0* child = node->children[i];
                result = FUN_1401850e0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401850e0

// @f4 0x1401851f0
namespace f4m_1401851f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401851f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401851f0

// @f4 0x140185210
namespace f4m_140185210 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140185210(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140185210

// @f4 0x140185230
namespace f4m_140185230 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140185230(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140185230

// @f4 0x140185310
namespace f4m_140185310 {
extern "C" void FUN_140185520(void* self);
extern "C" void* DAT_142c5b000;

struct BSTCommonStaticMessageQueue_140185310 {
    void* vtable;
    uint8_t unk08[0x2078];
    void* unk2080;
};

extern "C" BSTCommonStaticMessageQueue_140185310* FUN_140185310(BSTCommonStaticMessageQueue_140185310* self)
{
    void* inner = reinterpret_cast<uint8_t*>(self) + 0x80;
    self->vtable = &DAT_142c5b000;
    if (inner != nullptr) {
        FUN_140185520(inner);
        self->unk2080 = inner;
    } else {
        self->unk2080 = nullptr;
    }
    return self;
}
}   // namespace f4m_140185310

// @f4 0x1401853b0
namespace f4m_1401853b0 {
uint64_t FUN_14072e470(uint8_t, uint64_t);

extern unsigned char DAT_142c5b700[];

uint64_t FUN_1401853b0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5b700);
    FUN_14072e470(2, arg1);
    return arg1;
}
}   // namespace f4m_1401853b0

// @f4 0x140185500
namespace f4m_140185500 {
void FUN_140185520(void* apThis);

void* FUN_140185500(void* apThis)
{
	FUN_140185520(apThis);
	return apThis;
}
}   // namespace f4m_140185500

// @f4 0x140185520
namespace f4m_140185520 {
class BGSDecalManager {
public:
    struct PendingSkinnedDecal {
        void* geometry;
        void* decal;
        unsigned char parameters[8];
        PendingSkinnedDecal() : geometry(0), decal(0) {}
    };
};
extern void FUN_140186f80(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    __declspec(align(64)) T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    __declspec(align(128)) Queue Queued;
    Queue Free;
    ObjQueueBase();
};
typedef PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0> PointerQueue;

template <>
// src: PC_PDB_2019 0x140185520
ObjQueueBase<PointerQueue, BGSDecalManager::PendingSkinnedDecal, 128, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 128; ++i)
        FUN_140186f80(&Free, &ObjectA[i]);
}
}
}   // namespace f4m_140185520

// @f4 0x140185710
namespace f4m_140185710 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* FUN_140185710();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140185710()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_140185710

// @f4 0x140185760
namespace f4m_140185760 {
extern "C" {
    extern void* DAT_142c556f0[];
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void __fastcall FUN_14010a0a0();
}

struct _140185760_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140185760_Coll* DAT_145b5be58;

struct _140185760_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _140185760_Setting(void* a2, uint32_t a3);
};

_140185760_Setting::_140185760_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(DAT_142c556f0)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Register(this);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_140185760

// @f4 0x1401857e0
namespace f4m_1401857e0 {
extern "C" {
    extern void* DAT_142c556f0[];
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern void __fastcall FUN_14010a0a0();
}

struct _1401857e0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _1401857e0_Coll* DAT_145b5be58;

struct _1401857e0_Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    _1401857e0_Setting(void* a2, uint32_t a3);
};

_1401857e0_Setting::_1401857e0_Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(DAT_142c556f0)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Register(this);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_1401857e0

// @f4 0x140185860
namespace f4m_140185860 {
struct BoundsVTable;

struct Point3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) AlignedPoint3
{
    Point3 position;
};

struct __declspec(align(16)) MultiBoundShape
{
    const BoundsVTable* vtable;
    uint32_t referenceCount;
    uint64_t boundFlags;
    uint32_t updateCount;
};

struct MultiBoundBox : MultiBoundShape
{
    AlignedPoint3 center;
    AlignedPoint3 extent;
};

extern const BoundsVTable DAT_142c5b038;
void FUN_141cc2c50(MultiBoundShape* bounds);

MultiBoundBox* FUN_140185860(MultiBoundBox* box, const Point3& center, const Point3& extent)
{
    FUN_141cc2c50(box);
    box->vtable = &DAT_142c5b038;
    box->center.position = center;
    box->extent.position = extent;
    return box;
}
}   // namespace f4m_140185860

// @f4 0x1401858c0
namespace f4m_1401858c0 {
// A 3x3 rotation stored as three 16-byte rows.  src: modding community
__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];
};

extern const void* DAT_142c5b038[];  // BSMultiBoundAABB vtable  src: RTTI
extern const void* DAT_142c5b1d8[];  // BSMultiBoundOBB vtable  src: RTTI

void FUN_141cc2c50(void* shape);

// An oriented bounding box for a multibound.  src: RTTI
struct BSMultiBoundOBB
{
    const void* const* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    NiPoint3 center;
    float unk2c;
    NiPoint3 size;
    float unk3c;
    NiMatrix3 rotation;

    BSMultiBoundOBB* FUN_1401858c0(const NiPoint3& boxCenter, const NiPoint3& boxSize, const NiMatrix3& boxRotation);
};

// Builds the box: the shape base, then the axis-aligned part (center and size), then the rotation.
BSMultiBoundOBB* BSMultiBoundOBB::FUN_1401858c0(const NiPoint3& boxCenter, const NiPoint3& boxSize, const NiMatrix3& boxRotation)
{
    FUN_141cc2c50(this);
    vtable = DAT_142c5b038;
    center.x = boxCenter.x;
    center.y = boxCenter.y;
    center.z = boxCenter.z;
    size.x = boxSize.x;
    size.y = boxSize.y;
    size.z = boxSize.z;
    vtable = DAT_142c5b1d8;
    _mm_store_ps(rotation.entry[0], _mm_load_ps(boxRotation.entry[0]));
    _mm_store_ps(rotation.entry[1], _mm_load_ps(boxRotation.entry[1]));
    _mm_store_ps(rotation.entry[2], _mm_load_ps(boxRotation.entry[2]));
    return this;
}
}   // namespace f4m_1401858c0

// @f4 0x140185950
namespace f4m_140185950 {
struct Object;
struct BSTempEffectScreenSpaceDecal;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
    uint8_t pada0[0x2d];
    unsigned char mcd; // +0xcd
    uint8_t padce[0xe];
    float mdc; // +0xdc
};

struct BSTempEffectScreenSpaceDecal
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    Object4* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142c5b508[];
extern void* DAT_146721b70;
void FUN_14072e570(void*, void*, float);
void FUN_14280fa80(void*, void*);

void* FUN_140185950(BSTempEffectScreenSpaceDecal* apThis, Object3* apDecal, Object* arDecalData)
{
    FUN_14072e570(apThis, arDecalData->m98, arDecalData->mdc);
    apThis->m0 = DAT_142c5b508;
    apThis->m30 = arDecalData->mcd;
    (&apThis->m38)[0] = 0;
    FUN_14280fa80(DAT_146721b70, apDecal);
    if ((void*)apThis->m38 != (void*)apDecal)
    {
        Object4* value5 = apThis->m38;
        if (apDecal != 0)
        {
            void* value4 = apThis->m38;
            _InterlockedIncrement((long*)&apDecal->m8);
            value5 = (Object4*)value4;
        }
        apThis->m38 = (Object4*)apDecal;
        if (value5 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value5->m8);
            if (count0 == 0)
            {
                value5->vf1();
            }
        }
    }
    return apThis;
}
}   // namespace f4m_140185950

// @f4 0x1401859f0
namespace f4m_1401859f0 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned char u30;
	char pad31[0x7];
	unsigned __int64 u38;
};
extern void* DAT_142c5b508[];
void FUN_14072e530(Object* apThis);

Object* FUN_1401859f0(Object* apThis)
{
	FUN_14072e530(apThis);
	apThis->pVtable = DAT_142c5b508;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_1401859f0

// @f4 0x140185a20
namespace f4m_140185a20 {
// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// One row of a rotation.  src: reasoned (four floats, as CommonLibF4's NiMatrix3 rows)
struct NiMatrixRow {
    NiMatrixRow& operator=(const NiMatrixRow& row)
    {
        Set(row.x, row.y, row.z, row.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};
// A rotation: three rows of four floats.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& mat)
    {
        for (int i = 0; i < 3; ++i)
            rows[i] = mat.rows[i];
        return *this;
    }
    NiMatrixRow rows[3];
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (Gamebryo)
class NiColor {
public:
    NiColor() : r(0), g(0), b(0) {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    float r;
    float g;
    float b;
};
// NiPoint3::ZERO and NiMatrix3::IDENTITY.  src: modding community (Gamebryo)
extern const NiPoint3 DAT_145c08da0;
extern const NiMatrix3 DAT_143848810;

// A handle to a reference.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct RefHandle {
    RefHandle() : iHandle(0) {}
    RefHandle& operator=(const RefHandle& other) { iHandle = other.iHandle; return *this; }
    uint32_t iHandle;
};
// The empty handle.  src: reasoned
extern const RefHandle DAT_1438cce04;
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};
class NiAVObject;

class NiNode;
class BGSTextureSet;
class TESObjectCELL;
// What a new decal is placed on and how it looks.  src: PC_PDB_2019 (class name, field names and types; NiPoint3A
// written as NiPoint3 and its padding)
class DECAL_CREATION_DATA {
public:
    // src: PC_PDB_2019 (bound name)
    DECAL_CREATION_DATA();

    NiMatrix3 kProjection;                 // +00
    NiPoint3 pOrigin;                      // +30
    float fOriginPad;
    NiPoint3 pDirection;                   // +40
    float fDirectionPad;
    NiPoint3 pSurfaceNormal;               // +50
    float fSurfaceNormalPad;
    RefHandle hObjRefr;                    // +60
    NiPointer<NiAVObject> spAVObj;         // +68
    NiNode* pClone;                        // +70
    BGSTextureSet* pTexSet;                // +78
    BGSTextureSet* pTexSet2;               // +80
    int iIndex;                            // +88
    float fDecalWidth;                     // +8C
    float fDecalHeight;                    // +90
    float fDecalDepth;                     // +94
    TESObjectCELL* pParentCell;            // +98
    float fParallaxOcclusionScale;         // +A0
    NiNode* pSkinnedDecalNode;             // +A8
    float fSpecular;                       // +B0
    float fDecalEpsilon;                   // +B4
    float fPlacementRadius;                // +B8
    NiColor fVertexColor;                  // +BC
    unsigned int iBodyParts;               // +C8
    unsigned char cSubTex;                 // +CC
    bool bPermanent;                       // +CD
    bool bParallaxOcclusionShadows;        // +CE
    bool bAlphaTesting;                    // +CF
    bool bAlphaBlending;                   // +D0
    bool bMultiplicativeBlending;          // +D1
    unsigned char ucParallaxOcclusionMaxPasses;   // +D2
    bool bModelSpace;                      // +D3
    bool bForceFade;                       // +D4
    bool bTwoSided;                        // +D5
    bool bPreprocessed;                    // +D6
    bool bManualSaveLoad;                  // +D7
    unsigned int uiSceneGraphIndex;        // +D8
    float fDecalLifetime;                  // +DC
    bool bDynamic;                         // +E0
    bool bUseGbufferNormal;                // +E1
};

// Builds empty decal data: no reference or object, the identity projection, white, and the default sizes.
// src: PC_PDB_2019 0x140185a20
DECAL_CREATION_DATA::DECAL_CREATION_DATA()
{
    pOrigin = DAT_145c08da0;
    pDirection = DAT_145c08da0;
    pSurfaceNormal = DAT_145c08da0;
    hObjRefr = DAT_1438cce04;
    pClone = 0;
    pTexSet = 0;
    pTexSet2 = 0;
    iIndex = -1;
    fDecalWidth = 0;
    fDecalHeight = 0;
    fDecalDepth = 0;
    kProjection = DAT_143848810;
    fVertexColor = NiColor(1.0f, 1.0f, 1.0f);
    cSubTex = 0;
    bPermanent = false;
    bParallaxOcclusionShadows = true;
    bAlphaTesting = true;
    pParentCell = 0;
    fParallaxOcclusionScale = 0;
    bMultiplicativeBlending = false;
    ucParallaxOcclusionMaxPasses = 0;
    bModelSpace = false;
    bForceFade = false;
    pSkinnedDecalNode = 0;
    bAlphaBlending = false;
    fSpecular = 4.0f;
    fDecalEpsilon = 15.0f;
    fPlacementRadius = 16.0f;
    bTwoSided = false;
    bPreprocessed = false;
    iBodyParts = 0;
    bManualSaveLoad = false;
    uiSceneGraphIndex = 0;
    fDecalLifetime = 30.0f;
    bDynamic = false;
    bUseGbufferNormal = true;
}
}   // namespace f4m_140185a20

// @f4 0x140185c10
namespace f4m_140185c10 {
extern uint8_t DAT_1436d86a0;

uint64_t FUN_140185c10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0;
    const uint8_t value4 = DAT_1436d86a0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = (static_cast<uint8_t>(static_cast<uint32_t>(value4)) | static_cast<uint8_t>(arg3));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0xd8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(value6 > 0);
    return arg1;
}
}   // namespace f4m_140185c10

// @f4 0x140185c40
namespace f4m_140185c40 {
struct DispatchObject140185c40 { const void* dispatch; };
extern const char DAT_142c5afb8[];

DispatchObject140185c40* FUN_140185c40(DispatchObject140185c40* self)
{
    self->dispatch = DAT_142c5afb8;
    return self;
}
}   // namespace f4m_140185c40

// @f4 0x140185c50
namespace f4m_140185c50 {
// Three floats.
struct Point3_140185c50
{
	float m_x;  // 00
	float m_y;  // 04
	float m_z;  // 08
};

// Makes a point of the three coordinates (returned by value).
Point3_140185c50 FUN_140185c50(float a_x, float a_y, float a_z)
{
	Point3_140185c50 result;
	result.m_x = a_x;
	result.m_y = a_y;
	result.m_z = a_z;
	return result;
}
}   // namespace f4m_140185c50

// @f4 0x140185c70
namespace f4m_140185c70 {
// Copies a pair of counted references and a 32-bit value from a_source, adding a reference to each object.

class RefCounted
{
public:
	virtual void Unk00();

	long refCount;  // 08
};

struct CountedRef
{
	void Assign(const CountedRef& a_rhs)
	{
		ptr = a_rhs.ptr;
		RefCounted* object = a_rhs.ptr;
		if (object)
			_InterlockedIncrement(&object->refCount);
		ptr = object;
	}

	RefCounted* ptr;  // 00
};

struct RefPair
{
	RefPair* FUN_140185c70(const RefPair& a_source);

	CountedRef first;   // 00
	CountedRef second;  // 08
	uint32_t value;     // 10
};

RefPair* RefPair::FUN_140185c70(const RefPair& a_source)
{
	first.Assign(a_source.first);
	second.Assign(a_source.second);
	value = a_source.value;
	return this;
}
}   // namespace f4m_140185c70

// @f4 0x140185cb0
namespace f4m_140185cb0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140185cb0(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_140185cb0

// @f4 0x140185cc0
namespace f4m_140185cc0 {
// Returns the object itself.
void* FUN_140185cc0(void* self) { return self; }
}   // namespace f4m_140185cc0

// @f4 0x140185cd0
namespace f4m_140185cd0 {
struct Matrix4x4
{
    __m128 rows[4];
};

Matrix4x4* FUN_140185cd0(Matrix4x4* result, const __m128& source1, const __m128& source2, const __m128& source3, const __m128& source4)
{
    result->rows[0] = source1;
    result->rows[1] = source2;
    result->rows[2] = source3;
    result->rows[3] = source4;
    return result;
}
}   // namespace f4m_140185cd0

// @f4 0x140185d00
namespace f4m_140185d00 {
// Returns the object itself.
void* FUN_140185d00(void* self) { return self; }
}   // namespace f4m_140185d00

// @f4 0x140185d10
namespace f4m_140185d10 {
struct BGSDecalEmitter;  // BGSDecalEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140185d10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDecalEmitterPtrArray::FUN_140185d10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140185d10

// @f4 0x140185d50
namespace f4m_140185d50 {
struct RefBase_140185d50 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140185d50 { RefBase_140185d50* obj; };

struct ScrapArr_140185d50 {
    Elem_140185d50* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140185d50();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140185d50::FUN_140185d50() {
    Elem_140185d50* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140185d50

// @f4 0x140185dc0
namespace f4m_140185dc0 {
struct RefBase_140185dc0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140185dc0 { RefBase_140185dc0* obj; };

struct ScrapArr_140185dc0 {
    Elem_140185dc0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140185dc0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140185dc0::FUN_140185dc0() {
    Elem_140185dc0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140185dc0

// @f4 0x140185ef0
namespace f4m_140185ef0 {
uint64_t FUN_14072e4d0(uint8_t);

extern unsigned char DAT_142c5b700[];
extern unsigned char DAT_142c5afb8[];

uint64_t FUN_140185ef0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5b700);
    FUN_14072e4d0(2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5afb8);
    return reinterpret_cast<uintptr_t>(DAT_142c5afb8);
}
}   // namespace f4m_140185ef0

// @f4 0x140185fe0
namespace f4m_140185fe0 {
struct RefObj_140185fe0 {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

inline uint32_t DecRefCount_140185fe0(RefObj_140185fe0* object) {
    uint32_t count = _InterlockedDecrement(&object->refCount);
    if (count == 0) object->DeleteThis();
    return count;
}

struct Elem_140185fe0 {
    RefObj_140185fe0* a;
    RefObj_140185fe0* b;
    uint64_t pad;
};

struct Table_140185fe0 {
    Elem_140185fe0 elems[128];
    void FUN_140185fe0();
};

void Table_140185fe0::FUN_140185fe0() {
    Elem_140185fe0* p = elems + 128;
    for (int i = 127; i >= 0; --i) {
        --p;
        RefObj_140185fe0* o = p->b;
        if (o) DecRefCount_140185fe0(o);
        o = p->a;
        if (o) DecRefCount_140185fe0(o);
    }
}
}   // namespace f4m_140185fe0
