// src/f4staging/f4blk_141ee0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141eee000
namespace f4m_141eee000 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkbContext;
struct hkbNode;

class hkbCustomIdSelector
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(const hkbContext& context, const hkbNode& node, int id);
};

short FUN_141eee000(hkbCustomIdSelector* object, const hkbContext& context, const hkbNode& node, int index, short currentId, int fallback)
{
    short result = currentId;
    if (object != NULL)
    {
        int computed = object->unknown028(context, node, -1);
        if (computed >= 0)
            result = (short)computed;
    }
    if (result < 0)
        return 0;
    short limit = (short)fallback;
    if (result > limit)
        result = limit;
    return result;
}
}   // namespace f4m_141eee000

// @f4 0x141eee070
namespace f4m_141eee070 {
// src: PC_PDB_2019 0x141eee070

// Thread-local block returned by TlsGetValue for the engine's allocator slot index.
extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int numBytes);
};

class hkThreadMemory
{
public:
    void *m_unmodelled[11];                 // 0x00 - 0x57
    hkMemoryAllocator *m_memoryAllocator;   // 0x58
};

class hkbManualSelectorGenerator
{
public:
    static void *operator new(unsigned __int64 nbytes);
};

void *hkbManualSelectorGenerator::operator new(unsigned __int64 nbytes)
{
    hkThreadMemory *memory = (hkThreadMemory *)TlsGetValue(DAT_145b02960);

    return memory->m_memoryAllocator->blockAlloc((int)nbytes);
}
}   // namespace f4m_141eee070

// @f4 0x141eee0a0
namespace f4m_141eee0a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141eee0a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141eee0a0

// @f4 0x141eee0f0
namespace f4m_141eee0f0 {
struct hkMemoryAllocator_141eee0f0 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141eee0f0 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141eee0f0& operator=(const hkArray_141eee0f0& a);
};

// src: PC_PDB_2019 0x141eee0f0
hkArray_141eee0f0& hkArray_141eee0f0::operator=(const hkArray_141eee0f0& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141eee0f0*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141eee0f0*)DAT_14382a4d0)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141eee0f0

// @f4 0x141eee1a0
namespace f4m_141eee1a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141eecef0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141eee1a0(hkObj* self, uint32_t flags) {
    FUN_141eecef0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141eee1a0

// @f4 0x141eee200
namespace f4m_141eee200 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkbGenerator;

// src: PC_PDB_2019 0x141eee200
template <>
void hkArrayBase<hkbGenerator*>::_setSize(hkMemoryAllocator& alloc, int n, hkbGenerator* const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkbGenerator*)));
    }
    hkArrayUtil::destruct<hkbGenerator*>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkbGenerator*>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_141eee200

// @f4 0x141eee2c0
namespace f4m_141eee2c0 {
// src: PC_PDB_2019 0x141eee2c0

struct hkMemoryAllocator_141eee2c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141eee2c0 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141eee2c0* target_141eee2c0(hkArrayBase_141eee2c0* self, hkMemoryAllocator_141eee2c0& alloc, const hkArrayBase_141eee2c0& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141eee2c0

// @f4 0x141eee380
namespace f4m_141eee380 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkbGenerator;

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x141eee380
template <>
void hkArray<hkbGenerator*, hkContainerHeapAllocator>::setSize(int size, hkbGenerator* const& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkbGenerator*));
    }
    int count = size - m_size;
    hkbGenerator** dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        dest[i] = fill;
    }
    m_size = size;
}
}   // namespace f4m_141eee380

// @f4 0x141eee420
namespace f4m_141eee420 {
enum hkbNodeType { HKB_NODE_TYPE_MANUAL_SELECTOR_TRANSITION_EFFECT = 0x32 };
template <class T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbTransitionEffect {
public:
    hkbTransitionEffect(hkbNodeType nodeType);
    virtual ~hkbTransitionEffect();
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
};
class hkbCustomIdSelector;
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
public:
    hkbManualSelectorTransitionEffect();
    virtual ~hkbManualSelectorTransitionEffect();
    hkArray<hkbTransitionEffect*> m_transitionEffects;   // a8
    uint8_t m_selectedIndex;                             // b8
    hkbCustomIdSelector* m_indexSelector;                // c0
    uint64_t m_unkC8;                                    // c8
    void* m_currentTransitionEffect;                     // d0
    void* m_fromGenerator;                               // d8
    void* m_toGenerator;                                 // e0
};

// src: PC_PDB_2019 0x141eee420
hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect()
    : hkbTransitionEffect(HKB_NODE_TYPE_MANUAL_SELECTOR_TRANSITION_EFFECT), m_selectedIndex(0), m_indexSelector(0), m_currentTransitionEffect(0), m_fromGenerator(0), m_toGenerator(0) {
}
}   // namespace f4m_141eee420

// @f4 0x141eee7d0
namespace f4m_141eee7d0 {
class hkbBehaviorGraph;
class hkbGenerator;

// src: Havok (class name)
class hkbProjectData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int8_t m_defaultEventMode;  // src: Havok
};

// src: Havok (class name)
class hkbCharacter {
public:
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    hkbBehaviorGraph* m_behaviorGraph;  // src: Havok
    hkbProjectData* m_projectData;      // src: Havok

    // src: reasoned name
    hkbProjectData* getProjectData() const { return m_projectData; }
};

// src: Havok (class name)
class hkbContext {
public:
    // src: reasoned name
    hkbCharacter* getCharacter() const { return m_character; }

    hkbCharacter* m_character;         // src: Havok
    hkbBehaviorGraph* m_rootBehavior;  // src: Havok
};

// src: Havok (class name)
class hkbNode {
public:
    virtual ~hkbNode();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void vfunc18();
    virtual void vfunc20();
    virtual void vfunc28();
    virtual void vfunc30();
    virtual void vfunc38();
    virtual void vfunc40();
    virtual void vfunc48();
    virtual void vfunc50();
    virtual void vfunc58();
    virtual void vfunc60();
    virtual void vfunc68();
    virtual void vfunc70();
    virtual void vfunc78();
    virtual void vfunc80();
    virtual void vfunc88();
    virtual void vfunc90();
    virtual void vfunc98();
    virtual void vfuncA0();
    virtual void vfuncA8();
    virtual void vfuncB0();
    virtual void vfuncB8();
    virtual void vfuncC0();
    virtual void vfuncC8();
    virtual void vfuncD0();
    virtual void vfuncD8();
    virtual void vfuncE0();
    virtual void vfuncE8();
    virtual void vfuncF0();
    virtual void vfuncF8();
    virtual void vfunc100();
    virtual void vfunc108();
    // src: PC_PDB_2019 0x141eeec70
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behaviorGraph);

    uint64_t unk08;
    void* m_variableBindingSet;  // src: Havok
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: Havok (class name)
class hkbTransitionEffect : public hkbNode {
public:
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    int8_t m_selfTransitionMode;  // src: Havok
    int8_t m_eventMode;           // src: Havok
    int8_t m_defaultEventMode;    // src: Havok
    uint64_t unk90;
    hkbGenerator* m_fromGenerator;  // src: Havok
    hkbGenerator* m_toGenerator;    // src: Havok
};

// src: Havok (class name)
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
public:
    virtual void activate(const hkbContext& context);

protected:
    void selectCurrentTransitionEffect(const hkbContext& context);

public:
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    hkbTransitionEffect* m_currentTransitionEffect;  // src: reasoned name
    const void* m_parentStateMachine;                // src: reasoned name
    const hkbBehaviorGraph* m_patchedBindingsGraph;  // src: reasoned name
};

// src: PC_PDB_2019 0x141eee7d0
void hkbManualSelectorTransitionEffect::activate(const hkbContext& context)
{
    selectCurrentTransitionEffect(context);

    m_selfTransitionMode = m_currentTransitionEffect->m_selfTransitionMode;
    m_eventMode = m_currentTransitionEffect->m_eventMode;
    m_defaultEventMode = context.getCharacter()->getProjectData()->m_defaultEventMode;

    if (m_patchedBindingsGraph != 0 && m_currentTransitionEffect->m_variableBindingSet != 0) {
        m_currentTransitionEffect->computePatchedBindings(context, *m_patchedBindingsGraph);
    }

    m_currentTransitionEffect->m_fromGenerator = m_fromGenerator;
    m_currentTransitionEffect->m_toGenerator = m_toGenerator;
}
}   // namespace f4m_141eee7d0

// @f4 0x141eee880
namespace f4m_141eee880 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};


void FUN_141eee880(Object* apArg1)
{
    apArg1->md0 = 0;
}
}   // namespace f4m_141eee880

// @f4 0x141eee8a0
namespace f4m_141eee8a0 {
// src: PC_PDB_2019 0x141eee8a0

// The selector transition effect is not part of the shared headers, so only what this accessor
// touches is declared here.

template <typename T>
class hkArray
{
public:
    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

class hkbManualSelectorTransitionEffect
{
public:
    virtual int getMaxNumChildren(int flags);

    unsigned char m_unk000[0xa0];        // 0x08
    hkArray<void*> m_transitionEffects;  // 0xa8
};

int hkbManualSelectorTransitionEffect::getMaxNumChildren(int flags)
{
    if (flags & 1)
        return 1;
    return m_transitionEffects.m_size;
}
}   // namespace f4m_141eee8a0

// @f4 0x141eee8c0
namespace f4m_141eee8c0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getChildren@hkbManualSelectorTransitionEffect@@UEAAXHAEAUChildrenInfo@hkbNode@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/TransitionEffect/ManualSelector/hkbManualSelectorTransitionEffect.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
struct hkJob;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbCustomIdSelector;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbManualSelectorTransitionEffect;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbTransitionEffect;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
enum hkJobSpuType {};
enum hkJobType {};
enum hkbNodeType {};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	struct ChildrenInfo;
	enum CloneState {};
	struct ChildrenInfo
	{
		hkArray<hkbNodeChildInfo,hkContainerHeapAllocator>& m_childInfos;
	};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbGeneratorPartitionInfo
{
public:
	unsigned int m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbTransitionEffect : public hkbGenerator
{
public:
	enum EventMode {};
	enum SelfTransitionMode {};
	hkEnum<hkbTransitionEffect::SelfTransitionMode,signed char> m_selfTransitionMode;
	hkEnum<hkbTransitionEffect::EventMode,signed char> m_eventMode;
	hkEnum<hkbTransitionEffect::EventMode,signed char> m_defaultEventMode;
	hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
	hkbGenerator* m_fromGenerator;
	hkbGenerator* m_toGenerator;
};
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
	virtual void getChildren(int flags, hkbNode::ChildrenInfo & childrenInfo);
	hkArray<hkbTransitionEffect *,hkContainerHeapAllocator> m_transitionEffects;
	unsigned char m_selectedIndex;
	hkRefPtr<hkbCustomIdSelector> m_indexSelector;
	unsigned char m_currentTransitionEffectIndex;
	hkbTransitionEffect* m_currentTransitionEffect;
	const hkbStateMachine* m_parentStateMachine;
	const hkbBehaviorGraph* m_referenceBehavior;
};
struct hkbNodeChildInfo
{
	hkbNodeChildInfo() throw() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
	hkbNode* m_node;
	hkbNode* m_nodeClone;
	hkBool m_ignoreEvents;
	hkBool m_reset;
	hkBool m_syncToParent;
	hkBool m_stopped;
};
void hkbManualSelectorTransitionEffect::getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo)
{
    if (flags & 1)
    {
        if (m_currentTransitionEffect)
        {
            childrenInfo.m_childInfos.setSize(1);
            childrenInfo.m_childInfos[0].m_node = m_currentTransitionEffect;
        }
    }
    else
    {
        childrenInfo.m_childInfos.setSize(m_transitionEffects.getSize());
        for (int i = 0; i < m_transitionEffects.getSize(); i++)
        {
            childrenInfo.m_childInfos[i].m_node = m_transitionEffects[i];
        }
    }
}
}   // namespace f4m_141eee8c0

// @f4 0x141eeea70
namespace f4m_141eeea70 {
// src: PC_PDB_2019 0x141eeea70

extern "C" void FUN_1414b01e0(void* self, const char* str);
extern "C" const char DAT_142e9fdf0[];
extern "C" const char DAT_142e9fdc0[];
extern "C" const char DAT_142e9fd90[];

// src: modding community
struct Validator {
    uint8_t pad[0xa8];
    void** effects;
    int count;
    uint8_t pad2[4];
    uint8_t max;
};

bool Validate(Validator* self, void* dummy, void* out) {
    int n = self->count;
    int64_t i = 0;
    if (n > 0) {
        void** p = self->effects;
        while (i < n) {
            if (!*p) { FUN_1414b01e0(out, DAT_142e9fd90); return false; }
            ++p; ++i;
        }
    }
    if (n == 0) { FUN_1414b01e0(out, DAT_142e9fdc0); return false; }
    if ((int)self->max >= n) { FUN_1414b01e0(out, DAT_142e9fdf0); return false; }
    return true;
}
}   // namespace f4m_141eeea70

// @f4 0x141eeeb10
namespace f4m_141eeeb10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141eee610(uint64_t, uint64_t);

void FUN_141eeeb10(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe8));
  if (value1 == 0) {
    return;
  }
  FUN_141eee610((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141eeeb10

// @f4 0x141eeeb60
namespace f4m_141eeeb60 {
void FUN_14188b200(void* a, void* b);

void FUN_141eeeb60(void* unused1, void* unused2, void** slot, void* value)
{
    void* current = *slot;
    if (value != current)
        FUN_14188b200(current, value);
}
}   // namespace f4m_141eeeb60

// @f4 0x141eeeb80
namespace f4m_141eeeb80 {
extern DWORD DAT_145b02960;
void* FUN_1418bba60(void* mem);
void FUN_1416550a0(void* dest, void* src, uint32_t size);

struct Allocator_141eeeb80 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsBlock_141eeeb80 {
    char unk00[0x58];
    Allocator_141eeeb80* allocator;
};

struct Owner_141eeeb80 {
    char unk00[0x78];
    void* cached;
    char unk80[0x50];
    void* source;
};

struct Cached_141eeeb80 {
    char unk00[0x8e];
    uint8_t flag;
};

void FUN_141eeeb80(Owner_141eeeb80* owner)
{
    void* source = *(void**)((char*)owner->source + 0x78);

    if (owner->cached == 0) {
        TlsBlock_141eeeb80* tls = (TlsBlock_141eeeb80*)TlsGetValue(DAT_145b02960);
        void* mem = tls->allocator->unk08(0xa8);
        if (mem)
            mem = FUN_1418bba60(mem);
        owner->cached = mem;
    }

    Cached_141eeeb80* cached = (Cached_141eeeb80*)owner->cached;
    FUN_1416550a0(cached, source, 0xa8);
    cached->flag = 0;
}
}   // namespace f4m_141eeeb80

// @f4 0x141eeec00
namespace f4m_141eeec00 {
// src: PC_PDB_2019 0x141eeec00

// The transition-effect class chain is not part of the shared headers, so the part of it
// this function needs is declared here.

// A transition effect in the behaviour graph. The virtual table the engine dispatches through
// has its "is done" slot at 0xf0; the state the node chain inherits fills the first 0xa8
// bytes and this function never reads it.
class hkbTransitionEffect
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Unk_60();
    virtual void Unk_68();
    virtual void Unk_70();
    virtual void Unk_78();
    virtual void Unk_80();
    virtual void Unk_88();
    virtual void Unk_90();
    virtual void Unk_98();
    virtual void Unk_a0();
    virtual void Unk_a8();
    virtual void Unk_b0();
    virtual void Unk_b8();
    virtual void Unk_c0();
    virtual void Unk_c8();
    virtual void Unk_d0();
    virtual void Unk_d8();
    virtual void Unk_e0();
    virtual void Unk_e8();
    virtual bool isDone();                        // 0xf0

    unsigned __int64 m_nodeState[20];             // 0x08, the inherited node state
};

// A transition effect that plays one of a set of effects, chosen by an index selector.
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
    virtual bool isDone();

    void* m_pTransitionEffects;                   // 0xa8, hkArray of the effects to choose from
    int m_numTransitionEffects;                   // 0xb0
    int m_transitionEffectsCapacity;              // 0xb4
    unsigned char m_selectedIndex;                // 0xb8
    void* m_pIndexSelector;                       // 0xc0, hkRefPtr to the selector
    unsigned char m_currentTransitionEffectIndex; // 0xc8
    hkbTransitionEffect* m_currentTransitionEffect;  // 0xd0
    const void* m_pParentStateMachine;            // 0xd8
    const void* m_pReferenceBehavior;             // 0xe0
};

// The effect is done once the effect it handed the work to is done; while no effect has been
// selected yet it has nothing to wait for.
bool hkbManualSelectorTransitionEffect::isDone()
{
    if (m_currentTransitionEffect)
        return m_currentTransitionEffect->isDone();
    return true;
}
}   // namespace f4m_141eeec00

// @f4 0x141eeec20
namespace f4m_141eeec20 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void FUN_141eeec20(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->md8 = apArg3;
}
}   // namespace f4m_141eeec20

// @f4 0x141eeec30
namespace f4m_141eeec30 {
struct Vtable_141eeec30 {
    void* pad0[31];
    float (*unkf8)(void* self);
};

struct Object_141eeec30 {
    uint8_t pad0[0xd0];
    void* inner;
};

float FUN_141eeec30(Object_141eeec30* self) {
    void* inner = self->inner;
    if (inner != 0) {
        Vtable_141eeec30* vt = *(Vtable_141eeec30**)inner;
        return vt->unkf8(inner);
    }
    return 0.0f;
}
}   // namespace f4m_141eeec30

// @f4 0x141eeec50
namespace f4m_141eeec50 {
struct Vtable_141eeec50 {
    void* pad0[32];
    float (*unk100)(void* self);
};

struct Object_141eeec50 {
    uint8_t pad0[0xd0];
    void* unkD0;
};

float FUN_141eeec50(Object_141eeec50* self) {
    void* inner = self->unkD0;
    if (inner != 0) {
        Vtable_141eeec50* vt = *(Vtable_141eeec50**)inner;
        return vt->unk100(inner);
    }
    return 0.0f;
}
}   // namespace f4m_141eeec50

// @f4 0x141eeec70
namespace f4m_141eeec70 {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    void* me0; // +0xe0
};

void FUN_1419be0c0(void*, void*, void*);

void FUN_141eeec70(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1419be0c0(apArg1, apArg2, apArg3);
    apArg1->me0 = apArg3;
}
}   // namespace f4m_141eeec70

// @f4 0x141eeee30
namespace f4m_141eeee30 {
struct Allocator_141eeee30 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* FUN_141eeee30(Allocator_141eeee30* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141eeee30

// @f4 0x141eeee80
namespace f4m_141eeee80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;
class hkbNode;

struct hkbCustomIdSelector
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(const hkbContext& context, const hkbNode& node, int value);
};

uint8_t FUN_141eeee80(hkbCustomIdSelector* object, const hkbContext& context, const hkbNode& node, int index, uint8_t defaultId, int flags)
{
    uint8_t result = defaultId;
    if (object != NULL)
    {
        int selected = object->unknown028(context, node, -1);
        if (selected >= 0)
            result = (uint8_t)selected;
    }
    uint8_t limit = (uint8_t)flags;
    if (result > limit)
        result = limit;
    return result;
}
}   // namespace f4m_141eeee80

// @f4 0x141eeef70
namespace f4m_141eeef70 {
// src: PC_PDB_2019 0x140060630 (twin 0x141eeef70)

struct hkMemoryAllocator_141eeef70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141eeef70 {
    uint64_t f;
};

template <typename T>
struct hkArray_141eeef70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141eeef70*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141eeef70<Elem_141eeef70>;
}   // namespace f4m_141eeef70

// @f4 0x141eeefe0
namespace f4m_141eeefe0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141eeefe0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eeefe0
