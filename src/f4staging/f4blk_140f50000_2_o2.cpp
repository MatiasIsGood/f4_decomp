// src/f4staging/f4blk_140f50000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140f52210
namespace f4m_140f52210 {
// CustomActorPackageData::InitLoadGame
// src: PDB 1.10.155

struct LinkedNode_140720520;

struct VTable
{
    void* fn[0x60];
};

struct LinkedNodeValue
{
    VTable* vtable;  // 0x00
};

struct LinkedNode_140720520
{
};

class TESCustomPackageData : public LinkedNode_140720520
{
public:
    void BuildKeepAnEyeOnProcedureTree();
    void BuildWarnToLeaveProcedureTree();
    void BuildWaitForDialogueProcedureTree();
};

struct TESForm
{
    VTable* vtable;        // 0x00
    uint8_t pad_08[0x0C];  // 0x08
    uint32_t formID;       // 0x14
    uint8_t pad_18[0xA8];  // 0x18
    uint32_t type;         // 0xC0

    bool IsCreated() const;
};

class TESPackage : public TESForm
{
public:
    TESCustomPackageData* GetCustomPackageData() const;
};

class IProcedureTreeExecState
{
public:
    VTable* vtable;  // 0x00
};

class BGSProcedureTreeExecStateFactory
{
public:
    static void DestroySafe(IProcedureTreeExecState* state);
};

class CustomActorPackageData
{
public:
    VTable* vtable;                      // 0x00
    uint8_t pad_08[0x18];                // 0x08
    IProcedureTreeExecState* execState;  // 0x20
};

struct InitLoadGameData
{
    TESForm* form;        // 0x00
    TESPackage* package;  // 0x08
};

extern const char DAT_142d4a400[];

void* LinkedNode_GetFinalValue_140720520(LinkedNode_140720520* node);
void SaveGameWarning(const char* fmt, ...);

typedef void (*SetFormFn)(void* object, TESForm* form);
typedef bool (*AcceptStateFn)(void* object, IProcedureTreeExecState* state);
typedef const char* (*GetFormNameFn)(void* object);

void FUN_140f52210(CustomActorPackageData* self, InitLoadGameData* data)
{
    TESPackage* package = data->package;
    TESCustomPackageData* custom = package ? package->GetCustomPackageData() : 0;

    if (package->type == 0x30)
        custom->BuildKeepAnEyeOnProcedureTree();
    else if (package->type == 0x31)
        custom->BuildWarnToLeaveProcedureTree();
    else if (package->type == 0x21)
        custom->BuildWaitForDialogueProcedureTree();

    if (self->execState)
    {
        ((SetFormFn)self->execState->vtable->fn[8])(self->execState, data->form);

        if (!package->IsCreated() && custom && LinkedNode_GetFinalValue_140720520(custom))
        {
            LinkedNodeValue* value = (LinkedNodeValue*)LinkedNode_GetFinalValue_140720520(custom);
            if (!((AcceptStateFn)value->vtable->fn[17])(value, self->execState))
            {
                uint32_t formID = package->formID;
                SaveGameWarning(DAT_142d4a400,
                                ((GetFormNameFn)package->vtable->fn[58])(package), formID);
                BGSProcedureTreeExecStateFactory::DestroySafe(self->execState);
                self->execState = 0;
                ((SetFormFn)self->vtable->fn[8])(self, package);
            }
        }
    }
}
}   // namespace f4m_140f52210

// @f4 0x140f52320
namespace f4m_140f52320 {
uint64_t FUN_14071a080(uint64_t);
uint64_t FUN_1406a6f80(uint64_t, uint64_t);

void FUN_140f52320(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult161 = FUN_14071a080(arg2);
        if (!(callResult161 == 0)) {
            FUN_1406a6f80(arg1 + 0x8, callResult161 + 0x8);
        }
    }
}
}   // namespace f4m_140f52320

// @f4 0x140f52360
namespace f4m_140f52360 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_140f52360(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140f52360

// @f4 0x140f52370
namespace f4m_140f52370 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_140f52370(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_140f52370

// @f4 0x140f52380
namespace f4m_140f52380 {
// src: reasoned layout from this function: the package data's object (slot 5 gives its type key)
class CustomPackageObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void* v05();
};

// src: reasoned layout from this function: the handler for that type (slot 2 takes the object)
class CustomPackageHandler {
public:
    virtual void v00(); virtual void v01();
    virtual void v02(CustomPackageObject* object);
};

class CustomPackageRegistry;
CustomPackageRegistry* FUN_1406bf130();                                          // the handler registry
CustomPackageHandler* FUN_1406beae0(CustomPackageRegistry* registry, void* key);  // finds the handler for a key

// src: RTTI (.?AVCustomActorPackageData@@); fields from this function
struct CustomActorPackageDataView {
    uint8_t unk00[0x20];
    CustomPackageObject* object;   // 20
};

// src: RTTI (slot 4 of CustomActorPackageData's vtable); the function's name is not known. Hands the object at
// +0x20 to the registry's handler for its type (slot 5 key), then clears the pointer.
void FUN_140f52380(CustomActorPackageDataView* data)
{
    CustomPackageObject* object = data->object;
    if (object) {
        void* key = object->v05();
        CustomPackageHandler* handler = FUN_1406beae0(FUN_1406bf130(), key);
        if (handler) {
            handler->v02(object);
        }
    }
    data->object = 0;
}
}   // namespace f4m_140f52380

// @f4 0x140f52410
namespace f4m_140f52410 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f52410(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f52410

// @f4 0x140f52440
namespace f4m_140f52440 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f52440(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f52440

// @f4 0x140f52470
namespace f4m_140f52470 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f52470(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f52470

// @f4 0x140f524f0
namespace f4m_140f524f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f524f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f524f0

// @f4 0x140f52580
namespace f4m_140f52580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f52580(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f52580

// @f4 0x140f525d0
namespace f4m_140f525d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f525d0(ManagedObject* const& object)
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
}   // namespace f4m_140f525d0

// @f4 0x140f52650
namespace f4m_140f52650 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f52650(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f52650

// @f4 0x140f52670
namespace f4m_140f52670 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f52670(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f52670

// @f4 0x140f526e0
namespace f4m_140f526e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140f526e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f526e0

// @f4 0x140f52720
namespace f4m_140f52720 {
void FUN_1400115b0(void* apArg1);

int FUN_140f52720(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f52720

// @f4 0x140f52760
namespace f4m_140f52760 {
struct Form_140f52760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f52760
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f52760** form);

struct Functor_140f52760
{
    const uint8_t* formType;
    Collector_140f52760** collector;

    uint32_t operator()(Form_140f52760** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f52760(Functor_140f52760* self, Form_140f52760** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f52760

// @f4 0x140f52790
namespace f4m_140f52790 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142d4a3b8[];
void FUN_140f52380(Object* apThis);
void FUN_1406a6b90(void* apThis);
void FUN_140e228d0(Object* apThis);

Object* FUN_140f52790(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d4a3b8;
	FUN_140f52380(apThis);
	FUN_1406a6b90(&apThis->k8);
	FUN_140e228d0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f52790

// @f4 0x140f52800
namespace f4m_140f52800 {
class CustomActorPackageData;

unsigned int FUN_140f52800(const CustomActorPackageData*)
{
    return 0x12u;
}
}   // namespace f4m_140f52800

// @f4 0x140f52810
namespace f4m_140f52810 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
};

unsigned int FUN_140f52810(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_140f52810

// @f4 0x140f52820
namespace f4m_140f52820 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140f52820(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f52820

// @f4 0x140f52840
namespace f4m_140f52840 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f52840(void **item);
};

bool HolderStub::FUN_140f52840(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f52840

// @f4 0x140f52880
namespace f4m_140f52880 {
// FUN_140f52880: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f52880 { int value; };
Self140f52880* FUN_140f52880(Self140f52880* self, Self140f52880* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f52880

// @f4 0x140f52890
namespace f4m_140f52890 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f52890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f52890

// @f4 0x140f528e0
namespace f4m_140f528e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f528e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f528e0

// @f4 0x140f52aa0
namespace f4m_140f52aa0 {
// The package manager keeps raw pointers to the package it is currently
// using; both slots have to be cleared when the package goes away.
struct DialoguePackageRegistry {
    char reserved[0x9f8];
    void* activePackage;
    void* pendingPackage;
};

extern "C" DialoguePackageRegistry* DAT_145aa4388;
extern "C" void FUN_140717890(void* package);

class DialoguePackage {
public:
    virtual ~DialoguePackage();

private:
    char reserved[0xc8];
    void* dialogueData;
};

// src: RTTI (the vtable written at entry is ??_7DialoguePackage@@6B@)
DialoguePackage::~DialoguePackage() {
    if (this == DAT_145aa4388->activePackage)
        DAT_145aa4388->activePackage = nullptr;
    if (this == DAT_145aa4388->pendingPackage)
        DAT_145aa4388->pendingPackage = nullptr;
    dialogueData = nullptr;
    FUN_140717890(this);
}
}   // namespace f4m_140f52aa0

// @f4 0x140f52af0
namespace f4m_140f52af0 {
void FUN_140154540();

void FUN_140f52af0(void)
{
    FUN_140154540();
    return;
}
}   // namespace f4m_140f52af0

// @f4 0x140f52b00
namespace f4m_140f52b00 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019
class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad20[0xc8 - 0x20];
};

// src: PC_PDB_2019
class DialoguePackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    ActorHandle hTalkingActor;              // c8
    ObjectRefHandle hGenericSecondLoc;      // cc
    ActorHandle hActor;                     // d0
    ActorHandle hTargetActor;               // d4
    bool bActorHeadTrack;                   // d8
    bool bCreatedPack;                      // d9
    float fEventWaitTimer;                  // dc
    float fListenTimer;                     // e0
    bool bSceneGenerated;                   // e4
};

// src: PC_PDB_2019 0x140f52b00
void DialoguePackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);

    HandlePointer<Actor> spActor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spActor.m_pointer, 0);
    if (spActor.m_pointer)
        spActor.m_pointer->DecRefCount();
    HandlePointer<Actor> spTargetActor = LookupHandle(hTargetActor);
    apSaveGameBuffer->SaveFormID(spTargetActor.m_pointer, 0);
    if (spTargetActor.m_pointer)
        spTargetActor.m_pointer->DecRefCount();
    HandlePointer<TESObjectREFR> spSecondLoc = LookupHandle(hGenericSecondLoc);
    apSaveGameBuffer->SaveFormID(spSecondLoc.m_pointer, 0);
    if (spSecondLoc.m_pointer)
        spSecondLoc.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(bActorHeadTrack);
    apSaveGameBuffer->Write(bCreatedPack);
}
}   // namespace f4m_140f52b00

// @f4 0x140f52c80
namespace f4m_140f52c80 {
class DialoguePackageLoadBuffer;
void FUN_14001de60(DialoguePackageLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void FUN_140009f10(DialoguePackageLoadBuffer* buffer, uint32_t* handle);                            // reads a reference handle
void FUN_140d06e20(DialoguePackageLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes

// src: RTTI (.?AVDialoguePackage@@, a TESPackage); fields from this function
struct DialoguePackageLoadView {
    uint8_t unk00[0xcc];
    uint32_t unkCC;   // CC (a reference handle)
    uint32_t unkD0;   // D0 (a form ID)
    uint32_t unkD4;   // D4 (a form ID)
    uint8_t unkD8;    // D8
    uint8_t unkD9;    // D9
};

void FUN_14071dab0(DialoguePackageLoadView* package, DialoguePackageLoadBuffer* buffer);  // TESPackage's load

// src: RTTI (slot 18 of DialoguePackage's vtable); the function's name is not known. Loads the base package, then the
// form IDs at +0xD0 and +0xD4, the handle at +0xCC and the bytes at +0xD8 and +0xD9.
void FUN_140f52c80(DialoguePackageLoadView* package, DialoguePackageLoadBuffer* buffer)
{
    FUN_14071dab0(package, buffer);
    FUN_14001de60(buffer, &package->unkD0);
    FUN_14001de60(buffer, &package->unkD4);
    FUN_140009f10(buffer, &package->unkCC);
    FUN_140d06e20(buffer, &package->unkD8, 1, 1);
    FUN_140d06e20(buffer, &package->unkD9, 1, 1);
}
}   // namespace f4m_140f52c80

// @f4 0x140f52d10
namespace f4m_140f52d10 {
void FUN_140152b90();

void FUN_140f52d10(void)
{
    FUN_140152b90();
    return;
}
}   // namespace f4m_140f52d10

// @f4 0x140f52d20
namespace f4m_140f52d20 {
struct ReferenceHandle
{
    uint32_t value;
};

struct HandleRefObject
{
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long packedRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t loadFlags;
    uint8_t formType;
    HandleRefObject handleRef;
};

struct ReferenceOwner
{
    uint8_t ownerState[0xd0];
    ReferenceHandle target;
};

bool FUN_140023740(const ReferenceHandle* handle, ObjectReference** reference);

bool FUN_140f52d20(const ReferenceOwner* owner, const ObjectReference* candidate)
{
    ObjectReference* resolved = 0;
    FUN_140023740(&owner->target, &resolved);
    const bool matches = resolved == candidate;
    if (resolved)
    {
        resolved->handleRef.Release();
    }
    return matches;
}
}   // namespace f4m_140f52d20

// @f4 0x140f52ef0
namespace f4m_140f52ef0 {
struct DialoguePackage;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct DialoguePackage
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x3];
    int md4; // +0xd4
    uint8_t padd8[0xc];
    unsigned char me4; // +0xe4
};

struct Object2
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void* vf250(DialoguePackage*, int, unsigned char, unsigned char);
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_140023740(void*, void*);
void* FUN_140023870(void*, void*);
void* FUN_140daeda0(void*, float);

void FUN_140f52ef0(DialoguePackage* apThis, unsigned char abFlag)
{
    Object2* tmp;
    Object3* tmp2;
    int tmp3;
    Object6* value16;
    void* result;
    int value2;
    void* result2;
    void* value10;
    Object4* value11;
    void* value8;
    void* value9;
    void* value4;
    void* value5;
    void* result3;
    void* result4;
    void* value15;
    Object5* sub;
    long result5;
    void* result6;
    int value21;
    Object7* sub2;
    long result7;
    void* result8;
    apThis->me4 = abFlag;
    tmp = 0;
    result = FUN_140023740(&apThis->md0, &tmp);
    tmp3 = apThis->md4;
    value2 = apThis->md4;
    tmp2 = 0;
    result2 = FUN_140023870(&tmp3, &tmp2);
    value10 = tmp;
    value11 = (Object4*)tmp2;
    if (tmp != 0)
    {
        if (tmp2 == 0)
        {
            value16 = (Object6*)tmp;
            goto L_ba;
        }
        value8 = tmp;
        value9 = tmp2;
        if (tmp->m300 != 0)
        {
            value4 = tmp;
            value5 = tmp2;
            result3 = tmp2->vf250(apThis, 0, 1, 0);
            result4 = FUN_140daeda0(value5, 1.0f);
            value8 = value4;
            value9 = value5;
        }
        value10 = value8;
        value11 = (Object4*)value9;
    }
    value15 = value10;
    if (value11 != 0)
    {
        sub = (Object5*)&value11->m20;
        result5 = _InterlockedDecrement((long*)&sub->m8);
        if (((result5) & 0x3ff) == 0)
        {
            result6 = sub->vf1();
        }
        value15 = tmp;
    }
    value16 = (Object6*)value15;
    L_ba: ;
    value21 = -1;
    if (value16 != 0)
    {
        sub2 = (Object7*)&value16->m20;
        result7 = _InterlockedDecrement((long*)&sub2->m8);
        if (((result7) & 0x3ff) == 0)
        {
            result8 = sub2->vf1();
        }
        value21 = result7;
    }
}
}   // namespace f4m_140f52ef0

// @f4 0x140f52fe0
namespace f4m_140f52fe0 {
// FUN_140f52fe0: returns the 32-bit handle at +0xD0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140f52fe0 {
    Handle_140f52fe0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140f52fe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint32_t handle;  // D0

    Handle_140f52fe0 FUN_140f52fe0();
};

Handle_140f52fe0 Object_140f52fe0::FUN_140f52fe0()
{
    return Handle_140f52fe0(handle);
}
}   // namespace f4m_140f52fe0
