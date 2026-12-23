// src/f4staging/f4blk_141ee0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141eee490
namespace f4m_141eee490 {
// src: PC_PDB_2019 0x141eee490

extern "C" void* DAT_14382a4d0[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void destroy() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            long cur, next;
            do {
                cur = *p;
                next = (cur & ~0xffffL) | ((cur - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(p, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                ((hkReferencedObject*)this)->destroy();
            }
        }
    }
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    unsigned long long m_genFields[16];
};

class hkbManualGenSub : public hkReferencedObject {
public:
    int m_dummy;
};

template <typename T>
struct hkRefPtr {
    T* m_pntr;
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hkbManualSelectorTransitionEffect : public hkbGenerator {
public:
    hkRefPtr<hkbManualGenSub> m_generator;
    unsigned long long m_field98[2];
    hkArray<hkbManualGenSub*> m_generators;
    unsigned long long m_fieldb8;
    hkRefPtr<hkbManualGenSub> m_currentGenerator;

    virtual ~hkbManualSelectorTransitionEffect();
};

hkbManualSelectorTransitionEffect::~hkbManualSelectorTransitionEffect() {
    for (int i = 0; i < m_generators.m_size; ++i) {
        if (m_generators.m_data[i]) {
            m_generators.m_data[i]->removeReference();
        }
    }
}
}   // namespace f4m_141eee490

// @f4 0x141eee610
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141eee610 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = static_cast<T*>(Allocator::get().bufAlloc(n));
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbStateMachine;
class hkbBehaviorGraph;
class hkbCustomIdSelector : public hkReferencedObject {
};
// A node that blends between two generators during a transition.  src: modding community (Buffout 4 PDB)
class hkbTransitionEffect : public hkReferencedObject {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbTransitionEffect(const hkbTransitionEffect& other);
public:
    uint8_t pad10[0x98];
};

// Chooses one of several transition effects.  src: PC_PDB_2019 (class name, field names and types)
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
public:
    // src: PC_PDB_2019 0x141eee610
    hkbManualSelectorTransitionEffect(const hkbManualSelectorTransitionEffect& te);

    hkArray<hkbTransitionEffect*, hkContainerHeapAllocator> m_transitionEffects;  // +A8
    unsigned char m_selectedIndex;                                                // +B8
    hkRefPtr<hkbCustomIdSelector> m_indexSelector;                                // +C0
    unsigned char m_currentTransitionEffectIndex;                                 // +C8
    hkbTransitionEffect* m_currentTransitionEffect;                               // +D0
    const hkbStateMachine* m_parentStateMachine;                                  // +D8
    const hkbBehaviorGraph* m_referenceBehavior;                                  // +E0
};

// Copies the effect and takes a reference to each of its transition effects.  src: PC_PDB_2019 0x141eee610
hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect(const hkbManualSelectorTransitionEffect& te) :
    hkbTransitionEffect(te), m_selectedIndex(te.m_selectedIndex), m_indexSelector(te.m_indexSelector),
    m_currentTransitionEffect(0), m_parentStateMachine(0), m_referenceBehavior(0)
{
    m_transitionEffects = te.m_transitionEffects;
    for (int i = 0; i < m_transitionEffects.getSize(); ++i) {
        if (m_transitionEffects[i])
            m_transitionEffects[i]->addReference();
    }
}
}   // namespace f4m_141eee610
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eeeca0
namespace f4m_141eeeca0 {
class hkbCharacter;
class hkbBehaviorGraph;

// src: Havok (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0100
    hkStringPtr();
    // src: PC_PDB_2019 0x1414b01c0
    ~hkStringPtr();

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
template <class T>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }

    T* m_data;              // src: Havok
    int m_size;             // src: Havok
    int m_capacityAndFlags; // src: Havok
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

    // src: reasoned name
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }
};

// src: Havok (class name)
class hkbContext {
public:
    // src: reasoned name
    hkbBehaviorGraph* getRootBehavior() const
    {
        if (m_rootBehavior != 0) {
            return m_rootBehavior;
        }
        return m_character->getBehavior();
    }

    hkbCharacter* m_character;        // src: Havok
    hkbBehaviorGraph* m_rootBehavior; // src: Havok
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
    // src: PC_PDB_2019 0x1418bb680
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    virtual void vfunc70();
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    short m_id;  // src: Havok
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
};

// src: Havok (class name)
class hkbCustomIdSelector {
public:
    // src: PC_PDB_2019 0x141eeee80
    template <class T>
    static T computeId(hkbCustomIdSelector* selector, const hkbContext& context, const hkbNode& node, int fallbackId, T defaultId, int maxId);
};

// src: Havok (class name)
class hkbBehaviorGraph {
public:
    // src: PC_PDB_2019 0x14173dfa0
    unsigned short getUniqueIdForTransitionEffect();

    uint64_t unk000;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint32_t unk1a8;
    bool m_isActive;  // src: reasoned name
    uint8_t unk1ad;
    bool m_isLinked;  // src: reasoned name
};

// src: Havok (class name)
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
protected:
    void selectCurrentTransitionEffect(const hkbContext& context);

public:
    hkArray<hkbTransitionEffect*> m_transitionEffects;  // src: Havok
    unsigned char m_selectedIndex;                      // src: Havok
    hkbCustomIdSelector* m_indexSelector;               // src: Havok
    unsigned char m_currentTransitionEffectIndex;       // src: reasoned name
    hkbTransitionEffect* m_currentTransitionEffect;     // src: reasoned name
};

// src: PC_PDB_2019 0x141eeeca0
void hkbManualSelectorTransitionEffect::selectCurrentTransitionEffect(const hkbContext& context)
{
    hkStringPtr errorString;
    if (!context.getRootBehavior()->m_isLinked || isValid(0, errorString)) {
        if (m_currentTransitionEffect == 0) {
            m_currentTransitionEffectIndex = hkbCustomIdSelector::computeId<unsigned char>(m_indexSelector, context, *this, -1, m_selectedIndex, m_transitionEffects.getSize() - 1);
            m_currentTransitionEffect = static_cast<hkbTransitionEffect*>(m_transitionEffects[m_currentTransitionEffectIndex]->cloneNode(*context.getRootBehavior()));
            m_currentTransitionEffect->m_id = context.getRootBehavior()->getUniqueIdForTransitionEffect();
        }
    }
}
}   // namespace f4m_141eeeca0

// @f4 0x141eeeda0
namespace f4m_141eeeda0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_storage[0x38];
};

struct NulledPointer
{
    void* m_ptr;
    NulledPointer() : m_ptr(nullptr) {}
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
    unsigned char m_padding88_90[0x90 - 0x88];
    NulledPointer m_field90;
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    hkbTransitionEffect(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding98_A8[0xa8 - 0x98];
};

class hkbStateMachine;
class hkbBehaviorGraph;

class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
    hkbManualSelectorTransitionEffect(hkFinishLoadedObjectFlag flag);

    hkArray<hkbTransitionEffect*> m_transitionEffects;
    unsigned char m_selectedIndex;
    unsigned char m_paddingB9_C0[0xc0 - 0xb9];
    void* m_indexSelector;
    unsigned char m_currentTransitionEffectIndex;
    unsigned char m_paddingC9_D0[0xd0 - 0xc9];
    hkbTransitionEffect* m_currentTransitionEffect;
    const hkbStateMachine* m_parentStateMachine;
    const hkbBehaviorGraph* m_referenceBehavior;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

inline hkbTransitionEffect::hkbTransitionEffect(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
{
}

// src: PC_PDB_2019 0x141eeeda0
hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect(hkFinishLoadedObjectFlag flag)
    : hkbTransitionEffect(flag)
{
    m_currentTransitionEffect = nullptr;
    m_parentStateMachine = nullptr;
    m_referenceBehavior = nullptr;
    if (flag.m_finishing)
    {
        m_flagsByte = 0x32;
    }
}
}   // namespace f4m_141eeeda0
