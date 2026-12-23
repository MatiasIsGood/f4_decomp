// src/f4staging/f4blk_140d30000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140d3b600
namespace f4m_140d3b600 {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char* path, void* attributes);

extern const char DAT_145edb640[];
extern const char* DAT_1436d5168;
extern const char* DAT_14378e420;

class Main
{
public:
    void ChangeSignedInPlayer();
};

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

struct INIPrefReader : INIPrefSettingCollection
{
    void ReadAll() { ReadSettings(); }
};

struct ScopedMemoryContext_140d3b600
{
    explicit ScopedMemoryContext_140d3b600(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d3b600() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 0x140d3b600
void Main::ChangeSignedInPlayer()
{
    char piniPath[260];
    strcpy_s(piniPath, 0x104, DAT_145edb640);
    strcat_s(piniPath, 0x104, DAT_1436d5168);
    CreateDirectoryA(piniPath, 0);
    strcat_s(piniPath, 0x104, DAT_14378e420);
    INIPrefSettingCollection* pCollection = INIPrefAccess::Get();
    ScopedMemoryContext_140d3b600 scope(0x63);
    if (piniPath != pCollection->pSettingFile)
        strcpy_s(pCollection->pSettingFile, 0x104, piniPath);
    if (pCollection->Open(false))
    {
        static_cast<INIPrefReader*>(pCollection)->ReadAll();
        pCollection->Close();
    }
}
}   // namespace f4m_140d3b600

// @f4 0x140d3b800
#pragma push_macro("SLOTS8")
namespace f4m_140d3b800 {
#define SLOTS8(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7();

class BGSLocation;
class NiNode;
class bhkCharacterController;
class TESObjectREFR;

template <class T>
class NiPointer
{
public:
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
	unsigned short GetSize() const { return m_usSize; }
	T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

	void* m_pVtable;             // 0x00 (the array's vtable; not modelled)
	T* m_pBase;                  // 0x08
	unsigned short m_usMaxSize;  // 0x10
	unsigned short m_usSize;     // 0x12
	unsigned short m_usESize;    // 0x14
	unsigned short m_usGrowBy;   // 0x16
};

class NiAVObject
{
public:
	virtual void Slot00();
	virtual void Slot01();
	virtual void Slot02();
	virtual void Slot03();
	virtual NiNode* IsNode();

	char unk08[0x20];
	NiNode* pParent;
};

class NiNode : public NiAVObject
{
public:
	virtual void Slot05();
	virtual void Slot06();
	virtual void Slot07();
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	virtual void Slot56();
	virtual void Slot57();
	virtual void Slot58();
	virtual void Slot59();
	virtual void Slot60();
	virtual void DetachChild(NiAVObject* apChild);

	void DetachAllChildren();

	unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
	NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

	char unk30[0xF0];
	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class bhkWorld
{
public:
	bool UnregisterCharacterForNextUpdate(bhkCharacterController& arController);
};

class bhkCharacterController
{
public:
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	SLOTS8(SlotG)
	SLOTS8(SlotH)
	virtual bhkWorld* GetWorld();
};

class TESObjectCELL
{
public:
	void RemoveReference(TESObjectREFR* apReference);
};

class TESObjectREFR
{
public:
	SLOTS8(SlotA)
	SLOTS8(SlotB)
	SLOTS8(SlotC)
	SLOTS8(SlotD)
	SLOTS8(SlotE)
	SLOTS8(SlotF)
	SLOTS8(SlotG)
	SLOTS8(SlotH)
	SLOTS8(SlotI)
	SLOTS8(SlotJ)
	SLOTS8(SlotK)
	SLOTS8(SlotL)
	SLOTS8(SlotM)
	SLOTS8(SlotN)
	SLOTS8(SlotO)
	SLOTS8(SlotP)
	SLOTS8(SlotQ)
	virtual void Set3D(NiAVObject* apObject, bool abQueueTasks);
	virtual void Slot137();
	virtual void Slot138();
	virtual NiAVObject* Get3D(bool abFirstPerson);

	void InitScripts();

	char unk08[0xB0];
	TESObjectCELL* pParentCell;
};

class Actor : public TESObjectREFR
{
public:
	bhkCharacterController* GetCharController() const;
};

class PlayerCharacter : public Actor
{
public:
	void StopLowHealthIMod();
	void Show1stPerson(bool abShow);
	static void ClearLowHealthIMod();
};

namespace SendHUDMessage
{
	void CloseHUD();
}

namespace TESAudio
{
	void StopPlayerHeartbeatSound();
}

namespace TESObjectREFRSync
{
	void ClearSyncControllerFrom3D(NiAVObject* apObject);
}

namespace DeferredDeleter
{
	void DeleteAll();
}

namespace BSMusicManager
{
	void Reset();
}

namespace BGSAudio
{
	void SetESMDataReady(bool abReady);
}

namespace BreakableFXManager
{
	void KillSDM();
	void InitSDM();
}

namespace BSSystemFileStreamer
{
	void UncacheAll(bool abForce);
}

namespace BSTextureStreamer
{
	void RefreshFromSources();
}

namespace BSResource
{
	namespace Archive2
	{
		struct ClearRegistryEvent
		{
			ClearRegistryEvent()
			{
			}
		};
	}

	void NotifyClearArchiveRegistry(const Archive2::ClearRegistryEvent& arEvent);
}

class PipboyDataManager
{
public:
	void Clear();
};

class TES
{
public:
	void ShowLoadingMenu(BGSLocation* apLocation, bool abFlag, bool abFullReset);
	void HideLoadingMenu(BGSLocation* apLocation, bool abFlag, float afDelay, bool abOther);
	void CancelMasterFileLoads();
	void ResumeMasterFileLoads();
	void ClearAllCells(bool abFirst, bool abSecond);
	void ClearTransitionCells();
	void CleanupTemporaryParticleCache();
	void PurgeBufferedCells();
	static void ClearOptimizationData();

	char unk00[0x48];
	int iCurrentGridX;
	int iCurrentGridY;
};

enum IO_TASK_PRIORITY
{
	IO_TASK_PRIORITY_5 = 5
};

class IOManager
{
public:
	void LoadQueuedPriority(IO_TASK_PRIORITY aePriority);
};

class GameVM
{
public:
	GameVM();
	virtual ~GameVM();
	void StartSaveLoad();
	void EndSaveLoad();
	static void PostThreadInit();
};

class BSAudioManager
{
public:
	void KillAll(bool abImmediate, unsigned __int64 aullTime);
	bool GetCacheEnabled() const;
	void SetCacheEnabled(bool abEnabled);
};

class VATS
{
public:
	enum VATS_MODE_ENUM
	{
		VATS_MODE_NONE = 0
	};

	void SetMode(VATS_MODE_ENUM aeMode);
	void ClearVATSActors();
};

// BSPathManager's function-local static instance, written by hand at its game addresses (the map names neither):
// the object's buffer and its construction guard
extern char DAT_1458cd0a8[];
extern unsigned int DAT_1458cd0c8;
void FUN_142b51850();   // the instance's atexit destructor stub

class BSPathManager
{
public:
	BSPathManager();

	~BSPathManager();

	static BSPathManager& QInstance()
	{
		if (!(DAT_1458cd0c8 & 1)) {
			DAT_1458cd0c8 |= 1;
			new (DAT_1458cd0a8) BSPathManager;
			atexit(&FUN_142b51850);
		}
		return *reinterpret_cast<BSPathManager*>(DAT_1458cd0a8);
	}

	void CancelCurrentPathsAndPause();
	void Resume();

	char unk00[0x20];
};

class ProcessLists
{
public:
	void ChangeProcessLevelTempList();
	void ProcessInitPackageLocationsQueue();
};

class NavMeshObstacleManager
{
public:
	void ClearAllObstacles();
};

class NiObjectGarbage
{
public:
	static void ClearAll(bool abFlag);
};

class BGSSaveLoadGame
{
public:
	void RevertAllChanges();

	bool GetChangesAllowed() const
	{
		return !(uiFlags & 1);
	}

	void SetChangesBlocked(bool abBlocked)
	{
		if (abBlocked) {
			uiFlags |= 1;
		} else {
			uiFlags &= ~1;
		}
	}

	char unk00[0x360];
	unsigned int uiFlags;
};

class TESDataHandler
{
public:
	void UpdateAutoCalcNPCs();
	bool ClearData();
	void CloseAllTES(bool abForce);
	void AddDownloadedContentToFileList();
	bool CompileFiles(bool abFlag);
};

class BGSTerrainManager
{
public:
	void UnloadAll(bool abFirst, bool abSecond);
};

class TaskQueueInterface
{
public:
	void FlushQueues();
};

class EffectSettingCollection
{
public:
	static void Reset();
};



namespace BSFile
{
	class PageCache;
}

class TESPageCache
{
public:
	explicit TESPageCache(unsigned int auiSize);
	~TESPageCache();

	static void* operator new(size_t auiSize)
	{
		return MemoryManager::Instance().Allocate(auiSize, 0, false);
	}

	static void operator delete(void* apMemory)
	{
		MemoryManager::Instance().Deallocate(apMemory, false);
	}

	BSFile::PageCache* spPageCache;   // 0x0 (held through a reference-counting smart pointer: its constructor 0x14012d650
	                                  // stores it and increments the count)
};

class DynamicNavmesh
{
public:
	DynamicNavmesh();
	~DynamicNavmesh();
};

class Calendar
{
public:
	~Calendar();
};

class TESWaterSystem
{
public:
	bool DisableWaterSystem(bool abFirst, bool abSecond);
};

class MovementNavmeshBoundsManager
{
public:
	void RemoveAllPendingOperations();
};

class TESImageSpaceModifier
{
public:
	static void ClearCachedModifiers();
};

class BSGameDataSystemUtility
{
public:
	virtual void Slot00();
	virtual void Slot01();
	virtual void Reset(bool abFlag);

	static BSGameDataSystemUtility& QInstance();
};

template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
	void RegisterActorValues();
};

class PlayerCamera
{
public:
	virtual void Slot00();
	virtual void SetCameraRoot(NiAVObject* apRoot);
};

namespace MainStatus
{
	struct StageEvent
	{
		StageEvent(int aeStage) :
			eStage(aeStage)
		{
		}

		int eStage;
	};
}

template <class T>
class BSTEventSource
{
public:
	void Notify(const T& arEvent);
};

class MainMenu
{
public:
	static void OpenMainMenu(bool abFlag);
};

class Main
{
public:
	void PerformGameReset();

	void ClearResetRequest()
	{
		bResetGame = false;
		bReloadContent = false;
	}

	char unk00[0x25];
	bool bResetGame;
	bool bFullReset;
	bool bGameActive;
	bool bOnIdle;
	bool bReloadContent;
	char unk2A[0x19E];
	TESPageCache* pPageCache;

protected:
	void CleanUpWorld();
};

BSAudioManager* FUN_141ac9a70();
void FUN_141b7d9d0(void*, void*, void*);
namespace
{
	void Main_RegisterResourceArchives();
	void Main_CreatePlayerCharacter();
	void Main_InitPlayerCharacter();
	void Main_RegisterPlayerForEvents();
}
namespace
{
	struct StageEventSource : public BSTEventSource<MainStatus::StageEvent>
	{
	};
}

extern PipboyDataManager* DAT_1458d0af0;
extern TES* DAT_145aa4288;
extern IOManager* DAT_145fff088;
extern GameVM* DAT_1458d3308;
extern PlayerCharacter* DAT_145aa4388;
extern BGSSaveLoadGame* DAT_145a73360;
extern VATS* DAT_1458e2a30;
extern ProcessLists* DAT_1458cee98;
extern NavMeshObstacleManager* DAT_1458d0af8;
extern TESDataHandler* DAT_1458cf080;
extern BGSTerrainManager* DAT_145a54488;
extern Main* DAT_145aa4278;
extern TaskQueueInterface* DAT_145ac64f0;
extern unsigned int DAT_14378e9c0;
extern DynamicNavmesh* DAT_1458e0ae8;
extern Calendar* DAT_1458d0ac0;
extern TESWaterSystem* DAT_1458d0ab0;
extern MovementNavmeshBoundsManager* DAT_145a6bdb0;
extern NiNode* DAT_14609a030;
extern void* DAT_14378e6d8;
extern char DAT_145abd8f0[];
extern char DAT_145aa50b0[];
// The scene root the camera attaches to.  src: reasoned (a smart-pointer global: its child is read through
// NiPointer's operator->, as the engine's scene-graph roots are held)
// Q14: declared as NiPointer<NiNode> because the raw-pointer form gives a different temporary register (rax for rdx)
extern NiPointer<NiNode> DAT_145aa4358;
extern PlayerCamera* DAT_1458ceb28;
extern bool DAT_145aa425e;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern const float DAT_142c4b1f0;

// Detaches the player's 3D from its parent and clears its sync controller.  src: reasoned name (inline helper used
// for both the first- and third-person 3D)
inline void DetachPlayer3D(NiAVObject* apObject)
{
	if (apObject) {
		NiNode* pNode = apObject->IsNode();
		if (pNode && pNode->pParent) {
			pNode->pParent->DetachChild(apObject);
		}
	}
	TESObjectREFRSync::ClearSyncControllerFrom3D(apObject);
}

// src: PC_PDB_2019 0x140d3b800
void Main::PerformGameReset()
{
	bool bWasOnIdle = bOnIdle;
	bOnIdle = false;
	SendHUDMessage::CloseHUD();
	DAT_1458d0af0->Clear();
	DAT_145aa4288->ShowLoadingMenu(0, false, bFullReset);
	if (bFullReset) {
		DAT_145fff088->LoadQueuedPriority(IO_TASK_PRIORITY_5);
	}
	DAT_145aa4288->CancelMasterFileLoads();
	DAT_1458d3308->StartSaveLoad();
	TESAudio::StopPlayerHeartbeatSound();
	DAT_145aa4388->StopLowHealthIMod();
	bool bChangesAllowed = DAT_145a73360->GetChangesAllowed();
	DAT_145a73360->SetChangesBlocked(true);
	FUN_141ac9a70()->KillAll(false, 1000);
	DAT_1458e2a30->SetMode(VATS::VATS_MODE_NONE);
	BSPathManager::QInstance().CancelCurrentPathsAndPause();
	if (DAT_145aa4388->pParentCell) {
		DAT_145aa4388->pParentCell->RemoveReference(DAT_145aa4388);
	}
	DetachPlayer3D(DAT_145aa4388->Get3D(true));
	DetachPlayer3D(DAT_145aa4388->Get3D(false));
	bhkCharacterController* pController = DAT_145aa4388->GetCharController();
	if (pController && pController->GetWorld()) {
		pController->GetWorld()->UnregisterCharacterForNextUpdate(*pController);
	}
	DAT_145aa4288->ClearAllCells(false, false);
	DAT_145aa4288->ClearTransitionCells();
	DAT_1458cee98->ChangeProcessLevelTempList();
	DAT_145aa4288->iCurrentGridX = 0x7FFFFFFF;
	DAT_145aa4288->iCurrentGridY = 0x7FFFFFFF;
	unsigned int uiOldContext = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x4B;
	DAT_1458d0af8->ClearAllObstacles();
	DAT_146a8c9c0 = uiOldContext;
	DeferredDeleter::DeleteAll();
	NiObjectGarbage::ClearAll(false);
	DAT_145aa4388->Show1stPerson(true);
	DAT_145aa4388->Set3D(0, true);
	if (!bFullReset) {
		DAT_145a73360->RevertAllChanges();
		DAT_1458cee98->ChangeProcessLevelTempList();
		DAT_1458cee98->ProcessInitPackageLocationsQueue();
		DAT_1458cf080->UpdateAutoCalcNPCs();
	}
	DAT_145aa4288->CleanupTemporaryParticleCache();
	if (DAT_145a54488) {
		DAT_145a54488->UnloadAll(true, false);
	}
	DAT_145aa4288->PurgeBufferedCells();
	DAT_145a73360->SetChangesBlocked(!bChangesAllowed);
	DAT_145aa4278->ClearResetRequest();
	DAT_145aa4278->bOnIdle = bWasOnIdle;
	DAT_1458d3308->EndSaveLoad();
	DAT_145aa4288->ResumeMasterFileLoads();
	if (bFullReset) {
		DAT_145ac64f0->FlushQueues();
		DAT_145a73360->SetChangesBlocked(true);
		BSMusicManager::Reset();
		FUN_141ac9a70()->KillAll(true, 5000);
		bool bCacheEnabled = FUN_141ac9a70()->GetCacheEnabled();
		FUN_141ac9a70()->SetCacheEnabled(false);
		FUN_141ac9a70()->SetCacheEnabled(bCacheEnabled);
		BGSAudio::SetESMDataReady(false);
		DAT_1458e2a30->ClearVATSActors();
		BreakableFXManager::KillSDM();
		DAT_1458cf080->ClearData();
		EffectSettingCollection::Reset();
		if (DAT_1458d3308) {
			DAT_1458d3308->~GameVM();
			DAT_1458d3308 = 0;
		}
		DAT_1458cf080->CloseAllTES(true);
		BSSystemFileStreamer::UncacheAll(true);
		TESPageCache* pCache = DAT_145aa4278->pPageCache;
		if (pCache) {
			delete pCache;
			DAT_145aa4278->pPageCache = 0;
		}
		if (DAT_14378e9c0 != 0) {
			DAT_145aa4278->pPageCache = new TESPageCache(DAT_14378e9c0);
		}
		if (DAT_1458e0ae8) {
			DAT_1458e0ae8->~DynamicNavmesh();
			DAT_1458e0ae8 = 0;
		}
		if (DAT_1458d0ac0) {
			DAT_1458d0ac0->~Calendar();
			DAT_1458d0ac0 = 0;
		}
		DAT_1458d0ab0->DisableWaterSystem(true, true);
		DAT_145a6bdb0->RemoveAllPendingOperations();
		DAT_14609a030->DetachAllChildren();
		TES::ClearOptimizationData();
		TESImageSpaceModifier::ClearCachedModifiers();
		PlayerCharacter::ClearLowHealthIMod();
		BSGameDataSystemUtility::QInstance().Reset(true);
		DAT_1458cf080->AddDownloadedContentToFileList();
		BSResource::NotifyClearArchiveRegistry(BSResource::Archive2::ClearRegistryEvent());
		FUN_141b7d9d0(DAT_14378e6d8, 0, 0);
		Main_RegisterResourceArchives();
		BSTextureStreamer::RefreshFromSources();
		if (!DAT_1458d3308) {
			DAT_1458d3308 = new (DAT_145abd8f0) GameVM;
		}
		GameVM::PostThreadInit();
		ActorValue::QInstance().RegisterActorValues();
		Main_CreatePlayerCharacter();
		DAT_1458cf080->CompileFiles(false);
		BGSAudio::SetESMDataReady(true);
		Main_InitPlayerCharacter();
		Main_RegisterPlayerForEvents();
		PlayerCamera* pCamera = DAT_1458ceb28;
		NiAVObject* pChild = 0;
		if (DAT_145aa4358->GetArrayCount() > 0)
			pChild = DAT_145aa4358->GetAt(0);
		pCamera->SetCameraRoot(pChild);
		DAT_145aa4388->InitScripts();
		BSTextureStreamer::RefreshFromSources();
		BSTSingletonImplicit<StageEventSource>::QInstance().Notify(MainStatus::StageEvent(2));
		if (!DAT_1458e0ae8) {
			DAT_1458e0ae8 = new (DAT_145aa50b0) DynamicNavmesh;
		}
		BreakableFXManager::InitSDM();
		DAT_145a73360->SetChangesBlocked(!bChangesAllowed);
		bResetGame = false;
		bFullReset = false;
	}
	MainMenu::OpenMainMenu(false);
	DAT_145aa4288->HideLoadingMenu(0, false, DAT_142c4b1f0, false);
	BSPathManager::QInstance().Resume();
	CleanUpWorld();
	DAT_145aa425e = false;
}
}   // namespace f4m_140d3b800
#pragma pop_macro("SLOTS8")
