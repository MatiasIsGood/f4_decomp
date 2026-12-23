// src/f4staging/f4blk_141bc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141bc6310
namespace f4m_141bc6310 {
extern bool DAT_145c0a360;
void FUN_141bba3c0(const char* typeName);
void FUN_141bb3e90();
void FUN_141bab3a0();
void FUN_141bd20b0();
void FUN_141bcf5d0();
void FUN_141bba5b0();
void FUN_141bc5550();
void FUN_141bc66a0();
void FUN_141bc6720();
void FUN_141bb7510();
void FUN_141bd8410();

// src: scene class names passed to the type unregistration routine during shutdown.
void ShutdownSceneObjectTypes()
{
    if (!DAT_145c0a360)
        return;

    DAT_145c0a360 = false;
    FUN_141bba3c0("BSPackedAdditionalGeometryData");
    FUN_141bba3c0("NiAdditionalGeometryData");
    FUN_141bba3c0("NiAlphaAccumulator");
    FUN_141bba3c0("NiAlphaProperty");
    FUN_141bba3c0("NiAmbientLight");
    FUN_141bba3c0("NiAutoNormalParticles");
    FUN_141bba3c0("NiAutoNormalParticlesData");
    FUN_141bba3c0("NiBillboardNode");
    FUN_141bba3c0("NiBinaryExtraData");
    FUN_141bba3c0("NiBooleanExtraData");
    FUN_141bba3c0("NiBSPNode");
    FUN_141bba3c0("NiCamera");
    FUN_141bba3c0("NiClusterAccumulator");
    FUN_141bba3c0("NiCollisionSwitch");
    FUN_141bba3c0("NiColorExtraData");
    FUN_141bba3c0("NiDefaultAVObjectPalette");
    FUN_141bba3c0("NiDirectionalLight");
    FUN_141bba3c0("NiExtraData");
    FUN_141bba3c0("NiFloatExtraData");
    FUN_141bba3c0("NiFloatsExtraData");
    FUN_141bba3c0("NiFogProperty");
    FUN_141bba3c0("NiIntegerExtraData");
    FUN_141bba3c0("NiIntegersExtraData");
    FUN_141bba3c0("NiLines");
    FUN_141bba3c0("NiLinesData");
    FUN_141bba3c0("NiNode");
    FUN_141bba3c0("NiPalette");
    FUN_141bba3c0("NiParticleMeshes");
    FUN_141bba3c0("NiParticleMeshesData");
    FUN_141bba3c0("NiParticles");
    FUN_141bba3c0("NiParticlesData");
    FUN_141bba3c0("NiPersistentSrcTextureRendererData");
    FUN_141bba3c0("NiPixelData");
    FUN_141bba3c0("NiPointLight");
    FUN_141bba3c0("NiRotatingParticles");
    FUN_141bba3c0("NiRotatingParticlesData");
    FUN_141bba3c0("NiShadeProperty");
    FUN_141bba3c0("NiSkinData");
    FUN_141bba3c0("NiSkinInstance");
    FUN_141bba3c0("NiSkinPartition");
    FUN_141bba3c0("NiScreenElements");
    FUN_141bba3c0("NiScreenElementsData");
    FUN_141bba3c0("NiTexture");
    FUN_141bba3c0("NiSpotLight");
    FUN_141bba3c0("NiStringExtraData");
    FUN_141bba3c0("NiStringsExtraData");
    FUN_141bba3c0("NiSwitchNode");
    FUN_141bba3c0("NiSwitchStringExtraData");
    FUN_141bba3c0("NiTriShape");
    FUN_141bba3c0("NiTriShapeData");
    FUN_141bba3c0("NiTriShapeDynamicData");
    FUN_141bba3c0("NiTriStrips");
    FUN_141bba3c0("NiTriStripsData");
    FUN_141bba3c0("NiTriStripsDynamicData");
    FUN_141bba3c0("NiVectorExtraData");
    FUN_141bba3c0("BSLODTriShape");
    FUN_141bba3c0("BSTriShape");
    FUN_141bba3c0("BSCombinedTriShape");
    FUN_141bba3c0("BSGeometrySegmentData");
    FUN_141bb3e90();
    FUN_141bba3c0("NiScreenGeometry");
    FUN_141bba3c0("NiScreenGeometryData");
    FUN_141bba3c0("NiScreenPolygon");
    FUN_141bba3c0("NiScreenSpaceCamera");
    FUN_141bab3a0();
    FUN_141bd20b0();
    FUN_141bcf5d0();
    FUN_141bba5b0();
    FUN_141bc5550();
    FUN_141bc66a0();
    FUN_141bc6720();
    FUN_141bb7510();
    FUN_141bd8410();
}
}   // namespace f4m_141bc6310

// @f4 0x141bc66a0
namespace f4m_141bc66a0 {
// Shuts down the pool allocator of 64-bit elements: every block in its block list goes back to the main heap, then
// the free list and the block list are emptied.
// Names from the PDB (src: PDB 1.10.155): NiTAbstractPoolAllocator with _SDMShutdown, AllocNode and its members, the
// static members ms_pkBlockHeader and ms_pkFreeMem (in comments; the globals keep their placeholders),
// MemoryManager::UpdateInitState (in a comment). MemoryManager::Deallocate is bound by name. The allocator is a private
// stand-in until include/ has it.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void FUN_141b0f450(MemoryManager* manager, int32_t* state);   // MemoryManager::UpdateInitState (src: PDB 1.10.155)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PDB 1.10.155 (class, member and function names)
template <class T>
class NiTAbstractPoolAllocator
{
public:
    class AllocNode
    {
    public:
        AllocNode* m_pkNext;
        void*      m_pkData;
        T          m_element;
    };

    static void _SDMShutdown();
};

extern NiTAbstractPoolAllocator<uint64_t>::AllocNode* DAT_145c0a190;   // ms_pkBlockHeader (src: PDB 1.10.155)
extern NiTAbstractPoolAllocator<uint64_t>::AllocNode* DAT_145c0a198;   // ms_pkFreeMem (src: PDB 1.10.155)

template <>
void NiTAbstractPoolAllocator<uint64_t>::_SDMShutdown()
{
    AllocNode* block = DAT_145c0a190;
    while (block)
    {
        AllocNode* next = block->m_pkNext;
        GetMemoryManager().Deallocate(block, false);
        block = next;
    }
    DAT_145c0a190 = 0;
    DAT_145c0a198 = 0;
}
}   // namespace f4m_141bc66a0

// @f4 0x141bc6720
namespace f4m_141bc6720 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Node_141bc6720
{
    Node_141bc6720* next; // 0x00
};

extern Node_141bc6720* DAT_145c0a5d0; // first
extern Node_141bc6720* DAT_145c0a5d8; // last

// Frees every node of the list and leaves it empty.
void FUN_141bc6720()
{
    Node_141bc6720* node = DAT_145c0a5d0;
    while (node)
    {
        Node_141bc6720* next = node->next;
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), node, false);
        node = next;
    }
    DAT_145c0a5d0 = NULL;
    DAT_145c0a5d8 = NULL;
}
}   // namespace f4m_141bc6720

// @f4 0x141bc69b0
namespace f4m_141bc69b0 {
class BSDynPosData;

BSDynPosData* FUN_141bc69b0(BSDynPosData* self)
{
    return self;
}
}   // namespace f4m_141bc69b0

// @f4 0x141bc69c0
namespace f4m_141bc69c0 {
// src: PC_PDB_2019 0x141bc69c0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141b94c30(uint8_t*, uint8_t*);
void FUN_141ba3730(uint8_t*, uint8_t*, uint8_t*);

void FUN_141bc69c0(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* r6;
    ((void (*)(uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(a1) + 0x1e0))(a1, *(uint64_t*)(self + 0x130));
    FUN_141ba3730(self, a1, a2);
    t0 = *(uint64_t*)(self + 0x128);
    if ((t0 != (uint64_t)0)) {
        r1 = FUN_141b94c30((uint8_t*)t0, a2);
        t2 = *(uint64_t*)(a1 + 0x128);
        if ((t2 != (uint64_t)r1)) {
            if (((uint64_t)r1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)(r1 + 0x8));
                v0 = r1;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(a1 + 0x128) = (uint64_t)v0;
            if ((t2 != (uint64_t)0)) {
                r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
                if ((r3 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
                }
            }
        }
    }
    t4 = *(uint64_t*)(self + 0x120);
    if ((t4 != (uint64_t)0)) {
        t5 = *(uint64_t*)(a1);
        r6 = FUN_141b94c30((uint8_t*)t4, a2);
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x150))(a1, r6);
        v1 = (uint8_t*)t5;
    } else {
        v1 = self;
    }
}
}   // namespace f4m_141bc69c0

// @f4 0x141bc6a80
namespace f4m_141bc6a80 {
// src: PC_PDB_2019 0x141bc6a80 (declaration types; members are read and written at byte offsets)

void FUN_141b41ca0(uint8_t*);
void FUN_141b41e60(uint8_t*);
void FUN_141ba3860(uint8_t*, uint8_t*);
void FUN_141bb9a50(uint8_t*, uint8_t*);
void FUN_141bb9fe0(uint8_t*);

void FUN_141bc6a80(uint8_t* self, uint8_t* a1)
{
    uint8_t l28[4];
    uint64_t l20[1];
    uint8_t h10;
    uint32_t h18;
    uint8_t h20[4];
    uint64_t v0;
    uint64_t v1;
    uint32_t v2;
    uint64_t v3;
    uint32_t v4;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    uint64_t t8;
    uint64_t r9;
    uint64_t t10;
    uint64_t t11;
    uint64_t r12;
    FUN_141ba3860(self, a1);
    FUN_141bb9fe0(a1);
    FUN_141bb9fe0(a1);
    t0 = *(uint64_t*)(a1 + 0x398);
    h18 = 0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (uint8_t*)&h18, (0 + 4));
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    if ((h18 > 0)) {
        v0 = r2;
        v1 = t0;
        v2 = 0;
        do {
            FUN_141b41ca0(((uint8_t*)l20));
            FUN_141bb9a50(a1, ((uint8_t*)l20));
            t4 = *(uint64_t*)(a1 + 0x398);
            t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t4);
            r6 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x28))(t4, ((uint8_t*)h20), 4);
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) + r6);
            FUN_141b41e60(((uint8_t*)l20));
            v1 = t4;
            v2 = (v2 + 1);
        } while ((v2 < h18));
        v3 = v1;
        v4 = v2;
    } else {
        v3 = t0;
        v4 = 0;
    }
    t7 = *(uint64_t*)(a1 + 0x398);
    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)t7);
    r9 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0x28))(t7, ((uint8_t*)l28), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x8) + r9);
    t10 = *(uint64_t*)(a1 + 0x398);
    h10 = (uint8_t)0x0;
    t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
    r12 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t11 + 0x28))(t10, (uint8_t*)&h10, 1);
    *(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x8) + r12);
    FUN_141bb9fe0(a1);
    FUN_141bb9fe0(a1);
}
}   // namespace f4m_141bc6a80

// @f4 0x141bc6b80
namespace f4m_141bc6b80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object6* m0; // +0x0
    uint8_t pad8[0x120];
    Object5* m128; // +0x128
    Object3* m130; // +0x130
    Object4* m138; // +0x138
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x150];
    void* m150; // +0x150
};


void* FUN_141ba3950(void*, void*);
Object2* FUN_141bba1a0(void*);

void FUN_141bc6b80(Object* apArg1, void* apArg2)
{
    FUN_141ba3950(apArg1, apArg2);
    Object2* result2 = (Object2*)FUN_141bba1a0(apArg2);
    if ((void*)apArg1->m130 != (void*)result2)
    {
        Object3* value4 = apArg1->m130;
        if (result2 != 0)
        {
            void* value3 = apArg1->m130;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (Object3*)value3;
        }
        apArg1->m130 = (Object3*)result2;
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (count0 == 0)
            {
                value4->vf1();
            }
        }
    }
    Object2* result4 = (Object2*)FUN_141bba1a0(apArg2);
    if ((void*)apArg1->m138 != (void*)result4)
    {
        Object4* value8 = apArg1->m138;
        if (result4 != 0)
        {
            void* value7 = apArg1->m138;
            _InterlockedIncrement((long*)&result4->m8);
            value8 = (Object4*)value7;
        }
        apArg1->m138 = (Object4*)result4;
        if (value8 != 0)
        {
            if (_InterlockedDecrement((long*)&value8->m8) == 0)
            {
                value8->vf1();
            }
        }
    }
    Object2* result6 = (Object2*)FUN_141bba1a0(apArg2);
    if ((void*)apArg1->m128 != (void*)result6)
    {
        Object5* value12 = apArg1->m128;
        if (result6 != 0)
        {
            void* value11 = apArg1->m128;
            _InterlockedIncrement((long*)&result6->m8);
            value12 = (Object5*)value11;
        }
        apArg1->m128 = (Object5*)result6;
        if (value12 != 0)
        {
            if (_InterlockedDecrement((long*)&value12->m8) == 0)
            {
                value12->vf1();
            }
        }
    }
    Object6* value14 = apArg1->m0;
    Object2* result8 = (Object2*)FUN_141bba1a0(apArg2);
    ((void (*)(void*, Object2*))value14->m150)(apArg1, result8);
}
}   // namespace f4m_141bc6b80

// @f4 0x141bc6c70
namespace f4m_141bc6c70 {
// Registers the geometry and then its skin instance, geometry data, effect state and property state with the
// stream.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// The base class's own registration (NiAVObject::RegisterStreamables).
class NiAVObject : public NiObject
{
public:
    bool FUN_141ba39d0(NiStream& stream);
};

// src: RTTI (NiGeometry); its four object fields named by their RTTI types or roles.
class NiGeometry : public NiAVObject
{
public:
    bool FUN_141bc6c70(NiStream& stream);

    unsigned char unknown010[0x110];
    NiObject* propertyState;
    NiObject* effectState;
    NiObject* skinInstance;
    NiObject* geometryData;
};

bool NiGeometry::FUN_141bc6c70(NiStream& stream)
{
    if (!NiAVObject::FUN_141ba39d0(stream))
        return false;
    skinInstance->RegisterStreamables(stream);
    if (geometryData)
        geometryData->RegisterStreamables(stream);
    if (effectState)
        effectState->RegisterStreamables(stream);
    if (propertyState)
        propertyState->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141bc6c70

// @f4 0x141bc6d10
namespace f4m_141bc6d10 {
struct BinaryOutput {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    void Write(const void* data, size_t size) {
        position += DoWrite(data, size);
    }
};

class NiObject;

class NiStream {
public:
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
    virtual void SaveLinkID(const NiObject* pkObject);   // slot 11

    uint8_t unknown08[0x3a0 - 8];
    BinaryOutput* output;
};

class NiAVObject {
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
    virtual void SaveBinary(NiStream& kStream);
    uint8_t pad08[0x120 - 8];
};

template <class T>
inline void NiStreamSaveBinary(NiStream& kStream, const T& value)
{
    kStream.output->Write(&value, sizeof(T));
}

class NiGeometry : public NiAVObject {
public:
    virtual void SaveBinary(NiStream& kStream);

    NiObject* spProperties[2];   // 0x120
    NiObject* m_spModelData;     // 0x130
    NiObject* m_spSkinInstance;  // 0x138
};

// src: PC_PDB_2019 0x141bc6d10
void NiGeometry::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);
    kStream.SaveLinkID(m_spModelData);
    kStream.SaveLinkID(m_spSkinInstance);
    unsigned int uiNumMaterials = 0;
    NiStreamSaveBinary(kStream, uiNumMaterials);
    NiStreamSaveBinary(kStream, 0u);
    bool bDefaultMaterialDirtyFlag = false;
    NiStreamSaveBinary(kStream, bDefaultMaterialDirtyFlag);
    kStream.SaveLinkID(spProperties[1]);
    kStream.SaveLinkID(spProperties[0]);
}
}   // namespace f4m_141bc6d10

// @f4 0x141bc6df0
namespace f4m_141bc6df0 {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiGeometryPart {
public:
    virtual ~NiGeometryPart();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiGeometryPart* other);
};

// src: RTTI (.?AVNiGeometry@@); fields from this function, names from the modding community (Gamebryo)
class NiGeometry {
public:
    virtual ~NiGeometry();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    NiGeometryPart* modelData;     // 130
    NiGeometryPart* skinInstance;  // 138
};

bool FUN_141ba3ac0(NiGeometry* geometry, NiGeometry* other);  // NiAVObject::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiGeometry) and RTTI. Equal when the object base is
// equal, both or neither are skinned (with equal skins), and the model data is equal.
bool IsEqual(NiGeometry* geometry, NiGeometry* other)
{
    if (!FUN_141ba3ac0(geometry, other)) {
        return false;
    }
    NiGeometryPart* otherSkin = other->skinInstance;
    NiGeometryPart* skin = geometry->skinInstance;
    bool otherUnskinned = otherSkin == 0;
    bool unskinned = skin == 0;
    if (unskinned != otherUnskinned) {
        return false;
    }
    if (geometry->skinInstance && !geometry->skinInstance->IsEqual(other->skinInstance)) {
        return false;
    }
    return geometry->modelData->IsEqual(other->modelData);
}
}   // namespace f4m_141bc6df0

// @f4 0x141bc6e80
namespace f4m_141bc6e80 {
extern "C" void FUN_141ba3b50(void* self);
extern "C" void* DAT_142e18778;

struct RefCounted_141bc6e80 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_141bc6e80 {
    uint8_t unk00[0x130];
    void* unk130;
    void* unk138;
};

static inline void DecRef_141bc6e80(void* ptr)
{
    if (ptr != nullptr) {
        RefCounted_141bc6e80* rc = reinterpret_cast<RefCounted_141bc6e80*>(ptr);
        long old = _InterlockedDecrement(&rc->refCount);
        if (old == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(ptr);
        }
    }
}

extern "C" void FUN_141bc6e80(Cls_141bc6e80* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142e18778;
    void** slot = &self->unk130;
    void* p = *slot;
    if (p != nullptr) {
        *slot = nullptr;
        DecRef_141bc6e80(p);
    }
    DecRef_141bc6e80(self->unk138);
    DecRef_141bc6e80(*slot);
    int i = 1;
    do {
        slot -= 1;
        DecRef_141bc6e80(*slot);
        --i;
    } while (i >= 0);
    FUN_141ba3b50(self);
}
}   // namespace f4m_141bc6e80

// @f4 0x141bc6f30
namespace f4m_141bc6f30 {
// Updates the geometry downward as any object does, then refreshes it when bit 0 of the update data's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiUpdateData); the flags field is named by its offset
class NiUpdateData
{
public:
    unsigned char unknown000[0x10];
    uint32_t unknown010;   // 010
};

// src: RTTI (NiAVObject)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    void FUN_141ba3ea0(NiUpdateData& data, uint32_t flags);   // NiAVObject's UpdateDownwardPass (src: CommonLibF4 NiAVObject.h, slot 30)
};

// src: RTTI (NiGeometry)
class NiGeometry : public NiAVObject
{
public:
    void FUN_141bc6f30(NiUpdateData& data, uint32_t flags);   // NiGeometry's UpdateDownwardPass
    void FUN_141bc6ff0(NiUpdateData& data);                   // refreshes the geometry for the update
};

void NiGeometry::FUN_141bc6f30(NiUpdateData& data, uint32_t flags)
{
    NiAVObject::FUN_141ba3ea0(data, flags);
    if (data.unknown010 & 1)
        FUN_141bc6ff0(data);
}
}   // namespace f4m_141bc6f30

// @f4 0x141bc6f70
namespace f4m_141bc6f70 {
// Updates a geometry in a selective downward pass: its base class's update, then, when flag bit 3 is set, its own
// follow-up step.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiUpdateData;

class NiAVObject
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    void FUN_141ba3f30(NiUpdateData& data, uint32_t mode);   // NiAVObject::UpdateSelectedDownwardPass

    unsigned char unknown000[0x108];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

// src: RTTI (NiGeometry)
class NiGeometry : public NiAVObject
{
public:
    void FUN_141bc6f70(NiUpdateData& data, uint32_t mode);
    void FUN_141bc6ff0(NiUpdateData& data);
};

void NiGeometry::FUN_141bc6f70(NiUpdateData& data, uint32_t mode)
{
    NiAVObject::FUN_141ba3f30(data, mode);
    if (TestFlag(3))
        FUN_141bc6ff0(data);
}
}   // namespace f4m_141bc6f70

// @f4 0x141bc6fb0
namespace f4m_141bc6fb0 {
struct NiStream;
struct NiGeometry {
    char base[0x108];
    unsigned char flags;
};

void FUN_141ba3f30(NiGeometry* geometry, NiStream* stream);
unsigned char FUN_141bc6ff0(NiGeometry* geometry, NiStream* stream);

unsigned char FUN_141bc6fb0(NiGeometry* geometry, NiStream* stream) {
    FUN_141ba3f30(geometry, stream);
    const unsigned char dataFlags = geometry->flags >> 3;
    if (dataFlags & 1) {
        return FUN_141bc6ff0(geometry, stream);
    }
    return dataFlags;
}
}   // namespace f4m_141bc6fb0

// @f4 0x141bc6ff0
namespace f4m_141bc6ff0 {
struct Object;
class Type1_128;
class Type2_120;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
	char pad110[0x10];
	Type2_120* p120;
	Type1_128* p128;
};

class Type1_128
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	char pad08[0x10];
	unsigned __int64 u18;
};

class Type2_120
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41(unsigned __int64);
	char pad08[0x10];
	unsigned __int64 u18;
};



void FUN_141bc6ff0(Object* apThis, unsigned __int64 auiArg1)
{
	if (((unsigned char)(apThis->u108 >> 0x2e) & 1))
	{
	Type1_128* v0 = apThis->p128;
	if (v0)
	{
	if (v0->u18)
	{
	v0->V41();
	}
	}
	Type2_120* v1 = apThis->p120;
	if (v1)
	{
	if (v1->u18)
	{
	v1->V41(auiArg1);
	}
	}
	}
}
}   // namespace f4m_141bc6ff0
