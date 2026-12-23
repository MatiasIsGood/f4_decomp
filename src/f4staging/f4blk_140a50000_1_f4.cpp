// src/f4staging/f4blk_140a50000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x140a51a60
namespace f4m_140a51a60 {
// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		FUN_141b10fc0(this);
		FUN_141b11250(this);
	}
};

class HUDMarkerData;
struct BSTObjectArenaHeapAlloc;

template <class T, class Alloc, unsigned int N> class BSTObjectArena
{
public:
	~BSTObjectArena();

	char pad00[0x38];
};

struct HUDCompassMarker;

struct CalculateCompassMarkersFunctor
{
	BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> MarkerArena;
	BSTArray<HUDCompassMarker*, BSTArrayHeapAllocator> MarkersA;
};

class __declspec(novtable) BSInputEventReceiver
{
public:
	virtual ~BSInputEventReceiver() {}

	char pad08[0x8];
};

extern void* DAT_145a60a30; // HUDDataModel's singleton pointer

template <class T, class Op> struct BSTSingletonSDM
{
	~BSTSingletonSDM() { DAT_145a60a30 = 0; }
};

struct BSTSingletonSDMOpStaticBuffer;

class HUDRolloverModel
{
public:
	virtual ~HUDRolloverModel();
	char pad08[0x5c0 - 0x18 - 0x8];
};

class HUDTargetHealthModel
{
public:
	~HUDTargetHealthModel();
	char pad00[0x698 - 0x5c0];
};

class HUDRadiationModel
{
public:
	virtual ~HUDRadiationModel();
	char pad08[0x910 - 0x698 - 0x8];
};

class HUDExplosivesDataModel
{
public:
	virtual ~HUDExplosivesDataModel();
	char pad08[0x968 - 0x910 - 0x8];
};

class HUDDirectionalHitIndicatorDataModel
{
public:
	virtual ~HUDDirectionalHitIndicatorDataModel();
	char pad08[0x9e0 - 0x968 - 0x8];
};

// HUDAmmoCountModel (its destructor is bound under this name)
class EventSource_140a596d0
{
public:
	~EventSource_140a596d0();
	char pad00[0xa08 - 0x9e0];
};

class HUDMessagesModel
{
public:
	virtual ~HUDMessagesModel();
	char pad08[0xb68 - 0xa08 - 0x8];
};

class HUDPerkVaultBoyModel
{
public:
	virtual ~HUDPerkVaultBoyModel();
	char pad08[0xc40 - 0xb68 - 0x8];
};

class HUDNotificationsModel
{
public:
	virtual ~HUDNotificationsModel();
	char pad08[0xec0 - 0xc40 - 0x8];
};

class HUDActiveEffectsModel
{
public:
	virtual ~HUDActiveEffectsModel();
	char pad08[0x1320 - 0xec0 - 0x8];
};

// BSTValueEventSource<ConditionBoyEvent> (its destructor is bound under this name)
class EventSource_140a595e0
{
public:
	~EventSource_140a595e0();
	char pad00[0x1340 - 0x1320];
};

class HUDDataModel : public BSInputEventReceiver, public BSTSingletonSDM<HUDDataModel, BSTSingletonSDMOpStaticBuffer>
{
public:
	virtual ~HUDDataModel();

	char pad10[0x18 - 0x10];
	HUDRolloverModel RolloverModel;
	HUDTargetHealthModel TargetHealthModel;
	HUDRadiationModel RadiationModel;
	HUDExplosivesDataModel ExplosivesDataModel;
	HUDDirectionalHitIndicatorDataModel DirectionalHitIndicatorDataModel;
	EventSource_140a596d0 AmmoCountModel;
	HUDMessagesModel MessagesModel;
	HUDPerkVaultBoyModel PerkVaultBoyModel;
	HUDNotificationsModel NotificationsModel;
	HUDActiveEffectsModel ActiveEffectsModel;
	EventSource_140a595e0 ConditionBoy;
	CalculateCompassMarkersFunctor CompassMarkerFunctor;
};

// src: PC_PDB_2019 0x140a51a60 (Game/Interface/HUD/HUDDataModel.cpp)
HUDDataModel::~HUDDataModel()
{
}
}   // namespace f4m_140a51a60

// @f4 0x140a51c40
namespace f4m_140a51c40 {
// src: PC_PDB_2019 0x140a51c40 (function name and the locals)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, parameter and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

class TeleportPath;
class TESObjectREFR;

// src: PDB 1.10.155 (the class, its base and the copy constructor it declares)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum MarkerIconTypes
{
    MIT_MARKER_INVALID = 0,
    MIT_MARKER_QUEST = 1,
    MIT_MARKER_QUEST_DOOR = 2,
    MIT_MARKER_PLAYERSET = 3,
    MIT_MARKER_ENEMY = 4,
    MIT_MARKER_LOCATIONS = 5,
    MIT_MARKER_ENEMY_TARGETED = 6,
    MIT_MARKER_POWER_ARMOR = 7,
    MIT_MARKER_DOGMEAT = 8,
    MIT_MARKER_TEAMMATE = 9,
    MIT_MARKER_RECON = 10
};

// src: PDB 1.10.155 (class, enumeration, the enumerators, member)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, const TeleportPath* apPathToRef,
        MARKER_SCOPE aeScope, bool abValidatePath);
};

// src: PDB 1.10.155 (class, members; the size, 0x58)
class CalculateCompassMarkersFunctor
{
public:
    void CalculateCompassAngle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahCompassRef,
                               MarkerIconTypes auiMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile);
    void UpdateLocationMarkers();
    void UpdateEnemyMarkers();
    void ClearParamList();

    uint8_t unknown000[0x38];
    uint8_t unknown038[0x18];
    unsigned int uiLocationUpdateIndex;  // 0x50
    uint8_t unknown054[4];
};

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204ca50
    const BSFixedString& QWorkshopMenu();
}

class UI;

// pinstanceS (src: PDB 1.10.155), QInstancePtr's function-local static of the UI singleton base: the UI instance pointer, read through its placeholder.
extern UI* DAT_1458d0898;

// src: PDB 1.10.155 (class, member; the singleton accessor of its base)
class UI
{
public:
    static UI* QInstance() { return DAT_1458d0898; }

    bool GetMenuOpen(const BSFixedString& arMenuName);
};

// the INI setting bShowPowerArmorCompassMarker (src: PDB 1.10.155, named in the shared map)
extern SettingT<INISettingCollection> bShowPowerArmorCompassMarker;

// src: PDB 1.10.155 (class, member)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    bool GetInterior() const;
};

// src: PDB 1.10.155 (class, base, members, the member template, the method)
class PlayerCharacter : public TESObjectREFR
{
public:
    void RefreshQuestTargets();

    template <class TFunctor>
    void ForEachQuestTarget(TFunctor& arFunctor);

    uint8_t unknown008[0xbbc];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;  // bc4
    TeleportPath* pPlayerMarkerPath;                                                   // bc8
    uint8_t unknownbd0[0x1c0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;  // d90
    uint8_t unknownd94[4];
    TeleportPath* pLastUsedPowerArmorMarkerPath;  // d98

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMapMarker()
    {
        return hPlayerMapMarker;
    }
    TeleportPath* QPlayerMarkerPath() { return pPlayerMarkerPath; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastUsedPowerArmor()
    {
        return hLastUsedPowerArmor;
    }
    TeleportPath* QLastUsedPowerArmorMarkerPath() { return pLastUsedPowerArmorMarkerPath; }
};

// src: PDB 1.10.155 (class template, member, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer();
    NiPointer(T* apObject);
    ~NiPointer();

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// pPlayer (src: PDB 1.10.155): the player, a .data global the shared map does not name, read through its placeholder
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// src: PDB 1.10.155 (class, members; the size, 0x13a0)
class HUDDataModel
{
private:
    void UpdateCompassModel();

public:
    uint8_t unknown000[0x1340];
    CalculateCompassMarkersFunctor CompassMarkerFunctor;  // 1340
    BSSpinLock CompassMarkerArrayLock;                    // 1398
};

// src: PC_PDB_2019 0x140a51c40
void HUDDataModel::UpdateCompassModel()
{
    BSAutoLock<BSSpinLock> lock(CompassMarkerArrayLock);
    CompassMarkerFunctor.ClearParamList();
    DAT_145aa4388->RefreshQuestTargets();
    DAT_145aa4388->ForEachQuestTarget(CompassMarkerFunctor);
    if (!UI::QInstance()->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
    {
        if (!DAT_145aa4388->GetInterior()) CompassMarkerFunctor.UpdateLocationMarkers();
        CompassMarkerFunctor.UpdateEnemyMarkers();
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hplayerSetMarker = MapMarker::GetTrackingRef(
        DAT_145aa4388->QPlayerMapMarker(), DAT_145aa4388->QPlayerMarkerPath(), MapMarker::MS_LOCAL, false);
    CompassMarkerFunctor.CalculateCompassAngle(hplayerSetMarker, MIT_MARKER_PLAYERSET, false, false);

    if (bShowPowerArmorCompassMarker.uValue.b)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hpowerArmorMarker = MapMarker::GetTrackingRef(
            DAT_145aa4388->QLastUsedPowerArmor(), DAT_145aa4388->QLastUsedPowerArmorMarkerPath(), MapMarker::MS_LOCAL, false);
        CompassMarkerFunctor.CalculateCompassAngle(hpowerArmorMarker, MIT_MARKER_POWER_ARMOR, false, false);
    }
}
}   // namespace f4m_140a51c40
