// src/f4staging/f4blk_140200000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14020a3a0
namespace f4m_14020a3a0 {
// Enters workshop mode at a workbench: resets the workshop state, sets up the workshop input layer, stores the
// workbench handle, makes sure the workbench carries its workshop extra data, then notifies the workshop systems.

// Reference count shared by handle-addressable objects (vtable at +0, count at +8).
class BSHandleRefObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount; // 08
};

// The read/write lock guarding an extra data list.
struct BSReadWriteLock
{
    uint32_t writerThread; // 00
    uint32_t lockCount;    // 04
};

void FUN_141b10930(BSReadWriteLock* lock); // lock for read
void FUN_141b10bf0(BSReadWriteLock* lock); // unlock read
void FUN_141b109b0(BSReadWriteLock* lock); // lock for write
void FUN_141b10c00(BSReadWriteLock* lock); // unlock write

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : m_lock(lock) { FUN_141b10930(m_lock); }
    ~BSAutoReadLock()
    {
        if (m_lock)
            FUN_141b10bf0(m_lock);
    }

private:
    BSReadWriteLock* m_lock;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : m_lock(lock) { FUN_141b109b0(m_lock); }
    ~BSAutoWriteLock()
    {
        if (m_lock)
            FUN_141b10c00(m_lock);
    }

private:
    BSReadWriteLock* m_lock;
};

class BSExtraData;

struct BaseExtraList
{
    void* head;    // 00
    void* tail;    // 08
    void* presence; // 10
};

bool FUN_140080710(BaseExtraList* list, uint8_t type);
BSExtraData* FUN_140080410(BaseExtraList* list, BSExtraData* extra);

struct ExtraDataList
{
    void* vtable;           // 00
    BaseExtraList extra;    // 08
    BSReadWriteLock lock;   // 20
};

enum
{
    kExtraType_Workshop = 0xBF,
};

class TESForm
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D(uint32_t flag); // 68

    void* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
};

class ObjectRefHandle
{
public:
    ObjectRefHandle() : handle(0) {}

    uint32_t handle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle FUN_140411410();

    void* unk30;                // 30
    void* unk38;                // 38
    void* unk40;                // 40
    void* unk48;                // 48
    void* unk50;                // 50
    void* unk58;                // 58
    void* unk60;                // 60
    void* unk68;                // 68
    void* unk70;                // 70
    void* unk78;                // 78
    void* unk80;                // 80
    void* unk88;                // 88
    void* unk90;                // 90
    void* unk98;                // 98
    void* unkA0;                // A0
    void* unkA8;                // A8
    void* unkB0;                // B0
    void* unkB8;                // B8
    void* unkC0;                // C0
    void* unkC8;                // C8
    void* unkD0;                // D0
    void* unkD8;                // D8
    void* unkE0;                // E0
    void* unkE8;                // E8
    void* unkF0;                // F0
    void* unkF8;                // F8
    ExtraDataList* extraList;   // 100
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_object(0) {}
    NiPointer(T* object) : m_object(object)
    {
        if (m_object)
            m_object->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_object(other.m_object)
    {
        if (m_object)
            m_object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_object)
            m_object->DecRefCount();
    }

    T* operator->() const { return m_object; }
    operator T*() const { return m_object; }

private:
    T* m_object;
};

// A BSTArray of the workshop's: heap block, then the element count.
struct WorkshopArray
{
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

// The event sent when workshop mode starts or ends.
struct WorkshopModeEvent
{
    WorkshopModeEvent(TESObjectREFR* a_workshop, bool a_start) : workshop(a_workshop), start(a_start) {}

    NiPointer<TESObjectREFR> workshop; // 00
    bool start;                        // 08
};

// Sets a flag through a pointer for each item visited.
struct SetFlagFunctor
{
    explicit SetFlagFunctor(bool* a_flag) : flag(a_flag) {}

    bool* flag;
};

class WorkshopEventSource;

extern void* DAT_1458ceb28;
extern void* DAT_1458d0780;
extern void* DAT_1458df738;
extern void* DAT_1458e0970;
extern bool DAT_1458df5eb;
extern bool DAT_1458df5ec;
extern bool DAT_1458df5ed;
extern bool DAT_1458df5f2;
extern bool DAT_1458df5e5;
extern bool DAT_146721f54;
extern bool DAT_1436dba81;
extern float DAT_1458df60c;
extern float DAT_1458df5d0;
extern WorkshopArray DAT_1458e07b0;
extern WorkshopArray DAT_1458e07c8;
extern ObjectRefHandle DAT_1458dfdbc;
extern ObjectRefHandle DAT_1458dfdc0;
extern float DAT_1458dfe40;
extern float DAT_1458dfe44;
extern float DAT_1458dfe48;
extern float DAT_145c08da0;
extern float DAT_145c08da8;
extern const float DAT_142c66a68;
extern char DAT_1438cc980;
extern int32_t DAT_1438cce00;

bool FUN_14124e7f0(void* manager, bool enable);
void FUN_14124a230(void* manager);
void FUN_14124a850(void* manager, bool enable);
void FUN_1401e8220(void* reference, bool enable);
void FUN_141b20a70(void* manager, void** layer, const char* name);
void FUN_141b21ea0(void* manager, uint32_t layerIndex, uint32_t flags, bool enable, int32_t context);
void FUN_1402122e0();
bool FUN_14000ab60(const ObjectRefHandle& handle, NiPointer<TESObjectREFR>& reference);
void FUN_141b0f450(void* memoryManager, int32_t* initState);
void* FUN_141b0efd0(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
BSExtraData* FUN_1400a9190(void* memory);
void FUN_140226110(ExtraDataList* list, SetFlagFunctor& functor, void* data);

// Runs the flag-setting visit over an extra data list.
inline void VisitSetFlag(ExtraDataList* list, bool* flag, void* data)
{
    SetFlagFunctor functor(flag);
    FUN_140226110(list, functor, data);
}
void FUN_1401f2d20(TESObjectREFR* workshop);
void FUN_14020e150(TESObjectREFR* workshop);
void FUN_140205040(TESObjectREFR* workshop);
void FUN_140befd00();
void FUN_1401f6170(TESObjectREFR* workshop);
void FUN_1401f5d40(TESObjectREFR* workshop);
WorkshopEventSource* FUN_14022a520();
void FUN_1402478c0(WorkshopEventSource* source, const WorkshopModeEvent& event);
void FUN_140217620(NiPointer<TESObjectREFR>& workshop);

void FUN_14020a3a0(TESObjectREFR* workbench) throw()
{
    DAT_1458df5eb = false;
    DAT_1458df5ec = false;
    DAT_1458df60c = 0.0f;
    DAT_1458df5f2 = false;
    DAT_1458df5ed = FUN_14124e7f0(DAT_1458ceb28, false);
    FUN_14124a230(DAT_1458ceb28);
    FUN_14124a850(DAT_1458ceb28, false);

    if (DAT_1458e07b0.allocator.data) {
        DAT_1458e07b0.allocator.Deallocate();
        DAT_1458e07b0.base.size = 0;
    }
    if (DAT_1458e07c8.allocator.data) {
        DAT_1458e07c8.allocator.Deallocate();
        DAT_1458e07c8.base.size = 0;
    }

    FUN_1401e8220(0, true);
    DAT_146721f54 = false;

    FUN_141b20a70(DAT_1458d0780, &DAT_1458df738, "Workshop Input Layer");
    FUN_141b21ea0(DAT_1458d0780, *static_cast<uint32_t*>(DAT_1458df738), 0xFFFFFFFF, false, 2);
    FUN_141b21ea0(DAT_1458d0780, *static_cast<uint32_t*>(DAT_1458df738), 0x1, true, 2);
    FUN_141b21ea0(DAT_1458d0780, *static_cast<uint32_t*>(DAT_1458df738), 0x2, true, 2);
    FUN_141b21ea0(DAT_1458d0780, *static_cast<uint32_t*>(DAT_1458df738), 0x8, true, 2);
    FUN_141b21ea0(DAT_1458d0780, *static_cast<uint32_t*>(DAT_1458df738), 0x10, true, 2);
    FUN_141b21ea0(DAT_1458d0780, *static_cast<uint32_t*>(DAT_1458df738), 0x100, false, 2);
    FUN_141b21ea0(DAT_1458d0780, *static_cast<uint32_t*>(DAT_1458df738), 0x400, true, 2);

    DAT_1458dfdbc = workbench ? workbench->FUN_140411410() : DAT_1458dfdc0;
    FUN_1402122e0();
    DAT_1458dfdc0 = DAT_1458dfdbc;

    NiPointer<TESObjectREFR> workshop;
    FUN_14000ab60(DAT_1458dfdbc, workshop);
    workshop->Unk_0D(0x80000000);
    workshop->Unk_0D(0x200);

    bool hasWorkshopExtra;
    {
        ExtraDataList* list = workshop->extraList;
        BSAutoReadLock locker(&list->lock);
        hasWorkshopExtra = FUN_140080710(&list->extra, kExtraType_Workshop);
    }
    if (!hasWorkshopExtra) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
        BSExtraData* extra = memory ? FUN_1400a9190(memory) : 0;
        ExtraDataList* list = workshop->extraList;
        BSAutoWriteLock locker(&list->lock);
        FUN_140080410(&list->extra, extra);
    }

    bool flag = true;
    if (DAT_1458e0970) {
        VisitSetFlag(workshop->extraList, &flag, DAT_1458e0970);
    }

    FUN_1401f2d20(workshop);
    FUN_14020e150(workshop);
    FUN_140205040(workshop);
    FUN_140befd00();
    FUN_1401f6170(workshop);
    FUN_1401f5d40(workshop);

    DAT_1436dba81 = true;
    DAT_1458dfe40 = DAT_145c08da0;
    DAT_1458dfe48 = DAT_145c08da8;
    DAT_1458dfe44 = DAT_142c66a68;
    DAT_1458df5e5 = true;
    DAT_1458df5d0 = 0.0f;

    FUN_1402478c0(FUN_14022a520(), WorkshopModeEvent(workshop, true));
    FUN_140217620(workshop);
}
}   // namespace f4m_14020a3a0

// @f4 0x14020a7b0
namespace f4m_14020a7b0 {

extern bool DAT_1458df5eb;
extern uint8_t DAT_1458df5ec;

void FUN_14020a7b0(uint8_t value)
{
    DAT_1458df5eb = true;
    DAT_1458df5ec = value;
}
}   // namespace f4m_14020a7b0
