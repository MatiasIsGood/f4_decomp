// src/f4staging/f4blk_140810000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14081f9e0
namespace f4m_14081f9e0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    void* data;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

struct GraphPointer {
    __forceinline GraphPointer() : object(0) {}
    __forceinline ~GraphPointer() {
        NiRefObject* current = object;
        if (current) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                delete current;
            }
        }
    }
    NiRefObject* object;
};

struct VariableRequest {
    __forceinline VariableRequest(const BSFixedString& name, const float& value) : name(name), value(value), result(true) {}

    BSFixedString name;
    float value;
    bool result;
};

void FUN_14081edf0(NiRefObject* graph, VariableRequest& request);

class GraphHolder {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool GetGraph(GraphPointer& out);

    bool FUN_14081f9e0(const BSFixedString& name, const float& value);
};

// Sets a float graph variable; returns whether it succeeded.
bool GraphHolder::FUN_14081f9e0(const BSFixedString& name, const float& value) {
    bool result = false;
    GraphPointer graph;
    if (GetGraph(graph)) {
        VariableRequest request(name, value);
        FUN_14081edf0(graph.object, request);
        result = request.result;
    }
    return result;
}
}   // namespace f4m_14081f9e0

// @f4 0x14081fa80
namespace f4m_14081fa80 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

class BSAnimationGraphManager {
public:
    virtual void DeleteThis(uint32_t flags) = 0;

    volatile long refCount;

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }
};

struct BSTSmartPointer_14081fa80 {
    BSAnimationGraphManager* ptr;

    BSTSmartPointer_14081fa80() : ptr(0) {}
    ~BSTSmartPointer_14081fa80() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
};

struct SetGraphVariableFunctor_14081fa80 {
    SetGraphVariableFunctor_14081fa80(const BSFixedString& arVariable, const NiPoint3& arValue)
        : variable(arVariable), value(arValue), result(true) {}

    BSFixedString variable;
    NiPoint3 value;
    bool result;
};

void FUN_14081eef0(BSAnimationGraphManager* manager, SetGraphVariableFunctor_14081fa80& functor);

class IAnimationGraphManagerHolder {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer_14081fa80& arOut) const = 0;

private:
    template <class T>
    bool SetGraphVariableHelper(const BSFixedString& arVariable, const T& arValue);
};

// src: PC_PDB_2019 0x14081fa80
template <>
bool IAnimationGraphManagerHolder::SetGraphVariableHelper<NiPoint3>(const BSFixedString& arVariable,
                                                                    const NiPoint3& arValue) {
    bool result = false;
    BSTSmartPointer_14081fa80 spmanager;
    if (GetAnimationGraphManagerImpl(spmanager)) {
        SetGraphVariableFunctor_14081fa80 setFunctor(arVariable, arValue);
        FUN_14081eef0(spmanager.ptr, setFunctor);
        result = setFunctor.result;
    }
    return result;
}
}   // namespace f4m_14081fa80

// @f4 0x14081fb30
namespace f4m_14081fb30 {
// src: PC_PDB_2019 0x14081fb30
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    const char* pData;
};

class NiQuaternion
{
public:
    float w, x, y, z;
};

namespace AnimationSystemUtils {
template <class T> struct SetGraphVariableFunctor
{
    SetGraphVariableFunctor(const BSFixedString& asName, const T& aValue) : sName(asName), kValue(aValue), bResult(true) {}
    BSFixedString sName;  // +0x00
    T kValue;             // +0x08
    bool bResult;         // +0x18
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    volatile long iRefCount; // +0x08
    BSContainer::ForEachResult FUN_14081f000(AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion>& arFunctor); // ForEachAnimationGraph<SetGraphVariableFunctor<NiQuaternion> >
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const; // slot 4
private:
    template <class T> bool SetGraphVariableHelper(const BSFixedString& asName, const T& aValue);
public:
    void Instantiate(const BSFixedString& a, const NiQuaternion& b) { SetGraphVariableHelper(a, b); }
};

template <class T> bool IAnimationGraphManagerHolder::SetGraphVariableHelper(const BSFixedString& asName, const T& aValue)
{
    bool bResult = false;
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    if (GetAnimationGraphManagerImpl(spmanager))
    {
        AnimationSystemUtils::SetGraphVariableFunctor<T> setFunctor(asName, aValue);
        spmanager->FUN_14081f000(setFunctor);
        bResult = setFunctor.bResult;
    }
    return bResult;
}

template bool IAnimationGraphManagerHolder::SetGraphVariableHelper<NiQuaternion>(const BSFixedString&, const NiQuaternion&);
}   // namespace f4m_14081fb30

// @f4 0x14081fbe0
namespace f4m_14081fbe0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source);
    ~BSFixedString();
private:
    const char* m_data;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    ~BSTSmartPointer()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            delete pointer;
    }
    T* operator->() const { return m_pointer; }
private:
    T* m_pointer;
};
namespace AnimationSystemUtils
{
    template <class T>
    struct SetGraphVariableFunctor
    {
        BSFixedString variable;
        T value;
        bool success;
    };
}
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    volatile long m_refCount;
    template <class Functor> void ForEachAnimationGraph(Functor& functor);
};
class IAnimationGraphManagerHolder
{
    template <class T>
    bool SetGraphVariableHelper(const BSFixedString& arVariable, const T& arValue);
};

// src: PC_PDB_2019 0x14081fbe0
template <>
bool IAnimationGraphManagerHolder::SetGraphVariableHelper<bool>(const BSFixedString& arVariable,
                                                               const bool& arValue)
{
    typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ManagerPointer;
    typedef bool (*GetManager)(IAnimationGraphManagerHolder*, ManagerPointer&);
    bool result = false;
    ManagerPointer spmanager;
    const GetManager* methods = *reinterpret_cast<const GetManager* const*>(this);
    if (methods[4](this, spmanager))
    {
        AnimationSystemUtils::SetGraphVariableFunctor<bool> setFunctor = {arVariable, arValue, true};
        spmanager->ForEachAnimationGraph(setFunctor);
        result = setFunctor.success;
    }
    return result;
}
}   // namespace f4m_14081fbe0

// @f4 0x14081fd60
namespace f4m_14081fd60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
bool FUN_141626b00(void* entry, uint64_t first, uint64_t second);

struct Owner_14081fd60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct Query_14081fd60 {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope_14081fd60 {
    ContextScope_14081fd60(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_14081fd60() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Locker_14081fd60 {
    Locker_14081fd60(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_14081fd60()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_14081fd60(Owner_14081fd60* self, Query_14081fd60* query)
{
    ContextScope_14081fd60 context(0x73);
    Locker_14081fd60 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        void* entry = entries[index];
        if (entry) {
            query->result = FUN_141626b00(entry, query->first, query->second);
        }
    }
}
}   // namespace f4m_14081fd60

// @f4 0x14081fe30
namespace f4m_14081fe30 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
bool FUN_141626b20(void* entry, uint64_t first, uint64_t second);

struct Owner_14081fd60_14081fe30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct Query_14081fd60_14081fe30 {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope_14081fd60_14081fe30 {
    ContextScope_14081fd60_14081fe30(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_14081fd60_14081fe30() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Locker_14081fd60_14081fe30 {
    Locker_14081fd60_14081fe30(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_14081fd60_14081fe30()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_14081fe30(Owner_14081fd60_14081fe30* self, Query_14081fd60_14081fe30* query)
{
    ContextScope_14081fd60_14081fe30 context(0x73);
    Locker_14081fd60_14081fe30 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        void* entry = entries[index];
        if (entry) {
            query->result = FUN_141626b20(entry, query->first, query->second);
        }
    }
}
}   // namespace f4m_14081fe30

// @f4 0x14081ff00
namespace f4m_14081ff00 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
bool FUN_141626af0(void* entry, uint64_t first, uint64_t second);

struct Owner_14081fd60_14081ff00 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct Query_14081fd60_14081ff00 {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope_14081fd60_14081ff00 {
    ContextScope_14081fd60_14081ff00(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_14081fd60_14081ff00() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Locker_14081fd60_14081ff00 {
    Locker_14081fd60_14081ff00(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_14081fd60_14081ff00()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_14081ff00(Owner_14081fd60_14081ff00* self, Query_14081fd60_14081ff00* query)
{
    ContextScope_14081fd60_14081ff00 context(0x73);
    Locker_14081fd60_14081ff00 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        void* entry = entries[index];
        if (entry) {
            query->result = FUN_141626af0(entry, query->first, query->second);
        }
    }
}
}   // namespace f4m_14081ff00

// @f4 0x14081ffd0
namespace f4m_14081ffd0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
void FUN_140802730(void* target, uint64_t* entry);

struct Owner_140804e60_14081ffd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* heapEntries;
        uint64_t localEntries[1];
    };
    uint32_t entryCount;
    uint32_t unk54;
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    BSSpinLock lock;
    uint64_t unkD0;
    uint32_t currentIndex;
};

struct ContextScope_140804e60_14081ffd0 {
    ContextScope_140804e60_14081ffd0(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope_140804e60_14081ffd0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Locker_140804e60_14081ffd0 {
    Locker_140804e60_14081ffd0(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~Locker_140804e60_14081ffd0()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void FUN_14081ffd0(Owner_140804e60_14081ffd0* self, void* target)
{
    ContextScope_140804e60_14081ffd0 context(0x73);
    Locker_140804e60_14081ffd0 locker(&self->lock);
    uint32_t index = self->currentIndex;
    if (index < self->entryCount) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->heapEntries;
        FUN_140802730(target, &entries[index]);
    }
}
}   // namespace f4m_14081ffd0
