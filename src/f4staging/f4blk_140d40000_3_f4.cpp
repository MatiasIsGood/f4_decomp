// src/f4staging/f4blk_140d40000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d43200
namespace f4m_140d43200 {
struct Cell {
    uint8_t pad0[0x44];
    uint8_t state;
};

struct ObjectRef {
    void** vtable;
    uint8_t pad8[0xb0];
    Cell* cell;
    uint8_t padc0[0x4a];
    uint8_t flag;
};

struct RefIterator {
    ObjectRef** ptr;

    RefIterator(ObjectRef** p) : ptr(p) {}
    ~RefIterator() {}

    bool operator!=(const RefIterator& other) const {
        return ptr != other.ptr;
    }

    RefIterator& operator++() {
        ++ptr;
        return *this;
    }

    ObjectRef*& operator*() const {
        return *ptr;
    }
};

struct RefArray {
    ObjectRef** data;
    uint8_t pad8[0x8];
    uint32_t size;

    bool empty() const { return size == 0; }
    RefIterator begin() const { return RefIterator(empty() ? 0 : data); }
    RefIterator end() const { return RefIterator(empty() ? 0 : data + size); }
};

static inline bool AlwaysTrue() {
    return true;
}

extern uint32_t DAT_145aa4258;
extern void FUN_1403dcdc0(RefArray* arr, uint32_t index, uint32_t count);
extern void FUN_1403dc690(RefArray* arr, uint32_t index, uint32_t count);

void FUN_140d43200(RefArray* arr, void*, bool removeFast) {
    RefIterator it = arr->begin();
    while (AlwaysTrue() && it != arr->end()) {
        if (*it && (((void* (*)(ObjectRef*))(*it)->vtable[0x460 / 8])(*it) != 0 || (*it)->flag == 1) && (*it)->cell) {
            if ((*it)->cell->state == 8) {
                ++DAT_145aa4258;
            }
            ++it;
        } else {
            uint32_t index = (uint32_t)(it.ptr - arr->data);
            if (removeFast) {
                FUN_1403dcdc0(arr, index, 1);
                if (arr->empty()) {
                    it.ptr = 0;
                } else {
                    it.ptr = arr->data + index;
                }
            } else {
                FUN_1403dc690(arr, index, 1);
                if (arr->empty()) {
                    it.ptr = 0;
                } else {
                    it.ptr = arr->data + index;
                }
            }
        }
    }
}
}   // namespace f4m_140d43200

// @f4 0x140d43940
namespace f4m_140d43940 {
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::FindStartingWorld>
// src: PC_PDB_2019 0x140d43940
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const char* apString) throw();
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
    void* pData;
};

class TESForm
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetFormEditorID() const throw(); // slot 58 (+0x1d0)
};

template <class T> class Array_140d43940 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : (T*)data; }
    T* end() { return size == 0 ? NULL : (T*)data + size; }
};

namespace {
struct FindStartingWorld
{
    TESForm* pWorld;
    BSFixedString kName;
    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        BSFixedString kEditorID;
        kEditorID = apForm->GetFormEditorID();
        if (kEditorID == kName)
        {
            pWorld = apForm;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }
};
}

class TESDataHandler
{
public:
    char pad[0x68];
    Array_140d43940<TESForm*> formArrays[0x80]; // +0x68
    template <class F> void ForEachFormOfType(int aeType, F& arFunctor);
};

template <class F> void TESDataHandler::ForEachFormOfType(int aeType, F& arFunctor)
{
    Array_140d43940<TESForm*>& arr = formArrays[aeType];
    for (TESForm** it = arr.begin(), **last = arr.end(); it != last; ++it)
    {
        if (*it)
        {
            if (arFunctor(*it) == BSContainer::kStop)
                break;
        }
    }
}

template void TESDataHandler::ForEachFormOfType<FindStartingWorld>(int, FindStartingWorld&);
}   // namespace f4m_140d43940

// @f4 0x140d43a50
namespace f4m_140d43a50 {
// src: PC_PDB_2019 0x140d43a50

class NiRefObject
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    virtual void Unused();
    virtual void DeleteThis();

    volatile long m_refCount;
};

class PlayerCharacter
{
public:
    unsigned char m_reserved[0x20];
    NiRefObject m_refObject;
};

template <class T>
class NiPointer
{
public:
    NiPointer(NiPointer const& aCopy)
    {
        T* pObject = aCopy.mpObject;
        if (pObject)
            pObject->m_refObject.IncRefCount();

        mpObject = pObject;
    }

    ~NiPointer()
    {
        if (mpObject)
            mpObject->m_refObject.DecRefCount();
    }

    T* mpObject;
};

class PlayerRegionState;

template <class T>
class BSTSingletonSDMOpStaticBuffer
{
public:
    template <class Arg>
    static T* Create(Arg aArg);
};

template <class T, template <class> class Op>
class BSTSingletonSDM
{
public:
    template <class Arg>
    static void InitSDM(Arg aArg);
};

extern PlayerRegionState* DAT_1458d3300;

template <class T, template <class> class Op>
template <class Arg>
void BSTSingletonSDM<T, Op>::InitSDM(Arg aArg)
{
    Arg pArg = aArg;

    if (!DAT_1458d3300)
        DAT_1458d3300 = Op<T>::Create(pArg);
}

template void BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer>::InitSDM<NiPointer<PlayerCharacter> >(
    NiPointer<PlayerCharacter>);
}   // namespace f4m_140d43a50
