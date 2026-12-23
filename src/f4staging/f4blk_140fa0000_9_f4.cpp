// src/f4staging/f4blk_140fa0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140fa9d90
namespace f4m_140fa9d90 {
extern "C"
{
    extern __declspec(thread) int32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce04;
}

class MemoryManagerAutoContext
{
public:
    explicit MemoryManagerAutoContext(int32_t aiContext)
        : m_iPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aiContext;
    }

    ~MemoryManagerAutoContext()
    {
        DAT_146a8c9c0 = m_iPrevious;
    }

private:
    int32_t m_iPrevious;
};

template <unsigned int BITS, unsigned int GEN>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_uiHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return m_uiHandle == arOther.m_uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arOther) const { return m_uiHandle != arOther.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arValue) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
        {
            if (static_cast<const T*>(data)[i] == arValue)
            {
                uiFound = i;
            }
        }
        return uiFound;
    }

    void Add(const T& arValue)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            new (&static_cast<T*>(data)[uiIndex]) T(arValue);
        }
    }
};

template <typename T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <typename T, template <typename> class Op = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM
{
public:
    uint8_t m_pad;
};

class TESObjectREFR
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t uiRefCount;
    uint32_t pad2C;

    bool HasRefCount() const { return (uiRefCount & 0x3ff) != 0; }
};

class Explosion : public TESObjectREFR
{
public:
    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void Add(Explosion* apExplosion);

        BSSpinLock ManagerLock;
        BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;
    };
};

// src: PC_PDB_2019 0x140fa9d90
void Explosion::Manager::Add(Explosion* apExplosion)
{
    MemoryManagerAutoContext context(0x5d);
    if (apExplosion)
    {
        BSAutoLock<BSSpinLock> lock(ManagerLock);
        if (apExplosion->HasRefCount())
        {
            BSPointerHandle<Explosion> hCreated = BSPointerHandleManagerInterface<Explosion, HandleManager>::CreateHandle(apExplosion);
            BSPointerHandle<Explosion> hHandle(hCreated);
            if (hHandle.m_uiHandle != DAT_1438cce04)
            {
                if (listData.Find(hHandle) == 0xFFFFFFFF)
                {
                    listData.Add(hHandle);
                }
            }
        }
    }
}
}   // namespace f4m_140fa9d90

// @f4 0x140fa9ed0
namespace f4m_140fa9ed0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const unsigned DAT_1438cce04;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned next) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = next; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : id(other.id) {}
    explicit BSPointerHandle(unsigned value) { id.value = value; }
    static BSPointerHandle FromPointer(T* object);
    bool operator==(const BSPointerHandle& other) const { return id.value == other.id.value; }
    Handle id;
};

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

class Explosion {
public:
    class Manager {
    public:
        void Remove(Explosion* apExplosion);
    private:
        void RemoveAtChecked(unsigned index);
        struct HandleList : BSTArrayHeapAllocator, BSTArrayBase {};
        char singleton;
        BSSpinLock ManagerLock;
        HandleList listData;
    };

    unsigned GetRefCount() const {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x28) & 0x3ff;
    }
};

template <class T, class Handle>
BSPointerHandle<T, Handle> BSPointerHandle<T, Handle>::FromPointer(T* object) {
    if (!object->GetRefCount())
        return BSPointerHandle(DAT_1438cce04);
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
}

struct FindExplosion {
    Explosion* target;
    bool operator()(BSPointerHandle<Explosion> current) const {
        return BSPointerHandle<Explosion>::FromPointer(target) == current;
    }
};

// src: PC_PDB_2019 0x140fa9ed0
void Explosion::Manager::Remove(Explosion* apExplosion)
{
    ScopedMemoryContext context(0x5d);
    if (apExplosion) {
        BSAutoLock<BSSpinLock> guard(ManagerLock);
        const unsigned count = listData.size;
        unsigned found = ~0u;
        FindExplosion search = { apExplosion };
        for (unsigned i = 0; i < count && found == ~0u; ++i) {
            if (search(static_cast<const BSPointerHandle<Explosion>*>(listData.data)[i]))
                found = i;
        }
        if (found < listData.size)
            RemoveAtChecked(found);
    }
}
}   // namespace f4m_140fa9ed0
