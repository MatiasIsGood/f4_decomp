// src/f4staging/f4blk_142590000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include "MemoryManager.h"
#include <type_traits>
#include <xutility>
#include <new>

// @f4 0x142599010
namespace f4m_142599010 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_142599010(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142599010

// @f4 0x142599090
namespace f4m_142599090 {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void FUN_142599090(Node* dst, Node* src) {
    Node* c = src->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == src) {
        dst->child = c->Clone(dst);
        Node* sc = src->child;
        if (sc) {
            sc->Destroy(sc != src);
            src->child = 0;
        }
        return;
    }
    dst->child = c;
    src->child = 0;
}
}   // namespace f4m_142599090

// @f4 0x142599110
namespace f4m_142599110 {
// src: reasoned name

extern unsigned char DAT_1438ae8c0[];

void* FUN_142599110()
{
    return DAT_1438ae8c0;
}
}   // namespace f4m_142599110

// @f4 0x142599120
namespace f4m_142599120 {
// src: reasoned name

extern unsigned char DAT_1438ae6e0[];

void* FUN_142599120()
{
    return DAT_1438ae6e0;
}
}   // namespace f4m_142599120

// @f4 0x142599130
namespace f4m_142599130 {
// src: reasoned name

extern unsigned char DAT_1438ae420[];

void* FUN_142599130()
{
    return DAT_1438ae420;
}
}   // namespace f4m_142599130

// @f4 0x142599140
namespace f4m_142599140 {
// src: reasoned name

extern unsigned char DAT_1438ae2f0[];

void* FUN_142599140()
{
    return DAT_1438ae2f0;
}
}   // namespace f4m_142599140

// @f4 0x142599150
namespace f4m_142599150 {
// src: reasoned name

extern unsigned char DAT_1438ae5a0[];

void* FUN_142599150()
{
    return DAT_1438ae5a0;
}
}   // namespace f4m_142599150

// @f4 0x142599160
namespace f4m_142599160 {
// src: reasoned name

extern unsigned char DAT_1438ae130[];

void* FUN_142599160()
{
    return DAT_1438ae130;
}
}   // namespace f4m_142599160

// @f4 0x142599170
namespace f4m_142599170 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_142599170(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_142599170

// @f4 0x1425991b0
namespace f4m_1425991b0 {
extern "C" void FUN_142597d30(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void FUN_1425991b0(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        FUN_142597d30(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1425991b0

// @f4 0x1425991f0
namespace f4m_1425991f0 {
extern "C" void FUN_142597da0(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void FUN_1425991f0(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        FUN_142597da0(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_1425991f0

// @f4 0x142599230
namespace f4m_142599230 {
extern "C" void FUN_142597e10(void* self, void* ptr, void* end);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Container_142591680 {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void FUN_142599230(Container_142591680* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container_142591680*)>(DAT_142c176f8)(self);
        FUN_142597e10(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_142599230

// @f4 0x142599270
namespace f4m_142599270 {
namespace std {
// The container base of the standard vector (internal MSVC type).  src: reasoned name
class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};
}

// Destroys a range of vector elements.  src: reasoned name
extern "C" void FUN_142597e80(void* self, void* first, void* last);

// The allocator's block free entry point.  src: reasoned name
extern "C" void (*DAT_1465a34c0)(void* block);

// The three pointers of a growable element array.  src: reasoned name
struct ElementArray {
    void* first;  // +0x00
    void* last;   // +0x08
    void* end;    // +0x10
};

// Destroys the elements, frees the storage and leaves the array empty.
void FUN_142599270(ElementArray* self)
{
    if (self->first != NULL) {
        ((std::_Container_base0*)self)->_Orphan_all();
        FUN_142597e80(self, self->first, self->last);
        DAT_1465a34c0(self->first);
        self->first = NULL;
        self->last = NULL;
        self->end = NULL;
    }
}
}   // namespace f4m_142599270

// @f4 0x1425992b0
namespace f4m_1425992b0 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425992b0(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425992b0

// @f4 0x142599340
namespace f4m_142599340 {
// FUN_142599340: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142599340()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142599340

// @f4 0x142599360
namespace f4m_142599360 {
// FUN_142599360: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142599360()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142599360

// @f4 0x142599380
namespace f4m_142599380 {
// FUN_142599380: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142599380()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142599380

// @f4 0x142599400
namespace f4m_142599400 {
// FUN_142599400: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142599400 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142599400(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142599400 {
    Item_142599400* FUN_142599400(size_t a_count);
};

Item_142599400* Allocator_142599400::FUN_142599400(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142599400) < a_count ||
               (block = HeapAllocate_142599400(a_count * sizeof(Item_142599400))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142599400*>(block);
}
}   // namespace f4m_142599400

// @f4 0x142599470
namespace f4m_142599470 {
struct MemoryManager;
struct Allocator;
typedef std::aligned_storage<0x48, 8>::type AllocatedEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* Allocate(size_t bytes)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}

AllocatedEntry* FUN_142599470(Allocator*, size_t count)
{
    AllocatedEntry* entries = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(AllocatedEntry) ||
            !(entries = static_cast<AllocatedEntry*>(Allocate(count * sizeof(AllocatedEntry)))))
        {
            std::_Xbad_alloc();
        }
    }
    return entries;
}
}   // namespace f4m_142599470

// @f4 0x1425994e0
namespace f4m_1425994e0 {
// FUN_1425994e0: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425994e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425994e0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425994e0 {
    Item_1425994e0* FUN_1425994e0(size_t a_count);
};

Item_1425994e0* Allocator_1425994e0::FUN_1425994e0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425994e0) < a_count ||
               (block = HeapAllocate_1425994e0(a_count * sizeof(Item_1425994e0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425994e0*>(block);
}
}   // namespace f4m_1425994e0

// @f4 0x142599550
namespace f4m_142599550 {
// FUN_142599550: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142599550 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142599550(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142599550 {
    Item_142599550* FUN_142599550(size_t a_count);
};

Item_142599550* Allocator_142599550::FUN_142599550(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142599550) < a_count ||
               (block = HeapAllocate_142599550(a_count * sizeof(Item_142599550))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142599550*>(block);
}
}   // namespace f4m_142599550

// @f4 0x1425995c0
namespace f4m_1425995c0 {
// FUN_1425995c0: allocates room for a_count 64-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425995c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425995c0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1425995c0 {
    Item_1425995c0* FUN_1425995c0(size_t a_count);
};

Item_1425995c0* Allocator_1425995c0::FUN_1425995c0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425995c0) < a_count ||
               (block = HeapAllocate_1425995c0(a_count * sizeof(Item_1425995c0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425995c0*>(block);
}
}   // namespace f4m_1425995c0

// @f4 0x142599630
namespace f4m_142599630 {
// FUN_142599630: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142599630 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142599630(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142599630 {
    Item_142599630* FUN_142599630(size_t a_count);
};

Item_142599630* Allocator_142599630::FUN_142599630(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142599630) < a_count ||
               (block = HeapAllocate_142599630(a_count * sizeof(Item_142599630))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142599630*>(block);
}
}   // namespace f4m_142599630

// @f4 0x142599910
namespace f4m_142599910 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint64_t unknown018;
};

void FUN_142595c20(Object* object);
void FUN_142599a70(Object* object);

void FUN_142599910(Object* object)
{
    uint64_t value = object->unknown008;
    if (object->unknown000 == value)
    {
        FUN_142595c20(object);
    }
    else
    {
        FUN_142599a70(object);
    }
    object->unknown018 = 0;
}
}   // namespace f4m_142599910

// @f4 0x142599950
namespace f4m_142599950 {
void FUN_142595c90();
void FUN_142599b00(void* a1);

void FUN_142599950(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_142595c90();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_142599b00(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142599950

// @f4 0x142599990
namespace f4m_142599990 {
void FUN_142595d00();
void FUN_142599b90(void* a1);

void FUN_142599990(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_142595d00();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_142599b90(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142599990

// @f4 0x1425999d0
namespace f4m_1425999d0 {
void FUN_142595d70();
void FUN_142599c20(void* a1);

void FUN_1425999d0(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_142595d70();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_142599c20(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_1425999d0

// @f4 0x142599a10
namespace f4m_142599a10 {
extern "C" void* DAT_142c176f8;

struct Container_142599a10 {
    void* begin;
    void* end;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_142599a10(Container_142599a10* self)
{
    if (self->begin != self->end) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        void* begin = self->begin;
        self->unk18 = 0;
        self->end = begin;
    } else {
        self->unk18 = 0;
    }
}
}   // namespace f4m_142599a10

// @f4 0x142599a50
namespace f4m_142599a50 {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// The three pointers of a release-mode vector: first element, one-past-last,
// and one-past-the-allocated-end.
struct VectorData {
    void* first;
    void* last;
    void* end;
};

// FUN_142599a50: release-mode vector clear -- drop every element without
// destroying storage, then point last back at first.
void FUN_142599a50(VectorData* v)
{
    ((std::_Container_base0*)v)->_Orphan_all();
    v->last = v->first;
}
}   // namespace f4m_142599a50

// @f4 0x142599a70
namespace f4m_142599a70 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Element_142599a70 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Container_142599a70 {
    Element_142599a70* begin;
    Element_142599a70* end;
};

extern "C" void FUN_142599a70(Container_142599a70* self)
{
    reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
    Element_142599a70* end = self->end;
    Element_142599a70* it = self->begin;
    if (it != end) {
        do {
            if (it != nullptr && it->unk00 != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(it);
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(it->unk00);
                it->unk00 = nullptr;
                it->unk08 = nullptr;
                it->unk10 = nullptr;
            }
            it += 1;
        } while (it != end);
        self->end = self->begin;
    } else {
        self->end = it;
    }
}
}   // namespace f4m_142599a70

// @f4 0x142599b00
namespace f4m_142599b00 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142599b00 {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void FUN_142599b00(Cls_142599b00* self)
{
    reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
    uint8_t* rsi = self->end;
    uint8_t* rbx = self->begin;
    if (rbx != rsi) {
        do {
            if (rbx != nullptr && *reinterpret_cast<void**>(rbx) != nullptr) {
                reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(rbx);
                reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(rbx));
                *reinterpret_cast<void**>(rbx) = nullptr;
                *reinterpret_cast<void**>(rbx + 8) = nullptr;
                *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
            }
            rbx += 0x40;
        } while (rbx != rsi);
        self->end = self->begin;
    } else {
        self->end = rbx;
    }
}
}   // namespace f4m_142599b00

// @f4 0x142599b90
namespace f4m_142599b90 {
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern "C" void (*DAT_1465a34c0)(void* p);

struct Elem {
    void* first;
    void* last;
    void* end;
};

struct Vec {
    Elem* first;
    Elem* last;
};

void FUN_142599b90(Vec* v)
{
    ((std::_Container_base0*)v)->_Orphan_all();
    Elem* end = v->last;
    Elem* it = v->first;
    while (it != end)
    {
        if (it && it->first != nullptr)
        {
            ((std::_Container_base0*)it)->_Orphan_all();
            DAT_1465a34c0(it->first);
            it->first = nullptr;
            it->last = nullptr;
            it->end = nullptr;
        }
        it = (Elem*)((uint8_t*)it + 0x60);
    }
    v->last = v->first;
}
}   // namespace f4m_142599b90

// @f4 0x142599c20
namespace f4m_142599c20 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Elem_142599c20 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x88];
};

struct Cls_142599c20 {
    Elem_142599c20* begin;
    Elem_142599c20* end;
};

extern "C" void FUN_142599c20(Cls_142599c20* self)
{
    reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
    Elem_142599c20* rsi = self->end;
    Elem_142599c20* rbx = self->begin;
    if (rbx != rsi) {
        do {
            if (rbx != nullptr && rbx->unk00 != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(rbx);
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(rbx->unk00);
                rbx->unk00 = nullptr;
                rbx->unk08 = nullptr;
                rbx->unk10 = nullptr;
            }
            rbx = reinterpret_cast<Elem_142599c20*>(reinterpret_cast<uint8_t*>(rbx) + 0xa0);
        } while (rbx != rsi);
        self->end = self->begin;
        return;
    }
    self->end = rbx;
}
}   // namespace f4m_142599c20

// @f4 0x142599cc0
namespace f4m_142599cc0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Vector_142599cc0 : public std::_Container_base0 {
    void* first;
    void* last;
};

// Empties the vector: orphans its iterators and moves its end back to its start.
void FUN_142599cc0(Vector_142599cc0* vector)
{
    vector->_Orphan_all();
    vector->last = vector->first;
}
}   // namespace f4m_142599cc0

// @f4 0x142599cf0
namespace f4m_142599cf0 {
// src: PC_PDB_2019 0x142599cf0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14258dec0(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14258dec0(this, &other); }
};

void FUN_142599cf0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142599cf0

// @f4 0x142599e70
namespace f4m_142599e70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142599e70(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599e70

// @f4 0x142599eb0
namespace f4m_142599eb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142599eb0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599eb0

// @f4 0x142599ef0
namespace f4m_142599ef0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142599ef0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599ef0

// @f4 0x142599f30
namespace f4m_142599f30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142599f30(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599f30

// @f4 0x142599f70
namespace f4m_142599f70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142599f70(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599f70

// @f4 0x142599fb0
namespace f4m_142599fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142599fb0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142599fb0
