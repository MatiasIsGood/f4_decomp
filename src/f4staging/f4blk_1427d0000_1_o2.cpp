// src/f4staging/f4blk_1427d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1427d12f0
namespace f4m_1427d12f0 {
extern "C" int DAT_1438c4e6c;

struct Self1427d12f0 {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8;
    int value; // 0x1B0
};

// src: reasoned - copies the global int into the member at +0x1B0.
void FUN_1427d12f0(Self1427d12f0* self)
{
    self->value = DAT_1438c4e6c;
}
}   // namespace f4m_1427d12f0

// @f4 0x1427d1310
namespace f4m_1427d1310 {
extern int DAT_1438c4e6c;
struct Object_1427d1310 {
    char pad00[0x108];
    uint64_t flags;  // 108
    char pad110[0x90];
    float a;         // 1A0
    float b;         // 1A4
    char pad1a8[8];
    int32_t value;   // 1B0
    float c;         // 1B4
};

// Unless flag bit 37 is set, when the value is 20 below the limit at 0x1438c4e6c: resets the three weights and sets the flag.
void FUN_1427d1310(Object_1427d1310* object)
{
    uint64_t flags = object->flags;
    if (!(static_cast<uint8_t>(flags >> 37) & 1) && object->value < DAT_1438c4e6c - 20) {
        object->c = 1.0f;
        object->b = 1.0f;
        object->a = 1.0f;
        object->flags = flags | 0x2000000000;
    }
}
}   // namespace f4m_1427d1310

// @f4 0x1427d1870
namespace f4m_1427d1870 {
extern const float DAT_142c48d60;     // 1.0f
extern const float DAT_1438c4e5c;
extern const float DAT_1438c4e60;
extern const float DAT_146721a30;
extern float DAT_146721948[];
extern float DAT_146721978[];
extern float DAT_1467219a8[];
extern float DAT_1467219d8[];
extern char DAT_146721a48;
extern bool DAT_146721bc4;

class Object_1427d1870
{
public:
    virtual void v00();
    virtual void v01();
    virtual void* GetType();             // 0x10

    char pad08[0xb4];
    float level;                         // 0xbc
    char pad0c0[0x48];
    uint64_t flags;                      // 0x108
    char pad110[0xc];
    uint8_t kind;                        // 0x11c

    void FUN_1427d1870(float* first, float* second);
};

void Object_1427d1870::FUN_1427d1870(float* first, float* second)
{
    float scale = DAT_142c48d60;
    if ((uint8_t)(flags >> 32) & 1)
        scale = powf(DAT_1438c4e60, logf(level / DAT_1438c4e5c) * DAT_146721a30);
    uint32_t index;
    if (kind == 4 && GetType() == &DAT_146721a48)
        index = 4;
    else
        index = 1;
    *first = (DAT_146721bc4 ? DAT_1467219a8[index] : DAT_146721948[index]) * scale;
    *second = (DAT_146721bc4 ? DAT_1467219d8[index] : DAT_146721978[index]) * scale;
}
}   // namespace f4m_1427d1870

// @f4 0x1427d1aa0
namespace f4m_1427d1aa0 {
// The state shared by one pass over a collection.
struct VisitState {
    bool GetChanged() const { return (flags >> 21) & 1; }

    uint8_t unknown00[0x10];
    uint32_t flags;
    uint32_t count;
    int32_t depth;
};

// The root of a static collection.  src: RTTI (BGSStaticCollection::RootFacade)
struct RootFacade {
    bool GetLocked() const { return (flags >> 29) & 1; }

    uint8_t unknown000[0x108];
    uint64_t flags;
    uint8_t unknown110[0x68];
    uint32_t expectedCount;

    void FUN_1427d1aa0(VisitState* state);
};

void FUN_141b99210(RootFacade* root, VisitState* state);
void FUN_1427d2840(RootFacade* root);
void FUN_1427d28d0(RootFacade* root);
void FUN_1427d2950(RootFacade* root);

// Visits the collection; the outermost pass also refreshes it and records whether it changed.
void RootFacade::FUN_1427d1aa0(VisitState* state)
{
    if (++state->depth == 1) {
        state->count = 0;
        FUN_141b99210(this, state);
        if (state->count == expectedCount && !GetLocked()) {
            FUN_1427d2950(this);
        } else if (state->count != 0) {
            FUN_1427d2840(this);
        } else {
            FUN_1427d28d0(this);
            FUN_1427d2950(this);
        }
    } else {
        FUN_141b99210(this, state);
    }
    if (state->depth == 1) {
        if (state->GetChanged()) {
            flags |= 0x200000000ull;
        } else {
            flags &= ~0x200000000ull;
        }
        state->flags &= ~0x200000u;
    }
    --state->depth;
}
}   // namespace f4m_1427d1aa0

// @f4 0x1427d1b60
namespace f4m_1427d1b60 {
struct NiUpdateData {
    float fTime;              // 0x00
    void* pCamera;            // 0x08
    unsigned int Flags;       // 0x10
    unsigned int RenderObjects; // 0x14
    unsigned int FadeNodeDepth; // 0x18
};

struct NiFlags {
    unsigned __int64 Flags;

    bool TestFlag(unsigned int bit) const { return ((Flags >> bit) & 1) != 0; }
};

struct BSFadeNode {
    char _pad[0x108];          // NiNode base (0x00-0x107)
    NiFlags m_uFlags;          // 0x108 (8 bytes: unsigned __int64 Flags)
    char _pad2[0x68];          // 0x110-0x177
    BSTArrayBase kGeomArray;   // 0x178

    void UpdateTransformAndBounds(NiUpdateData& arUpdateData);
};

void FUN_141b998d0(BSFadeNode* thisPtr, NiUpdateData* updateData);  // NiNode::UpdateTransformAndBounds
void FUN_141b99a20(BSFadeNode* thisPtr, NiUpdateData* updateData);  // NiNode::UpdateTransforms
void FUN_1427d2840(BSFadeNode* thisPtr);  // BSFadeNode::ComputeGeomArray
void FUN_1427d28d0(BSFadeNode* thisPtr);  // BSFadeNode::ClearGeomArray
void FUN_1427d2950(BSFadeNode* thisPtr);  // BSFadeNode::MergeWorldBounds

void BSFadeNode::UpdateTransformAndBounds(NiUpdateData& arUpdateData) // src: PC_PDB_2019 0x1427d1b60
{
    if (++arUpdateData.FadeNodeDepth == 1) {
        arUpdateData.RenderObjects = 0;
        FUN_141b99a20(this, &arUpdateData);
        unsigned int renderObjects = arUpdateData.RenderObjects;
        if (renderObjects != this->kGeomArray.size || this->m_uFlags.TestFlag(29)) {
            if (renderObjects) {
                FUN_1427d2840(this);
                --arUpdateData.FadeNodeDepth;
                return;
            }
            FUN_1427d28d0(this);
        }
        FUN_1427d2950(this);
        --arUpdateData.FadeNodeDepth;
    } else {
        FUN_141b998d0(this, &arUpdateData);
        --arUpdateData.FadeNodeDepth;
    }
}
}   // namespace f4m_1427d1b60

// @f4 0x1427d1bf0
namespace f4m_1427d1bf0 {
class FUN_1427d1bf0_Object;
void FUN_141b99660(FUN_1427d1bf0_Object* object);

// Reasoned: uses the virtual at 0x198 when flag bit 14 (0x108) is set, else the default.
class FUN_1427d1bf0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();    virtual void Update(); // 0x198

    void FUN_1427d1bf0();
    bool HasFlag() const { return flag ? true : false; }

    uint8_t  unk08[0x100];
    uint64_t unkLow : 14;
    uint64_t flag   : 1;
    uint64_t unkHigh : 49;
};

void FUN_1427d1bf0_Object::FUN_1427d1bf0()
{
    if (HasFlag())
        Update();
    else
        FUN_141b99660(this);
}
}   // namespace f4m_1427d1bf0

// @f4 0x1427d1d40
namespace f4m_1427d1d40 {
struct Obj {
    char m_pad_0x0[0x11c];
    unsigned char m_value;
};

void FUN_1427d1d40(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1427d1d40

// @f4 0x1427d1f40
namespace f4m_1427d1f40 {
class BSFlagObject {
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual BSFlagObject* getRelated() = 0;

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
    uint64_t flags; // +0x108
};

void FUN_1427d1f40(BSFlagObject* obj) {
    if (!obj)
        return;
    if (((uint32_t)(obj->flags >> 14) & 1) == 0) return;
    BSFlagObject* related = obj->getRelated();
    if (related)
        related->flags |= (1ULL << 49);
}
}   // namespace f4m_1427d1f40
