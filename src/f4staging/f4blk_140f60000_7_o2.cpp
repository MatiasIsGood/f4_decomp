// src/f4staging/f4blk_140f60000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140f67140
namespace f4m_140f67140 {
struct HashMap_140f67140
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140f65af0(HashMap_140f67140* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140f66ea0(HashMap_140f67140* map);

void FUN_140f67140(HashMap_140f67140* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140f65af0(map, map->entries, keyHash, key, value, &result))
        FUN_140f66ea0(map);
}
}   // namespace f4m_140f67140

// @f4 0x140f67260
namespace f4m_140f67260 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_140f67260
{
    explicit BSAutoLock_140f67260(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140f67260() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // CRC32 of a 64-bit value

class Registry_140f67260
{
public:
    bool FUN_140f67260(const uint64_t* key, void* value);
    bool FUN_140f648c0(const uint64_t* key, void* value) throw();

    char pad00[0x20];
    struct Map
    {
        bool FUN_140dda6b0(void* entries, uint32_t hash, const uint64_t* key, void* value) throw();
        void FUN_140f67140(const uint64_t* key, void* value) throw();

        char pad00[0x20];
        void* entries;      // 0x20
    } map;                  // 0x20
    BSSpinLock lock;        // 0x48
};

// Adds the key's value under the lock: an existing entry is updated in place; otherwise FUN_140f648c0 decides whether to insert.
bool Registry_140f67260::FUN_140f67260(const uint64_t* key, void* value)
{
    bool result = true;
    BSAutoLock_140f67260 guard(&lock);
    uint32_t hash;
    FUN_141b10830(hash, *key, 0);
    Map& table = map;
    if (!table.FUN_140dda6b0(table.entries, hash, key, value))
    {
        if (FUN_140f648c0(key, value))
            table.FUN_140f67140(key, value);
        else
            result = false;
    }
    return result;
}
}   // namespace f4m_140f67260

// @f4 0x140f673a0
namespace f4m_140f673a0 {
struct Manager140f673a0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140f673a0* DAT_1458cd0a0;
// Register (id, object) in the manager's handle table.
void FUN_14000eea0(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140f673a0 {
    uint32_t id;

    bool FUN_140f673a0(void* const* object);
};

bool Visitor140f673a0::FUN_140f673a0(void* const* object)
{
    if (*object != NULL)
    {
        FUN_14000eea0(DAT_1458cd0a0->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140f673a0

// @f4 0x140f673f0
namespace f4m_140f673f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f673f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f673f0

// @f4 0x140f67460
namespace f4m_140f67460 {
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

int FUN_140f67460(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_140f67460

// @f4 0x140f674c0
namespace f4m_140f674c0 {
// FUN_140f674c0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140f674c0;

class Checker_140f674c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140f674c0* a_item);  // 20
};

struct Callback_140f674c0 {
    bool*              result;   // 00
    Checker_140f674c0* checker;  // 08

    uint32_t FUN_140f674c0(void* a_key, Item_140f674c0* a_item);
};

uint32_t Callback_140f674c0::FUN_140f674c0(void* a_key, Item_140f674c0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140f674c0

// @f4 0x140f67500
namespace f4m_140f67500 {
struct HandlerName {
    const char* text;
};

struct HandlerRegistration {
    const void* const* dispatch;
};

struct HandlerRegistryEntry {
    HandlerName name;
    HandlerRegistration* creator;
    HandlerRegistryEntry* next;
};

struct HandlerRegistry {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const HandlerRegistryEntry* chainEnd;
    HandlerRegistryEntry inlineEntries[256];
    HandlerRegistryEntry* entries;
};

struct HandlerManager {
    BSSpinLock lock;
    HandlerRegistry handlers;
};


HandlerName* FUN_141b41d40(HandlerName* name, const char* text);
void FUN_141b41e60(HandlerName* name);
HandlerManager* FUN_140f66d10();
void FUN_140f8c1d0(HandlerRegistry* registry, const HandlerName& name,
                   HandlerRegistration* const* registration);
int FUN_142936bcc(void (*cleanup)());

extern uint32_t DAT_145ad6280;
extern uint32_t DAT_145ad6388;
extern uint32_t DAT_145ad6490;
extern uint32_t DAT_145ad6598;
extern uint32_t DAT_145ad66a0;
extern HandlerRegistration DAT_145ad6278;
extern HandlerRegistration DAT_145ad6288;
extern HandlerRegistration DAT_145ad6290;
extern HandlerRegistration DAT_145ad6298;
extern HandlerRegistration DAT_145ad62a0;
extern HandlerRegistration DAT_145ad62a8;
extern HandlerRegistration DAT_145ad62b0;
extern HandlerRegistration DAT_145ad62b8;
extern HandlerRegistration DAT_145ad62c0;
extern HandlerRegistration DAT_145ad62c8;
extern HandlerRegistration DAT_145ad62d0;
extern HandlerRegistration DAT_145ad62d8;
extern HandlerRegistration DAT_145ad62e0;
extern HandlerRegistration DAT_145ad62e8;
extern HandlerRegistration DAT_145ad62f0;
extern HandlerRegistration DAT_145ad62f8;
extern HandlerRegistration DAT_145ad6300;
extern HandlerRegistration DAT_145ad6308;
extern HandlerRegistration DAT_145ad6310;
extern HandlerRegistration DAT_145ad6318;
extern HandlerRegistration DAT_145ad6320;
extern HandlerRegistration DAT_145ad6328;
extern HandlerRegistration DAT_145ad6330;
extern HandlerRegistration DAT_145ad6338;
extern HandlerRegistration DAT_145ad6340;
extern HandlerRegistration DAT_145ad6348;
extern HandlerRegistration DAT_145ad6350;
extern HandlerRegistration DAT_145ad6358;
extern HandlerRegistration DAT_145ad6360;
extern HandlerRegistration DAT_145ad6368;
extern HandlerRegistration DAT_145ad6370;
extern HandlerRegistration DAT_145ad6378;
extern HandlerRegistration DAT_145ad6380;
extern HandlerRegistration DAT_145ad6390;
extern HandlerRegistration DAT_145ad6398;
extern HandlerRegistration DAT_145ad63a0;
extern HandlerRegistration DAT_145ad63a8;
extern HandlerRegistration DAT_145ad63b0;
extern HandlerRegistration DAT_145ad63b8;
extern HandlerRegistration DAT_145ad63c0;
extern HandlerRegistration DAT_145ad63c8;
extern HandlerRegistration DAT_145ad63d0;
extern HandlerRegistration DAT_145ad63d8;
extern HandlerRegistration DAT_145ad63e0;
extern HandlerRegistration DAT_145ad63e8;
extern HandlerRegistration DAT_145ad63f0;
extern HandlerRegistration DAT_145ad63f8;
extern HandlerRegistration DAT_145ad6400;
extern HandlerRegistration DAT_145ad6408;
extern HandlerRegistration DAT_145ad6410;
extern HandlerRegistration DAT_145ad6418;
extern HandlerRegistration DAT_145ad6420;
extern HandlerRegistration DAT_145ad6428;
extern HandlerRegistration DAT_145ad6430;
extern HandlerRegistration DAT_145ad6438;
extern HandlerRegistration DAT_145ad6440;
extern HandlerRegistration DAT_145ad6448;
extern HandlerRegistration DAT_145ad6450;
extern HandlerRegistration DAT_145ad6458;
extern HandlerRegistration DAT_145ad6460;
extern HandlerRegistration DAT_145ad6468;
extern HandlerRegistration DAT_145ad6470;
extern HandlerRegistration DAT_145ad6478;
extern HandlerRegistration DAT_145ad6480;
extern HandlerRegistration DAT_145ad6488;
extern HandlerRegistration DAT_145ad6498;
extern HandlerRegistration DAT_145ad64a0;
extern HandlerRegistration DAT_145ad64a8;
extern HandlerRegistration DAT_145ad64b0;
extern HandlerRegistration DAT_145ad64b8;
extern HandlerRegistration DAT_145ad64c0;
extern HandlerRegistration DAT_145ad64c8;
extern HandlerRegistration DAT_145ad64d0;
extern HandlerRegistration DAT_145ad64d8;
extern HandlerRegistration DAT_145ad64e0;
extern HandlerRegistration DAT_145ad64e8;
extern HandlerRegistration DAT_145ad64f0;
extern HandlerRegistration DAT_145ad64f8;
extern HandlerRegistration DAT_145ad6500;
extern HandlerRegistration DAT_145ad6508;
extern HandlerRegistration DAT_145ad6510;
extern HandlerRegistration DAT_145ad6518;
extern HandlerRegistration DAT_145ad6520;
extern HandlerRegistration DAT_145ad6528;
extern HandlerRegistration DAT_145ad6530;
extern HandlerRegistration DAT_145ad6538;
extern HandlerRegistration DAT_145ad6540;
extern HandlerRegistration DAT_145ad6548;
extern HandlerRegistration DAT_145ad6550;
extern HandlerRegistration DAT_145ad6558;
extern HandlerRegistration DAT_145ad6560;
extern HandlerRegistration DAT_145ad6568;
extern HandlerRegistration DAT_145ad6570;
extern HandlerRegistration DAT_145ad6578;
extern HandlerRegistration DAT_145ad6580;
extern HandlerRegistration DAT_145ad6588;
extern HandlerRegistration DAT_145ad6590;
extern HandlerRegistration DAT_145ad65a0;
extern HandlerRegistration DAT_145ad65a8;
extern HandlerRegistration DAT_145ad65b0;
extern HandlerRegistration DAT_145ad65b8;
extern HandlerRegistration DAT_145ad65c0;
extern HandlerRegistration DAT_145ad65c8;
extern HandlerRegistration DAT_145ad65d0;
extern HandlerRegistration DAT_145ad65d8;
extern HandlerRegistration DAT_145ad65e0;
extern HandlerRegistration DAT_145ad65e8;
extern HandlerRegistration DAT_145ad65f0;
extern HandlerRegistration DAT_145ad65f8;
extern HandlerRegistration DAT_145ad6600;
extern HandlerRegistration DAT_145ad6608;
extern HandlerRegistration DAT_145ad6610;
extern HandlerRegistration DAT_145ad6618;
extern HandlerRegistration DAT_145ad6620;
extern HandlerRegistration DAT_145ad6628;
extern HandlerRegistration DAT_145ad6630;
extern HandlerRegistration DAT_145ad6638;
extern HandlerRegistration DAT_145ad6640;
extern HandlerRegistration DAT_145ad6648;
extern HandlerRegistration DAT_145ad6650;
extern HandlerRegistration DAT_145ad6658;
extern HandlerRegistration DAT_145ad6660;
extern HandlerRegistration DAT_145ad6668;
extern HandlerRegistration DAT_145ad6670;
extern HandlerRegistration DAT_145ad6678;
extern HandlerRegistration DAT_145ad6680;
extern HandlerRegistration DAT_145ad6688;
extern HandlerRegistration DAT_145ad6690;
extern HandlerRegistration DAT_145ad6698;
extern HandlerRegistration DAT_145ad66a8;
extern HandlerRegistration DAT_145ad66b0;
extern HandlerRegistration DAT_145ad66b8;
extern HandlerRegistration DAT_145ad66c0;
extern HandlerRegistration DAT_145ad66c8;
extern HandlerRegistration DAT_145ad66d0;
extern HandlerRegistration DAT_145ad66d8;
extern HandlerRegistration DAT_145ad66e0;
extern HandlerRegistration DAT_145ad66e8;
extern HandlerRegistration DAT_145ad66f0;
extern HandlerRegistration DAT_145ad66f8;
extern HandlerRegistration DAT_145ad6700;
extern HandlerRegistration DAT_145ad6708;
extern HandlerRegistration DAT_145ad6710;
extern HandlerRegistration DAT_145ad6718;
extern const void* const DAT_142d4cc38[];
extern const void* const DAT_142d4cc58[];
extern const void* const DAT_142d4ccb0[];
extern const void* const DAT_142d4ccd0[];
extern const void* const DAT_142d4cd28[];
extern const void* const DAT_142d4cd48[];
extern const void* const DAT_142d4cda0[];
extern const void* const DAT_142d4cdc0[];
extern const void* const DAT_142d4ce18[];
extern const void* const DAT_142d4ce38[];
extern const void* const DAT_142d4ce90[];
extern const void* const DAT_142d4ceb0[];
extern const void* const DAT_142d4cf10[];
extern const void* const DAT_142d4cf30[];
extern const void* const DAT_142d4cf90[];
extern const void* const DAT_142d4cfb0[];
extern const void* const DAT_142d4d008[];
extern const void* const DAT_142d4d028[];
extern const void* const DAT_142d4d088[];
extern const void* const DAT_142d4d0a8[];
extern const void* const DAT_142d4d108[];
extern const void* const DAT_142d4d128[];
extern const void* const DAT_142d4d180[];
extern const void* const DAT_142d4d1a0[];
extern const void* const DAT_142d4d1f8[];
extern const void* const DAT_142d4d218[];
extern const void* const DAT_142d4d278[];
extern const void* const DAT_142d4d298[];
extern const void* const DAT_142d4d2f0[];
extern const void* const DAT_142d4d310[];
extern const void* const DAT_142d4d368[];
extern const void* const DAT_142d4d388[];
extern const void* const DAT_142d4d3e8[];
extern const void* const DAT_142d4d408[];
extern const void* const DAT_142d4d468[];
extern const void* const DAT_142d4d488[];
extern const void* const DAT_142d4d4d8[];
extern const void* const DAT_142d4d4f8[];
extern const void* const DAT_142d4d550[];
extern const void* const DAT_142d4d570[];
extern const void* const DAT_142d4d5c8[];
extern const void* const DAT_142d4d5e8[];
extern const void* const DAT_142d4d640[];
extern const void* const DAT_142d4d660[];
extern const void* const DAT_142d4d6b0[];
extern const void* const DAT_142d4d6d0[];
extern const void* const DAT_142d4d730[];
extern const void* const DAT_142d4d750[];
extern const void* const DAT_142d4d7a8[];
extern const void* const DAT_142d4d7c8[];
extern const void* const DAT_142d4d820[];
extern const void* const DAT_142d4d840[];
extern const void* const DAT_142d4d8a0[];
extern const void* const DAT_142d4d8c0[];
extern const void* const DAT_142d4d918[];
extern const void* const DAT_142d4d938[];
extern const void* const DAT_142d4d998[];
extern const void* const DAT_142d4d9b8[];
extern const void* const DAT_142d4da10[];
extern const void* const DAT_142d4da30[];
extern const void* const DAT_142d4da88[];
extern const void* const DAT_142d4daa8[];
extern const void* const DAT_142d4db00[];
extern const void* const DAT_142d4db20[];
extern const void* const DAT_142d4db78[];
extern const void* const DAT_142d4db98[];
extern const void* const DAT_142d4dbf0[];
extern const void* const DAT_142d4dc10[];
extern const void* const DAT_142d4dc68[];
extern const void* const DAT_142d4dc88[];
extern const void* const DAT_142d4dce0[];
extern const void* const DAT_142d4dd00[];
extern const void* const DAT_142d4dd58[];
extern const void* const DAT_142d4dd78[];
extern const void* const DAT_142d4ddd0[];
extern const void* const DAT_142d4ddf0[];
extern const void* const DAT_142d4de50[];
extern const void* const DAT_142d4de70[];
extern const void* const DAT_142d4dec8[];
extern const void* const DAT_142d4dee8[];
extern const void* const DAT_142d4df40[];
extern const void* const DAT_142d4df60[];
extern const void* const DAT_142d4dfc0[];
extern const void* const DAT_142d4dfe0[];
extern const void* const DAT_142d4e040[];
extern const void* const DAT_142d4e060[];
extern const void* const DAT_142d4e0b8[];
extern const void* const DAT_142d4e0d8[];
extern const void* const DAT_142d4e130[];
extern const void* const DAT_142d4e150[];
extern const void* const DAT_142d4e1a0[];
extern const void* const DAT_142d4e1c0[];
extern const void* const DAT_142d4e218[];
extern const void* const DAT_142d4e238[];
extern const void* const DAT_142d4e290[];
extern const void* const DAT_142d4e2b0[];
extern const void* const DAT_142d4e308[];
extern const void* const DAT_142d4e328[];
extern const void* const DAT_142d4e380[];
extern const void* const DAT_142d4e3a0[];
extern const void* const DAT_142d4e3f8[];
extern const void* const DAT_142d4e418[];
extern const void* const DAT_142d4e470[];
extern const void* const DAT_142d4e490[];
extern const void* const DAT_142d4e4f0[];
extern const void* const DAT_142d4e510[];
extern const void* const DAT_142d4e568[];
extern const void* const DAT_142d4e588[];
extern const void* const DAT_142d4e5e0[];
extern const void* const DAT_142d4e600[];
extern const void* const DAT_142d4e660[];
extern const void* const DAT_142d4e680[];
extern const void* const DAT_142d4e6d8[];
extern const void* const DAT_142d4e6f8[];
extern const void* const DAT_142d4e750[];
extern const void* const DAT_142d4e770[];
extern const void* const DAT_142d4e7c8[];
extern const void* const DAT_142d4e7e8[];
extern const void* const DAT_142d4e840[];
extern const void* const DAT_142d4e860[];
extern const void* const DAT_142d4e8b8[];
extern const void* const DAT_142d4e8d8[];
extern const void* const DAT_142d4e930[];
extern const void* const DAT_142d4e950[];
extern const void* const DAT_142d4e9a8[];
extern const void* const DAT_142d4e9c8[];
extern const void* const DAT_142d4ea20[];
extern const void* const DAT_142d4ea40[];
extern const void* const DAT_142d4ea98[];
extern const void* const DAT_142d4eab8[];
extern const void* const DAT_142d4eb10[];
extern const void* const DAT_142d4eb30[];
extern const void* const DAT_142d4eb88[];
extern const void* const DAT_142d4eba8[];
extern const void* const DAT_142d4ec10[];
extern const void* const DAT_142d4ec30[];
extern const void* const DAT_142d4ec88[];
extern const void* const DAT_142d4eca8[];
extern const void* const DAT_142d4ecf8[];
extern const void* const DAT_142d4ed18[];
extern const void* const DAT_142d4ed70[];
extern const void* const DAT_142d4ed90[];
extern const void* const DAT_142d4ede8[];
extern const void* const DAT_142d4ee08[];
extern const void* const DAT_142d4ee68[];
extern const void* const DAT_142d4ee88[];
extern const void* const DAT_142d4eee8[];
extern const void* const DAT_142d4ef08[];
extern const void* const DAT_142d4ef60[];
extern const void* const DAT_142d4ef80[];
extern const void* const DAT_142d4efd8[];
extern const void* const DAT_142d4eff8[];
extern const void* const DAT_142d4f050[];
extern const void* const DAT_142d4f070[];
extern const void* const DAT_142d4f0c8[];
extern const void* const DAT_142d4f0e8[];
extern const void* const DAT_142d4f148[];
extern const void* const DAT_142d4f168[];
extern const void* const DAT_142d4f1c8[];
extern const void* const DAT_142d4f1e8[];
extern const void* const DAT_142d4f248[];
extern const void* const DAT_142d4f268[];
extern const void* const DAT_142d4f2c8[];
extern const void* const DAT_142d4f2e8[];
extern const void* const DAT_142d4f340[];
extern const void* const DAT_142d4f360[];
extern const void* const DAT_142d4f3c0[];
extern const void* const DAT_142d4f3e0[];
extern const void* const DAT_142d4f438[];
extern const void* const DAT_142d4f458[];
extern const void* const DAT_142d4f4b8[];
extern const void* const DAT_142d4f4d8[];
extern const void* const DAT_142d4f538[];
extern const void* const DAT_142d4f558[];
extern const void* const DAT_142d4f5b8[];
extern const void* const DAT_142d4f5d8[];
extern const void* const DAT_142d4f630[];
extern const void* const DAT_142d4f650[];
extern const void* const DAT_142d4f6a8[];
extern const void* const DAT_142d4f6c8[];
extern const void* const DAT_142d4f728[];
extern const void* const DAT_142d4f748[];
extern const void* const DAT_142d4f7a0[];
extern const void* const DAT_142d4f7c0[];
extern const void* const DAT_142d4f818[];
extern const void* const DAT_142d4f838[];
extern const void* const DAT_142d4f890[];
extern const void* const DAT_142d4f8b0[];
extern const void* const DAT_142d4f910[];
extern const void* const DAT_142d4f930[];
extern const void* const DAT_142d4f988[];
extern const void* const DAT_142d4f9a8[];
extern const void* const DAT_142d4fa08[];
extern const void* const DAT_142d4fa28[];
extern const void* const DAT_142d4fa88[];
extern const void* const DAT_142d4faa8[];
extern const void* const DAT_142d4fb00[];
extern const void* const DAT_142d4fb20[];
extern const void* const DAT_142d4fb78[];
extern const void* const DAT_142d4fb98[];
extern const void* const DAT_142d4fbf0[];
extern const void* const DAT_142d4fc10[];
HandlerRegistration* FUN_140f72bd0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f72c20(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74930(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f72720(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74840(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f73bc0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74bb0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74700(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f741b0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f748e0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74e30(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f73260(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74e80(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f732b0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74ed0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f73d00(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f73cb0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f73e90(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f743e0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f72a90(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74480(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f73da0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f736c0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74fc0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74f70(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f72db0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f72ea0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f72e00(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f72e50(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74340(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f750b0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f751a0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74ca0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f73530(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74b10(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74070(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f740c0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74d90(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74de0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f734e0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74610(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f733a0(HandlerRegistration* registration, const HandlerName& name);
HandlerRegistration* FUN_140f74f20(HandlerRegistration* registration, const HandlerName& name);
void FUN_142be7cc0();
void FUN_142be75e0();
void FUN_142be75d0();
void FUN_142be75c0();
void FUN_142be7b00();
void FUN_142be79d0();
void FUN_142be7b50();
void FUN_142be7c50();
void FUN_142be79c0();
void FUN_142be7b40();
void FUN_142be7c40();
void FUN_142be7c70();
void FUN_142be7c80();
void FUN_142be7ca0();
void FUN_142be7cb0();
void FUN_142be7690();
void FUN_142be76a0();
void FUN_142be7910();
void FUN_142be7580();
void FUN_142be7b70();
void FUN_142be76c0();
void FUN_142be7630();
void FUN_142be76d0();
void FUN_142be7640();
void FUN_142be7ab0();
void FUN_142be7ae0();
void FUN_142be7aa0();
void FUN_142be7ad0();
void FUN_142be7970();
void FUN_142be78a0();
void FUN_142be7840();
void FUN_142be7850();
void FUN_142be7880();
void FUN_142be7890();
void FUN_142be7870();
void FUN_142be7860();
void FUN_142be7810();
void FUN_142be77f0();
void FUN_142be77e0();
void FUN_142be7800();
void FUN_142be7820();
void FUN_142be7830();
void FUN_142be78e0();
void FUN_142be78d0();
void FUN_142be7650();
void FUN_142be7660();
void FUN_142be7590();
void FUN_142be75a0();
void FUN_142be7670();
void FUN_142be7680();
void FUN_142be7950();
void FUN_142be77c0();
void FUN_142be7a60();
void FUN_142be7710();
void FUN_142be74f0();
void FUN_142be7bb0();
void FUN_142be7990();
void FUN_142be7980();
void FUN_142be7a40();
void FUN_142be76b0();
void FUN_142be7700();
void FUN_142be79f0();
void FUN_142be7550();
void FUN_142be7510();
void FUN_142be7500();
void FUN_142be7b30();
void FUN_142be7b20();
void FUN_142be78c0();
void FUN_142be78b0();
void FUN_142be7af0();
void FUN_142be7a00();
void FUN_142be7790();
void FUN_142be7740();
void FUN_142be77b0();
void FUN_142be7760();
void FUN_142be7b80();
void FUN_142be7ba0();
void FUN_142be7570();
void FUN_142be7560();
void FUN_142be77a0();
void FUN_142be7750();
void FUN_142be7960();
void FUN_142be7930();
void FUN_142be7730();
void FUN_142be7540();
void FUN_142be7520();
void FUN_142be7530();
void FUN_142be7a10();
void FUN_142be7a20();
void FUN_142be7a90();
void FUN_142be7a80();
void FUN_142be7cd0();
void FUN_142be7d70();
void FUN_142be7d00();
void FUN_142be7cf0();
void FUN_142be7d50();
void FUN_142be7400();
void FUN_142be7470();
void FUN_142be7420();
void FUN_142be7430();
void FUN_142be7440();
void FUN_142be7450();
void FUN_142be7460();
void FUN_142be7ce0();
void FUN_142be7410();
void FUN_142be74e0();
void FUN_142be74c0();
void FUN_142be7d60();
void FUN_142be74d0();
void FUN_142be79e0();
void FUN_142be7b10();
void FUN_142be7be0();
void FUN_142be76e0();
void FUN_142be7bf0();
void FUN_142be76f0();
void FUN_142be7c00();
void FUN_142be7900();
void FUN_142be78f0();
void FUN_142be7940();
void FUN_142be7a50();
void FUN_142be75b0();
void FUN_142be7a70();
void FUN_142be7920();
void FUN_142be77d0();
void FUN_142be7c30();
void FUN_142be7c20();
void FUN_142be75f0();
void FUN_142be7620();
void FUN_142be7600();
void FUN_142be7610();
void FUN_142be7a30();
void FUN_142be7c60();
void FUN_142be7c90();
void FUN_142be7b90();
void FUN_142be7780();
void FUN_142be7b60();
void FUN_142be79a0();
void FUN_142be79b0();
void FUN_142be7bc0();
void FUN_142be7bd0();
void FUN_142be7770();
void FUN_142be7ac0();
void FUN_142be7720();
void FUN_142be7c10();

template <uint32_t Mask>
inline void RegisterHandler(uint32_t& flags, HandlerRegistration& storage, const char* text,
                            const void* const* factoryDispatch, const void* const* creatorDispatch,
                            void (*cleanup)())
{
    const uint32_t state = flags;
    if ((state & Mask) == 0) {
        flags = state | Mask;
        HandlerName name;
        const HandlerName& handlerName = *FUN_141b41d40(&name, text);
        storage.dispatch = factoryDispatch;
        HandlerRegistration* registration = &storage;
        HandlerRegistry* registry = &FUN_140f66d10()->handlers;
        FUN_140f8c1d0(registry, handlerName, &registration);
        storage.dispatch = creatorDispatch;
        FUN_141b41e60(&name);
        FUN_142936bcc(cleanup);
    }
}

typedef HandlerRegistration* (*FactoryConstructor)(HandlerRegistration*, const HandlerName&);

template <uint32_t Mask, FactoryConstructor Construct>
inline void RegisterHandler(uint32_t& flags, HandlerRegistration& storage, const char* text,
                            void (*cleanup)())
{
    const uint32_t state = flags;
    if ((state & Mask) == 0) {
        flags = state | Mask;
        {
            HandlerName name;
            Construct(&storage, *FUN_141b41d40(&name, text));
            FUN_141b41e60(&name);
        }
        FUN_142936bcc(cleanup);
    }
}

void FUN_140f67500()
{
    RegisterHandler<0x1u>(
        DAT_145ad6280, DAT_145ad6278, "WeaponSwingHandler",
        DAT_142d4cc38, DAT_142d4cc58, FUN_142be7cc0);
    RegisterHandler<0x2u>(
        DAT_145ad6280, DAT_145ad6288, "AttackWinStartHandler",
        DAT_142d4ccb0, DAT_142d4ccd0, FUN_142be75e0);
    RegisterHandler<0x4u>(
        DAT_145ad6280, DAT_145ad6290, "AttackWinEndHandler",
        DAT_142d4cd28, DAT_142d4cd48, FUN_142be75d0);
    RegisterHandler<0x8u>(
        DAT_145ad6280, DAT_145ad6298, "AttackStopHandler",
        DAT_142d4cda0, DAT_142d4cdc0, FUN_142be75c0);
    RegisterHandler<0x10u>(
        DAT_145ad6280, DAT_145ad62a0, "RecoilStopHandler",
        DAT_142d4ce18, DAT_142d4ce38, FUN_142be7b00);
    RegisterHandler<0x20u>(
        DAT_145ad6280, DAT_145ad62a8, "LeftHandSpellFireHandler",
        DAT_142d4ce90, DAT_142d4ceb0, FUN_142be79d0);
    RegisterHandler<0x40u>(
        DAT_145ad6280, DAT_145ad62b0, "RightHandSpellFireHandler",
        DAT_142d4cf10, DAT_142d4cf30, FUN_142be7b50);
    RegisterHandler<0x80u>(
        DAT_145ad6280, DAT_145ad62b8, "VoiceSpellFireHandler",
        DAT_142d4cf90, DAT_142d4cfb0, FUN_142be7c50);
    RegisterHandler<0x100u>(
        DAT_145ad6280, DAT_145ad62c0, "LeftHandSpellCastHandler",
        DAT_142d4d008, DAT_142d4d028, FUN_142be79c0);
    RegisterHandler<0x200u>(
        DAT_145ad6280, DAT_145ad62c8, "RightHandSpellCastHandler",
        DAT_142d4d088, DAT_142d4d0a8, FUN_142be7b40);
    RegisterHandler<0x400u>(
        DAT_145ad6280, DAT_145ad62d0, "VoiceSpellCastHandler",
        DAT_142d4d108, DAT_142d4d128, FUN_142be7c40);
    RegisterHandler<0x800u>(
        DAT_145ad6280, DAT_145ad62d8, "WeaponBeginDrawHandler",
        DAT_142d4d180, DAT_142d4d1a0, FUN_142be7c70);
    RegisterHandler<0x1000u>(
        DAT_145ad6280, DAT_145ad62e0, "WeaponBeginSheatheHandler",
        DAT_142d4d1f8, DAT_142d4d218, FUN_142be7c80);
    RegisterHandler<0x2000u>(
        DAT_145ad6280, DAT_145ad62e8, "WeaponDrawHandler",
        DAT_142d4d278, DAT_142d4d298, FUN_142be7ca0);
    RegisterHandler<0x4000u>(
        DAT_145ad6280, DAT_145ad62f0, "WeaponSheatheHandler",
        DAT_142d4d2f0, DAT_142d4d310, FUN_142be7cb0);
    RegisterHandler<0x8000u>(
        DAT_145ad6280, DAT_145ad62f8, "CameraOverrideStartHandler",
        DAT_142d4d368, DAT_142d4d388, FUN_142be7690);
    RegisterHandler<0x10000u>(
        DAT_145ad6280, DAT_145ad6300, "CameraOverrideStopHandler",
        DAT_142d4d3e8, DAT_142d4d408, FUN_142be76a0);
    RegisterHandler<0x20000u>(
        DAT_145ad6280, DAT_145ad6308, "HitFrameHandler",
        DAT_142d4d468, DAT_142d4d488, FUN_142be7910);
    RegisterHandler<0x40000u>(
        DAT_145ad6280, DAT_145ad6310, "AnticipateAttackHandler",
        DAT_142d4d4d8, DAT_142d4d4f8, FUN_142be7580);
    RegisterHandler<0x80000u>(
        DAT_145ad6280, DAT_145ad6318, "StaggeredStopHandler",
        DAT_142d4d550, DAT_142d4d570, FUN_142be7b70);
    RegisterHandler<0x100000u>(
        DAT_145ad6280, DAT_145ad6320, "ChairEnterHandler",
        DAT_142d4d5c8, DAT_142d4d5e8, FUN_142be76c0);
    RegisterHandler<0x200000u>(
        DAT_145ad6280, DAT_145ad6328, "BedEnterHandler",
        DAT_142d4d640, DAT_142d4d660, FUN_142be7630);
    RegisterHandler<0x400000u>(
        DAT_145ad6280, DAT_145ad6330, "ChairFurnitureExitHandler",
        DAT_142d4d6b0, DAT_142d4d6d0, FUN_142be76d0);
    RegisterHandler<0x800000u>(
        DAT_145ad6280, DAT_145ad6338, "BedFurnitureExitHandler",
        DAT_142d4d730, DAT_142d4d750, FUN_142be7640);
    RegisterHandler<0x1000000u>(
        DAT_145ad6280, DAT_145ad6340, "PlayerChairEnterHandler",
        DAT_142d4d7a8, DAT_142d4d7c8, FUN_142be7ab0);
    RegisterHandler<0x2000000u>(
        DAT_145ad6280, DAT_145ad6348, "PlayerTerminalEnterHandler",
        DAT_142d4d820, DAT_142d4d840, FUN_142be7ae0);
    RegisterHandler<0x4000000u>(
        DAT_145ad6280, DAT_145ad6350, "PlayerBedEnterHandler",
        DAT_142d4d8a0, DAT_142d4d8c0, FUN_142be7aa0);
    RegisterHandler<0x8000000u>(
        DAT_145ad6280, DAT_145ad6358, "PlayerFurnitureExitHandler",
        DAT_142d4d918, DAT_142d4d938, FUN_142be7ad0);
    RegisterHandler<0x10000000u>(
        DAT_145ad6280, DAT_145ad6360, "KillActorHandler",
        DAT_142d4d998, DAT_142d4d9b8, FUN_142be7970);
    RegisterHandler<0x20000000u>(
        DAT_145ad6280, DAT_145ad6368, "FlightTakeOffHandler",
        DAT_142d4da10, DAT_142d4da30, FUN_142be78a0);
    RegisterHandler<0x40000000u>(
        DAT_145ad6280, DAT_145ad6370, "FlightCruisingHandler",
        DAT_142d4da88, DAT_142d4daa8, FUN_142be7840);
    RegisterHandler<0x80000000u>(
        DAT_145ad6280, DAT_145ad6378, "FlightHoveringHandler",
        DAT_142d4db00, DAT_142d4db20, FUN_142be7850);
    RegisterHandler<0x1u>(
        DAT_145ad6388, DAT_145ad6380, "FlightLandingHandler",
        DAT_142d4db78, DAT_142d4db98, FUN_142be7880);
    RegisterHandler<0x2u>(
        DAT_145ad6388, DAT_145ad6390, "FlightPerchingHandler",
        DAT_142d4dbf0, DAT_142d4dc10, FUN_142be7890);
    RegisterHandler<0x4u>(
        DAT_145ad6388, DAT_145ad6398, "FlightLandHandler",
        DAT_142d4dc68, DAT_142d4dc88, FUN_142be7870);
    RegisterHandler<0x8u>(
        DAT_145ad6388, DAT_145ad63a0, "FlightLandEndHandler",
        DAT_142d4dce0, DAT_142d4dd00, FUN_142be7860);
    RegisterHandler<0x10u>(
        DAT_145ad6388, DAT_145ad63a8, "FlightActionHandler",
        DAT_142d4dd58, DAT_142d4dd78, FUN_142be7810);
    RegisterHandler<0x20u>(
        DAT_145ad6388, DAT_145ad63b0, "FlightActionEntryEndHandler",
        DAT_142d4ddd0, DAT_142d4ddf0, FUN_142be77f0);
    RegisterHandler<0x40u>(
        DAT_145ad6388, DAT_145ad63b8, "FlightActionEndHandler",
        DAT_142d4de50, DAT_142d4de70, FUN_142be77e0);
    RegisterHandler<0x80u>(
        DAT_145ad6388, DAT_145ad63c0, "FlightActionGrabHandler",
        DAT_142d4dec8, DAT_142d4dee8, FUN_142be7800);
    RegisterHandler<0x100u>(
        DAT_145ad6388, DAT_145ad63c8, "FlightActionReleaseHandler",
        DAT_142d4df40, DAT_142d4df60, FUN_142be7820);
    RegisterHandler<0x200u>(
        DAT_145ad6388, DAT_145ad63d0, "FlightCrashLandStartHandler",
        DAT_142d4dfc0, DAT_142d4dfe0, FUN_142be7830);
    RegisterHandler<0x400u>(
        DAT_145ad6388, DAT_145ad63d8, "HeadTrackingOnHandler",
        DAT_142d4e040, DAT_142d4e060, FUN_142be78e0);
    RegisterHandler<0x800u>(
        DAT_145ad6388, DAT_145ad63e0, "HeadTrackingOffHandler",
        DAT_142d4e0b8, DAT_142d4e0d8, FUN_142be78d0);
    RegisterHandler<0x1000u>(
        DAT_145ad6388, DAT_145ad63e8, "BowDrawnHandler",
        DAT_142d4e130, DAT_142d4e150, FUN_142be7650);
    RegisterHandler<0x2000u>(
        DAT_145ad6388, DAT_145ad63f0, "BowReleaseHandler",
        DAT_142d4e1a0, DAT_142d4e1c0, FUN_142be7660);
    RegisterHandler<0x4000u>(
        DAT_145ad6388, DAT_145ad63f8, "arrowAttachHandler",
        DAT_142d4e218, DAT_142d4e238, FUN_142be7590);
    RegisterHandler<0x8000u>(
        DAT_145ad6388, DAT_145ad6400, "arrowDetachHandler",
        DAT_142d4e290, DAT_142d4e2b0, FUN_142be75a0);
    RegisterHandler<0x10000u>(
        DAT_145ad6388, DAT_145ad6408, "BowZoomStartHandler",
        DAT_142d4e308, DAT_142d4e328, FUN_142be7670);
    RegisterHandler<0x20000u>(
        DAT_145ad6388, DAT_145ad6410, "BowZoomStopHandler",
        DAT_142d4e380, DAT_142d4e3a0, FUN_142be7680);
    RegisterHandler<0x40000u>(
        DAT_145ad6388, DAT_145ad6418, "InterruptCastHandler",
        DAT_142d4e3f8, DAT_142d4e418, FUN_142be7950);
    RegisterHandler<0x80000u>(
        DAT_145ad6388, DAT_145ad6420, "EndSummonAnimationHandler",
        DAT_142d4e470, DAT_142d4e490, FUN_142be77c0);
    RegisterHandler<0x100000u>(
        DAT_145ad6388, DAT_145ad6428, "PickNewIdleHandler",
        DAT_142d4e4f0, DAT_142d4e510, FUN_142be7a60);
    RegisterHandler<0x200000u>(
        DAT_145ad6388, DAT_145ad6430, "DeathStopHandler",
        DAT_142d4e568, DAT_142d4e588, FUN_142be7710);
    RegisterHandler<0x400000u>(
        DAT_145ad6388, DAT_145ad6438, "ActionActivateDoneHandler",
        DAT_142d4e5e0, DAT_142d4e600, FUN_142be74f0);
    RegisterHandler<0x800000u>(
        DAT_145ad6388, DAT_145ad6440, "StopHorseCameraHandler",
        DAT_142d4e660, DAT_142d4e680, FUN_142be7bb0);
    RegisterHandler<0x1000000u>(
        DAT_145ad6388, DAT_145ad6448, "KillMoveStartHandler",
        DAT_142d4e6d8, DAT_142d4e6f8, FUN_142be7990);
    RegisterHandler<0x2000000u>(
        DAT_145ad6388, DAT_145ad6450, "KillMoveEndHandler",
        DAT_142d4e750, DAT_142d4e770, FUN_142be7980);
    RegisterHandler<0x4000000u>(
        DAT_145ad6388, DAT_145ad6458, "PairedStopHandler",
        DAT_142d4e7c8, DAT_142d4e7e8, FUN_142be7a40);
    RegisterHandler<0x8000000u>(
        DAT_145ad6388, DAT_145ad6460, "CameraShakeHandler",
        DAT_142d4e840, DAT_142d4e860, FUN_142be76b0);
    RegisterHandler<0x10000000u>(
        DAT_145ad6388, DAT_145ad6468, "DeathEmoteHandler",
        DAT_142d4e8b8, DAT_142d4e8d8, FUN_142be7700);
    RegisterHandler<0x20000000u>(
        DAT_145ad6388, DAT_145ad6470, "MotionDrivenHandler",
        DAT_142d4e930, DAT_142d4e950, FUN_142be79f0);
    RegisterHandler<0x40000000u>(
        DAT_145ad6388, DAT_145ad6478, "AnimationDrivenHandler",
        DAT_142d4e9a8, DAT_142d4e9c8, FUN_142be7550);
    RegisterHandler<0x80000000u>(
        DAT_145ad6388, DAT_145ad6480, "AllowRotationHandler",
        DAT_142d4ea20, DAT_142d4ea40, FUN_142be7510);
    RegisterHandler<0x1u>(
        DAT_145ad6490, DAT_145ad6488, "AddRagdollHandler",
        DAT_142d4ea98, DAT_142d4eab8, FUN_142be7500);
    RegisterHandler<0x2u>(
        DAT_145ad6490, DAT_145ad6498, "RemoveRagdollHandler",
        DAT_142d4eb10, DAT_142d4eb30, FUN_142be7b30);
    RegisterHandler<0x4u>(
        DAT_145ad6490, DAT_145ad64a0, "RemoveCharacterControllerHandler",
        DAT_142d4eb88, DAT_142d4eba8, FUN_142be7b20);
    RegisterHandler<0x8u>(
        DAT_145ad6490, DAT_145ad64a8, "GetUpStartHandler",
        DAT_142d4ec10, DAT_142d4ec30, FUN_142be78c0);
    RegisterHandler<0x10u>(
        DAT_145ad6490, DAT_145ad64b0, "GetUpEndHandler",
        DAT_142d4ec88, DAT_142d4eca8, FUN_142be78b0);
    RegisterHandler<0x20u>(
        DAT_145ad6490, DAT_145ad64b8, "RagdollAndGetUpHandler",
        DAT_142d4ecf8, DAT_142d4ed18, FUN_142be7af0);
    RegisterHandler<0x40u>(
        DAT_145ad6490, DAT_145ad64c0, "MountDismountEndHandler",
        DAT_142d4ed70, DAT_142d4ed90, FUN_142be7a00);
    RegisterHandler<0x80u>(
        DAT_145ad6490, DAT_145ad64c8, "EnableCharacterBumperHandler",
        DAT_142d4ede8, DAT_142d4ee08, FUN_142be7790);
    RegisterHandler<0x100u>(
        DAT_145ad6490, DAT_145ad64d0, "DisableCharacterBumperHandler",
        DAT_142d4ee68, DAT_142d4ee88, FUN_142be7740);
    RegisterHandler<0x200u>(
        DAT_145ad6490, DAT_145ad64d8, "EnableCollisionHandler",
        DAT_142d4eee8, DAT_142d4ef08, FUN_142be77b0);
    RegisterHandler<0x400u>(
        DAT_145ad6490, DAT_145ad64e0, "DisableCollisionHandler",
        DAT_142d4ef60, DAT_142d4ef80, FUN_142be7760);
    RegisterHandler<0x800u>(
        DAT_145ad6490, DAT_145ad64e8, "StartFloatingHandler",
        DAT_142d4efd8, DAT_142d4eff8, FUN_142be7b80);
    RegisterHandler<0x1000u>(
        DAT_145ad6490, DAT_145ad64f0, "StopFloatingHandler",
        DAT_142d4f050, DAT_142d4f070, FUN_142be7ba0);
    RegisterHandler<0x2000u>(
        DAT_145ad6490, DAT_145ad64f8, "AnimationObjectLoadHandler",
        DAT_142d4f0c8, DAT_142d4f0e8, FUN_142be7570);
    RegisterHandler<0x4000u>(
        DAT_145ad6490, DAT_145ad6500, "AnimationObjectDrawHandler",
        DAT_142d4f148, DAT_142d4f168, FUN_142be7560);
    RegisterHandler<0x8000u>(
        DAT_145ad6490, DAT_145ad6508, "EnableCharacterPitchHandler",
        DAT_142d4f1c8, DAT_142d4f1e8, FUN_142be77a0);
    RegisterHandler<0x10000u>(
        DAT_145ad6490, DAT_145ad6510, "DisableCharacterPitchHandler",
        DAT_142d4f248, DAT_142d4f268, FUN_142be7750);
    RegisterHandler<0x20000u>(
        DAT_145ad6490, DAT_145ad6518, "JumpAnimEventHandler",
        DAT_142d4f2c8, DAT_142d4f2e8, FUN_142be7960);
    RegisterHandler<0x40000u>(
        DAT_145ad6490, DAT_145ad6520, "IdleDialogueEnterHandler",
        DAT_142d4f340, DAT_142d4f360, FUN_142be7930);
    RegisterHandler<0x80000u>(
        DAT_145ad6490, DAT_145ad6528, "IdleDialogueExitHandler",
        DAT_142d4f3c0, DAT_142d4f3e0, FUN_142be7730);
    RegisterHandler<0x100000u>(
        DAT_145ad6490, DAT_145ad6530, "AnimatedCameraStartHandler",
        DAT_142d4f438, DAT_142d4f458, FUN_142be7540);
    RegisterHandler<0x200000u>(
        DAT_145ad6490, DAT_145ad6538, "AnimatedCameraDeltaStartHandler",
        DAT_142d4f4b8, DAT_142d4f4d8, FUN_142be7520);
    RegisterHandler<0x400000u>(
        DAT_145ad6490, DAT_145ad6540, "AnimatedCameraEndHandler",
        DAT_142d4f538, DAT_142d4f558, FUN_142be7530);
    RegisterHandler<0x800000u>(
        DAT_145ad6490, DAT_145ad6548, "NPCAttachHandler",
        DAT_142d4f5b8, DAT_142d4f5d8, FUN_142be7a10);
    RegisterHandler<0x1000000u>(
        DAT_145ad6490, DAT_145ad6550, "NPCDetachHandler",
        DAT_142d4f630, DAT_142d4f650, FUN_142be7a20);
    RegisterHandler<0x2000000u>(
        DAT_145ad6490, DAT_145ad6558, "PitchOverrideStartHandler",
        DAT_142d4f6a8, DAT_142d4f6c8, FUN_142be7a90);
    RegisterHandler<0x4000000u>(
        DAT_145ad6490, DAT_145ad6560, "PitchOverrideEndHandler",
        DAT_142d4f728, DAT_142d4f748, FUN_142be7a80);
    RegisterHandler<0x8000000u>(
        DAT_145ad6490, DAT_145ad6568, "ZeroPitchHandler",
        DAT_142d4f7a0, DAT_142d4f7c0, FUN_142be7cd0);
    RegisterHandler<0x10000000u>(
        DAT_145ad6490, DAT_145ad6570, "WeaponFireHandler",
        DAT_142d4f818, DAT_142d4f838, FUN_142be7d70);
    RegisterHandler<0x20000000u>(
        DAT_145ad6490, DAT_145ad6578, "ReloadStateChangeHandler",
        DAT_142d4f890, DAT_142d4f8b0, FUN_142be7d00);
    RegisterHandler<0x40000000u>(
        DAT_145ad6490, DAT_145ad6580, "ReloadCompleteHandler",
        DAT_142d4f910, DAT_142d4f930, FUN_142be7cf0);
    RegisterHandler<0x80000000u>(
        DAT_145ad6490, DAT_145ad6588, "SightedStateChangeHandler",
        DAT_142d4f988, DAT_142d4f9a8, FUN_142be7d50);
    RegisterHandler<0x1u>(
        DAT_145ad6598, DAT_145ad6590, "PlayerSightedStateChangeHandler",
        DAT_142d4fa08, DAT_142d4fa28, FUN_142be7400);
    RegisterHandler<0x2u>(
        DAT_145ad6598, DAT_145ad65a0, "AttackStateHandler",
        DAT_142d4fa88, DAT_142d4faa8, FUN_142be7470);
    RegisterHandler<0x4u>(
        DAT_145ad6598, DAT_145ad65a8, "AttackStateHandler0",
        DAT_142d4fb00, DAT_142d4fb20, FUN_142be7420);
    RegisterHandler<0x8u>(
        DAT_145ad6598, DAT_145ad65b0, "AttackStateHandler1",
        DAT_142d4fb78, DAT_142d4fb98, FUN_142be7430);
    RegisterHandler<0x10u>(
        DAT_145ad6598, DAT_145ad65b8, "AttackStateHandler2",
        DAT_142d4fbf0, DAT_142d4fc10, FUN_142be7440);
    RegisterHandler<0x20u, FUN_140f72bd0>(
        DAT_145ad6598, DAT_145ad65c0, "AttackStateHandler3", FUN_142be7450);
    RegisterHandler<0x40u, FUN_140f72c20>(
        DAT_145ad6598, DAT_145ad65c8, "AttackStateHandler4", FUN_142be7460);
    RegisterHandler<0x80u, FUN_140f74930>(
        DAT_145ad6598, DAT_145ad65d0, "RelaxedStateChangeHandler", FUN_142be7ce0);
    RegisterHandler<0x100u, FUN_140f72720>(
        DAT_145ad6598, DAT_145ad65d8, "AlertStateChangeHandler", FUN_142be7410);
    RegisterHandler<0x200u, FUN_140f74840>(
        DAT_145ad6598, DAT_145ad65e0, "ReadyStateChangeHandler", FUN_142be74e0);
    RegisterHandler<0x400u, FUN_140f73bc0>(
        DAT_145ad6598, DAT_145ad65e8, "GunDownStateChangeHandler", FUN_142be74c0);
    RegisterHandler<0x800u, FUN_140f74bb0>(
        DAT_145ad6598, DAT_145ad65f0, "SneakStateChangeHandler", FUN_142be7d60);
    RegisterHandler<0x1000u, FUN_140f74700>(
        DAT_145ad6598, DAT_145ad65f8, "PlayerSneakStateChangeHandler", FUN_142be74d0);
    RegisterHandler<0x2000u, FUN_140f741b0>(
        DAT_145ad6598, DAT_145ad6600, "LoopingActivateHandler", FUN_142be79e0);
    RegisterHandler<0x4000u, FUN_140f748e0>(
        DAT_145ad6598, DAT_145ad6608, "ReevaluateGraphStateHandler", FUN_142be7b10);
    RegisterHandler<0x8000u, FUN_140f74e30>(
        DAT_145ad6598, DAT_145ad6610, "UncullBoneHandler", FUN_142be7be0);
    RegisterHandler<0x10000u, FUN_140f73260>(
        DAT_145ad6598, DAT_145ad6618, "CullFurnitureBoneHandler", FUN_142be76e0);
    RegisterHandler<0x20000u, FUN_140f74e80>(
        DAT_145ad6598, DAT_145ad6620, "UncullFurnitureBoneHandler", FUN_142be7bf0);
    RegisterHandler<0x40000u, FUN_140f732b0>(
        DAT_145ad6598, DAT_145ad6628, "CullWeaponsHandler", FUN_142be76f0);
    RegisterHandler<0x80000u, FUN_140f74ed0>(
        DAT_145ad6598, DAT_145ad6630, "UncullWeaponsHandler", FUN_142be7c00);
    RegisterHandler<0x100000u, FUN_140f73d00>(
        DAT_145ad6598, DAT_145ad6638, "HeadTrackingRotationOnHandler", FUN_142be7900);
    RegisterHandler<0x200000u, FUN_140f73cb0>(
        DAT_145ad6598, DAT_145ad6640, "HeadTrackingRotationOffHandler", FUN_142be78f0);
    RegisterHandler<0x400000u, FUN_140f73e90>(
        DAT_145ad6598, DAT_145ad6648, "IdleFlavorHandler", FUN_142be7940);
    RegisterHandler<0x800000u, FUN_140f743e0>(
        DAT_145ad6598, DAT_145ad6650, "PerformActivationHandler", FUN_142be7a50);
    RegisterHandler<0x1000000u, FUN_140f72a90>(
        DAT_145ad6598, DAT_145ad6658, "AttachReferenceHandler", FUN_142be75b0);
    RegisterHandler<0x2000000u, FUN_140f74480>(
        DAT_145ad6598, DAT_145ad6660, "PipboyBootSequenceHandler", FUN_142be7a70);
    RegisterHandler<0x4000000u, FUN_140f73da0>(
        DAT_145ad6598, DAT_145ad6668, "HolotapeLoadedHandler", FUN_142be7920);
    RegisterHandler<0x8000000u, FUN_140f736c0>(
        DAT_145ad6598, DAT_145ad6670, "FaceEmotionalIdleHandler", FUN_142be77d0);
    RegisterHandler<0x10000000u, FUN_140f74fc0>(
        DAT_145ad6598, DAT_145ad6678, "UseStimpakHandler", FUN_142be7c30);
    RegisterHandler<0x20000000u, FUN_140f74f70>(
        DAT_145ad6598, DAT_145ad6680, "UseStealthBoyHandler", FUN_142be7c20);
    RegisterHandler<0x40000000u, FUN_140f72db0>(
        DAT_145ad6598, DAT_145ad6688, "AwakeSoundFadeHandler", FUN_142be75f0);
    RegisterHandler<0x80000000u, FUN_140f72ea0>(
        DAT_145ad6598, DAT_145ad6690, "AwakeSoundStopHandler", FUN_142be7620);
    RegisterHandler<0x1u, FUN_140f72e00>(
        DAT_145ad66a0, DAT_145ad6698, "AwakeSoundPauseHandler", FUN_142be7600);
    RegisterHandler<0x2u, FUN_140f72e50>(
        DAT_145ad66a0, DAT_145ad66a8, "AwakeSoundResumeHandler", FUN_142be7610);
    RegisterHandler<0x4u, FUN_140f74340>(
        DAT_145ad66a0, DAT_145ad66b0, "PairedAttackDialogueHandler", FUN_142be7a30);
    RegisterHandler<0x8u, FUN_140f750b0>(
        DAT_145ad66a0, DAT_145ad66b8, "WeaponAttachHandler", FUN_142be7c60);
    RegisterHandler<0x10u, FUN_140f751a0>(
        DAT_145ad66a0, DAT_145ad66c0, "WeaponDetachHandler", FUN_142be7c90);
    RegisterHandler<0x20u, FUN_140f74ca0>(
        DAT_145ad66a0, DAT_145ad66c8, "StartPCapVoiceHandler", FUN_142be7b90);
    RegisterHandler<0x40u, FUN_140f73530>(
        DAT_145ad66a0, DAT_145ad66d0, "EjectShellCasingHandler", FUN_142be7780);
    RegisterHandler<0x80u, FUN_140f74b10>(
        DAT_145ad66a0, DAT_145ad66d8, "SandManKillHandler", FUN_142be7b60);
    RegisterHandler<0x100u, FUN_140f74070>(
        DAT_145ad66a0, DAT_145ad66e0, "KnockdownHandler", FUN_142be79a0);
    RegisterHandler<0x200u, FUN_140f740c0>(
        DAT_145ad66a0, DAT_145ad66e8, "KnockdownTargetHandler", FUN_142be79b0);
    RegisterHandler<0x400u, FUN_140f74d90>(
        DAT_145ad66a0, DAT_145ad66f0, "SyncDeferDeathHandler", FUN_142be7bc0);
    RegisterHandler<0x800u, FUN_140f74de0>(
        DAT_145ad66a0, DAT_145ad66f8, "SyncEarlyExitHandler", FUN_142be7bd0);
    RegisterHandler<0x1000u, FUN_140f734e0>(
        DAT_145ad66a0, DAT_145ad6700, "DoNotInterruptAnimationHandler", FUN_142be7770);
    RegisterHandler<0x2000u, FUN_140f74610>(
        DAT_145ad66a0, DAT_145ad6708, "PlayerFastEquipSoundHandler", FUN_142be7ac0);
    RegisterHandler<0x4000u, FUN_140f733a0>(
        DAT_145ad66a0, DAT_145ad6710, "DesyncInteractionHandler", FUN_142be7720);
    RegisterHandler<0x8000u, FUN_140f74f20>(
        DAT_145ad66a0, DAT_145ad6718, "UpdateSightedHandler", FUN_142be7c10);
}
}   // namespace f4m_140f67500
