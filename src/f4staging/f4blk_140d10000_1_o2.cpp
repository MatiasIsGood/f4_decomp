// src/f4staging/f4blk_140d10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d11160
namespace f4m_140d11160 {
extern unsigned char DAT_142c17fc0[];
unsigned char FUN_141b88090(int);

inline void Help_1(__int64 v1007, unsigned int v1009)
{
    ;
    *(unsigned char*)((char*)(v1007)) = (unsigned char)((unsigned char)(v1009));
}

static inline void Help_2(unsigned char& v1015, unsigned int v1009)
{
    v1015 = (unsigned char)((unsigned char (*)(int))((__int64)((*(__int64*)DAT_142c17fc0))))((int)((int)(v1009)));
}

static __forceinline void Help_3(unsigned int& v1009, __int64& v1005)
{
    v1009 = (unsigned int)(*(signed char*)((char*)(v1005)));
}

__int64 FUN_140d11160(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1008;
    
    
    unsigned char v1015;
    unsigned char v1028;
    __int64 v1039;
    unsigned int v1010;
    v1006 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a2));
    v1007 = (__int64)((__int64)(a1));
    
    v1008 = (unsigned char)((unsigned char)1);
    unsigned int v1009;
    do {
        {
            unsigned int& v1009_in1 = v1009;
            __int64& v1005_in1 = v1005;
            v1009_in1 = (unsigned int)(*(signed char*)((char*)(v1005_in1)));
        }
        v1005 = (__int64)(v1005 + (__int64)1);
        if (v1009 != (unsigned int)0) {
            if (v1009 != (unsigned int)47) {
                if (v1009 != (unsigned int)92) {
                    v1010 = (unsigned int)(v1009 + (int)(-97));
                    if (v1010 > (unsigned int)25) goto L140d111b3;
                    Help_2(v1015, v1009);
                    *(unsigned char*)((char*)(v1007)) = (unsigned char)(v1015);
                    goto L140d111b5;
                }
            }
            v1028 = (unsigned char)FUN_141b88090((int)((int)(v1009)));
            *(unsigned char*)((char*)(v1007)) = (unsigned char)(v1028);
            goto L140d111b5;
        }
        v1008 = (unsigned char)((unsigned char)0);
        L140d111b3:Help_1(v1007, v1009);
        L140d111b5:;
        v1007 = (__int64)(v1007 + (__int64)1);
    } while (v1008 != (unsigned char)0);
    v1039 = (__int64)(v1006);
    return (__int64)(v1039);
}
}   // namespace f4m_140d11160

// @f4 0x140d111e0
namespace f4m_140d111e0 {
struct ResourceDatabase {
    unsigned char databaseState[0x108];
    unsigned group;
};

namespace BSTextureDB { struct DBTraits; }
namespace BSMaterialDB { struct DBTraits; }
namespace BSPrecomputedVisibility { namespace BSVisDB { struct DBTraits; }}
namespace BSStaticTriShapeDB { struct DBTraits; }
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits; }}
namespace BSModelDB { struct DBTraits; }
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BGSTerrainVisibilityDataDB { struct DBTraits; }
namespace BSFaceGenDB { namespace TRI { struct DBTraits; }}
namespace BSFaceGenDB { namespace FG { struct DBTraits; }}
namespace BShkbHkxDB { struct DBTraits; }
namespace LipSynchAnimDB { struct DBTraits; }

namespace BSResource {
template<class Traits> struct EntryDB : ResourceDatabase {};
}

struct ResourceManager;
extern ResourceManager* DAT_145fff088;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern void FUN_141ca4190(ResourceManager*, ResourceDatabase*, unsigned capacity, unsigned category);
extern BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;
extern BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;
extern BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* DAT_145975e20;
extern BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* DAT_1438ccfd8;
extern BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* DAT_1458d08a8;
extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;
extern BSResource::EntryDB<BGSBtrDB::DBTraits>* DAT_145a40070;
extern BSResource::EntryDB<BGSBtoDB::DBTraits>* DAT_145a077c8;
extern BSResource::EntryDB<BGSBttDB::DBTraits>* DAT_145a1cc18;
extern BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* DAT_145a545b8;
extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;
extern BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* DAT_1459de828;
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;
extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

template<class Traits>
inline void RegisterDatabase(BSResource::EntryDB<Traits>* database, unsigned capacity, unsigned category, unsigned group)
{
    FUN_141ca4190(DAT_145fff088, database, capacity, category);
    database->group = group;
}

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    void restore() const { DAT_146a8c9c0 = previous; }
};

void FUN_140d111e0()
{
    MemoryContext context(9);

    RegisterDatabase(DAT_1458d0800, 1024, 1, 1);
    RegisterDatabase(DAT_1458cf070, 8192, 1, 2);
    RegisterDatabase(DAT_145975e20, 64, 2, 3);
    RegisterDatabase(DAT_1438ccfd8, 16384, 2, 3);
    RegisterDatabase(DAT_1458d08a8, 4096, 2, 3);
    RegisterDatabase(DAT_1458cd0a0, 4096, 2, 4);
    RegisterDatabase(DAT_145a40070, 512, 2, 4);
    RegisterDatabase(DAT_145a077c8, 512, 2, 4);
    RegisterDatabase(DAT_145a1cc18, 1024, 2, 4);
    RegisterDatabase(DAT_145a545b8, 64, 4, 4);
    RegisterDatabase(DAT_1458d08a0, 512, 4, 5);
    RegisterDatabase(DAT_1459de828, 512, 4, 5);
    RegisterDatabase(DAT_1438ccfd0, 1024, 4, 5);
    RegisterDatabase(DAT_1458d0790, 2147483647, 3, 6);

    context.restore();
}
}   // namespace f4m_140d111e0

// @f4 0x140d114b0
namespace f4m_140d114b0 {
// Does nothing (an empty override or callback).
void FUN_140d114b0()
{
}
}   // namespace f4m_140d114b0

// @f4 0x140d114c0
namespace f4m_140d114c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140d114c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140d114c0

// @f4 0x140d114d0
namespace f4m_140d114d0 {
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
bool FUN_140d114d0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140d114d0

// @f4 0x140d11550
namespace f4m_140d11550 {
extern unsigned char* DAT_1458d08a8;
void FUN_1400f2bb0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d11550(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_1400f2bb0(DAT_1458d08a8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d11550

// @f4 0x140d115d0
namespace f4m_140d115d0 {
extern unsigned char* DAT_1458d08a0;
void FUN_1400f2d90(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d115d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_1400f2d90(DAT_1458d08a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d115d0

// @f4 0x140d11650
namespace f4m_140d11650 {
struct Manager_140d11650
{
    char pad000[0x200];
    char registry[0x8];         // 0x200
};

extern Manager_140d11650* DAT_1438ccfd0;

void FUN_140006a20(void* registry, void* object, uint32_t id);

// Registers the object under the id with the manager's registry; always returns false.
bool FUN_140d11650(const uint32_t* id, void** object)
{
    if (*object)
        FUN_140006a20(DAT_1438ccfd0->registry, *object, *id);
    return false;
}
}   // namespace f4m_140d11650

// @f4 0x140d11760
namespace f4m_140d11760 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d11760(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d11760

// @f4 0x140d11780
namespace f4m_140d11780 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d11780(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d11780

// @f4 0x140d117d0
namespace f4m_140d117d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d117d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d117d0

// @f4 0x140d11820
namespace f4m_140d11820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d11820(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d11820

// @f4 0x140d118c0
namespace f4m_140d118c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d118c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d118c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d118c0* DAT_1458d08a0;
// Queue an entry on the manager's pending list.
void FUN_1400ee940(void* list, Entry140d118c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d118c0(void* context, Entry140d118c0** item)
{
    EntryManager140d118c0* manager = DAT_1458d08a0;
    Entry140d118c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400ee940(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d118c0

// @f4 0x140d11910
namespace f4m_140d11910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d11910(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140d11910

// @f4 0x140d119d0
namespace f4m_140d119d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d119d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d119d0

// @f4 0x140d11a20
namespace f4m_140d11a20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d11a20(ManagedObject* const& object)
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
}   // namespace f4m_140d11a20

// @f4 0x140d11aa0
namespace f4m_140d11aa0 {
struct Object
{
    uint8_t unknown000[0x108];
    uint32_t unknown108;
};

extern void* DAT_145fff088;

void FUN_141ca4190(void* context, Object* object);

void FUN_140d11aa0(Object* object, uint32_t value)
{
    FUN_141ca4190(DAT_145fff088, object);
    object->unknown108 = value;
}
}   // namespace f4m_140d11aa0

// @f4 0x140d11ad0
namespace f4m_140d11ad0 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11ad0(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11ad0

// @f4 0x140d11b00
namespace f4m_140d11b00 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11b00(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11b00

// @f4 0x140d11b30
namespace f4m_140d11b30 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11b30(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11b30

// @f4 0x140d11b60
namespace f4m_140d11b60 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11b60(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11b60

// @f4 0x140d11b90
namespace f4m_140d11b90 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11b90(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11b90

// @f4 0x140d11bc0
namespace f4m_140d11bc0 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11bc0(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11bc0

// @f4 0x140d11bf0
namespace f4m_140d11bf0 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11bf0(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11bf0

// @f4 0x140d11c20
namespace f4m_140d11c20 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11c20(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11c20

// @f4 0x140d11c50
namespace f4m_140d11c50 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11c50(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11c50

// @f4 0x140d11c80
namespace f4m_140d11c80 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11c80(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11c80

// @f4 0x140d11cb0
namespace f4m_140d11cb0 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11cb0(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11cb0

// @f4 0x140d11ce0
namespace f4m_140d11ce0 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11ce0(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11ce0

// @f4 0x140d11d10
namespace f4m_140d11d10 {
extern void* DAT_145fff088;
void FUN_141ca4190(void*, void*);

void FUN_140d11d10(void* apArg1, int aInt)
{
    FUN_141ca4190(DAT_145fff088, apArg1);
    *(int*)((uint8_t*)apArg1 + 0x108) = aInt;
}
}   // namespace f4m_140d11d10

// @f4 0x140d11f70
namespace f4m_140d11f70 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d11f70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d11f70

// @f4 0x140d11fc0
namespace f4m_140d11fc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d11fc0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d11fc0
