// src/f4staging/f4blk_141240000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141243040
namespace f4m_141243040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141243040(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141243040

// @f4 0x1412430b0
namespace f4m_1412430b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1412430b0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1412430b0

// @f4 0x141243110
namespace f4m_141243110 {
// FUN_141243110: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_141243110;

class Checker_141243110 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_141243110* a_item);  // 20
};

struct Callback_141243110 {
    bool*              result;   // 00
    Checker_141243110* checker;  // 08

    uint32_t FUN_141243110(void* a_key, Item_141243110* a_item);
};

uint32_t Callback_141243110::FUN_141243110(void* a_key, Item_141243110* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_141243110

// @f4 0x141243150
namespace f4m_141243150 {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void FUN_141243150();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::FUN_141243150()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace f4m_141243150

// @f4 0x141243170
namespace f4m_141243170 {
struct Point3
{
    float x;
    float y;
    float z;
    void Set(const float& newX, const float& newY, const float& newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct Player
{
    uint8_t referenceState[0xd0];
    Point3 position;
};

struct CameraEffects;
extern CameraEffects* DAT_1458ceb28;
extern Player* DAT_145aa4388;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_14124d650(CameraEffects* effects);
void FUN_140ea0cc0(Player* player, bool enabled);

struct FreeCameraState
{
    uint8_t cameraBase[0x28];
    Point3 position;
    Point3 rotation;
    uint8_t movementState[0x3c];
    float speedScale;
    bool moving;
    bool locked;

    void FUN_141243170();
};

void FreeCameraState::FUN_141243170()
{
    FUN_14124d650(DAT_1458ceb28);
    FUN_140ea0cc0(DAT_145aa4388, true);
    locked = false;
    memcpy(&position, &DAT_145aa4388->position, sizeof(position));

    rotation.Set(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    speedScale = 1.0f;
}
}   // namespace f4m_141243170

// @f4 0x141243200
namespace f4m_141243200 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_14124d290(unsigned __int64, float, float);

void FUN_141243200(Object* apThis)
{
	FUN_14124d290(apThis->u18, 0.0f, 0.0f);
}
}   // namespace f4m_141243200

// @f4 0x141243ad0
namespace f4m_141243ad0 {
// src: modding community (NiQuaternion: four floats)
struct CameraQuaternion {
    float w;
    float x;
    float y;
    float z;
};

// src: modding community (NiMatrix3: three rows of three floats)
struct CameraMatrix3 {
    float entry[3][3];
};

extern CameraQuaternion DAT_143848c00;  // the identity rotation
void FUN_141b926f0(void* matrix, float* x, float* y, float* z) throw();                 // NiMatrix3::ToEulerAnglesXYZ (Gamebryo name)
void FUN_141b92840(CameraMatrix3* matrix, float x, float y, float z) throw();           // NiMatrix3::FromEulerAnglesXYZ (Gamebryo name)
void FUN_141ba94c0(CameraQuaternion* rotation, const CameraMatrix3* matrix) throw();    // NiQuaternion::FromRotation (Gamebryo name)

// src: reasoned layout from this function: the first-person node (its rotation at +0x70)
struct FirstPersonNode {
    uint8_t unk00[0x70];
    uint8_t rotation[0x24];   // 70
};

// src: RTTI (.?AVFirstPersonState@@, a TESCameraState); fields from this function
struct FirstPersonStateRotationView {
    uint8_t unk00[0x50];
    FirstPersonNode* node;   // 50
    uint8_t unk58[8];
    float unk60;             // 60 (added to the first angle)
    float unk64;             // 64 (added to the second angle)
};

// src: RTTI (slot 12 of FirstPersonState's vtable); the function's name is not known. Gives the node's rotation with
// the state's two angle offsets added, or the identity rotation without a node.
void FUN_141243ad0(FirstPersonStateRotationView* state, CameraQuaternion* rotation)
{
    if (state->node) {
        float x;
        float y;
        float z;
        y = 0.0f;
        z = 0.0f;
        x = 0.0f;
        FUN_141b926f0(state->node->rotation, &x, &y, &z);
        x += state->unk60;
        y += state->unk64;
        CameraMatrix3 matrix;
        FUN_141b92840(&matrix, x, y, z);
        FUN_141ba94c0(rotation, &matrix);
    } else {
        *rotation = DAT_143848c00;
    }
}
}   // namespace f4m_141243ad0

// @f4 0x141243ba0
namespace f4m_141243ba0 {
// FirstPersonState::GetTranslation: the first-person camera's position: the world position of its camera node minus
// the camera's current offset (FUN_141244460), or the origin when there is no camera node.
// src: modding community (CommonLibF4's TESCameraState virtual functions: this is the GetTranslation slot of
// FirstPersonState's vtable)

// A point or direction in world space.  src: modding community
struct NiPoint3 {
    NiPoint3& operator-=(const NiPoint3& a_other)
    {
        x -= a_other.x;
        y -= a_other.y;
        z -= a_other.z;
        return *this;
    }

    float x;  // 0
    float y;  // 4
    float z;  // 8
};

extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

// A scene graph object; only its world position is used here.  src: modding community (NiAVObject's world transform)
struct NiAVObject_141243ba0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    NiPoint3 worldTranslate;  // A0
};

// The first-person camera state.  src: RTTI
class FirstPersonState {
public:
    void FUN_141244460(NiPoint3& a_offset) const;  // the camera's current offset
    void GetTranslation(NiPoint3& a_translation) const;

    uint64_t              unk00;         // 00
    uint64_t              unk08;         // 08
    uint64_t              unk10;         // 10
    uint64_t              unk18;         // 18
    uint64_t              unk20;         // 20
    uint64_t              unk28;         // 28
    uint64_t              unk30;         // 30
    uint64_t              unk38;         // 38
    uint64_t              unk40;         // 40
    uint64_t              unk48;         // 48
    NiAVObject_141243ba0* cameraNode;    // 50
};

void FirstPersonState::GetTranslation(NiPoint3& a_translation) const
{
    if (cameraNode) {
        a_translation = cameraNode->worldTranslate;
        NiPoint3 offset;
        FUN_141244460(offset);
        a_translation -= offset;
    } else {
        a_translation.x = DAT_145c08da0.x;
        a_translation.y = DAT_145c08da0.y;
        a_translation.z = DAT_145c08da0.z;
    }
}
}   // namespace f4m_141243ba0

// @f4 0x141243c40
namespace f4m_141243c40 {
class NiNode;

// src: PC_PDB_2019 (NiRTTI: the class name and the base class's RTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 (NiObject: GetRTTI and the IsNode pair follow the NiRefObject slots)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        if (!pkRTTI)
            return 0;
        return IsKindOf(pkRTTI) ? (NiObject*)this : 0;
    }
    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        return pkObject ? pkObject->DynamicCast(pkRTTI) : 0;
    }
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    void* m_spControllers;   // 0x18
    void* m_spExtraData;     // 0x20
};

// src: PC_PDB_2019 (NiMatrix3: three rows of four floats)
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arOther) { Set(arOther.x, arOther.y, arOther.z, arOther.w); return *this; }
    void Set(float afX, float afY, float afZ, float afW) { x = afX; y = afY; z = afZ; w = afW; }

    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_aRows[3];
};

// src: PC_PDB_2019 (NiTransform: rotation, translation, scale)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;   // 0x00
    NiPoint3 m_Translate; // 0x30
    float m_fScale;       // 0x3c
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;     // 0x28
    NiTransform m_kLocal;   // 0x30
};

class NiCamera;

extern const NiMatrix3 DAT_143848810;   // the identity rotation (no map name)
extern const NiRTTI DAT_145c0a0c8;      // the camera RTTI (no map name)
extern const BSFixedString DAT_1458d4ff8;   // the first-person FOV node's name (no map name)

// src: PC_PDB_2019 (NiNode: the child array NiTObjectArray<NiPointer<NiAVObject> > at 0x120)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    char cPad070[0xb0];
    void* m_kChildren_vtbl;     // 0x120
    NiAVObject** m_pBase;       // 0x128
    unsigned short m_usMaxSize; // 0x130
    unsigned short m_usSize;    // 0x132
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShortName, bool abSearchChildren);
};

class TESCameraState
{
public:
    virtual ~TESCameraState();

    char cPad008[0x20];
};

class FirstPersonState : public TESCameraState
{
public:
    void Init3D(NiAVObject& ar3DRoot, NiAVObject* apCameraParent);

    NiPoint3 LastPosition;             // 0x28
    NiPoint3 LastFrameSpringVelocity;  // 0x34
    NiPoint3 DampeningOffset;          // 0x40
    NiAVObject* p1stPersonCameraObj;   // 0x50
    NiNode* p1stPersonFOVControl;      // 0x58
};

// src: PC_PDB_2019 0x141243c40
void FirstPersonState::Init3D(NiAVObject& ar3DRoot, NiAVObject* apCameraParent)
{
    NiAVObject* pFOVControl = BSUtilities::GetObjectByName(&ar3DRoot, DAT_1458d4ff8, true, true);
    p1stPersonFOVControl = pFOVControl ? pFOVControl->IsNode() : 0;

    NiNode* pNode;
    if (apCameraParent)
    {
        apCameraParent->m_kLocal.m_Rotate = DAT_143848810;
        pNode = apCameraParent->IsNode();
    }
    else
    {
        pNode = 0;
    }

    NiAVObject* pCamera = 0;
    while (!pCamera && pNode)
    {
        NiAVObject* pChild;
        if (pNode->GetArrayCount() <= 0)
            pChild = 0;
        else
            pChild = pNode->GetAt(0);
        pCamera = (NiAVObject*)NiObject::DynamicCast(&DAT_145c0a0c8, pChild);
        if (!pCamera)
            pNode = pChild ? pChild->IsNode() : 0;
    }
    if (pCamera)
        p1stPersonCameraObj = pCamera;
    else
        p1stPersonCameraObj = apCameraParent;
}
}   // namespace f4m_141243c40

// @f4 0x141243de0
namespace f4m_141243de0 {
struct Record_141243de0 { unsigned char unknown[0x50]; void* first; void* last; };

void FUN_141243de0(Record_141243de0* self)
{
    self->first = 0;
    self->last = 0;
}
}   // namespace f4m_141243de0

// @f4 0x141243e00
namespace f4m_141243e00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_145a59228;
extern void* DAT_1459da218;
extern void* DAT_145a59220;
Object3* FUN_140b3ba40(void*);
unsigned char FUN_140f42a90(void*, void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bc3ae0();

bool FUN_141243e00(void* apArg1, Object* apArg2)
{
    unsigned char result = FUN_140f42a90(DAT_1459da218, apArg2);
    if (result != 0)
    {
        if ((DAT_145a59228 & 1) == 0)
        {
            DAT_145a59228 = DAT_145a59228 | 1;
            FUN_141b41d40(&DAT_145a59220, "TogglePOV");
            FUN_142936bcc(FUN_142bc3ae0);
        }
        Object2* result4 = (Object2*)apArg2->vf2();
        if ((void*)result4->m0 != (void*)DAT_145a59220)
        {
            Object3* result5 = (Object3*)FUN_140b3ba40(DAT_145a59220);
            Object2* result6 = (Object2*)apArg2->vf2();
            if ((void*)result6->m0 != (void*)result5->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141243e00
