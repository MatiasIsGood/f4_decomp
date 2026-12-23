// src/f4staging/f4blk_140d40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140d4b000
namespace f4m_140d4b000 {
extern "C" __declspec(dllimport) int __stdcall CopyFileA(const char*, const char*, int);

// src: PC_PDB_2019 0x140d4b000
int BSCopyFile(const char* apExistingFileNameC, const char* apNewFileNameC, int abFailIfExists)
{
    return CopyFileA(apExistingFileNameC, apNewFileNameC, abFailIfExists);
}
}   // namespace f4m_140d4b000

// @f4 0x140d4b010
namespace f4m_140d4b010 {
struct HWND__;
extern "C" __declspec(dllimport) HWND__* __stdcall FindWindowA(const char*, const char*);

// src: PC_PDB_2019 0x140d4b010
HWND__* BSFindWindow(const char* apClassNameC, const char* apWindowNameC)
{
    return FindWindowA(apClassNameC, apWindowNameC);
}
}   // namespace f4m_140d4b010

// @f4 0x140d4b020
namespace f4m_140d4b020 {
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char*);

// src: reasoned from GetDriveTypeA and PC_PDB_2019 BSGetDriveType
unsigned int BSGetDriveTypeA(const char* apRootPathNameC)
{
    return GetDriveTypeA(apRootPathNameC);
}
}   // namespace f4m_140d4b020

// @f4 0x140d4b030
namespace f4m_140d4b030 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLogicalDriveStringsA(unsigned long, char*);

// src: PC_PDB_2019 0x140d4b030
unsigned long BSGetLogicalDriveStrings(unsigned long auiBufferLength, char* apBuffer)
{
    return GetLogicalDriveStringsA(auiBufferLength, apBuffer);
}
}   // namespace f4m_140d4b030

// @f4 0x140d4b040
namespace f4m_140d4b040 {
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent(void);

// Returns whether a debugger is attached.
bool BSIsDebuggerPresent()
{
    return IsDebuggerPresent() == 1;
}
}   // namespace f4m_140d4b040

// @f4 0x140d4b070
namespace f4m_140d4b070 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140d4b070(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140d4b070

// @f4 0x140d4b0e0
namespace f4m_140d4b0e0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140d4b0e0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140d4b0e0

// @f4 0x140d4b150
namespace f4m_140d4b150 {
extern "C" {
    void __fastcall FUN_141b42770(void* dst, const void* src); // BSFixedStringCS copy ctor
    void __fastcall FUN_141b427e0(void* s); // BSFixedStringCS dtor
    void* __fastcall FUN_140ad6b20(void* mem, void* arg); // EventSource<HUDSubtitleDisplayEvent> ctor
    void __fastcall FUN_140d51240(void* src, const void* ev); // Notify

    extern void* DAT_145a66968;
    extern uint8_t* DAT_1458cec18;
    extern uint8_t DAT_145a669e0[];
}

struct BSFixedStringCS {
    const char* data;
    inline BSFixedStringCS(const BSFixedStringCS& o) { FUN_141b42770(this, &o); }
    inline ~BSFixedStringCS() { FUN_141b427e0(this); }
};

struct SubtitleData {
    BSFixedStringCS s1;
    BSFixedStringCS s2;
};

struct OptionalSubtitle {
    uint8_t buf[sizeof(SubtitleData)];
    bool bSet;
    uint8_t unk[7];

    inline SubtitleData* ptr() { return reinterpret_cast<SubtitleData*>(buf); }
    inline ~OptionalSubtitle() {
        if (bSet) {
            ptr()->~SubtitleData();
        }
    }
};

struct SubtitleSource_140d4b150 {
    uint64_t unk0;
    SubtitleData m_08;
    uint8_t m_18;
    uint8_t unk1[7];
    BSSpinLock m_20;

    inline void* GetEventSource() {
        if (!DAT_145a66968) {
            DAT_145a66968 = FUN_140ad6b20(DAT_145a669e0, DAT_1458cec18 + 0x10);
        }
        return DAT_145a66968;
    }

    void BroadcastEvent();
};

// src: PC_PDB_2019 0x140d4b150
void SubtitleSource_140d4b150::BroadcastEvent() {
    BSAutoLock<BSSpinLock> guard(m_20);
    if (m_18) {
        OptionalSubtitle ev;
        ev.bSet = false;
        new (ev.ptr()) SubtitleData(m_08);
        ev.bSet = true;
        void* src = GetEventSource();
        FUN_140d51240(static_cast<uint8_t*>(src) + 0x10, &ev);
    } else {
        OptionalSubtitle ev;
        ev.bSet = false;
        void* src = GetEventSource();
        FUN_140d51240(static_cast<uint8_t*>(src) + 0x10, &ev);
    }
}
}   // namespace f4m_140d4b150

// @f4 0x140d4b2c0
namespace f4m_140d4b2c0 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b2c0

// @f4 0x140d4b2f0
namespace f4m_140d4b2f0 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMainStatus_StageEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b2f0

// @f4 0x140d4b320
namespace f4m_140d4b320 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b320

// @f4 0x140d4b350
namespace f4m_140d4b350 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOtherEventEnabledEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b350

// @f4 0x140d4b380
namespace f4m_140d4b380 {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkUserEventEnabledEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b380

// @f4 0x140d4b3b0
namespace f4m_140d4b3b0 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b3b0

// @f4 0x140d4b3e0
namespace f4m_140d4b3e0 {
struct BSFixedString_FUN_141b41e60
{
	~BSFixedString_FUN_141b41e60() throw();
	const char* data;
};

struct Pair_140d4b3e0
{
	BSFixedString_FUN_141b41e60 first;      // 0x00
	BSFixedString_FUN_141b41e60 second;     // 0x08
	char pad[0x10];
};

// Heap block or inline storage for 8 elements (bit 31 of the capacity word = inline).
struct SmallAllocator_140d4b3e0
{
	void* GetData() { return (capacity >> 31) ? (void*)&storage : storage.heap; }

	uint32_t capacity;                      // 0x00
	uint32_t pad04;
	union {
		void* heap;                         // 0x08
		char local[0x100];
	} storage;
};

void FUN_141b11be0(SmallAllocator_140d4b3e0* self) throw();

template <class T>
struct SmallArray_140d4b3e0 : public SmallAllocator_140d4b3e0, public BSTArrayBase
{
	T* data() { return (T*)GetData(); }
	void FUN_140d4b3e0(bool freeStorage);
};

template <class T>
void SmallArray_140d4b3e0<T>::FUN_140d4b3e0(bool freeStorage)
{
	if (data())
	{
		uint32_t count = size;
		T* items = data();
		for (uint32_t i = 0; i < count; ++i)
			items[i].~T();
		if (freeStorage)
			FUN_141b11be0(this);
		size = 0;
	}
}

template struct SmallArray_140d4b3e0<Pair_140d4b3e0>;
}   // namespace f4m_140d4b3e0

// @f4 0x140d4b500
namespace f4m_140d4b500 {
extern "C" void FUN_141b427e0(void* member);

struct _140d4b500_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x18];
    ~_140d4b500_Elem() { FUN_141b427e0(member); }
};

struct _ElementArray_140d4b500 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_140d4b500_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_140d4b500_Elem();
            ++p;
        }
    }

    void ClearElements_140d4b500(bool dealloc);
};

// Destroys all array elements via FUN_141b427e0 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_140d4b500::ClearElements_140d4b500(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_140d4b500_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b500

// @f4 0x140d4b570
namespace f4m_140d4b570 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_Manager_TransientRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b570

// @f4 0x140d4b5a0
namespace f4m_140d4b5a0 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b5a0

// @f4 0x140d4b5d0
namespace f4m_140d4b5d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140d4b5d0(bool enable);
};

void NiCamera::FUN_140d4b5d0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140d4b5d0

// @f4 0x140d4b600
namespace f4m_140d4b600 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);
extern void FUN_141b111f0(uint64_t);
extern uint32_t FUN_141b22460(uint64_t);

void FUN_140d4b600(int64_t *argument1,char argument2)
{
  int64_t value1;
  int value2;
  int64_t *value3;
  uint64_t value4;

  value3 = (int64_t *)*argument1;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value4 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value3;
        if ((value1 != 0) && (value2 = FUN_141b22460((uint64_t)(value1)), value2 == 0)) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
          }
          FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
        }
        value3 = value3 + 1;
        value4 = value4 - 1;
      } while (value4 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140d4b600

// @f4 0x140d4b6b0
namespace f4m_140d4b6b0 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
}

struct _Elem_140d4b6b0 {
    uint8_t raw[0x8];
    ~_Elem_140d4b6b0() { FUN_141b41e60(this); }
};

struct _SmallArr_140d4b6b0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x100];
    };
    uint32_t size;

    _Elem_140d4b6b0* Data() {
        return local ? (_Elem_140d4b6b0*)inlineBuf : (_Elem_140d4b6b0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140d4b6b0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140d4b6b0();
            ++p;
        }
    }

    void ClearElements_140d4b6b0(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140d4b6b0::ClearElements_140d4b6b0(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140d4b6b0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b6b0

// @f4 0x140d4b740
namespace f4m_140d4b740 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct SmallArray_140d4b740
{
    uint32_t flags;                 // 0x00: bit 31 = elements are stored inline
    uint32_t pad04;
    BSFixedString_FUN_141b41e60* storage;   // 0x08: pointer, or the inline elements
    char pad10[0x48 - 0x10];
    uint32_t size;                  // 0x48

    void FUN_141b11be0() throw();
    void FUN_140d4b740(bool freeMemory) throw();
};

void SmallArray_140d4b740::FUN_140d4b740(bool freeMemory) throw()
{
    uint32_t local = flags >> 31;
    BSFixedString_FUN_141b41e60* first = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        BSFixedString_FUN_141b41e60* it = local ? (BSFixedString_FUN_141b41e60*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].~BSFixedString_FUN_141b41e60();
        if (freeMemory)
            FUN_141b11be0();
        size = 0;
    }
}
}   // namespace f4m_140d4b740

// @f4 0x140d4b7c0
namespace f4m_140d4b7c0 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_140d4b7c0(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = *argument1 + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        FUN_141b41e60((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140d4b7c0

// @f4 0x140d4b840
namespace f4m_140d4b840 {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSInputEnableManager_EnableLayerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d4b840

// @f4 0x140d4b870
namespace f4m_140d4b870 {
// src: reasoned name — releases the embedded block and frees the tracked node list.
// Stand-in for a node of the linked list owned by the block.
struct DisposeNode {
    char reserved[0x40];
    DisposeNode* next;   // +0x40
};

// Stand-in for the block embedded in the owner at offset +8.
struct DisposeBlock {
    uint32_t count;          // +0
    uint32_t reserved04;
    void* recycler;          // +8, in/out pointer consumed by the release helper
    DisposeNode* head;       // +0x10, head of the node list
};

struct DisposeOwner {
    uint32_t reserved0;
    DisposeBlock block;      // +8
};

void FUN_14001c7c0(void* context, void** inOut, void* state, bool flag);
void FUN_141b137e0(void* context, void* node);

void ReleaseDisposeBlock(DisposeOwner* owner, bool flag)
{
    DisposeBlock* block = &owner->block;
    uint32_t state;
    FUN_14001c7c0(block, &block->recycler, &state, flag);
    if (flag) {
        DisposeNode* node = block->head;
        while (node) {
            DisposeNode* old = node;
            node = node->next;
            FUN_141b137e0(block, old);
        }
    }
    block->count = 0;
}
}   // namespace f4m_140d4b870

// @f4 0x140d4b8e0
namespace f4m_140d4b8e0 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140d4b8e0(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_140d4b8e0

// @f4 0x140d4b960
namespace f4m_140d4b960 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void FUN_141b138c0(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        FUN_141b138c0(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void FUN_140d4b960(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            FUN_141b138c0(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_140d4b960

// @f4 0x140d4bab0
namespace f4m_140d4bab0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_140d4bab0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140d4bab0

// @f4 0x140d4bc00
namespace f4m_140d4bc00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x120];
    uint8_t m120;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object3* m8;
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
    uint8_t pad48[0x20];
    uint32_t m68;
};

void FUN_14001c7c0(Object2*, void*, void*, int);
void FUN_141b41e60(Object3*);

void FUN_140d4bc00(Object* apArg1)
{
    void* allocatorUD;
    Object2* tree = (Object2*)((uint8_t*)apArg1 + 0x120);
    Object3* root = tree->m8;
    if (root != 0)
    {
        uint32_t count = root->m68;
        if (count != 0)
        {
            void** child = (void**)((uint8_t*)root + 0x40);
            Object3* key = root;
            do
            {
                FUN_14001c7c0(tree, child, &allocatorUD, 0);
                FUN_141b41e60(key);
                key = (Object3*)((uint8_t*)key + 0x10);
                child = (void**)((uint8_t*)child + 8);
                --count;
            } while (count != 0);
            FUN_14001c7c0(tree, child, &allocatorUD, 0);
        }
        root->m40 = tree->m10;
        root->m68 = 0;
        tree->m10 = root;
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
    else
    {
        (&tree->m8)[0] = 0;
        tree->m0 = 0;
    }
}
}   // namespace f4m_140d4bc00

// @f4 0x140d4bcd0
namespace f4m_140d4bcd0 {
// FUN_140d4bcd0: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_140d4bcd0(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_140d4bcd0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140d4bcd0

// @f4 0x140d4bd60
namespace f4m_140d4bd60 {
struct Page_140d4bd60 {
    uint32_t items[32];
    Page_140d4bd60* next;
};

struct ChunkQueue_140d4bd60 {
    uint64_t unk00;
    Page_140d4bd60* head;
    Page_140d4bd60** tailNext;
    Page_140d4bd60* tail;
    Page_140d4bd60* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void FUN_141b138c0(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_140d4bd60(ChunkQueue_140d4bd60* q, bool freePages)
{
    q->curItem += 1;
    Page_140d4bd60* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page_140d4bd60* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_140d4bd60

// @f4 0x140d4be80
namespace f4m_140d4be80 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_145be8060;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b4ed30(void*);

void FUN_140d4be80()
{
    void* value = DAT_145be8060;
    if (value != 0) {
        FUN_141b4ed30(value);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
    }
}
}   // namespace f4m_140d4be80

// @f4 0x140d4bfb0
namespace f4m_140d4bfb0 {
// src: PC_PDB_2019 0x140d4bfb0
// BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create: builds the range-formations singleton in its
// static buffer (a lock and two empty handle-keyed maps) and records it as the instance.

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    volatile int iWriterThread;
    volatile int iLockCount;
};

template <class K, class V>
class BSTHashMap
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    explicit BSTHashMap(const uint32_t* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t pad20;
    Entry* pEntries;

};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static T* Create();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM
{
    static T* pSingleton;
};

extern const uint32_t DAT_14378f314;  // deadbeef sentinel
extern const uint32_t DAT_14378f318;  // deadbeef sentinel

struct RangeFollowerInfo;
struct RangeLeaderInfo;

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    uint32_t pad00;
    BSReadWriteLock MapsLock;
    BSTHashMap<uint32_t, RangeFollowerInfo*> FollowerInfoMap;
    BSTHashMap<uint32_t, RangeLeaderInfo*> LeaderInfoMap;

    BGSRangeFormationsSingleton() : FollowerInfoMap(&DAT_14378f314), LeaderInfoMap(&DAT_14378f318) {}
};

extern char DAT_145aa52d0[sizeof(BGSRangeFormationsSingleton)];  // cBuffer
extern BGSRangeFormationsSingleton* DAT_1458ceb20;  // pinstanceS

template <>
BGSRangeFormationsSingleton* BSTSingletonSDMOpStaticBuffer<BGSRangeFormationsSingleton>::Create()
{
    BGSRangeFormationsSingleton* pSingleton = (BGSRangeFormationsSingleton*)DAT_145aa52d0;
    DAT_1458ceb20 = pSingleton;
    new (pSingleton) BGSRangeFormationsSingleton;
    return pSingleton;
}
}   // namespace f4m_140d4bfb0
