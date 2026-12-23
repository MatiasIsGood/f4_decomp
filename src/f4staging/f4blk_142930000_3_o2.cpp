// src/f4staging/f4blk_142930000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdexcept>
#include "MemoryManager.h"
#include <vector>
#include <xutility>
#include <new>

// @f4 0x142933200
namespace f4m_142933200 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint64_t);

uint64_t FUN_142933200(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_142936d38(arg1, static_cast<uint32_t>(static_cast<uint8_t>(arg3)), arg2);
    return arg1 + arg2;
}
}   // namespace f4m_142933200

// @f4 0x1429332c0
namespace f4m_1429332c0 {
size_t FUN_1429332c0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 136);
    const size_t maxSize = 0x1e1e1e1e1e1e1e1ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_1429332c0

// @f4 0x142933320
namespace f4m_142933320 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142933320(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142933320

// @f4 0x142933340
namespace f4m_142933340 {
// FUN_142933340: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142933340 {
    Result_142933340(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142933340 {
    uint64_t unk00;  // 00

    Result_142933340 FUN_142933340(void* a_value);
};

Result_142933340 Object_142933340::FUN_142933340(void* a_value)
{
    return Result_142933340(a_value);
}
}   // namespace f4m_142933340

// @f4 0x142933350
namespace f4m_142933350 {
// FUN_142933350: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142933350 {
    Result_142933350(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142933350 {
    uint64_t unk00;  // 00

    Result_142933350 FUN_142933350(void* a_value);
};

Result_142933350 Object_142933350::FUN_142933350(void* a_value)
{
    return Result_142933350(a_value);
}
}   // namespace f4m_142933350

// @f4 0x142933360
namespace f4m_142933360 {
// An eight-byte result returned through memory.
struct Result_142933360
{
    Result_142933360(void* value) : value(value) {}

    void* value;
};

struct Object_142933360
{
    Result_142933360 FUN_142933360(void* value);
};

// Wraps the value.
Result_142933360 Object_142933360::FUN_142933360(void* value)
{
    return Result_142933360(value);
}
}   // namespace f4m_142933360

// @f4 0x142933370
namespace f4m_142933370 {
// Does nothing (an empty override or callback).
void FUN_142933370()
{
}
}   // namespace f4m_142933370

// @f4 0x1429336d0
namespace f4m_1429336d0 {
// std::vector<uchar>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct uchar_Vector {
    // uchar: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_142933380(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void uchar_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_142933380(_Grow_to(size() + count));
    }
}
}   // namespace f4m_1429336d0

// @f4 0x142933750
namespace f4m_142933750 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142933750 {
    char data[0x2];
};
struct Vector_142933750 {
    Element_142933750* first;
    Element_142933750* last;
    Element_142933750* end;
};
void FUN_142933470(Vector_142933750* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_142933750(const Vector_142933750* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x2-byte elements (reallocation by FUN_142933470).
void FUN_142933750(Vector_142933750* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142933470(vector, GrowTo_142933750(vector, size + count));
    }
}
}   // namespace f4m_142933750

// @f4 0x1429337e0
namespace f4m_1429337e0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1429337e0 {
    char data[0x88];
};
struct Vector_1429337e0 {
    Element_1429337e0* first;
    Element_1429337e0* last;
    Element_1429337e0* end;
};
size_t FUN_1429332c0(Vector_1429337e0* vector, size_t count);
void FUN_142933570(Vector_1429337e0* vector, size_t capacity);

// Makes room for count more 0x88-byte elements (growth from FUN_1429332c0, reallocation by FUN_142933570).
void FUN_1429337e0(Vector_1429337e0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x1E1E1E1E1E1E1E1 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142933570(vector, FUN_1429332c0(vector, size + count));
    }
}
}   // namespace f4m_1429337e0

// @f4 0x142933880
namespace f4m_142933880 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_142933880(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	}
}
}   // namespace f4m_142933880

// @f4 0x142933930
namespace f4m_142933930 {
// FUN_142933930: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142933930()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142933930

// @f4 0x142933950
namespace f4m_142933950 {
// FUN_142933950: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142933950()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142933950

// @f4 0x142933970
namespace f4m_142933970 {
// FUN_142933970: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142933970()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142933970

// @f4 0x142933990
namespace f4m_142933990 {
namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

class MemoryManager {
protected:
    static void UpdateInitState(char* cbuffer, unsigned int* fence);

public:
    void* Allocate(unsigned __int64 count, unsigned int flags, bool zero);
    unsigned char* FUN_142933990(unsigned __int64 count);
};

extern "C" {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
}

unsigned char* MemoryManager::FUN_142933990(unsigned __int64 count)
{
    unsigned char* block = nullptr;
    if (count != 0 && count <= (unsigned __int64)-1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        block = static_cast<unsigned char*>(DAT_1438cc980.Allocate(count, 0, false));
    }
    if (count != 0 && block == nullptr)
        std::_Xbad_alloc();
    return block;
}
}   // namespace f4m_142933990

// @f4 0x1429339f0
namespace f4m_1429339f0 {
// The global allocator's one-time initialisation guard and the manager it guards.
// src: modding community (engine memory manager)
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* object, uint32_t* guard);
extern "C" void* FUN_141b0efd0(void* manager, size_t bytes, unsigned int align, uint8_t aligned);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// Allocate storage for a run of two-byte elements through the engine's global
// allocator, returning null for an empty run and throwing on failure.
// src: reasoned name
void* AllocateWordRun(void* /*manager, unused*/, size_t count)
{
    void* block = nullptr;
    if (count != 0) {
        if (count <= 0x7fffffffffffffffull) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            block = FUN_141b0efd0(&DAT_1438cc980, count * 2, 0, 0);
        }
        if (block == nullptr)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace f4m_1429339f0

// @f4 0x142933a60
namespace f4m_142933a60 {
// FUN_142933a60: allocates room for a_count 136-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142933a60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142933a60(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142933a60 {
    Item_142933a60* FUN_142933a60(size_t a_count);
};

Item_142933a60* Allocator_142933a60::FUN_142933a60(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142933a60) < a_count ||
               (block = HeapAllocate_142933a60(a_count * sizeof(Item_142933a60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142933a60*>(block);
}
}   // namespace f4m_142933a60

// @f4 0x142933ad0
namespace f4m_142933ad0 {
namespace std {

template <class T>
class allocator;

__declspec(noreturn, dllimport) void _Xbad_alloc();

} // namespace std

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool clear);

protected:
    static void UpdateInitState(char* manager, unsigned int* fence);

    friend class std::allocator<unsigned char>;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

namespace std {

template <class T>
class allocator {
public:
    T* allocate(unsigned __int64 count);
};

// src: PC_PDB_2019 0x142933ad0
template <>
unsigned char* allocator<unsigned char>::allocate(unsigned __int64 count)
{
    unsigned char* block = 0;
    if (count != 0) {
        if (count > (unsigned __int64)-1) {
            goto bad_alloc;
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        block = static_cast<unsigned char*>(DAT_1438cc980.Allocate(count, 0, false));
        if (block == 0) {
            goto bad_alloc;
        }
    }
    return block;

bad_alloc:
    _Xbad_alloc();
}

} // namespace std
}   // namespace f4m_142933ad0

// @f4 0x142933b30
namespace f4m_142933b30 {
// src: PC_PDB_2019 0x142933b30
// short* std::allocator<short>::allocate(unsigned __int64 _Count)
// Original source file: FaceGen/FanFgFile.cpp

extern "C" void FUN_141b0f450(char* pManager, unsigned int* pInitState);

namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

extern char         DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern "C" short* FUN_142933b30(void* self, unsigned __int64 _Count);

short* FUN_142933b30(void*, unsigned __int64 _Count)
{
	short* pResult = 0;
	if (_Count != 0) {
		if (_Count <= (unsigned __int64)(size_t(-1) / sizeof(short))) {
			if (DAT_1438cce00 != 2) {
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			}
			pResult = (short*)((MemoryManager*)&DAT_1438cc980)->Allocate(_Count * sizeof(short), 0, false);
		}
		if (pResult == 0) {
			std::_Xbad_alloc();
		}
	}

	return pResult;
}
}   // namespace f4m_142933b30

// @f4 0x142933ba0
namespace f4m_142933ba0 {
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* instance, void* state);

// One 0x88-byte array element.  src: reasoned name
struct Element
{
    uint8_t m_auBytes[0x88];
};

// src: reasoned name — allocates an element array through the engine manager.
void* FUN_142933ba0(void* unused, size_t count)
{
    (void)unused;

    void* block = NULL;
    if (count != 0)
    {
        if (count > (size_t)-1 / sizeof(Element))
            goto fail;

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        block = ((MemoryManager*)DAT_1438cc980)->Allocate(count * sizeof(Element), 0, false);
        if (block == NULL)
            goto fail;
    }

    return block;

fail:
    std::_Xbad_alloc();
}
}   // namespace f4m_142933ba0

// @f4 0x142933cb0
namespace f4m_142933cb0 {
struct Object_142933cb0
{
    uint64_t unk00;      
    uint8_t body[0x80];  
};

struct EntryList_142933cb0
{
    Object_142933cb0* begin;   
    Object_142933cb0* end;     
};

void FUN_1429372a8(void* item, uint32_t count, uint32_t stride, void* destructor);
void FUN_140670600();

void FUN_142933cb0(EntryList_142933cb0* list)
{
    Object_142933cb0* end = list->end;
    Object_142933cb0* current = list->begin;

    if (current != end)
    {
        do
        {
            FUN_1429372a8(&current->body, 0x20, 0x20 - 0x1c, (void*)&FUN_140670600);
            current = (Object_142933cb0*)((char*)current + 0x88);
        } while (current != end);
        list->begin = list->begin;
    }
    list->end = list->begin;
}
}   // namespace f4m_142933cb0

// @f4 0x142933d70
namespace f4m_142933d70 {
// src: PC_PDB_2019 0x142933d70

template <class T>
class FR2MatrixVTC
{
public:
	FR2MatrixVTC();
	~FR2MatrixVTC();

	T _data[8];
};

struct FanFgResidualS
{
	float resOffset;
	float resScale;
	FR2MatrixVTC<float> resMode[4];
};

namespace std
{
	template <class T>
	class allocator;

	template <>
	class allocator<FanFgResidualS>
	{
	public:
		void construct(FanFgResidualS* _Ptr);
	};

	void allocator<FanFgResidualS>::construct(FanFgResidualS* _Ptr)
	{
		new ((void*)_Ptr) FanFgResidualS;
	}
}
}   // namespace f4m_142933d70

// @f4 0x142933dc0
namespace f4m_142933dc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142933dc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142933dc0

// @f4 0x142933e00
namespace f4m_142933e00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_142933e00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142933e00

// @f4 0x142933fa0
namespace f4m_142933fa0 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_142933fa0(Iterator from, Iterator to);
};

Entry* FUN_142932370(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_140677fb0(EntryArray* array, Entry* from, Entry* to);
void FUN_142933cb0(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_142933fa0(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142933cb0(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142932370(to.position, last, from.position, from);
        FUN_140677fb0(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_142933fa0
