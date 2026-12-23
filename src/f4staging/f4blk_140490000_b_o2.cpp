// src/f4staging/f4blk_140490000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <windows.h>
#include <new>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x14049b0d0
namespace f4m_14049b0d0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14049d630(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14049b0d0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14049d630(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14049b0d0

// @f4 0x14049b190
namespace f4m_14049b190 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14049d640(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14049b190(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14049d640(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14049b190

// @f4 0x14049b250
namespace f4m_14049b250 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14049d650(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14049b250(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14049d650(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14049b250

// @f4 0x14049b310
namespace f4m_14049b310 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14049d660(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14049b310(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14049d660(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14049b310

// @f4 0x14049b4a0
namespace f4m_14049b4a0 {
class TESForm;
class TESWorldSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWorldSpace, 74>::~ConcreteFormFactory()
{
    FUN_140151c30(74);
    FUN_140151af0(this);
}
}   // namespace f4m_14049b4a0

// @f4 0x14049b4d0
namespace f4m_14049b4d0 {
// NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_TESFile_TESWorldSpaceOFFSET_DATA {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142c8a918[];
extern const void* const DAT_142c8a8d8[];
// RemoveAll of this map type
void FUN_14049dd30(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*> (NiTMapBase destructor inlined)
void DestroyNiTMap_TESFile_TESWorldSpaceOFFSET_DATA(NiTMap_TESFile_TESWorldSpaceOFFSET_DATA* map)
{
    map->vtable = DAT_142c8a918;
    FUN_14049dd30(map);
    map->vtable = DAT_142c8a8d8;
    FUN_14049dd30(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_14049b4d0

// @f4 0x14049b510
namespace f4m_14049b510 {
uint64_t FUN_14049dd30();
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142c8a8d8[];

uint64_t FUN_14049b510(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8a8d8);
    FUN_14049dd30();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return FUN_141b3d920(value3);
}
}   // namespace f4m_14049b510

// @f4 0x14049b570
namespace f4m_14049b570 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14049b570 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_14049b570(Cls_14049b570* self)
{
    void* rdi = self->unk00;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
    void* rbx = self->unk08;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_14049b570

// @f4 0x14049b7e0
namespace f4m_14049b7e0 {
// src: PC_PDB_2019 0x14049b7e0

typedef struct {
    void** vtable;
    volatile long refCount;
} NiRefObject;

class TESObjectREFR {
public:
    char pad0[0x10];
    unsigned int flags;
    char pad1[0xc];
    NiRefObject m_ref;

    bool IsPerch() const throw();
};

class FindClosestPerchFunctor {
public:
    bool operator()(TESObjectREFR* refr) throw();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) throw() : m_pObject(p) { _InterlockedIncrement(&p->m_ref.refCount); }
    ~NiPointer() throw() {
        NiRefObject& ref = m_pObject->m_ref;
        long now = _InterlockedDecrement(&ref.refCount);
        if ((now & 0x3ff) == 0)
            ((void (*)(NiRefObject*))ref.vtable[1])(&ref);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSContainer {
    enum ForEachResult { kForEachResult_Stop = 0, kForEachResult_Continue = 1 };
}

template <class T>
class CallFunctorForEachPerchInRefPtrArray {
public:
    T& Functor;
    BSContainer::ForEachResult operator()(unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const* array) throw();
};

template <class T>
BSContainer::ForEachResult CallFunctorForEachPerchInRefPtrArray<T>::operator()(unsigned int, BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> const* array) throw()
{
    BSContainer::ForEachResult result = BSContainer::kForEachResult_Continue;
    if (array) {
        unsigned int n = array->size;
        for (unsigned int i = 0; i < n; ++i) {
            TESObjectREFR* p = ((NiPointer<TESObjectREFR> const*)array->data)[i].m_pObject;
            if (p) {
                NiPointer<TESObjectREFR> sp(p);
                unsigned int f = p->flags;
                unsigned char a = (unsigned char)(f >> 11);
                unsigned char b = (unsigned char)(f >> 5);
                if ((a & 1) == 0 && (b & 1) == 0 && p->IsPerch()) {
                    if (!Functor(p)) { result = BSContainer::kForEachResult_Stop; break; }
                }
            }
        }
    }
    return result;
}

template class CallFunctorForEachPerchInRefPtrArray<FindClosestPerchFunctor>;
}   // namespace f4m_14049b7e0

// @f4 0x14049b900
namespace f4m_14049b900 {
class FUN_14049b900_Object
{
public:
    virtual ~FUN_14049b900_Object();
};

// Reasoned: functor; deletes the object if any, continues.
int32_t FUN_14049b900(void* unused1, void* unused2, FUN_14049b900_Object* object)
{
    if (object)
        delete object;
    return 1;
}
}   // namespace f4m_14049b900

// @f4 0x14049b930
namespace f4m_14049b930 {
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_1403d4200(void* entry);

// Releases the entry back to the cache after tearing it down.
int FUN_14049b930(void* a, void* b, void* entry)
{
    if (entry) {
        FUN_1403d4200(entry);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, 0);
    }
    return 1;
}
}   // namespace f4m_14049b930

// @f4 0x14049b980
namespace f4m_14049b980 {
// Visitor: for each reference whose linked owner (valid only while flag 4 at +8A is set) is the wanted one, passes
// the argument to the reference's 3D data.  Always continues.

struct Ref3D
{
	void FUN_1403b9210(void* a_argument);
};

struct LinkedRef
{
	void* LinkedOwner() const
	{
		void* owner = linkedOwner;
		if (owner) {
			if (!(flags8A & 4))
				return 0;
		}
		return owner;
	}

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	Ref3D* loaded3D;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint16_t unk088;       // 088
	uint8_t flags8A;       // 08A
	uint8_t unk08B;        // 08B
	uint32_t unk08C;       // 08C
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	void* linkedOwner;     // 188
};

struct LinkedRefVisitor
{
	uint32_t FUN_14049b980(LinkedRef* a_ref);  // 1: continue

	void* owner;      // 00
	void* argument;   // 08
};

uint32_t LinkedRefVisitor::FUN_14049b980(LinkedRef* a_ref)
{
	if (a_ref && a_ref->LinkedOwner() == owner && a_ref->loaded3D)
		a_ref->loaded3D->FUN_1403b9210(argument);
	return 1;
}
}   // namespace f4m_14049b980

// @f4 0x14049b9d0
namespace f4m_14049b9d0 {
// Visitor: for each reference whose linked owner (valid only while flag 4 at +8A is set) is the wanted one, passes
// the argument to the reference's 3D data.  Always continues.

struct Ref3D
{
	void FUN_1403b93a0(void* a_argument);
};

struct LinkedRef
{
	void* LinkedOwner() const
	{
		void* owner = linkedOwner;
		if (owner) {
			if (!(flags8A & 4))
				return 0;
		}
		return owner;
	}

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	Ref3D* loaded3D;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint16_t unk088;       // 088
	uint8_t flags8A;       // 08A
	uint8_t unk08B;        // 08B
	uint32_t unk08C;       // 08C
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	void* linkedOwner;     // 188
};

struct LinkedRefVisitor
{
	uint32_t FUN_14049b9d0(LinkedRef* a_ref);  // 1: continue

	void* owner;      // 00
	void* argument;   // 08
};

uint32_t LinkedRefVisitor::FUN_14049b9d0(LinkedRef* a_ref)
{
	if (a_ref && a_ref->LinkedOwner() == owner && a_ref->loaded3D)
		a_ref->loaded3D->FUN_1403b93a0(argument);
	return 1;
}
}   // namespace f4m_14049b9d0

// @f4 0x14049ba20
namespace f4m_14049ba20 {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1,
    };
}

class TESForm {
public:
    void* __vftable;
    void* SourceFiles;          // 0x08
    unsigned int iFormFlags;    // 0x10
    unsigned int iFormID;       // 0x14
};

class TESObjectCELL : public TESForm {
};

class TESWorldSpace : public TESForm {
public:
    TESObjectCELL* GetSkyCell();

    char pad18[0x72];
    unsigned char cFlags;       // 0x8a
};

// The scrap-heap allocator of a BSTArray (not in the shared headers yet).
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }

    void Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        const uint32_t uiIndex = this->AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            T* pItem = GetData() + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
    }
};

namespace {
    struct SkyCellData {
        TESWorldSpace* pWorldSpace;
        unsigned int uiSkyCellID;
    };

    class AddSkyCellDataToArrayFunctor {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);

        BSScrapArray<SkyCellData>& rArray;
    };
}

// src: PC_PDB_2019 0x14049ba20
BSContainer::ForEachResult AddSkyCellDataToArrayFunctor::operator()(TESForm* apForm)
{
    TESWorldSpace* pWorldSpace = static_cast<TESWorldSpace*>(apForm);
    TESObjectCELL* pSkyCell = pWorldSpace->GetSkyCell();
    if (pSkyCell && !(pWorldSpace->cFlags & 0x40)) {
        SkyCellData data;
        data.pWorldSpace = pWorldSpace;
        data.uiSkyCellID = pSkyCell->iFormID;
        rArray.Add(data);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14049ba20

// @f4 0x14049bad0
namespace f4m_14049bad0 {
class TESObjectREFR
{
public:
    char pad00[0x18];
    unsigned short formFlagsByte;    // 0x18
    char pad19[0xd0 - 0x1a];
    __m128 location;                // 0xd0
    bool IsDragonCrashMarker();
    bool TestBit4() const { return (formFlagsByte >> 4) & 1; }
    bool TestBit4b() const { return ((formFlagsByte >> 4) & 1) == 1; }
};

bool FUN_1403f73d0(TESObjectREFR* apRef);

class FindClosestLandingZoneFunctor
{
public:
    bool operator()(TESObjectREFR* apLandingMarker);
    bool IsLandingAreaClear(TESObjectREFR* apLandingMarker);

    NiPoint3 StartLocation;
    float fClosestLandMarkerDistanceSquared;
    TESObjectREFR* pClosestLandMarker;
    float fClosestCrashMarkerDistanceSquared;
    TESObjectREFR* pClosestCrashMarker;
};

// src: PC_PDB_2019 0x14049bad0
bool FindClosestLandingZoneFunctor::operator()(TESObjectREFR* apLandingMarker)
{
    __m128 start;
    start.m128_f32[0] = StartLocation.x;
    start.m128_f32[1] = StartLocation.y;
    start.m128_f32[2] = StartLocation.z;
    __m128 d = _mm_sub_ps(apLandingMarker->location, start);
    float dx = d.m128_f32[0];
    float dy = d.m128_f32[1];
    float dz = d.m128_f32[2];
    float distSqr = dx * dx + dy * dy + dz * dz;
    bool isCrash = FUN_1403f73d0(apLandingMarker);
    float limit = isCrash ? fClosestCrashMarkerDistanceSquared : fClosestLandMarkerDistanceSquared;
    if (!(distSqr >= limit) && IsLandingAreaClear(apLandingMarker))
    {
        if (!isCrash)
        {
            fClosestLandMarkerDistanceSquared = distSqr;
            pClosestLandMarker = apLandingMarker;
        }
        else if (!apLandingMarker->TestBit4())
        {
            fClosestCrashMarkerDistanceSquared = distSqr;
            pClosestCrashMarker = apLandingMarker;
        }
    }
    return true;
}
}   // namespace f4m_14049bad0

// @f4 0x14049bd50
namespace f4m_14049bd50 {
extern "C" {
    void FUN_140374de0(void* param_rcx);
}

int32_t FUN_14049bd50(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void* val = *(void**)param_rcx;
        FUN_140374de0(val);
    }

    return 1;
}
}   // namespace f4m_14049bd50

// @f4 0x14049bd70
namespace f4m_14049bd70 {
struct CheckTarget {
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint16_t reserved18;
    uint8_t  kindCode;
    uint8_t  reserved1b;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    void*    boundObject;
};

void* FUN_1404968a0(CheckTarget* target);
void  FUN_1403ba0d0(void* object, void* context);

int FUN_14049bd70(void*, CheckTarget* target)
{
    if (!target || target->kindCode != 0x4a) return 1;
    void* object = target->boundObject;
    if (!object) return 1;
    void* context = FUN_1404968a0(target);
    FUN_1403ba0d0(object, context);
    return 1;
}
}   // namespace f4m_14049bd70

// @f4 0x14049bde0
namespace f4m_14049bde0 {
struct EntryArray;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1403d4200(EntryArray* array);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

EntryArray* FUN_14049bde0(EntryArray* array, uint32_t flags)
{
    FUN_1403d4200(array);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, array, false);
    }
    return array;
}
}   // namespace f4m_14049bde0

// @f4 0x14049be40
namespace f4m_14049be40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14049b0d0(void*, int);

void* FUN_14049be40(void* apArg1, int apArg2)
{
    FUN_14049b0d0((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14049be40

// @f4 0x14049bea0
namespace f4m_14049bea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1403d4f20(void*, int);

void* FUN_14049bea0(void* apArg1, int apArg2)
{
    FUN_1403d4f20((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14049bea0

// @f4 0x14049bf00
namespace f4m_14049bf00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1403d52c0(void*, int);

void* FUN_14049bf00(void* apArg1, int apArg2)
{
    FUN_1403d52c0((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14049bf00

// @f4 0x14049bf60
namespace f4m_14049bf60 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<int, TESObjectCELL*>: one slot of the hash table.
struct IntTESObjectCELLEntry {
    uint32_t key;
    void* value;
    IntTESObjectCELLEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    IntTESObjectCELLEntry* FUN_14049bf60(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
IntTESObjectCELLEntry* IntTESObjectCELLEntry::FUN_14049bf60(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14049bf60

// @f4 0x14049bfb0
namespace f4m_14049bfb0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSSimpleList<TESObjectREFR*>*>: one slot of the hash table.
struct UintBSSimpleListTESObjectREFREntry {
    uint32_t key;
    void* value;
    UintBSSimpleListTESObjectREFREntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSSimpleListTESObjectREFREntry* FUN_14049bfb0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSSimpleListTESObjectREFREntry* UintBSSimpleListTESObjectREFREntry::FUN_14049bfb0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14049bfb0
