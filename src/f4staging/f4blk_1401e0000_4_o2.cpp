// src/f4staging/f4blk_1401e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1401e4070
namespace f4m_1401e4070 {
class NiNode;
class NiRTTI;
class NiCloningProcess;
class NiStream;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiCullingProcess;

// src: PC_PDB_2019 0x1401e4070 for the matrix layout.
class NiPoint4
{
public:
    float x, y, z, w;

    void Set(float xValue, float yValue, float zValue, float wValue)
    {
        x = xValue;
        y = yValue;
        z = zValue;
        w = wValue;
    }

    NiPoint4& operator=(const NiPoint4& point)
    {
        Set(point.x, point.y, point.z, point.w);
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row) {
            m_pEntry[row] = matrix.m_pEntry[row];
        }
        return *this;
    }
};

// src: modding community for the scene graph transform and bound layouts.
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: reasoned names for the update time and optional update context.
struct NiUpdateData
{
    float fTime;
    void* controllerContext;
    void* sceneContext;
    uint32_t updateFlags;

    NiUpdateData() : fTime(0.0f), controllerContext(nullptr), sceneContext(nullptr), updateFlags(0)
    {}
};

// src: modding community and PC_PDB_2019 symbols for the scene graph hierarchy.
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual NiNode* IsNiNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsParticleSystem();
    virtual void* IsLines();
    virtual void* IsLight();
    virtual void* IsCamera();
    virtual void* IsCollisionObject();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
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
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void* GetGroup() const;
    virtual void SetGroup(void*);
    virtual void* IsObjectNET();
    virtual void* IsAVObject();
    virtual void* IsTexture();
    virtual void* IsProperty();
    virtual void* IsController();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

// src: PC_PDB_2019 0x1401e4070 for the member layout.
class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(void (*)(NiAVObject*, void*), void*);
    virtual void AttachProperty(void*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: modding community for the sparse child array layout.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T GetAt(unsigned int index) const
    {
        return m_usSize > index ? m_pBase[index] : nullptr;
    }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTArray<NiAVObject*> m_kChildren;
};

namespace
{
// src: PC_PDB_2019 0x1401e4070
void ApplyRotationToFirstChild(NiAVObject& arObject, const NiMatrix3& arRot)
{
    NiNode* node = arObject.IsNiNode();
    if (node) {
        NiAVObject* child = node->GetAt(0);
        if (child) {
            child->m_kLocal.m_Rotate = arRot;
            NiUpdateData UpdateData;
            child->UpdateTransformAndBounds(UpdateData);
        }
    }
}
}
}   // namespace f4m_1401e4070

// @f4 0x1401e4150
namespace f4m_1401e4150 {
void FUN_141d7ef70(void*, void*);

int FUN_1401e4150(void* apArg1, void* apArg2)
{
    FUN_141d7ef70(apArg2, apArg2);
    return 0;
}
}   // namespace f4m_1401e4150

// @f4 0x1401e4170
namespace f4m_1401e4170 {
void FUN_141d7ef70();

int FUN_1401e4170()
{
    FUN_141d7ef70();
    return 0;
}
}   // namespace f4m_1401e4170

// @f4 0x1401e41b0
namespace f4m_1401e41b0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e41b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e41b0

// @f4 0x1401e4230
namespace f4m_1401e4230 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401e4230(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401e4230

// @f4 0x1401e4300
namespace f4m_1401e4300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e4300(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401e4300

// @f4 0x1401e4350
namespace f4m_1401e4350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401e4350(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401e4350

// @f4 0x1401e43d0
namespace f4m_1401e43d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401e43d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401e43d0

// @f4 0x1401e43f0
namespace f4m_1401e43f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401e43f0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401e43f0

// @f4 0x1401e4500
namespace f4m_1401e4500 {
struct RefCountedObject {
    virtual void Destroy(uint32_t mode);
    int32_t refCount;
};

struct ObjectSource {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual bool TakeObject(RefCountedObject** object);
};

void FUN_1401e4420(RefCountedObject* object, void* context);

// Takes a reference to an object from the source, passes it on with the context, and releases the reference.
void FUN_1401e4500(ObjectSource* source, void* context)
{
    RefCountedObject* object = nullptr;
    if (source->TakeObject(&object)) {
        FUN_1401e4420(object, context);
    }
    if (object != nullptr) {
        RefCountedObject* held = object;
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->Destroy(1);
        }
    }
}
}   // namespace f4m_1401e4500

// @f4 0x1401e4630
namespace f4m_1401e4630 {
// FUN_1401e4630: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_1401e4550, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1401e4630 {
public:
    virtual ~Result_1401e4630();

    volatile long refCount;  // 08
};

void FUN_1401e4550(Result_1401e4630* a_result, void* a_arg);

class Object_1401e4630 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1401e4630** a_result);  // 20

    void FUN_1401e4630(void* a_arg);
};

void Object_1401e4630::FUN_1401e4630(void* a_arg)
{
    Result_1401e4630* result = 0;
    if (Unk04(&result)) {
        FUN_1401e4550(result, a_arg);
    }
    Result_1401e4630* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1401e4630

// @f4 0x1401e4760
namespace f4m_1401e4760 {
// FUN_1401e4760: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_1401e4680, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1401e4760 {
public:
    virtual ~Result_1401e4760();

    volatile long refCount;  // 08
};

void FUN_1401e4680(Result_1401e4760* a_result, void* a_arg);

class Object_1401e4760 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1401e4760** a_result);  // 20

    void FUN_1401e4760(void* a_arg);
};

void Object_1401e4760::FUN_1401e4760(void* a_arg)
{
    Result_1401e4760* result = 0;
    if (Unk04(&result)) {
        FUN_1401e4680(result, a_arg);
    }
    Result_1401e4760* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1401e4760

// @f4 0x1401e47b0
namespace f4m_1401e47b0 {
struct SceneRTTI;
struct SceneNode;
struct SceneController;
struct SceneExtraData;
struct SceneCollision;
struct CollisionVisitContext;

struct SceneTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct SceneBounds
{
    float center[3];
    float radius;
};

struct SceneObject
{
    virtual ~SceneObject();
    virtual void DeleteThis() throw();
    virtual const SceneRTTI* GetRTTI() const;
    virtual const SceneNode* AsNodeConst() const;
    virtual SceneNode* AsNode();

    long referenceCount;
    const char* name;
    SceneController* controllers;
    SceneExtraData* extraData;
    SceneNode* parent;
    SceneTransform local;
    SceneTransform world;
    SceneBounds worldBounds;
    SceneTransform previousWorld;
    SceneCollision* collision;
    uint64_t flags;
};

struct CollisionDispatch
{
    void (*objectCallbacks[25])();
    void* (*GetPhysicsObject)(SceneCollision* collision);
};

struct SceneCollision
{
    const CollisionDispatch* dispatch;
};

struct SceneChild
{
    SceneObject* object;
    SceneObject* Get() const { return object; }
};

struct SceneChildArray
{
    const void* vtable;
    SceneChild* entries;
    uint16_t capacity;
    uint16_t firstFreeEntry;
};

struct SceneNode : SceneObject
{
    void* userData;
    uint32_t updateFrame;
    SceneChildArray children;
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

void FUN_141d7ef70(SceneCollision* collision);

VisitResult FUN_1401e47b0(SceneObject* object, const CollisionVisitContext& context)
{
    uint32_t index = 0;
    VisitResult result = ContinueVisit;

    if (object)
    {
        SceneCollision* collision = object->collision;
        if (collision && collision->dispatch->GetPhysicsObject(collision))
            FUN_141d7ef70(collision);

        SceneNode* node = object->AsNode();
        if (node)
        {
            const uint32_t count = node->children.firstFreeEntry;
            for (; index < count && result != StopVisit; ++index)
                result = FUN_1401e47b0(node->children.entries[index].Get(), context);
        }
    }
    return result;
}
}   // namespace f4m_1401e47b0

// @f4 0x1401e48b0
namespace f4m_1401e48b0 {
// Summary of a four-lane comparison: bit 7 when every lane matched, bit 5 when none did.
struct LaneCompareResult
{
    uint32_t flags;

    bool AllLanes() const { return (flags >> 7) & 1; }
};

inline LaneCompareResult CompareLanesEqual(const float* a, const float* b)
{
    int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(a), _mm_load_ps(b)));
    LaneCompareResult result;
    if (mask == 15)
        result.flags = 0x80;
    else
        result.flags = mask == 0 ? 0x20 : 0;
    return result;
}

// Three 16-byte rows.
__declspec(align(16)) struct SimdMatrix3
{
    float entry[3][4];

    bool FUN_1401e48b0(const SimdMatrix3& other) const;
};

// True when all three rows are exactly equal.
bool SimdMatrix3::FUN_1401e48b0(const SimdMatrix3& other) const
{
    return CompareLanesEqual(other.entry[0], entry[0]).AllLanes() &&
           CompareLanesEqual(other.entry[1], entry[1]).AllLanes() &&
           CompareLanesEqual(other.entry[2], entry[2]).AllLanes();
}
}   // namespace f4m_1401e48b0

// @f4 0x1401e4940
namespace f4m_1401e4940 {
class NiPoint4
{
public:
    float m_pt[4];

    bool operator==(NiPoint4 const& pt) const;
};

// src: PC_PDB_2019 0x1401e4940
bool NiPoint4::operator==(NiPoint4 const& pt) const
{
    __m128 endValue = _mm_load_ps(pt.m_pt);
    __m128 startValue = _mm_load_ps(m_pt);
    __m128 equal = _mm_cmpeq_ps(endValue, startValue);
    unsigned int mask = (unsigned int)_mm_movemask_ps(equal);
    unsigned int result = 0;
    if (mask == 0xF)
        result = 0x80;
    else if (mask == 0)
        result = 0x20;
    return ((result >> 7) & 1) != 0;
}
}   // namespace f4m_1401e4940

// @f4 0x1401e4970
namespace f4m_1401e4970 {
unsigned char FUN_1401e48b0();

bool FUN_1401e4970()
{
    unsigned char result = FUN_1401e48b0();
    return result == 0;
}
}   // namespace f4m_1401e4970

// @f4 0x1401e4ab0
namespace f4m_1401e4ab0 {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* pString);
    ~BSFixedString();
    void* m_pData;   // +0x00
};

// The global fixed string.  src: data in the executable
extern "C" BSFixedString DAT_1458def68;

// The new string contents.  src: data in the executable
extern "C" char DAT_142c60f48[];

// Swaps the two fixed strings.  src: traced callee
extern "C" void FUN_141b41fc0(BSFixedString* pFirst, BSFixedString* pSecond);

// Replaces the global fixed string with a new one.  src: reasoned name
//
// Taking the address of the temporary uses the constructor's return value
// (`mov rdx,rax`), which is what the game does.
void FUN_1401e4ab0()
{
    FUN_141b41fc0(&DAT_1458def68, &BSFixedString(DAT_142c60f48));
}
}   // namespace f4m_1401e4ab0

// @f4 0x1401e4ee0
namespace f4m_1401e4ee0 {
extern int DAT_1458def54;
extern unsigned char DAT_1458def50;
extern void* DAT_1458def90;
void FUN_141b98df0(void*);

void FUN_1401e4ee0()
{
    if (DAT_1458def50 != 0)
    {
        FUN_141b98df0(DAT_1458def90);
        DAT_1458def54 = 0;
    }
}
}   // namespace f4m_1401e4ee0
