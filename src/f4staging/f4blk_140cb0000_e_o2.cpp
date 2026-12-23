// src/f4staging/f4blk_140cb0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x140cbe130
namespace f4m_140cbe130 {
extern "C" void* DAT_145aa4388;
extern "C" void* FUN_1403b49a0(void* self);
extern "C" void FUN_141d6fe20(void* self);
extern "C" void FUN_141d6e130();

extern "C" void FUN_140cbe130()
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(DAT_145aa4388) + 0xB8);
    if (p != nullptr) {
        void* r = FUN_1403b49a0(p);
        if (r != nullptr) {
            FUN_141d6fe20(r);
        }
    }
    FUN_141d6e130();
}
}   // namespace f4m_140cbe130

// @f4 0x140cbe170
namespace f4m_140cbe170 {
extern "C" {
    extern void* DAT_1458cee98;
    extern float DAT_145b5b6d0;
}

extern "C" void FUN_140f0db90(void* rcx, float xmm1);

void FUN_140cbe170() {
    void* rcx = DAT_1458cee98;
    float xmm1 = DAT_145b5b6d0;

    FUN_140f0db90(rcx, xmm1);
}
}   // namespace f4m_140cbe170

// @f4 0x140cbe190
namespace f4m_140cbe190 {
extern "C" {
    extern void* DAT_1458cee98;
    extern float DAT_145b5b6d0;
}

extern "C" void FUN_140f0dc80(void* rcx, float xmm1);

void FUN_140cbe190() {
    void* rcx = DAT_1458cee98;
    float xmm1 = DAT_145b5b6d0;

    FUN_140f0dc80(rcx, xmm1);
}
}   // namespace f4m_140cbe190

// @f4 0x140cbe1b0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_140cbe1b0 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x140cbe1b0
//
// The job that refreshes the terrain around the camera while the world is being streamed:
// it hides the terrain when the camera cell does not resolve, skips the refresh in the
// first-person favored cases, and otherwise updates the terrain manager with the camera
// position.

class BGSTerrainManager;

class TESWorldSpace
{
public:
	BGSTerrainManager* GetTerrainManager(bool abArg);

	char pad_0000[0x88];
	unsigned char uiFlags88;   // 0x88
};

class TESObjectCELL
{
public:
	char pad_0000[8];
};

class TES
{
public:
	TESWorldSpace* GetWorldSpace() const;
	TESObjectCELL* GetCurrentCell();

	char pad_0000[0x58];
	void* m_pField58;   // 0x58
};

class PlayerCamera
{
public:
	char pad_0000[8];
};

class BGSTerrainManager
{
public:
	enum UPDATE_TYPE
	{
		UPDATE_TYPE_NONE = 0,
		UPDATE_TYPE_PARTIAL = 1
	};

	void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abArg);
	static void Hide();
};

extern TES* DAT_145aa4288;
extern PlayerCamera* DAT_1458ceb28;

void* ResolveEffectiveObjectReference(void* apObject);

bool FUN_14124e7f0(PlayerCamera* apCamera, unsigned int auiCamera);
bool FUN_141249d70(PlayerCamera* apCamera, NiPoint3& arPos, bool abArg);

class JobListManager
{
public:
	static void UpdatePartialBGSTerrainManager(void* __formal);
};

void JobListManager::UpdatePartialBGSTerrainManager(void* __formal)
{
	bool bSkip = false;
	if (!DAT_145aa4288->m_pField58)
	{
		TESWorldSpace* pWorldSpace = DAT_145aa4288->GetWorldSpace();
		if (pWorldSpace && (pWorldSpace->uiFlags88 & 0x40) != 0)
			bSkip = true;
	}

	TESObjectCELL* pCell = DAT_145aa4288->GetCurrentCell();
	TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(ResolveEffectiveObjectReference(pCell));
	if (pWorld)
	{
		if (FUN_14124e7f0(DAT_1458ceb28, 3) || bSkip)
			return;

		BGSTerrainManager* pManager = pWorld->GetTerrainManager(false);
		NiPoint3 cameraPos;
		FUN_141249d70(DAT_1458ceb28, cameraPos, true);
		BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_TYPE_PARTIAL;
		pManager->Update(cameraPos, eType, false);
	}
	else
	{
		BGSTerrainManager::Hide();
	}
}
}   // namespace f4m_140cbe1b0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x140cbe290
namespace f4m_140cbe290 {
extern void* DAT_145aa4278;
void FUN_140d39db0(void*);

void FUN_140cbe290()
{
    FUN_140d39db0(DAT_145aa4278);
}
}   // namespace f4m_140cbe290

// @f4 0x140cbe2b0
namespace f4m_140cbe2b0 {
void FUN_140f5d6a0();

void FUN_140cbe2b0(void)
{
    FUN_140f5d6a0();
    return;
}
}   // namespace f4m_140cbe2b0

// @f4 0x140cbe510
namespace f4m_140cbe510 {
extern "C" {
    extern uint32_t DAT_145a6bcd4;
    extern void* DAT_145a6bd40;
    extern void FUN_1403e11b0(void* rcx);
}

void FUN_140cbe510() {
    uint32_t index = DAT_145a6bcd4;
    void** base_ptr = (void**)DAT_145a6bd40;
    void* rcx = base_ptr[index];

    FUN_1403e11b0(rcx);
}
}   // namespace f4m_140cbe510

// @f4 0x140cbe530
namespace f4m_140cbe530 {
uint64_t FUN_141b50520(uint64_t);

extern uint32_t DAT_145a6bcd8;
extern uint64_t DAT_145a6bd40;
extern uint32_t DAT_145a6bce0;
extern uint32_t DAT_145a6bcd4;
extern uint32_t DAT_145a6bcd0;

void FUN_140cbe530()
{
    const uint32_t value1 = DAT_145a6bcd8;
    const uint64_t value2 = DAT_145a6bd40;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(value1) * 8));
    FUN_141b50520(value3);
    const uint32_t value5 = DAT_145a6bce0;
    const uint64_t value6 = DAT_145a6bd40;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    FUN_141b50520(value7);
    const uint32_t value9 = DAT_145a6bcd4;
    const uint64_t value10 = DAT_145a6bd40;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + (static_cast<uint64_t>(value9) * 8));
    FUN_141b50520(value11);
    const uint32_t value13 = DAT_145a6bcd0;
    const uint64_t value14 = DAT_145a6bd40;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + (static_cast<uint64_t>(value13) * 8));
    FUN_141b50520(value15);
    return;
}
}   // namespace f4m_140cbe530

// @f4 0x140cbe5a0
namespace f4m_140cbe5a0 {
void FUN_140d3bf50(char*);
void FUN_140cbe2c0(uint32_t);
void FUN_141b63210(uint32_t, uint32_t);
extern char* DAT_145aa4278;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbe5a0()
{
    char* value1 = DAT_145aa4278;
    FUN_140d3bf50(value1);
    FUN_140cbe2c0(0);
    uint32_t value4 = 6 - 5;
    FUN_141b63210(value4, 6);
}
}   // namespace f4m_140cbe5a0

// @f4 0x140cbe5d0
namespace f4m_140cbe5d0 {
// addr: 0x140cbe5d0
// src: reasoned from the 2019 symbol name JobListManager::FillDynamicJobList
extern "C" unsigned int DAT_145a6bcd0;
extern "C" void** DAT_145a6bd40;
extern "C" float DAT_145aa4260;
struct RunAnimationsParams_140cbe5d0 {
    float fTime;
    float fZero;
    void* pUnk;
    void* pJobList;
};
extern "C" void FUN_141b50480(void* jobList, int syncType);
extern "C" void FUN_140d63810(const RunAnimationsParams_140cbe5d0& params);
extern "C" void FUN_1403ac3c0(void* jobList);
extern "C" void FUN_140cbdff0(void* jobList);
// JobListManager::FillDynamicJobList
void FUN_140cbe5d0(void*) {
    void* job = DAT_145a6bd40[DAT_145a6bcd0];
    FUN_141b50480(job, 1);
    {
        RunAnimationsParams_140cbe5d0 params;
        params.pUnk = 0;
        params.fZero = 0.0f;
        params.fTime = DAT_145aa4260;
        params.pJobList = job;
        FUN_140d63810(params);
    }
    FUN_141b50480(job, 2);
    FUN_1403ac3c0(job);
    FUN_140cbdff0(job);
}
}   // namespace f4m_140cbe5d0

// @f4 0x140cbe650
namespace f4m_140cbe650 {
struct FUN_140cbe650_Object;
extern FUN_140cbe650_Object* DAT_145a5fe10; // a global singleton
void FUN_1409fd380(FUN_140cbe650_Object* object);

// Reasoned: calls FUN_1409fd380 on the singleton when it exists.
void FUN_140cbe650()
{
    if (DAT_145a5fe10)
        FUN_1409fd380(DAT_145a5fe10);
}
}   // namespace f4m_140cbe650

// @f4 0x140cbe670
namespace f4m_140cbe670 {
// <lambda_edb63c29c91c7529cb0f6df6ea9a212b>::operator()  // src: PC_PDB_2019 0x140cbe670
// Counts the entries of a job table (a sig-sync job needs one extra slot, a
// signal job one, a sync job a sync point), creates the job list with its
// wake-up event, then fills it from the table up to the JobListEnd marker.

typedef void* HANDLE;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* lpEventAttributes, int bManualReset,
                                                               int bInitialState, const char* lpName);

typedef void (*JOBFUNC)(void*);

extern const char DAT_142d34df8[];    // "JobListEnd"  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[]; // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned int DAT_1438cce00;    // MemoryManager init fence  // src: PDB 1.10.155

// Table markers: SigSync, Signal, Sync.  // src: PDB 1.10.155
extern "C" void FUN_140cc06a0(void*);
extern "C" void FUN_140cbf140(void*);
extern "C" void FUN_140cbf150(void*);

class BSEventFlag;

// One table row: the job function and its name.  // src: PDB 1.10.155
struct JobEntry
{
    JOBFUNC job;      // +0
    const char* name; // +8
};

// BSJobs::JobList, the members this builder touches.  // src: PDB 1.10.155
struct JobList
{
    void* vftable;    // +0
    HANDLE wakeEvent; // +8
    const JobEntry* end; // +0x10
};

enum SyncType
{
    SYNC_SIGNAL = 1,
    SYNC_SYNCHRONIZE = 2
};

extern "C" void FUN_141b0f450(char* buffer, unsigned int* fence); // MemoryManager::UpdateInitState
extern "C" void* FUN_141b0efd0(void* buffer, unsigned long long size, unsigned int alignment,
                               bool aligned);                            // MemoryManager::Allocate
extern "C" void FUN_141b41d40(BSFixedString* name, const char* text);    // BSFixedString::BSFixedString
extern "C" void FUN_141b41e60(BSFixedString* name);                      // BSFixedString::~BSFixedString
extern "C" void FUN_141b50290(JobList* list, const BSFixedString* name,
                              unsigned char numThreads, unsigned int numThreads2, unsigned int maxJobs,
                              unsigned int maxSyncs, bool syncEvents, BSEventFlag* wakeEvent,
                              bool flag);                                  // BSJobs::JobList::JobList
extern "C" void FUN_141b503d0(JobList* list, JOBFUNC job, JOBFUNC next,
                              const char* name);                           // BSJobs::JobList::AddJob
extern "C" void FUN_141b50480(JobList* list, SyncType syncType);         // BSJobs::JobList::InsertSyncPoint

void* FUN_140cbe670(void* apJobA, const JobEntry* apName, const char* aPriority, unsigned char aNumThreads,
                    unsigned int aNumThreadsa)
{
    unsigned int maxJobs = 1;
    unsigned int maxSyncs = 1;
    const JobEntry* entry = apName;
    JOBFUNC job = entry->job;

    while (job != nullptr)
    {
        if (job == FUN_140cc06a0)
        {
            ++maxJobs;
            ++maxSyncs;
        }
        else if (job == FUN_140cbf140)
        {
            ++maxJobs;
        }
        else if (job == FUN_140cbf150)
        {
            ++maxSyncs;
        }
        else if (entry->name == DAT_142d34df8)
        {
            break;
        }
        ++entry;
        ++maxJobs;
        job = entry->job;
    }

    BSFixedString name;
    FUN_141b41d40(&name, aPriority);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);

    void* const memory = FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
    JobList* list = (JobList*)memory;
    if (memory != nullptr)
    {
        void** wakeEvent = (void**)&list->wakeEvent;
        FUN_141b50290(list, &name, aNumThreads, aNumThreadsa, maxJobs, maxSyncs, true,
                      (BSEventFlag*)wakeEvent, false);
        *wakeEvent = CreateEventA(nullptr, false, false, nullptr);
        list->end = nullptr;
    }
    else
    {
        list = nullptr;
    }

    for (entry = apName; entry->job != nullptr; ++entry)
    {
        if (entry->job == FUN_140cc06a0)
        {
            FUN_141b50480(list, SYNC_SIGNAL);
            FUN_141b50480(list, SYNC_SYNCHRONIZE);
        }
        else if (entry->job == FUN_140cbf140)
        {
            FUN_141b50480(list, SYNC_SIGNAL);
        }
        else if (entry->job == FUN_140cbf150)
        {
            FUN_141b50480(list, SYNC_SYNCHRONIZE);
        }
        else if (entry->name == DAT_142d34df8)
        {
            list->end = entry;
            break;
        }
        else
        {
            FUN_141b503d0(list, entry->job, nullptr, entry->name);
        }
    }

    FUN_141b41e60(&name);
    return list;
}
}   // namespace f4m_140cbe670

// @f4 0x140cbe850
namespace f4m_140cbe850 {
extern "C" void FUN_140cbe670(uint32_t aMode, void* aFirst, void* aSecond, uint8_t aFlag, uint32_t aValue);

// Forwards the call with the mode set to zero.  src: reasoned name
void InvokeWithDefaultMode(void* aFirst, void* aSecond, uint8_t aFlag, uint32_t aValue)
{
    FUN_140cbe670(0, aFirst, aSecond, aFlag, aValue);
}
}   // namespace f4m_140cbe850

// @f4 0x140cbe8a0
namespace f4m_140cbe8a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cbe8a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbe8a0

// @f4 0x140cbe920
namespace f4m_140cbe920 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cbe920(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbe920

// @f4 0x140cbe9a0
namespace f4m_140cbe9a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cbe9a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbe9a0

// @f4 0x140cbea20
namespace f4m_140cbea20 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cbea20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbea20

// @f4 0x140cbeaa0
namespace f4m_140cbeaa0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cbeaa0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbeaa0

// @f4 0x140cbeb20
namespace f4m_140cbeb20 {
extern unsigned char* DAT_1458d08a8;
void FUN_1400f2bb0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cbeb20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_1400f2bb0(DAT_1458d08a8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbeb20

// @f4 0x140cbeba0
namespace f4m_140cbeba0 {
extern unsigned char* DAT_1458d08a0;
void FUN_1400f2d90(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cbeba0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_1400f2d90(DAT_1458d08a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cbeba0

// @f4 0x140cbec30
namespace f4m_140cbec30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cbec30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cbec30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cbec30* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140cbec30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140cbec30(void* context, Entry140cbec30** item)
{
    EntryManager140cbec30* manager = DAT_1438ccfd0;
    Entry140cbec30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cbec30

// @f4 0x140cbec80
namespace f4m_140cbec80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cbec80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbec80

// @f4 0x140cbed00
namespace f4m_140cbed00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cbed00(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cbed00

// @f4 0x140cbed20
namespace f4m_140cbed20 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cbed20(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cbed20

// @f4 0x140cbed50
namespace f4m_140cbed50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cbed50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbed50

// @f4 0x140cbeda0
namespace f4m_140cbeda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cbeda0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbeda0

// @f4 0x140cbee00
namespace f4m_140cbee00 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140cbee00(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140cbee00

// @f4 0x140cbee20
namespace f4m_140cbee20 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140cbee20(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140cbee20

// @f4 0x140cbee50
namespace f4m_140cbee50 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140cbee50(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140cbee50

// @f4 0x140cbee70
namespace f4m_140cbee70 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140cbee70(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140cbee70

// @f4 0x140cbef80
namespace f4m_140cbef80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140cbef80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140cbef80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140cbef80* DAT_1458d08a8;
// Queue an entry on the manager's pending list.
void FUN_1400ee8d0(void* list, Entry140cbef80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140cbef80(void* context, Entry140cbef80** item)
{
    EntryManager140cbef80* manager = DAT_1458d08a8;
    Entry140cbef80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400ee8d0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140cbef80

// @f4 0x140cbefd0
namespace f4m_140cbefd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cbefd0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cbefd0
