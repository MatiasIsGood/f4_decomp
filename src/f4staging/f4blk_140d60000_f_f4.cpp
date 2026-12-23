// src/f4staging/f4blk_140d60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d6fa70
namespace f4m_140d6fa70 {
// src: PC_PDB_2019 0x140d6fa70

class NiAVObject;
class BSExtraData;
class TESForm;
class MagicItem;

extern uint32_t DAT_1438cce04;

class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	volatile int32_t iWriterThread;
	volatile int32_t iLockCount;
};

class BSAutoWriteLock
{
public:
	BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
	~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

	BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
	bool RemoveExtra(uint8_t aeType);

	void* pHead;
	void* pFlags;
	void* pPad;
};

class ExtraDataList
{
public:
	bool RemoveExtra(uint8_t aeType)
	{
		BSAutoWriteLock lock(&ExtraWriteLock);
		return ExtraData.RemoveExtra(aeType);
	}

	void* pVTable;
	BaseExtraList ExtraData;
	BSReadWriteLock ExtraWriteLock;
};

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* apList);

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

	uint32_t iHandle;
};

class Actor;

template <class T, class H>
class BSPointerHandle : public H
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
	static ActorHandle CreateHandle(T* apObject);
};

enum PROCESS_TYPE { NO_PROCESS = -1, HIGH = 0 };

class ProcessLists
{
public:
	void RemoveReference(ActorHandle aHandle, PROCESS_TYPE aeType);
};

extern ProcessLists* DAT_1458cee98;

class AIProcess
{
public:
	void ClearMountDismountTimer();
	void FUN_140e79a80();

	uint8_t unk00[0xdf];
	uint8_t cProcessLevel;
};

class CombatController
{
public:
	void ShutdownCombat();
};

class ActorMagicCaster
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void ClearMagicNode();
};

namespace MagicSystem { enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT, COUNT }; }

struct MiscSettingsT
{
	uint8_t unk00[0x360];
	uint32_t uiFlags;
};
extern MiscSettingsT* DAT_145a73360;

inline bool IsBitSet(uint32_t auiFlags, int aiBit) { return ((auiFlags >> aiBit) & 1) != 0; }

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();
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
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual NiAVObject* Get3D() const;
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void Unk091();
	virtual void Unk092();
	virtual void Unk093();
	virtual void Unk094();
	virtual void Unk095();
	virtual void Unk096();
	virtual void Unk097();
	virtual void Unk098();
	virtual void Unk099();
	virtual void Unk09A();
	virtual void Unk09B();
	virtual void Unk09C();
	virtual void Unk09D();
	virtual void Unk09E();
	virtual void Unk09F();
	virtual void Unk0A0();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void Unk0A3();
	virtual void Unk0A4();
	virtual void Unk0A5();
	virtual void Unk0A6();
	virtual void Unk0A7();
	virtual void Unk0A8();
	virtual void Unk0A9();
	virtual void Unk0AA();
	virtual void Unk0AB();
	virtual void Unk0AC();
	virtual void Unk0AD();
	virtual void Unk0AE();
	virtual void Unk0AF();
	virtual void Unk0B0();
	virtual void Unk0B1();
	virtual void Unk0B2();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void Unk0B7();
	virtual void Unk0B8();
	virtual void Unk0B9();
	virtual void Unk0BA();
	virtual void Unk0BB();
	virtual void Unk0BC();
	virtual void Unk0BD();
	virtual void Unk0BE();
	virtual void Unk0BF();
	virtual bool IsDead(bool abNotEssential) const;
	virtual void Unk0C1();
	virtual void Unk0C2();
	virtual void Unk0C3();
	virtual void Unk0C4();
	virtual void Unk0C5();
	virtual void Unk0C6();
	virtual void Unk0C7();
	virtual void Unk0C8();
	virtual void Unk0C9();
	virtual void Unk0CA();
	virtual void Unk0CB();
	virtual void Unk0CC();
	virtual void Unk0CD();
	virtual void Unk0CE();
	virtual void Unk0CF();
	virtual void Unk0D0();
	virtual void Unk0D1();
	virtual void Unk0D2();
	virtual void Unk0D3();
	virtual void Unk0D4();
	virtual void Unk0D5();
	virtual void Unk0D6();
	virtual void Unk0D7();
	virtual void Unk0D8();
	virtual void Unk0D9();
	virtual void Unk0DA();
	virtual void Unk0DB();
	virtual void Unk0DC();
	virtual void Unk0DD();
	virtual void Unk0DE();
	virtual void Unk0DF();
	virtual void Unk0E0();
	virtual void Unk0E1();
	virtual void Unk0E2();
	virtual void Unk0E3();
	virtual void Unk0E4();
	virtual void Unk0E5();
	virtual void Unk0E6();
	virtual void Unk0E7();
	virtual void Unk0E8();
	virtual void Unk0E9();
	virtual void Unk0EA();
	virtual void Unk0EB();
	virtual void Unk0EC();
	virtual void Unk0ED();
	virtual void Unk0EE();
	virtual void Unk0EF();
	virtual void Unk0F0();
	virtual void Unk0F1();
	virtual void Unk0F2();
	virtual void Unk0F3();
	virtual void Unk0F4();
	virtual void Unk0F5();
	virtual void Unk0F6();
	virtual void Unk0F7();
	virtual void Unk0F8();
	virtual void Unk0F9();
	virtual void Unk0FA();
	virtual void Unk0FB();
	virtual void Unk0FC();
	virtual void Unk0FD();
	virtual void Unk0FE();
	virtual void Unk0FF();
	virtual void Unk100();
	virtual void Unk101();
	virtual void Unk102();
	virtual void Unk103();
	virtual void Unk104();
	virtual void Unk105();
	virtual void Unk106();
	virtual void Unk107();
	virtual void Unk108();
	virtual void Unk109();
	virtual void Unk10A();
	virtual void Unk10B();
	virtual void Unk10C();
	virtual void Unk10D_Refresh();

	bool GetEditorDead() const;

	uint8_t unk08[0x20];
	uint32_t uiRefCount;
	uint8_t unk2c[0x100 - 0x2c];
	ExtraDataList* pExtraList;
	uint8_t unk108[0x110 - 0x108];
};

class Actor : public TESObjectREFR
{
public:
	virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);

	void ClearDismemberedLimbs();
	void ClearAnimationStates();
	void ClearCached3DData();
	void SetSelectedSpell(MagicSystem::CastingSource aeSource, MagicItem* apItem);
	void SetSelectedPower(TESForm* apPower);
	void UnloadPermanentMagic();
	void CastPermanentMagic(bool abA, bool abB);

	int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1; }
	ActorHandle GetHandle()
	{
		if ((uiRefCount & 0x3ff) == 0)
		{
			ActorHandle h;
			h.iHandle = DAT_1438cce04;
			return h;
		}
		return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
	}

	uint8_t unk110[0x300 - 0x110];
	AIProcess* pCurrentProcess;
	uint8_t unk308[0x328 - 0x308];
	CombatController* pCombatController;
	uint8_t unk330[0x3c8 - 0x330];
	ActorMagicCaster* pMagicCastersA[4];
	uint8_t unk3e8[0x43c - 0x3e8];
	uint32_t uiFlags;
};

namespace PowerArmor
{
	bool QActorInPowerArmor(const Actor& arActor);
}

extern Actor* DAT_1459d6fd0;

void Actor::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
	bool bHad3D = Get3D() != 0;
	if (bHad3D && !apObject && GetDismemberedLimbsExtraData(pExtraList))
		ClearDismemberedLimbs();

	TESObjectREFR::Set3D(apObject, abQueue3DTasks);

	if (!apObject)
	{
		if (GetEditorDead())
			DAT_1458cee98->RemoveReference(GetHandle(), HIGH);

		if (bHad3D)
		{
			for (uint32_t i = 0; i < 4; ++i)
			{
				if (pMagicCastersA[i])
					pMagicCastersA[i]->ClearMagicNode();
			}

			if (!IsBitSet(DAT_145a73360->uiFlags, 1))
				ClearAnimationStates();
			ClearCached3DData();

			pExtraList->RemoveExtra(0x98);
			pExtraList->RemoveExtra(0xb1);

			uiFlags &= ~8u;
			if (GetProcessLevel() <= 1 && GetProcessLevel() >= 0)
				pCurrentProcess->ClearMountDismountTimer();

			for (uint32_t i = 0; i < 4; ++i)
				SetSelectedSpell((MagicSystem::CastingSource)i, 0);
			SetSelectedPower(0);
			UnloadPermanentMagic();

			if (pCombatController && GetProcessLevel() == 0)
				pCombatController->ShutdownCombat();

			if (IsBitSet(uiFlags, 1) || PowerArmor::QActorInPowerArmor(*this))
				pExtraList->RemoveExtra(0xd4);
		}
	}
	else if (!bHad3D && !IsDead(false))
	{
		CastPermanentMagic(true, true);
		if (this != DAT_1459d6fd0)
		{
			if (pCurrentProcess)
				pCurrentProcess->FUN_140e79a80();
			Unk10D_Refresh();
		}
	}
}
}   // namespace f4m_140d6fa70
