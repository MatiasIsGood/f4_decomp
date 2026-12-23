// src/f4staging/f4blk_140fd0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x140fda010
namespace f4m_140fda010 {
extern "C" void FUN_14004e010(void* self, void* arg);

struct FUN_140fda010_Struct {
    uint32_t* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" int FUN_140fda010(FUN_140fda010_Struct* self, void** param)
{
    void* p = *param;
    if (p != nullptr) {
        uint8_t value = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1A);
        if (value == *self->unk00) {
            FUN_14004e010(reinterpret_cast<void*>(self->unk08), reinterpret_cast<void*>(self->unk10));
        }
    }
    ++*reinterpret_cast<uint32_t*>(self->unk10);
    return 1;
}
}   // namespace f4m_140fda010

// @f4 0x140fda060
namespace f4m_140fda060 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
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
    virtual int vf105();
    virtual void vf106();
    virtual int vf107();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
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
    virtual Object5* vf124(int);
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int, void*, float, unsigned char, float, __int64);
};


int FUN_140fda060(Object2* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        int result = apArg2->vf105();
        if (result == 1)
        {
            int result2 = apArg2->vf107();
            if (result2 == 1)
            {
                Object5* result3 = (Object5*)apArg1->m0->m0->vf124(3);
                result3->vf2(apArg2, 0, apArg1->m0->m0, 1.0f, 0, 0.0f, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fda060

// @f4 0x140fda120
namespace f4m_140fda120 {
// Callee from the shared symbol map; result is unused by this function.
void FUN_140402290(void* a, void* b, void* c, int d);

// Stand-in vtable layout for the object passed as the second argument.
// Unknown slots are declared by name at their byte offsets.  src: vtable offsets
struct ObjectVTable {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    int (*fn348)(void*);   // 0x348
    void* unk350;          // 0x350
    int (*fn358)(void*);   // 0x358
};

struct Object {
    ObjectVTable* vtable;  // 0x0
};

struct Pair {
    void** first;   // 0x0, dereferenced for the call
    void** second;  // 0x8, dereferenced for the call
};

// Returns 1 when the object satisfies both virtual checks.
int FUN_140fda120(Pair* a1, Object* a2)
{
    if (a2 != 0) {
        if (a2->vtable->fn348(a2) == 1) {
            if (a2->vtable->fn358(a2) == 1) {
                FUN_140402290(*a1->first, a2, *a1->second, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fda120

// @f4 0x140fda190
namespace f4m_140fda190 {
void FUN_140fdc5b0(void* apThis, bool** appResult);

bool FUN_140fda190(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	FUN_140fdc5b0(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_140fda190

// @f4 0x140fda240
namespace f4m_140fda240 {
class NiAVObject;
class BGSDecalGroup;

class IntrusiveSharedObject {
public:
    virtual ~IntrusiveSharedObject() throw();
    virtual void DeleteThis() throw();
    volatile long lRefCount;
};

class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* apObject) throw();
    void Reset() throw()
    {
        IntrusiveSharedObject* pOld = m_pObject;
        if (pOld) {
            m_pObject = 0;
            if (_InterlockedDecrement(&pOld->lRefCount) == 0)
                pOld->DeleteThis();
        }
    }
    IntrusiveSharedObject* m_pObject;
};

class DECAL_CREATION_DATA {
public:
    uint8_t pad00[0x68];
    IntrusiveObjectPtr spNode;
    uint8_t pad70[0xe0 - 0x70];
    bool bFlag;
};

class BGSDecalManager {
public:
    void AddDecal(DECAL_CREATION_DATA& arData, bool abFlag, BGSDecalGroup* apGroup) throw();
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apNode) throw();
    bool IsBodyStatic() const throw();
};

extern BGSDecalManager* DAT_1458d4660;

struct GeometryProbe {
    bool* pFound;
};

void FUN_140fdc5b0(NiAVObject* apNode, GeometryProbe& arProbe) throw();

struct DecalLambda {
    bhkNPCollisionObject** ppCollision;
    NiAVObject** ppRoot;
    bool* pbRootHasGeometry;
    bool* pbKeepStatic;
    bool* pbDoneDynamic;
    DECAL_CREATION_DATA* pData;
    bool* pbFlag;
    BGSDecalGroup** ppGroup;
    bool* pbDoneStatic;
};

// src: PC_PDB_2019 0x140fda240
int FUN_140fda240(DecalLambda* self, NiAVObject* apNode) throw()
{
    int iResult = 0;
    bool bDynamic = false;
    *self->ppCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
    if (*self->ppCollision) {
        bool bHasGeometry;
        if (apNode == *self->ppRoot) {
            bHasGeometry = *self->pbRootHasGeometry;
        } else {
            bool bFound = false;
            GeometryProbe kProbe;
            kProbe.pFound = &bFound;
            FUN_140fdc5b0(apNode, kProbe);
            bHasGeometry = bFound;
        }

        if (bHasGeometry) {
            if ((*self->ppCollision)->IsBodyStatic() && !*self->pbKeepStatic)
                bDynamic = false;
            else
                bDynamic = true;

            if (!*self->pbDoneDynamic && bDynamic) {
                self->pData->spNode = reinterpret_cast<IntrusiveSharedObject*>(apNode);
                self->pData->bFlag = true;
                DAT_1458d4660->AddDecal(*self->pData, *self->pbFlag, (BGSDecalGroup*)*self->ppGroup);
                *self->pbDoneDynamic = true;
            } else if (!*self->pbDoneStatic && !bDynamic) {
                *self->pbDoneStatic = true;
                self->pData->spNode.Reset();
                self->pData->bFlag = false;
                DAT_1458d4660->AddDecal(*self->pData, *self->pbFlag, (BGSDecalGroup*)*self->ppGroup);
            }
        } else {
            iResult = 2;
        }

        if (*self->pbDoneStatic && *self->pbDoneDynamic)
            iResult = 1;
        else if (*self->pbDoneDynamic) {
            bool bDoneDynamic = *self->pbDoneDynamic;
            if (bDoneDynamic && bDynamic)
                iResult = 2;
        }
    }
    return iResult;
}
}   // namespace f4m_140fda240

// @f4 0x140fda970
namespace f4m_140fda970 {
struct RefCounted_140fda970 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140fda970 {
    void* unk00;
    uint16_t* unk08;
    RefCounted_140fda970** unk10;
};

extern "C" uint32_t FUN_140fda970(Cls_140fda970* self, RefCounted_140fda970* ptr)
{
    uint16_t* counter = self->unk08;
    void* head = self->unk00;
    uint16_t val = *counter;
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(head) + 0x56) == val) {
        RefCounted_140fda970** slot = self->unk10;
        RefCounted_140fda970* old = *slot;
        if (old != ptr) {
            if (ptr != nullptr) {
                _InterlockedIncrement(&ptr->refCount);
            }
            *slot = ptr;
            if (old != nullptr) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(old);
                    reinterpret_cast<void(*)(RefCounted_140fda970*)>(vtbl[1])(old);
                }
            }
        }
    }
    ++*self->unk08;
    return 0;
}
}   // namespace f4m_140fda970

// @f4 0x140fdaa20
namespace f4m_140fdaa20 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140fdaa20(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fdaa20

// @f4 0x140fdaaa0
namespace f4m_140fdaaa0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fdaaa0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fdaaa0

// @f4 0x140fdab20
namespace f4m_140fdab20 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fdab20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fdab20

// @f4 0x140fdabb0
namespace f4m_140fdabb0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140fdabb0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140fdabb0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140fdabb0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140fdabb0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140fdabb0(void* context, Entry140fdabb0** item)
{
    EntryManager140fdabb0* manager = DAT_1438ccfd0;
    Entry140fdabb0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140fdabb0

// @f4 0x140fdac00
namespace f4m_140fdac00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fdac00(ManagedObject* const& object)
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
}   // namespace f4m_140fdac00

// @f4 0x140fdac80
namespace f4m_140fdac80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fdac80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fdac80

// @f4 0x140fdaca0
namespace f4m_140fdaca0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fdaca0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fdaca0

// @f4 0x140fdacf0
namespace f4m_140fdacf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fdacf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fdacf0

// @f4 0x140fdad40
namespace f4m_140fdad40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fdad40(ManagedObject* const& object)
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
}   // namespace f4m_140fdad40

// @f4 0x140fdae00
namespace f4m_140fdae00 {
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
int FUN_140fdae00(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fdae00

// @f4 0x140fdae40
namespace f4m_140fdae40 {
void FUN_1400115b0(void* apArg1);

int FUN_140fdae40(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140fdae40

// @f4 0x140fdae80
namespace f4m_140fdae80 {
void FUN_14004e010(void* list, uint32_t* index);

// The part of a form this visitor reads.
struct StackVisitForm {
    uint8_t header[0x1a];
    uint8_t formType;
};

// The part of the stack's extra data this visitor writes.
struct StackVisitCountData {
    uint8_t header[0x20];
    uint32_t count;
};

// An inventory stack: its count and its object.
struct StackVisitEntry {
    uint32_t count;
    StackVisitForm* object;
};

// The object currently being visited and the data that receives its count.
struct StackVisitTarget {
    StackVisitForm* object;
    StackVisitCountData* countData;
};

// What the visitor adds matching objects to.
struct StackVisitOutput {
    uint32_t* formType;
    void* list;
    uint32_t* index;
};

struct StackVisitor {
    StackVisitTarget* target;
    StackVisitOutput* output;
};

// src: reasoned name: per-stack callback that records a stack's object and count and collects objects of one form type
uint32_t StackVisitorVisit(StackVisitor* visitor, StackVisitEntry* entry)
{
    if (entry) {
        StackVisitTarget* target = visitor->target;
        uint32_t count = entry->count;
        target->object = entry->object;
        StackVisitCountData* countData = target->countData;
        if (countData) {
            countData->count = count < 1 ? 1 : count;
        }
        StackVisitOutput* output = visitor->output;
        StackVisitForm* object = visitor->target->object;
        if (object && object->formType == *output->formType) {
            FUN_14004e010(output->list, output->index);
        }
        ++*output->index;
    }
    return 1;
}
}   // namespace f4m_140fdae80

// @f4 0x140fdaf30
namespace f4m_140fdaf30 {
struct Form_140fdaf30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fdaf30
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140fdaf30** form);

struct Functor_140fdaf30
{
    const uint8_t* formType;
    Collector_140fdaf30** collector;

    uint32_t operator()(Form_140fdaf30** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140fdaf30(Functor_140fdaf30* self, Form_140fdaf30** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fdaf30

// @f4 0x140fdaf60
namespace f4m_140fdaf60 {
extern void FUN_140fdb900(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize40(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x40);
    if (index != UINT32_MAX) {
        FUN_140fdb900(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_140fdaf60

// @f4 0x140fdafd0
namespace f4m_140fdafd0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t __fastcall FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall FUN_140c69b80(uint32_t* a1, uint64_t* a2);

struct Functor_140fdafd0 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall FUN_140fdafd0(void* pThis, uint32_t* a2) {
    Functor_140fdafd0 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pThis;
    uint32_t idx = FUN_141b10d80(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 8);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != static_cast<uint32_t>(-1)) {
        uint32_t tmp = *a2;
        uint64_t* elem = *reinterpret_cast<uint64_t**>(pThis) + idx;
        if (elem) {
            *elem = 0;
            FUN_140c69b80(&tmp, elem);
        }
    }
    return idx;
}
}   // namespace f4m_140fdafd0
