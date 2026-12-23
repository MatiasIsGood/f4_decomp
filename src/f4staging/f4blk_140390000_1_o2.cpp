// src/f4staging/f4blk_140390000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140391070
namespace f4m_140391070 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140391070(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140391070

// @f4 0x140391140
namespace f4m_140391140 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140391140(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140391140

// @f4 0x140391160
namespace f4m_140391160 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140391160(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140391160

// @f4 0x140391250
namespace f4m_140391250 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140391250(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140391250

// @f4 0x1403912a0
namespace f4m_1403912a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1403912a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403912a0

// @f4 0x1403914a0
namespace f4m_1403914a0 {
// addr: 0x1403914a0
// src: reasoned name (CellLoaderTask constructor, symbol map)

extern unsigned char DAT_142c846f8[];
extern void FUN_141ca4bd0(void* self, int aePriority, bool bCreate);
extern int FUN_14035d830(unsigned int aiFormID, int a2, int a3, void* apWorld, void* arTask, int aePriority);

struct TESObjectCELL_1403914a0 {
    char pad_00[0x14];
    unsigned int iFormID;
};

struct IOTask_1403914a0 {
    IOTask_1403914a0(int aePriority, bool bCreate)
    {
        FUN_141ca4bd0(this, aePriority, bCreate);
        vftable = DAT_142c846f8;
    }
    void* vftable;
    char pad_08[0x38];
};

struct CELL_LOAD_DATA_1403914a0 {
    void* pWorld;
    TESObjectCELL_1403914a0* pCell;
    int iX;
    int iY;
    int uiState;
    bool bFull3D;
    bool bInterior;
    bool bPreload;
    char pad_1F;
    CELL_LOAD_DATA_1403914a0(void* w, TESObjectCELL_1403914a0* c, bool f)
        : pWorld(w), pCell(c), iX(0), iY(0), uiState(0), bFull3D(f), bInterior(true), bPreload(false)
    {
    }
};

struct CellLoaderTask_1403914a0 : public IOTask_1403914a0 {
    CELL_LOAD_DATA_1403914a0 CellData;
    void* pLoader;
    void* spAuxLoadTask;
    CellLoaderTask_1403914a0(void* apLoader, TESObjectCELL_1403914a0* apInterior, bool abFull3D, int aePriority);
};

CellLoaderTask_1403914a0::CellLoaderTask_1403914a0(void* apLoader, TESObjectCELL_1403914a0* apInterior, bool abFull3D, int aePriority)
    : IOTask_1403914a0(aePriority, true), CellData(0, apInterior, abFull3D), pLoader(apLoader), spAuxLoadTask(0)
{
    FUN_14035d830(apInterior->iFormID, 0, 0, 0, &spAuxLoadTask, aePriority);
}
}   // namespace f4m_1403914a0

// @f4 0x140391550
namespace f4m_140391550 {
extern "C" void* DAT_142c846f8;
extern "C" void FUN_141ca4c30(void* self);

struct RefCounted_140391550 {
    virtual void Release(uint32_t flags);
    uint64_t unk08[5];
    uint32_t refCount;
};

struct CellLoaderTask_140391550 {
    void* vtable;
    uint64_t unk08[12];
    RefCounted_140391550* unk68;
};

extern "C" void FUN_140391550(CellLoaderTask_140391550* self)
{
    self->vtable = &DAT_142c846f8;
    RefCounted_140391550* ref = self->unk68;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) == 0) {
            ref->Release(1);
        }
    }
    FUN_141ca4c30(self);
}
}   // namespace f4m_140391550

// @f4 0x140391590
namespace f4m_140391590 {
class TESObjectCELL
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;

    void QueueReferences(bool abImmediately);
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3(float afX, float afY, float afZ)
        : x(afX), y(afY), z(afZ)
    {
    }
};

class Sky
{
public:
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
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t unk360;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t eMode;

    void Preload(TESObjectCELL* apCell, const NiPoint3& arLoc);
};

class TES
{
public:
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    Sky* pSky;

    void LoadCell(TESObjectCELL* apCell);
};

struct CELL_LOAD_DATA
{
    uint64_t unk00;
    TESObjectCELL* pCell;
    int32_t iX;
    int32_t iY;
    int32_t eState;
    bool bLowPriority;
    bool bUseCellPtr;
};

class ExteriorCellLoader
{
public:
    static void LoadCellData(CELL_LOAD_DATA& arData);
    bool CellIsQueued(TESObjectCELL* apCell) const;
    bool CellIsQueued(short asX, short asY) const;
};

class QueuedFile;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class IOTask
{
public:
    virtual ~IOTask();
    virtual void Cancel();
    virtual void Run() = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class CellLoaderTask : public IOTask
{
public:
    CELL_LOAD_DATA CellData;
    ExteriorCellLoader* pLoader;
    NiPointer<QueuedFile> spAuxLoadTask;

    // src: PC_PDB_2019 0x140391590
    virtual void Run();
};

extern TES* DAT_145aa4288;
extern TES* DAT_1458cf080;

// src: PC_PDB_2019 0x140391590
void CellLoaderTask::Run()
{
    if (_InterlockedCompareExchange(reinterpret_cast<long*>(&CellData.eState), 1, 0) != 0)
    {
        return;
    }

    ExteriorCellLoader::LoadCellData(CellData);

    if (CellData.pCell)
    {
        CellData.pCell->QueueReferences(!CellData.bLowPriority);
        if ((CellData.pCell->flags & 1) == 0)
        {
            Sky* pSky = DAT_145aa4288->pSky;
            if (pSky->eMode <= 1u)
            {
                NiPoint3 loc(static_cast<float>(CellData.iX), static_cast<float>(CellData.iY), 0.0f);
                pSky->Preload(CellData.pCell, loc);
            }
        }
    }

    bool bNotQueued;
    if (CellData.bUseCellPtr)
    {
        bNotQueued = !CellData.pCell || !pLoader->CellIsQueued(CellData.pCell);
    }
    else
    {
        bNotQueued = !pLoader->CellIsQueued(static_cast<short>(CellData.iX), static_cast<short>(CellData.iY));
    }

    if (bNotQueued)
    {
        TESObjectCELL* pCell = CellData.pCell;
        CellData.eState = 6;
        if (pCell)
        {
            DAT_1458cf080->LoadCell(pCell);
            CellData.pCell = 0;
        }
    }
    else
    {
        CellData.eState = 2;
    }
}
}   // namespace f4m_140391590

// @f4 0x140391690
namespace f4m_140391690 {
extern "C" {
    extern void* DAT_145fff088;
    extern void FUN_141ca39b0(void* rcx, void* rdx);
}

struct FUN_140391690_Object
{
    uint8_t unk00[0x58];
    long state;
};

extern "C" void FUN_140391690(FUN_140391690_Object* self)
{
    long expected = 2;
    long desired = 3;
    if (_InterlockedCompareExchange(&self->state, desired, expected) == expected)
    {
        void* arg_rcx = DAT_145fff088;
        void* arg_rdx = self;
        FUN_141ca39b0(arg_rcx, arg_rdx);
    }
}
}   // namespace f4m_140391690

// @f4 0x1403916c0
namespace f4m_1403916c0 {
// Global filter table used by the ownership check.  src: reasoned name
extern "C" void* DAT_1458cee90;

// Global queue used by the reschedule path.  src: reasoned name
extern "C" void* DAT_145fff088;

// Tells whether the object passes the filter.  src: reasoned name
bool FUN_1400e51a0(void* filter, void* object, uint8_t mode);

// Reschedules through the queue.  src: reasoned name
void FUN_141ca39b0(void* queue, void* task);

// Starts the next stage of the transfer.  src: reasoned name
void FUN_140392da0(void* context, uint16_t first, uint16_t second);
void FUN_140392e40(void* context, uint32_t value);
void FUN_140393110(void* context, void* object, uint8_t mode);

// Packed progress word: 56 low bits plus the stage byte at the top.  src: reasoned name
struct Progress {
    uint64_t low : 56;
    uint64_t stage : 8;
};

// Transfer state machine.  src: reasoned name
struct Transfer {
    char pad000[8];
    uint64_t packed08;      // +8
    char pad010[0x38];
    void* object48;         // +0x48
    uint16_t first50;       // +0x50
    char pad052[2];
    uint16_t second54;      // +0x54
    volatile long state58;  // +0x58
    uint8_t pad05c;
    uint8_t flag5d;         // +0x5d
    uint8_t mode5e;         // +0x5e
    char pad05f;
    void* context60;        // +0x60
};

// Advances or restarts the transfer.  src: reasoned name
void FUN_1403916c0(Transfer* self)
{
    void* object = self->object48;
    if (object) {
        uint32_t bits = *(uint32_t*)((char*)object + 0x10);
        bool flagged = ((bits >> 4) & 1) != 0;
        if (flagged) {
            if (FUN_1400e51a0(DAT_1458cee90, object, 1)) {
                uint8_t stage = *(uint8_t*)((char*)self + 0xf);
                if (stage < 5) {
                    ++stage;
                    self->packed08 = ((uint64_t)stage << 56) +
                                     (self->packed08 & 0x00ffffffffffffffULL);
                }
                FUN_141ca39b0(DAT_145fff088, self);
                return;
            }
        }
    }

    if (_InterlockedCompareExchange(&self->state58, 4, 3) != 3)
        return;

    void* target = self->object48;
    if (self->flag5d != 0)
        FUN_140392e40(self->context60, *(uint32_t*)((char*)target + 0x14));
    else
        FUN_140392da0(self->context60, self->first50, self->second54);

    if (target)
        FUN_140393110(self->context60, target, self->mode5e);

    self->state58 = 5;
}
}   // namespace f4m_1403916c0

// @f4 0x1403917a0
namespace f4m_1403917a0 {
struct Object;
struct Type1_48;

struct Object
{
	char pad00[0x48];
	Type1_48* p48;
	unsigned short u50;
	char pad52[0x2];
	unsigned short u54;
	char pad56[0x7];
	unsigned char u5d;
	char pad5e[0x2];
	unsigned __int64 u60;
};

struct Type1_48
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	char pad18[0x30];
	unsigned __int64 u48;
};

extern unsigned __int64 DAT_145aa4288;
extern unsigned __int64 DAT_1458cf080;
void FUN_140392e40(unsigned __int64, unsigned int);
void FUN_140043ea0(unsigned __int64, unsigned char);
void FUN_140392da0(unsigned __int64, unsigned int, unsigned int);
unsigned char FUN_1400f73a0(unsigned __int64, Type1_48*, unsigned int);
void FUN_140113b30(unsigned __int64, Type1_48*);

void FUN_1403917a0(Object* apThis)
{
	Type1_48* v0 = apThis->p48;
	if (apThis->u5d)
	{
	if (!v0)
	{
	return;
	}
	FUN_140392e40(apThis->u60, v0->u14);
	if (((unsigned char)(v0->u10 >> 4) & 1))
	{
	FUN_140043ea0(v0->u48, 0x7f);
	}
	}
	else
	{
	FUN_140392da0(apThis->u60, apThis->u50, apThis->u54);
	}
	if (v0)
	{
	unsigned char r3 = FUN_1400f73a0(DAT_145aa4288, v0, 0);
	if ((unsigned char)r3)
	{
	FUN_140113b30(DAT_1458cf080, v0);
	return;
	}
	}
}
}   // namespace f4m_1403917a0

// @f4 0x140391830
namespace f4m_140391830 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_142c84770[];
extern "C" const char DAT_142c847a0[];
extern "C" const char DAT_142c847d8[];

struct Cls_140391830 {
    uint8_t unk00[0x48];
    void* unk48;
    int32_t unk50;
    int32_t unk54;
    uint8_t unk58[5];
    uint8_t unk5d;
};

struct Sub_140391830 {
    uint8_t unk00[0x14];
    int32_t unk14;
};

extern "C" bool FUN_140391830(Cls_140391830* self, char* buffer, uint32_t size)
{
    if (self->unk5d != 0) {
        void* p = self->unk48;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            int32_t ebx = reinterpret_cast<Sub_140391830*>(p)->unk14;
            const char* name = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(p);
            FUN_1400431d0(buffer, size, DAT_142c84770, name, ebx);
            return true;
        }
        FUN_1400431d0(buffer, size, DAT_142c847a0);
        return true;
    }
    FUN_1400431d0(buffer, size, DAT_142c847d8, self->unk50, self->unk54);
    return true;
}
}   // namespace f4m_140391830

// @f4 0x1403918e0
namespace f4m_1403918e0 {
extern "C" long volatile DAT_145fff094;
extern "C" long volatile DAT_145fff098;

enum BS_TASK_STATE : int;

class IOTask {
public:
    virtual void GenerateKey();

protected:
    union {
        uint64_t iKey;
        struct {
            uint16_t sequence;
            uint16_t serialLow;
            uint16_t serialHigh;
            uint8_t type;
            uint8_t priority;
        } keyFields;
    };
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};

class CellLoaderTask : public IOTask {
public:
    void GenerateKey() override;
};

// src: PC_PDB_2019 0x1403918e0
void CellLoaderTask::GenerateKey()
{
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = keyFields.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    iKey = (int64_t(serial) << 16) + (uint64_t(priority) << 56) + static_cast<unsigned short>(sequence);
}
}   // namespace f4m_1403918e0

// @f4 0x140391920
namespace f4m_140391920 {
struct FUN_140391920_Data
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

// Reasoned: the id: from the data (0x48) when linked (0x5d), else packed from 0x50/0x54.
struct FUN_140391920_Object
{
    uint32_t FUN_140391920() const;

    uint8_t             unk00[0x48];
    FUN_140391920_Data* data;  // 0x48
    uint32_t            high;  // 0x50
    uint16_t            low;   // 0x54
    uint8_t             unk56[7];
    bool                linked; // 0x5d
};

uint32_t FUN_140391920_Object::FUN_140391920() const
{
    if (linked)
        return data ? data->id : 0;
    return (high << 16) | low;
}
}   // namespace f4m_140391920

// @f4 0x140391950
namespace f4m_140391950 {
// Reasoned: moves the state from 0 to 6; true when it was 0.
struct FUN_140391950_Task
{
    bool FUN_140391950();

    uint8_t       unk00[0x58];
    volatile long state; // 0x58
};

bool FUN_140391950_Task::FUN_140391950()
{
    return _InterlockedCompareExchange(&state, 6, 0) == 0;
}
}   // namespace f4m_140391950

// @f4 0x140391970
namespace f4m_140391970 {
// Reasoned: moves the state from 2 to 3; true when the state was 2 or 3.
struct FUN_140391970_Task
{
    bool FUN_140391970();

    uint8_t       unk00[0x58];
    volatile long state; // 0x58
};

bool FUN_140391970_Task::FUN_140391970()
{
    uint32_t previous = _InterlockedCompareExchange(&state, 3, 2);
    return previous - 2 <= 1;
}
}   // namespace f4m_140391970

// @f4 0x140391990
namespace f4m_140391990 {
extern "C" {
    extern void* DAT_145fff088;
    extern void FUN_141ca35a0(void* rcx, void* rdx, uint32_t r8);
}

struct FUN_140391990_Object
{
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void FUN_140391990(FUN_140391990_Object* rcx)
{
    void* rdx = rcx->unk68;

    if (rdx != nullptr)
    {
        void* rcx_param = DAT_145fff088;
        FUN_141ca35a0(rcx_param, rdx, 0);
    }
}
}   // namespace f4m_140391990

// @f4 0x1403919b0
namespace f4m_1403919b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1436e92f4;
void FUN_141b0f450(void *manager, int *state) throw();
struct LockWord { volatile uint64_t word; };
LockWord *FUN_141b10910(void *self) throw();

class MemoryManager {
public:
  void *Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct Entry {
  char data[0x10];
  Entry *next;
};

struct Table {
  char lock[0x14];
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t mask;
  void *sentinel;
  char pad[0x8];
  Entry *entries;
  Table *FUN_1403919b0();
};

Table *Table::FUN_1403919b0() {
  LockWord *r = FUN_141b10910(this);
  uint32_t n = 1;
  (void)r->word;
  uint32_t c = 31;
  do {
    if (c-- == 0)
      break;
    n += n;
  } while (n < 32);
  capacity = n;
  freeCount = n;
  sentinel = &DAT_1436e92f4;
  mask = n;
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  entries = (Entry *)((MemoryManager *)&DAT_1438cc980)->Allocate((size_t)n * 24, 0, false);
  if (entries && capacity) {
    Entry *e = entries;
    uint32_t c = capacity;
    do {
      e->next = 0;
      ++e;
      --c;
    } while (c);
  }
  return this;
}
}   // namespace f4m_1403919b0

// @f4 0x140391a60
namespace f4m_140391a60 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void FUN_140393240();
void FUN_140394a80(void*);

void FUN_140391a60(Object* apThis)
{
	FUN_140393240();
	FUN_140394a80(&apThis->k10);
}
}   // namespace f4m_140391a60

// @f4 0x140391a90
namespace f4m_140391a90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_1459d66b0;

void* FUN_1403919b0(void*);
void* FUN_141b0efd0(void*, uint32_t, int, int);
void FUN_141b0f450(void*, void*);

void FUN_140391a90()
{
    if (DAT_1459d66b0 == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result = FUN_141b0efd0(DAT_1438cc980, 56, 0, 0);
        if (result != 0) {
            DAT_1459d66b0 = FUN_1403919b0(result);
            return;
        }
        DAT_1459d66b0 = 0;
    }
}
}   // namespace f4m_140391a90

// @f4 0x140391b00
namespace f4m_140391b00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Singleton manager with a container at 0x10.
struct ManagerSingleton
{
    uint8_t headerData[0x10];
    uint8_t container[0x30];  // 0x10
};

extern ManagerSingleton* DAT_1459d66b0;

void FUN_140393240(ManagerSingleton* manager);
void FUN_140394a80(void* container);

// Destroys the singleton instance, if any, and clears the pointer.
void FUN_140391b00()
{
    ManagerSingleton* manager = DAT_1459d66b0;
    if (manager)
    {
        FUN_140393240(manager);
        FUN_140394a80(manager->container);
        GameHeapFree(manager);
        DAT_1459d66b0 = 0;
    }
}
}   // namespace f4m_140391b00

// @f4 0x140391b70
namespace f4m_140391b70 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void FUN_141b10930(void* lock);
extern "C" void FUN_141b10bf0(void* lock);

struct QueuedCellEntry {
    uint32_t key;
    uint8_t pad04[0xc];
    QueuedCellEntry* next;
};

struct QueuedCellMap {
    uint8_t pad0[0xc];
    uint32_t capacity;
    uint8_t pad10[0x8];
    QueuedCellEntry* sentinel;
    uint8_t pad20[0x8];
    QueuedCellEntry* entries;

    QueuedCellEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        QueuedCellEntry* result = 0;
        if (entries) {
            QueuedCellEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

struct ExteriorCellLoader {
    uint8_t MapLock[8];
    QueuedCellMap QueuedCellMap;
    uint8_t pad38[0x18];

    bool CellIsQueued(short aiCellX, short aiCellY) const;
};

// src: PC_PDB_2019 0x140391b70
bool ExteriorCellLoader::CellIsQueued(short aiCellX, short aiCellY) const
{
    ExteriorCellLoader* loader = (ExteriorCellLoader*)this;
    uint32_t key = ((uint32_t)(int32_t)aiCellX << 0x10) | (uint32_t)(uint16_t)aiCellY;
    FUN_141b10930(loader);
    QueuedCellEntry* entry = loader->QueuedCellMap.find(key);
    bool result = entry != 0;
    if (loader)
        FUN_141b10bf0(loader);
    return result;
}
}   // namespace f4m_140391b70
