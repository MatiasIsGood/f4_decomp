// src/f4staging/f4blk_1409f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1409fd020
namespace f4m_1409fd020 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fd020(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fd020

// @f4 0x1409fd070
namespace f4m_1409fd070 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409fd070 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409fd070 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409fd070* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409fd070* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409fd070(void* context, Entry1409fd070** item)
{
    EntryManager1409fd070* manager = DAT_1458cd0a0;
    Entry1409fd070* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409fd070

// @f4 0x1409fd130
namespace f4m_1409fd130 {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct ShutdownSingleton {
    virtual ~ShutdownSingleton();
};

extern ShutdownSingleton* DAT_145a5fe10;  // the singleton

void FUN_1409fefc0(ShutdownSingleton* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void FUN_1409fd130()
{
    FUN_1409fefc0(DAT_145a5fe10);
    if (DAT_145a5fe10) {
        DAT_145a5fe10->~ShutdownSingleton();
        DAT_145a5fe10 = 0;
    }
}
}   // namespace f4m_1409fd130

// @f4 0x1409fd170
namespace f4m_1409fd170 {
extern void* DAT_1458d0af0;
extern void* DAT_145a5fe10;

void FUN_1409fd490(void*);
void FUN_140c06300(void*);

void FUN_1409fd170()
{
    FUN_140c06300(DAT_1458d0af0);
    if (DAT_145a5fe10 != 0) {
        FUN_1409fd490(DAT_145a5fe10);
    }
}
}   // namespace f4m_1409fd170

// @f4 0x1409fd1a0
namespace f4m_1409fd1a0 {
struct PipboyCompanionService;
struct Object2;
struct Object3;

struct PipboyCompanionService
{
    void* m0;
    uint8_t pad8[0x190];
    void* m198;
    void* m1a0;
    volatile bool bFullSyncDone;
    uint8_t pad1a9[0x3];
    volatile int UpdateSentThisFrame;
    unsigned char* pCachedMapData;
    unsigned int pCachedMapMemorySize;
    uint8_t pad1bc[0x4];
    Object3* spLocalMapTexture;
    unsigned char SerializationBuffer;
    PipboyCompanionService();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern unsigned char DAT_142d13000[];
extern unsigned char DAT_142d13030[];
extern unsigned char DAT_142d13048[];
extern float DAT_142c4b1ac;

void* FUN_1409fdd40(void*);
void* FUN_1409fe280(void*);
void* FUN_140b85ac0(void*);
void* FUN_140b85b50(void*);
void* FUN_141b0a550(void*, int, float, void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41e60(void*);
Object2* FUN_141ba5220(void*, int, int);

PipboyCompanionService::PipboyCompanionService()
{
    int name;
    int name2;

    FUN_1409fe280(this);
    this->m0 = DAT_142d13000;
    this->m198 = DAT_142d13030;
    this->m1a0 = DAT_142d13048;
    this->bFullSyncDone = false;
    this->UpdateSentThisFrame = 0;
    this->pCachedMapData = 0;
    this->pCachedMapMemorySize = 0;
    this->spLocalMapTexture = 0;

    void* serializationName = FUN_141b41d40(&name, "CompanionSerializationBuffer");
    FUN_141b0a550(&this->SerializationBuffer, 0x100000, DAT_142c4b1ac, serializationName);
    FUN_141b41e60(&name);

    FUN_140b85ac0(&this->m198);
    FUN_140b85b50(&this->m1a0);

    void* mapName = FUN_141b41d40(&name2, "CompanionMap");
    Object2* newTexture = FUN_141ba5220(mapName, false, false);
    if (this->spLocalMapTexture != (Object3*)newTexture)
    {
        Object3* oldTexture = this->spLocalMapTexture;
        if (newTexture != 0)
        {
            _InterlockedIncrement((long*)&newTexture->m8);
        }
        this->spLocalMapTexture = (Object3*)newTexture;
        if (oldTexture != 0)
        {
            if (_InterlockedDecrement((long*)&oldTexture->m8) == 0)
            {
                oldTexture->vf1();
            }
        }
    }
    FUN_141b41e60(&name2);
    FUN_1409fdd40(this);
}
}   // namespace f4m_1409fd1a0

// @f4 0x1409fd2d0
namespace f4m_1409fd2d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x190];
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    uint8_t pad1a8[0x18];
    Object3* m1c0; // +0x1c0
    unsigned char m1c8; // +0x1c8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d12fd0[];
extern unsigned char DAT_142d12fe8[];
extern unsigned char DAT_142d13000[];
extern unsigned char DAT_142d13030[];
extern unsigned char DAT_142d13048[];
void FUN_1409fe410(void*);
void FUN_140b85af0(Object2*);
void FUN_140b85b80(void*);
void FUN_141b0a5e0(void*);

void FUN_1409fd2d0(Object* apArg1)
{
    apArg1->m0 = DAT_142d13000;
    Object2* sub = (Object2*)&apArg1->m198;
    sub->m0 = DAT_142d13030;
    sub->m8 = DAT_142d13048;
    FUN_140b85af0(sub);
    FUN_140b85b80(&apArg1->m1a0);
    FUN_141b0a5e0(&apArg1->m1c8);
    if (apArg1->m1c0 != 0)
    {
        Object3* value5 = apArg1->m1c0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m1c0->m8);
        if (count0 == 0)
        {
            value5->vf1();
        }
    }
    apArg1->m1a0 = DAT_142d12fe8;
    apArg1->m198 = DAT_142d12fd0;
    FUN_1409fe410(apArg1);
}
}   // namespace f4m_1409fd2d0

// @f4 0x1409fd6f0
namespace f4m_1409fd6f0 {
extern "C" void* DAT_145c08f08;
extern "C" char DAT_14384fd30;
extern "C" void* FUN_141d32910(void* a, int b, int c, int d, int e);

struct Cls_1409fd6f0 {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void* FUN_1409fd6f0(Cls_1409fd6f0* self)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->ptr28) + 0x38);
    if (p != nullptr) {
        void* obj = DAT_145c08f08;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x108 / 8])(obj, p);
    }
    void* q = self->ptr28;
    void* result = FUN_141d32910(&DAT_14384fd30, 0x14, 0, 0, 3);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x38) = result;
    return nullptr;
}
}   // namespace f4m_1409fd6f0

// @f4 0x1409fd9f0
namespace f4m_1409fd9f0 {
struct Object_1409fd9f0
{
    void FUN_1409fd9f0();

    uint8_t unk00[0x1A8];
    uint8_t value; // 0x1A8
};

// Sets the field at 0x1A8 to 0.
void Object_1409fd9f0::FUN_1409fd9f0()
{
    value = 0;
}
}   // namespace f4m_1409fd9f0

// @f4 0x1409fda00
namespace f4m_1409fda00 {
// src: reasoned name (the first parameter is the unused writer). Writes the 32-bit value little-endian at the
// offset in the buffer.
void FUN_1409fda00(void* writer, int32_t value, uint32_t offset, uint8_t* buffer)
{
    buffer[offset] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 1] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 2] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 3] = (uint8_t)value;
}
}   // namespace f4m_1409fda00

// @f4 0x1409fda30
namespace f4m_1409fda30 {
// src: reasoned name (the first parameter is the unused writer). Writes the float's four bytes at the offset in the
// buffer.
void FUN_1409fda30(void* writer, float value, uint32_t offset, uint8_t* buffer)
{
    const uint8_t* bytes = (const uint8_t*)&value;
    buffer[offset] = bytes[0];
    buffer[offset + 1] = bytes[1];
    buffer[offset + 2] = bytes[2];
    buffer[offset + 3] = bytes[3];
}
}   // namespace f4m_1409fda30

// @f4 0x1409fdd40
namespace f4m_1409fdd40 {
// src: PC_PDB_2019 0x1409fdd40 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1436d4b40;
extern uint8_t DAT_142d12f70[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t DAT_145a5fdd8[];
extern uint8_t DAT_145a5fde0[];
uint8_t* FUN_1401bd4c0();
uint8_t* FUN_1409fe5e0(uint8_t*, uint8_t*);
uint8_t* FUN_141488c10(uint8_t*);
uint8_t* FUN_141489d30(uint8_t*, uint8_t*);
uint8_t* FUN_141489d80(uint8_t*, int32_t);
uint8_t* FUN_14148b6d0(uint8_t*, uint8_t*);
uint8_t* FUN_141b42900(uint8_t*);
void FUN_14148a8b0(uint8_t*);
void FUN_14148a9a0(uint8_t*);
void FUN_14148aae0(uint8_t*, uint8_t*);
void FUN_141b0f2e0(uint8_t*, uint8_t*, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);

void FUN_1409fdd40(uint8_t* self)
{
    uint64_t l88[5];
    uint64_t l60[6];
    uint64_t l30[5];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint8_t* r1;
    uint8_t* r2;
    uint8_t* r3;
    uint64_t t4;
    uint8_t* r5;
    uint8_t* r6;
    uint8_t* r7;
    uint8_t* r8;
    uint64_t t9;
    uint64_t r10;
    uint64_t t11;
    uint64_t t12;
    uint64_t t13;
    FUN_141489d80(((uint8_t*)l30), 0);
    r0 = FUN_141b42900(DAT_145a5fdd8);
    r1 = FUN_1401bd4c0();
    r2 = FUN_141489d30(((uint8_t*)l88), r1);
    r3 = FUN_14148b6d0(((uint8_t*)l30), r0);
    FUN_14148aae0(r3, r2);
    t4 = DAT_1436d4b40;
    r5 = FUN_141b42900(DAT_145a5fde0);
    r6 = FUN_141489d30(((uint8_t*)l88), (uint8_t*)t4);
    r7 = FUN_14148b6d0(((uint8_t*)l30), r5);
    FUN_14148aae0(r7, r6);
    r8 = FUN_141488c10(((uint8_t*)l60));
    t9 = *(uint64_t*)(r8);
    r10 = ((uint64_t (*)(uint8_t*, uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x8))(r8, ((uint8_t*)l88), ((uint8_t*)l30));
    FUN_1409fe5e0((self + 0x20), (uint8_t*)r10);
    if ((*(uint64_t*)((uint8_t*)l88 + 0x18) >= (uint64_t)0x10)) {
        t11 = *(uint64_t*)((uint8_t*)l88);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t11, false);
        v0 = (uint8_t*)t11;
    } else {
        v0 = r6;
    }
    t12 = *(uint64_t*)((uint8_t*)l60 + 0x20);
    *(uint64_t*)((uint8_t*)l88 + 0x18) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l88 + 0x10) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l88) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)l60) = (uint64_t)DAT_142d12f70;
    if ((t12 >= (uint64_t)0x10)) {
        t13 = *(uint64_t*)((uint8_t*)l60 + 0x8);
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, (uint8_t*)t13, false);
        v1 = (uint8_t*)t13;
    } else {
        v1 = v0;
    }
    *(uint64_t*)((uint8_t*)l60 + 0x20) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l60 + 0x18) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l60 + 0x8) = (uint8_t)0x0;
    FUN_14148a9a0(((uint8_t*)l60));
    FUN_14148a8b0(((uint8_t*)l30));
}
}   // namespace f4m_1409fdd40

// @f4 0x1409fdee0
namespace f4m_1409fdee0 {
struct UpdateLock
{
    long ownerThread;
    long depth;

    void Release()
    {
        long previous = depth;
        long remaining = previous - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void FUN_1400244d0(UpdateLock* lock, uint32_t spinCount);
void FUN_141b0b220(void* destination, const void* source, size_t size, uint8_t alignment);

struct UpdateGuard
{
    UpdateLock* lock;

    void Enter(UpdateLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

struct BufferUpdate
{
    void* dispatch;
    uint32_t state;
    UpdateLock updateLock;
    void* destination;
    uint8_t destinationState[0x170];
    volatile bool updatesDisabled;
    uint8_t sourceState[0x1f];
    const void* source;
    uint32_t sourceSize;
};

void FUN_1409fdee0(BufferUpdate* update)
{
    if (update->source && update->sourceSize > 0)
    {
        UpdateGuard guard;
        guard.Enter(&update->updateLock);
        if (update->destination && !update->updatesDisabled)
            FUN_141b0b220(update->destination, update->source, update->sourceSize, 4);
        guard.Leave();
    }
}
}   // namespace f4m_1409fdee0

// @f4 0x1409fdf80
namespace f4m_1409fdf80 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t FUN_1409fdf80(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::FUN_1409fdf80(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_1409fdf80

// @f4 0x1409fdfb0
namespace f4m_1409fdfb0 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t FUN_1409fdfb0(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_1409fdfb0

// @f4 0x1409fdff0
namespace f4m_1409fdff0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fdff0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fdff0
