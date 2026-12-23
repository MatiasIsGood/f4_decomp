// src/f4staging/f4blk_140cb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x140cbd090
namespace f4m_140cbd090 {
extern "C" float FUN_140fe3ab0(void* self);
extern "C" void FUN_140ebd2f0(void* self, float value);
extern "C" void* DAT_1458e2a30;
extern "C" void* DAT_145aa4388;
extern "C" float DAT_145b5b6d0;

extern "C" void FUN_140cbd090()
{
    void* a = DAT_1458e2a30;
    void* b = DAT_145aa4388;
    float scale = DAT_145b5b6d0;
    float v = FUN_140fe3ab0(a) * scale;
    FUN_140ebd2f0(b, v);
}
}   // namespace f4m_140cbd090

// @f4 0x140cbd0e0
namespace f4m_140cbd0e0 {
extern void* DAT_145aa4388;
void FUN_140ebdf00(void*);

void FUN_140cbd0e0()
{
    FUN_140ebdf00(DAT_145aa4388);
}
}   // namespace f4m_140cbd0e0

// @f4 0x140cbd100
namespace f4m_140cbd100 {
// addr: 0x140cbd100
// src: PC_PDB_2019 0x140cbd100
// src: public symbol name, PC_PDB_2019 0x140cbd100

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* h, unsigned long ms, int alertable);

// BSJobs::JobList
struct JobList_140cbd100 {
    uint8_t pad00[8];
    void* hEvent;
    void (**pCallback)(void*);
    // GetNumPendingJobsInList
    unsigned int FUN_141b504e0() const;
    // Submit
    void FUN_141b50500(JobList_140cbd100* apList, bool abFlag);
};

extern JobList_140cbd100** DAT_145a6bd40;
extern uint32_t DAT_145a6bd50;

struct ServingThread_140cbd100 {
    uint8_t pad[0x6d];
    bool bProcessing;
    void FUN_140cbd100(uint32_t auiJobIndex);
};

void ServingThread_140cbd100::FUN_140cbd100(uint32_t auiJobIndex) {
    bProcessing = true;
    if (auiJobIndex < DAT_145a6bd50) {
        if (DAT_145a6bd40[auiJobIndex]->FUN_141b504e0()) {
            JobList_140cbd100* pList = DAT_145a6bd40[auiJobIndex];
            pList->FUN_141b50500(0, false);
            WaitForSingleObjectEx(pList->hEvent, 0xFFFFFFFF, 0);
            if (pList->pCallback) (*pList->pCallback)(0);
        }
        bProcessing = false;
    } else {
        bProcessing = false;
    }
}
}   // namespace f4m_140cbd100

// @f4 0x140cbd2b0
namespace f4m_140cbd2b0 {
struct FUN_140cbd2b0_Object;
extern FUN_140cbd2b0_Object* DAT_145a57a20; // a global singleton
void FUN_1407d3300(FUN_140cbd2b0_Object* object);

// Reasoned: calls FUN_1407d3300 on the singleton when it exists.
void FUN_140cbd2b0()
{
    if (DAT_145a57a20)
        FUN_1407d3300(DAT_145a57a20);
}
}   // namespace f4m_140cbd2b0

// @f4 0x140cbd2d0
namespace f4m_140cbd2d0 {
void FUN_140d69ba0(float value);

void FUN_140cbd2d0()
{
    FUN_140d69ba0(0.0f);
}
}   // namespace f4m_140cbd2d0

// @f4 0x140cbd2e0
namespace f4m_140cbd2e0 {
extern unsigned char DAT_1458d08b3;
extern void* DAT_1458d0898;
extern void* DAT_1458d0ad8;
extern void* DAT_1459d9dd0;
extern void* DAT_145a5fa60;
extern void* DAT_145a67210;
void FUN_1409fd170();
void FUN_140c20420(void*);
void FUN_141b2d300(void*, void*);
void FUN_141b63170(int);
void FUN_142042430(void*);
void FUN_142043530(void*);

void FUN_140cbd2e0()
{
    if (DAT_1458d08b3 == 0)
    {
        FUN_141b2d300(DAT_145a5fa60, DAT_1458d0ad8);
        FUN_141b2d300(DAT_145a5fa60, DAT_145a67210);
        FUN_141b2d300(DAT_145a5fa60, DAT_1458d0898);
        FUN_140c20420(DAT_1459d9dd0);
        FUN_1409fd170();
        FUN_142042430(DAT_1458d0898);
        FUN_142043530(DAT_1458d0898);
    }
    FUN_141b63170(1);
}
}   // namespace f4m_140cbd2e0

// @f4 0x140cbd370
namespace f4m_140cbd370 {
extern void* DAT_1459d9dc8;
void FUN_141084610(void*, int);

void FUN_140cbd370()
{
    FUN_141084610(DAT_1459d9dc8, 0);
}
}   // namespace f4m_140cbd370

// @f4 0x140cbd390
namespace f4m_140cbd390 {
extern void* DAT_1459d75c0;
void FUN_140f8e750(void*);

void FUN_140cbd390()
{
    FUN_140f8e750(DAT_1459d75c0);
}
}   // namespace f4m_140cbd390

// @f4 0x140cbd3b0
namespace f4m_140cbd3b0 {
extern void* DAT_1458d4bf0;
void FUN_1401ca070(void*);

void FUN_140cbd3b0()
{
    FUN_1401ca070(DAT_1458d4bf0);
}
}   // namespace f4m_140cbd3b0

// @f4 0x140cbd3d0
namespace f4m_140cbd3d0 {
void FUN_1400c6ba0();

void FUN_140cbd3d0(void)
{
    FUN_1400c6ba0();
    return;
}
}   // namespace f4m_140cbd3d0

// @f4 0x140cbd3e0
namespace f4m_140cbd3e0 {
extern void* DAT_145a6bd90;
void FUN_140fbadc0(void*);

void FUN_140cbd3e0()
{
    FUN_140fbadc0(DAT_145a6bd90);
}
}   // namespace f4m_140cbd3e0

// @f4 0x140cbd400
namespace f4m_140cbd400 {
struct FUN_140cbd400_Manager;
struct FUN_140cbd400_Entry;
extern FUN_140cbd400_Manager* DAT_145a6ab60;
extern FUN_140cbd400_Entry** DAT_145a6bd40;
extern uint32_t DAT_145a6bcd0;
void FUN_140c77900(FUN_140cbd400_Manager* manager, float time, FUN_140cbd400_Entry* entry);

// Reasoned: applies the current entry immediately.
void FUN_140cbd400()
{
    FUN_140c77900(DAT_145a6ab60, 0.0f, DAT_145a6bd40[DAT_145a6bcd0]);
}
}   // namespace f4m_140cbd400

// @f4 0x140cbd430
namespace f4m_140cbd430 {
extern void* DAT_145aa4278;
void FUN_140d398c0(void*);

void FUN_140cbd430()
{
    FUN_140d398c0(DAT_145aa4278);
}
}   // namespace f4m_140cbd430

// @f4 0x140cbd450
namespace f4m_140cbd450 {
struct SnapshotPoint3 {
  float x;
  float y;
  float z;
};
struct ReferencePositionSnapshot {
  SnapshotPoint3 position;
  SnapshotPoint3 rotation;
  uint32_t state;
  void *parent;
  void *context;
};
static_assert(sizeof(ReferencePositionSnapshot) == 0x30,
              "reference snapshot layout");
extern void *DAT_145aa4388;
extern void *FUN_1400f08f0();
extern void FUN_140d54180(void *manager, bool enabled);
extern bool FUN_1401ef270();
extern void FUN_1401f8830(ReferencePositionSnapshot *snapshot, void *reference);
extern void FUN_1401ef4e0(ReferencePositionSnapshot *snapshot);
extern void FUN_141b63170(uint32_t operation);
extern void FUN_1401eef60();
// src: reasoned — applies a reference-position snapshot when the active mode
// permits it.
void ApplyCurrentReferenceSnapshot() {
  FUN_140d54180(FUN_1400f08f0(), true);
  if (FUN_1401ef270()) {
    ReferencePositionSnapshot snapshot;
    FUN_1401f8830(&snapshot, DAT_145aa4388);
    FUN_1401ef4e0(&snapshot);
    FUN_141b63170(3);
  } else {
    FUN_1401eef60();
  }
}
}   // namespace f4m_140cbd450

// @f4 0x140cbd4b0
namespace f4m_140cbd4b0 {
char* FUN_1403b49a0(char*);
void FUN_141dbd030(char*);
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbd4b0()
{
    char* value1 = DAT_145aa4388;
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB8));
    if (value2 != 0) {
        char* result3 = FUN_1403b49a0(value2);
        if (result3 != 0) {
            FUN_141dbd030(result3);
        }
        return;
    }
}
}   // namespace f4m_140cbd4b0

// @f4 0x140cbd4f0
namespace f4m_140cbd4f0 {
// The four-field block passed to the two exchange routines.  src: reasoned name
struct Params {
    float a;      // +0x00
    float b;      // +0x04
    void* p1;     // +0x08
    void* p2;     // +0x10
};

extern "C" float DAT_145aa4260;
extern "C" float DAT_1458d08b4;
extern "C" void** DAT_145a6bd40;
extern "C" uint32_t DAT_145a6bcd8;
extern "C" uint32_t DAT_145a6bcd0;
extern "C" void* DAT_1458d32f0;
extern "C" void* DAT_145aa4288;

extern "C" void FUN_140cbd2e0();
extern "C" void FUN_140cbd4b0();
extern "C" char DAT_142d35498[];

extern "C" void FUN_141b503d0(void* entry, void* callback, int32_t zero, void* data);
extern "C" void FUN_140fc9330(void* owner, Params* params);
extern "C" void FUN_1400f8e70(void* owner, Params* params);
extern "C" void FUN_141b63170(int32_t eventId);

// Fills the exchange parameters from the global table and runs the handlers.
// src: reasoned name
void FUN_140cbd4f0(void)
{
    Params params = { DAT_145aa4260, DAT_1458d08b4 };

    void** table = DAT_145a6bd40;
    params.p1 = table[DAT_145a6bcd8];
    params.p2 = table[DAT_145a6bcd0];

    FUN_141b503d0(params.p1, &FUN_140cbd2e0, 0, DAT_142d35498);
    FUN_141b503d0(params.p2, &FUN_140cbd4b0, 0, 0);

    FUN_140fc9330(DAT_1458d32f0, &params);
    FUN_1400f8e70(DAT_145aa4288, &params);
    FUN_141b63170(2);
}
}   // namespace f4m_140cbd4f0

// @f4 0x140cbd5b0
namespace f4m_140cbd5b0 {
extern void* DAT_145aa4278;
void FUN_140d3a090(void*);

void FUN_140cbd5b0()
{
    FUN_140d3a090(DAT_145aa4278);
}
}   // namespace f4m_140cbd5b0

// @f4 0x140cbd5d0
namespace f4m_140cbd5d0 {
extern void* DAT_1458d4660;
extern void* DAT_1458d4bd0;

void FUN_1402adde0(void*);
void FUN_1402adc00(void*);
void FUN_140181900(void*);

struct DismembermentManager {
    uint8_t pad0[0x82c0];
    volatile uint64_t field82c0; // +0x82c0
    uint8_t pad1[0x78];
    volatile uint64_t field8340; // +0x8340
};

void FUN_140cbd5d0()
{
    if (DAT_1458d4bd0 != 0) {
        FUN_1402adde0(DAT_1458d4bd0);
        FUN_1402adc00(DAT_1458d4bd0);
        if (DAT_1458d4660 != 0) {
            std::atomic_signal_fence(std::memory_order_seq_cst);
            DismembermentManager* mgr = (DismembermentManager*)DAT_1458d4bd0;
            uint64_t a = mgr->field8340;
            uint64_t b = mgr->field82c0;
            if (a == b) {
                return FUN_140181900(DAT_1458d4660);
            }
        }
    }
}
}   // namespace f4m_140cbd5d0

// @f4 0x140cbd640
namespace f4m_140cbd640 {
void FUN_141b63170(int reason);

void FUN_140cbd640()
{
	FUN_141b63170(0);
}
}   // namespace f4m_140cbd640

// @f4 0x140cbd650
namespace f4m_140cbd650 {
extern void* DAT_1459d7600;
void FUN_140807ba0(void*);

void FUN_140cbd650()
{
    FUN_140807ba0(DAT_1459d7600);
}
}   // namespace f4m_140cbd650

// @f4 0x140cbd670
namespace f4m_140cbd670 {
extern void* DAT_145aa4278;
void FUN_140d3a0a0(void*);

void FUN_140cbd670()
{
    FUN_140d3a0a0(DAT_145aa4278);
}
}   // namespace f4m_140cbd670

// @f4 0x140cbd690
namespace f4m_140cbd690 {
extern void* DAT_145aa4278;
void FUN_140d39d50(void*);

void FUN_140cbd690()
{
    FUN_140d39d50(DAT_145aa4278);
}
}   // namespace f4m_140cbd690

// @f4 0x140cbd6b0
namespace f4m_140cbd6b0 {
extern void* DAT_145aa4278;
void FUN_140d39e40(void*);

void FUN_140cbd6b0()
{
    FUN_140d39e40(DAT_145aa4278);
}
}   // namespace f4m_140cbd6b0

// @f4 0x140cbd6d0
namespace f4m_140cbd6d0 {
extern void* DAT_145a59110;
extern void* DAT_145ad4930;
void FUN_140835460(void*);
void FUN_140f5fba0(void*);

void FUN_140cbd6d0()
{
    FUN_140f5fba0(DAT_145ad4930);
    FUN_140835460(DAT_145a59110);
}
}   // namespace f4m_140cbd6d0

// @f4 0x140cbd700
namespace f4m_140cbd700 {
void FUN_14013c3d0();

void FUN_140cbd700(void)
{
    FUN_14013c3d0();
    return;
}
}   // namespace f4m_140cbd700

// @f4 0x140cbd710
namespace f4m_140cbd710 {
struct Manager;
extern Manager* DAT_145aa4388;

bool FUN_1401ef270() throw();
void FUN_140efd420(Manager* manager, float value, uint32_t flags) throw();
void FUN_140efd1b0(Manager* manager) throw();
void FUN_140eb3980(Manager* manager) throw();

struct Scratch {
    Scratch(Manager* manager) throw();
    ~Scratch() throw();
    uint64_t state[5];
};

void FUN_1401f8830(Scratch* scratch, Manager* manager) throw();
void FUN_1401f2c20(Scratch* scratch) throw();

Scratch::Scratch(Manager* manager) throw()
{
    FUN_1401f8830(this, manager);
}

Scratch::~Scratch() throw()
{
    FUN_1401f2c20(this);
}

void FUN_140cbd710()
{
    if (FUN_1401ef270()) {
        {
            Scratch scratch(DAT_145aa4388);
        }
    } else {
        FUN_140efd420(DAT_145aa4388, 0.0f, 0);
        FUN_140efd1b0(DAT_145aa4388);
    }
    FUN_140eb3980(DAT_145aa4388);
}
}   // namespace f4m_140cbd710

// @f4 0x140cbd780
namespace f4m_140cbd780 {
extern "C" {
    extern uint32_t DAT_145a6bcdc;
    extern void* DAT_145a6bd40;
    extern void* DAT_1458d0778;
}

extern "C" void FUN_1407f8de0(void* rcx, void* rdx);

void FUN_140cbd780() {
    uint32_t index = DAT_145a6bcdc;
    void** array = (void**)DAT_145a6bd40;
    void* rcx = DAT_1458d0778;
    void* rdx = array[index];

    FUN_1407f8de0(rcx, rdx);
}
}   // namespace f4m_140cbd780

// @f4 0x140cbd7b0
namespace f4m_140cbd7b0 {
extern void* DAT_145a6bda8;
void FUN_142530d80(void*);

void FUN_140cbd7b0()
{
    FUN_142530d80(DAT_145a6bda8);
}
}   // namespace f4m_140cbd7b0

// @f4 0x140cbd7d0
namespace f4m_140cbd7d0 {
extern "C" {
    extern uint32_t DAT_145a6bce0;
    extern void* DAT_145a6bd40;
    extern void* DAT_1458cee98;
}

extern "C" void FUN_140f0c580(void* rcx, void* rdx);

void FUN_140cbd7d0() {
    uint32_t index = DAT_145a6bce0;
    void** array = (void**)DAT_145a6bd40;
    void* rcx = DAT_1458cee98;
    void* rdx = array[index];

    FUN_140f0c580(rcx, rdx);
}
}   // namespace f4m_140cbd7d0

// @f4 0x140cbd800
namespace f4m_140cbd800 {
void FUN_141b63210(uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbd800()
{
    uint32_t value1 = 2 - 1;
    FUN_141b63210(value1, 2);
}
}   // namespace f4m_140cbd800

// @f4 0x140cbd820
namespace f4m_140cbd820 {
void FUN_141d6c840();

void FUN_140cbd820(void)
{
    FUN_141d6c840();
    return;
}
}   // namespace f4m_140cbd820

// @f4 0x140cbd830
namespace f4m_140cbd830 {
extern void* DAT_145aa4278;
void FUN_140d397e0(void*);
void FUN_140d39c60(void*);

void FUN_140cbd830()
{
    FUN_140d39c60(DAT_145aa4278);
    FUN_140d397e0(DAT_145aa4278);
}
}   // namespace f4m_140cbd830

// @f4 0x140cbd860
namespace f4m_140cbd860 {
extern void* DAT_1458d3308;
extern uint32_t DAT_145a6bcdc;
extern void** DAT_145a6bd40;

struct SharedObject_140cbd860
{
    void** vtable;
    long refCount;
};

struct Manager_140cbd860
{
    uint64_t unk00[22];
    SharedObject_140cbd860* shared;
};

extern "C" void FUN_141372150(void* manager, float unused);

void FUN_140cbd860()
{
    void* manager = DAT_1458d3308;
    FUN_141372150(manager, 0.0f);

    void* selected = DAT_145a6bd40[DAT_145a6bcdc];
    (void)selected;

    Manager_140cbd860* mgr = (Manager_140cbd860*)DAT_1458d3308;
    SharedObject_140cbd860* object = nullptr;
    SharedObject_140cbd860* current = mgr->shared;
    if (current != nullptr) {
        object = current;
        _InterlockedIncrement(&object->refCount);
    }

    void** vtable = object->vtable;
    ((void(*)(SharedObject_140cbd860*, void*))vtable[0x88 / 8])(object, selected);

    if (_InterlockedDecrement(&object->refCount) == 0)
        ((void(*)(SharedObject_140cbd860*, int))object->vtable[0])(object, 1);
}
}   // namespace f4m_140cbd860

// @f4 0x140cbd8e0
namespace f4m_140cbd8e0 {
void FUN_1413723e0(char*, float);
extern char* DAT_1458d3308;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbd8e0()
{
    char* value1 = DAT_1458d3308;
    FUN_1413723e0(value1, 0.0f);
}
}   // namespace f4m_140cbd8e0

// @f4 0x140cbd900
namespace f4m_140cbd900 {
extern void* DAT_1458d3308;
void FUN_1413724f0(void*, float);

void FUN_140cbd900()
{
    FUN_1413724f0(DAT_1458d3308, 0.5f);
}
}   // namespace f4m_140cbd900

// @f4 0x140cbd920
namespace f4m_140cbd920 {
extern "C" void FUN_1413724f0(void* self, float value);
extern "C" void* DAT_1458d3308;
extern "C" float DAT_142c4b1a0;
extern "C" uint32_t DAT_145a6bcd0;
extern "C" void** DAT_145a6bd40;

struct RefCounted_140cbd920 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140cbd920()
{
    FUN_1413724f0(DAT_1458d3308, DAT_142c4b1a0);
    void* rax = DAT_1458d3308;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xb0);
    void* rbx = nullptr;
    if (rcx != nullptr) {
        rbx = rcx;
        _InterlockedIncrement(&reinterpret_cast<RefCounted_140cbd920*>(rcx)->refCount);
    }
    uint32_t eax = DAT_145a6bcd0;
    void** rdx = DAT_145a6bd40;
    void** r8 = *reinterpret_cast<void***>(rbx);
    rdx = reinterpret_cast<void**>(rdx[eax]);
    reinterpret_cast<void(*)(void*, void**)>(r8[0x11])(rbx, rdx);
    if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140cbd920*>(rbx)->refCount) == 0) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rbx, 1);
    }
}
}   // namespace f4m_140cbd920

// @f4 0x140cbd9a0
namespace f4m_140cbd9a0 {
struct InventoryLookup;

struct InventoryDisplay
{
    InventoryLookup& Lookup()
    {
        return *reinterpret_cast<InventoryLookup*>(reinterpret_cast<uint8_t*>(this) + 0x358);
    }
};

extern InventoryDisplay* DAT_1458d0af0;
void FUN_140c0c3d0(InventoryLookup* lookup, bool clearEntries);

void FUN_140cbd9a0()
{
    FUN_140c0c3d0(&DAT_1458d0af0->Lookup(), true);
}
}   // namespace f4m_140cbd9a0

// @f4 0x140cbd9c0
namespace f4m_140cbd9c0 {
extern void* DAT_1458cee98;
void FUN_140f0d000(void*);

void FUN_140cbd9c0()
{
    FUN_140f0d000(DAT_1458cee98);
}
}   // namespace f4m_140cbd9c0

// @f4 0x140cbd9e0
namespace f4m_140cbd9e0 {
extern void* DAT_145aa4278;
void FUN_140d39e00(void*);

void FUN_140cbd9e0()
{
    FUN_140d39e00(DAT_145aa4278);
}
}   // namespace f4m_140cbd9e0

// @f4 0x140cbda00
namespace f4m_140cbda00 {
extern "C" {
    extern uint8_t* DAT_145aa4278;
    extern uint32_t DAT_145aa4258;
    extern void* DAT_1458cee98;
    extern void FUN_140f04a80(void* rcx);
}

extern "C" void FUN_140cbda00(void)
{
    uint8_t* base = DAT_145aa4278;

    if (base[0x1d0] != 0)
    {
        return;
    }

    if (base[0x2a] != 0)
    {
        return;
    }

    if (DAT_145aa4258 != 0)
    {
        return;
    }

    void* arg = DAT_1458cee98;
    FUN_140f04a80(arg);
}
}   // namespace f4m_140cbda00

// @f4 0x140cbda40
namespace f4m_140cbda40 {
extern "C" {
    extern uint8_t* DAT_145aa4278;
    extern uint32_t DAT_145aa4258;
    extern void* DAT_1458cee98;
    extern void FUN_140f04af0(void* rcx);
}

extern "C" void FUN_140cbda40(void)
{
    uint8_t* base = DAT_145aa4278;

    if (base[0x1d0] != 0)
    {
        return;
    }

    if (base[0x2a] != 0)
    {
        return;
    }

    if (DAT_145aa4258 != 0)
    {
        return;
    }

    void* arg = DAT_1458cee98;
    FUN_140f04af0(arg);
}
}   // namespace f4m_140cbda40

// @f4 0x140cbda80
namespace f4m_140cbda80 {
extern void* DAT_1458cee98;
void FUN_140f04650(void*);

void FUN_140cbda80()
{
    FUN_140f04650(DAT_1458cee98);
}
}   // namespace f4m_140cbda80

// @f4 0x140cbdaa0
namespace f4m_140cbdaa0 {
extern "C" {
    extern uint8_t* DAT_145aa4278;
    extern uint32_t DAT_145aa4258;
    extern void* DAT_1458cee98;
    extern void FUN_140f04810(void* rcx);
}

extern "C" void FUN_140cbdaa0(void)
{
    uint8_t* base = DAT_145aa4278;

    if (base[0x1d0] != 0)
    {
        return;
    }

    if (base[0x2a] != 0)
    {
        return;
    }

    if (DAT_145aa4258 != 0)
    {
        return;
    }

    void* arg = DAT_1458cee98;
    FUN_140f04810(arg);
}
}   // namespace f4m_140cbdaa0

// @f4 0x140cbdae0
namespace f4m_140cbdae0 {
void FUN_140d39910(char*);
void FUN_141b63210(uint32_t, uint32_t);
extern char* DAT_145aa4278;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbdae0()
{
    char* value1 = DAT_145aa4278;
    FUN_140d39910(value1);
    uint32_t value3 = 3 - 2;
    FUN_141b63210(value3, 3);
}
}   // namespace f4m_140cbdae0

// @f4 0x140cbdb10
namespace f4m_140cbdb10 {
// src: reasoned name

void FUN_140d24480();
void* FUN_141ba5950();

void* FUN_140cbdb10()
{
    FUN_140d24480();
    return FUN_141ba5950();
}
}   // namespace f4m_140cbdb10

// @f4 0x140cbdb30
namespace f4m_140cbdb30 {
void FUN_140757d30(char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char* DAT_1458d0af8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbdb30()
{
    char* value1 = DAT_1458d0af8;
    uint32_t value2 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4B;
    FUN_140757d30(value1);
    DAT_146a8c9c0 = value2;
}
}   // namespace f4m_140cbdb30

// @f4 0x140cbdb80
namespace f4m_140cbdb80 {
void FUN_1424d7cf0(char*);
void FUN_140757d30(char*);
void FUN_140d399c0(char*, char*);
void FUN_142531fc0(char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char* DAT_1458d0af8;
extern char* DAT_1458e0ae8;
extern char* DAT_145a6bd30;
extern char* DAT_145a6bdb0;
extern char* DAT_145aa4278;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbdb80()
{
    char* value1 = DAT_1458e0ae8;
    FUN_1424d7cf0(value1);
    char* value3 = DAT_1458d0af8;
    uint32_t value4 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4B;
    FUN_140757d30(value3);
    char* value6 = DAT_145a6bd30;
    char* value7 = DAT_145aa4278;
    DAT_146a8c9c0 = value4;
    FUN_140d399c0(value7, value6);
    uint32_t value9 = DAT_146a8c9c0;
    char* value10 = DAT_145a6bdb0;
    DAT_146a8c9c0 = 0x4C;
    FUN_142531fc0(value10);
    DAT_146a8c9c0 = value9;
}
}   // namespace f4m_140cbdb80

// @f4 0x140cbdc10
namespace f4m_140cbdc10 {
// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// The scrap array that is refreshed.  src: reasoned name
extern "C" void* DAT_145a6bd98;
extern "C" void FUN_140f24e20(void* array);

// Refreshes the scrap array with the thread marked busy.  src: reasoned name
void RefreshScrapArray()
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4c;
    FUN_140f24e20(DAT_145a6bd98);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_140cbdc10

// @f4 0x140cbdc60
namespace f4m_140cbdc60 {
void FUN_142114b50(bool flag);

// Wrapper that invokes FUN_142114b50 with the flag cleared.
void FUN_140cbdc60()
{
    FUN_142114b50(false);
}
}   // namespace f4m_140cbdc60

// @f4 0x140cbdc70
namespace f4m_140cbdc70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct Singleton_140cbdc70 {
	virtual void v0();
	virtual void v1();
	virtual void v2();
};
extern Singleton_140cbdc70* DAT_1458d0790;

struct __declspec(align(128)) Context_140cbdc70 {
	char data[0x80];
};

void FUN_141b0f450(void* manager, int* state);
void FUN_141b19570(Context_140cbdc70* ctx) throw();
void FUN_141b0e1e0(void* manager, Context_140cbdc70* ctx);
void FUN_141b195c0(Context_140cbdc70* ctx) throw();

void FUN_140cbdc70()
{
	Context_140cbdc70 ctx;
	FUN_141b19570(&ctx);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0e1e0(&DAT_1438cc980, &ctx);
	DAT_1458d0790->v2();
	FUN_141b195c0(&ctx);
}
}   // namespace f4m_140cbdc70

// @f4 0x140cbdce0
namespace f4m_140cbdce0 {
extern char* DAT_145a077c8;
extern char* DAT_145a1cc18;
extern char* DAT_145a40070;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cbdce0()
{
    char* value1 = DAT_145a077c8;
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[2](value1);
    char* value4 = DAT_145a1cc18;
    char* value5 = *reinterpret_cast<char**>(value4);
    (*reinterpret_cast<void (***)(char*)>(value4))[2](value4);
    char* value7 = DAT_145a40070;
    char* value8 = *reinterpret_cast<char**>(value7);
    (*reinterpret_cast<void (***)(char*)>(value7))[2](value7);
}
}   // namespace f4m_140cbdce0

// @f4 0x140cbdd20
namespace f4m_140cbdd20 {
extern char* DAT_145975e20;
extern char* DAT_145a545b8;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cbdd20()
{
    char* value1 = DAT_145a545b8;
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[2](value1);
    char* value4 = DAT_145975e20;
    char* value5 = *reinterpret_cast<char**>(value4);
    (*reinterpret_cast<void (***)(char*)>(value4))[2](value4);
}
}   // namespace f4m_140cbdd20

// @f4 0x140cbdd50
namespace f4m_140cbdd50 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b19570(__int64);
void FUN_141b0f450(__int64, __int64);
void FUN_141b0e1e0(__int64, __int64);
void FUN_14066c770(int);
void FUN_141b195c0(__int64);

// src: PDB 1.10.155 — JobListManager::MemCleanup_FaceGen
void FUN_140cbdd50()
{
    // CompactingStore::BatchDeallocateOperation op;
    __declspec(align(128)) char op[0x80];
    FUN_141b19570((__int64)op);
    if (DAT_1438cce00 != 2u)
        FUN_141b0f450((__int64)(char*)DAT_1438cc980, (__int64)&DAT_1438cce00);
    FUN_141b0e1e0((__int64)DAT_1438cc980, (__int64)op);
    FUN_14066c770(0);
    FUN_141b195c0((__int64)op);
}
}   // namespace f4m_140cbdd50

// @f4 0x140cbddc0
namespace f4m_140cbddc0 {
void FUN_1400e5580(char*, uint32_t);
extern char* DAT_1458cee90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cbddc0()
{
    char* value1 = DAT_1458cee90;
    if (value1 != 0) {
        FUN_1400e5580(value1, 0);
    }
}
}   // namespace f4m_140cbddc0

// @f4 0x140cbdde0
namespace f4m_140cbdde0 {
void FUN_141c97840(int mode);

void FUN_140cbdde0()
{
	FUN_141c97840(0);
}
}   // namespace f4m_140cbdde0

// @f4 0x140cbddf0
namespace f4m_140cbddf0 {
extern "C" void FUN_141b19570(void* self);
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void FUN_141b0e1e0(void* self, void* arg);
extern "C" void FUN_1414a6f00(int arg);
extern "C" void FUN_141b195c0(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_140cbddf0()
{
    __declspec(align(128)) uint8_t buffer[0x80];
    void* p = buffer;
    FUN_141b19570(p);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0e1e0(&DAT_1438cc980, p);
    FUN_1414a6f00(0);
    FUN_141b195c0(p);
}
}   // namespace f4m_140cbddf0

// @f4 0x140cbde60
namespace f4m_140cbde60 {
// The wrapper carrying the base pointer.  src: reasoned name
struct BaseRef {
    void* m_pBase;   // +0x00
};

// The global manager object.  src: data in the executable
extern "C" void* DAT_1458cf070;

// Runs the operation on the manager's sub-object.  src: traced callee
extern "C" void FUN_140cbf270(void* pTarget, BaseRef* pRef);

// Runs the operation with the manager's base pointer.  src: reasoned name
void FUN_140cbde60(void* unused)
{
    (void)unused;

    char* pBase = (char*)DAT_1458cf070 + 0x100;

    BaseRef ref;
    ref.m_pBase = pBase;

    FUN_140cbf270(pBase + 0x100600, &ref);
}
}   // namespace f4m_140cbde60

// @f4 0x140cbdea0
namespace f4m_140cbdea0 {
void FUN_140d245a0();

void FUN_140cbdea0(void)
{
    FUN_140d245a0();
    return;
}
}   // namespace f4m_140cbdea0

// @f4 0x140cbdeb0
namespace f4m_140cbdeb0 {
// src: reasoned name

void FUN_1404e5190();
void* FUN_1404e1630();

void* FUN_140cbdeb0()
{
    FUN_1404e5190();
    return FUN_1404e1630();
}
}   // namespace f4m_140cbdeb0

// @f4 0x140cbded0
namespace f4m_140cbded0 {
extern void* DAT_145aa4278;
void FUN_140d38af0(void*);

void FUN_140cbded0()
{
    FUN_140d38af0(DAT_145aa4278);
}
}   // namespace f4m_140cbded0

// @f4 0x140cbdef0
namespace f4m_140cbdef0 {
extern void* DAT_145aa4278;
extern void* DAT_145aa4288;
void FUN_1400f8cd0(void*);
void FUN_140d3b4e0(void*);

void FUN_140cbdef0()
{
    FUN_1400f8cd0(DAT_145aa4288);
    FUN_140d3b4e0(DAT_145aa4278);
}
}   // namespace f4m_140cbdef0

// @f4 0x140cbdf20
namespace f4m_140cbdf20 {
extern void* DAT_145a62f40;
void FUN_140a51200(void*);

void FUN_140cbdf20()
{
    FUN_140a51200(DAT_145a62f40);
}
}   // namespace f4m_140cbdf20

// @f4 0x140cbdf40
namespace f4m_140cbdf40 {
void FUN_141b63170();

void FUN_140cbdf40(void)
{
    FUN_141b63170();
    return;
}
}   // namespace f4m_140cbdf40

// @f4 0x140cbdf50
namespace f4m_140cbdf50 {
uint64_t FUN_140408580(uint64_t);

extern uint64_t DAT_145aa4388;

bool FUN_140cbdf50(uint64_t arg1)
{
    bool result;
    if (!(arg1 == 0)) {
        const uint32_t value121 = *reinterpret_cast<const uint32_t*>(arg1 + 0x188);
        if (!(value121 == 0xffffffffu)) {
            const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x88);
            const uint64_t value351 = DAT_145aa4388;
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value231 + (static_cast<uint64_t>(value121) * 8));
            const uint64_t callResult461 = FUN_140408580(value421);
            result = value351 == callResult461;
        } else {
            result = static_cast<bool>(0);
        }
    } else {
        result = static_cast<bool>(0);
    }
    return result;
}
}   // namespace f4m_140cbdf50

// @f4 0x140cbdfa0
namespace f4m_140cbdfa0 {
extern void* DAT_145aa4388;

class NiAVObject;

class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
};

namespace BSClothUtils
{
    class BSTransformSet
    {
    public:
        unsigned char pad00[0x88];
        NiAVObject** BoneMap;
        unsigned char pad90[0xF8];
        unsigned int uiRootIdx;
    };
}

class JobListManager
{
public:
    static bool NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet);
};

// src: PC_PDB_2019 0x140cbdfa0
bool JobListManager::NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet)
{
    bool result = false;
    if (apTransformSet != nullptr)
    {
        unsigned int rootIdx = apTransformSet->uiRootIdx;
        if (rootIdx != 0xFFFFFFFF)
        {
            NiAVObject** boneMap = apTransformSet->BoneMap;
            void* globalRef = DAT_145aa4388;
            NiAVObject* bone = boneMap[rootIdx];
            void* foundRef = TESObjectREFR::FindReferenceFor3D(bone);
            result = (globalRef == foundRef);
        }
    }
    return !result;
}
}   // namespace f4m_140cbdfa0

// @f4 0x140cbdff0
namespace f4m_140cbdff0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct ThreadAllocContext {
    int32_t previous;
    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() {
        DAT_146a8c9c0 = previous;
    }
};

struct WindUpdateData {
    float directionX;
    float directionY;
    float directionZ;
    float speed;
    float turbulence;
    WindUpdateData() : directionX(0.0f), directionY(0.0f), directionZ(0.0f), speed(0.0f), turbulence(0.0f) {}
};

namespace BSClothUtils {
class BSTransformSet;
}

namespace BSJobs {
class JobListLocal;
class JobList {
public:
    JobListLocal* pJob;
    bool IsSubmitted() const;
};
}

class bhkWorld {
public:
    void SetGlobalWindActivated(bool abActivated);
    void UpdateGlobalWindValues(WindUpdateData const& arData);
    void InitializeClothJobs(uint32_t auiJobCount);
    void BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*));
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;
    TESObjectCELL* parentCell;
    bool GetInterior() const;
};

class Sky {
public:
    static Sky* GetInstance();
    void GetWindUpdateData(WindUpdateData& arData) const;
};

extern TESObjectREFR* DAT_145aa4388;
extern BSJobs::JobList* DAT_145a6bd38;
void FUN_141b50520(BSJobs::JobList* apJobList);
uint32_t FUN_141b50740();

namespace JobListManager {

bool NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet);

// src: PC_PDB_2019 0x140cbdff0
void BuildClothJobs(BSJobs::JobList* apJobList) {
    ThreadAllocContext allocContext;
    allocContext.Enter(0x3a);

    TESObjectCELL* pCell = DAT_145aa4388->parentCell;
    if (pCell) {
        bhkWorld* pWorld = pCell->GetHavokWorld();
        if (pWorld) {
            Sky* pSky = Sky::GetInstance();
            if (pSky) {
                if (!DAT_145aa4388->GetInterior()) {
                    pWorld->SetGlobalWindActivated(true);
                    WindUpdateData updateData;
                    pSky->GetWindUpdateData(updateData);
                    pWorld->UpdateGlobalWindValues(updateData);
                } else {
                    pWorld->SetGlobalWindActivated(false);
                }
            }
            if (DAT_145a6bd38->IsSubmitted()) {
                FUN_141b50520(DAT_145a6bd38);
            }
            pWorld->InitializeClothJobs(FUN_141b50740());
            pWorld->BuildClothJobsForStep(apJobList, &NonPlayerClothFilter);
        }
    }

    allocContext.Leave();
}

} // namespace JobListManager
}   // namespace f4m_140cbdff0
