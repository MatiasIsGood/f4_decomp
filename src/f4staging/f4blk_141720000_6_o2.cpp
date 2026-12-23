// src/f4staging/f4blk_141720000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417262a0
namespace f4m_1417262a0 {
// src: PC_PDB_2019 0x1417262a0
// Havok/Behavior/Behavior/Driver/FootIk/hkbFootIkDriver.cpp

struct hkVector4f {
    __m128 m_quad;
};

struct hkQuaternionf {
    hkVector4f m_vec;
};

class hkbFootIkDriver {
public:
    void getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const;

    uint8_t pad00[0x20];                        // hkReferencedObject, m_internalLegData
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
};

// Copies out the vector stored at 0x20. The symbol names this getAlignWithGroundRotation, but the code reads the
// field the layout calls m_errorOutTranslation; the next function (0x1417262b0) reads m_alignWithGroundRotation.
void hkbFootIkDriver::getAlignWithGroundRotation(hkQuaternionf& alignWithGroundRotation) const
{
    alignWithGroundRotation.m_vec.m_quad = m_errorOutTranslation.m_quad;
}
}   // namespace f4m_1417262a0

// @f4 0x1417262b0
namespace f4m_1417262b0 {
// src: PC_PDB_2019 0x1417262b0
// Havok/Behavior/Behavior/Driver/FootIk/hkbFootIkDriver.cpp

struct hkVector4f {
    __m128 m_quad;
};

struct hkQuaternionf {
    hkVector4f m_vec;
};

class hkbFootIkDriver {
public:
    void FUN_1417262b0(hkQuaternionf& alignWithGroundRotation) const;

    uint8_t pad00[0x20];                        // hkReferencedObject, m_internalLegData
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
};

// Copies out the rotation that aligns the feet with the ground.
void hkbFootIkDriver::FUN_1417262b0(hkQuaternionf& alignWithGroundRotation) const
{
    alignWithGroundRotation.m_vec.m_quad = m_alignWithGroundRotation.m_vec.m_quad;
}
}   // namespace f4m_1417262b0

// @f4 0x1417262c0
namespace f4m_1417262c0 {
struct Element_1417262c0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint32_t unk28;   
    uint8_t unk2c;    
    uint8_t unk2d;    
    uint8_t unk2e;    
    uint8_t unk2f;    
};

struct Container_1417262c0
{
    uint64_t unk00;               
    uint64_t unk08;               
    Element_1417262c0* elements;  
    int32_t count;                
};

bool* FUN_1417262c0(Container_1417262c0* container, bool* result)
{
    int64_t count = container->count;
    *result = false;
    for (int64_t index = 0; index < count; ++index)
    {
        if (*result)
            break;
        bool value;
        if (container->elements[index].unk20 != 0 && container->elements[index].unk2c != 0)
            value = true;
        else
            value = false;
        *result = value;
    }
    return result;
}
}   // namespace f4m_1417262c0

// @f4 0x141726310
namespace f4m_141726310 {
struct Obj_141726310
{
    char pad[104];
    float f;
    float FUN_141726310();
};

float Obj_141726310::FUN_141726310()
{
    return f;
}
}   // namespace f4m_141726310

// @f4 0x141726320
namespace f4m_141726320 {
struct hkContainerHeapAllocator {};

template <class T, class A = hkContainerHeapAllocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkVector4f
{
    __m128 m_quad;
    void setZero4() { m_quad = _mm_setzero_ps(); }
};

class hkaFootPlacementIkSolver
{
public:
    virtual ~hkaFootPlacementIkSolver();
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    int m_memSizeAndFlags;
    int m_referenceCount;
};

class hkbFootIkDriver : public hkReferencedObject
{
public:
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        char pad10[16];
        hkaFootPlacementIkSolver* m_footIkSolver;
        float m_verticalError;
        bool m_hitSomething;
        bool m_isPlantedMS;
    };

    void reset();

    hkArray<InternalLegData> m_internalLegData;     // 0x10
    char pad20[0x48];
    float m_worldFromModelFeedback;                 // 0x68
    float m_prevIsFootIkEnabled;                    // 0x6c
    bool m_isSetUp;                                 // 0x70
    bool m_isGroundPositionValid;                   // 0x71
    bool m_isDisabled;                              // 0x72
    float m_timeStep;                               // 0x74
};

// src: PC_PDB_2019 0x141726320
void hkbFootIkDriver::reset()
{
    for (int i = 0; i < m_internalLegData.getSize(); i++)
    {
        if (m_internalLegData[i].m_footIkSolver)
        {
            delete m_internalLegData[i].m_footIkSolver;
            m_internalLegData[i].m_footIkSolver = 0;
            m_internalLegData[i].m_groundPosition.setZero4();
            m_internalLegData[i].m_verticalError = 0.0f;
            m_internalLegData[i].m_hitSomething = false;
            m_internalLegData[i].m_isPlantedMS = false;
        }
    }
    m_worldFromModelFeedback = 0.0f;
    m_prevIsFootIkEnabled = 0.0f;
    m_isSetUp = false;
    m_isGroundPositionValid = false;
    m_timeStep = 0.0f;
}
}   // namespace f4m_141726320

// @f4 0x1417263c0
namespace f4m_1417263c0 {
class HkbFootIkDriver;

struct HkBool
{
    char m_bool;

    operator bool() const { return m_bool != 0; }
};

struct HkVector4f
{
    float m_x, m_y, m_z, m_w;
};

struct HkQuaternionf
{
    float m_x, m_y, m_z, m_w;
};

template <typename T>
struct HkArray
{
    void* m_data;   // 0x00
    int m_size;     // 0x08
    int m_capacity; // 0x0c
};

struct HkBitField
{
    void* m_words;  // 0x00
    int m_numBits;  // 0x08
    int m_capacity; // 0x0c
    void* m_unk10;  // 0x10
};

struct HkReferencedObject
{
    void* m_unk00;  // 0x00
    void* m_unk08;  // 0x08
};

void FUN_141726410(HkbFootIkDriver* apDriver);

class HkbFootIkDriver : public HkReferencedObject
{
public:
    // src: PC_PDB_2019 0x1417263c0
    void setDisabled(HkBool abDisabled);

private:
    HkArray<int> m_internalLegData;              // 0x10
    HkVector4f m_errorOutTranslation;            // 0x20
    HkQuaternionf m_alignWithGroundRotation;     // 0x30
    HkArray<HkQuaternionf> m_prevAnkleRotLSA;    // 0x40
    HkBitField m_prevSetup;                      // 0x50
    float m_worldFromModelFeedback;              // 0x68
    float m_prevIsFootIkEnabled;                 // 0x6c
    HkBool m_isSetUp;                            // 0x70
    HkBool m_isGroundPositionValid;              // 0x71
    HkBool m_isDisabled;                         // 0x72
    float m_timeStep;                            // 0x74
    float m_worldFromModelFeedbackGainGain;      // 0x78
};

void HkbFootIkDriver::setDisabled(HkBool abDisabled)
{
    m_isDisabled = abDisabled;
    if (abDisabled)
        FUN_141726410(this);
}
}   // namespace f4m_1417263c0

// @f4 0x1417263e0
namespace f4m_1417263e0 {
struct Obj_1417263e0
{
    char pad[116];
    float f;
    void FUN_1417263e0(float v);
};

void Obj_1417263e0::FUN_1417263e0(float v)
{
    f = v;
}
}   // namespace f4m_1417263e0

// @f4 0x1417263f0
namespace f4m_1417263f0 {
struct Obj_1417263f0
{
    char pad[116];
    float f;
    float FUN_1417263f0();
};

float Obj_1417263f0::FUN_1417263f0()
{
    return f;
}
}   // namespace f4m_1417263f0

// @f4 0x141726400
namespace f4m_141726400 {
struct FunHost {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
};

uint64_t* FUN_141726400(FunHost* host) {
    return &host->field10;
}
}   // namespace f4m_141726400

// @f4 0x141726410
namespace f4m_141726410 {
void FUN_141726320();

void FUN_141726410(void)
{
    FUN_141726320();
    return;
}
}   // namespace f4m_141726410
