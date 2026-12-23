// src/f4staging/f4blk_140f10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x140f16020
namespace f4m_140f16020 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum TEMP_EFFECT_TYPE { };

// Only the fields and the virtual slot used by this function are named.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void UnknownVirtual8();   // placeholder slot
    virtual const void* GetRTTI() const;
    virtual void UnknownVirtual18();   // placeholder slot
    virtual void UnknownVirtual20();   // placeholder slot
    virtual void UnknownVirtual28();   // placeholder slot
    virtual void UnknownVirtual30();   // placeholder slot
    virtual void UnknownVirtual38();   // placeholder slot
    virtual void UnknownVirtual40();   // placeholder slot
    virtual void UnknownVirtual48();   // placeholder slot
    virtual void UnknownVirtual50();   // placeholder slot
    virtual void UnknownVirtual58();   // placeholder slot
    virtual void UnknownVirtual60();   // placeholder slot
    virtual void UnknownVirtual68();   // placeholder slot
    virtual void UnknownVirtual70();   // placeholder slot
    virtual void UnknownVirtual78();   // placeholder slot
    virtual void UnknownVirtual80();   // placeholder slot
    virtual void UnknownVirtual88();   // placeholder slot
    virtual void UnknownVirtual90();   // placeholder slot
    virtual void UnknownVirtual98();   // placeholder slot
    virtual void UnknownVirtualA0();   // placeholder slot
    virtual void UnknownVirtualA8();   // placeholder slot
    virtual void UnknownVirtualB0();   // placeholder slot
    virtual void UnknownVirtualB8();   // placeholder slot
    virtual void UnknownVirtualC0();   // placeholder slot
    virtual void UnknownVirtualC8();   // placeholder slot
    virtual void UnknownVirtualD0();   // placeholder slot
    virtual void UnknownVirtualD8();   // placeholder slot
    virtual void UnknownVirtualE0();   // placeholder slot
    virtual void UnknownVirtualE8();   // placeholder slot
    virtual void UnknownVirtualF0();   // placeholder slot
    virtual void UnknownVirtualF8();   // placeholder slot
    virtual void UnknownVirtual100();   // placeholder slot
    virtual void UnknownVirtual108();   // placeholder slot
    virtual void UnknownVirtual110();   // placeholder slot
    virtual void UnknownVirtual118();   // placeholder slot
    virtual void UnknownVirtual120();   // placeholder slot
    virtual void UnknownVirtual128();   // placeholder slot
    virtual void UnknownVirtual130();   // placeholder slot
    virtual void UnknownVirtual138();   // placeholder slot
    virtual void UnknownVirtual140();   // placeholder slot
    virtual void UnknownVirtual148();   // placeholder slot
    virtual void UnknownVirtual150();   // placeholder slot
    virtual bool Update(float afTime);
    virtual void UnknownVirtual160();   // placeholder slot
    virtual void UnknownVirtual168();   // placeholder slot
    virtual void UnknownVirtual170();   // placeholder slot
    virtual TEMP_EFFECT_TYPE GetType() const;   // slot 0x178; name guessed (BSTempEffect returns 7, this code tests 9)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint32_t uiEffectID;    // name guessed: the id the functor looks for
    uint32_t uiUnknown2C;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    void* pUnknownB8;       // meaning unknown
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace {
struct FindTempEffectFunctor {
    uint32_t uiEffectID;
    uint32_t uiUnknown04;        // compared with BSTempEffect +0x38; meaning unknown
    void* pUnknown08;            // compared with BSTempEffect +0xB8; meaning unknown
    BSTempEffect* pFound;

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (apEffect) {
            if (apEffect->uiEffectID == uiEffectID
                || (apEffect->GetType() == 9 && apEffect->uiUnknown38 == uiUnknown04 && apEffect->pUnknownB8 == pUnknown08))
                pFound = apEffect;
        }
        return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140f16020
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<FindTempEffectFunctor>(FindTempEffectFunctor& functor);
}   // namespace f4m_140f16020

// @f4 0x140f160e0
namespace f4m_140f160e0 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

enum TEMP_EFFECT_TYPE { };

// Only the fields and the virtual slot used by this function are named.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void UnknownVirtual8();   // placeholder slot
    virtual const void* GetRTTI() const;
    virtual void UnknownVirtual18();   // placeholder slot
    virtual void UnknownVirtual20();   // placeholder slot
    virtual void UnknownVirtual28();   // placeholder slot
    virtual void UnknownVirtual30();   // placeholder slot
    virtual void UnknownVirtual38();   // placeholder slot
    virtual void UnknownVirtual40();   // placeholder slot
    virtual void UnknownVirtual48();   // placeholder slot
    virtual void UnknownVirtual50();   // placeholder slot
    virtual void UnknownVirtual58();   // placeholder slot
    virtual void UnknownVirtual60();   // placeholder slot
    virtual void UnknownVirtual68();   // placeholder slot
    virtual void UnknownVirtual70();   // placeholder slot
    virtual void UnknownVirtual78();   // placeholder slot
    virtual void UnknownVirtual80();   // placeholder slot
    virtual void UnknownVirtual88();   // placeholder slot
    virtual void UnknownVirtual90();   // placeholder slot
    virtual void UnknownVirtual98();   // placeholder slot
    virtual void UnknownVirtualA0();   // placeholder slot
    virtual void UnknownVirtualA8();   // placeholder slot
    virtual void UnknownVirtualB0();   // placeholder slot
    virtual void UnknownVirtualB8();   // placeholder slot
    virtual void UnknownVirtualC0();   // placeholder slot
    virtual void UnknownVirtualC8();   // placeholder slot
    virtual void UnknownVirtualD0();   // placeholder slot
    virtual void UnknownVirtualD8();   // placeholder slot
    virtual void UnknownVirtualE0();   // placeholder slot
    virtual void UnknownVirtualE8();   // placeholder slot
    virtual void UnknownVirtualF0();   // placeholder slot
    virtual void UnknownVirtualF8();   // placeholder slot
    virtual void UnknownVirtual100();   // placeholder slot
    virtual void UnknownVirtual108();   // placeholder slot
    virtual void UnknownVirtual110();   // placeholder slot
    virtual void UnknownVirtual118();   // placeholder slot
    virtual void UnknownVirtual120();   // placeholder slot
    virtual void UnknownVirtual128();   // placeholder slot
    virtual void UnknownVirtual130();   // placeholder slot
    virtual void UnknownVirtual138();   // placeholder slot
    virtual void UnknownVirtual140();   // placeholder slot
    virtual void UnknownVirtual148();   // placeholder slot
    virtual void UnknownVirtual150();   // placeholder slot
    virtual bool Update(float afTime);
    virtual void UnknownVirtual160();   // placeholder slot
    virtual void UnknownVirtual168();   // placeholder slot
    virtual void UnknownVirtual170();   // placeholder slot
    virtual TEMP_EFFECT_TYPE GetType() const;   // slot 0x178; name guessed (BSTempEffect returns 7, this code tests 9)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint32_t uiEffectID;    // name guessed: the id the functor looks for
    uint32_t uiUnknown2C;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint32_t uiUnknown38;   // meaning unknown
    uint32_t uiUnknown3C;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    void* pUnknownB8;       // meaning unknown
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace {
struct FindTempEffectFunctor {
    uint32_t uiEffectID;
    uint32_t uiUnknown04;        // compared with BSTempEffect +0x38; meaning unknown
    void* pUnknown08;            // compared with BSTempEffect +0xB8; meaning unknown
    BSTempEffect* pFound;

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (apEffect) {
            if (apEffect->uiEffectID == uiEffectID
                || (apEffect->GetType() == 9 && apEffect->uiUnknown38 == uiUnknown04 && apEffect->pUnknownB8 == pUnknown08))
                pFound = apEffect;
        }
        return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (current != last) {
            eResult = functor(*current);
            if (eResult != BSContainer::kContinue)
                break;
            ++current;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140f160e0
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<FindTempEffectFunctor>(FindTempEffectFunctor& functor) const;
}   // namespace f4m_140f160e0

// @f4 0x140f161a0
namespace f4m_140f161a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual bool CanPop();                          // 53
    virtual bool MatchesTarget(const void* target); // 54
    virtual void Unk55();
    virtual void Pop();                             // 56
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace
{
    // Pops every effect that matches the functor's target.
    struct PopMatchingEffectsFunctor
    {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& entry)
        {
            BSTempEffect* effect = entry.m_pObject;
            if (effect && effect->CanPop() && effect->MatchesTarget(target))
            {
                effect->Pop();
            }
            return BSContainer::kContinue;
        }

        const void* target;
    };
}

class TempEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef NiPointer<BSTempEffect> value_type;

    struct const_iterator
    {
        const_iterator(const value_type* p) : ptr(p) {}
        const value_type& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }

        const value_type* ptr;
    };

    const_iterator begin() const
    {
        const value_type* first = 0;
        if (size)
            first = static_cast<const value_type*>(data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const value_type* last = 0;
        if (size)
            last = static_cast<const value_type*>(data) + size;
        return const_iterator(last);
    }

    BSContainer::ForEachResult FUN_140f161a0(PopMatchingEffectsFunctor& functor) const;
};
// Visits every effect in the array until the functor asks to stop.
BSContainer::ForEachResult TempEffectArray::FUN_140f161a0(PopMatchingEffectsFunctor& functor) const
{
    for (const NiPointer<BSTempEffect>& entry : *this)
    {
        if (functor(entry) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140f161a0

// @f4 0x140f16230
namespace f4m_140f16230 {
// A temporary effect attached to the process lists.  src: PDB 1.10.155
struct BSTempEffect {
    void** vtable;  // +0x00
};

// The closure that pushes the effects matching one effect.  src: PDB 1.10.155
struct PushMatchingEffectsFunctor {
    BSTempEffect* pEffect;  // +0x00
};

// BSTArray<T, Allocator>: the allocator's block first, the element count second.
// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

typedef bool(__fastcall* IsActiveFn)(BSTempEffect*);
typedef bool(__fastcall* MatchesFn)(BSTempEffect*, BSTempEffect*);
typedef void(__fastcall* PushFn)(BSTempEffect*);

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::PushMatchingEffectsFunctor>
// src: PC_PDB_2019 0x140f16230
__int64 FUN_140f16230(BSTArray<BSTempEffect*, BSTArrayHeapAllocator>* pArray,
                      PushMatchingEffectsFunctor* pFunctor)
{
    BSTempEffect** pBuffer = pArray->begin();
    BSTempEffect** pEnd = pArray->end();
    for (; pBuffer != pEnd; ++pBuffer) {
        BSTempEffect* pEffect = *pBuffer;
        if (pEffect != nullptr
            && ((IsActiveFn)pEffect->vtable[0x1a8 / 8])(pEffect)
            && ((MatchesFn)pEffect->vtable[0x1b0 / 8])(pEffect, pFunctor->pEffect)) {
            // The matching effect adds itself to the list the functor collects.
            BSTempEffect*& rPushedEffect = pEffect;
            ((PushFn)rPushedEffect->vtable[0x1b8 / 8])(rPushedEffect);
        }
    }
    return 1;
}
}   // namespace f4m_140f16230

// @f4 0x140f162c0
namespace f4m_140f162c0 {
// An object held by pointer in the array; the class is not identified yet.
class Unknown140f162c0Object {
public:
    virtual void Unk00();  // src: reasoned name
    virtual void Unk01();  // src: reasoned name
    virtual void Unk02();  // src: reasoned name
    virtual void Unk03();  // src: reasoned name
    virtual void Unk04();  // src: reasoned name
    virtual void Unk05();  // src: reasoned name
    virtual void Unk06();  // src: reasoned name
    virtual void Unk07();  // src: reasoned name
    virtual void Unk08();  // src: reasoned name
    virtual void Unk09();  // src: reasoned name
    virtual void Unk0A();  // src: reasoned name
    virtual void Unk0B();  // src: reasoned name
    virtual void Unk0C();  // src: reasoned name
    virtual void Unk0D();  // src: reasoned name
    virtual void Unk0E();  // src: reasoned name
    virtual void Unk0F();  // src: reasoned name
    virtual void Unk10();  // src: reasoned name
    virtual void Unk11();  // src: reasoned name
    virtual void Unk12();  // src: reasoned name
    virtual void Unk13();  // src: reasoned name
    virtual void Unk14();  // src: reasoned name
    virtual void Unk15();  // src: reasoned name
    virtual void Unk16();  // src: reasoned name
    virtual void Unk17();  // src: reasoned name
    virtual void Unk18();  // src: reasoned name
    virtual void Unk19();  // src: reasoned name
    virtual void Unk1A();  // src: reasoned name
    virtual void Unk1B();  // src: reasoned name
    virtual void Unk1C();  // src: reasoned name
    virtual void Unk1D();  // src: reasoned name
    virtual void Unk1E();  // src: reasoned name
    virtual void Unk1F();  // src: reasoned name
    virtual void Unk20();  // src: reasoned name
    virtual void Unk21();  // src: reasoned name
    virtual void Unk22();  // src: reasoned name
    virtual void Unk23();  // src: reasoned name
    virtual void Unk24();  // src: reasoned name
    virtual void Unk25();  // src: reasoned name
    virtual void Unk26();  // src: reasoned name
    virtual void Unk27();  // src: reasoned name
    virtual void Unk28();  // src: reasoned name
    virtual void Unk29();  // src: reasoned name
    virtual void Unk2A();  // src: reasoned name
    virtual void Unk2B();  // src: reasoned name
    virtual void Unk2C();  // src: reasoned name
    virtual void Unk2D();  // src: reasoned name
    virtual void Unk2E();  // src: reasoned name
    virtual int GetKind();  // src: reasoned name
    virtual void Unk30();  // src: reasoned name
    virtual void Unk31();  // src: reasoned name
    virtual void Unk32();  // src: reasoned name
    virtual void Unk33();  // src: reasoned name
    virtual void Unk34();  // src: reasoned name
    virtual void Unk35();  // src: reasoned name
    virtual void Unk36();  // src: reasoned name
    virtual void Unk37();  // src: reasoned name
    virtual void Unk38();  // src: reasoned name
    virtual void Unk39();  // src: reasoned name
    virtual void Unk3A();  // src: reasoned name
    virtual void Stop();  // src: reasoned name

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t ownerID;  // src: reasoned name
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}

    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last = 0;
        if (size) {
            last = static_cast<T*>(this->data) + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

// Stops every object of kind 9 or 10 in the array whose owner matches.
int FUN_140f162c0(BSTArray<Unknown140f162c0Object*, BSTArrayHeapAllocator>* objects, const uint32_t* ownerID)
{
    for (BSTArrayIterator<Unknown140f162c0Object*> it = objects->begin(), last = objects->end(); it != last; ++it) {
        Unknown140f162c0Object* object = *it;
        if (object && (object->GetKind() == 9 || object->GetKind() == 10) && object->ownerID == *ownerID) {
            object->Stop();
        }
    }
    return 1;
}
}   // namespace f4m_140f162c0

// @f4 0x140f16360
namespace f4m_140f16360 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f16360Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A reference-counted object returned by a temporary effect; its count sits at 0x08.  src: RTTI (NiRefObject)
class Unknown140f16360Object {
public:
    virtual ~Unknown140f16360Object();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

// A NiPointer<Unknown140f16360Object>.
class Unknown140f16360ObjectPtr {
public:
    Unknown140f16360ObjectPtr(Unknown140f16360Object* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }

    Unknown140f16360Object* object;
};

// A temporary visual effect.  src: RTTI (BSTempEffect)
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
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
    virtual void Unk2a();
    virtual void Unk2b();
    virtual Unknown140f16360Object* Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual int GetType();

    uint32_t refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    bool unk42;
};

// A NiPointer<BSTempEffect>.
class Unknown140f16360EffectPtr {
public:
    BSTempEffect* operator->() const { return object; }

    BSTempEffect* object;
};

// A position in the array.
class Unknown140f16360Iterator {
public:
    explicit Unknown140f16360Iterator(Unknown140f16360EffectPtr* item) : item(item) {}
    Unknown140f16360EffectPtr& operator*() const { return *item; }
    Unknown140f16360Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140f16360Iterator& other) const { return item != other.item; }

    Unknown140f16360EffectPtr* item;
};

// A BSTArray<NiPointer<Unknown140f16360Object>> on the heap allocator.
class Unknown140f16360ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(Unknown140f16360Object* const& item)
    {
        Unknown140f16360Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140f16360ObjectPtr));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown140f16360ObjectPtr*>(data) + index) Unknown140f16360ObjectPtr(item);
        }
    }
};

// The lambda's capture: the array, by reference.
struct Unknown140f16360Lambda {
    Unknown140f16360ObjectArray* objects;
};

// BSContainer::ForEachResult
enum Unknown140f16360Result {
    kStop = 0,
    kContinue = 1
};

// A BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140f16360
class Unknown140f16360Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f16360Iterator begin() const
    {
        Unknown140f16360EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown140f16360EffectPtr*>(data);
        }
        return Unknown140f16360Iterator(first);
    }
    Unknown140f16360Iterator end() const
    {
        Unknown140f16360EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140f16360EffectPtr*>(data) + size;
        }
        return Unknown140f16360Iterator(last);
    }

    // BSTArray<NiPointer<BSTempEffect>>::ForEach<lambda>  src: PC_PDB_2019 0x140f16360
    Unknown140f16360Result FUN_140f16360(const Unknown140f16360Lambda& functor) const;
};

// Collects the objects of the effects of type 5 that have the flag at 0x42 set.
Unknown140f16360Result Unknown140f16360Array::FUN_140f16360(const Unknown140f16360Lambda& functor) const
{
    for (auto& effect : *this) {
        if (effect->GetType() == 5 && effect->unk42) {
            Unknown140f16360Object* object = effect->Unk2c();
            if (object) {
                functor.objects->Add(object);
            }
        }
    }
    return kContinue;
}
}   // namespace f4m_140f16360

// @f4 0x140f16500
namespace f4m_140f16500 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_140f16450(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_140f16500(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_140f16450(owner->part, argument);
}
}   // namespace f4m_140f16500

// @f4 0x140f16570
namespace f4m_140f16570 {
struct CollisionObject;

struct CollisionObjectArray
{
    CollisionObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    CollisionObject** Begin() const { return !size ? 0 : entries; }
    CollisionObject** End() const { return !size ? 0 : entries + size; }
};

bool FUN_141da6e10(CollisionObject* object);

enum VisitResult { Stop, Continue };

struct CollisionVisitor
{
    bool* found;

    VisitResult Visit(CollisionObject* object) const
    {
        if (object && FUN_141da6e10(object))
            *found = true;
        return *found ? Stop : Continue;
    }
};

VisitResult FUN_140f16570(const CollisionObjectArray* objects, const CollisionVisitor& visitor)
{
    CollisionObject** current = objects->Begin();
    CollisionObject** end = objects->End();
    VisitResult result = Continue;
    for (; current != end; ++current)
    {
        result = visitor.Visit(*current);
        if (result != Continue)
            break;
    }
    return result;
}
}   // namespace f4m_140f16570

// @f4 0x140f16620
namespace f4m_140f16620 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual bool unknown168();
};

class Object
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t FUN_140f16620(Object* object, uint32_t* count)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        if ((*current)->unknown168())
            ++*count;
    }
    return 1;
}
}   // namespace f4m_140f16620

// @f4 0x140f16680
namespace f4m_140f16680 {
struct Slot;
struct Effect;
struct Functor;

struct Slot
{
    Effect* m0; // +0x0
};

struct Effect
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual unsigned char vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50(void*);
};

struct Functor
{
    void* m0; // +0x0
};

struct Array
{
    Slot** data;       // +0x0
    uint32_t capacity; // +0x8
    uint32_t reserved; // +0xc
    uint32_t size;     // +0x10
    bool empty() const { return size == 0; }
    Slot** begin() const { return empty() ? 0 : data; }
    Slot** end() const { return empty() ? 0 : data + size; }
};

int FUN_140f16680(Array* apArg1, Functor* apArg2)
{
    Slot* begin = (Slot*)apArg1->begin();
    Slot* end = (Slot*)apArg1->end();
    if (begin != end)
    {
        do
        {
            if (begin->m0->vf45() != 0)
            {
                begin->m0->vf50(apArg2->m0);
            }
            begin = (Slot*)((uint8_t*)begin + 8);
        } while (begin != end);
    }
    return 1;
}
}   // namespace f4m_140f16680

// @f4 0x140f166f0
namespace f4m_140f166f0 {
class BGSSaveGameBuffer {
public:
    void SaveDataEndian(const void* pData, unsigned int uiSize, unsigned int uiEndianSize, unsigned int uiFlags);
};

// BSTempEffect: only the virtual slots this function uses are named (0x168, 0x178, 0x180).
class BSTempEffect {
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk0A(); virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E();
    virtual void Unk0F(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18();
    virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D();
    virtual void Unk1E(); virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22();
    virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual void Initialize();                         // 28
    virtual void Attach();                             // 29
    virtual void Detach();                             // 2A
    virtual bool Update(float fTime);                  // 2B
    virtual void* Get3D() const;                       // 2C
    virtual bool GetManagerHandlesSaveLoad() const;    // 2D (0x168)
    virtual bool GetClearWhenCellIsUnloaded() const;   // 2E
    virtual unsigned int GetType() const;              // 2F (0x178)
    virtual void SaveGame(BGSSaveGameBuffer* pBuffer); // 30 (0x180)
};

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;

    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return IsEmpty() ? 0 : (T*)this->data; }
    iterator end() { return IsEmpty() ? 0 : (T*)this->data + QSize(); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
    struct SaveTempEffectVisitor {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& spEffect)
        {
            if (spEffect->GetManagerHandlesSaveLoad()) {
                unsigned int uiType = spEffect->GetType();
                pBuffer->SaveDataEndian(&uiType, 4, 4, 0);
                spEffect->SaveGame(pBuffer);
            }
            return BSContainer::Continue;
        }

        BGSSaveGameBuffer* pBuffer;
    };
}

// src: PC_PDB_2019 0x140f166f0
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<SaveTempEffectVisitor>(SaveTempEffectVisitor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    iterator pIter = begin();
    iterator pEnd = end();
    for (; pIter != pEnd; ++pIter) {
        eResult = functor(*pIter);
        if (eResult == BSContainer::Stop) {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_140f166f0

// @f4 0x140f167a0
namespace f4m_140f167a0 {
// The guarded body of the owner, immediately before its spin lock.
// src: reasoned name
struct LockedOwner {
    unsigned char unknown000[0xf8];
    unsigned char body[0x18];  // 0xf8
    BSSpinLock lock;           // 0x110
};

// Takes the lock.  src: traced callee
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t mode);
// Reloads the body from the new argument.  src: traced callee
extern "C" void FUN_140f16360(void* body, void* argument);

// Releases the lock, handing the owning-thread field to the last holder.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        FUN_1400244d0(lock, 0);
    }

    ~ScopedLock()
    {
        if (m_pLock)
            Unlock(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// Reloads the owner's body under its lock.  src: reasoned name
void FUN_140f167a0(LockedOwner* self, void* argument)
{
    ScopedLock guard(&self->lock);
    FUN_140f16360(&self->body, argument);
}
}   // namespace f4m_140f167a0

// @f4 0x140f16a00
namespace f4m_140f16a00 {
struct Registry;
struct RegistryEntry;

struct RecordOwner
{
    void* dispatch;
    void* recordManager;
    uint64_t recordFlags;
    Registry* registry;
};

struct RegistryKey
{
    uint64_t value;
};

extern uint32_t DAT_1458d0658;
extern long DAT_1458d065c;

RecordOwner* FUN_1403f74d0(uint32_t ownerId);
void FUN_1400244d0(uint32_t* ownerThread, int32_t spinCount);
void FUN_140f16450(Registry** registry, const RegistryKey* key);

void FUN_140f16a00(uint32_t ownerId, RegistryKey key)
{
    RecordOwner* owner = FUN_1403f74d0(ownerId);
    if (owner)
    {
        FUN_1400244d0(&DAT_1458d0658, 0);
        FUN_140f16450(&owner->registry, &key);
        const long depth = DAT_1458d065c;
        const long remaining = depth - 1;
        if (remaining == 0)
        {
            DAT_1458d0658 = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&DAT_1458d065c, remaining, depth);
        }
        else
        {
            _InterlockedDecrement(&DAT_1458d065c);
        }
    }
}
}   // namespace f4m_140f16a00

// @f4 0x140f16a70
namespace f4m_140f16a70 {
struct RecursiveLock
{
    volatile long ownerThread;
    volatile long depth;
};

void FUN_1400244d0(RecursiveLock* lock, uint32_t spins);

struct Record;

struct RecordList
{
    Record* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

void FUN_140f160e0(RecordList* list, const Record& record);

struct LockedRecords
{
    uint8_t recordState[0x118];
    RecordList records;
    RecursiveLock lock;
};

struct LockScope
{
    RecursiveLock* lock;

    void Enter(RecursiveLock& target)
    {
        lock = &target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->depth;
            const long remaining = depth - 1;
            if (!remaining)
            {
                lock->ownerThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

void FUN_140f16a70(LockedRecords* owner, const Record& record)
{
    LockScope scope;
    scope.Enter(owner->lock);
    FUN_140f160e0(&owner->records, record);
    scope.Leave();
}
}   // namespace f4m_140f16a70

// @f4 0x140f16c70
namespace f4m_140f16c70 {
struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

void FUN_141b10930(ReadWriteLock* lock);
void FUN_141b10bf0(ReadWriteLock* lock);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& target)
    {
        lock = &target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct EntryVisitor;
struct EntryMap;

struct SynchronizedEntries
{
    ReadWriteLock lock;
    uint64_t version;

    EntryMap* Entries() { return reinterpret_cast<EntryMap*>(this + 1); }

    void FUN_140f16c70(EntryVisitor* visitor);
};

void FUN_140f16910(EntryMap* entries, EntryVisitor* const& visitor);

void SynchronizedEntries::FUN_140f16c70(EntryVisitor* visitor)
{
    ReadScope scope;
    scope.Enter(lock);
    EntryVisitor* callback = visitor;
    FUN_140f16910(Entries(), callback);
    scope.Leave();
}
}   // namespace f4m_140f16c70

// @f4 0x140f16cb0
namespace f4m_140f16cb0 {
class LockedKeyCollection;
class KeyTable140f16cb0;

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_140f16820(KeyTable140f16cb0* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_140f16cb0(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    FUN_141b10930(lock);

    const uintptr_t requestedKey = key;
    KeyTable140f16cb0* table = reinterpret_cast<KeyTable140f16cb0*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    FUN_140f16820(table, &requestedKey);

    if (lock) {
        FUN_141b10bf0(lock);
    }
}
}   // namespace f4m_140f16cb0

// @f4 0x140f16cf0
namespace f4m_140f16cf0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
int FUN_140f19130(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int FUN_140f16cf0(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    FUN_1400244d0(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = FUN_140f19130(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f16cf0

// @f4 0x140f16d90
namespace f4m_140f16d90 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
int FUN_140f19450(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int FUN_140f16d90(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    FUN_1400244d0(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = FUN_140f19450(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f16d90

// @f4 0x140f16e30
namespace f4m_140f16e30 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
  NiPoint3A operator-(const NiPoint3A &other) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long references;
  void release() throw() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};
struct TESForm {
  virtual ~TESForm();
  char formData[0x18];
};
struct TESObjectREFR : TESForm, BSHandleRefObject {
  char referenceState[0x90];
  NiPoint3A angle, position;
};
struct Actor : TESObjectREFR {};
struct ActorPtr {
  Actor *ptr;
  ActorPtr(Actor *actor) : ptr(actor) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~ActorPtr() throw() {
    if (ptr)
      ptr->release();
  }

private:
  ActorPtr(const ActorPtr &);
  ActorPtr &operator=(const ActorPtr &);
};
struct ActorHandle {
  unsigned value;
};
extern bool FUN_140023740(ActorHandle &, Actor *&) throw();
extern Actor *DAT_145aa4388;
struct ActorHandles : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  const ActorHandle *begin() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data);
  }
  const ActorHandle *end() const {
    return empty() ? 0 : static_cast<ActorHandle *>(data) + size;
  }
};
struct ProcessLists {
  char processTimersAndFlags[0x40];
  ActorHandles highActors;
};
struct ActorPredicate {
  virtual ~ActorPredicate();
  virtual bool accepts(Actor *) const throw();
};
struct CollectedActors;
struct RetainedActor {
  Actor *ptr;
};
// The collection consumes the retained argument on both success and failure.
extern unsigned int FUN_140f14710(CollectedActors *,
                                  RetainedActor *actor) throw();
struct ActorSearch {
  CollectedActors *output;
  const ActorPredicate *predicate;
  void consider(Actor *const &actor) const throw() {
    Actor *tested = actor;
    if (predicate->accepts(tested)) {
      RetainedActor owned;
      if (tested)
        _InterlockedIncrement(&tested->references);
      owned.ptr = actor;
      FUN_140f14710(output, &owned);
    }
  }
};
void FUN_140f16e30(ProcessLists &lists, const NiPoint3 &center, float radius,
                   ActorSearch &search) {
  for (ActorHandle handle : lists.highActors) {
    Actor *resolved = 0;
    FUN_140023740(handle, resolved);
    Actor *current = resolved;
    if (current) {
      float distance = (current->position - NiPoint3A(center)).lengthSquared();
      if (!(distance >= radius * radius) &&
          search.predicate->accepts(current)) {
        _InterlockedIncrement(&current->references);
        RetainedActor selected;
        current = resolved;
        selected.ptr = current;
        FUN_140f14710(search.output, &selected);
      }
      current->release();
    }
  }
  Actor *player = DAT_145aa4388;
  float distance = (player->position - NiPoint3A(center)).lengthSquared();
  if (!(distance >= radius * radius)) {
    ActorPtr selected(player);
    search.consider(selected.ptr);
  }
}
}   // namespace f4m_140f16e30
