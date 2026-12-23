// src/f4staging/f4blk_140ea0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x140ea71a0
namespace f4m_140ea71a0 {
extern unsigned int DAT_1438cce04;

class HandleManager;

template <unsigned int UI_BITS, unsigned int UI_GEN_BITS>
class BSUntypedPointerHandle {
public:
    unsigned int m_uiHandle;

    BSUntypedPointerHandle() : m_uiHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : HandleT(arOther) {}
};

template <class T, class ManagerT = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

class TESObjectREFR {
public:
    uint64_t m_ullVtable;
    uint64_t m_ullFormPad08;
    uint64_t m_ullFormPad10;
    uint64_t m_ullFormPad18;
    uint64_t m_ullFormPad20;
    unsigned int m_uiFlags;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateRefHandle() {
        if (this && (m_uiFlags & 0x3FF) == 0) {
            return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

class TeleportPath {
public:
    uint64_t m_ullUnk00;
    uint64_t m_ullUnk08;
    uint64_t m_ullUnk10;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> DoorsA;
};

class Actor {
public:
    uint64_t m_ullUnk[376];
};

class PlayerCharacter : public Actor {
public:
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;

    // src: PC_PDB_2019 0x140ea71a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMarkerTrackingRef() const;
};

// src: PC_PDB_2019 0x140ea71a0
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlayerCharacter::QPlayerMarkerTrackingRef() const {
    return (pPlayerMarkerPath && pPlayerMarkerPath->DoorsA.size > 0)
        ? pPlayerMarkerPath->DoorsA[0]->CreateRefHandle()
        : hPlayerMapMarker;
}
}   // namespace f4m_140ea71a0

// @f4 0x140ea7220
namespace f4m_140ea7220 {
struct Object;

struct Memberbc4_Object
{
	char data[0x4];
};

struct Memberbc8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xbc4];
	Memberbc4_Object kbc4;
	Memberbc8_Object kbc8;
};

void FUN_140ec6040(unsigned __int64, unsigned __int64, void*, void*);

void FUN_140ea7220(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_140ec6040(auiArg1, auiArg2, &apThis->kbc4, &apThis->kbc8);
}
}   // namespace f4m_140ea7220

// @f4 0x140ea7250
namespace f4m_140ea7250 {
class HandleManager;
class TESObjectREFR;
class Actor;
class TeleportPath
{
public:
    void Clear();
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& ahHandle)
    {
        uiHandle = ahHandle.uiHandle;
        return *this;
    }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class BSHandleRefObject : public NiRefObject
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the null handle

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(BSPointerHandle<T>& ahHandle);

    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool IsValid(const BSPointerHandle<T>& ahHandle)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiIndex = ahHandle.uiHandle & Handle::INDEX_MASK;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        if (!(rEntry.uiBits & Handle::IN_USE_BIT) || ((ahHandle.uiHandle ^ rEntry.uiBits) & Handle::AGE_MASK) != 0)
            return false;
        return (rEntry.pObject->m_uiRefCount >> 11) == uiIndex;
    }
};

namespace CustomMarkerUpdate { struct Event {}; }

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& akEvent);
};

// CustomMarkerUpdate::`anonymous namespace'::QEventSource in the symbols (no bound decorated name).
BSTEventSource<CustomMarkerUpdate::Event>* FUN_140ec2880();

class PlayerCharacter
{
public:
    void RemovePlayerMapMarker();

    // Partial layout: the members before 0xBC4 are placeholders (meaning unknown).
    uint64_t uiUnknown0, uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    uint64_t uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118;
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    uint64_t uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178;
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    uint64_t uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208;
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328;
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478;
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8;
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598;
    uint64_t uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8;
    uint64_t uiUnknown5D0, uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8;
    uint64_t uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628;
    uint64_t uiUnknown630, uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658;
    uint64_t uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688;
    uint64_t uiUnknown690, uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8;
    uint64_t uiUnknown6C0, uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8;
    uint64_t uiUnknown6F0, uiUnknown6F8, uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718;
    uint64_t uiUnknown720, uiUnknown728, uiUnknown730, uiUnknown738, uiUnknown740, uiUnknown748;
    uint64_t uiUnknown750, uiUnknown758, uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778;
    uint64_t uiUnknown780, uiUnknown788, uiUnknown790, uiUnknown798, uiUnknown7A0, uiUnknown7A8;
    uint64_t uiUnknown7B0, uiUnknown7B8, uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8;
    uint64_t uiUnknown7E0, uiUnknown7E8, uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808;
    uint64_t uiUnknown810, uiUnknown818, uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838;
    uint64_t uiUnknown840, uiUnknown848, uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868;
    uint64_t uiUnknown870, uiUnknown878, uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898;
    uint64_t uiUnknown8A0, uiUnknown8A8, uiUnknown8B0, uiUnknown8B8, uiUnknown8C0, uiUnknown8C8;
    uint64_t uiUnknown8D0, uiUnknown8D8, uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8;
    uint64_t uiUnknown900, uiUnknown908, uiUnknown910, uiUnknown918, uiUnknown920, uiUnknown928;
    uint64_t uiUnknown930, uiUnknown938, uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958;
    uint64_t uiUnknown960, uiUnknown968, uiUnknown970, uiUnknown978, uiUnknown980, uiUnknown988;
    uint64_t uiUnknown990, uiUnknown998, uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8;
    uint64_t uiUnknown9C0, uiUnknown9C8, uiUnknown9D0, uiUnknown9D8, uiUnknown9E0, uiUnknown9E8;
    uint64_t uiUnknown9F0, uiUnknown9F8, uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18;
    uint64_t uiUnknownA20, uiUnknownA28, uiUnknownA30, uiUnknownA38, uiUnknownA40, uiUnknownA48;
    uint64_t uiUnknownA50, uiUnknownA58, uiUnknownA60, uiUnknownA68, uiUnknownA70, uiUnknownA78;
    uint64_t uiUnknownA80, uiUnknownA88, uiUnknownA90, uiUnknownA98, uiUnknownAA0, uiUnknownAA8;
    uint64_t uiUnknownAB0, uiUnknownAB8, uiUnknownAC0, uiUnknownAC8, uiUnknownAD0, uiUnknownAD8;
    uint64_t uiUnknownAE0, uiUnknownAE8, uiUnknownAF0, uiUnknownAF8, uiUnknownB00, uiUnknownB08;
    uint64_t uiUnknownB10, uiUnknownB18, uiUnknownB20, uiUnknownB28, uiUnknownB30, uiUnknownB38;
    uint64_t uiUnknownB40, uiUnknownB48, uiUnknownB50, uiUnknownB58, uiUnknownB60, uiUnknownB68;
    uint64_t uiUnknownB70, uiUnknownB78, uiUnknownB80, uiUnknownB88, uiUnknownB90, uiUnknownB98;
    uint64_t uiUnknownBA0, uiUnknownBA8;
    unsigned int uiValueStolen;                 // +0xBB0
    BSPointerHandle<Actor> hLastRiddenMount;    // +0xBB4
    BSPointerHandle<Actor> hLightTarget;        // +0xBB8
    float fSortActorDistanceTimer;              // +0xBBC
    float fSitHeadingDelta;                     // +0xBC0
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;  // +0xBC4
    TeleportPath* pPlayerMarkerPath;                  // +0xBC8
};

// src: PC_PDB_2019 0x140ea7250
void PlayerCharacter::RemovePlayerMapMarker()
{
    if (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(hPlayerMapMarker))
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(hPlayerMapMarker);
    hPlayerMapMarker = DAT_1438cce04;
    pPlayerMarkerPath->Clear();
    CustomMarkerUpdate::Event kEvent;
    FUN_140ec2880()->Notify(kEvent);
}
}   // namespace f4m_140ea7250

// @f4 0x140ea73d0
namespace f4m_140ea73d0 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_140780110(void* self);
extern "C" void* FUN_140ec2880();
extern "C" void FUN_140ee5bf0(void* self, void* out);

struct Cls_140ea73d0 {
    uint8_t unk00[0xd90];
    uint32_t field0d90;
    uint8_t unk0d94[0x4];
    void* field0d98;
};

extern "C" void FUN_140ea73d0(Cls_140ea73d0* self)
{
    self->field0d90 = DAT_1438cce04;
    FUN_140780110(self->field0d98);
    void* p = FUN_140ec2880();
    uint8_t out[8];
    FUN_140ee5bf0(p, out);
}
}   // namespace f4m_140ea73d0

// @f4 0x140ea7410
namespace f4m_140ea7410 {
class BGSSoundCategorySnapshot;
class BSSoundHandle;
class PlayerCharacter;
namespace PowerArmor { BGSSoundCategorySnapshot * GetInteriorSoundCategorySnapshot(); }
namespace TESAudio { void PushCategorySnapshot(BGSSoundCategorySnapshot const *, float); }
class BSSoundHandle {
public:
    bool Play();
};
class PlayerCharacter {
public:
    void EnablePowerArmorInteriorSounds();
};

int64_t FUN_1401e2bd0();

uint64_t FUN_141ac9a70();
bool FUN_141aca5d0(uint8_t *, uint8_t *, uint8_t *, float, uint32_t, uint8_t *);

// src: PC_PDB_2019 0x140ea7410
void PlayerCharacter::EnablePowerArmorInteriorSounds()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    int64_t v2;

    v1 = ((uint8_t *)(PowerArmor::GetInteriorSoundCategorySnapshot()));
    if (v1 != (uint8_t *)0x0) {
        TESAudio::PushCategorySnapshot((BGSSoundCategorySnapshot const *)(v1), 2.0f);
    }
    v2 = FUN_1401e2bd0();
    if (v2 != 0) {
        FUN_141aca5d0(((uint8_t *)FUN_141ac9a70()),(uint8_t *)(self + 0xda8),(uint8_t *)(v2 + 0x20),0.0f, 0x10,(uint8_t *)0x0);
        ((BSSoundHandle *)((uint8_t *)(self + 0xda8)))->Play();
    }
    return;
}
}   // namespace f4m_140ea7410

// @f4 0x140ea7490
namespace f4m_140ea7490 {
struct Object;

struct Memberda8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xda8];
	Memberda8_Object kda8;
};

unsigned __int64 FUN_1401e2cf0();
void FUN_140c8dcc0(unsigned __int64);
void FUN_141ac8110(void*);

void FUN_140ea7490(Object* apThis)
{
	unsigned __int64 r0 = FUN_1401e2cf0();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_140c8dcc0(v0);
	}
	FUN_141ac8110(&apThis->kda8);
}
}   // namespace f4m_140ea7490
