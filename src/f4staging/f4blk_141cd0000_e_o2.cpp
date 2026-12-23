// src/f4staging/f4blk_141cd0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x141cde010
namespace f4m_141cde010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cdd7d0(void*, int);

void* FUN_141cde010(void* apArg1, int apArg2)
{
    FUN_141cdd7d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cde010

// @f4 0x141cde0e0
namespace f4m_141cde0e0 {
class NiRTTI;
class BSBoneMap;
extern const NiRTTI DAT_14609a088;

// src: RTTI identifies the receiver of FUN_141cde0e0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSBoneMap_GetRTTI(const BSBoneMap*)
{
    return &DAT_14609a088;
}
}   // namespace f4m_141cde0e0

// @f4 0x141cde0f0
namespace f4m_141cde0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141cde170(void*);

void FUN_141cde0f0(Object* apArg1)
{
    FUN_141cde170(&apArg1->m8);
}
}   // namespace f4m_141cde0f0

// @f4 0x141cde100
namespace f4m_141cde100 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141cde100
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_141cde100(HashTableHeader_141cde100* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141cde100

// @f4 0x141cde170
namespace f4m_141cde170 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_141cde170 { uint64_t key; void* value; ScatterEntry_141cde170* next; };

struct ScatterTable_141cde170 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_141cde170* sentinel;
    uint8_t pad18[8];
    ScatterEntry_141cde170* entries;

    __forceinline ScatterEntry_141cde170* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_141cde170* result = 0;
        if (entries) {
            ScatterEntry_141cde170* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_141cde170(ScatterTable_141cde170* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_141cde170

// @f4 0x141cde210
namespace f4m_141cde210 {
struct UnkTable_141cde210
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141cde210
{
    uint64_t unk00;
    UnkTable_141cde210 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141cdda90(UnkTable_141cde210* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141cde210(UnkOwner_141cde210* owner, uint64_t* key)
{
    UnkTable_141cde210* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141cdda90(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141cde210

// @f4 0x141cde260
namespace f4m_141cde260 {
class BSFixedString;
class StringScatterTable;
class StringScatterBucket;

struct StringScatterPosition {
    StringScatterBucket* current;
    StringScatterBucket* end;
};

bool FUN_141cdda90(StringScatterTable* table, StringScatterBucket* buckets, uint32_t hash,
                   const BSFixedString& key, StringScatterPosition* position);

// src: reasoned name from removing the hashed fixed-string key and ignoring its iterator output.
bool RemoveHashedStringKey(StringScatterTable* table, StringScatterBucket* buckets, uint32_t hash,
                          const BSFixedString& key)
{
    StringScatterPosition position;
    return FUN_141cdda90(table, buckets, hash, key, &position);
}
}   // namespace f4m_141cde260

// @f4 0x141cde280
namespace f4m_141cde280 {
struct HashMap_141cde280
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141cdda90(HashMap_141cde280* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141cde280(HashMap_141cde280* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141cdda90(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141cde280

// @f4 0x141cde650
namespace f4m_141cde650 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    Object2* m140; // +0x140
    Object4* m148; // +0x148
    Object3* m150; // +0x150
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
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
    virtual void* vf24(int);
};

struct Object4
{
    void* m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_142e322f8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*);
void FUN_141b989c0(void*);

void FUN_141cde650(Object* apArg1)
{
    apArg1->m0 = DAT_142e322f8;
    if (apArg1->m140 != 0)
    {
        Object2* value = apArg1->m140;
        apArg1->m140 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m150 != 0)
    {
        apArg1->m150->vf24(1);
    }
    void* value8 = apArg1->m148;
    if (apArg1->m148 != 0)
    {
        void* value4 = apArg1->m148;
        FUN_141b3d920(apArg1->m148->m0);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value4, 0);
        value8 = value4;
    }
    if (apArg1->m140 != 0)
    {
        Object2* value9 = apArg1->m140;
        if (_InterlockedDecrement((long*)&apArg1->m140->m8) == 0)
        {
            value9->vf1();
        }
    }
    FUN_141b989c0(apArg1);
}
}   // namespace f4m_141cde650

// @f4 0x141cde720
namespace f4m_141cde720 {
class NiRTTI; class NiNode; class NiSwitchNode; class BSFadeNode; class BSMultiBoundNode;
class BSGeometry; class NiTriStrips; class BSTriShape; class BSDynamicTriShape; class BSSegmentedTriShape;
class BSSubIndexTriShape; class NiGeometry; class NiTriBasedGeom; class NiTriShape; class NiParticles;
class NiParticleSystem; class BSLines; class NiLight; class bhkNiCollisionObject; class bhkBlendCollisionObject;
class bhkRigidBody; class bhkLimitedHingeConstraint; class bhkNPCollisionObject; class NiCloningProcess;
class NiStream; class NiObjectGroup; class NiControllerManager; class NiTimeController; class NiExtraDataContainer;
class PerformOpFunc; class NiAlphaProperty; class NiCullingProcess; class NiCollisionObject; class NiCamera;
class NiUpdateData;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
};
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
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
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiObjectGroup* GetGroup() const;
    virtual NiControllerManager* IsNiControllerManager();
    virtual const NiControllerManager* IsNiControllerManager() const;
};
template<class T> struct NiPointer { T* m_pObject; };
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };
template<class T, class Owner> struct NiTFlags { T Flags; };
class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);
    void Update(NiUpdateData& data);
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned long long,NiAVObject> m_uFlags;
    unsigned long long uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};
template<class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    NiAVObject* GetAt(unsigned int index) const { return index >= m_usSize ? 0 : m_pBase[index].m_pObject; }
};
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject*, bool);
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};
class NiCamera : public NiAVObject {};
class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};
class NiVisibleArray; class BSCullingProcess;
class BSSceneGraph : public NiNode {
public:
    void SetCameraScene();
    NiPointer<NiCamera> spCamera;
    NiVisibleArray* pVisArray;
    BSCullingProcess* pCuller;
    bool bMenuSceneGraph;
    float fCurrentFOV;
};
// src: PC_PDB_2019 0x141cde720
void BSSceneGraph::SetCameraScene()
{
    NiCamera* camera = spCamera.m_pObject;
    if (camera->m_pkParent != (m_kChildren.m_usSize == 0 ? 0 : m_kChildren.m_pBase[0].m_pObject)) {
        static_cast<NiNode*>(m_kChildren.m_usSize == 0 ? 0 : m_kChildren.m_pBase[0].m_pObject)->AttachChild(camera, true);
        NiUpdateData updateData;
        spCamera.m_pObject->Update(updateData);
    }
}
}   // namespace f4m_141cde720

// @f4 0x141cde7b0
namespace f4m_141cde7b0 {
extern float DAT_142d3ddc4;
extern float DAT_14384e918;
extern float DAT_14384e900;
extern float DAT_14384e930;

struct Object_141cde7b0
{
    char pad00[0x158];
    uint8_t flag;                
};

float FUN_141cde7b0(Object_141cde7b0* object)
{
    if (object->flag != 0)
        return DAT_142d3ddc4;

    return (DAT_14384e918 - DAT_14384e900) * DAT_14384e930 + DAT_14384e900;
}
}   // namespace f4m_141cde7b0

// @f4 0x141cde7f0
namespace f4m_141cde7f0 {
extern float DAT_14384e948;

float FUN_141cde7f0()
{
    return DAT_14384e948;
}
}   // namespace f4m_141cde7f0

// @f4 0x141cde9b0
namespace f4m_141cde9b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141cde650(void*, int);

void* FUN_141cde9b0(void* apArg1, int apArg2)
{
    FUN_141cde650(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cde9b0

// @f4 0x141cdea10
namespace f4m_141cdea10 {
struct MemoryManager;

struct StorageOwner
{
    void* storage;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b3d920(void* storage);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

StorageOwner* FUN_141cdea10(StorageOwner* owner, uint32_t deleteFlags)
{
    FUN_141b3d920(owner->storage);
    if (deleteFlags & 1)
        ReleaseMemory(owner);
    return owner;
}
}   // namespace f4m_141cdea10

// @f4 0x141cdea70
namespace f4m_141cdea70 {
class NiRTTI;
class BSSceneGraph;
extern const NiRTTI DAT_14609a0a0;

// src: RTTI identifies the receiver of FUN_141cdea70. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSSceneGraph_GetRTTI(const BSSceneGraph*)
{
    return &DAT_14609a0a0;
}
}   // namespace f4m_141cdea70

// @f4 0x141cdee90
namespace f4m_141cdee90 {
// src: PC_PDB_2019 0x141cdee90

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
};

extern "C" NiAVObject* FUN_141cdef00(const NiPoint3& arMin, const NiPoint3& arMax, float afBottom, float afTop,
                                     float afLeft, float afRight, const NiColorA* apColor, const NiColorA* apColor2);

class BSTestObjects
{
public:
    static NiAVObject* CreateBox(const NiPoint3& arCenter, float afRadius, const NiColorA* apColor);
};

NiAVObject* BSTestObjects::CreateBox(const NiPoint3& arCenter, float afRadius, const NiColorA* apColor)
{
    NiPoint3 rightCorner(arCenter.x, arCenter.y - afRadius, arCenter.z);
    NiPoint3 leftCorner(arCenter.x, arCenter.y + afRadius, arCenter.z);
    return FUN_141cdef00(rightCorner, leftCorner, afRadius, afRadius, afRadius, afRadius, apColor, apColor);
}
}   // namespace f4m_141cdee90
