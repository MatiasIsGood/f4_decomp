// src/f4staging/f4blk_140be0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140bec1c0
namespace f4m_140bec1c0 {
extern uint8_t DAT_145a690f8;
void* FUN_140ae5ca0(void* registry);
void FUN_140ae6470(void* target, uint32_t state);

// An object that tracks a mode and reports it to a shared target.
struct ModeOwner {
    uint8_t unknown000[0x2f8];
    void* active;
    uint8_t unknown300[0x30];
    int32_t mode;

    void FUN_140bec1c0(int32_t newMode);
};

// Stores the new mode and passes the matching state to the target when it exists.
void ModeOwner::FUN_140bec1c0(int32_t newMode)
{
    mode = newMode;
    void* target = FUN_140ae5ca0(&DAT_145a690f8);
    if (target) {
        uint32_t state = 0;
        if (active) {
            if (mode == 0) {
                state = 4;
            } else if (mode == 1) {
                state = 5;
            }
        }
        FUN_140ae6470(target, state);
    }
}
}   // namespace f4m_140bec1c0

// @f4 0x140bec230
namespace f4m_140bec230 {
struct Object_140bec230
{
    uint8_t unk000[0xe0];
    void* unk0e0;                   
    uint8_t unk0e8[0x250 - 0xe8];
    uint8_t unk250[0x2a8 - 0x250];
    uint8_t unk2a8[0x10];
    uint32_t unk2b8;                
};

extern char DAT_145a690d2;

void FUN_140beb430(Object_140bec230* self);
void FUN_1401aba60(void* arg);
void FUN_1403fca00(void* a, void* b, uint8_t c);
uint32_t FUN_140bece00(void* self, const char* str, uint32_t a, uint32_t b);
void FUN_140bed340(void* self, const char* str, uint32_t a, uint32_t b);

void FUN_140bec230(Object_140bec230* self)
{
    FUN_140beb430(self);
    FUN_1401aba60(self->unk250);
    FUN_1403fca00(self->unk0e0, self->unk250, 1);

    uint8_t* list = self->unk2a8;
    uint32_t count = *(uint32_t*)(list + 0x10);
    if (count > 1) {
        --count;
        if (count != 0) {
            uint32_t index = FUN_140bece00(list, &DAT_145a690d2, 0, count);
            if (index != 0)
                FUN_140bed340(list, &DAT_145a690d2, 0, index - 1);
            uint32_t last = *(uint32_t*)(list + 0x10) - 1;
            if (index < last)
                FUN_140bed340(list, &DAT_145a690d2, index + 1, count);
        }
    }
}
}   // namespace f4m_140bec230

// @f4 0x140bec2f0
namespace f4m_140bec2f0 {
class CookingMenu;

// src: RTTI (slot 22 of CookingMenu's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140bec2f0(CookingMenu* object)
{
}
}   // namespace f4m_140bec2f0

// @f4 0x140bec300
namespace f4m_140bec300 {
class CookingMenu;

bool FUN_140bec300(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140bec300

// @f4 0x140bec310
namespace f4m_140bec310 {
uint64_t FUN_140bec310(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2e8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2e0);
    if (!(value1 >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2d0);
        return ((static_cast<uint64_t>(value1) * 0x38) + value3);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140bec310

// @f4 0x140bec340
namespace f4m_140bec340 {
extern void* DAT_143732338;

void FUN_140ae1e90(void*, int, bool, bool);

void FUN_140bec340()
{
    FUN_140ae1e90(DAT_143732338, 0, true, true);
}
}   // namespace f4m_140bec340

// @f4 0x140bec360
namespace f4m_140bec360 {
class TESBoundObject;
class TESObjectREFR;

struct BSPointerHandle {
    unsigned int uiHandle;
};

struct RemoveItemData {
    struct StackData {
        unsigned int uiCapacity : 31;
        unsigned int uiUsingInternalBuffer : 1;
        union {
            void* pExternal;
            unsigned int uiStack[4];
        };
        BSTArrayBase base;
    } stackData;

    TESBoundObject* pObject;
    int iNumber;
    int eReason;
    TESObjectREFR* pOtherContainer;
    void* pDropLoc;
    void* pRotate;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void IncRefCount() {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR {
public:
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {}
    virtual void v04() {} virtual void v05() {} virtual void v06() {} virtual void v07() {}
    virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {} virtual void v41() {} virtual void v42() {} virtual void v43() {}
    virtual void v44() {} virtual void v45() {} virtual void v46() {} virtual void v47() {}
    virtual void v48() {} virtual void v49() {} virtual void v50() {} virtual void v51() {}
    virtual void v52() {} virtual void v53() {} virtual void v54() {} virtual void v55() {}
    virtual void v56() {} virtual void v57() {} virtual void v58() {} virtual void v59() {}
    virtual void v60() {} virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void v64() {} virtual void v65() {} virtual void v66() {} virtual void v67() {}
    virtual void v68() {} virtual void v69() {} virtual void v70() {} virtual void v71() {}
    virtual void v72() {} virtual void v73() {} virtual void v74() {} virtual void v75() {}
    virtual void v76() {} virtual void v77() {} virtual void v78() {} virtual void v79() {}
    virtual void v80() {} virtual void v81() {} virtual void v82() {} virtual void v83() {}
    virtual void v84() {} virtual void v85() {} virtual void v86() {} virtual void v87() {}
    virtual void v88() {} virtual void v89() {} virtual void v90() {} virtual void v91() {}
    virtual void v92() {} virtual void v93() {} virtual void v94() {} virtual void v95() {}
    virtual void v96() {} virtual void v97() {} virtual void v98() {} virtual void v99() {}
    virtual void v100() {} virtual void v101() {} virtual void v102() {} virtual void v103() {}
    virtual void v104() {} virtual void v105() {} virtual void v106() {} virtual void v107() {}
    virtual void v108() {}
    virtual void RemoveItem(BSPointerHandle* apOutHandle, RemoveItemData* apData);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct NiPointerRef {
    TESObjectREFR* m_pObject;
};

struct SharedContainersIterator {
    NiPointerRef* pCurrent;
    SharedContainersIterator() {}
    SharedContainersIterator(NiPointerRef* p) : pCurrent(p) {}
};
struct SharedContainersArray : BSTArrayHeapAllocator, BSTArrayBase {
    SharedContainersIterator begin() const { return SharedContainersIterator(size == 0 ? 0 : reinterpret_cast<NiPointerRef*>(data)); }
    NiPointerRef* end() const { return size == 0 ? 0 : reinterpret_cast<NiPointerRef*>(data) + size; }
};

class GameMenuBase {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
};

class WorkbenchMenuBase : public GameMenuBase {
public:
    NiPointerRef spSharedContainerRef;
    NiPointerRef spWorkbenchContainerRef;
    SharedContainersArray SharedContainersA;

protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount);
};

unsigned int FUN_1403fb480(TESObjectREFR* apObject, TESBoundObject* apItem);
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b11be0(RemoveItemData::StackData* apAllocator);

// src: PC_PDB_2019 0x140bec360
void WorkbenchMenuBase::RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount) {
    if (apObj != 0) {
        unsigned int uiRemaining = auiCount;
        if (uiRemaining != 0) {
            BSPointerHandle removedHandle;
                        SharedContainersIterator it[1];
            it[0] = SharedContainersA.begin();
            NiPointerRef* itEnd = SharedContainersA.end();
            for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
                NiPointerRef& spRef = *it[0].pCurrent;
                TESObjectREFR* pObject = spRef.m_pObject;
                if (pObject != 0) {
                    pObject->handleRefObject.IncRefCount();
                    unsigned int uiHave = FUN_1403fb480(pObject, apObj);
                    unsigned int uiNumber = uiHave < uiRemaining ? uiHave : uiRemaining;

                    RemoveItemData remdata;
                    remdata.stackData.uiCapacity = 0;
                    remdata.stackData.uiUsingInternalBuffer |= 1;
                    FUN_141b10d00(&remdata.stackData.base);
                    remdata.pObject = apObj;
                    remdata.iNumber = uiNumber;
                    remdata.eReason = 0;
                    remdata.pOtherContainer = 0;
                    remdata.pDropLoc = 0;
                    remdata.pRotate = 0;

                    pObject->RemoveItem(&removedHandle, &remdata);
                    uiRemaining -= uiNumber;

                    if (remdata.stackData.uiUsingInternalBuffer != 0 || remdata.stackData.pExternal != 0) {
                        FUN_141b11be0(&remdata.stackData);
                        remdata.stackData.base.size = 0;
                    }
                    FUN_141b10fc0(&remdata.stackData.base);
                }
                if (uiRemaining == 0) {
                    if (pObject != 0) pObject->handleRefObject.DecRefCount();
                    break;
                }
                if (pObject != 0) pObject->handleRefObject.DecRefCount();
            }
        }
    }
}
}   // namespace f4m_140bec360

// @f4 0x140bec530
namespace f4m_140bec530 {
void FUN_141ac8110(void*);
uint8_t FUN_141ac81f0(void*);

void FUN_140bec530(void* object)
{
    if (FUN_141ac81f0(object) != 0) {
        FUN_141ac8110(object);
    }
}
}   // namespace f4m_140bec530

// @f4 0x140bec580
namespace f4m_140bec580 {
void FUN_1401ab460(char*, char*, uint16_t, char*, uint16_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bec580(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg1 + 0x8));
    char* value3 = *reinterpret_cast<char**>(arg1);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x300));
    char* value5 = *reinterpret_cast<char**>(arg0);
    FUN_1401ab460(value5, value3, value2, value4, 0);
    return 1;
}
}   // namespace f4m_140bec580

// @f4 0x140bec6e0
namespace f4m_140bec6e0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bec6e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bec6e0

// @f4 0x140bec760
namespace f4m_140bec760 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bec760(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bec760

// @f4 0x140bec7e0
namespace f4m_140bec7e0 {
struct TrackedObject;

// Registry inside the global manager at 0x200.
struct ObjectRegistry
{
    uint8_t registryData[0x8];
};

// Global manager owning the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* DAT_1458d0800;

void FUN_14010d0b0(ObjectRegistry* registry, TrackedObject* object, uint32_t id);

// Visitor callback: registers each present object under the id; returns false to keep visiting.
bool FUN_140bec7e0(const uint32_t* id, TrackedObject* const* object)
{
    if (*object)
        FUN_14010d0b0(&DAT_1458d0800->registry, *object, *id);
    return false;
}
}   // namespace f4m_140bec7e0

// @f4 0x140bec860
namespace f4m_140bec860 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bec860(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bec860

// @f4 0x140bec8e0
namespace f4m_140bec8e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bec8e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bec8e0

// @f4 0x140bec970
namespace f4m_140bec970 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bec970 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bec970 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bec970* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140bec970* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140bec970(void* context, Entry140bec970** item)
{
    EntryManager140bec970* manager = DAT_1438ccfd0;
    Entry140bec970* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bec970

// @f4 0x140bec9c0
namespace f4m_140bec9c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bec9c0(ManagedObject* const& object)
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
}   // namespace f4m_140bec9c0

// @f4 0x140beca20
namespace f4m_140beca20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140beca20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140beca20

// @f4 0x140beca70
namespace f4m_140beca70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140beca70(ManagedObject* const& object)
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
}   // namespace f4m_140beca70

// @f4 0x140becad0
namespace f4m_140becad0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140becad0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140becad0

// @f4 0x140becaf0
namespace f4m_140becaf0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140becaf0(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140becaf0

// @f4 0x140becb20
namespace f4m_140becb20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140becb20(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140becb20

// @f4 0x140becb40
namespace f4m_140becb40 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140becb40(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140becb40

// @f4 0x140becb90
namespace f4m_140becb90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140becb90(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140becb90

// @f4 0x140becbb0
namespace f4m_140becbb0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140becbb0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140becbb0

// @f4 0x140becc20
namespace f4m_140becc20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void** m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x20];
    uint8_t m20;
    uint8_t pad21[0x7];
    int32_t m28;
};

struct Object4
{
    Object3* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int32_t m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int32_t m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c4a948[];
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

uint32_t FUN_140becc20(Object* aP0, Object2* apArg1)
{
    StackObj20 allocatorFunctor;
    allocatorFunctor.m0 = DAT_142c4a948;
    allocatorFunctor.m8 = aP0;

    uint32_t index = FUN_141b10d80((uint8_t*)aP0 + 0x10, &allocatorFunctor, aP0->m8, 8);
    int32_t decrementValue = -1;

    if (index != 0xffffffff)
    {
        Object3* item = apArg1->m0;
        if (item != 0)
        {
            _InterlockedIncrement((long*)&item->m28);
        }

        Object4* destination = (Object4*)(aP0->m0 + index);
        if (destination != 0)
        {
            destination->m0 = item;
            if (item != 0)
            {
                _InterlockedIncrement((long*)&item->m28);
            }
        }

        if (item != 0)
        {
            Object5* refCount = (Object5*)((uint8_t*)item + 0x20);
            int32_t oldCount = _InterlockedExchangeAdd((long*)&refCount->m8, decrementValue);
            if (((oldCount - 1) & 0x3ff) == 0)
            {
                refCount->vf1();
            }
        }
    }

    if (apArg1->m0 != 0)
    {
        Object6* refCount = (Object6*)((uint8_t*)apArg1->m0 + 0x20);
        if ((((_InterlockedExchangeAdd((long*)&refCount->m8, decrementValue)) - 1) & 0x3ff) == 0)
        {
            refCount->vf1();
        }
    }

    return index;
}
}   // namespace f4m_140becc20

// @f4 0x140bece00
namespace f4m_140bece00 {
enum { miscellaneousForm = 35 };
struct Form {
  char header[26];
  unsigned char type;
};
struct MiscItem : Form {
  char boundObjectAndComponents[181];
  int value;
  char weightComponent[12];
  float weight;
};
struct Entry {
  Form *item;
  void *data;
};
extern bool DAT_145a690d0;
struct ItemOrder {
  static int compare(const Entry &left, const Entry &right) {

    int result = 0;
    if (left.item->type == miscellaneousForm &&
        right.item->type != miscellaneousForm)
      return -1;
    if (left.item->type != miscellaneousForm &&
        right.item->type == miscellaneousForm)
      return 1;
    if (left.item->type == miscellaneousForm &&
        right.item->type == miscellaneousForm) {
      const MiscItem *a = static_cast<const MiscItem *>(left.item);
      const MiscItem *b = static_cast<const MiscItem *>(right.item);
      result = a->value - b->value;
      if (!result)
        result = static_cast<int>(b->weight - a->weight);
    }
    return result;
  }
};
struct Entries {
  Entry *entries;
  Entry &operator[](unsigned index) const { return entries[index]; }
};
extern void FUN_141b11260(void *left, void *right, void *temporary,
                          unsigned itemSize);

unsigned FUN_140bece00(Entries &array, const ItemOrder &order, unsigned first,
                       unsigned end) {
  unsigned left = first;
  const Entry &pivot = array[first];
  Entry temporary;
  unsigned last = end;
  while (left < last) {
    while (left < last &&
           ((DAT_145a690d0 ? -1 : 1) * order.compare(array[last], pivot) > 0))
      --last;
    while (left < last &&
           (DAT_145a690d0 ? -1 : 1) * order.compare(array[left], pivot) <= 0)
      ++left;
    if (left < last)
      FUN_141b11260(&array[left], &array[last], &temporary, sizeof(temporary));
  }
  FUN_141b11260(&array[first], &array[last], &temporary, sizeof(temporary));
  return last;
}
}   // namespace f4m_140bece00
