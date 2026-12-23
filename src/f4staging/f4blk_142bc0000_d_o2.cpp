// src/f4staging/f4blk_142bc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bcd050
namespace f4m_142bcd050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67498;
void FUN_141b41e60(void *object);

void FUN_142bcd050() { FUN_141b41e60(&DAT_145a67498); }
}   // namespace f4m_142bcd050

// @f4 0x142bcd060
namespace f4m_142bcd060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67490;
void FUN_141b41e60(void *object);

void FUN_142bcd060() { FUN_141b41e60(&DAT_145a67490); }
}   // namespace f4m_142bcd060

// @f4 0x142bcd070
namespace f4m_142bcd070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67488;
void FUN_141b41e60(void *object);

void FUN_142bcd070() { FUN_141b41e60(&DAT_145a67488); }
}   // namespace f4m_142bcd070

// @f4 0x142bcd080
namespace f4m_142bcd080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a674f0;
void FUN_141b41e60(void *object);

void FUN_142bcd080() { FUN_141b41e60(&DAT_145a674f0); }
}   // namespace f4m_142bcd080

// @f4 0x142bcd0d0
namespace f4m_142bcd0d0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bcd0d0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcd0d0

// @f4 0x142bcd130
namespace f4m_142bcd130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcd130()
{
}
}   // namespace f4m_142bcd130

// @f4 0x142bcd140
namespace f4m_142bcd140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcd140()
{
}
}   // namespace f4m_142bcd140

// @f4 0x142bcd150
namespace f4m_142bcd150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcd150()
{
}
}   // namespace f4m_142bcd150

// @f4 0x142bcd160
namespace f4m_142bcd160 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a67850;
void FUN_140b5d210(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bcd160()
{
    if (DAT_145a67850.heap.data) {
        FUN_140b5d210(&DAT_145a67850, 0, DAT_145a67850.base.size);
        DAT_145a67850.heap.Deallocate();
        DAT_145a67850.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67850.base);
    FUN_141b11250(&DAT_145a67850.heap);
}
}   // namespace f4m_142bcd160

// @f4 0x142bcd1c0
namespace f4m_142bcd1c0 {
extern void* DAT_145a67640;
extern uint32_t DAT_145a67648;
extern void* DAT_145a67650;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcd1c0()
{
    const bool isSet = (DAT_145a67648 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67640, &DAT_145a67640, DAT_145a67650);
        DAT_145a67640 = 0;
    }
    DAT_145a67648 = 0;
}
}   // namespace f4m_142bcd1c0

// @f4 0x142bcd210
namespace f4m_142bcd210 {
extern void* DAT_145a67660;
extern uint32_t DAT_145a67668;
extern void* DAT_145a67670;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcd210()
{
    const bool isSet = (DAT_145a67668 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67660, &DAT_145a67660, DAT_145a67670);
        DAT_145a67660 = 0;
    }
    DAT_145a67668 = 0;
}
}   // namespace f4m_142bcd210

// @f4 0x142bcd260
namespace f4m_142bcd260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67710;
void FUN_140b5b210(void *object);

void FUN_142bcd260() { FUN_140b5b210(&DAT_145a67710); }
}   // namespace f4m_142bcd260

// @f4 0x142bcd270
namespace f4m_142bcd270 {
extern void* DAT_145a67680;
extern uint32_t DAT_145a67688;
extern void* DAT_145a67690;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcd270()
{
    const bool isSet = (DAT_145a67688 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67680, &DAT_145a67680, DAT_145a67690);
        DAT_145a67680 = 0;
    }
    DAT_145a67688 = 0;
}
}   // namespace f4m_142bcd270

// @f4 0x142bcd2c0
namespace f4m_142bcd2c0 {
extern void* DAT_145a67620;
extern uint32_t DAT_145a67628;
extern void* DAT_145a67630;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcd2c0()
{
    const bool isSet = (DAT_145a67628 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67620, &DAT_145a67620, DAT_145a67630);
        DAT_145a67620 = 0;
    }
    DAT_145a67628 = 0;
}
}   // namespace f4m_142bcd2c0

// @f4 0x142bcd310
namespace f4m_142bcd310 {
extern void* DAT_145a67600;
extern uint32_t DAT_145a67608;
extern void* DAT_145a67610;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcd310()
{
    const bool isSet = (DAT_145a67608 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67600, &DAT_145a67600, DAT_145a67610);
        DAT_145a67600 = 0;
    }
    DAT_145a67608 = 0;
}
}   // namespace f4m_142bcd310

// @f4 0x142bcd360
namespace f4m_142bcd360 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a67890;
void FUN_140b5d230(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bcd360()
{
    if (DAT_145a67890.heap.data) {
        FUN_140b5d230(&DAT_145a67890, 0, DAT_145a67890.base.size);
        DAT_145a67890.heap.Deallocate();
        DAT_145a67890.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67890.base);
    FUN_141b11250(&DAT_145a67890.heap);
}
}   // namespace f4m_142bcd360

// @f4 0x142bcd3c0
namespace f4m_142bcd3c0 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a67868;
void FUN_140b5d210(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bcd3c0()
{
    if (DAT_145a67868.heap.data) {
        FUN_140b5d210(&DAT_145a67868, 0, DAT_145a67868.base.size);
        DAT_145a67868.heap.Deallocate();
        DAT_145a67868.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67868.base);
    FUN_141b11250(&DAT_145a67868.heap);
}
}   // namespace f4m_142bcd3c0

// @f4 0x142bcd420
namespace f4m_142bcd420 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a67838;
void FUN_140b5d220(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bcd420()
{
    if (DAT_145a67838.heap.data) {
        FUN_140b5d220(&DAT_145a67838, 0, DAT_145a67838.base.size);
        DAT_145a67838.heap.Deallocate();
        DAT_145a67838.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67838.base);
    FUN_141b11250(&DAT_145a67838.heap);
}
}   // namespace f4m_142bcd420

// @f4 0x142bcd480
namespace f4m_142bcd480 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a676b8;
void FUN_1400b2cb0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bcd480()
{
    if (DAT_145a676b8.heap.data) {
        FUN_1400b2cb0(&DAT_145a676b8, 0, DAT_145a676b8.base.size);
        DAT_145a676b8.heap.Deallocate();
        DAT_145a676b8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a676b8.base);
    FUN_141b11250(&DAT_145a676b8.heap);
}
}   // namespace f4m_142bcd480

// @f4 0x142bcd4e0
namespace f4m_142bcd4e0 {
extern BSTArrayHeapAllocator DAT_145a676a0;
extern BSTArrayBase DAT_145a676b0;
void FUN_140b5b440(void* item);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a676a0: its items (FUN_140b5b440), its block, then the base and allocator.
void FUN_142bcd4e0()
{
    char* item = static_cast<char*>(DAT_145a676a0.data);
    if (item) {
        uint32_t count = DAT_145a676b0.size;
        if (count) {
            size_t n = count;
            do {
                FUN_140b5b440(item);
                item += 0x40;
            } while (--n);
        }
        DAT_145a676a0.Deallocate();
        DAT_145a676b0.size = 0;
    }
    FUN_141b10fc0(&DAT_145a676b0);
    FUN_141b11250(&DAT_145a676a0);
}
}   // namespace f4m_142bcd4e0

// @f4 0x142bcd810
namespace f4m_142bcd810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a676d0;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bcd810()
{
    void* rbx = DAT_145a676d0;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a676d0 = 0;
    }
}
}   // namespace f4m_142bcd810

// @f4 0x142bcd870
namespace f4m_142bcd870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a67818;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bcd870()
{
    void* rbx = DAT_145a67818;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a67818 = 0;
    }
}
}   // namespace f4m_142bcd870

// @f4 0x142bcd8d0
namespace f4m_142bcd8d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a67828;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bcd8d0()
{
    void* rbx = DAT_145a67828;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a67828 = 0;
    }
}
}   // namespace f4m_142bcd8d0

// @f4 0x142bcd930
namespace f4m_142bcd930 {
// Exit-time teardown: frees the global block at DAT_145a676e0 to the game heap and clears the pointer.

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void* DAT_145a676e0;

void FUN_142bcd930()
{
	void* block = DAT_145a676e0;
	if (block) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(block, false);
		DAT_145a676e0 = 0;
	}
}
}   // namespace f4m_142bcd930

// @f4 0x142bcd990
namespace f4m_142bcd990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a67700;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bcd990()
{
    void* rbx = DAT_145a67700;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a67700 = 0;
    }
}
}   // namespace f4m_142bcd990

// @f4 0x142bcd9f0
namespace f4m_142bcd9f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a676f0;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142bcd9f0()
{
    void* rbx = DAT_145a676f0;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
        DAT_145a676f0 = 0;
    }
}
}   // namespace f4m_142bcd9f0

// @f4 0x142bcda50
namespace f4m_142bcda50 {
struct HandleObject {
    virtual ~HandleObject();
    virtual void DeleteThis();
    volatile long flagsAndReferences;
};

struct HandleEntry {
    HandleObject* object;
    uint64_t state;
};

static const int handleCount = 0x200000;
extern HandleEntry DAT_1438cd038[handleCount];

void FUN_142bcda50()
{
    int remaining = handleCount - 1;
    const HandleEntry* entry = DAT_1438cd038 + handleCount;
    do {
        HandleObject* object = (--entry)->object;
        if (object && ((static_cast<uint32_t>(_InterlockedExchangeAdd(&object->flagsAndReferences, -1)) - 1) & 0x3ff) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142bcda50

// @f4 0x142bcdab0
namespace f4m_142bcdab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcdab0()
{
}
}   // namespace f4m_142bcdab0

// @f4 0x142bcdac0
namespace f4m_142bcdac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcdac0()
{
}
}   // namespace f4m_142bcdac0

// @f4 0x142bcdad0
namespace f4m_142bcdad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bcdad0()
{
}
}   // namespace f4m_142bcdad0

// @f4 0x142bcdae0
namespace f4m_142bcdae0 {
void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

struct Array_142bcdae0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_140b79760(uint32_t first, uint32_t count); // destroys a range of elements
};

extern Array_142bcdae0 DAT_145a67bd0;

// Static destructor of the array: destroys the elements and frees the storage.
void FUN_142bcdae0()
{
    if (DAT_145a67bd0.data)
    {
        DAT_145a67bd0.FUN_140b79760(0, DAT_145a67bd0.size);
        DAT_145a67bd0.Deallocate();
        DAT_145a67bd0.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67bd0);
    FUN_141b11250(&DAT_145a67bd0);
}
}   // namespace f4m_142bcdae0

// @f4 0x142bcdb40
namespace f4m_142bcdb40 {
extern void* DAT_145a67ae0;
extern uint32_t DAT_145a67ae8;
extern void* DAT_145a67af0;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcdb40()
{
    const bool isSet = (DAT_145a67ae8 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67ae0, &DAT_145a67ae0, DAT_145a67af0);
        DAT_145a67ae0 = 0;
    }
    DAT_145a67ae8 = 0;
}
}   // namespace f4m_142bcdb40

// @f4 0x142bcdb90
namespace f4m_142bcdb90 {
extern void* DAT_145a67a80;
extern uint32_t DAT_145a67a88;
extern void* DAT_145a67a90;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcdb90()
{
    const bool isSet = (DAT_145a67a88 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67a80, &DAT_145a67a80, DAT_145a67a90);
        DAT_145a67a80 = 0;
    }
    DAT_145a67a88 = 0;
}
}   // namespace f4m_142bcdb90

// @f4 0x142bcdbe0
namespace f4m_142bcdbe0 {
struct Value_142bcdbe0;

class ObjectInterface_142bcdbe0
{
public:
    void FUN_1420b9c80(Value_142bcdbe0* value, void* data) throw();     // ObjectRelease
};

struct Value_142bcdbe0
{
    ObjectInterface_142bcdbe0* pObjectInterface;    // 0x00
    uint32_t Type;                                  // 0x08
    void* pData;                                    // 0x10
};

extern ObjectInterface_142bcdbe0* DAT_145a67a60;    // pObjectInterface
extern uint32_t DAT_145a67a68;                      // Type
extern void* DAT_145a67a70;                         // mValue

inline bool IsManagedValue(uint32_t type) { return (type >> 6) & 1; }

// Destroys the global Value.
void FUN_142bcdbe0()
{
    if (IsManagedValue(DAT_145a67a68))
    {
        DAT_145a67a60->FUN_1420b9c80((Value_142bcdbe0*)&DAT_145a67a60, DAT_145a67a70);
        DAT_145a67a60 = 0;
    }
    DAT_145a67a68 = 0;
}
}   // namespace f4m_142bcdbe0

// @f4 0x142bcdc30
namespace f4m_142bcdc30 {
// src: reasoned name — releases a globally cached block, then clears its state word.
extern void* DAT_145a67a40;
extern volatile uint32_t DAT_145a67a48;   // shared state: bit 6 says the block is live
extern void* DAT_145a67a50;

extern "C" void FUN_1420b9c80(void* block, void* slot, void* allocator);

void CleanupGlobalState()
{
  if (((static_cast<uint8_t>(DAT_145a67a48 >> 6)) & 1) != 0) {
    FUN_1420b9c80(DAT_145a67a40, &DAT_145a67a40, DAT_145a67a50);
    DAT_145a67a40 = nullptr;
    DAT_145a67a48 = 0;
  } else {
    DAT_145a67a48 = 0;
  }
}
}   // namespace f4m_142bcdc30

// @f4 0x142bcdc80
namespace f4m_142bcdc80 {
extern void* DAT_145a67aa0;
extern uint32_t DAT_145a67aa8;
extern void* DAT_145a67ab0;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcdc80()
{
    const bool isSet = (DAT_145a67aa8 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67aa0, &DAT_145a67aa0, DAT_145a67ab0);
        DAT_145a67aa0 = 0;
    }
    DAT_145a67aa8 = 0;
}
}   // namespace f4m_142bcdc80

// @f4 0x142bcdcd0
namespace f4m_142bcdcd0 {
extern void* DAT_145a67ac0;
extern uint32_t DAT_145a67ac8;
extern void* DAT_145a67ad0;

void FUN_1420b9c80(void*, void*, void*);

void FUN_142bcdcd0()
{
    const bool isSet = (DAT_145a67ac8 >> 6 & 1) != 0;
    if (isSet) {
        FUN_1420b9c80(DAT_145a67ac0, &DAT_145a67ac0, DAT_145a67ad0);
        DAT_145a67ac0 = 0;
    }
    DAT_145a67ac8 = 0;
}
}   // namespace f4m_142bcdcd0

// @f4 0x142bcdd20
namespace f4m_142bcdd20 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a67bb8;
void FUN_140b79770(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bcdd20()
{
    if (DAT_145a67bb8.heap.data) {
        FUN_140b79770(&DAT_145a67bb8, 0, DAT_145a67bb8.base.size);
        DAT_145a67bb8.heap.Deallocate();
        DAT_145a67bb8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67bb8.base);
    FUN_141b11250(&DAT_145a67bb8.heap);
}
}   // namespace f4m_142bcdd20

// @f4 0x142bcdd80
namespace f4m_142bcdd80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a67be8;
void FUN_140b79760(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bcdd80()
{
    if (DAT_145a67be8.heap.data) {
        FUN_140b79760(&DAT_145a67be8, 0, DAT_145a67be8.base.size);
        DAT_145a67be8.heap.Deallocate();
        DAT_145a67be8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67be8.base);
    FUN_141b11250(&DAT_145a67be8.heap);
}
}   // namespace f4m_142bcdd80

// @f4 0x142bcdde0
namespace f4m_142bcdde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67b80;
void FUN_140b5a940(void *object);

void FUN_142bcdde0() { FUN_140b5a940(&DAT_145a67b80); }
}   // namespace f4m_142bcdde0

// @f4 0x142bcddf0
namespace f4m_142bcddf0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);

extern "C" void* DAT_145a67b98;
extern "C" uint32_t DAT_145a67ba8;

extern "C" void FUN_142bcddf0()
{
    void* data = DAT_145a67b98;
    if (data != nullptr) {
        uint32_t size = DAT_145a67ba8;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                FUN_141b41e60(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&DAT_145a67b98)->Deallocate();
        DAT_145a67ba8 = 0;
    }
    FUN_141b10fc0(&DAT_145a67ba8);
    FUN_141b11250(&DAT_145a67b98);
}
}   // namespace f4m_142bcddf0

// @f4 0x142bcde60
namespace f4m_142bcde60 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145a67b18;
void FUN_1400b2cb0(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void FUN_142bcde60()
{
    if (DAT_145a67b18.heap.data) {
        FUN_1400b2cb0(&DAT_145a67b18, 0, DAT_145a67b18.base.size);
        DAT_145a67b18.heap.Deallocate();
        DAT_145a67b18.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67b18.base);
    FUN_141b11250(&DAT_145a67b18.heap);
}
}   // namespace f4m_142bcde60

// @f4 0x142bcdec0
namespace f4m_142bcdec0 {
extern BSTArrayHeapAllocator DAT_145a67b00;
extern BSTArrayBase DAT_145a67b10;
void FUN_140b5b440(void* item);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a67b00: its items (FUN_140b5b440), its block, then the base and allocator.
void FUN_142bcdec0()
{
    char* item = static_cast<char*>(DAT_145a67b00.data);
    if (item) {
        uint32_t count = DAT_145a67b10.size;
        if (count) {
            size_t n = count;
            do {
                FUN_140b5b440(item);
                item += 0x40;
            } while (--n);
        }
        DAT_145a67b00.Deallocate();
        DAT_145a67b10.size = 0;
    }
    FUN_141b10fc0(&DAT_145a67b10);
    FUN_141b11250(&DAT_145a67b00);
}
}   // namespace f4m_142bcdec0
