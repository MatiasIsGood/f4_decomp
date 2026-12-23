// src/f4staging/f4blk_141110000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1411150b0
namespace f4m_1411150b0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_1411150b0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t sub2;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_141114be0(void* sub, void* arg);
void FUN_1411dd5b0(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_1411150b0(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_141114be0(&sub1, arg);
    FUN_1411dd5b0(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1411150b0

// @f4 0x141115220
namespace f4m_141115220 {
// Reference-counted object: the count at +8, deletion through the second virtual.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

struct SubRecord198
{
	void* m_data;  // 00
};

struct SubRecord200
{
	void* m_data;  // 00
};

void FUN_1408aaae0(SubRecord198* a_record, LoadSource* a_source);
NiRefObject* FUN_14108b190(LoadSource* a_source);

class LoadedObjectBase
{
public:
	void FUN_1411ee4d0(LoadSource* a_source);

	void* unk000;  // 000
	void* unk008;  // 008
	void* unk010;  // 010
	void* unk018;  // 018
	void* unk020;  // 020
	void* unk028;  // 028
	void* unk030;  // 030
	void* unk038;  // 038
	void* unk040;  // 040
	void* unk048;  // 048
	void* unk050;  // 050
	void* unk058;  // 058
	void* unk060;  // 060
	void* unk068;  // 068
	void* unk070;  // 070
	void* unk078;  // 078
	void* unk080;  // 080
	void* unk088;  // 088
	void* unk090;  // 090
	void* unk098;  // 098
	void* unk0A0;  // 0A0
	void* unk0A8;  // 0A8
	void* unk0B0;  // 0B0
	void* unk0B8;  // 0B8
	void* unk0C0;  // 0C0
	void* unk0C8;  // 0C8
	void* unk0D0;  // 0D0
	void* unk0D8;  // 0D8
	void* unk0E0;  // 0E0
	void* unk0E8;  // 0E8
	void* unk0F0;  // 0F0
	void* unk0F8;  // 0F8
	void* unk100;  // 100
	void* unk108;  // 108
	void* unk110;  // 110
	void* unk118;  // 118
	void* unk120;  // 120
	void* unk128;  // 128
	void* unk130;  // 130
	void* unk138;  // 138
	unsigned int unk140;  // 140
	unsigned int unk144;  // 144
	unsigned int unk148;  // 148
	unsigned int unk14C;  // 14C
	unsigned int unk150;  // 150
	unsigned int unk154;  // 154
	NiPointer<NiRefObject> unk158;  // 158
	void* unk160;  // 160
	void* unk168;  // 168
	void* unk170;  // 170
	void* unk178;  // 178
	void* unk180;  // 180
	void* unk188;  // 188
};

void FUN_1411ecfc0(SubRecord200* a_record, LoadSource* a_source);

class LoadedObject : public LoadedObjectBase
{
public:
	void FUN_141115220(LoadSource* a_source);

	NiPointer<NiRefObject>  m_object;    // 190
	SubRecord198            m_record198; // 198
	SubRecord198            m_record1A0; // 1A0
	void*                   unk1A8;    // 1A8
	void*                   unk1B0;    // 1B0
	void*                   unk1B8;    // 1B8
	void*                   unk1C0;    // 1C0
	void*                   unk1C8;    // 1C8
	void*                   unk1D0;    // 1D0
	void*                   unk1D8;    // 1D8
	void*                   unk1E0;    // 1E0
	void*                   unk1E8;    // 1E8
	void*                   unk1F0;    // 1F0
	void*                   unk1F8;    // 1F8
	SubRecord200            m_record200; // 200
};

void LoadedObject::FUN_141115220(LoadSource* a_source)
{
	LoadedObjectBase::FUN_1411ee4d0(a_source);
	m_object = FUN_14108b190(a_source);
	FUN_1408aaae0(&m_record198, a_source);
	FUN_1408aaae0(&m_record1A0, a_source);
	FUN_1411ecfc0(&m_record200, a_source);
}
}   // namespace f4m_141115220

// @f4 0x1411152b0
namespace f4m_1411152b0 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_141115550(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_1411152b0(void* arg2);
};

void Context140886780::FUN_1411152b0(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_141115550(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_1411152b0

// @f4 0x1411153c0
namespace f4m_1411153c0 {
// Does nothing (an empty override or callback).
void FUN_1411153c0()
{
}
}   // namespace f4m_1411153c0

// @f4 0x1411153d0
namespace f4m_1411153d0 {
struct Flags_1411153d0 {
    uint64_t value;
    void Set(uint64_t mask) { value |= mask; }
};

extern "C" uint64_t* FUN_1411153d0(uint64_t* self, Flags_1411153d0 a, float b)
{
    uint64_t r8 = static_cast<uint64_t>(static_cast<uint32_t>(static_cast<int64_t>(b)));
    a.Set(0x8000ULL);
    uint64_t rdx = a.value & 0xffffffffffffULL;
    r8 = (r8 << 0x30) | rdx;
    *self = r8;
    return self;
}
}   // namespace f4m_1411153d0

// @f4 0x141115420
namespace f4m_141115420 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141115480(void*);

void FUN_141115420(Object* apArg1)
{
    FUN_141115480(&apArg1->m8);
}
}   // namespace f4m_141115420

// @f4 0x141115430
namespace f4m_141115430 {
struct Entry_141115430 { uint32_t key; char pad[0x2c]; Entry_141115430* next; };

struct Table_141115430 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    Entry_141115430* sentinel;

    __forceinline Entry_141115430* find(const Entry_141115430* entries, uint32_t hash, const uint32_t& key) const
    {
        Entry_141115430* result = 0;
        if (entries) {
            Entry_141115430* entry = (Entry_141115430*)&entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { result = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

bool FUN_141115430(Table_141115430* table, const Entry_141115430* entries, uint32_t hash, const uint32_t& key) { return table->find(entries, hash, key) ? true : false; }
}   // namespace f4m_141115430

// @f4 0x141115480
namespace f4m_141115480 {
struct HashEntry_141115480
{
    uint32_t key;                     // 0x00
    char pad04[0x2c];
    HashEntry_141115480* next;        // 0x30: null when the slot is empty
};

struct HashTable_141115480
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_141115480* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry_141115480* entries;     // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_141115480* Find_141115480(HashTable_141115480* table, HashEntry_141115480* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_141115480* result = 0;
    if (entries)
    {
        HashEntry_141115480* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool FUN_141115480(HashTable_141115480* table, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry_141115480* entry = Find_141115480(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_141115480

// @f4 0x141115550
namespace f4m_141115550 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142bec0f0();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_141115550 {
    SingletonArray_141115550() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad9224;
extern uint32_t DAT_145ad9248;
extern SingletonArray_141115550 DAT_145ad9228;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_141115550* GetSingletonArray_141115550()
{
    long state = DAT_145ad9224;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad9224, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad9224;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad9248 & 1)) {
        DAT_145ad9248 |= 1;
        DAT_145ad9228.SingletonArray_141115550::SingletonArray_141115550();
        FUN_142936bcc(FUN_142bec0f0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad9224 = 2;
    }
    return &DAT_145ad9228;
}
}   // namespace f4m_141115550

// @f4 0x1411156d0
namespace f4m_1411156d0 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_1411156d0(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_1411156d0

// @f4 0x141115720
namespace f4m_141115720 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141115720(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141115720

// @f4 0x141115780
namespace f4m_141115780 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141115780(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141115780

// @f4 0x1411157e0
namespace f4m_1411157e0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1411157e0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1411157e0

// @f4 0x141115840
namespace f4m_141115840 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_141115840(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_141115840

// @f4 0x1411158a0
namespace f4m_1411158a0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1411158a0
{
    unsigned int key;
    unsigned int pad04;
    void* value[5];
    Entry_FUN_1411158a0* next;
};

struct Table_FUN_1411158a0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1411158a0* entries;
};

void FUN_1411168b0(Table_FUN_1411158a0* table, Entry_FUN_1411158a0* entries, unsigned int hash, Entry_FUN_1411158a0* source);

void FUN_1411158a0(Table_FUN_1411158a0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1411158a0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1411158a0* entries = (Entry_FUN_1411158a0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1411158a0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1411158a0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_1411168b0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1411158a0

// @f4 0x141115a10
namespace f4m_141115a10 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_141116020(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_141115a10(void* unused, LookupSource* source, void* arg)
{
    FUN_141116020(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_141115a10

// @f4 0x141115a30
namespace f4m_141115a30 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_140e8f060(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void FUN_14108bbf0(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindAllyAttackLocation {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFindAllyAttackLocation's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindAllyAttackLocation>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorFindAllyAttackLocation* object = thread->GetObject<CombatBehaviorFindAllyAttackLocation>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject00);
    object->aiTimer08.FUN_140e8f060(buffer);
}
}   // namespace f4m_141115a30

// @f4 0x141115a70
namespace f4m_141115a70 {
extern "C" void FUN_14108bbf0(void* self, void* value);
extern "C" void FUN_140e8f060(void* self, void* value);

extern "C" void FUN_141115a70(uint8_t* param_rcx, uint8_t* param_rdx, void* param_r8)
{
    uint64_t offset = *reinterpret_cast<uint32_t*>(param_rdx + 0x120);
    uint8_t* base = reinterpret_cast<uint8_t*>(offset + *reinterpret_cast<uint64_t*>(param_rdx));
    void* value = *reinterpret_cast<void**>(base);
    FUN_14108bbf0(param_r8, value);
    void* value2 = *reinterpret_cast<void**>(base + 8);
    FUN_14108bbf0(param_r8, value2);
    FUN_140e8f060(base + 0x10, param_r8);
}
}   // namespace f4m_141115a70

// @f4 0x141115ac0
namespace f4m_141115ac0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void FUN_140e8f060(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void FUN_14108bbf0(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFindHoldPositionAttackLocation {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorFindHoldPositionAttackLocation's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindHoldPositionAttackLocation>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorFindHoldPositionAttackLocation* object = thread->GetObject<CombatBehaviorFindHoldPositionAttackLocation>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::FUN_14108bbf0(buffer, object->combatObject00);
    object->aiTimer08.FUN_140e8f060(buffer);
}
}   // namespace f4m_141115ac0

// @f4 0x141115b00
namespace f4m_141115b00 {
// Serialization helpers used by combat behavior tree nodes.
void FUN_14108bbf0(void* writer, void* object);
void FUN_140e8f060(float* value, void* writer);

// The three fields of a find-lateral-attack-location result that the tree reports.
struct LateralAttackLocationRecord {
    void* first;
    void* second;
    float lateral[2];
};

// A behavior node's data table: the base address of its records and the offset of
// the active record.
struct BehaviorNodeData {
    void* records;
    uint8_t padding[0x118];
    uint32_t activeOffset;
};

// src: RTTI (virtual slot 6 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindLateralAttackLocation>).
// Reports the two linked objects and the lateral offset of the chosen attack location.
void CombatBehaviorFindLateralAttackLocation_ReportLocation(void* self, BehaviorNodeData* data, void* writer)
{
    LateralAttackLocationRecord* record = (LateralAttackLocationRecord*)((char*)data->records + data->activeOffset);
    FUN_14108bbf0(writer, record->first);
    FUN_14108bbf0(writer, record->second);
    FUN_140e8f060(record->lateral, writer);
}
}   // namespace f4m_141115b00

// @f4 0x141115b50
namespace f4m_141115b50 {
// Does nothing (an empty override or callback).
void FUN_141115b50()
{
}
}   // namespace f4m_141115b50

// @f4 0x141115b60
namespace f4m_141115b60 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_141115b60(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_141115b60

// @f4 0x141115c60
namespace f4m_141115c60 {
// External engine routines, named by their addresses in the executable.
extern "C" {
void FUN_14087bfb0(void* self, void* request);
void FUN_141115bc0(void* sharedPath, void* request);
void FUN_1411dd550(void* coveredData, void* request);
void FUN_140f3fe10(void* stream, void* request);
void FUN_140f3fe30(void* stream);
bool FUN_1411decc0(void* manager, void* path, void* out);
void FUN_14249c4f0(void* object);
void FUN_141b0f450(void* tracker, void* node);
void FUN_141b0f2e0(void* tracker, void* object, void* tag);
extern void* DAT_145a5c770;
extern int DAT_1438cce00;
extern void* DAT_1438cc980;
}

// A reference-counted path object. The counter lives in the object itself.
struct PathObject {
    volatile long refCount;
};

// A stream that serializes a path. The vtable is installed by FUN_140f3fe10;
// slot 13 (offset 0x68) writes a path handle into the stream.
struct PathingStreamSaveGame {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void Write(void* out) = 0;

    void* request;
};

struct StreamStorage {
    void* vtable;
    void* request;
};

// Combat path object (RTTI owner of this virtual slot). Stand-in fields keep
// the layout of the members this method touches.
struct CombatPath {
    int unk000;
    int unk004;
    int unk008;
    int unk00C;
    int unk010;
    int unk014;
    int unk018;
    int unk01C;
    int unk020;
    int unk024;
    int unk028;
    int unk02C;
    int unk030;
    int unk034;
    int unk038;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int m_state;                 // 0xb8
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    void* m_sharedPath;          // 0xd0
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    int unk114;
    int unk118;
    int unk11C;
    int unk120;
    int unk124;
    int unk128;
    int unk12C;
    int unk130;
    int unk134;
    int unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    int unk14C;
    int unk150;
    int unk154;
    int unk158;
    int unk15C;
    int unk160;
    int unk164;
    int unk168;
    int unk16C;
    int unk170;
    int unk174;
    int unk178;
    int unk17C;
    int unk180;
    int unk184;
    void* m_coveredData;         // 0x188

    void WritePath(void* request);
};

// src: RTTI (CombatPathT owner, virtual slot 3); reasoned name.
void CombatPath::WritePath(void* request) {
    FUN_14087bfb0(this, request);
    FUN_141115bc0(&m_sharedPath, request);
    FUN_1411dd550(&m_coveredData, request);

    if (m_state == 8) {
        StreamStorage storage;
        FUN_140f3fe10(&storage, request);

        PathObject* out = 0;
        FUN_1411decc0(DAT_145a5c770, this, &out);

        PathingStreamSaveGame& stream = *reinterpret_cast<PathingStreamSaveGame*>(&storage);
        stream.Write(&out);

        PathObject* p = out;
        if (p != 0 && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, p, 0);
        }
        FUN_140f3fe30(&storage);
    }
}
}   // namespace f4m_141115c60

// @f4 0x141115d40
namespace f4m_141115d40 {
extern "C" {
void FUN_14087c1b0(void* p, void* arg);
void FUN_141115bc0(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141115d40(uint8_t* self, void* arg)
{
    FUN_14087c1b0(self, arg);
    FUN_141115bc0(self + 152, arg);
    FUN_1411dd550(self + 336, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141115d40

// @f4 0x141115e20
namespace f4m_141115e20 {
extern "C" {
void FUN_1408abc70(void* p, void* arg);
void FUN_141115bc0(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141115e20(uint8_t* self, void* arg)
{
    FUN_1408abc70(self, arg);
    FUN_141115bc0(self + 120, arg);
    FUN_1411dd550(self + 304, arg);
    if (*reinterpret_cast<uint32_t*>(self + 64) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141115e20

// @f4 0x141115ef0
namespace f4m_141115ef0 {
extern "C" {
void FUN_1411dad90(void* p, void* arg);
void FUN_141115bc0(void* p, void* arg);
void FUN_1411dd550(void* p, void* arg);
void FUN_140f3fe10(void* tmp, void* arg);
void FUN_1411decc0(void* mgr, void* self, void** out);
void FUN_14249c4f0(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
void FUN_140f3fe30(void* tmp);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141115ef0(uint8_t* self, void* arg)
{
    FUN_1411dad90(self, arg);
    FUN_141115bc0(self + 64, arg);
    FUN_1411dd550(self + 248, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        FUN_140f3fe10(tmp, arg);
        void* p = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            FUN_14249c4f0(q);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, q, 0);
        }
        FUN_140f3fe30(tmp);
    }
}
}   // namespace f4m_141115ef0

// @f4 0x141115fc0
namespace f4m_141115fc0 {
struct Object;

struct Member198_Object
{
	char data[0x8];
};

struct Member1a0_Object
{
	char data[0x60];
};

struct Member200_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	Member198_Object k198;
	Member1a0_Object k1a0;
	Member200_Object k200;
};

void FUN_1411ee360();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_1408aaa50(void*, unsigned __int64);
void FUN_1411ece80(void*, unsigned __int64);

void FUN_141115fc0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411ee360();
	FUN_14108bbf0(auiArg1, apThis->u190);
	FUN_1408aaa50(&apThis->k198, auiArg1);
	FUN_1408aaa50(&apThis->k1a0, auiArg1);
	FUN_1411ece80(&apThis->k200, auiArg1);
}
}   // namespace f4m_141115fc0
