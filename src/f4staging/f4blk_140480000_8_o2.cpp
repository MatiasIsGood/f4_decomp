// src/f4staging/f4blk_140480000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140488030
namespace f4m_140488030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140488030(ManagedObject* const& object)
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
}   // namespace f4m_140488030

// @f4 0x1404880b0
namespace f4m_1404880b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404880b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404880b0

// @f4 0x1404880d0
namespace f4m_1404880d0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404880d0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404880d0

// @f4 0x140488100
namespace f4m_140488100 {
// src: PC_PDB_2019 class layout and scene graph type names
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
struct NiRTTI;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* IsAVObject();
    virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiMatrix3
{
public:
    float m_aafEntry[3][4];
};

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

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: RTTI for the child array type, Gamebryo array layout
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

namespace BSVisit
{
    // src: PC_PDB_2019 enum name, reasoned enumerator names
    enum BSVisitControl
    {
        Continue,
        Stop,
        SkipChildren
    };

    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, Visitor& visitor);

    // src: PC_PDB_2019 0x140488100
    template <>
    BSVisitControl TraverseScenegraphAVObjects<BSVisitControl(NiAVObject*)>(
        NiAVObject* apAVObject, BSVisitControl (&visitor)(NiAVObject*))
    {
        BSVisitControl result = Continue;
        unsigned int index = 0;
        if (apAVObject) {
            result = visitor(apAVObject);
            if (result == SkipChildren) {
                result = Continue;
            } else if (NiNode* node = apAVObject->IsNode()) {
                const unsigned int childCount = node->m_kChildren.m_usSize;
                for (; index < childCount; ++index) {
                    if (result == Stop)
                        break;

                    NiAVObject* child = node->m_kChildren.m_pBase[index].m_pObject;
                    result = TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
        return result;
    }
}
}   // namespace f4m_140488100

// @f4 0x1404881c0
namespace f4m_1404881c0 {
struct NiMatrix3
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

struct NiTransform
{
    NiPoint3 m_Translate;
    NiMatrix3 m_Rotate;
    float m_fScale;
};

struct REFRSyncController
{
    void* vftable;
    uint64_t base0;
    uint64_t base1;
    uint64_t base2;
    uint64_t base3;
    uint64_t base4;
    uint64_t base5;
    uint64_t base6;
    uint64_t base7;
    uint32_t hTarget;
    uint32_t hSource;
    void* spSourceObject;
    void* spSource;
    NiTransform ExtraTrans;
    bool bSyncTranslation;
};

extern "C" unsigned char DAT_142c89da8[];
extern "C" void FUN_141ba68d0(void*);

void* FUN_1404881c0(REFRSyncController* obj)
{
    FUN_141ba68d0(obj);
    obj->vftable = DAT_142c89da8;
    obj->hTarget = 0;
    obj->hSource = 0;
    (&obj->spSourceObject)[0] = 0;
    obj->spSource = 0;
    obj->ExtraTrans.m_fScale = 1.0f;
    return obj;
}
}   // namespace f4m_1404881c0

// @f4 0x140488200
namespace f4m_140488200 {
// addr: 0x140488200
// src: PC_PDB_2019 0x140488200
// src: public symbol name, reasoned constructor sequence
// TESObjectREFRSync::REFRSyncController::REFRSyncController: keeps the source and target handles,
// the counted source objects and the offset transform, then attaches to the target object.

struct NiObjectNET_140488200;
struct NiTimeControllerBase_140488200;

// NiTimeController::NiTimeController
extern void FUN_141ba68d0(NiTimeControllerBase_140488200* self) throw();
// NiTimeController::SetTarget
extern void FUN_141ba69f0(NiTimeControllerBase_140488200* self, NiObjectNET_140488200* apTarget) throw();
// TESObjectREFRSync::REFRSyncController vftable
extern void* DAT_142c89da8[];

// The NiTimeController part, built by its own constructor and then given the controller's table.
struct NiTimeControllerBase_140488200
{
    NiTimeControllerBase_140488200()
    {
        FUN_141ba68d0(this);
        vtable = DAT_142c89da8;
    }

    void* vtable;
    uint8_t unk08[0x48 - 0x08];
};

struct Handle_140488200
{
    Handle_140488200(const Handle_140488200& rhs) : iHandle(rhs.iHandle) {}

    uint32_t iHandle;
};

struct NiRefObject_140488200
{
    void* vtable;
    long m_uiRefCount;
};

struct NiPointer_140488200
{
    NiPointer_140488200(NiRefObject_140488200* p) : m_pObject(p)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }

    NiRefObject_140488200* m_pObject;
};

// Rotation rows, then translation with the scale in the last lane.
struct NiTransform_140488200
{
    NiTransform_140488200(const NiTransform_140488200& o)
    {
        _mm_store_ps((float*)&m_Rotate[0], _mm_load_ps((const float*)&o.m_Rotate[0]));
        _mm_store_ps((float*)&m_Rotate[1], _mm_load_ps((const float*)&o.m_Rotate[1]));
        _mm_store_ps((float*)&m_Rotate[2], _mm_load_ps((const float*)&o.m_Rotate[2]));
        m_Translate.m128_f32[3] = 1.0f;
        _mm_store_ps((float*)&m_Translate, _mm_load_ps((const float*)&o.m_Translate));
    }

    __m128 m_Rotate[3];
    __m128 m_Translate;
};

struct REFRSyncController_140488200
{
    REFRSyncController_140488200(Handle_140488200 ahSource, NiRefObject_140488200* apSourceObject,
                                 NiRefObject_140488200* apSource, Handle_140488200 ahTarget,
                                 NiObjectNET_140488200* apTarget, const NiTransform_140488200& arTrans,
                                 bool abSyncTranslation);

    NiTimeControllerBase_140488200 kController;
    Handle_140488200 hTarget;
    Handle_140488200 hSource;
    NiPointer_140488200 spSourceObject;
    NiPointer_140488200 spSource;
    NiTransform_140488200 ExtraTrans;
    bool bSyncTranslation;
};

REFRSyncController_140488200::REFRSyncController_140488200(Handle_140488200 ahSource,
                                                           NiRefObject_140488200* apSourceObject,
                                                           NiRefObject_140488200* apSource,
                                                           Handle_140488200 ahTarget,
                                                           NiObjectNET_140488200* apTarget,
                                                           const NiTransform_140488200& arTrans,
                                                           bool abSyncTranslation)
    : hTarget(ahTarget), hSource(ahSource), spSourceObject(apSourceObject), spSource(apSource),
      ExtraTrans(arTrans)
{
    bSyncTranslation = abSyncTranslation;
    FUN_141ba69f0(&kController, apTarget);
}
}   // namespace f4m_140488200

// @f4 0x1404882c0
namespace f4m_1404882c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142c89da8[];
void FUN_141ba6950(void*);

void FUN_1404882c0(Object* apArg1)
{
    apArg1->m0 = DAT_142c89da8;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value3->vf1();
        }
    }
    FUN_141ba6950(apArg1);
}
}   // namespace f4m_1404882c0

// @f4 0x140488320
namespace f4m_140488320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c89da8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141ba6950(void*);

void* FUN_140488320(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c89da8;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        long count0 = _InterlockedDecrement((long*)&apArg1->m58->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m50 != 0)
    {
        Object3* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m8) == 0)
        {
            value3->vf1();
        }
    }
    FUN_141ba6950(apArg1);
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
}   // namespace f4m_140488320

// @f4 0x1404883d0
namespace f4m_1404883d0 {
// src: reasoned name

extern unsigned char DAT_1459d9660[];

void* FUN_1404883d0()
{
    return DAT_1459d9660;
}
}   // namespace f4m_1404883d0

// @f4 0x1404883e0
namespace f4m_1404883e0 {
class NiTimeController;

// src: RTTI slot 0x31. The REFRSyncController override accepts every target type.
extern "C" bool FUN_1404883e0(const NiTimeController*)
{
    return true;
}
}   // namespace f4m_1404883e0

// @f4 0x1404883f0
namespace f4m_1404883f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1404883f0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1404883f0

// @f4 0x140488410
namespace f4m_140488410 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140488410(void **item);
};

bool HolderStub::FUN_140488410(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140488410

// @f4 0x140488450
namespace f4m_140488450 {
void FUN_140488470(void* apThis);

void* FUN_140488450(void* apThis)
{
	FUN_140488470(apThis);
	return apThis;
}
}   // namespace f4m_140488450

// @f4 0x140488470
namespace f4m_140488470 {
// src: PC_PDB_2019 0x140488470

class WaterShaderData
{
public:
    void Initialize();

    float         MaxDepth;                  // 0x00
    unsigned int  ShallowWaterColor;         // 0x04
    unsigned int  DeepWaterColor;            // 0x08
    float         ShallowFogColorRange;      // 0x0c
    float         DeepFogColorRange;         // 0x10
    float         ShallowAlpha;              // 0x14
    float         DeepAlpha;                 // 0x18
    float         ShallowFogAlphaRange;      // 0x1c
    float         DeepFogAlphaRange;         // 0x20
    unsigned int  UnderwaterFogColor;        // 0x24
    float         UnderwaterFogAmount;       // 0x28
    float         UnderwaterFogDistNear;     // 0x2c
    float         UnderwaterFogDistFar;      // 0x30
    float         NormalMagnitude;           // 0x34
    float         NormalFalloffShallow;      // 0x38
    float         NormalFalloffDeep;         // 0x3c
    float         ReflectionAmount;          // 0x40
    float         FresnelAmount;             // 0x44
    float         SurfaceEffectFalloff;      // 0x48
    float         DisplacementForce;         // 0x4c
    float         DisplacementVelocity;      // 0x50
    float         DisplacementFalloff;       // 0x54
    float         DisplacementDampener;      // 0x58
    float         DisplacementSize;          // 0x5c
    unsigned int  ReflectionWaterColor;      // 0x60
    float         SunSpecularPower;          // 0x64
    float         SunSpecularMagnitude;      // 0x68
    float         SunSparklePower;           // 0x6c
    float         SunSparkleMagnitude;       // 0x70
    float         LightRadius;               // 0x74
    float         LightBrightness;           // 0x78
    float         Shininess;                 // 0x7c
    float         NoiseWindDirectionA[3];    // 0x80
    float         NoiseWindSpeedA[3];        // 0x8c
    float         AmplitudeA[3];             // 0x98
    float         UVScaleA[3];               // 0xa4
    float         NoiseFalloff[3];           // 0xb0
    float         SiltAmount;                // 0xbc
    unsigned int  LightSiltColor;            // 0xc0
    unsigned int  DarkSiltColor;             // 0xc4
    bool          SsrEnabled;                // 0xc8
};

void WaterShaderData::Initialize()
{
    UnderwaterFogDistNear = 0.0f;
    MaxDepth = 8192.0f;
    ShallowWaterColor = 0x00808000;
    DeepWaterColor = 0x00190000;
    ShallowFogColorRange = 0.6f;
    DeepFogColorRange = 0.3f;
    ShallowAlpha = 0.0f;
    DeepAlpha = 1.0f;
    ShallowFogAlphaRange = 1.0f;
    DeepFogAlphaRange = 0.5f;
    UnderwaterFogColor = 0x00808000;
    UnderwaterFogDistFar = 1000.0f;
    UnderwaterFogAmount = 1.0f;
    NormalMagnitude = 0.5f;
    NormalFalloffShallow = 1.0f;
    NormalFalloffDeep = 0.75f;
    ReflectionAmount = 0.5f;
    FresnelAmount = 0.025f;
    SurfaceEffectFalloff = 0.9f;
    DisplacementForce = 0.4f;
    DisplacementVelocity = 0.6f;
    DisplacementFalloff = 0.985f;
    DisplacementDampener = 10.0f;
    DisplacementSize = 0.05f;
    ReflectionWaterColor = 0x00ffffff;
    SunSpecularPower = 50.0f;
    SunSpecularMagnitude = 1.0f;
    SunSparklePower = 1.0f;
    SunSparkleMagnitude = 1.0f;
    LightRadius = 100000.0f;
    LightBrightness = 1.0f;
    Shininess = 100.0f;
    NoiseWindDirectionA[1] = 0.0f;
    NoiseWindDirectionA[2] = 0.0f;
    NoiseWindDirectionA[0] = 0.0f;
    NoiseWindSpeedA[1] = 0.0f;
    NoiseWindSpeedA[2] = 0.0f;
    NoiseWindSpeedA[0] = 0.0f;
    AmplitudeA[1] = 0.0f;
    AmplitudeA[2] = 0.0f;
    AmplitudeA[0] = 0.0f;
    UVScaleA[2] = 100.0f;
    UVScaleA[1] = 100.0f;
    UVScaleA[0] = 100.0f;
    NoiseFalloff[2] = 300.0f;
    NoiseFalloff[1] = 300.0f;
    NoiseFalloff[0] = 300.0f;
    SiltAmount = 0.0f;
    LightSiltColor = 0xffffffff;
    DarkSiltColor = 0;
    SsrEnabled = true;
}
}   // namespace f4m_140488470

// @f4 0x1404885d0
namespace f4m_1404885d0 {
struct WaterVisualData {
    float depthAmount;
    uint32_t shallowColor;
    uint32_t deepColor;
    float shallowColorRange;
    float deepColorRange;
    float shallowAlpha;
    float deepAlpha;
    float shallowAlphaRange;
    float deepAlphaRange;
    uint32_t underwaterColor;
    float underwaterFogAmount;
    float underwaterFogNear;
    float underwaterFogFar;
    float normalMagnitude;
    float shallowNormalFalloff;
    float deepNormalFalloff;
    float reflectivity;
    float fresnel;
    float surfaceEffectFalloff;
    float displacementForce;
    float displacementVelocity;
    float displacementFalloff;
    float displacementDamping;
    float displacementStartSize;
    uint32_t reflectionColor;
    float sunSpecularPower;
    float sunSpecularMagnitude;
    float sunSparklePower;
    float sunSparkleMagnitude;
    float interiorSpecularRadius;
    float interiorSpecularBrightness;
    float interiorSpecularPower;
    float layer1WindDirection;
    float layer2WindDirection;
    float layer3WindDirection;
    float layer1WindSpeed;
    float layer2WindSpeed;
    float layer3WindSpeed;
    float layer1Amplitude;
    float layer2Amplitude;
    float layer3Amplitude;
    float layer1UvScale;
    float layer2UvScale;
    float layer3UvScale;
    float layer1NoiseFalloff;
    float layer2NoiseFalloff;
    float layer3NoiseFalloff;
    float siltAmount;
    uint32_t siltLightColor;
    uint32_t siltDarkColor;
    uint8_t screenSpaceReflections;
};

struct WaterRecordReader {
    const uint8_t* buffer;
    uint32_t size;
    const uint8_t* cursor;
    uint16_t formVersion;

    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (size_t index = 0; index < sizeof(value); ++index) {
            bytes[index] = *cursor;
            ++cursor;
        }
    }

    void Skip(size_t count)
    {
        cursor += count;
    }

    bool HasData() const
    {
        return static_cast<uint32_t>(cursor - buffer) < size;
    }
};

void FUN_1404885d0(WaterVisualData* water, WaterRecordReader& reader)
{
    if (reader.formVersion < 120) {
        reader.Skip(16);
        reader.Read(water->sunSpecularPower);
        reader.Read(water->reflectivity);
        reader.Read(water->fresnel);
        reader.Skip(12);
        reader.Read(water->shallowColor);
        reader.Read(water->deepColor);
        reader.Read(water->reflectionColor);
        // Skip the two-byte legacy header and its 22-byte payload.
        const uint8_t* legacyCursor = reader.cursor;
        for (size_t byte = 0; byte < sizeof(uint16_t); ++byte) {
            reader.cursor = ++legacyCursor;
        }
        reader.cursor = legacyCursor + 22;
        reader.Read(water->displacementForce);
        reader.Read(water->displacementVelocity);
        reader.Read(water->displacementFalloff);
        reader.Read(water->displacementDamping);
        reader.Read(water->displacementStartSize);
        reader.Read(water->layer1NoiseFalloff);
        reader.Read(water->layer1WindDirection);
        reader.Read(water->layer2WindDirection);
        reader.Read(water->layer3WindDirection);
        reader.Read(water->layer1WindSpeed);
        reader.Read(water->layer2WindSpeed);
        reader.Read(water->layer3WindSpeed);
        reader.Read(water->layer2NoiseFalloff);
        reader.Read(water->layer3NoiseFalloff);
        reader.Skip(8);
        reader.Read(water->underwaterFogAmount);
        reader.Read(water->underwaterFogNear);
        reader.Read(water->underwaterFogFar);
        reader.Skip(4);
        reader.Read(water->interiorSpecularPower);
        reader.Skip(4);
        reader.Read(water->interiorSpecularRadius);
        reader.Read(water->interiorSpecularBrightness);
        reader.Read(water->layer1UvScale);
        reader.Read(water->layer2UvScale);
        reader.Read(water->layer3UvScale);
        reader.Read(water->layer1Amplitude);
        reader.Read(water->layer2Amplitude);
        reader.Read(water->layer3Amplitude);
        reader.Skip(4);
        reader.Read(water->sunSparkleMagnitude);
        reader.Read(water->sunSpecularMagnitude);
        reader.Skip(16);
        reader.Read(water->sunSparklePower);
        return;
    }

    reader.Read(water->depthAmount);
    reader.Read(water->shallowColor);
    reader.Read(water->deepColor);
    reader.Read(water->shallowColorRange);
    reader.Read(water->deepColorRange);
    reader.Read(water->shallowAlpha);
    reader.Read(water->deepAlpha);
    reader.Read(water->shallowAlphaRange);
    reader.Read(water->deepAlphaRange);
    reader.Read(water->underwaterColor);
    reader.Read(water->underwaterFogAmount);
    reader.Read(water->underwaterFogNear);
    reader.Read(water->underwaterFogFar);
    reader.Read(water->normalMagnitude);
    reader.Read(water->shallowNormalFalloff);
    reader.Read(water->deepNormalFalloff);
    reader.Read(water->reflectivity);
    reader.Read(water->fresnel);
    reader.Read(water->surfaceEffectFalloff);
    reader.Read(water->displacementForce);
    reader.Read(water->displacementVelocity);
    reader.Read(water->displacementFalloff);
    reader.Read(water->displacementDamping);
    reader.Read(water->displacementStartSize);
    reader.Read(water->reflectionColor);
    reader.Read(water->sunSpecularPower);
    reader.Read(water->sunSpecularMagnitude);
    reader.Read(water->sunSparklePower);
    reader.Read(water->sunSparkleMagnitude);
    reader.Read(water->interiorSpecularRadius);
    reader.Read(water->interiorSpecularBrightness);
    reader.Read(water->interiorSpecularPower);
    reader.Read(water->layer1WindDirection);
    reader.Read(water->layer2WindDirection);
    reader.Read(water->layer3WindDirection);
    reader.Read(water->layer1WindSpeed);
    reader.Read(water->layer2WindSpeed);
    reader.Read(water->layer3WindSpeed);
    reader.Read(water->layer1Amplitude);
    reader.Read(water->layer2Amplitude);
    reader.Read(water->layer3Amplitude);
    reader.Read(water->layer1UvScale);
    reader.Read(water->layer2UvScale);
    reader.Read(water->layer3UvScale);
    reader.Read(water->layer1NoiseFalloff);
    reader.Read(water->layer2NoiseFalloff);
    reader.Read(water->layer3NoiseFalloff);

    if (reader.HasData()) {
        reader.Read(water->siltAmount);
        reader.Read(water->siltLightColor);
        reader.Read(water->siltDarkColor);
        if (reader.HasData())
            reader.Read(water->screenSpaceReflections);
    }
}
}   // namespace f4m_1404885d0
