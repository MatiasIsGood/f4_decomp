// src/f4staging/f4blk_140670000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1406730a0
namespace f4m_1406730a0 {
struct Local {
    uint8_t unknown000[0x10];
};

struct Object {
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

Local* FUN_141b6f0e0(Local* local);

void FUN_140673180(void* field, void* source, Local* local, void* context, bool flag, uint64_t extra);

void FUN_1406730a0(Object* object, void* source, void* context, bool flag, uint64_t extra)
{
    Local local;
    FUN_140673180(&object->unknown100, source, FUN_141b6f0e0(&local), context, flag, extra);
}
}   // namespace f4m_1406730a0

// @f4 0x140673110
namespace f4m_140673110 {
extern "C" void* FUN_141b6f0e0(void* p0);
extern "C" void* FUN_1406732f0(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to FUN_1406732f0 on the sub-object at offset 0x100, after a
// helper call resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member_140673110(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved_140673110[2];
    return FUN_1406732f0(static_cast<char*>(a0) + 0x100, a1,
                         FUN_141b6f0e0(&resolved_140673110[0]), a2, a3, a4);
}
}   // namespace f4m_140673110

// @f4 0x140673180
namespace f4m_140673180 {
// Looks up (or creates) an entry for a key in the owner's map at +0x80, then hands it on.

struct Entry_140673180;

void FUN_1406744b0();
Entry_140673180* FUN_14066ccf0(void* map, void* key, void (*create)());
Entry_140673180* FUN_1406719d0(void* map, void* key);
Entry_140673180* FUN_14066d7c0(void* map, void* key, void** handle);
void FUN_141b71700(void** handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_141b715e0(void* handle);
void FUN_140670e40(Entry_140673180** slot, int flags);

class Owner_140673180
{
public:
    int FUN_140673180(void* arg, void* key, Entry_140673180** slot, bool create, void* extra);
    int FUN_140673460(void* arg, Entry_140673180* entry, Entry_140673180** slot, void* extra, bool create);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* map;
};

int Owner_140673180::FUN_140673180(void* arg, void* key, Entry_140673180** slot, bool create, void* extra)
{
    Entry_140673180* entry;
    if (create) {
        entry = FUN_14066ccf0(&map, key, FUN_1406744b0);
    } else {
        entry = FUN_1406719d0(&map, key);
        if (!entry) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void* ref = &handle;
                entry = FUN_14066d7c0(&map, key, &ref);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!entry)
        return 1;
    if (*slot == entry)
        FUN_140670e40(slot, 0);
    return FUN_140673460(arg, entry, slot, extra, create);
}
}   // namespace f4m_140673180

// @f4 0x140673290
namespace f4m_140673290 {
// Forwards to FUN_140673180 with a 16-byte temporary, set up by FUN_141b6f0e0, inserted as the third argument.
struct Setup
{
	void* unk00;
	void* unk08;
};

Setup* FUN_141b6f0e0(Setup* a_setup);
void FUN_140673180(void* a_first, void* a_second, Setup* a_setup, void* a_third, bool a_flag, void* a_fourth);

void FUN_140673290(void* a_first, void* a_second, void* a_third, bool a_flag, void* a_fourth)
{
	Setup setup;
	FUN_140673180(a_first, a_second, FUN_141b6f0e0(&setup), a_third, a_flag, a_fourth);
}
}   // namespace f4m_140673290

// @f4 0x1406732f0
namespace f4m_1406732f0 {
// Looks up (or creates) an entry for a key in the owner's map at +0x80, then hands it on.

struct Entry_1406732f0;

void FUN_1406744c0();
Entry_1406732f0* FUN_14066d080(void* map, void* key, void (*create)());
Entry_1406732f0* FUN_140671a80(void* map, void* key);
Entry_1406732f0* FUN_14066d410(void* map, void* key, void** handle);
void FUN_141b71700(void** handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_141b715e0(void* handle);
void FUN_140670ec0(Entry_1406732f0** slot, int flags);

class Owner_1406732f0
{
public:
    int FUN_1406732f0(void* arg, void* key, Entry_1406732f0** slot, bool create, void* extra);
    int FUN_140673570(void* arg, Entry_1406732f0* entry, Entry_1406732f0** slot, void* extra, bool create);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* map;
};

int Owner_1406732f0::FUN_1406732f0(void* arg, void* key, Entry_1406732f0** slot, bool create, void* extra)
{
    Entry_1406732f0* entry;
    if (create) {
        entry = FUN_14066d080(&map, key, FUN_1406744c0);
    } else {
        entry = FUN_140671a80(&map, key);
        if (!entry) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void* ref = &handle;
                entry = FUN_14066d410(&map, key, &ref);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!entry)
        return 1;
    if (*slot == entry)
        FUN_140670ec0(slot, 0);
    return FUN_140673570(arg, entry, slot, extra, create);
}
}   // namespace f4m_1406732f0

// @f4 0x140673400
namespace f4m_140673400 {
extern "C" unsigned int* FUN_141b6f0e0(unsigned int* apID, const char* apName);
extern "C" int FUN_1406732f0(void* apThis, const char* apNameNext, unsigned int* apID, void* arResult, bool abCreateIfNotExist, const void* arUserArgs);

int FUN_140673400(void* apThis, const char* apNameNext, void* arResult, bool abCreateIfNotExist, const void* arUserArgs)
{
    unsigned int id[3];  // file, extension and directory hashes of the requested resource
    return FUN_1406732f0(apThis, apNameNext, FUN_141b6f0e0(id, apNameNext), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace f4m_140673400

// @f4 0x140673460
namespace f4m_140673460 {
struct LocalString_140673460
{
    const char* text;
};

struct SmartPtr_140673460
{
    void* p;
};

struct QueryContext_140673460
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    SmartPtr_140673460 data;
    unsigned int userFlags;
};

struct EntryObject_140673460
{
    virtual void unk00(int flags) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual bool unk78(const LocalString_140673460* str) = 0;

    uint32_t unk08Data;
    long refCountAndFlags;

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            unk00(1);
        }
    }
};

uint32_t FUN_141b6da10(void* context, const char* name, QueryContext_140673460* query,
                       EntryObject_140673460** entry, int* state, bool flag);
void FUN_140670e40(void* arg4, QueryContext_140673460* query);
void FUN_141b41ca0(LocalString_140673460* str);
const char* FUN_141b41fe0(LocalString_140673460* str);
void FUN_14066bfa0(EntryObject_140673460** entry, const char* name, bool arg5,
                   SmartPtr_140673460& first);
void FUN_141b6dca0(QueryContext_140673460* query);
void FUN_141b41e60(LocalString_140673460* str);

uint32_t FUN_140673460(void* context, const char* name, QueryContext_140673460* query,
                       void* arg4, const bool* arg5, bool flag)
{
    EntryObject_140673460* entry = 0;
    int state = 0;

    uint32_t result = FUN_141b6da10(context, name, query, &entry, &state, flag);
    FUN_140670e40(arg4, query);

    if (state == 1)
    {
        const char* pName = name;
        LocalString_140673460 text;
        FUN_141b41ca0(&text);

        if (name == 0 || *name == 0)
        {
            if (entry->unk78(&text))
                pName = FUN_141b41fe0(&text);
        }

        FUN_14066bfa0(&entry, pName, *arg5, query->data);
        FUN_141b6dca0(query);
        FUN_141b41e60(&text);
    }

    if (entry != 0)
        entry->DecRef();

    return result;
}
}   // namespace f4m_140673460

// @f4 0x140673570
namespace f4m_140673570 {
// Handle string used as a local; its constructor and destructor are engine functions.
struct BSFixedString {
    uint64_t handle;
};

// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int FUN_141b6da10(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int FUN_140670ec0(void* owner, Context* second);
void FUN_141b41ca0(BSFixedString* text);
void FUN_141b41e60(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
void FUN_14066b550(RefCountedObject** slot, const char* name, void* extra, void* target);
void FUN_141b6dca0(Context* object);

int FUN_140673570(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = FUN_141b6da10(first, name, second, &found, &state, flag);
    FUN_140670ec0(owner, second);
    if (state == 1) {
        BSFixedString text;
        FUN_141b41ca0(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = FUN_141b41fe0(&text);
            }
        }
        FUN_14066b550(&found, name, extra, &second->field_20);
        FUN_141b6dca0(second);
        FUN_141b41e60(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_140673570

// @f4 0x1406736b0
namespace f4m_1406736b0 {
extern void FUN_141b111f0(BSTArrayHeapAllocator*) throw();

extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator*) throw();

class BSFixedString {
    const char* text;
    void FUN_141b41e60() throw();
public:
    ~BSFixedString() { FUN_141b41e60(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            for (unsigned i = 0; i < size; ++i)
                entries[i].~T();
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct FffTriDiffMorphS {
    BSFixedString name;
    unsigned char morphParameters[8];
    BSTArray<short, BSTArrayHeapAllocator> deltas;
    float scale;
    unsigned vertexCount;
    unsigned runOffset, runCount;
};

template <>
// src: PC_PDB_2019 0x1406736b0
void BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    FffTriDiffMorphS* next = static_cast<FffTriDiffMorphS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~FffTriDiffMorphS();
}
}   // namespace f4m_1406736b0

// @f4 0x140673730
namespace f4m_140673730 {
extern void FUN_141b111f0(BSTArrayHeapAllocator*) throw();

extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator*) throw();

class BSFixedString {
    const char* text;
    void FUN_141b41e60() throw();
public:
    ~BSFixedString() { FUN_141b41e60(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            for (unsigned i = 0; i < size; ++i)
                entries[i].~T();
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

struct FffTriStatMorphS {
    BSFixedString name;
    unsigned char morphParameters[16];
    BSTArray<short, BSTArrayHeapAllocator> deltas;
};

template <>
// src: PC_PDB_2019 0x140673730
void BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    FffTriStatMorphS* next = static_cast<FffTriStatMorphS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~FffTriStatMorphS();
}
}   // namespace f4m_140673730

// @f4 0x1406737c0
namespace f4m_1406737c0 {
extern "C" void FUN_140674a90(char*, int, unsigned char);
void FUN_1406737c0(char* self, int a) { FUN_140674a90(self + 0x100, a, 1); }
}   // namespace f4m_1406737c0

// @f4 0x1406737d0
namespace f4m_1406737d0 {
extern "C" void FUN_140674b70(char*, int, unsigned char);
void FUN_1406737d0(char* self, int a) { FUN_140674b70(self + 0x100, a, 1); }
}   // namespace f4m_1406737d0

// @f4 0x1406737e0
namespace f4m_1406737e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_140676b00(void*);

void FUN_1406737e0(Object* apArg1)
{
    FUN_140676b00(&apArg1->m200);
}
}   // namespace f4m_1406737e0

// @f4 0x1406737f0
namespace f4m_1406737f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_140676ef0(void*);

void FUN_1406737f0(Object* apArg1)
{
    FUN_140676ef0(&apArg1->m200);
}
}   // namespace f4m_1406737f0

// @f4 0x140673a00
namespace f4m_140673a00 {
extern "C" void FUN_14066e1d0(void* arg1, void* arg2);

extern "C" void FUN_140673a00(void* self)
{
    void* ptr = self;
    FUN_14066e1d0((uint8_t*)self + 0x10600, &ptr);
}
}   // namespace f4m_140673a00

// @f4 0x140673a20
namespace f4m_140673a20 {
extern "C" void FUN_14066e2c0(void* arg1, void* arg2);

extern "C" void FUN_140673a20(void* self)
{
    void* ptr = self;
    FUN_14066e2c0((uint8_t*)self + 0x11600, &ptr);
}
}   // namespace f4m_140673a20

// @f4 0x140673a40
namespace f4m_140673a40 {
extern "C" void FUN_14066e1d0(void* target, void** pptr);

struct _140673a40_Inner {
    uint8_t arr[0x10600];
    uint64_t target;
};

struct _140673a40_Obj {
    uint8_t pad00[0x100];
    _140673a40_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_140673a40(_140673a40_Obj* self, bool all) {
    if (all) {
        _140673a40_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            FUN_14066e1d0(&p->target, &ptr);
        }
    } else {
        _140673a40_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_14066e1d0(&p->target, &ptr);
    }
}
}   // namespace f4m_140673a40

// @f4 0x140673ac0
namespace f4m_140673ac0 {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void FUN_14066e1d0(char* container, Visitor* visitor);

// FUN_140673ac0: visits the container at offset 0x10700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void FUN_140673ac0(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    FUN_14066e1d0(visitor.target + 0x10600, &visitor);
}
}   // namespace f4m_140673ac0

// @f4 0x140673af0
namespace f4m_140673af0 {
extern "C" void FUN_14066e2c0(void* target, void** pptr);

struct _140673af0_Inner {
    uint8_t arr[0x11600];
    uint64_t target;
};

struct _140673af0_Obj {
    uint8_t pad00[0x100];
    _140673af0_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_140673af0(_140673af0_Obj* self, bool all) {
    if (all) {
        _140673af0_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            FUN_14066e2c0(&p->target, &ptr);
        }
    } else {
        _140673af0_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_14066e2c0(&p->target, &ptr);
    }
}
}   // namespace f4m_140673af0

// @f4 0x140673b70
namespace f4m_140673b70 {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void FUN_14066e2c0(char* container, Visitor* visitor);

// FUN_140673b70: visits the container at offset 0x11700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void FUN_140673b70(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    FUN_14066e2c0(visitor.target + 0x11600, &visitor);
}
}   // namespace f4m_140673b70

// @f4 0x140673c50
namespace f4m_140673c50 {
// BSResource::EntryDBBase<BSFaceGenDB::TRI traits>::ForceLoadEntry  // src: PDB 1.10.155

struct FixedString
{
    void* data;
};

struct FaceGenTriUserArgs
{
    FixedString WrinkleMapPath;
    unsigned int uiBaseVertexCount;
    bool bHair;
    bool bOverrideBaseVertexCount;
    bool bHasWrinkleData;
};

struct FaceGenTriCArgs
{
    FaceGenTriUserArgs UserArgs;
    FixedString NameText;
};

struct FaceGenTriBucket
{
    void* slots[3];
};

struct FaceGenReleaseQueue
{
    FaceGenTriBucket Buckets[32];
    volatile unsigned int uiStep;
};

struct FaceGenStreamer
{
    char unused;
};

struct FaceGenTriEntryDB
{
    char pad0[0x100];
    FaceGenStreamer EStreamer;
    char pad1[0x114ff];
    FaceGenReleaseQueue ReleaseQueue;
};

extern "C" void FUN_141b41ca0(FixedString* pString);
extern "C" void FUN_141b41e60(FixedString* pString);
extern "C" void* FUN_1400f0110(FaceGenStreamer* pStreamer, void* apEntry, FaceGenTriCArgs* pArgs);
extern "C" void FUN_1400efb10(FaceGenTriEntryDB* pDB, void* apEntry, FaceGenTriCArgs* pArgs, bool bImmediate);
extern "C" int FUN_141b6e480(void* apEntry, void* pIEntryDB);
extern "C" void FUN_1400f0620(FaceGenTriBucket* pBucket, void* apEntry);

void FUN_140673c50(FaceGenTriEntryDB* pDB, void* apEntry, void* pIEntryDB)
{
    FaceGenTriCArgs args;
    FUN_141b41ca0(&args.UserArgs.WrinkleMapPath);
    args.UserArgs.uiBaseVertexCount = 0;
    args.UserArgs.bHair = false;
    args.UserArgs.bOverrideBaseVertexCount = false;
    args.UserArgs.bHasWrinkleData = false;
    FUN_141b41ca0(&args.NameText);

    if (FUN_1400f0110(&pDB->EStreamer, apEntry, &args) != nullptr)
    {
        FUN_1400efb10(pDB, apEntry, &args, false);
    }
    else if (FUN_141b6e480(apEntry, pIEntryDB) == 1)
    {
        unsigned int bucketIndex = pDB->ReleaseQueue.uiStep + 31;
        bucketIndex &= 0x1F;
        FUN_1400f0620(&pDB->ReleaseQueue.Buckets[bucketIndex], apEntry);
    }

    FUN_141b41e60(&args.NameText);
    FUN_141b41e60(&args.UserArgs.WrinkleMapPath);
}
}   // namespace f4m_140673c50

// @f4 0x140673d30
namespace f4m_140673d30 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_14066ccf0(char* table, void* key, void (*callback)());
extern void FUN_1406744b0();
extern void* FUN_1406719d0(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_14066d7c0(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_140673d30(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_14066ccf0(&owner->table, key, FUN_1406744b0);
    } else {
        entry = FUN_1406719d0(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_14066d7c0(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_140673d30

// @f4 0x140673de0
namespace f4m_140673de0 {
struct Resource;
struct ResourceId;
struct ResourceCache;
struct ResourceRegistry;

struct RegistryReadLock
{
    ResourceRegistry* registry;
};

struct CacheReadContext
{
    RegistryReadLock* lock;
};

typedef void (*LoadCallback)();

Resource* FUN_14066d080(ResourceCache* cache, const ResourceId& id, LoadCallback callback);
Resource* FUN_140671a80(ResourceCache* cache, const ResourceId& id);
Resource* FUN_14066d410(ResourceCache* cache, const ResourceId& id, CacheReadContext* context);
void FUN_1406744c0();
void FUN_141b71700(RegistryReadLock* lock);
bool FUN_141b72000(ResourceRegistry* registry, const ResourceId& id);
void FUN_141b715e0(ResourceRegistry* registry);

struct ResourceLoader
{
    ResourceCache* Cache()
    {
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<uint8_t*>(this) + 0x80);
    }

    bool FUN_140673de0(const ResourceId& id, Resource*& result, bool queueLoad);
};

bool ResourceLoader::FUN_140673de0(const ResourceId& id, Resource*& result, bool queueLoad)
{
    Resource* resource;
    if (queueLoad)
    {
        resource = FUN_14066d080(Cache(), id, FUN_1406744c0);
    }
    else
    {
        ResourceCache* cache = Cache();
        resource = FUN_140671a80(cache, id);
        if (!resource)
        {
            RegistryReadLock lock;
            FUN_141b71700(&lock);
            if (FUN_141b72000(lock.registry, id))
            {
                CacheReadContext context = { &lock };
                resource = FUN_14066d410(cache, id, &context);
            }
            FUN_141b715e0(lock.registry);
        }
    }
    result = resource;
    return resource != 0;
}
}   // namespace f4m_140673de0

// @f4 0x140673eb0
namespace f4m_140673eb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459de828;
extern SingletonSource DAT_1459f0330;
Singleton* FUN_14066ee40(SingletonSource* source);

// Creates the global object on first use.
void FUN_140673eb0()
{
    if (!DAT_1459de828)
        DAT_1459de828 = FUN_14066ee40(&DAT_1459f0330);
}
}   // namespace f4m_140673eb0

// @f4 0x140673ee0
namespace f4m_140673ee0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d08a0;
extern SingletonSource DAT_1459de830;
Singleton* FUN_14066eeb0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140673ee0()
{
    if (!DAT_1458d08a0)
        DAT_1458d08a0 = FUN_14066eeb0(&DAT_1459de830);
}
}   // namespace f4m_140673ee0

// @f4 0x140673f10
namespace f4m_140673f10 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459de828;
extern SingletonSource DAT_1459f0330;
Singleton* FUN_14066ee40(SingletonSource* source);

// Creates the global object on first use.
void FUN_140673f10()
{
    if (!DAT_1459de828)
        DAT_1459de828 = FUN_14066ee40(&DAT_1459f0330);
}
}   // namespace f4m_140673f10

// @f4 0x140673f40
namespace f4m_140673f40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d08a0;
extern SingletonSource DAT_1459de830;
Singleton* FUN_14066eeb0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140673f40()
{
    if (!DAT_1458d08a0)
        DAT_1458d08a0 = FUN_14066eeb0(&DAT_1459de830);
}
}   // namespace f4m_140673f40

// @f4 0x140673f70
namespace f4m_140673f70 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >,
    512> Traits_140673f70;

extern "C" const Traits_140673f70::StreamRequest DAT_1436d4240;

template <>
inline Traits_140673f70::StreamRequestKey Traits_140673f70::RBTNodeAccess::GetKey(const Traits_140673f70::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d4240);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x140673f70
template <>
void BSTIntrusiveRBTree<
    Traits_140673f70::StreamRequest,
    Traits_140673f70::StreamRequestKey,
    Traits_140673f70::RBTNodeAccess>::Insert(
    Traits_140673f70::StreamRequest*& arpTreeRoot,
    Traits_140673f70::StreamRequest* apInsertNode,
    Traits_140673f70::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_140673f70::StreamRequest* pparent;
    Traits_140673f70::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_140673f70::StreamRequestKey& insertKey = Traits_140673f70::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_140673f70::StreamRequestKey& curKey = Traits_140673f70::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_140673f70::StreamRequest* cur = apInsertNode;
        Traits_140673f70::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_140673f70::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_140673f70::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_140673f70::StreamRequest* grandParent = Traits_140673f70::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_140673f70
