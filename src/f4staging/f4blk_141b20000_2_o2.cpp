// src/f4staging/f4blk_141b20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141b22040
namespace f4m_141b22040 {
// With the thread's context value temporarily set to 86, runs the walk with a functor that carries the value and the
// target object.

extern __declspec(thread) int32_t DAT_146a8c9c0;

struct WalkTarget141b22040;

struct WalkFunctor141b22040
{
	uint32_t* value;               // 00
	WalkTarget141b22040* target;  // 08
};

struct WalkTarget141b22040
{
	void FUN_141b23190(WalkFunctor141b22040* a_functor, uint32_t a_flags);
	void FUN_141b22040(uint32_t a_value);

	uint64_t unk00;  // 00
};

void WalkTarget141b22040::FUN_141b22040(uint32_t a_value)
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 86;
	WalkFunctor141b22040 functor;
	functor.value = &a_value;
	functor.target = this;
	FUN_141b23190(&functor, 0);
	DAT_146a8c9c0 = saved;
}
}   // namespace f4m_141b22040

// @f4 0x141b220b0
namespace f4m_141b220b0 {
extern "C" uint32_t DAT_1458d4178;
extern "C" char DAT_142c4bb83[];
extern "C" uint8_t DAT_142b57d10;

struct String_141b220b0 {
    void* unk00;                       
};

extern "C" String_141b220b0 DAT_1458d4170;

extern "C" void FUN_141b41d40(String_141b220b0* self, const char* text);
extern "C" void FUN_142936bcc(void* arg);
extern "C" void FUN_141b41ed0(String_141b220b0* dest, String_141b220b0* src);

struct Container_141b220b0 {
    uint8_t unk000[0x128];             
    BSSpinLock lock;                   
    uint8_t unk130[0x30];              
    String_141b220b0* entries;         
    uint8_t unk168[0x08];              
    uint32_t entryCount;               
};

void FUN_141b220b0(Container_141b220b0* container, uint32_t index, String_141b220b0* str)
{
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        uint32_t newGuard = guard | 1;
        const char* text = DAT_142c4bb83;
        String_141b220b0* staticStr = &DAT_1458d4170;
        DAT_1458d4178 = newGuard;
        FUN_141b41d40(staticStr, text);
        FUN_142936bcc(&DAT_142b57d10);
    }

    FUN_141b41ed0(str, &DAT_1458d4170);

    BSSpinLock* lock = &container->lock;
    lock->Lock();

    if (index < container->entryCount)
        FUN_141b41ed0(str, &container->entries[index]);

    if (lock != 0)
        lock->Unlock();
}
}   // namespace f4m_141b220b0

// @f4 0x141b22180
namespace f4m_141b22180 {
// src: PC_PDB_2019
class BSInputEnableLayer {
public:
    unsigned int uiLayerID;    // 0x0
    unsigned int uiRefCount;   // 0x4
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019
template <class T, class RefPolicy>
class BSTSmartPointer {
public:
    T* pPtr;   // 0x0
};

// The heap block of a BSTArray<T,BSTArrayHeapAllocator>: the allocator's buffer, then the element count.  src: PC_PDB_2019
template <class T>
struct BSTArrayHeap {
    T* pBuffer;                   // 0x0
    unsigned __int64 uiReserved;  // 0x8 capacity and its padding
    unsigned int iSize;           // 0x10
};

// The thread's work marker.  src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;

// BSTSmartPointerIntrusiveRefCount<BSInputEnableLayer>::Release  // src: PC_PDB_2019
void FUN_1400b3fa0(BSInputEnableLayer* apLayer);

// Drops the wrappers that hold the last reference to a layer.  src: PC_PDB_2019
class LayerSearch {
public:
    explicit LayerSearch(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>* apNewLayer)
        : pNewLayer(apNewLayer) {}

    void operator()(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arLayer) const;

    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>* pNewLayer;   // 0x0
};

// BSTArray<BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach
// src: PC_PDB_2019
void FUN_141b22df0(BSTArrayHeap<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> >* apWrappers,
                   LayerSearch const* apSearch);

// src: PC_PDB_2019 (384 bytes; the three BSTEventSource bases and the cached flags lead up to the layer lock)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019
    class IDebugNameFunctor {
    public:
        virtual void operator()(BSFixedString* apDebugName) const = 0;
    };

    // src: PC_PDB_2019
    struct EnableLayer {
        unsigned int uiInputUserEvents;
        unsigned int uiOtherInputEvents;
    };

private:
    bool AllocateNewLayerImpl(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpNewLayer,
                              IDebugNameFunctor const& arDebugNameFunctor);

    char cEventSources[0x128];       // 0x000 event sources and cached input flags
    BSSpinLock kLayerLock;           // 0x128
    BSTArrayHeap<EnableLayer> kLayers;                      // 0x130
    BSTArrayHeap<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> > kLayerWrappers;  // 0x148
    BSTArrayHeap<BSFixedString> kDebugNames;                // 0x160
    bool IsCurrentlyInSaveLoad;      // 0x178
};

// Saves the thread's work marker on construction; the function restores it when done.  src: reasoned
struct Marker {
    int iSavedValue;
    Marker()
        : iSavedValue(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = 0x56;
    }
};

// Holds the layer lock for the length of the call.  src: reasoned
struct LockHolder {
    BSSpinLock* pLock;
    explicit LockHolder(BSSpinLock* apLock)
        : pLock(apLock) {}
};

// src: PC_PDB_2019 0x141b22180
bool BSInputEnableManager::AllocateNewLayerImpl(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpNewLayer,
                                                IDebugNameFunctor const& arDebugNameFunctor)
{
    Marker marker;

    BSInputEnableLayer* pOldLayer = arpNewLayer.pPtr;
    if (pOldLayer != nullptr)
    {
        arpNewLayer.pPtr = nullptr;
        FUN_1400b3fa0(pOldLayer);
    }

    LockHolder holder(&kLayerLock);
    holder.pLock->Lock();

    if (!IsCurrentlyInSaveLoad)
    {
        LayerSearch search(&arpNewLayer);
        FUN_141b22df0(&kLayerWrappers, &search);
    }

    const bool bAllocated = arpNewLayer.pPtr != nullptr;
    if (bAllocated)
    {
        memset(&kLayers.pBuffer[arpNewLayer.pPtr->uiLayerID], 0xFF, sizeof(EnableLayer));

        if (arpNewLayer.pPtr->uiLayerID < kDebugNames.iSize)
            arDebugNameFunctor.operator()(&kDebugNames.pBuffer[arpNewLayer.pPtr->uiLayerID]);
    }

    if (holder.pLock != nullptr)
        holder.pLock->Unlock();
    DAT_146a8c9c0 = marker.iSavedValue;
    return bAllocated;
}
}   // namespace f4m_141b22180

// @f4 0x141b222a0
namespace f4m_141b222a0 {
// Recomputes the combined mask pair: starts from all bits set and ANDs in the mask pair of every entry whose object
// has a count above one.

struct MaskPair
{
	uint32_t low;   // 00
	uint32_t high;  // 04

	void operator&=(const MaskPair& a_other)
	{
		low &= a_other.low;
		high &= a_other.high;
	}
};

struct MaskEntry
{
	uint32_t unk00;  // 00
	uint32_t count;  // 04
};

struct MaskSet
{
	void FUN_141b222a0();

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
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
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
	MaskPair combined;      // 118
	uint64_t unk120;        // 120
	uint64_t unk128;        // 128
	MaskPair* masks;        // 130
	uint64_t unk138;        // 138
	uint32_t entryCount;    // 140
	uint32_t unk144;        // 144
	MaskEntry** entries;    // 148
};

void MaskSet::FUN_141b222a0()
{
	combined.low = 0xFFFFFFFF;
	combined.high = 0xFFFFFFFF;
	for (uint32_t i = 0; i < entryCount; ++i) {
		if (entries[i]->count > 1) {
			combined &= masks[i];
		}
	}
}
}   // namespace f4m_141b222a0

// @f4 0x141b22310
namespace f4m_141b22310 {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int FUN_140466520(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = FUN_140466520(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct Pair_141b22310 {
    unsigned first;
    unsigned second;
};

bool FUN_141b22310(const Pair_141b22310* pair, BinaryOutput* stream) {
    {
        unsigned first = pair->first;
        if (stream->put(first)) goto failed;
    }
    {
        unsigned second = pair->second;
        if (stream->put(second)) goto failed;
    }
    return true;
failed:
    return false;
}
}   // namespace f4m_141b22310

// @f4 0x141b223f0
namespace f4m_141b223f0 {
class DispatchInterface141b223f0_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
class DispatchInterface141b223f0_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint8_t FUN_141b223f0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b223f0_20*>(arg2)->Invoke(4, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(static_cast<uint32_t>(callResult1) != 0)) {
        const uint32_t value3 = outputValue1;
        *reinterpret_cast<uint32_t*>(arg1) = value3;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface141b223f0_3d*>(arg2)->Invoke(4, reinterpret_cast<uintptr_t>(&outputValue1));
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint32_t value7 = outputValue1;
            *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value7;
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_141b223f0

// @f4 0x141b22460
namespace f4m_141b22460 {
extern void* DAT_1458d0780;

void FUN_141b21d70(void* table, unsigned int id);

struct Entry_141b22460 {
    unsigned int id;          // 00
    volatile long refCount;   // 04
};

// src: reasoned; drops a reference and tells the global table (FUN_141b21d70) when only its own reference remains. Name unknown.
long FUN_141b22460(Entry_141b22460* entry)
{
    long count = _InterlockedDecrement(&entry->refCount);
    if (count == 1) {
        FUN_141b21d70(DAT_1458d0780, entry->id);
    }
    return count;
}
}   // namespace f4m_141b22460

// @f4 0x141b224b0
namespace f4m_141b224b0 {
extern "C" {

// Lazily initialised global fixed string and its initialisation guard.
extern unsigned char DAT_1458d4170[8];
extern unsigned int DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;

void FUN_141b41d40(void* str, const char* text);   // BSFixedString::BSFixedString(const char*)
void FUN_141b41e70(void* str, const char* text);   // BSFixedString::operator=(const char*)
void FUN_141b41ed0(void* dst, const void* str);    // BSFixedString::operator=(const BSFixedString&)
void FUN_142936bcc(void* cleanup);

struct Inner {
    const char* text;
};

struct Holder {
    Inner* inner;
};

void FUN_141b224b0(Holder* self, void* out) {
    const char* text = self->inner->text;
    if (text) {
        FUN_141b41e70(out, text);
        return;
    }
    unsigned int flags = DAT_1458d4178;
    if (!(flags & 1)) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(&DAT_142b57d10);
    }
    FUN_141b41ed0(out, &DAT_1458d4170);
}

} // extern "C"
}   // namespace f4m_141b224b0

// @f4 0x141b22530
namespace f4m_141b22530 {
struct Ref { char pad000[0x04]; long m_refCount; };
struct Holder { Ref* m_p0; };
struct Self { Holder* m_p0; };
extern "C" void FUN_1400b3fa0(Ref* aOld, Holder* aHolder);

bool FUN_141b22530(Self* self, Ref** a2)
{
    Ref* n = *a2;
    if ((unsigned long)n->m_refCount <= 1)
    {
        Holder* h = self->m_p0;
        Ref* old = h->m_p0;
        if (n != old)
        {
            Ref* p = *a2;
            if (p != NULL)
                _InterlockedIncrement(&p->m_refCount);
            h->m_p0 = p;
            FUN_1400b3fa0(old, h);
        }
    }
    return self->m_p0->m_p0 == NULL;
}
}   // namespace f4m_141b22530

// @f4 0x141b225a0
namespace f4m_141b225a0 {
struct Object_141b225a0;
struct Object2_141b225a0;
struct Object3_141b225a0;
struct Object4_141b225a0;
struct Object5_141b225a0;
struct Object6_141b225a0;

struct Object_141b225a0
{
    Object2_141b225a0* m0; 
    Object3_141b225a0* m8; 
    Object5_141b225a0* m10; 
};

struct Object2_141b225a0
{
    unsigned int m0; 
};

struct Object3_141b225a0
{
    uint8_t pad0[0x148];
    void* m148; 
    uint8_t pad150[0x8];
    unsigned int m158; 
};

struct Object4_141b225a0
{
    Object6_141b225a0* m0; 
};

struct Object5_141b225a0
{
    void* m0; 
};

struct Object6_141b225a0
{
    uint8_t pad0[0x4];
    unsigned int m4; 
};


void* FUN_1400b3fa0(void*, void*, Object4_141b225a0*);

bool FUN_141b225a0(Object_141b225a0* apArg1)
{
    if (apArg1->m0->m0 < apArg1->m8->m158)
    {
        Object4_141b225a0* sub = (Object4_141b225a0*)((uint8_t*)apArg1->m8->m148 + ((unsigned __int64)(unsigned int)apArg1->m0->m0) * 8);
        bool value11 = (sub->m0->m4 <= 1);
        if ((void*)sub->m0 != (void*)apArg1->m10->m0)
        {
            bool value6 = (sub->m0->m4 <= 1);
            void* value7 = sub->m0;
            Object5_141b225a0* value8 = apArg1->m10;
            void* value9 = apArg1->m10->m0;
            if (sub->m0 != 0)
            {
                void* value2 = sub->m0;
                void* value3 = apArg1->m10;
                void* value4 = apArg1->m10->m0;
                bool value5 = (sub->m0->m4 <= 1);
                _InterlockedIncrement((long*)&sub->m0->m4);
                value6 = value5;
                value7 = value2;
                value8 = (Object5_141b225a0*)value3;
                value9 = value4;
            }
            value8->m0 = value7;
            FUN_1400b3fa0(value9, value8, sub);
            value11 = value6;
        }
        return value11;
    }
    return false;
}
}   // namespace f4m_141b225a0

// @f4 0x141b227a0
namespace f4m_141b227a0 {
extern "C" void* FUN_140158810();
extern "C" void FUN_141b41ed0(void* a, void* b);

struct Cls_141b227a0 {
    uint8_t* unk00;
    uint32_t* unk08;
    uint8_t* unk10;
};

extern "C" uint8_t FUN_141b227a0(Cls_141b227a0* self)
{
    uint8_t* p10 = self->unk10;
    uint32_t* p08 = self->unk08;
    uint32_t eax = *reinterpret_cast<uint32_t*>(p10 + 0x140);
    *self->unk00 = (*p08 < eax) ? 1 : 0;
    if (*self->unk00 != 0) {
        uint32_t edx = *self->unk08;
        uint8_t* rax = self->unk10;
        uint64_t* rcx = *reinterpret_cast<uint64_t**>(rax + 0x130);
        rcx[edx] = 0xffffffffffffffffULL;
        uint32_t* rax2 = self->unk08;
        uint8_t* rdx2 = self->unk10;
        uint32_t ecx = *rax2;
        if (ecx < *reinterpret_cast<uint32_t*>(rdx2 + 0x170)) {
            uint8_t* rax3 = *reinterpret_cast<uint8_t**>(rdx2 + 0x160);
            uint64_t* rbx = reinterpret_cast<uint64_t*>(rax3 + static_cast<uint64_t>(ecx) * 8);
            void* r = FUN_140158810();
            FUN_141b41ed0(rbx, r);
        }
    }
    return *self->unk00;
}
}   // namespace f4m_141b227a0

// @f4 0x141b22960
namespace f4m_141b22960 {
extern void* DAT_142e0b660[];

// Reasoned: BSInputEnableManager::DebugNameFunctor<lambda> object: vtable plus the captured name.
struct FUN_141b22960_Functor
{
    void** vtable;  // 0x00
    void*  capture; // 0x08
};

void FUN_141b22180(void* a, void* b, FUN_141b22960_Functor* functor);

// Reasoned: forwards with a debug-name functor that captures the third argument.
void FUN_141b22960(void* a, void* b, void* name)
{
    FUN_141b22960_Functor functor;
    functor.vtable = DAT_142e0b660;
    functor.capture = name;
    FUN_141b22180(a, b, &functor);
}
}   // namespace f4m_141b22960

// @f4 0x141b22a20
namespace f4m_141b22a20 {
extern "C" void FUN_141b41ca0(void* self);
extern "C" bool FUN_141b27770(uint32_t bit, void* str);
extern "C" void* FUN_140036a00(void* self);
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_141b41e60(void* self);

struct BSFixedString_141b22a20 {
    void* data;
};

extern "C" void FUN_141b22a20(uint32_t mask, uint8_t wantSet, void* unused, void* container)
{
    uint8_t bit = 0;
    do {
        uint32_t flag = 1U << bit;
        bool match;
        if (wantSet != 0) {
            match = (mask & flag) != 0;
        } else {
            match = (mask & flag) == 0;
        }
        if (match) {
            BSFixedString_141b22a20 str;
            FUN_141b41ca0(&str);
            if (FUN_141b27770(flag, &str)) {
                void* obj = FUN_140036a00(container);
                if (obj != nullptr) {
                    FUN_141b41d70(obj, &str);
                }
            }
            FUN_141b41e60(&str);
        }
        ++bit;
    } while (bit < 0x20);
}
}   // namespace f4m_141b22a20

// @f4 0x141b22c10
namespace f4m_141b22c10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b22c10(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b22c10

// @f4 0x141b22c60
namespace f4m_141b22c60 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141b22c60(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b22c60

// @f4 0x141b22cb0
namespace f4m_141b22cb0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b22cb0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b22cb0

// @f4 0x141b22d00
namespace f4m_141b22d00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141b22d00(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b22d00

// @f4 0x141b22d50
namespace f4m_141b22d50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b22d50(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b22d50

// @f4 0x141b22da0
namespace f4m_141b22da0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141b22da0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b22da0

// @f4 0x141b22f50
namespace f4m_141b22f50 {
struct PointerArray
{
    void** entries;
    uint8_t unk08[8];
    uint32_t count;

    bool FUN_141b22f50(void* const& value) const;
};

// Returns whether the array holds the given pointer.
bool PointerArray::FUN_141b22f50(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            if (*reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(entries) + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace f4m_141b22f50

// @f4 0x141b22fb0
namespace f4m_141b22fb0 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInputEnableLayerDestroyedEventPtrArray& array, BSTEventSinkInputEnableLayerDestroyedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInputEnableLayerDestroyedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b22fb0
