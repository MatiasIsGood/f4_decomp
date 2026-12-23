// src/f4staging/f4blk_140640000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140642200
namespace f4m_140642200 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object8* m0;
    Object3* m8;
};

struct Object2
{
    int m0;
};

struct Object3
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
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(unsigned char, int);
};

struct Object4
{
    int m0;
};

struct Object5
{
    uint8_t pad0[0x44];
    int m44;
    void* m48;
    uint8_t pad50[0x20];
    unsigned short m70;
    uint8_t pad72[0x16];
    void* m88;
};

struct Object6
{
    uint8_t pad0[0x150];
    Object7* m150;
    uint8_t pad158[0x538];
    unsigned char m690;
};

struct Object7
{
    uint8_t pad0[0x5e8];
    void* m5e8;
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual unsigned char vf4();
};

struct Object9
{
    uint8_t pad0[0x1a0];
    uint64_t m1a0[128];
};

struct StackObj20
{
    void* m0;
    unsigned short m8;
    uint8_t pada[0x2];
    int mc;
    void* m10;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    float m28;
    uint8_t pad2c[0x4];
    void* m30;
};

extern Object9* DAT_1458e0ad8;
unsigned char FUN_1404246e0(void*, int, void (*)());
void FUN_140640ae0();
void FUN_1414b2500(void*) throw();
void FUN_1414b2640(void*) throw();
void* FUN_1414c1bb0(Object6*, int, int);
void FUN_14151ff30(Object6*, void*, Object5*, void*);
Object5* FUN_141d7f660(void*);
Object4* FUN_141d7f7c0(void*, void*);
Object6* FUN_141d7f880(void*);
Object2* FUN_141d80640(void*, void*);
unsigned char FUN_141d810a0(void*);

struct ReadAccessGuard
{
    void* m0;
    ReadAccessGuard(void* p) : m0(p) { FUN_1414b2500(m0); }
    ~ReadAccessGuard() { FUN_1414b2640(m0); }
};

int FUN_140642200(Object* apArg1, void* apArg2)
{
    __int64 tmp;
    StackObj20 tmp2;
    unsigned char result;
    Object2* result2;
    uint64_t value3;
    unsigned char result3;
    Object6* result4;
    Object4* result5;
    void* result6;
    unsigned char result7;
    Object5* result8;
    void* value10;
    void* value12;
    void* value14;
    unsigned char result12;
    result = FUN_141d810a0(apArg2);
    if (result != 0)
    {
        result2 = FUN_141d80640(apArg2, &tmp);
        uint32_t layer = result2->m0 & 0x7f;
        value3 = DAT_1458e0ad8->m1a0[layer];
        result3 = apArg1->m8->vf192(1, layer);
        if ((result3 != 0 && (0x100000000 & value3) != 0) || (value3 & 0x100) != 0)
        {
            result4 = FUN_141d7f880(apArg2);
            result5 = FUN_141d7f7c0(apArg2, &tmp);
            result6 = FUN_1414c1bb0(result4, 0, result5->m0);
            result7 = FUN_1404246e0(result6, 0, FUN_140640ae0);
            if (result7 != 0)
            {
                result8 = FUN_141d7f660(apArg2);
                tmp2.mc = 0;
                tmp2.m10 = 0;
                tmp2.m0 = 0;
                tmp2.m18 = 0;
                tmp2.m8 = 0xffff;
                tmp2.m8 = result8->m70;
                tmp2.mc = result8->m44;
                tmp2.m10 = result8->m88;
                value10 = result8->m48;
                tmp2.m30 = result8;
                tmp2.m28 = 0.0f;
                tmp2.m20 = value10;
                {
                    ReadAccessGuard guard(&result4->m690);
                    value12 = result4->m150->m5e8;
                }
                value14 = apArg1->m0;
                tmp2.m0 = value12;
                FUN_14151ff30(result4, &tmp2, result8, value14);
            }
        }
    }
    result12 = apArg1->m0->vf4();
    return (result12 != 0);
}
}   // namespace f4m_140642200

// @f4 0x140642430
namespace f4m_140642430 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140642430(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140642430

// @f4 0x1406424b0
namespace f4m_1406424b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1406424b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406424b0

// @f4 0x140642540
namespace f4m_140642540 {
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

bool FUN_140642540(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140642540

// @f4 0x140642590
namespace f4m_140642590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140642590(ManagedObject* const& object)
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
}   // namespace f4m_140642590

// @f4 0x140642610
namespace f4m_140642610 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140642610(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140642610

// @f4 0x140642630
namespace f4m_140642630 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140642630(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140642630

// @f4 0x1406426a0
namespace f4m_1406426a0 {
// A small array of 32-bit values: two kept inline (flag bit 31 of the first word), more on the heap.
struct SmallValueArray_1406426a0
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		unsigned int* m_heap;
		unsigned int m_inline[2];
	};
	unsigned int m_size;

	unsigned int Find(const unsigned int& a_value)
	{
		unsigned int size = m_size;
		unsigned int index = 0xFFFFFFFF;
		for (unsigned int i = 0; i < size && index == 0xFFFFFFFF; ++i)
		{
			unsigned int* items = (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap;
			if (items[i] == a_value)
				index = i;
		}
		return index;
	}

	unsigned int FUN_140643a80(const unsigned int& a_value);
	unsigned int FUN_1406426a0(const unsigned int& a_value);
};

// Returns the index of the value, appending it first when the array does not hold it yet.
unsigned int SmallValueArray_1406426a0::FUN_1406426a0(const unsigned int& a_value)
{
	unsigned int index = Find(a_value);
	if (index == 0xFFFFFFFF)
		index = FUN_140643a80(a_value);
	return index;
}
}   // namespace f4m_1406426a0

// @f4 0x1406429c0
namespace f4m_1406429c0 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
public:
    BSTSmallArray(const BSTSmallArray& other) throw();
};

typedef BSTSmallArray<unsigned, 1> TriggerValues;
extern void FUN_140642ea0(TriggerValues*, const TriggerValues&) throw();
template<> inline TriggerValues::BSTSmallArray(const TriggerValues& other) throw()
{
    FUN_140642ea0(this, other);
}

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned trap;
        unsigned trigger;
        TriggerValues values;
        void* userData;
    };
};

typedef ActiveTriggers::TrapTriggerInfo TrapTriggerInfo;

template<> template<>
// src: PC_PDB_2019 0x1406429c0
void BSTArray<TrapTriggerInfo, BSTArrayHeapAllocator>::ConstructItems<const TrapTriggerInfo&>(
    unsigned aiStartIndex, unsigned aiCount, const TrapTriggerInfo& aP0)
{
    TrapTriggerInfo* next = static_cast<TrapTriggerInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) TrapTriggerInfo(aP0);
}
}   // namespace f4m_1406429c0

// @f4 0x140642a70
namespace f4m_140642a70 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140642a70 {
    void* items[32];
    PointerBlock140642a70* next;
};

struct SegmentIterator140642a70 {
    void** current;
    PointerBlock140642a70* block;

    SegmentIterator140642a70(void** position, PointerBlock140642a70* owner) : current(position), block(owner) {}
    SegmentIterator140642a70(const SegmentIterator140642a70& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140642a70 {
    void* unk00;
    PointerBlock140642a70* readBlock;
    void* unk10;
    PointerBlock140642a70* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140642a70* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140642a70 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140642a70(Normalize(writeCursor), 0)
                                         : SegmentIterator140642a70(readBlock ? readCursor : 0, readBlock);
    }
};

// Element type: only the dword key at +0x60 is read.  src: reasoned layout
struct KeyedObject140642a70 {
    uint8_t unk00[0x60];
    uint32_t key;
};

// src: reasoned name (index of the element whose key at +0x60 equals *key, in read order; -1 when absent)
int SegmentedPointerArray_IndexOfKey_140642a70(SegmentedPointerArray140642a70* array, const uint32_t* key)
{
    int index = 0;
    SegmentIterator140642a70 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140642a70* block = it.block;
    while (current != end) {
        if (((KeyedObject140642a70*)*current)->key == *key)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_140642a70

// @f4 0x140642b40
namespace f4m_140642b40 {
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class ActiveTriggers {
public:
    struct TrapTriggerInfo {
        unsigned char triggerData[40];
    };
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x140642b40
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool TriggerPredicate(const ActiveTriggers::TrapTriggerInfo&, const ActiveTriggers::TrapTriggerInfo&);
template unsigned Find<ActiveTriggers::TrapTriggerInfo, TriggerPredicate, BSTArrayHeapAllocator, ActiveTriggers::TrapTriggerInfo>(
    const BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>&, const ActiveTriggers::TrapTriggerInfo&, unsigned, TriggerPredicate&);
}   // namespace f4m_140642b40

// @f4 0x140642bb0
namespace f4m_140642bb0 {
struct IdArray
{
    uint32_t capacityAndFlags;
    union
    {
        uint32_t* allocated;
        uint32_t inlineEntries[2];
    };
    uint32_t count;

};

uint32_t FUN_140642bb0(const IdArray* array, const uint32_t& value, uint32_t start)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = start; index < array->count && found == uint32_t(-1); ++index)
    {
        const uint32_t* data = array->capacityAndFlags & 0x80000000u ? array->inlineEntries : array->allocated;
        if (data[index] == value)
            found = index;
    }
    return found;
}
}   // namespace f4m_140642bb0

// @f4 0x140642c10
namespace f4m_140642c10 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int FUN_140642c10(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140642c10

// @f4 0x140642c70
namespace f4m_140642c70 {
extern "C" {
    void FUN_140642cc0(void* param_rcx, void* param_rdx);
}

void FUN_140642c70(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        FUN_140642cc0(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace f4m_140642c70

// @f4 0x140642cc0
namespace f4m_140642cc0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class hknpBody;

class RefCounted_140642cc0
{
public:
    virtual ~RefCounted_140642cc0();
    virtual void DeleteThis();

    long DecRefCount()
    {
        long c = _InterlockedDecrement(&refCount);
        if ((c & 0x3ff) == 0)
            DeleteThis();
        return c;
    }

    long refCount;
};

class TESObjectREFR
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    RefCounted_140642cc0 refCounted;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <unsigned int Index, unsigned int Age>
class BSUntypedPointerHandle
{
public:
    unsigned int m_handleEntryIndex;
};

template <class T, class U>
class BSPointerHandle : public U
{
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

namespace ActiveTriggers
{
    void BodyLeftTrigger(const hknpBody& arBody, NiPointer<TESObjectREFR>& arRefr);
}

struct Lambda_140642cc0
{
    const hknpBody* body;
};

struct Shim_140642cc0
{
    const Lambda_140642cc0* lambda;
};

struct SetNode_140642cc0
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > entries[8];
    SetNode_140642cc0* children[9];
    unsigned int count;
};

// src: PC_PDB_2019 0x140642cc0
BSContainer::ForEachResult FUN_140642cc0(const SetNode_140642cc0* apNode, const Shim_140642cc0& arFunctor)
{
    unsigned int count = apNode->count;
    if (count != 0)
    {
        SetNode_140642cc0* const* child = apNode->children;
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = FUN_140642cc0(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            const Lambda_140642cc0& lam = *arFunctor.lambda;
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle = *entry;
            NiPointer<TESObjectREFR> refr;
            refr.m_pObject = 0;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, refr);
            ActiveTriggers::BodyLeftTrigger(*lam.body, refr);
            if (refr.m_pObject)
                refr.m_pObject->refCounted.DecRefCount();
            ++entry;
            ++child;
        } while (--count);
        return *child ? FUN_140642cc0(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140642cc0

// @f4 0x140642da0
namespace f4m_140642da0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_140642200(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140642da0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140642200(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140642da0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140642da0

// @f4 0x140642e80
namespace f4m_140642e80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140642e80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140642e80

// @f4 0x140642ea0
namespace f4m_140642ea0 {
// A Havok physics body handle.  src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142cbbb98[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> >, its vtable set by hand.
struct Unknown140642ea0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140642ea0Functor& functor, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown140642ea0Iterator {
public:
    explicit Unknown140642ea0Iterator(const hknpBodyId* item) : item(item) {}
    const hknpBodyId& operator*() const { return *item; }
    Unknown140642ea0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140642ea0Iterator& other) const { return item != other.item; }

    const hknpBodyId* item;
};

// A BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> >.  src: PC_PDB_2019 0x140642ea0
class Unknown140642ea0Array {
public:
    hknpBodyId* GetData()
    {
        hknpBodyId* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<hknpBodyId*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }
    const hknpBodyId* GetData() const
    {
        const hknpBodyId* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<const hknpBodyId*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    Unknown140642ea0Iterator begin() const
    {
        const hknpBodyId* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown140642ea0Iterator(first);
    }
    Unknown140642ea0Iterator end() const
    {
        const hknpBodyId* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown140642ea0Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140642ea0Functor functor;
        functor.vtable = DAT_142cbbb98;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(hknpBodyId));
    }

    void Add(const hknpBodyId& item)
    {
        Unknown140642ea0Functor functor;
        functor.vtable = DAT_142cbbb98;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(hknpBodyId));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&GetData()[index]) hknpBodyId(item);
        }
    }

    // Copies aCopy.
    Unknown140642ea0Array* FUN_140642ea0(const Unknown140642ea0Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        hknpBodyId* heap;
        uint8_t local[4];
    };
    BSTArrayBase base;
};

Unknown140642ea0Array* Unknown140642ea0Array::FUN_140642ea0(const Unknown140642ea0Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_140642ea0

// @f4 0x140642fc0
namespace f4m_140642fc0 {
// The base constructor is not declared in BSTArray.h yet; call it here by its
// placeholder name as a free function taking the object pointer.
void FUN_141b10d00(BSTArrayBase* base);

// A container whose first word is a sentinel index and whose element count is
// kept in an array base at offset 0x10.  src: reasoned name
struct IndexedArray {
    int index;              // +0x00
    uint32_t unk04;         // +0x04
    uint32_t unk08;         // +0x08
    uint32_t unk0c;         // +0x0c
    BSTArrayBase array;     // +0x10
};

IndexedArray* FUN_140642fc0(IndexedArray* self)
{
    self->index = 0x80000000;
    FUN_141b10d00(&self->array);
    return self;
}
}   // namespace f4m_140642fc0
