// src/f4staging/f4blk_140720000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140728190
namespace f4m_140728190 {
class HandleManager;
class BGSKeyword;
class BGSLocation;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;   // src: PC_PDB_2019 0x140481000

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;   // src: PC_PDB_2019 0x140e2b870
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by its handle and holds it: the lookup adds a reference to an object it
// finds, and the holder drops that reference when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: reasoned name (the handle that stands for no reference, kept by the game as a data object of its own)
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// src: PC_PDB_2019 (PackageLocation, 0x20 bytes; its IAIWorldLocationHandle base, which owns the virtual table
// pointer, is folded in)
class PackageLocation
{
public:
    virtual ~PackageLocation();   // src: PC_PDB_2019 0x1407265f0

    TESObjectREFR* GetRunningPackageLocReference(Actor* apActor);

    // src: reasoned name (the handle a location of the near-reference type keeps; a location of any other type
    // keeps something else in that place and gives the handle that stands for no reference)
    BSPointerHandle<TESObjectREFR> GetLocRefHandle() const
    {
        BSPointerHandle<TESObjectREFR> hRef(DAT_1438cce04);
        if (eLocType == PACK_LOC_NEAR_REFERENCE)
            hRef.m_handle.m_handle = iRefHandle;
        return hRef;
    }

    // src: PC_PDB_2019 (the members; what is kept at 18 depends on the location type)
    char eLocType;                      // 08  a PACK_LOC_TYPE value
    uint32_t iRad;                      // 0c
    uint32_t uiRefCollectionIndex;      // 10
    union
    {
        TESForm* pObject;               // 18
        uint32_t iRefHandle;            // 18
    };
};

// src: PC_PDB_2019 0x140728190
TESObjectREFR* PackageLocation::GetRunningPackageLocReference(Actor* apActor)
{
    TESObjectREFR* pRef = 0;
    // Q14: the near-package-start type is tested by itself and the switch stands in the first branch. With the
    // package-start branch first the function compiles to different code, 8 bytes shorter (that branch then
    // stands at the top with a return of its own); as a case of the switch it is 12 or 16 bytes shorter (the
    // type is then not compared by itself ahead of the switch).
    if (eLocType != PACK_LOC_NEAR_PACKAGE_START) {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 4 bytes shorter.
        switch (eLocType) {
        case PACK_LOC_NEAR_REFERENCE: {
            // The reference the location names. The reference the lookup added is dropped again before the
            // pointer is returned.
            BSScopedHandleRef<TESObjectREFR> spref(GetLocRefHandle());
            pRef = spref;
            break;
        }
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The linked reference of the actor; it is asked for a second time once it is known to exist.
            if (apActor && apActor->GetLinkedRef(0))
                pRef = apActor->GetLinkedRef(0);
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The actor itself, when there is one.
            if (apActor)
                pRef = apActor;
            break;
        case PACK_LOC_NEAR_SELF:
            // The actor itself, null or not.
            pRef = apActor;
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE: {
            // The object the process of the actor picked as the location, else the actor itself.
            BSScopedHandleRef<TESObjectREFR> spref(apActor->pCurrentProcess->GetGenericLocation());
            if (spref)
                pRef = spref;
            else
                pRef = apActor;
            break;
        }
        }
    } else {
        // Near the package start: the actor itself, when there is one.
        if (apActor)
            pRef = apActor;
    }
    return pRef;
}
}   // namespace f4m_140728190

// @f4 0x140728300
namespace f4m_140728300 {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct Actor {
    uint8_t unk00[0xe0];
    TESForm* baseForm;
};

struct Arg;
uint32_t* FUN_140411410(void* object, uint32_t* handle);
void* FUN_140641000(Actor* actor);
bool FUN_140640c60(uint32_t* first, uint32_t* second);

struct RelationCheck {
    bool FUN_140728300(Arg* arg, void* other, bool* result);
    Actor* FUN_140728190(Arg* arg);
};

// Evaluates the relation between the resolved actor and other.
bool RelationCheck::FUN_140728300(Arg* arg, void* other, bool* result) {
    *result = false;
    Actor* actor = FUN_140728190(arg);
    if (!actor) {
        return false;
    }
    if (actor->baseForm->formType != 0x1b) {
        return false;
    }
    if (FUN_140641000(actor)) {
        uint32_t actorHandle;
        uint32_t otherHandle;
        *result = FUN_140640c60(FUN_140411410(other, &otherHandle), FUN_140411410(actor, &actorHandle));
    }
    return true;
}
}   // namespace f4m_140728300

// @f4 0x1407286c0
namespace f4m_1407286c0 {
// A save-game buffer: its bytes at +0x08, capacity at +0x10 and used size at +0x14.
struct TargetSaveBuffer {
    void* unk00;        // 00
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

// A packed target: its kind at +0x08, a value at +0x0C, a second value at +0x10 and the kind's data at +0x18.
struct SavedTarget {
    char unk00[0x08];       // 00
    int8_t kind;            // 08
    char unk09[0x03];       // 09
    uint32_t value;         // 0C
    uint32_t extra;         // 10
    char unk14[0x04];       // 14
    union {
        uint32_t number;    // kinds 0, 5, 8, 9, 10, 14
        void* form;         // kinds 1-4, 13
        uint8_t byte;       // kind 11
    };                      // 18
};

void FUN_140d0a110(TargetSaveBuffer* buffer, uint32_t size);                                         // grows the buffer
void FUN_140009fb0(TargetSaveBuffer* buffer, uint32_t* handle, uint32_t unk);                        // writes a reference handle
void FUN_140d09aa0(TargetSaveBuffer* buffer, void* form, uint32_t unk);                              // writes a form
void FUN_140d09eb0(TargetSaveBuffer* buffer, const void* data, uint32_t size, uint32_t count, uint32_t unk);  // writes raw data

// Appends a value to a save buffer.
template <class T>
__forceinline void TargetSaveWrite(TargetSaveBuffer* buffer, T value)
{
    const uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: reasoned name (saves a packed target; the real name is not known yet).
// Writes the kind and value, then the kind's data: a reference handle (kind 0), a form (kinds 1-4, 13), four raw bytes
// (kinds 5, 10), a number (kinds 8, 9), a number and the second value (kind 14) or a byte (kind 11).
void FUN_1407286c0(SavedTarget* target, TargetSaveBuffer* buffer)
{
    TargetSaveWrite(buffer, static_cast<uint8_t>(target->kind));
    TargetSaveWrite(buffer, target->value);
    switch (target->kind) {
    case 0: {
        uint32_t handle = target->number;
        FUN_140009fb0(buffer, &handle, 0);
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 13:
        FUN_140d09aa0(buffer, target->form, 0);
        break;
    case 5:
    case 10:
        FUN_140d09eb0(buffer, &target->number, 4, 4, 0);
        break;
    case 8:
    case 9:
        TargetSaveWrite(buffer, target->number);
        break;
    case 14:
        TargetSaveWrite(buffer, target->number);
        TargetSaveWrite(buffer, target->extra);
        break;
    case 11:
        TargetSaveWrite(buffer, target->byte);
        break;
    }
}
}   // namespace f4m_1407286c0

// @f4 0x140728860
namespace f4m_140728860 {
class L8860Loader;

// A form as this fixup reads it: its type at +0x1A; slot 51 (vtable offset 0x198) gives its reference.
class BF40Form {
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void* GetReference();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// A typed value loaded from a save: its type at +0x08, a value at +0x0C and its payload at +0x10/+0x18.
struct L8860Value {
    char unk00[0x08];        // 00
    int8_t type;             // 08
    char unk09[0x03];        // 09
    uint32_t unk0C;          // 0C
    uint32_t extra;          // 10
    char unk14[0x04];        // 14
    union {
        uint32_t handle;     // 18 (type 0)
        void* form;          // 18 (types 1-4 and 13)
        uint32_t number;     // 18 (types 5, 8-10, 14)
        uint8_t byte;        // 18 (type 11)
    };
};

void FUN_140d06e20(L8860Loader* loader, void* value, uint32_t size, uint32_t count);  // reads raw values
void FUN_140009f10(L8860Loader* loader, uint32_t* handle);                           // reads a reference handle
void FUN_140d06bc0(L8860Loader* loader, uint32_t* formID);                           // reads a form id
BF40Form* FUN_140152c90(uint32_t formID);                             // looks a form up

// src: reasoned name (loads a typed value; the real name is not known yet).
// Reads the value's type and header, then its payload as the type asks: a reference handle, a form (by id), a
// number, two numbers or a byte.
void FUN_140728860(L8860Value* value, L8860Loader* loader)
{
    FUN_140d06e20(loader, &value->type, 1, 1);
    FUN_140d06e20(loader, &value->unk0C, 4, 4);
    switch (value->type) {
    case 0: {
        uint32_t handle = 0;
        FUN_140009f10(loader, &handle);
        value->handle = handle;
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 13: {
        uint32_t formID = 0;
        FUN_140d06bc0(loader, &formID);
        value->form = FUN_140152c90(formID);
        break;
    }
    case 5:
    case 8:
    case 9:
    case 10:
        FUN_140d06e20(loader, &value->number, 4, 4);
        break;
    case 14:
        FUN_140d06e20(loader, &value->number, 4, 4);
        FUN_140d06e20(loader, &value->extra, 4, 4);
        break;
    case 11:
        FUN_140d06e20(loader, &value->byte, 1, 1);
        break;
    }
}
}   // namespace f4m_140728860

// @f4 0x1407289b0
namespace f4m_1407289b0 {
struct Object {
    uint8_t pad0[0x8];
    int8_t type;
    uint8_t pad9[0x3];
    uint32_t value;
};

uint32_t FUN_1407289b0(Object* obj)
{
    switch (obj->type) {
    case -1:
    case 1:
    case 0xd:
        return 0;
    default:
        return obj->value;
    }
}
}   // namespace f4m_1407289b0

// @f4 0x1407289e0
namespace f4m_1407289e0 {
void* FUN_1407289e0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407289e0

// @f4 0x1407289f0
namespace f4m_1407289f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1407289f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1407289f0

// @f4 0x140728a20
namespace f4m_140728a20 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140728a20(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140728a20

// @f4 0x140728a40
namespace f4m_140728a40 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_140728a40(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140728a40

// @f4 0x140728a70
namespace f4m_140728a70 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140728a70(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140728a70

// @f4 0x140728ab0
namespace f4m_140728ab0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140728ab0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140728ab0

// @f4 0x140728b30
namespace f4m_140728b30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140728b30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140728b30

// @f4 0x140728be0
namespace f4m_140728be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140728be0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140728be0

// @f4 0x140728c00
namespace f4m_140728c00 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140728c00(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140728c00

// @f4 0x140728c50
namespace f4m_140728c50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140728c50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140728c50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140728c50* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140728c50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140728c50(void* context, Entry140728c50** item)
{
    EntryManager140728c50* manager = DAT_1438ccfd0;
    Entry140728c50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140728c50

// @f4 0x140728ca0
namespace f4m_140728ca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140728ca0(ManagedObject* const& object)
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
}   // namespace f4m_140728ca0

// @f4 0x140728d60
namespace f4m_140728d60 {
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
int FUN_140728d60(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140728d60

// @f4 0x140728da0
namespace f4m_140728da0 {
void FUN_1400115b0(void* apArg1);

int FUN_140728da0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140728da0

// @f4 0x140728de0
namespace f4m_140728de0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140728de0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140728de0

// @f4 0x140728e10
namespace f4m_140728e10 {
extern "C" void* DAT_142cee0b8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

struct IAIWorldLocationHandle_140728e10 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk_field_1[3];
    uint32_t unk0c;
    uint32_t pad10;
    uint64_t unk18;
};

extern "C" IAIWorldLocationHandle_140728e10* FUN_140728e10(IAIWorldLocationHandle_140728e10* self, uint32_t flags)
{
    self->unk08 = 0xFF;
    self->unk0c = 0;
    self->unk18 = 0;
    self->vtable = &DAT_142cee0b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140728e10

// @f4 0x140728e70
namespace f4m_140728e70 {
class PackageLocation;

PackageLocation* FUN_140728e70(PackageLocation* self)
{
    return self;
}
}   // namespace f4m_140728e70

// @f4 0x140728e80
namespace f4m_140728e80 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140728e80(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140728e80

// @f4 0x140728e90
namespace f4m_140728e90 {
struct Object
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};


Object* FUN_140728e90(Object* apThis)
{
	apThis->u0 = 0xff00ff00;
	apThis->u4 = 0xff;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_140728e90

// @f4 0x140728eb0
namespace f4m_140728eb0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};



Object* FUN_140728eb0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u1;
	apThis->u2 = (unsigned char)apArg1->u2;
	apThis->u3 = (unsigned char)apArg1->u3;
	apThis->u4 = (unsigned char)apArg1->u4;
	apThis->u8 = apArg1->u8;
	return apThis;
}
}   // namespace f4m_140728eb0

// @f4 0x140728ef0
namespace f4m_140728ef0 {
// Does nothing (an empty override or callback).
void FUN_140728ef0()
{
}
}   // namespace f4m_140728ef0

// @f4 0x140728f00
namespace f4m_140728f00 {
extern "C" float DAT_142c97370;

struct FUN_140728f00_Struct {
    uint8_t unk00[0x03];
    int8_t unk03;
    int8_t unk04;
};

float FUN_140728f00(FUN_140728f00_Struct* self)
{
    float a = (float)self->unk04 * DAT_142c97370;
    float b = (float)self->unk03;
    return a + b;
}
}   // namespace f4m_140728f00

// @f4 0x140728f30
namespace f4m_140728f30 {
void FUN_140728f30(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1 + 0x1) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
        const uint8_t value5 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
        *reinterpret_cast<uint8_t*>(arg1 + 0x2) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(arg2 + 0x3);
        *reinterpret_cast<uint8_t*>(arg1 + 0x3) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
        const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
        *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value11;
    }
}
}   // namespace f4m_140728f30

// @f4 0x140728f70
namespace f4m_140728f70 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
    uint8_t unknown003;
    uint8_t unknown004;
    uint8_t unknown005[3];
    uint32_t unknown008;
};

uint8_t FUN_140728f70(Entry* first, Entry* second)
{
    if (second == nullptr)
        return 1;
    if (first->unknown001 != second->unknown001)
        return 1;
    if (first->unknown000 != second->unknown000)
        return 1;
    if (first->unknown002 != second->unknown002)
        return 1;
    if (first->unknown003 != second->unknown003)
        return 1;
    if (first->unknown004 != second->unknown004)
        return 1;
    return first->unknown008 != second->unknown008;
}
}   // namespace f4m_140728f70

// @f4 0x140728fc0
namespace f4m_140728fc0 {
extern unsigned char DAT_142cfca58[];
extern unsigned char DAT_1437434e0[];

uint64_t FUN_140728fc0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value1)) > 10)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_1437434e0) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>(DAT_142cfca58);
}
}   // namespace f4m_140728fc0

// @f4 0x140728ff0
namespace f4m_140728ff0 {
extern unsigned char DAT_142cfca58[];
extern unsigned char DAT_143743540[];

uint64_t FUN_140728ff0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<uint32_t>(value1)) - 0x1)) > 15)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_143743540) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>(DAT_142cfca58);
}
}   // namespace f4m_140728ff0
