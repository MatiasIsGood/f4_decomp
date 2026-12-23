// src/f4staging/f4blk_140160000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <new>

// @f4 0x140163020
namespace f4m_140163020 {
extern unsigned char DAT_1458d42d0[];
extern void* DAT_1458d42c0;
void* FUN_1401636d0(void*, void*);

void FUN_140163020(void* apArg1)
{
    if (DAT_1458d42c0 == 0)
    {
        DAT_1458d42c0 = FUN_1401636d0(DAT_1458d42d0, apArg1);
    }
}
}   // namespace f4m_140163020

// @f4 0x140163050
namespace f4m_140163050 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTEventSink<TESHarvestEvent::ItemHarvested>*>: tells whether two items are the same.
struct BSTEventSinkTESHarvestEvent_ItemHarvestedEqualFunctor {
    bool operator()(const BSTEventSinkTESHarvestEvent_ItemHarvested* a, const BSTEventSinkTESHarvestEvent_ItemHarvested* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140163050(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& array, BSTEventSinkTESHarvestEvent_ItemHarvested*& key, BSTEventSinkTESHarvestEvent_ItemHarvestedEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140163050

// @f4 0x1401630b0
namespace f4m_1401630b0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1401630b0(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& array, BSTEventSinkTESHarvestEvent_ItemHarvested*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401630b0

// @f4 0x140163110
namespace f4m_140163110 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent>*, BSTEventSink<PickRefStateChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefStateChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefStateChangedEvent* a, const BSTEventSinkPickRefStateChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140163110(BSTEventSinkPickRefStateChangedEventPtrArray& array, BSTEventSinkPickRefStateChangedEvent*& key, BSTEventSinkPickRefStateChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefStateChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140163110

// @f4 0x140163170
namespace f4m_140163170 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140163170(BSTEventSinkPickRefStateChangedEventPtrArray& array, BSTEventSinkPickRefStateChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefStateChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140163170

// @f4 0x1401631d0
namespace f4m_1401631d0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_1458d42c0;
extern Owner* DAT_1458cec18;
extern Pool DAT_1458d42d0;
Owner* FUN_1401636d0(Pool* pool, Part* part);
void FUN_140164320(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_1401631d0(Item* item)
{
    if (!DAT_1458d42c0)
        DAT_1458d42c0 = FUN_1401636d0(&DAT_1458d42d0, &DAT_1458cec18->part);
    FUN_140164320(&DAT_1458d42c0->part, item);
}
}   // namespace f4m_1401631d0

// @f4 0x140163220
namespace f4m_140163220 {
class NiNode;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();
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
    virtual void* Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D(bool a_flag);
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    NiAVObject* GetAt(uint32_t a_index) const { return data[a_index]; }
    uint16_t GetSize() const { return size; }

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiTObjectArray children;
};

int FUN_140163220(NiAVObject* a_object, void* a_arg)
{
    int result = 0;
    if (a_object) {
        if (a_object->Unk14()) {
            a_object->Unk2D(true);
        }
        NiNode* node = a_object->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = FUN_140163220(node->children.GetAt(i), a_arg);
            }
        }
    }
    return result;
}
}   // namespace f4m_140163220

// @f4 0x1401632f0
namespace f4m_1401632f0 {
struct Obj;

struct NiPointer {
    Obj* ptr;
    operator Obj*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node* v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void* v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45(void* arg);
};

int FUN_1401632f0(Obj* obj, void* arg)
{
    int result = 0;
    if (obj) {
        if (obj->v20()) {
            obj->v45(nullptr);
        }
        Node* node = obj->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = FUN_1401632f0(node->children.data[i], arg);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401632f0

// @f4 0x1401633c0
namespace f4m_1401633c0 {
class NiNode;
class BSShaderProperty;
class BSGeometry;
class BSTriShape;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject
{
public:
    char pad008[0x130 - 0x8];
    BSShaderProperty* pShaderProperty;   // +0x130
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

class BSShaderProperty
{
public:
    char pad00[0x2a];
    unsigned char ucAlphaTestRef;
};

extern uint32_t DAT_1436d7af0;   // alpha-test reference used when the flora flag is clear
extern uint32_t DAT_1436d7ad8;   // alpha-test reference used when it is set

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

namespace
{
    // Swaps each geometry's alpha-test reference between the two flora values.
    struct FloraAlphaTestSetter
    {
        bool bEnable;
        BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSShaderProperty* pProperty = apGeometry->pShaderProperty;
            if (pProperty)
            {
                unsigned int uiRef = pProperty->ucAlphaTestRef;
                if (bEnable)
                {
                    if (uiRef == DAT_1436d7af0)
                        pProperty->ucAlphaTestRef = (unsigned char)DAT_1436d7ad8;
                }
                else if (uiRef == DAT_1436d7ad8)
                    pProperty->ucAlphaTestRef = (unsigned char)DAT_1436d7af0;
            }
            return BSVisit::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x1401633c0
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<FloraAlphaTestSetter>(NiAVObject*, FloraAlphaTestSetter&);
}   // namespace f4m_1401633c0

// @f4 0x1401634c0
namespace f4m_1401634c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401634c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401634c0

// @f4 0x1401634e0
namespace f4m_1401634e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401634e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401634e0

// @f4 0x140163540
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140163540 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_140163540(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140163540
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401635b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1401635b0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_1401635b0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1401635b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401637d0
namespace f4m_1401637d0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401637d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::FUN_1401637d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401637d0

// @f4 0x140163810
namespace f4m_140163810 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140163810();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPickRefStateChangedEventPtrArray::FUN_140163810()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140163810

// @f4 0x140163890
namespace f4m_140163890 {
struct TESHarvestEvent_ItemHarvestedSink;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct TESHarvestEvent_ItemHarvestedSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<TESHarvestEvent::ItemHarvested>
struct TESHarvestEvent_ItemHarvestedSource {
    BSSpinLock lock;
    TESHarvestEvent_ItemHarvestedSinkPtrArray sinks;
    TESHarvestEvent_ItemHarvestedSinkPtrArray pendingRegisters;
    TESHarvestEvent_ItemHarvestedSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_140163890();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESHarvestEvent_ItemHarvestedSource::FUN_140163890()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140163890

// @f4 0x140163930
namespace f4m_140163930 {
struct PickRefStateChangedEventSink;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct PickRefStateChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<PickRefStateChangedEvent>
struct PickRefStateChangedEventSource {
    BSSpinLock lock;
    PickRefStateChangedEventSinkPtrArray sinks;
    PickRefStateChangedEventSinkPtrArray pendingRegisters;
    PickRefStateChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_140163930();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void PickRefStateChangedEventSource::FUN_140163930()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140163930

// @f4 0x140163a20
namespace f4m_140163a20 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_1458d42c0;

struct EventSource140163a20 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140163a20();
};
// BSTEventSource destructor.
void FUN_140163930(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140163a20::FUN_140163a20()
{
    FUN_140163930(source);
    vftable = DAT_142c4b900;
    DAT_1458d42c0 = NULL;
}
}   // namespace f4m_140163a20

// @f4 0x140163b10
namespace f4m_140163b10 {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESBoundObject.
TESBoundObject* FUN_140163b10(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESBoundObject*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140163b10

// @f4 0x140163b90
namespace f4m_140163b90 {
extern void* DAT_1458d42c0;
extern const void* const DAT_142c4b900[];
void FUN_140163930(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPickRefStateChangedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPickRefStateChangedEvent(void* object, uint32_t flags) {
    FUN_140163930(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_1458d42c0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140163b90

// @f4 0x140163c00
namespace f4m_140163c00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140163c00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140163c00

// @f4 0x140163c50
namespace f4m_140163c50 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140163c50(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140163c50

// @f4 0x140163cb0
namespace f4m_140163cb0 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140163cb0(BSTEventSinkPickRefStateChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPickRefStateChangedEventPtrArray::FUN_140163cb0(BSTEventSinkPickRefStateChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPickRefStateChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPickRefStateChangedEvent**>(data)[index]) BSTEventSinkPickRefStateChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_140163cb0

// @f4 0x140163d10
namespace f4m_140163d10 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
}
}   // namespace f4m_140163d10

// @f4 0x140163d50
namespace f4m_140163d50 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPickRefStateChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPickRefStateChangedEvent*));
}
}   // namespace f4m_140163d50

// @f4 0x140163dc0
namespace f4m_140163dc0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140163dc0

// @f4 0x140163df0
namespace f4m_140163df0 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPickRefStateChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140163df0

// @f4 0x140163e50
namespace f4m_140163e50 {
// Does nothing (an empty override or callback).
void FUN_140163e50()
{
}
}   // namespace f4m_140163e50

// @f4 0x140163e60
namespace f4m_140163e60 {
// Does nothing (an empty override or callback).
void FUN_140163e60()
{
}
}   // namespace f4m_140163e60

// @f4 0x140163e70
namespace f4m_140163e70 {
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

void FUN_140163e70(UnkObject* self) {
    self->unk01 = 0;
}
}   // namespace f4m_140163e70

// @f4 0x140163f60
namespace f4m_140163f60 {
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourcePickRefStateChangedEvent* g_1458d42c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePickRefStateChangedEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePickRefStateChangedEventSingleton::KillSDM()
{
    if (g_1458d42c0) {
        g_1458d42c0->~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
        g_1458d42c0 = nullptr;
    }
}
}   // namespace f4m_140163f60

// @f4 0x140163f90
namespace f4m_140163f90 {
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourcePickRefStateChangedEvent* g_1458d42c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>
struct BSTGlobalEvent_EventSourcePickRefStateChangedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePickRefStateChangedEventSDMBase::KillSDM()
{
    if (g_1458d42c0) {
        g_1458d42c0->~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
        g_1458d42c0 = nullptr;
    }
}
}   // namespace f4m_140163f90

// @f4 0x140163fc0
namespace f4m_140163fc0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
}
}   // namespace f4m_140163fc0

// @f4 0x140163ff0
namespace f4m_140163ff0 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPickRefStateChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPickRefStateChangedEvent*));
}
}   // namespace f4m_140163ff0
