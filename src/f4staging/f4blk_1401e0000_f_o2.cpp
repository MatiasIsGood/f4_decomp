// src/f4staging/f4blk_1401e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "havok_base.h"

// @f4 0x1401ef130
namespace f4m_1401ef130 {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long count;
};

struct VisitTarget;
struct Item;
struct VisitFilter;

struct Reference
{
    uint64_t objectPrefix[4];
    HandleRefCount handle;
    uint64_t referenceState[26];
    VisitTarget* target;
};

struct ReferencePointer
{
    Reference* object;

    void Release()
    {
        if (object)
        {
            HandleRefCount& handle = object->handle;
            if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
            {
                handle.DeleteThis();
            }
        }
    }
};

struct VisitContext
{
    Item* item;
    uint32_t* result;
};

extern uint32_t DAT_1458dfdbc;
extern VisitFilter* DAT_1458dff40;

void FUN_14000ab60(const uint32_t& handle, Reference*& reference);
void FUN_1402266c0(VisitTarget* target, VisitContext* context, VisitFilter* filter);

uint32_t FUN_1401ef130(Item* item)
{
    uint32_t result = 0;
    ReferencePointer resolved = {0};
    FUN_14000ab60(DAT_1458dfdbc, resolved.object);
    ReferencePointer found = resolved;
    if (found.object)
    {
        VisitContext context = {item, &result};
        FUN_1402266c0(found.object->target, &context, DAT_1458dff40);
    }
    const uint32_t value = result;
    found.Release();
    return value;
}
}   // namespace f4m_1401ef130

// @f4 0x1401ef1d0
namespace f4m_1401ef1d0 {
extern uint8_t DAT_1458df5e5;
extern bool DAT_1458df5eb;
extern bool DAT_1458df5ec;

void FUN_14020a3a0(void*);

void FUN_1401ef1d0(void*, void* object)
{
    if (DAT_1458df5e5 == 0) {
        FUN_14020a3a0(object);
        return;
    }
    DAT_1458df5eb = true;
    DAT_1458df5ec = true;
}
}   // namespace f4m_1401ef1d0

// @f4 0x1401ef200
namespace f4m_1401ef200 {
extern void* DAT_1458d0780;
extern uint32_t* DAT_1458df738;

void FUN_141b21ea0(void* target, uint32_t value, int mode, uint8_t flag, int priority);

void FUN_1401ef200(uint8_t enable)
{
    uint8_t disabled = (enable == 0);
    FUN_141b21ea0(DAT_1458d0780, *DAT_1458df738, 1, disabled, 2);
    FUN_141b21ea0(DAT_1458d0780, *DAT_1458df738, 2, disabled, 2);
}
}   // namespace f4m_1401ef200

// @f4 0x1401ef270
namespace f4m_1401ef270 {
extern uint8_t DAT_1458df5e5;

uint32_t FUN_1401ef270()
{
    return DAT_1458df5e5;
}
}   // namespace f4m_1401ef270

// @f4 0x1401ef280
namespace f4m_1401ef280 {
extern unsigned char DAT_1436dc2d8[];
extern unsigned char DAT_1436dc2e0[];
extern unsigned char DAT_1436dc2e8[];
extern unsigned char DAT_1436dc2f0[];
extern unsigned char DAT_1436dc2f8[];
void FUN_140161f20(void*);
void FUN_1402126e0();
void FUN_14037d500(void*);
void FUN_140435880(void*);
void FUN_140436ad0(void*);
void FUN_140dfc9c0(void*);

void FUN_1401ef280()
{
    FUN_140436ad0(DAT_1436dc2d8);
    FUN_140435880(DAT_1436dc2e0);
    FUN_140161f20(DAT_1436dc2e8);
    FUN_14037d500(DAT_1436dc2f0);
    FUN_1402126e0();
    FUN_140dfc9c0(DAT_1436dc2f8);
}
}   // namespace f4m_1401ef280

// @f4 0x1401ef2d0
namespace f4m_1401ef2d0 {
// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    uint8_t unk000[0xB1C];
    uint32_t uiGrabbedHandle;  // B1C
};

extern TESObjectREFR* DAT_145aa4388;       // the player
extern const uint32_t DAT_1438cce04;       // the invalid handle
extern hkReferencedObject* DAT_1458e09a0;  // the workshop's placement shape
extern float DAT_1467230d0;                // the highlight's fade value

extern Setting DAT_1436dbc40;  // highlight colour red
extern Setting DAT_1436dbc58;  // highlight colour green
extern Setting DAT_1436dbc70;  // highlight colour blue
extern Setting DAT_1436dbc88;  // a bool: use the placement colour
extern Setting DAT_1436dbca0;  // a bool: fade direction
extern Setting DAT_1436dbcb8;  // fade value A
extern Setting DAT_1436dbcd0;  // fade value B

// src: PC_PDB_2019 (class and member names)
class ImageSpaceEffectVatsTarget {
public:
    static void SetOverrideColor(float afRed, float afGreen, float afBlue);
};

namespace Workshop {
    // src: PC_PDB_2019 (class and member names)
    class PlacementItemData {
    public:
        void Clear();
    };

    void KillSDM();
}

// Workshop helpers (unnamed in the shared symbol map)
void FUN_140217bf0();
void FUN_142834180();
void FUN_140436b00(void* apObject);
void FUN_1404358b0(void* apObject);
void FUN_140161f50(void* apObject);
void FUN_14037d530(void* apObject);
void FUN_140dfc9f0(void* apObject);

extern char DAT_1436dc2d8[8];
extern char DAT_1436dc2e0[8];
extern char DAT_1436dc2e8[8];
extern char DAT_1436dc2f0[8];
extern char DAT_1436dc2f8[8];
extern Workshop::PlacementItemData DAT_1458dfe60;

enum HighlightMode_1401ef2d0 {
    kHighlight_Placement,
    kHighlight_Grabbed,
    kHighlight_Invalid,
    kHighlight_Selected,
    kHighlight_Faded,
    kHighlight_Scrap,
    kHighlight_None
};

// src: PC_PDB_2019 0x1401ef2d0
void Workshop::KillSDM()
{
    FUN_140217bf0();
    const bool bHasShape = DAT_1458e09a0 != nullptr;
    if (bHasShape) {
        DAT_1458e09a0->removeReference();
    }
    DAT_1458e09a0 = nullptr;
    const HighlightMode_1401ef2d0 aeMode = DAT_145aa4388->uiGrabbedHandle != DAT_1438cce04 ? kHighlight_Grabbed : kHighlight_None;
    DAT_1467230d0 = DAT_1436dbca0.uValue.b ? DAT_1436dbcb8.uValue.f : DAT_1436dbcd0.uValue.f;
    switch (aeMode) {
    case kHighlight_Grabbed:
        DAT_1467230d0 = DAT_1436dbca0.uValue.b ? DAT_1436dbcd0.uValue.f : DAT_1436dbcb8.uValue.f;
    case kHighlight_Placement:
        if (DAT_1436dbc88.uValue.b) {
            ImageSpaceEffectVatsTarget::SetOverrideColor(0.49f, 0.99f, 0.42f);
            break;
        }
        FUN_142834180();
        break;
    case kHighlight_Invalid:
        ImageSpaceEffectVatsTarget::SetOverrideColor(DAT_1436dbc40.uValue.f, DAT_1436dbc58.uValue.f,
                                                     DAT_1436dbc70.uValue.f);
        break;
    case kHighlight_Faded:
        ImageSpaceEffectVatsTarget::SetOverrideColor(DAT_1436dbc40.uValue.f - 0.1f, DAT_1436dbc58.uValue.f - 0.1f,
                                                     DAT_1436dbc70.uValue.f - 0.1f);
        break;
    case kHighlight_Selected:
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.93f, 0.337f, 0.2157f);
        break;
    case kHighlight_Scrap:
        ImageSpaceEffectVatsTarget::SetOverrideColor(1.0f, 0.843f, 0.0f);
        break;
    default:
        FUN_142834180();
        break;
    }
    FUN_140436b00(DAT_1436dc2d8);
    FUN_1404358b0(DAT_1436dc2e0);
    FUN_140161f50(DAT_1436dc2e8);
    FUN_14037d530(DAT_1436dc2f0);
    FUN_140dfc9f0(DAT_1436dc2f8);
    DAT_1458dfe60.Clear();
}
}   // namespace f4m_1401ef2d0
