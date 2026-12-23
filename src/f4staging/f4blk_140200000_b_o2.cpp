// src/f4staging/f4blk_140200000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <atomic>
#include <stdint.h>

// @f4 0x14020b0a0
namespace f4m_14020b0a0 {
namespace Workshop {
    struct ContextData;
    void CancelActiveEdit(const ContextData& arContext) throw();
    void DestroyCurrentItem(const ContextData& arContext, bool aPreExisting) throw();
    void CreateNewReference(const ContextData& arContext, bool aPreExisting) throw();
    void ToggleEditMode(const ContextData& arContext);
}

struct PlayerCharacter {
    char pad[0xb1c];
    unsigned actorDoingPlayerCommand;
};

extern bool DAT_1436dba81;
extern bool DAT_1458df5f0;
extern unsigned DAT_1458df96c;
extern PlayerCharacter *DAT_145aa4388;
extern unsigned DAT_1438cce04;
extern bool DAT_1436dbca8, DAT_1436dbc90;
extern float DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78;
extern float DAT_1436dbcd8, DAT_1436dbcc0, DAT_1467230d0;
extern void FUN_1428340f0(float aRed, float aGreen, float aBlue) throw();
extern void FUN_142834180() throw();
extern void FUN_1401e82a0(bool abClearTargets) throw();

enum HighlightMode { Default, Alternate, Wire, Blue, DimmedWire, Yellow };

static inline void setBurstAmount(bool alternate) {
    DAT_1467230d0 = alternate ? DAT_1436dbcc0 : DAT_1436dbcd8;
}
static inline void setDefaultColor() {
    if (DAT_1436dbc90)
        FUN_1428340f0(.49f, .99f, .42f);
    else
        FUN_142834180();
}

// src: PC_PDB_2019 0x14020b0a0
void Workshop::ToggleEditMode(const ContextData& arContext)
{
    bool bWasPlacing = DAT_1458df5f0;
    DAT_1436dba81 = !DAT_1436dba81;
    CancelActiveEdit(arContext);
    if (DAT_1436dba81) {
        HighlightMode mode = Default;
        const unsigned& invalid = DAT_1438cce04;
        if (DAT_145aa4388->actorDoingPlayerCommand != invalid)
            mode = Alternate;
        setBurstAmount(DAT_1436dbca8);
        switch (mode) {
        case Alternate:
            DAT_1467230d0 = DAT_1436dbca8 ? DAT_1436dbcd8 : DAT_1436dbcc0;
        case Default:
            setDefaultColor();
            break;
        case Wire:
            FUN_1428340f0(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
            break;
        case DimmedWire:
            FUN_1428340f0(DAT_1436dbc48 - .1f, DAT_1436dbc60 - .1f, DAT_1436dbc78 - .1f);
            break;
        case Blue:
            FUN_1428340f0(.93f, .337f, .2157f);
            break;
        case Yellow:
            FUN_1428340f0(1.f, .843f, 0.f);
            break;
        default:
            FUN_142834180();
            break;
        }
        FUN_1401e82a0(true);
        DestroyCurrentItem(arContext, false);
        DAT_1458df96c = DAT_1438cce04;
    } else {
        DAT_1458df96c = !bWasPlacing ? DAT_1438cce04 : DAT_1458df96c;
        CreateNewReference(arContext, false);
    }
}
}   // namespace f4m_14020b0a0

// @f4 0x14020b310
namespace f4m_14020b310 {
// Workshop::UpdateItemPanDistance  // src: PDB 1.10.155
struct ContextData;

extern float DAT_1436dbeb8;              // Workshop::fItemHoldDistantSpeed  // src: PDB 1.10.155
extern float DAT_1458dfe40;              // Workshop::PlacementItemTranslLS.x  // src: PDB 1.10.155

bool FUN_14021ab90(const ContextData* arContext);  // Workshop::CheckFreeMovePosition  // src: PDB 1.10.155

void __fastcall FUN_14020b310(const ContextData* arContext, bool abLeft, float afGain) // Workshop::UpdateItemPanDistance  // src: PDB 1.10.155
{
    float oldX = DAT_1458dfe40;
    float delta = DAT_1436dbeb8;
    delta = delta * afGain;
    if (!abLeft)
        delta = -delta;
    DAT_1458dfe40 = delta + oldX;
    if (!FUN_14021ab90(arContext))
        DAT_1458dfe40 = oldX;
}
}   // namespace f4m_14020b310

// @f4 0x14020b370
namespace f4m_14020b370 {
extern float DAT_1436dbeb8;
extern float DAT_1458dfe48;
bool FUN_14021ab90();

void FUN_14020b370(void* self, bool increase, float delta) {
    float previous = DAT_1458dfe48;
    float step = DAT_1436dbeb8 * delta;
    if (!increase)
        step = -step;
    DAT_1458dfe48 = previous + step;
    if (!FUN_14021ab90())
        DAT_1458dfe48 = previous;
}
}   // namespace f4m_14020b370

// @f4 0x14020b3d0
namespace f4m_14020b3d0 {
extern float DAT_145c08da0;
extern float DAT_145c08da8;
extern float DAT_142c66a68;
extern float DAT_1458dfe40;
extern float DAT_1458dfe48;
extern float DAT_1458dfe44;

void FUN_14020b3d0()
{
    DAT_1458dfe40 = DAT_145c08da0;
    DAT_1458dfe48 = DAT_145c08da8;
    DAT_1458dfe44 = DAT_142c66a68;
}
}   // namespace f4m_14020b3d0

// @f4 0x14020b410
namespace f4m_14020b410 {
// src: PC_PDB_2019 0x14020b410

struct TESObjectCELL;
struct TESWorldSpace;

namespace Workshop
{
struct ContextData
{
    NiPoint3 LookPos;
    NiPoint3 LookDir;
    float fZAngle;
    TESObjectCELL* pParentCell;
    TESWorldSpace* pWorldSpace;
};

void SetAdjustmentMode(ContextData const& arContext, bool abUseAdjust);
void UpdatePlacementItemTransl(NiPoint3 const& arTransl, ContextData const& arContext);
}

// The reference-count block a handle-referenced object carries at +0x20.
struct BSHandleRefObject
{
    void** vtable;
    std::atomic<long> refCount;

    // Drops one reference; every 0x400th release deletes the object.
    void DecRefCount()
    {
        long count = refCount.fetch_sub(1) - 1;
        if ((count & 0x3ff) == 0)
        {
            void** vt = vtable;
            ((void (*)(BSHandleRefObject*))vt[1])(this);
        }
    }
};

struct TESForm
{
    void** vtable;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
};

struct TESObjectREFR : TESForm
{
    BSHandleRefObject handleRef;  // 0x20
};

extern bool DAT_1458df5e6;    // adjustment mode flag
extern void* DAT_1458df96c;   // handle of the reference being grabbed
extern "C" bool FUN_14000ab60(void* apHandle, void** appOut);
extern "C" void FUN_1401fe530(TESObjectREFR* apRef, NiPoint3* apOut);

// Stores the adjustment mode, then moves the placement item to the preferred grab point of the grabbed reference.
void Workshop::SetAdjustmentMode(Workshop::ContextData const& arContext, bool abUseAdjust)
{
    DAT_1458df5e6 = abUseAdjust;

    TESObjectREFR* spref = 0;
    FUN_14000ab60(&DAT_1458df96c, (void**)&spref);
    TESObjectREFR* ref = spref;
    if (ref)
    {
        NiPoint3 grabPtWS;
        FUN_1401fe530(ref, &grabPtWS);
        Workshop::UpdatePlacementItemTransl(grabPtWS, arContext);
        ref->handleRef.DecRefCount();
    }
}
}   // namespace f4m_14020b410

// @f4 0x14020b490
namespace f4m_14020b490 {
extern uint16_t DAT_1458df5dc;

// Reasoned: whether the global 16-bit counter is nonzero.
bool FUN_14020b490()
{
    return DAT_1458df5dc > 0;
}
}   // namespace f4m_14020b490

// @f4 0x14020b4b0
namespace f4m_14020b4b0 {
uint64_t FUN_1401f8cd0(uint32_t, uint64_t);

extern uint16_t DAT_1458df5dc;

bool FUN_14020b4b0()
{
    uint32_t outputValue1;
    const uint16_t value1 = DAT_1458df5dc;
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_1401f8cd0((static_cast<uint32_t>(value1) + 1), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1 != 0;
}
}   // namespace f4m_14020b4b0

// @f4 0x14020b4f0
namespace f4m_14020b4f0 {
extern "C" uint16_t DAT_1458df5dc;
extern "C" void* FUN_1401f8cd0(uint32_t id, uint32_t* out);

extern "C" bool FUN_14020b4f0()
{
    uint32_t value = 0;
    void* result = FUN_1401f8cd0(DAT_1458df5dc, &value);
    if (result != nullptr && value > 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_14020b4f0

// @f4 0x14020b530
namespace f4m_14020b530 {
struct Local8;
struct Result0;
struct Type2_8;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Result0
{
	char pad00[0x8];
	Type2_8* p8;
};

struct Type2_8
{
	char pad00[0x20];
	unsigned int u20;
};

extern unsigned short DAT_1458df5dc;
Result0* FUN_1401f8cd0(unsigned int, void*);

unsigned char FUN_14020b530()
{
	Local8 kLocal8;
	unsigned int v0 = DAT_1458df5dc;
	kLocal8.u0 = 0;
	Result0* r0 = FUN_1401f8cd0(v0, &kLocal8);
	if (r0)
	{
	Type2_8* v1 = r0->p8;
	if (kLocal8.u0 < (r0->p8->u20 - 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14020b530

// @f4 0x14020b580
namespace f4m_14020b580 {
class TESObjectCELL;

namespace Workshop {

// src: PC_PDB_2019 (struct name). Reasoned layout for the cell field used here.
struct ContextData {
    uint8_t pad00[0x20];
    TESObjectCELL* pCell;  // 0x20
};

// src: PC_PDB_2019 (class name). Reasoned layout for parent, children array, count, and selection flag.
class WorkshopMenuNode {
public:
    uint8_t pad00[0x08];
    WorkshopMenuNode* pParent;     // 0x08
    WorkshopMenuNode** pChildren;  // 0x10
    uint8_t pad18[0x08];
    uint32_t uiChildCount;         // 0x20
    uint8_t pad24[0x24];
    bool bSelected;                // 0x48
};

// src: PC_PDB_2019 (class and member names).
class PlacementItemData {
public:
    void Clear();
};

WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiSelectedIndex);
bool GetAvailableCount(unsigned int& aruiCount, unsigned int auiRow, unsigned int auiIndex);
void CreateNewReference(const ContextData& arContext, bool abForce);
bool CanScrapPlacementRef(bool abCheck);
void ChangeVATSShaderBasedOnNewSelection(TESObjectCELL* apCell);

} // namespace Workshop

extern uint16_t DAT_1458df5dc;                       // currently focused workshop menu row
extern Workshop::PlacementItemData DAT_1458dfe60;    // active placement item data
extern bool DAT_1436dba81;                           // suppresses automatic reference creation when set
extern uint32_t DAT_1438cce04;                       // invalid ObjectRefHandle sentinel
extern uint32_t DAT_1458df96c;                       // current placement reference handle

namespace Workshop {

// Moves selection left or right within the focused workshop row and updates the preview reference and VATS shader.
bool ChangeFocusedRowSelection(bool abLeft, const ContextData& arContext)
{
    bool bChanged = false;
    unsigned int uiIndex = 0;
    WorkshopMenuNode* pNode = GetSelectedWorkshopMenuNode(DAT_1458df5dc, uiIndex);
    if (pNode) {
        if ((!abLeft && uiIndex < pNode->pParent->uiChildCount - 1) || (abLeft && 0 != uiIndex)) {
            bChanged = true;
            unsigned int uiNewIndex = uiIndex + (abLeft ? -1 : 1);
            pNode->bSelected = false;
            pNode->pParent->pChildren[uiNewIndex]->bSelected = true;

            DAT_1458dfe60.Clear();

            uiIndex = 0;
            bool bHasAvailable = GetAvailableCount(uiIndex, DAT_1458df5dc, uiNewIndex) && uiIndex > 0;
            if (!DAT_1436dba81 && bHasAvailable) {
                CreateNewReference(arContext, false);
            }

            if (DAT_1458df96c != DAT_1438cce04 && (bHasAvailable || !CanScrapPlacementRef(true))) {
                ChangeVATSShaderBasedOnNewSelection(arContext.pCell);
            }
        }
    }

    return bChanged;
}

} // namespace Workshop
}   // namespace f4m_14020b580

// @f4 0x14020b690
namespace f4m_14020b690 {
extern uint32_t DAT_1438cce04;
extern uint8_t DAT_1458df5f0;
extern uint32_t DAT_1458df96c;

bool FUN_14020b690()
{
    if (DAT_1458df96c != DAT_1438cce04) {
        if (DAT_1458df5f0 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14020b690

// @f4 0x14020b6c0
namespace f4m_14020b6c0 {
// Compares two global counters for inequality. // src: reasoned name

extern "C" {
    extern int DAT_1438cce04;
    extern int DAT_1458df96c;
}

bool CountersDiffer()
{
    return DAT_1458df96c != DAT_1438cce04;
}
}   // namespace f4m_14020b6c0
