// src/f4staging/f4blk_141d90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>

// @f4 0x141d9c690
namespace f4m_141d9c690 {
void FUN_141d9b700(int, void*, void*);

void FUN_141d9c690(void* apArg1, void* apArg2)
{
    FUN_141d9b700(0x3e9, apArg1, apArg2);
}
}   // namespace f4m_141d9c690

// @f4 0x141d9c6b0
namespace f4m_141d9c6b0 {
uint64_t FUN_141da2df0(uint64_t, uint64_t);

void FUN_141d9c6b0(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1 + 0x390);
        if (!(value281 == 0)) {
            FUN_141da2df0(arg2, arg1 + 0x390);
        }
        const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
        if (!(value491 == 0)) {
            FUN_141da2df0(arg2, arg1 + 0x3a0);
        }
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a8);
        if (!(value701 == 0)) {
            FUN_141da2df0(arg2, arg1 + 0x3a8);
        }
    }
}
}   // namespace f4m_141d9c6b0

// @f4 0x141d9c720
namespace f4m_141d9c720 {
class NiAVObject;
class bhkICharOrientationController;

// Character setup description filled in by the caller.  // src: PDB 1.10.155
struct bhkCharacterControllerCinfo
{
    void** vftable;                 // 0x000
    NiAVObject* pObject;            // 0x008
    void* iColFilter;               // 0x010
    void* pWorld;                   // 0x018
    float fAcrobatics;              // 0x020
    float fGravity;                 // 0x024
    int eStartState;                // 0x028
    char unk02c[0x04];
    void* spNiShape;                // 0x030
    void* spManager;                // 0x038
    float fStepHeight;              // 0x040
    float fScale;                   // 0x044
    int eShapeType;                 // 0x048
    unsigned int iPriority;         // 0x04C
    float fCenter;                  // 0x050
    float fHeight;                  // 0x054
    float fRadius;                  // 0x058
    float fDestRadius;              // 0x05C
    float fActorHeight;             // 0x060
    unsigned int uiFlags;           // 0x064
    char unk068[0x08];
    char RotCenter[0x10];           // 0x070
    void* spShapes[2];              // 0x080
    char unk090[0x03];
    bool bHasBumper;                // 0x093
};

// The parts of the character controller this function touches.  // src: PDB 1.10.155
class bhkCharacterController
{
public:
    void** vftable;                                 // 0x000
    char unk008[0x268 - 0x008];
    bhkICharOrientationController* pOrientationCtrl;  // 0x268
    char unk270[0x300 - 0x270];
    unsigned int iFlags;                            // 0x300
    int eWantState;                                 // 0x304
    char unk308[0x318 - 0x308];
    float fAcrobatics;                              // 0x318
    char unk31c[0x330 - 0x31c];
    float fGravity;                                 // 0x330
    char unk334[0x384 - 0x334];
    unsigned int iPriority;                         // 0x384
    char unk388[0x441 - 0x388];
    bool bHasBumper;                                // 0x441

protected:
    void Init(bhkCharacterControllerCinfo const& arInfo);  // src: PC_PDB_2019 0x141d9c720
};

// Per-thread memory-context id, saved and restored around the setup.  // src: reasoned
extern __declspec(thread) int DAT_146a8c9c0;

// Head of the engine memory context handed to the allocator, and its init fence.
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Shared biped orientation controller used when the info asks for no new one.
extern bhkICharOrientationController* DAT_1465434b0;

void FUN_141d9c8d0(bhkCharacterController*, bhkCharacterControllerCinfo const&);      // InitShapes
void FUN_141b0f450(void*, unsigned int*);                                            // UpdateInitState
void* FUN_141b0efd0(void*, unsigned int, unsigned int, bool);                        // Allocate
void* FUN_141e165c0(void*, bhkCharacterController*, NiAVObject*);                     // quad orientation controller ctor

typedef void (*InitPhysicsSystemImplFn)(bhkCharacterController*, bhkCharacterControllerCinfo const&);

// Saves the thread's memory-context id on construction.  // src: reasoned
struct ContextMarker
{
    int saved;

    ContextMarker()
        : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = 0x38;
    }
};

void bhkCharacterController::Init(bhkCharacterControllerCinfo const& arInfo)
{
    ContextMarker marker;

    if ( ((unsigned char)(arInfo.uiFlags >> 25) & 1) != 0 )
        iFlags |= 0x02000000;
    else
        iFlags &= ~0x02000000;

    if ( ((unsigned char)(arInfo.uiFlags >> 26) & 1) != 0 )
        iFlags |= 0x04000000;
    else
        iFlags &= ~0x04000000;

    if ( (arInfo.uiFlags & 1) != 0 )
        iFlags |= 1;
    else
        iFlags &= ~1;

    if ( ((unsigned char)(arInfo.uiFlags >> 19) & 1) != 0 )
        iFlags |= 0x00080000;
    else
        iFlags &= ~0x00080000;

    if ( ((unsigned char)(arInfo.uiFlags >> 30) & 1) != 0 )
        iFlags |= 0x40000000;
    else
        iFlags &= ~0x40000000;

    eWantState = arInfo.eStartState;
    fAcrobatics = arInfo.fAcrobatics;
    fGravity = arInfo.fGravity;
    iPriority = arInfo.iPriority;
    bHasBumper = arInfo.bHasBumper;

    FUN_141d9c8d0(this, arInfo);
    ((InitPhysicsSystemImplFn)vftable[0x190 / 8])(this, arInfo);

    if ( (arInfo.uiFlags & 1) != 0 )
    {
        if ( DAT_1438cce00 != 2 )
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        bhkICharOrientationController* ctrl =
            (bhkICharOrientationController*)FUN_141b0efd0(DAT_1438cc980, 0xE0, 0x10, true);
        if ( ctrl )
            ctrl = (bhkICharOrientationController*)FUN_141e165c0(ctrl, this, arInfo.pObject);

        pOrientationCtrl = ctrl;
    }
    else
    {
        pOrientationCtrl = DAT_1465434b0;
    }

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_141d9c720

// @f4 0x141d9cd50
namespace f4m_141d9cd50 {
struct WorldLock
{
    void FUN_1414b2500();
    void FUN_1414b2640();
};

struct BodyEntry
{
    uint8_t unk00[0x44];
    uint32_t filterInfo;
    void* shape;
    uint8_t unk50[0x40];
};

struct PhysicsWorld
{
    uint8_t unk000[0x20];
    BodyEntry* bodies;
    uint8_t unk028[0x668];
    WorldLock lock;

    BodyEntry* GetBody(int32_t index)
    {
        lock.FUN_1414b2500();
        BodyEntry* body = &bodies[index];
        lock.FUN_1414b2640();
        return body;
    }
};

struct WorldHolder
{
    uint8_t unk00[0x60];
    PhysicsWorld* world;
};

namespace hknpCharacterProxy { struct Contact
{
    uint8_t unk00[0x28];
    int32_t bodyIndex;
    uint32_t shapeKey;
}; }

uint32_t FUN_141d8c310(void* shape, uint32_t shapeKey);
bool FUN_141d8f650(uint32_t material);

class bhkCharacterController
{
public:
    virtual void Unk00();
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
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual WorldHolder* GetWorldHolder();

protected:
    void SetSupportMaterial(const hknpCharacterProxy::Contact& point);
public:

    uint8_t unk008[0x2f8];
    uint32_t flags;
    uint8_t unk304[0x118];
    uint32_t material;
    uint32_t layer;
};

// Caches the material and layer of the body hit at the contact point, once. // src: PC_PDB_2019 0x141d9cd50
void bhkCharacterController::SetSupportMaterial(const hknpCharacterProxy::Contact& point)
{
    if (material == 0 && point.bodyIndex != 0x7fffffff)
    {
        PhysicsWorld* world = (*GetWorldHolder()).world;
        int32_t index = point.bodyIndex;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        world->lock.FUN_1414b2500();
        BodyEntry* body = &world->bodies[index];
        world->lock.FUN_1414b2640();
        layer = body->filterInfo & 0x7f;
        material = FUN_141d8c310(body->shape, point.shapeKey);
        if (FUN_141d8f650(material))
            flags |= 0x1000000;
        else
            flags &= ~0x1000000;
    }
}
}   // namespace f4m_141d9cd50
