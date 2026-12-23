// src/f4staging/f4blk_140870000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x140879000
namespace f4m_140879000 {
// src: unknown; tests whether the kind value at +0x14 equals 8.
struct KindRecord_140879000
{
    uint8_t header[0x14];
    int32_t kind;       // +0x14
};

bool FUN_140879000(const KindRecord_140879000* record)
{
    return record->kind == 8;
}
}   // namespace f4m_140879000

// @f4 0x140879010
namespace f4m_140879010 {
// src: reasoned name. An object with a float field at +0x50.
struct FieldHolder_f32_50 {
    char unk00[0x50];
    float field;  // 50
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_140879010(const FieldHolder_f32_50* holder)
{
    return holder->field;
}
}   // namespace f4m_140879010

// @f4 0x140879020
namespace f4m_140879020 {
// src: reasoned name. An object with a uint32_t field at +0x20.
struct FieldHolder_u32_20 {
    char unk00[0x20];
    uint32_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t FUN_140879020(const FieldHolder_u32_20* holder)
{
    return holder->field;
}
}   // namespace f4m_140879020

// @f4 0x140879030
namespace f4m_140879030 {
// src: reasoned name. An owner with an embedded member at +0x34.
struct MemberOwner34 {
    char unk00[0x34];
    char member[1];  // 34
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_140879030(MemberOwner34* owner)
{
    return owner->member;
}
}   // namespace f4m_140879030

// @f4 0x140879040
namespace f4m_140879040 {
struct StaticObject;

extern StaticObject DAT_146594990;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FUN_140879040()
{
    return &DAT_146594990;
}
}   // namespace f4m_140879040

// @f4 0x140879050
namespace f4m_140879050 {
// src: reasoned name. An object with a void* field at +0x58.
struct FieldHolder_ptr_58 {
    char unk00[0x58];
    void* field;  // 58
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140879050(const FieldHolder_ptr_58* holder)
{
    return holder->field;
}
}   // namespace f4m_140879050

// @f4 0x140879060
namespace f4m_140879060 {
// src: reasoned name. An object with a void* field at +0x68.
struct FieldHolder_ptr_68 {
    char unk00[0x68];
    void* field;  // 68
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140879060(const FieldHolder_ptr_68* holder)
{
    return holder->field;
}
}   // namespace f4m_140879060

// @f4 0x140879070
namespace f4m_140879070 {
// src: reasoned name. An object with a void* field at +0x50.
struct FieldHolder_ptr_50 {
    char unk00[0x50];
    void* field;  // 50
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140879070(const FieldHolder_ptr_50* holder)
{
    return holder->field;
}
}   // namespace f4m_140879070

// @f4 0x140879080
namespace f4m_140879080 {
// src: reasoned name. The fields this function touches.
struct Record_140879080 {
    char unk0[0x138];
    void* pointer;  // 138
};

// src: reasoned name. Whether the pointer at +0x138 is null.
bool FUN_140879080(const Record_140879080* record)
{
    return record->pointer == 0;
}
}   // namespace f4m_140879080

// @f4 0x140879090
namespace f4m_140879090 {
bool FUN_140879090(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    return (static_cast<uint8_t>((static_cast<int32_t>(value1) >> 0x1d)) & 7) == 2;
}
}   // namespace f4m_140879090

// @f4 0x1408790a0
namespace f4m_1408790a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    uint8_t unk5C;
};

unsigned int FUN_1408790a0(UnkObject* self) {
    return self->unk5C;
}
}   // namespace f4m_1408790a0

// @f4 0x1408790b0
namespace f4m_1408790b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140879110(void*);

void FUN_1408790b0(Object* apArg1)
{
    FUN_140879110(&apArg1->m8);
}
}   // namespace f4m_1408790b0

// @f4 0x1408790c0
namespace f4m_1408790c0 {
struct BSTTuple8790c0 {
    uint8_t first;
    bool second;
};

struct BSTScatterTableEntry8790c0 {
    uint32_t key;
    BSTTuple8790c0 value;
    BSTScatterTableEntry8790c0* next;
};

struct BSTScatterTableKernel8790c0 {
    int32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry8790c0* pTerminator;

    bool QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x1408790c0
bool BSTScatterTableKernel8790c0::QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry8790c0 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry8790c0 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted;
            wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_1408790c0

// @f4 0x140879110
namespace f4m_140879110 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140879110 { uint32_t key; Entry_140879110* next; };

struct Table_140879110 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140879110* sentinel;
    uint8_t pad18[0x8];
    Entry_140879110* entries;

    __forceinline Entry_140879110* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_140879110* result = 0;
        if (entries) {
            Entry_140879110* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140879110(Table_140879110* table, const uint32_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_140879110

// @f4 0x140879650
namespace f4m_140879650 {
// src: PC_PDB_2019 0x140879650
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<CombatObjectBase>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class CombatObjectBase;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_14374dd44;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14374dd44), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a595cc;
extern uint32_t DAT_145a5c5f8;
extern FactoryInstance DAT_145a595d0;
void FUN_142bc4e70();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a595cc;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a595cc, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a595cc;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a5c5f8 & 1))
    {
        DAT_145a5c5f8 |= 1;
        new (&DAT_145a595d0) FactoryInstance;
        atexit(FUN_142bc4e70);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a595cc = 2;
    }
    return DAT_145a595d0;
}
}   // namespace f4m_140879650

// @f4 0x140879730
namespace f4m_140879730 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_140879730: returns a static array that is built on first use; a state word makes the first use thread-safe
// (0 not started, 1 being built, 2 done): the first caller marks it busy, the others wait until it is done.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);   // the allocator's constructor
void FUN_141b10d00(BSTArrayBase* base);                 // the array base's constructor

extern uint32_t DAT_145a5c7d4;                  // the state of the first use
extern uint32_t DAT_145a5c7f8;                  // guard bit of the array
extern BSTArrayHeapAllocator DAT_145a5c7d8;     // the array: its allocator
extern BSTArrayBase DAT_145a5c7e8;              // the array: its element count
void FUN_142bc4e80();                           // the array's destructor, run at exit
int FUN_142936bcc(void (*function)());          // atexit

BSTArrayHeapAllocator* FUN_140879730()
{
    uint32_t state = DAT_145a5c7d4;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(&DAT_145a5c7d4), 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            do
            {
                uint32_t milliseconds;
                if (spinCount < 10000)
                {
                    ++spinCount;
                    milliseconds = 0;
                }
                else
                {
                    milliseconds = 1;
                }
                Sleep(milliseconds);
                state = DAT_145a5c7d4;
            } while (state == 1);
        }
    }
    if ((DAT_145a5c7f8 & 1) == 0)
    {
        DAT_145a5c7f8 |= 1;
        FUN_141b10fd0(&DAT_145a5c7d8);
        FUN_141b10d00(&DAT_145a5c7e8);
        FUN_142936bcc(FUN_142bc4e80);
    }
    if (state == 0)
    {
        _mm_mfence();
        DAT_145a5c7d4 = 2;
    }
    return &DAT_145a5c7d8;
}
}   // namespace f4m_140879730

// @f4 0x140879ee0
namespace f4m_140879ee0 {
// Passes a_arg and a counted copy of this holder's object to the manager at DAT_145a5c770; returns its result.

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct RefPtr
{
	RefPtr(RefCounted* a_object) : ptr(a_object)
	{
		if (ptr)
			_InterlockedIncrement(&ptr->refCount);
	}

	~RefPtr()
	{
		RefCounted* object = ptr;
		if (object && _InterlockedDecrement(&object->refCount) == 0)
			object->DeleteThis(1);
	}

	RefCounted* ptr;  // 00
};

struct Manager145a5c770
{
	bool FUN_1411de900(void* a_arg, const RefPtr& a_object) throw();
};

extern Manager145a5c770* DAT_145a5c770;

struct RefHolder
{
	bool FUN_140879ee0(void* a_arg);

	RefCounted* object;  // 00
};

bool RefHolder::FUN_140879ee0(void* a_arg)
{
	RefPtr copy(object);
	return DAT_145a5c770->FUN_1411de900(a_arg, copy);
}
}   // namespace f4m_140879ee0

// @f4 0x140879f30
namespace f4m_140879f30 {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* DAT_145a5c770;
bool FUN_1411de900(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool FUN_140879f30(const NiPointer<NiRefObject>& object, void* key)
{
    NiPointer<NiRefObject> copy(object);
    bool result = FUN_1411de900(DAT_145a5c770, key, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace f4m_140879f30

// @f4 0x140879f80
namespace f4m_140879f80 {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0xb8; virtual slot 26 cancels it.
class StatedRequest_b8 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0xa0];
    uint32_t outerState;    // B8
};

void FUN_1411dc520(StatedRequest_b8* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void FUN_140879f80(StatedRequest_b8* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    FUN_1411dc520(request, 7);
    request->outerState = 7;
}
}   // namespace f4m_140879f80

// @f4 0x140879fc0
namespace f4m_140879fc0 {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0x80; virtual slot 26 cancels it.
class StatedRequest_80 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0x68];
    uint32_t outerState;    // 80
};

void FUN_1411dc520(StatedRequest_80* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void FUN_140879fc0(StatedRequest_80* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    FUN_1411dc520(request, 7);
    request->outerState = 7;
}
}   // namespace f4m_140879fc0
