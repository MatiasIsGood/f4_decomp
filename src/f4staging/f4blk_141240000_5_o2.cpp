// src/f4staging/f4blk_141240000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141245040
namespace f4m_141245040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141245040(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141245040

// @f4 0x141245090
namespace f4m_141245090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141245090(ManagedObject* const& object)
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
}   // namespace f4m_141245090

// @f4 0x1412450f0
namespace f4m_1412450f0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1412450f0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412450f0

// @f4 0x141245110
namespace f4m_141245110 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_141245110(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_141245110

// @f4 0x141245140
namespace f4m_141245140 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_141245140(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141245140

// @f4 0x141245160
namespace f4m_141245160 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* owner, void* entry);

bool FUN_141245160(void* entry)
{
    FUN_140109b50(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_141245160

// @f4 0x1412451b0
namespace f4m_1412451b0 {
struct EntryFilter1412451b0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_1412451b0(const EntryFilter1412451b0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412451b0

// @f4 0x1412451f0
namespace f4m_1412451f0 {
void FUN_1400115b0(void* apArg1);

int FUN_1412451f0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1412451f0

// @f4 0x141245230
namespace f4m_141245230 {
struct Form_141245230
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141245230
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141245230** form);

struct Functor_141245230
{
    const uint8_t* formType;
    Collector_141245230** collector;

    uint32_t operator()(Form_141245230** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141245230(Functor_141245230* self, Form_141245230** form)
{
    return (*self)(form);
}
}   // namespace f4m_141245230

// @f4 0x1412452b0
namespace f4m_1412452b0 {
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void FUN_1412452b0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::FUN_1412452b0()
{
    this->BSInputEventUser::BSInputEventUser();
}
}   // namespace f4m_1412452b0

// @f4 0x1412452d0
namespace f4m_1412452d0 {
// src: modding community (Setting: a game setting, its value at +8)
struct FreeCameraSetting {
    void* vtable;
    float value;   // 08
    uint32_t pad0C;
    const char* name;  // 10
};

// src: modding community (NiPoint2)
struct FreeCameraPoint2 {
    float x;
    float y;
};

extern FreeCameraSetting DAT_143846568;  // the first setting the free camera overrides
extern FreeCameraSetting DAT_14379a5c8;  // the second one
extern float DAT_143804938;              // the first setting's free-camera value
extern float DAT_145adaf40;              // the saved values, restored when the camera ends
extern float DAT_145adaf44;
extern FreeCameraPoint2 DAT_143845a70;   // NiPoint2::ZERO
extern void* DAT_1458d0780;              // the player controls

void FUN_141c91e10(FreeCameraSetting* setting);              // reports a changed setting
void FUN_141b20e00(void* controls, int context, bool enable);  // switches the input context

// src: RTTI (.?AVFreeCameraState@@, a TESCameraState); fields from this function
struct FreeCameraStateView {
    uint8_t unk00[0x3c];
    FreeCameraPoint2 rotation;  // 3C
    uint8_t unk44[0x10];
    uint16_t unk54;             // 54
};

// src: modding community (TESCameraState::Begin, slot 9, overridden by FreeCameraState) and RTTI. Saves and overrides
// two camera settings, resets the state's rotation, and switches to input context 3.
void Begin(FreeCameraStateView* state)
{
    DAT_145adaf40 = DAT_143846568.value;
    DAT_143846568.value = DAT_143804938;
    FUN_141c91e10(&DAT_143846568);
    DAT_145adaf44 = DAT_14379a5c8.value;
    DAT_14379a5c8.value = 0.0f;
    FUN_141c91e10(&DAT_14379a5c8);
    state->unk54 = 0;
    state->rotation.x = DAT_143845a70.x;
    state->rotation.y = DAT_143845a70.y;
    FUN_141b20e00(DAT_1458d0780, 3, true);
}
}   // namespace f4m_1412452d0

// @f4 0x141245370
namespace f4m_141245370 {
extern unsigned char DAT_14379a5c8[];
extern float DAT_14379a5d0;
extern unsigned char DAT_143846568[];
extern float DAT_143846570;
extern void* DAT_1458d0780;
extern float DAT_145adaf40;
extern float DAT_145adaf44;

void FUN_141b20f00(void*);
void FUN_141c91e10(void*);

void FUN_141245370()
{
    DAT_143846570 = DAT_145adaf40;
    FUN_141c91e10(DAT_143846568);
    DAT_14379a5d0 = DAT_145adaf44;
    FUN_141c91e10(DAT_14379a5c8);
    FUN_141b20f00(DAT_1458d0780);
}
}   // namespace f4m_141245370

// @f4 0x141245560
namespace f4m_141245560 {
// src: modding community (NiMatrix3)
struct NiMatrix3
{
    float entry[3][3];
};

void FUN_141b92840(NiMatrix3* matrix, float x, float y, float z); // FromEulerAnglesXYZ
void FUN_141ba94c0(void* rotation, const NiMatrix3* matrix);      // NiQuaternion::FromRotation

// src: RTTI
class FreeCameraState
{
public:
    void FUN_141245560(void* rotation);

    uint8_t unk00[0x34];
    float   yaw;   // 0x34
    float   pitch; // 0x38
};

// Virtual slot 12: the camera rotation from its pitch and yaw.
void FreeCameraState::FUN_141245560(void* rotation)
{
    NiMatrix3 matrix;
    FUN_141b92840(&matrix, pitch, yaw, 0.0f);
    FUN_141ba94c0(rotation, &matrix);
}
}   // namespace f4m_141245560

// @f4 0x1412455a0
namespace f4m_1412455a0 {
// src: REASONED copies the observed fields in order.
void CopyDword28To0And2CTo4And30To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[10];
    dest[1] = src[11];
    dest[2] = src[12];
}
}   // namespace f4m_1412455a0

// @f4 0x1412455c0
namespace f4m_1412455c0 {
struct Localm38;
struct Object;
struct Local8;

struct Localm38
{
	char pad00[0x30];
};

struct Member34_Object
{
	char data[0x4];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x34];
	Member34_Object k34;
	Member38_Object k38;
};

struct Local8
{
	char pad00[0x8];
};

void FUN_1401a27b0(unsigned __int64, void*);
void FUN_141b926f0(void*, void*, void*, void*);

void FUN_1412455c0(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	Local8 kLocal8;
	FUN_1401a27b0(auiArg1, &kLocalm38);
	FUN_141b926f0(&kLocalm38, &apThis->k38, &apThis->k34, &kLocal8);
}
}   // namespace f4m_1412455c0

// @f4 0x141245600
namespace f4m_141245600 {
struct GlobalState_141245600
{
    uint8_t unk00[0x1aa];                     
    uint8_t flag;                             
};

extern GlobalState_141245600* DAT_1458ceb28;
extern uint8_t DAT_143846358;
extern uint32_t DAT_145ad4308;
extern uint64_t DAT_145ad4300;
extern uint64_t DAT_145adaf48;
extern uint64_t DAT_145adaf50;
extern uint64_t DAT_145adaf58;
extern uint64_t DAT_145adaf60;
extern uint64_t DAT_145adaf68;
extern const char DAT_142cec3c4[];
extern uint8_t DAT_142be5990[];

void FUN_141b41d40(uint64_t* storage, const char* text);
void FUN_142936bcc(void* target);

struct Object_141245600;

struct ResultObject_141245600
{
    uint64_t name;                            
};

struct ObjectVtable_141245600
{
    void* unk00;                              
    void* unk08;                              
    ResultObject_141245600* (*unk10)(Object_141245600* self);  
};

struct Object_141245600
{
    ObjectVtable_141245600* vtable;           
    uint8_t unk08[4];                         
    uint32_t flags;                           
};

bool FUN_141245600(void* unused, Object_141245600* object)
{
    if (DAT_1458ceb28->flag != 0 && DAT_143846358 != 0 && object->flags == 1)
        return true;

    ResultObject_141245600* result = object->vtable->unk10(object);

    uint32_t flags = DAT_145ad4308;
    if ((flags & 1) == 0)
    {
        DAT_145ad4308 = flags | 1;
        FUN_141b41d40(&DAT_145ad4300, DAT_142cec3c4);
        FUN_142936bcc(DAT_142be5990);
    }

    uint64_t name = result->name;
    return name == DAT_145ad4300 ||
           name == DAT_145adaf48 ||
           name == DAT_145adaf50 ||
           name == DAT_145adaf58 ||
           name == DAT_145adaf60 ||
           name == DAT_145adaf68;
}
}   // namespace f4m_141245600

// @f4 0x141245870
namespace f4m_141245870 {
class PlayerCamera {
private:
    char cameraState[0x1aa];

public:
    bool useGamepadForFreeCamera;
};

extern PlayerCamera* DAT_1458ceb28;

class ThumbstickEvent {
private:
    char inputEventData[0x30];

public:
    enum THUMBSTICK_ID {
        kLeft = 0xB,
        kRight = 0xC,
    };

    THUMBSTICK_ID thumbstick;
    bool handled;
    float x;
    float y;
};

class FreeCameraState {
public:
    virtual void HandleEvent(const ThumbstickEvent* event);

private:
    struct NiPoint2 {
        NiPoint2(float xValue, float yValue) : x(xValue), y(yValue) {}
        NiPoint2& operator=(const NiPoint2& point) {
            x = point.x;
            y = point.y;
            return *this;
        }

        float x;
        float y;
    };

    char cameraState[0x3c];
    NiPoint2 moveInput;
    NiPoint2 lookInput;
};

// src: PC_PDB_2019 0x141245870
void FreeCameraState::HandleEvent(const ThumbstickEvent* event) {
    if (DAT_1458ceb28->useGamepadForFreeCamera) {
        switch (event->thumbstick) {
        case ThumbstickEvent::kLeft:
            moveInput = NiPoint2(event->x, event->y);
            break;
        case ThumbstickEvent::kRight:
            lookInput = NiPoint2(event->x, event->y);
            break;
        }
    }
}
}   // namespace f4m_141245870

// @f4 0x1412458c0
namespace f4m_1412458c0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);
extern "C" void FUN_140d09eb0(void* self, const void* src, uint32_t a, uint32_t b, uint32_t c);

struct Src_1412458c0 {
    uint8_t unk00[0x28];
    float f28;
    float f2c;
    float f30;
    uint8_t unk34[8];
    uint8_t unk3c[0x18];
    uint16_t u54;
    uint8_t u56;
    uint8_t u57;
};

struct Dst_1412458c0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1412458c0(Src_1412458c0* src, Dst_1412458c0* dst)
{
    uint32_t idx = dst->size + 0xc;
    float f28 = src->f28;
    float f2c = src->f2c;
    float f30 = src->f30;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    uint8_t* p = dst->data + dst->size;
    *reinterpret_cast<float*>(p) = f28;
    *reinterpret_cast<float*>(p + 4) = f2c;
    *reinterpret_cast<float*>(p + 8) = f30;
    dst->size = idx;

    FUN_140d09eb0(dst, &src->unk34, 8, 4, 0);
    FUN_140d09eb0(dst, &src->unk3c, 8, 4, 0);

    uint32_t idx2 = dst->size + 2;
    uint16_t v54 = src->u54;
    if (idx2 > dst->capacity) {
        FUN_140d0a110(dst, idx2);
    }
    *reinterpret_cast<uint16_t*>(dst->data + dst->size) = v54;
    dst->size = idx2;

    uint32_t idx3 = idx2 + 1;
    uint8_t v56 = src->u56;
    if (idx3 > dst->capacity) {
        FUN_140d0a110(dst, idx3);
    }
    *(dst->data + dst->size) = v56;
    dst->size = idx3;

    uint32_t idx4 = idx3 + 1;
    uint8_t v57 = src->u57;
    if (idx4 > dst->capacity) {
        FUN_140d0a110(dst, idx4);
    }
    *(dst->data + dst->size) = v57;
    dst->size = idx4;
}
}   // namespace f4m_1412458c0

// @f4 0x141245a00
namespace f4m_141245a00 {
extern unsigned __int64 DAT_1458ceb28;

// src: PDB 1.10.155 - BSTPoint2<float, BSTPointDefaultOps<float> >
struct BSTPoint2Float
{
    float x;
    float y;
};

// src: PDB 1.10.155 - FreeCameraState layout (TESCameraState base is 0x28 bytes)
struct FreeCameraState
{
    char base[0x28];
    NiPoint3 Translation;       // 0x28
    BSTPoint2Float Rotation;    // 0x34
    BSTPoint2Float UpDown;      // 0x3c
    BSTPoint2Float LeftThumbstick;  // 0x44
    BSTPoint2Float RightThumbstick; // 0x4c
    short iWorldZDirection;     // 0x54
    bool bRunInput;             // 0x56
    bool bLockToZPlane;         // 0x57

    void LoadGame(void* apLoadGameBuffer);  // src: PDB 1.10.155
};

extern "C" bool FUN_14124e7f0(unsigned __int64 camera, unsigned int cameraId);
extern "C" void FUN_140d06e20(void* buffer, void* data, unsigned int size, unsigned int elemSize);

// src: PDB 1.10.155 - FreeCameraState::LoadGame
void FreeCameraState::LoadGame(void* apLoadGameBuffer)
{
    NiPoint3 tempPosition;
    char tempData;
    bool* pLastData;

    if (!FUN_14124e7f0(DAT_1458ceb28, 3))
    {
        FUN_140d06e20(apLoadGameBuffer, &this->Translation, sizeof(this->Translation), sizeof(float));
        FUN_140d06e20(apLoadGameBuffer, &this->Rotation, 8, 4);
        FUN_140d06e20(apLoadGameBuffer, &this->UpDown, 8, 4);
        FUN_140d06e20(apLoadGameBuffer, &this->iWorldZDirection, 2, 2);
        FUN_140d06e20(apLoadGameBuffer, &this->bRunInput, 1, 1);
        pLastData = &this->bLockToZPlane;
    }
    else
    {
        FUN_140d06e20(apLoadGameBuffer, &tempPosition, sizeof(tempPosition), sizeof(float));
        FUN_140d06e20(apLoadGameBuffer, &tempData, 8, 4);
        FUN_140d06e20(apLoadGameBuffer, &tempData, 8, 4);
        FUN_140d06e20(apLoadGameBuffer, &tempData, 2, 2);
        FUN_140d06e20(apLoadGameBuffer, &tempData, 1, 1);
        pLastData = (bool*)&tempData;
    }
    FUN_140d06e20(apLoadGameBuffer, pLastData, 1, 1);
}
}   // namespace f4m_141245a00

// @f4 0x141245b30
namespace f4m_141245b30 {
// src: PC_PDB_2019 0x141245b30 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and static names, bases, slots, layouts)

class BGSSaveFormBuffer;

// src: PDB 1.10.155 (the virtual destructor; the size, 0x28)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

private:
    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (member, GetRevertOnly; the flag's bit from the game's own copy of GetRevertOnly, 0x14042b580;
// the size, 0x28)
class BGSLoadFormData
{
public:
    bool GetRevertOnly() { return ((usFlags >> 2) & 1) != 0; }

private:
    uint8_t unknown000[0x20];
    unsigned short usFlags;
    uint8_t unknown022[0x6];
};

// src: PDB 1.10.155 (bases)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PDB 1.10.155 (members, the copy assignment it declares, with its parameter)
class NiPoint3
{
public:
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

// src: PDB 1.10.155 (members, the copy assignment it declares, with its parameter)
template <class T>
class BSTPoint2Base
{
public:
    BSTPoint2Base& operator=(const BSTPoint2Base& arPointBase)
    {
        x = arPointBase.x;
        y = arPointBase.y;
        return *this;
    }

    T x;
    T y;
};

// src: PDB 1.10.155
template <class T>
class BSTPointDefaultOps
{
};

// src: PDB 1.10.155 (bases)
template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, private Ops
{
};

// NiPoint3::ZERO (src: PDB 1.10.155), not named in the shared map
extern const NiPoint3 DAT_145c08da0;
// BSTPoint2<float, BSTPointDefaultOps<float> >::ZERO (src: PDB 1.10.155), the one instance this unit reads, not named
// in the shared map
extern const BSTPoint2<float, BSTPointDefaultOps<float> > DAT_143845a70;

// src: PDB 1.10.155 (the virtual destructor, SaveGame, LoadGame and Revert in slots 14 to 16; the size, 0x28)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (base, members, Revert; the size, 0x58)
class FreeCameraState : public TESCameraState
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    NiPoint3 Translation;
    BSTPoint2<float, BSTPointDefaultOps<float> > Rotation;
    BSTPoint2<float, BSTPointDefaultOps<float> > UpDown;
    uint8_t unknown044[0x10];
    short iWorldZDirection;
    bool bRunInput;
    bool bLockToZPlane;
};

// On a revert-only load, puts the camera back at the origin with no rotation or vertical movement and clears its
// direction and input flags.
void FreeCameraState::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetRevertOnly())
    {
        Translation = DAT_145c08da0;
        Rotation = DAT_143845a70;
        UpDown = DAT_143845a70;
        iWorldZDirection = 0;
        bRunInput = false;
        bLockToZPlane = false;
    }
}
}   // namespace f4m_141245b30

// @f4 0x141245f80
namespace f4m_141245f80 {
void FUN_140d09eb0(void*, void*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141245f80(void* p0, void* p1, void* p2, uint32_t p3)
{
    FUN_140d09eb0(p0, p1, p2, 4, p3);
}
}   // namespace f4m_141245f80
