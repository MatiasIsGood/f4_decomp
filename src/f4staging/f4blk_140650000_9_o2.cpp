// src/f4staging/f4blk_140650000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406593e0
namespace f4m_1406593e0 {
// Stars geometry handle shared with the model database.
extern unsigned char DAT_1459dba38[];

// Releases the model handle before a new request. // src: PDB 1.10.155
extern void FUN_140195840(void* aHandle, void* aValue);

// BSModelDB::Request: filename, destination handle, arguments, full path flag. // src: PDB 1.10.155
extern void FUN_141c8de20(const char* aFilename, void* aHandle, void* aArgs, unsigned int aFullPath);

struct NiNode;

// SkyObject layout up to the root node pointer. // src: PDB 1.10.155
struct SkyObject
{
    void* VTable;
    NiNode* spRoot;
};

// Stars layout: the stars node follows the inherited root node. // src: PDB 1.10.155
struct Stars : SkyObject
{
    NiNode* spStars;
    float fAlpha;
};

// NiNode layout up to the object flags and the detach virtual. // src: PDB 1.10.155
struct NiNode
{
    void* VTable;
    char Reserved[0x100];
    unsigned __int64 Flags;
};

// Vtable slots used by NiNode for detaching a child. // src: PDB 1.10.155
struct NiNodeVTable
{
    char Slots[0x1E8];
    void (*DetachChild_2)(NiNode* aParent, NiNode* aChild);
};

// Arguments passed to the model database request. // src: PDB 1.10.155
// The request header zeroes one 64-bit word; the following flag byte is
// updated in place by the database request.
struct ModelRequestArgs
{
    unsigned __int64 eLODFadeMult;
};

struct ModelRequestFlags
{
    unsigned __int64 eLODFadeMult;
    unsigned char Flags;
};

// Stars::LoadGeometry // src: PDB 1.10.155
void FUN_1406593e0(Stars* aStars, const char* apFilename)
{
    if (apFilename != nullptr && *apFilename != 0)
    {
        FUN_140195840(DAT_1459dba38, nullptr);

        ModelRequestArgs args = {};
        ModelRequestFlags* request = (ModelRequestFlags*)&args;
        request->Flags = (request->Flags & 0xED) | 0x2D;

        FUN_141c8de20(apFilename, DAT_1459dba38, &args, 1);

        aStars->spRoot->Flags |= 0x20;

        NiNode* root = aStars->spRoot;
        NiNode* stars = aStars->spStars;
        ((NiNodeVTable*)root->VTable)->DetachChild_2(root, stars);
    }
    else
    {
        aStars->spRoot->Flags &= ~0x20ull;
    }
}
}   // namespace f4m_1406593e0

// @f4 0x140659480
namespace f4m_140659480 {
class FUN_140659480_Node {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void DetachChild(FUN_140659480_Node* child);

    uint32_t refCount;
};

struct FUN_140659480_Holder {
    void* vtable;
    FUN_140659480_Node* root;
    FUN_140659480_Node* child;

    void FUN_140659480();
};

// Detaches the held child from the root node, then drops the holder's reference to it.
void FUN_140659480_Holder::FUN_140659480()
{
    if (root) {
        root->DetachChild(child);
    }
    FUN_140659480_Node* held = child;
    if (held) {
        child = 0;
        if (_InterlockedDecrement((long*)&held->refCount) == 0) {
            held->DeleteThis();
        }
    }
}
}   // namespace f4m_140659480

// @f4 0x1406594e0
namespace f4m_1406594e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406594e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406594e0

// @f4 0x140659560
namespace f4m_140659560 {
extern unsigned __int64 DAT_1438ccfd8;

void FUN_140006840(__int64, __int64, int);

// <lambda_68c345a7a5b42f6955e45eadc4a08a68>::operator()  // src: PDB 1.10.155
bool FUN_140659560(unsigned int* aHandle, __int64* aEntry)
{
    __int64 entry = *aEntry;
    if (entry)
        FUN_140006840((__int64)DAT_1438ccfd8 + 0x200, entry, *aHandle);
    return false;
}
}   // namespace f4m_140659560

// @f4 0x1406595f0
namespace f4m_1406595f0 {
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

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406595f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406595f0

// @f4 0x140659640
namespace f4m_140659640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140659640(ManagedObject* const& object)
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
}   // namespace f4m_140659640

// @f4 0x1406596c0
namespace f4m_1406596c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1406596c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406596c0

// @f4 0x1406596e0
namespace f4m_1406596e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406596e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406596e0

// @f4 0x140659740
namespace f4m_140659740 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140658ef0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140659740(void* object, uint32_t flags)
{
    FUN_140658ef0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140659740

// @f4 0x140659840
namespace f4m_140659840 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140659840(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140659840

// @f4 0x1406598a0
namespace f4m_1406598a0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_1406598a0(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1406598a0

// @f4 0x1406598e0
namespace f4m_1406598e0 {
struct Object_1406598e0;
struct Object2_1406598e0;

struct Object_1406598e0
{
    uint8_t pad0[0x50];
    Object2_1406598e0* m50; // +0x50
};

struct Object2_1406598e0
{
    uint8_t pad0[0x60];
    float m60; // +0x60
};

extern __declspec(thread) int DAT_146a8c9c0;

float FUN_1406598e0(Object_1406598e0* apArg1)
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5a;
    if (apArg1->m50 != 0)
    {
        float value3 = apArg1->m50->m60;
        DAT_146a8c9c0 = value;
        return value3;
    }
    DAT_146a8c9c0 = value;
    return 0.0f;
}
}   // namespace f4m_1406598e0

// @f4 0x140659930
namespace f4m_140659930 {
struct Color32_140659930 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;             
};

struct Float3_140659930 {
    float x;
    float y;
    float z;
};

void FUN_140659930(Float3_140659930* out, const Float3_140659930* scale, const Color32_140659930* color)
{
    uint32_t packed = color->value;
    const float inv255 = 0.0078125f;

    out->x = (float)(packed >> 24) * scale->x * inv255;
    out->y = (float)((packed >> 16) & 0xFF) * scale->y * inv255;
    out->z = (float)((packed >> 8) & 0xFF) * scale->z * inv255;
}
}   // namespace f4m_140659930

// @f4 0x140659ad0
namespace f4m_140659ad0 {
struct Sun;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Sun
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    Object3* m10; // +0x10
    Object4* m18; // +0x18
    Object5* m20; // +0x20
    Object6* m28; // +0x28
    Object7* m30; // +0x30
    Object8* m38; // +0x38
    Object9* m40; // +0x40
    uint8_t pad48[0x8];
    Object10* m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object9
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object10
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142cc02f0[];
void FUN_140658ba0(void*);

void FUN_140659ad0(Sun* apThis)
{
    apThis->m0 = DAT_142cc02f0;
    if (apThis->m8 != 0)
    {
        Object2* value = apThis->m8;
        apThis->m8 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value3 = apThis->m10;
        apThis->m10 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object4* value5 = apThis->m18;
        apThis->m18 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value7 = apThis->m20;
        apThis->m20 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object6* value9 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value9->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m30 != 0)
    {
        Object7* value11 = apThis->m30;
        apThis->m30 = 0;
        if (_InterlockedDecrement((long*)&value11->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m38 != 0)
    {
        Object8* value13 = apThis->m38;
        apThis->m38 = 0;
        if (_InterlockedDecrement((long*)&value13->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apThis->m40 != 0)
    {
        Object9* value15 = apThis->m40;
        apThis->m40 = 0;
        if (_InterlockedDecrement((long*)&value15->m8) == 0)
        {
            value15->vf1();
        }
    }
    if (apThis->m50 != 0)
    {
        Object10* value17 = apThis->m50;
        apThis->m50 = 0;
        if (_InterlockedDecrement((long*)&value17->m8) == 0)
        {
            value17->vf1();
        }
    }
    if (apThis->m50 != 0)
    {
        Object10* value19 = apThis->m50;
        if (_InterlockedDecrement((long*)&apThis->m50->m8) == 0)
        {
            value19->vf1();
        }
    }
    if (apThis->m40 != 0)
    {
        Object9* value21 = apThis->m40;
        if (_InterlockedDecrement((long*)&apThis->m40->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (apThis->m38 != 0)
    {
        Object8* value23 = apThis->m38;
        if (_InterlockedDecrement((long*)&apThis->m38->m8) == 0)
        {
            value23->vf1();
        }
    }
    if (apThis->m30 != 0)
    {
        Object7* value25 = apThis->m30;
        if (_InterlockedDecrement((long*)&apThis->m30->m8) == 0)
        {
            value25->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object6* value27 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value27->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value29 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value29->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object4* value31 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value31->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value33 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value33->vf1();
        }
    }
    FUN_140658ba0(apThis);
}
}   // namespace f4m_140659ad0

// @f4 0x140659ca0
namespace f4m_140659ca0 {
// Opaque descriptor object identified by address.
struct TypeDescriptor {
    char opaque;
};

extern TypeDescriptor DAT_146732b18;

// Interface whose third virtual slot answers the type query.
struct IQueryable {
    virtual void slotZero() = 0;
    virtual void slotOne() = 0;
    virtual TypeDescriptor* getType() = 0;
};

// Object with the interface vtable at offset zero and a float payload.
struct QueryObject : IQueryable {
    char padding[0x74];
    float value;
};

// Intermediate object holding the queryable pointer.
struct Holder {
    char padding[0x138];
    QueryObject* queryable;
};

// Owning object holding the intermediate pointer.
struct Owner {
    char padding[0x30];
    Holder* holder;
};

float FUN_140659ca0(Owner* self) {
    if (self->holder->queryable != nullptr &&
        self->holder->queryable->getType() == &DAT_146732b18 &&
        self->holder->queryable != nullptr)
        return self->holder->queryable->value;
    return 0.0f;
}
}   // namespace f4m_140659ca0
