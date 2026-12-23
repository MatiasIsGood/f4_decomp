// src/f4staging/f4blk_140b80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x140b80290
namespace f4m_140b80290 {
class TESForm;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

namespace nsPauseMenu {
    class PopulateHelpFunctor {
    public:
        void* unk00;
        void* unk08;
        uint32_t unk10;

        BSContainer::ForEachResult operator()(TESForm* form);
    };
}

struct FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESForm** begin() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<TESForm**>(data);
    }
    TESForm** end() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<TESForm**>(data) + size;
    }
};

struct FormList {
    uint8_t pad00[0x20];
    FormArray forms;
};

class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x20];
    FormList* objects[1];
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern void* DAT_145a5f668;
extern "C" bool FUN_141b2bf70(void*);

struct ArgObj {
    uint64_t pad00;
    uint32_t flags08;
};

struct PauseMenuObj {
    uint8_t pad00[0x40];
    void* unk40;
};

void FUN_140b80290(PauseMenuObj* self, ArgObj* arg) {
    int32_t objIdx = FUN_141b2bf70(DAT_145a5f668) ? 0xE5 : 0xE4;
    FormList* list = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[objIdx];
    if (list && (arg->flags08 & 0x8F) == 9) {
        nsPauseMenu::PopulateHelpFunctor fn;
        fn.unk00 = self->unk40;
        fn.unk08 = arg;
        fn.unk10 = 0;
        TESForm** it = list->forms.begin();
        TESForm** end = list->forms.end();
        for (; it != end; ++it) {
            if (fn(*it) == BSContainer::kAbort) {
                break;
            }
        }
    }
}
}   // namespace f4m_140b80290

// @f4 0x140b80350
namespace f4m_140b80350 {
namespace Scaleform { namespace GFx {
class Value {
public:
    enum ValueType { VT_String = 0x06 };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data) throw();
    };
    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion { double number; const char* pString; void* pData; } mValue;
    uint64_t DataAux;
};
} }

class BSInputDeviceManager;
extern BSInputDeviceManager* DAT_145a5f668;
bool FUN_141b2bf70(BSInputDeviceManager* mgr);

class TitleSource {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual const char* GetTitle();
};

class TESForm {
public:
    char pad00[0x20];
    TitleSource title;
};

class BGSListForm {
public:
    TESForm* GetItemAtFormListIndex(uint32_t auiIndex);
};

class BGSDefaultObjectManager {
public:
    char pad00[0x20];
    BGSListForm* lists[1];
    static BGSDefaultObjectManager& QInstance();
};

template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class StartMenuBase { public: char pad[552]; };

class PauseMenu : public StartMenuBase {
protected:
    void GetHelpTitle(uint32_t auiIndex, Scaleform::GFx::Value* apReturnVal);
};

// src: PC_PDB_2019 0x140b80350
void PauseMenu::GetHelpTitle(uint32_t auiIndex, Scaleform::GFx::Value* apReturnVal)
{
    int index = (FUN_141b2bf70(DAT_145a5f668) ? 1 : 0) + 0xe4;
    BGSListForm* list = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().lists[index];
    if (!list)
        return;
    TESForm* form = list->GetItemAtFormListIndex(auiIndex);
    if (!form)
        return;
    const char* text = form->title.GetTitle();
    if (apReturnVal->IsManagedValue()) {
        apReturnVal->pObjectInterface->ObjectRelease(apReturnVal, apReturnVal->mValue.pData);
        apReturnVal->pObjectInterface = 0;
    }
    apReturnVal->Type = Scaleform::GFx::Value::VT_String;
    apReturnVal->mValue.pString = text;
}
}   // namespace f4m_140b80350

// @f4 0x140b803f0
namespace f4m_140b803f0 {
struct Movie;
struct Form;
struct ListForm;

struct DefaultObjects
{
    uint8_t pad0[0x20];
    ListForm* items[1];
};

struct PauseMenu
{
    uint8_t pad0[0x40];
    Movie* movie;
    void FUN_140b803f0(unsigned int auiIndex, void* apReturnVal);
};

extern void* DAT_145a5f668;
bool FUN_141b2bf70(void*);
DefaultObjects* FUN_14006b2a0();
Form* FUN_1404b0940(ListForm*, unsigned int);
void FUN_141b41ca0(void*);
unsigned int FUN_1404b59f0(Form*, void*);
const char* FUN_141b41fe0(void*);
void FUN_1412c1230(Movie*, void*, const char*);
void FUN_141b41e60(void*) throw();

void PauseMenu::FUN_140b803f0(unsigned int auiIndex, void* apReturnVal)
{
    int idx = FUN_141b2bf70(DAT_145a5f668) ? 0xe5 : 0xe4;
    uint8_t* mgr = (uint8_t*)FUN_14006b2a0();
    ListForm* list = *(ListForm**)(mgr + (int64_t)idx * 8 + 0x20);
    if (list)
    {
        Form* form = FUN_1404b0940(list, auiIndex);
        if (form)
        {
            void* messtext[1];
            FUN_141b41ca0(messtext);
            FUN_1404b59f0(form, messtext);
            Movie* m = movie;
            FUN_1412c1230(m, apReturnVal, FUN_141b41fe0(messtext));
            FUN_141b41e60(messtext);
        }
    }
}
}   // namespace f4m_140b803f0

// @f4 0x140b804a0
namespace f4m_140b804a0 {
struct RefCounted_140b804a0
{
    virtual void unk00(int flags) = 0;

    long refCount;              
};

struct LocalState_140b804a0
{
    uint64_t unk00;             
    RefCounted_140b804a0* ref;  
};

struct HugeObject_140b804a0;

typedef void (*BigVtableFunc_140b804a0)(HugeObject_140b804a0*, LocalState_140b804a0*);

struct HugeObject_140b804a0
{
    BigVtableFunc_140b804a0* unk00;  
};

struct TargetObject_140b804a0
{
    virtual void unk00();     
    virtual void unk08();     
    virtual void unk10();     
    virtual void unk18();     
    virtual void unk20();     
    virtual bool unk28(bool flag); 
    virtual void unk30();     
    virtual void unk38();     
    virtual void unk40();     

    char buffer[0x104];       
};

extern "C" HugeObject_140b804a0* DAT_145aa4388;
extern "C" uint8_t DAT_145a67da0;
extern "C" TargetObject_140b804a0* DAT_145b5be58;

extern "C" void FUN_140eb06e0(HugeObject_140b804a0*, uint32_t, uint32_t, uint8_t);
extern "C" void FUN_1402f7b50(LocalState_140b804a0*, uint32_t, uint32_t);
extern "C" void FUN_14010a0a0();
extern "C" void* FUN_14204c150();
extern "C" void* FUN_14204bc10();
extern "C" void FUN_14204f6a0(void*, uint32_t, void*);

void FUN_140b804a0(uint8_t mode)
{
    if (mode == 1)
    {
        FUN_140eb06e0(DAT_145aa4388, 6, 0, mode);

        LocalState_140b804a0 local;
        FUN_1402f7b50(&local, 0, 0);
        DAT_145aa4388->unk00[0x960 / 8](DAT_145aa4388, &local);

        RefCounted_140b804a0* ref = local.ref;
        if (ref != 0 && _InterlockedDecrement(&ref->refCount) == 0)
            ref->unk00(1);

        DAT_145a67da0 = 1;

        void* firstResult = FUN_14204c150();
        FUN_14204f6a0(FUN_14204bc10(), 0, firstResult);
    }

    FUN_14010a0a0();
    TargetObject_140b804a0* oldObj = DAT_145b5be58;
    FUN_14010a0a0();
    char* source = &oldObj->buffer[0];
    TargetObject_140b804a0* newObj = DAT_145b5be58;

    if (source != 0)
    {
        char* destination = &newObj->buffer[0];
        if (source != destination)
            strcpy_s(destination, 0x104, source);
    }
    else
    {
        newObj->buffer[0] = 0;
    }

    if (!newObj->unk28(true))
        return;

    newObj->unk40();
    return newObj->unk30();
}
}   // namespace f4m_140b804a0

// @f4 0x140b805a0
namespace f4m_140b805a0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140b805a0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140b805a0

// @f4 0x140b80620
namespace f4m_140b80620 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b80620(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b80620

// @f4 0x140b806a0
namespace f4m_140b806a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b806a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b806a0

// @f4 0x140b80720
namespace f4m_140b80720 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b80720(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b80720

// @f4 0x140b807a0
namespace f4m_140b807a0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b807a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b807a0

// @f4 0x140b80830
namespace f4m_140b80830 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b80830(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b80830

// @f4 0x140b80850
namespace f4m_140b80850 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b80850(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b80850

// @f4 0x140b808a0
namespace f4m_140b808a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b808a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b808a0

// @f4 0x140b808f0
namespace f4m_140b808f0 {
// Streamed resource entry; the load state is in bits 28-30 of a word other threads update.
struct ResourceEntry
{
    uint8_t pad00[0xc];
    volatile uint32_t stateFlags;  // 0x0c

    uint32_t GetState() const { return stateFlags & 0x70000000; }
};

struct ResourceQueue;

// Resource manager; its pending queue is at 0x100.
struct ResourceManager
{
    uint8_t pad000[0x100];
    uint8_t pendingQueue[8];  // 0x100
};

extern ResourceManager* DAT_1438ccfd0;

void FUN_1400041b0(void* queue, ResourceEntry* entry);

// Visitor: requeues entries whose state is 1 or 2; always continues.
bool FUN_140b808f0(ResourceEntry** entryPointer)
{
    ResourceManager* manager = DAT_1438ccfd0;
    ResourceEntry* entry = *entryPointer;
    uint32_t state = entry->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pendingQueue, entry);
        state = entry->GetState();  // re-read after queuing
    }
    return true;
}
}   // namespace f4m_140b808f0

// @f4 0x140b80950
namespace f4m_140b80950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b80950(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b80950

// @f4 0x140b809a0
namespace f4m_140b809a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b809a0(ManagedObject* const& object)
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
}   // namespace f4m_140b809a0

// @f4 0x140b80a00
namespace f4m_140b80a00 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b80a00(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b80a00

// @f4 0x140b80a20
namespace f4m_140b80a20 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b80a20(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b80a20

// @f4 0x140b80a50
namespace f4m_140b80a50 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b80a50(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b80a50

// @f4 0x140b80a70
namespace f4m_140b80a70 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b80a70(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b80a70

// @f4 0x140b80c70
namespace f4m_140b80c70 {
struct Entry_140b80c70;
struct Visitor_140b80c70;

uint32_t FUN_140b81630(Visitor_140b80c70* visitor, Entry_140b80c70* entry);

struct Owner_140b80c70
{
    void FUN_140b80c70(Visitor_140b80c70* visitor);

    uint8_t               unk00[0x20];
    BSTArrayHeapAllocator entries;    // 0x20, Entry_140b80c70*
    BSTArrayBase          entryCount; // 0x30
};

// Hands each entry to the visitor in turn, stopping at the first one it rejects.
void Owner_140b80c70::FUN_140b80c70(Visitor_140b80c70* visitor)
{
    Entry_140b80c70** it = entryCount.size == 0 ? NULL : (Entry_140b80c70**)entries.data;
    Entry_140b80c70** end = entryCount.size == 0 ? NULL : (Entry_140b80c70**)entries.data + entryCount.size;
    for (; it != end; ++it)
    {
        if (!FUN_140b81630(visitor, *it))
        {
            break;
        }
    }
}
}   // namespace f4m_140b80c70

// @f4 0x140b80cf0
namespace f4m_140b80cf0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b80cf0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b80cf0

// @f4 0x140b80db0
namespace f4m_140b80db0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b80db0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b80db0

// @f4 0x140b80e70
namespace f4m_140b80e70 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b80e70(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b80e70

// @f4 0x140b80f30
namespace f4m_140b80f30 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b80f30(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b80f30

// @f4 0x140b80ff0
namespace f4m_140b80ff0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b80ff0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b80ff0
