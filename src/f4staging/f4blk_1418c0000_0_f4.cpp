// src/f4staging/f4blk_1418c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include <new>

// @f4 0x1418c0d80
namespace f4m_1418c0d80 {
class hkMemoryAllocator
{
  public:
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int) = 0;
    virtual void blockFree(void *, int) = 0;
    virtual void *bufAlloc(int &) = 0;
    virtual void bufFree(void *, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator &get(const void *);
};
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
__forceinline hkMemoryAllocator &hkContainerHeapAllocator::get(const void *)
{
    return *reinterpret_cast<hkMemoryAllocator *>(&DAT_14382a4d0);
}

class hkBool
{
  public:
    unsigned char m_bool;
    __forceinline hkBool()
    {
    }
    __forceinline hkBool(bool value) : m_bool(value)
    {
    }
    __forceinline hkBool(const hkBool &other) : m_bool(other.m_bool)
    {
    }
    __forceinline void operator=(bool value)
    {
        m_bool = value;
    }
    __forceinline void operator=(const hkBool &other)
    {
        m_bool = other.m_bool;
    }
    __forceinline operator bool() const
    {
        return m_bool != 0;
    }
};

enum hkResultEnum
{
    HK_SUCCESS,
    HK_FAILURE
};

struct hkResult
{
    __forceinline hkResult()
    {
    }
    __forceinline hkResult(hkResultEnum result) : m_enum(result)
    {
    }
    int m_enum;
};

namespace hkTrait
{
template <bool Value> struct TraitBool
{
};
} // namespace hkTrait

template <class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template <> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template <> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator &, void *, int, int);
    static void _reserveMore(hkMemoryAllocator &, void *, int);
    template <class T>
    static __forceinline void constructWithCopy(T *data, int count, const T &value, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < count; ++i)
            new (data + i) T(value);
    }
    template <class T>
    static __forceinline void constructWithCopy(T *data, int count, const T &value, hkTrait::TraitBool<true>)
    {
        for (int i = 0; i < count; ++i)
            data[i] = value;
    }
    template <class T> static __forceinline void destruct(T *, int, hkTrait::TraitBool<true>)
    {
    }
    template <class T> static __forceinline void construct(T *, int, hkTrait::TraitBool<true>)
    {
    }
    template <class T> static __forceinline void destruct(T *data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template <class T> static __forceinline void construct(T *data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template <class T>
    static __forceinline void constructWithArray(T *destination, int count, const T *source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class hkBaseObject
{
  public:
    __forceinline virtual ~hkBaseObject()
    {
    }
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
  public:
    __forceinline virtual ~hkReferencedObject()
    {
    }
    virtual const hkClass *getClassType() const;

  protected:
    virtual void deleteThisReferencedObject() const;

  public:
    union {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001)
    {
    }
    static __forceinline void *operator new(size_t size);
    static __forceinline void operator delete(void *memory, size_t size);

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) ==
                    static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }
};

template <class T> class hkRefPtr
{
  public:
    T *m_ptr;
    __forceinline hkRefPtr() : m_ptr(0)
    {
    }
    __forceinline hkRefPtr(T *pointer)
    {
        if (pointer)
            pointer->addReference();
        m_ptr = pointer;
    }
    __forceinline hkRefPtr(const hkRefPtr &other)
    {
        if (other.m_ptr)
            other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T *operator->() const
    {
        return m_ptr;
    }
    __forceinline T *val() const
    {
        return m_ptr;
    }

    __forceinline void operator=(T *pointer)
    {
        if (pointer)
            pointer->addReference();
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template <class T> class hkArrayBase
{
  public:
    T *m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T *data, int size, int capacity)
        : m_data(data), m_size(size), m_capacityAndFlags(capacity)
    {
    }

    __forceinline hkResult _reserve(hkMemoryAllocator &allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator &allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator &allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    void _append(hkMemoryAllocator &, const T *, int);

    __forceinline T *begin()
    {
        return m_data;
    }
    __forceinline const T *begin() const
    {
        return m_data;
    }
    __forceinline int getSize() const
    {
        return m_size;
    }
    __forceinline T &operator[](int index)
    {
        return m_data[index];
    }
    __forceinline const T &operator[](int index) const
    {
        return m_data[index];
    }

    static __forceinline void copy(T *destination, const T *source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

  protected:
    __forceinline hkArrayBase &copyFromArray(hkMemoryAllocator &allocator, const hkArrayBase &other,
                                             hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase &copyFromArray(hkMemoryAllocator &allocator, const hkArrayBase &other,
                                             hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize)
            commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray : public hkArrayBase<T>
{
  public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000)
    {
    }
    __forceinline void pushBack(const T &value)
    {
        if (this->m_size == (this->m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(this), this, sizeof(T));
        hkArrayUtil::constructWithCopy(this->m_data + this->m_size, 1, value, typename hkIsPodType<T>::type());
        ++this->m_size;
    }
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray &operator=(const hkArray &other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }
};

extern unsigned long DAT_145b02960;

class hkLifoAllocator : public hkMemoryAllocator
{
  public:
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    class Implementation;
    Implementation *m_impl;
    int m_slabSize;
    void *m_cur;
    void *m_end;
    void *m_firstNonLifoEnd;
    void *m_cachedEmptySlab;
    hkMemoryAllocator *m_slabAllocator;
    hkMemoryAllocator *m_largeAllocator;
    hkMemoryAllocator *m_internalAllocator;
};
static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
  public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator *m_temp;
    hkMemoryAllocator *m_heap;
    hkMemoryAllocator *m_debug;
    hkMemoryAllocator *m_solver;
    void *m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter &getInstance()
    {
        return *static_cast<hkMemoryRouter *>(TlsGetValue(DAT_145b02960));
    }
    __forceinline hkMemoryAllocator &heap()
    {
        return *m_heap;
    }
    static void easyFree(hkMemoryAllocator &, void *);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");
__forceinline void *hkReferencedObject::operator new(size_t size)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
}
__forceinline void hkReferencedObject::operator delete(void *memory, size_t size)
{
    hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
}

class hkStringPtr
{
  public:
    const char *m_stringAndFlag;
    ~hkStringPtr();
};

class hkbWorld;
class hkbCharacter;
// Earlier listener virtual signatures are not recovered yet.
class hkbWorldListener
{
  public:
    virtual ~hkbWorldListener();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void worldDeletedCallback(hkbWorld *);
};
class hkCriticalSection
{
  public:
    CRITICAL_SECTION m_section;
    hkCriticalSection(int);
    static __forceinline void *operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    __forceinline ~hkCriticalSection()
    {
        DeleteCriticalSection(&m_section);
    }
    static __forceinline void operator delete(void *memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkCriticalSection) == 40, "critical section size");
class hkbPhysicsInterface : public hkReferencedObject
{
};
struct hkbAttachmentInstance;
class hkbAttachmentManager
{
  public:
    hkArray<hkbAttachmentInstance *> m_attachments;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkCriticalSection *m_criticalSection;
    hkbAttachmentManager(hkbPhysicsInterface *);
    ~hkbAttachmentManager();
    static __forceinline void *operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static __forceinline void operator delete(void *memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbAttachmentManager) == 32, "attachment manager size");
class hkbEventPayload;
class hkbNode;
class hkbEvent
{
  public:
    int m_id;
    hkbEventPayload *m_payload;
    hkbNode *m_sender;
};
static_assert(sizeof(hkbEvent) == 24, "event size");
class hkbSharedEventQueue
{
  public:
    struct QueueEntry
    {
        hkbEvent m_event;
        hkbCharacter *m_character;
        int m_characterId;
    };
    hkArray<QueueEntry> m_entries;
    hkCriticalSection m_criticalSection;
    __forceinline hkbSharedEventQueue() : m_criticalSection(0)
    {
    }
    static __forceinline void *operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
    static __forceinline void operator delete(void *memory, size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkbSharedEventQueue::QueueEntry) == 40, "shared event entry size");
static_assert(sizeof(hkbSharedEventQueue) == 56, "shared event queue size");
struct hkStringMapOperations
{
};
template <class Operations, class Allocator> class hkCachedHashMap
{
  public:
    struct Elem;
    Elem *m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_operations;
    hkCachedHashMap(Operations operations = Operations());
    ~hkCachedHashMap();
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator>
{
};
class hkbSymbolLinker
{
  public:
    hkArray<hkStringPtr> m_symbols;
    hkStringMap<int> m_symbolToId;
};
static_assert(sizeof(hkbSymbolLinker) == 40, "symbol linker size");
class hkbSceneModifier : public hkReferencedObject
{
};
class hkbUnloadedAnimationListener : public hkReferencedObject
{
};
class hkVector4f
{
  public:
    __m128 m_quad;
    __forceinline hkVector4f()
    {
    }
    __forceinline hkVector4f(const hkVector4f &v) : m_quad(v.m_quad)
    {
    }
    __forceinline void operator=(const hkVector4f &v)
    {
        m_quad = v.m_quad;
    }
};
template <class T, class Storage> class hkEnum
{
  public:
    Storage m_storage;
    __forceinline hkEnum()
    {
    }
    __forceinline hkEnum(T value) : m_storage(static_cast<Storage>(value))
    {
    }
};
namespace hkbWorldEnums
{
enum SimulationState
{
    SIMULATION_STATE_UNINITIALIZED
};
enum AccumulateMotionState
{
    ACCUMULATE_MOTION_STATE_UNINITIALIZED
};
} // namespace hkbWorldEnums
class hkbWorldCinfo;
class hkbWorld : public hkReferencedObject
{
  public:
    struct StepWorkingData;
    enum MultithreadingStage
    {
        MULTITHREADING_STAGE_UNINITIALIZED
    };
    hkArray<hkRefPtr<hkbSceneModifier>> m_sceneModifiers;
    hkArray<hkbCharacter *> m_characters;
    hkArray<hkbWorldListener *> m_listeners;
    hkbSymbolLinker m_eventLinker;
    hkbSymbolLinker m_variableLinker;
    hkbSymbolLinker m_attributeLinker;
    hkbSymbolLinker m_characterPropertyLinker;
    hkVector4f m_up;
    hkbAttachmentManager *m_attachmentManager;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    StepWorkingData *m_workingData;
    hkCriticalSection *m_notifyListenersCriticalSection;
    hkbSharedEventQueue *m_sharedEventQueue;
    hkBool m_enableMultithreadedUpdate;
    hkEnum<MultithreadingStage, signed char> m_multithreadingStage;
    hkBool m_isMultithreading;
    int m_scriptDebuggerPort;
    hkRefPtr<hkbUnloadedAnimationListener> m_unloadedAnimationListener;
    float m_baseTimestep;
    float m_previousTimestep;
    hkEnum<hkbWorldEnums::SimulationState, unsigned char> m_simulationState;
    hkEnum<hkbWorldEnums::AccumulateMotionState, unsigned char> m_accumulateMotionState;
    hkbWorld(const hkbWorldCinfo &);
    void removeCharacter(hkbCharacter *, bool, bool);
    virtual ~hkbWorld();
};
static_assert(sizeof(hkbWorld) == 320, "world size");

class hkbAttachmentSceneModifier : public hkbSceneModifier
{
  public:
    hkbAttachmentManager *m_attachmentManager;
    hkbAttachmentSceneModifier();
};
class hkbDockingSceneModifier : public hkbSceneModifier
{
  public:
    __forceinline hkbDockingSceneModifier()
    {
    }
};
class hkbCharacterControllerSceneModifier : public hkbSceneModifier
{
  public:
    hkbPhysicsInterface *m_physicsInterface;
    hkBool m_stepCharacterControllers;
    hkbCharacterControllerSceneModifier();
};
class hkbFootIkSceneModifier : public hkbSceneModifier
{
  public:
    __forceinline hkbFootIkSceneModifier()
    {
    }
};
class hkbHandIkSceneModifier : public hkbSceneModifier
{
  public:
    __forceinline hkbHandIkSceneModifier()
    {
    }
};
class hkbRagdollSceneModifier : public hkbSceneModifier
{
  public:
    hkbPhysicsInterface *m_physicsInterface;
    hkbRagdollSceneModifier();
};
class hkbAttachmentFixupSceneModifier : public hkbSceneModifier
{
  public:
    hkbAttachmentManager *m_attachmentManager;
    hkbAttachmentFixupSceneModifier();
};
class hkbHandIkFixupSceneModifier : public hkbSceneModifier
{
  public:
    __forceinline hkbHandIkFixupSceneModifier()
    {
    }
};
// The configuration's physics-world creator is opaque and is not accessed here.
class hkbWorldCinfo
{
  public:
    hkVector4f m_up;
    __forceinline hkbPhysicsInterface *const &physicsInterface() const
    {
        return *reinterpret_cast<hkbPhysicsInterface *const *>(reinterpret_cast<const char *>(this) + 32);
    }
    __forceinline const hkBool &useDefaultSceneModifiers() const
    {
        return *reinterpret_cast<const hkBool *>(reinterpret_cast<const char *>(this) + 40);
    }
    __forceinline const hkBool &enableMultithreadedUpdate() const
    {
        return *reinterpret_cast<const hkBool *>(reinterpret_cast<const char *>(this) + 41);
    }
    __forceinline const int &scriptDebuggerPort() const
    {
        return *reinterpret_cast<const int *>(reinterpret_cast<const char *>(this) + 44);
    }
    __forceinline const float &baseTimestep() const
    {
        return *reinterpret_cast<const float *>(reinterpret_cast<const char *>(this) + 48);
    }
};
static_assert(sizeof(hkbAttachmentSceneModifier) == 24, "attachment modifier size");
static_assert(sizeof(hkbDockingSceneModifier) == 16, "docking modifier size");
static_assert(sizeof(hkbCharacterControllerSceneModifier) == 32, "controller modifier size");
static_assert(sizeof(hkbFootIkSceneModifier) == 16, "foot IK modifier size");
static_assert(sizeof(hkbHandIkSceneModifier) == 16, "hand IK modifier size");
static_assert(sizeof(hkbRagdollSceneModifier) == 24, "ragdoll modifier size");
static_assert(sizeof(hkbAttachmentFixupSceneModifier) == 24, "attachment fixup modifier size");
static_assert(sizeof(hkbHandIkFixupSceneModifier) == 16, "hand IK fixup modifier size");
// src: PC_PDB_2019 0x1418c0d80
hkbWorld::hkbWorld(const hkbWorldCinfo &cinfo)
    : m_up(cinfo.m_up), m_physicsInterface(cinfo.physicsInterface()), m_workingData(0),
      m_enableMultithreadedUpdate(cinfo.enableMultithreadedUpdate()),
      m_multithreadingStage(MULTITHREADING_STAGE_UNINITIALIZED), m_isMultithreading(false),
      m_scriptDebuggerPort(cinfo.scriptDebuggerPort()), m_baseTimestep(cinfo.baseTimestep()),
      m_simulationState(hkbWorldEnums::SIMULATION_STATE_UNINITIALIZED),
      m_accumulateMotionState(hkbWorldEnums::ACCUMULATE_MOTION_STATE_UNINITIALIZED)
{
    m_attachmentManager = new hkbAttachmentManager(m_physicsInterface.val());
    m_sharedEventQueue = new hkbSharedEventQueue;
    m_previousTimestep = -1.0f;
    if (m_enableMultithreadedUpdate)
        m_notifyListenersCriticalSection = new hkCriticalSection(0);
    else
        m_notifyListenersCriticalSection = 0;
    if (cinfo.useDefaultSceneModifiers())
    {
        hkbAttachmentSceneModifier *attachment = new hkbAttachmentSceneModifier;
        attachment->m_attachmentManager = m_attachmentManager;
        m_sceneModifiers.pushBack(attachment);
        attachment->removeReference();
        hkbDockingSceneModifier *docking = new hkbDockingSceneModifier;
        m_sceneModifiers.pushBack(docking);
        docking->removeReference();
        hkbCharacterControllerSceneModifier *controller = new hkbCharacterControllerSceneModifier;
        controller->m_physicsInterface = m_physicsInterface.val();
        controller->m_stepCharacterControllers = true;
        m_sceneModifiers.pushBack(controller);
        controller->removeReference();
        hkbFootIkSceneModifier *footIk = new hkbFootIkSceneModifier;
        m_sceneModifiers.pushBack(footIk);
        footIk->removeReference();
        hkbHandIkSceneModifier *handIk = new hkbHandIkSceneModifier;
        m_sceneModifiers.pushBack(handIk);
        handIk->removeReference();
        hkbRagdollSceneModifier *ragdoll = new hkbRagdollSceneModifier;
        ragdoll->m_physicsInterface = m_physicsInterface.val();
        m_sceneModifiers.pushBack(ragdoll);
        ragdoll->removeReference();
        hkbAttachmentFixupSceneModifier *attachmentFixup = new hkbAttachmentFixupSceneModifier;
        attachmentFixup->m_attachmentManager = m_attachmentManager;
        m_sceneModifiers.pushBack(attachmentFixup);
        attachmentFixup->removeReference();
        hkbHandIkFixupSceneModifier *handIkFixup = new hkbHandIkFixupSceneModifier;
        m_sceneModifiers.pushBack(handIkFixup);
        handIkFixup->removeReference();
    }
}
}   // namespace f4m_1418c0d80
