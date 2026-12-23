// src/f4staging/f4blk_1424d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdlib.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>

// @f4 0x1424d7a90
namespace f4m_1424d7a90 {
// The thread's memory-context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// The current time in milliseconds.
extern uint64_t DAT_145b5b6d8;

// Sets the thread's memory context for its lifetime.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    void* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) { return begin()[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t moveCount = count;
        if (size - index - count < moveCount) {
            moveCount = size - index - count;
        }
        DestructItems(index, count);
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

private:
    void DestructItems(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (class name)
class DynamicNavmesh {
public:
    // src: PC_PDB_2019 (class name)
    struct OperationRecord {
        uint32_t uiFormID;
        uint32_t unk04;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unka0;
        uint64_t unka8;
        uint64_t unkb0;
        uint64_t unkb8;
    };

    void RemoveNavmeshesForObject(const TESObjectREFR* const apRef);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSTArray<OperationRecord> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    void* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d7a90
void DynamicNavmesh::RemoveNavmeshesForObject(const TESObjectREFR* const apRef)
{
    MemoryContextScope kContext(0x4a);
    {
        uint32_t uiFormID = apRef->formID;
        BSAutoLock<BSSpinLock> kLock(kUpdateOperationsLock);
        for (int i = 0; i < (int)OperationsA.size; ++i) {
            if (OperationsA[i].uiFormID == uiFormID) {
                OperationsA.RemoveFast(i);
                --i;
                LastModificationTime = (float)DAT_145b5b6d8 * 0.001f;
                bNeedsBuild = true;
            }
        }
    }
}
}   // namespace f4m_1424d7a90

// @f4 0x1424d7cf0
namespace f4m_1424d7cf0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
};

class BSPathManager {
public:
    static BSPathManager* QInstance();
    void RequestPause();
    bool QPaused();
    void Resume();
};

extern uint32_t DAT_1458cd0c8;
extern BSPathManager DAT_1458cd0a8;
void* FUN_1424a4830(void* apThis);
void FUN_142b51850();

class NavMeshObstacleManager {
public:
    void FUN_140758280();
    void FUN_1407582a0();
    void QueueUpdateAllObstacle();

    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    int32_t eState;
};

extern NavMeshObstacleManager* DAT_1458d0af8;

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpReadScope {
    hknpReadScope(hknpThreadSafetyCheck& arCheck) : pCheck(&arCheck) { pCheck->acquireReadAccess(); }
    ~hknpReadScope() { pCheck->releaseReadAccess(); }

    hknpThreadSafetyCheck* pCheck;
};

class hknpWorld {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    int32_t unk3F8;
    int32_t unk3FC;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkWorld {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    hknpWorld* pWorld;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class TES {
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* DAT_145aa4288;
extern uint64_t DAT_145b5b6d8;

class DynamicNavmesh {
public:
    class BuildThread {
    public:
        void Finish();
        void ClearTask();
        bool HasTask() const { return pTask != 0; }
        bool IsFinished() const { return WaitForSingleObject(hFinishedEvent, 0) == 0; }

        void* unk000;
        void* unk008;
        void* unk010;
        void* unk018;
        void* unk020;
        void* unk028;
        void* unk030;
        void* unk038;
        void* unk040;
        void* unk048;
        void* unk050;
        void* unk058;
        void* unk060;
        void* unk068;
        void* unk070;
        void* unk078;
        void* unk080;
        void* unk088;
        void* unk090;
        void* unk098;
        void* hFinishedEvent;
        void* pTask;
    };

    void Update();

private:
    void SubmitBuildTask();

public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d7cf0
void DynamicNavmesh::Update()
{
    MemoryContextScope scope(0x4a);
    if (pBuildThread->HasTask()) {
        if (pBuildThread->IsFinished()) {
            if (!bWaitingForPathManager) {
                BSPathManager::QInstance()->RequestPause();
                bWaitingForPathManager = true;
            }
            // Q14: BSPathManager::QInstance inlined here, with its function-local static "instance" written out by
            // hand, because the shared symbol map has no names for it or its guard yet
            if (!(DAT_1458cd0c8 & 1)) {
                DAT_1458cd0c8 |= 1;
                FUN_1424a4830(&DAT_1458cd0a8);
                atexit(FUN_142b51850);
            }
            if (DAT_1458cd0a8.QPaused()) {
                DAT_1458d0af8->FUN_140758280();
                if (DAT_1458d0af8->eState == 3) {
                    pBuildThread->Finish();
                    pBuildThread->ClearTask();
                    BSPathManager::QInstance()->Resume();
                    DAT_1458d0af8->FUN_1407582a0();
                    DAT_1458d0af8->QueueUpdateAllObstacle();
                    bWaitingForPathManager = false;
                }
            }
        }
    } else if (bNeedsBuild) {
        if (static_cast<float>(DAT_145b5b6d8) * 0.001f - LastModificationTime > 5.0f) {
            TES* pTES = DAT_145aa4288;
            if (pTES) {
                TESObjectCELL* pCell = pTES->GetCurrentCell();
                if (pCell && pCell->GetHavokWorld() && pCell->GetHavokWorld()->pWorld) {
                    hknpWorld* pWorld = pCell->GetHavokWorld()->pWorld;
                    int32_t iValue;
                    {
                        hknpReadScope lock(pWorld->m_threadSafetyCheck);
                        iValue = pWorld->unk3FC;
                    }
                    if (iValue) {
                        DAT_1458d0af8->FUN_140758280();
                        if (DAT_1458d0af8->eState == 3) {
                            SubmitBuildTask();
                            DAT_1458d0af8->FUN_1407582a0();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1424d7cf0

// @f4 0x1424d7f60
namespace f4m_1424d7f60 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};
extern unsigned long long DAT_145b5b6d8;
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}
extern bool FUN_1400a79b0(void *, void *, unsigned, const unsigned &,
                          const unsigned &, void *);
extern void FUN_1400b3e50(void *);
namespace BSNavmeshMath {
class __declspec(align(16)) OrientedBoundingBox {
public:
  float rotation[3][4];
  NiPoint3 translation;
  float scale;
  NiPoint3 MinLocalPos, MaxLocalPos;
  OrientedBoundingBox() : scale(1.0f) {}
  OrientedBoundingBox &operator=(const OrientedBoundingBox &);
};
} // namespace BSNavmeshMath
struct PrecutEntry {
  unsigned key;
  PrecutEntry *next;
};
struct PrecutTable {
  unsigned traits, capacity, freeCount, lastFree;
  PrecutEntry *sentinel;
  void *allocator;
  PrecutEntry *entries;
  static unsigned Hash(unsigned key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline PrecutEntry *Find(unsigned key) const {
    unsigned hash = Hash(key);
    PrecutEntry *found = 0;
    if (entries) {
      PrecutEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline void Insert(const unsigned &key, unsigned hash) {
    struct NoOpPreviousValueFunctor {
    } ignore;
    while (!FUN_1400a79b0(this, entries, hash, key, key, &ignore))
      FUN_1400b3e50(this);
  }
  __forceinline void Remove(unsigned key) {
    unsigned hash = Hash(key);
    if (!entries)
      return;
    PrecutEntry *entry = &entries[hash & (capacity - 1)];
    if (!entry->next)
      return;
    PrecutEntry *previous = 0;
    do {
      if (entry->key == key) {
        PrecutEntry *next = entry->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != sentinel);
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &Append() {
    struct HeapFunctor {
      const void *const *vtable;
      BSTArrayHeapAllocator *allocator;
    };
    HeapFunctor functor = {DAT_142c4a948, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T;
    return static_cast<T *>(data)[index];
  }
};
class DynamicNavmesh {
  struct PrecutActivationRecord {
    unsigned PrecutID;
    BSNavmeshMath::OrientedBoundingBox Bounds;
    bool SetActive;
  };
  char singletonState[8];
  BSTArray<PrecutActivationRecord> PrecutTogglesA;
  BSTArray<unsigned> NewNavmeshesToPrecutA;
  void *setState;
  PrecutTable ActivePrecutIDsA;
  char OperationsA[24];
  BSSpinLock kUpdatePrecutLock, kUpdateOperationsLock;
  void *pBuildThread;
  float LastModificationTime;
  bool bNeedsBuild;

public:
  void SetPrecutActivation(unsigned, BSNavmeshMath::OrientedBoundingBox &,
                           bool);
};

// src: PC_PDB_2019 0x1424d7f60
void DynamicNavmesh::SetPrecutActivation(
    unsigned aPrecutID, BSNavmeshMath::OrientedBoundingBox &arOBB,
    bool aIsActive) {
  unsigned id = aPrecutID;
  ScopedMemoryContext context(74);
  BSAutoLock<BSSpinLock> lock(kUpdatePrecutLock);
  if (static_cast<unsigned char>(aIsActive) !=
      static_cast<unsigned char>(ActivePrecutIDsA.Find(id) != 0)) {
    if (aIsActive)
      ActivePrecutIDsA.Insert(aPrecutID, PrecutTable::Hash(id));
    else
      ActivePrecutIDsA.Remove(id);
    PrecutActivationRecord &record = PrecutTogglesA.Append();
    record.PrecutID = id;
    record.Bounds = arOBB;
    record.SetActive = aIsActive;
    LastModificationTime = static_cast<float>(DAT_145b5b6d8) * 0.001f;
    bNeedsBuild = true;
  }
}
}   // namespace f4m_1424d7f60
