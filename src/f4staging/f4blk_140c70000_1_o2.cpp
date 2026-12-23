// src/f4staging/f4blk_140c70000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140c71070
namespace f4m_140c71070 {
class TESObjectREFR;

void FUN_140c70fb0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c71070();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c71070()
{
    unk18++;
    FUN_140c70fb0(this);
    unk18--;
}
}   // namespace f4m_140c71070

// @f4 0x140c71090
namespace f4m_140c71090 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};
class EffectItem;
class MagicItem;

// src: PC_PDB_2019 (class name).  Reasoned fields: the spell and the effect item.
class ActiveEffect {
public:
    uint8_t unk00[0x48];
    MagicItem* pSpell;
    EffectItem* pEffect;
};

// Counts effect items until one matches.  Reasoned class: the base the keyword search derives from.
class EffectItemMatchFunctor {
public:
    virtual ~EffectItemMatchFunctor();
    virtual void Reset();
    virtual bool Match(EffectItem* apEffect);

    BSContainer::ForEachResult operator()(EffectItem* apEffect)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (Match(apEffect)) {
            iFoundIndex = iIndex;
            result = BSContainer::Stop;
        } else {
            ++iIndex;
        }
        return result;
    }

    int iFoundIndex;
    unsigned int uiUnk0C;
    int iIndex;
    void* pUnk18;
};

// src: PC_PDB_2019 (class and field names)
class FindEffectKeywordOnTargetFunctor : public EffectItemMatchFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (arspEffect) {
            result = EffectItemMatchFunctor::operator()(arspEffect->pEffect);
            if (result == BSContainer::Stop) {
                pSpell = arspEffect->pSpell;
            }
        }
        return result;
    }

    MagicItem* pSpell;
};

// src: PC_PDB_2019 0x140c71090
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(FindEffectKeywordOnTargetFunctor&);
}   // namespace f4m_140c71090

// @f4 0x140c71150
namespace f4m_140c71150 {
class TESObjectREFR;

void FUN_140c71090(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c71150();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c71150()
{
    unk18++;
    FUN_140c71090(this);
    unk18--;
}
}   // namespace f4m_140c71150

// @f4 0x140c71170
namespace f4m_140c71170 {
class MagicItem;
class Effect
{
public:
    bool MatchesReferenceEffectSetting() const;
};
class EffectItem
{
public:
    bool IsUsageMonitorEffect();
};

class ActiveEffect
{
public:
    char pad00[0x48];
    MagicItem* pSpell;          // 0x48
    EffectItem* pEffect;        // 0x50
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class IsSpellTargetFunctor
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& aEffect)
    {
        ActiveEffect* effect = aEffect.pPtr;
        bFound = effect && effect->pSpell == pCheckSpell && !effect->pEffect->IsUsageMonitorEffect();
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    MagicItem* pCheckSpell;
    bool bFound;
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);

    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

typedef BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ActiveEffectArray;

// src: PC_PDB_2019 0x140c71170
template <>
template <>
BSContainer::ForEachResult ActiveEffectArray::ForEach<IsSpellTargetFunctor>(IsSpellTargetFunctor& functor)
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* it = begin();
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (it != last)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140c71170

// @f4 0x140c71210
namespace f4m_140c71210 {
class TESObjectREFR;

void FUN_140c71170(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c71210();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c71210()
{
    unk18++;
    FUN_140c71170(this);
    unk18--;
}
}   // namespace f4m_140c71210

// @f4 0x140c71230
namespace f4m_140c71230 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};
namespace MagicSystem {
    enum SpellType {
        kSpellType_Spell = 0
    };
}

// src: PC_PDB_2019 (class and member names).  GetSpellType is the 104th virtual function.
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual MagicSystem::SpellType GetSpellType() const;
};

// src: PC_PDB_2019 (class name).  Reasoned fields: the spell, and the inactive flag.
class ActiveEffect {
public:
    bool IsInactive() const { return ((uiFlags >> 18) & 1) != 0; }

    uint8_t unk00[0x48];
    MagicItem* pSpell;
    uint8_t unk50[0x84 - 0x50];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and field names)
class IsSpellTypeTargetFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        bFound = arspEffect && arspEffect->pSpell && arspEffect->pSpell->GetSpellType() == eSpellType &&
                 !arspEffect->IsInactive();
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    MagicSystem::SpellType eSpellType;
    bool bFound;
};

// src: PC_PDB_2019 0x140c71230
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(IsSpellTypeTargetFunctor&);
}   // namespace f4m_140c71230

// @f4 0x140c712e0
namespace f4m_140c712e0 {
class TESObjectREFR;

void FUN_140c71230(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c712e0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c712e0()
{
    unk18++;
    FUN_140c71230(this);
    unk18--;
}
}   // namespace f4m_140c712e0

// @f4 0x140c71300
namespace f4m_140c71300 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;
};
class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 (class and member names)
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: the keyword form follows the form data.
class EffectSettingBase {
public:
    virtual ~EffectSettingBase();

    uint8_t unk08[0x48 - 0x08];
};

class EffectSetting : public EffectSettingBase, public BGSKeywordForm {};

// src: PC_PDB_2019 (class and member names).  Reasoned field: the item that cast the effect.
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    void Dispel(bool abForce);

    uint8_t unk00[0x48];
    void* pSource;
};

// Dispels every other effect whose base effect has the current keyword.  src: PC_PDB_2019 (class and field names)
class KeywordDispelFunctor {
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
    {
        if (arspEffect && arspEffect->pSource != spThisEffect->pSource && arspEffect->QEffectSetting() &&
            arspEffect->QEffectSetting()->HasKeyword(pCurrentKeyword, nullptr)) {
            arspEffect->Dispel(true);
        }
        return BSContainer::Continue;
    }

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spThisEffect;
    BGSKeyword* pCurrentKeyword;
};

// src: PC_PDB_2019 0x140c71300
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach(KeywordDispelFunctor&);
}   // namespace f4m_140c71300

// @f4 0x140c713a0
namespace f4m_140c713a0 {
class TESObjectREFR;

void FUN_140c71300(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c713a0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c713a0()
{
    unk18++;
    FUN_140c71300(this);
    unk18--;
}
}   // namespace f4m_140c713a0

// @f4 0x140c713c0
namespace f4m_140c713c0 {
struct ScanEntry
{
    uint8_t unk00[0x48];
    void* owner;         // 48
    uint8_t unk50[0x36];
    uint8_t flags;       // 86
};

struct ScanContext
{
    uint8_t unk00[0x18];
    void* owner;  // 18

    void FUN_140c72b60(ScanEntry** entry);
};

struct ScanEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ScanEntry** begin()
    {
        ScanEntry** first = 0;
        if (size)
            first = static_cast<ScanEntry**>(data);
        return first;
    }
    ScanEntry** end()
    {
        ScanEntry** last = 0;
        if (size)
            last = static_cast<ScanEntry**>(data) + size;
        return last;
    }
};

// Hands every entry owned by the context's owner and not yet flagged to the context.
int FUN_140c713c0(ScanEntryArray* entries, ScanContext* context)
{
    for (ScanEntry*& entry : *entries)
    {
        if (entry && entry->owner == context->owner && !(entry->flags & 1))
            context->FUN_140c72b60(&entry);
    }
    return 1;
}
}   // namespace f4m_140c713c0

// @f4 0x140c71440
namespace f4m_140c71440 {
class TESObjectREFR;

void FUN_140c713c0(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c71440();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c71440()
{
    unk18++;
    FUN_140c713c0(this);
    unk18--;
}
}   // namespace f4m_140c71440

// @f4 0x140c71460
namespace f4m_140c71460 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6fa00(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71460(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6fa00(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71460

// @f4 0x140c714a0
namespace f4m_140c714a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6fa90(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c714a0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6fa90(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c714a0

// @f4 0x140c714e0
namespace f4m_140c714e0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6fb70(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c714e0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6fb70(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c714e0

// @f4 0x140c71520
namespace f4m_140c71520 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6fc00(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71520(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6fc00(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71520

// @f4 0x140c71560
namespace f4m_140c71560 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6fca0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71560(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6fca0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71560

// @f4 0x140c715a0
namespace f4m_140c715a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6fd80(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c715a0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6fd80(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c715a0

// @f4 0x140c715e0
namespace f4m_140c715e0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6fe10(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c715e0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6fe10(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c715e0

// @f4 0x140c71620
namespace f4m_140c71620 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6fed0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71620(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6fed0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71620

// @f4 0x140c71660
namespace f4m_140c71660 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c6ff70(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71660(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c6ff70(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71660

// @f4 0x140c716a0
namespace f4m_140c716a0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70010(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c716a0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70010(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c716a0

// @f4 0x140c716e0
namespace f4m_140c716e0 {
struct Target_140c716e0
{
    char pad00[0x18];
    uint8_t depth;              // 0x18
};

class Source_140c716e0
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual Target_140c716e0* GetTarget();   // 0x38
};

void FUN_140c700e0(Target_140c716e0* target, void* argument);

// Runs FUN_140c700e0 on the source's target with its nesting depth raised for the duration of the call.
void FUN_140c716e0(Source_140c716e0* source, void* argument)
{
    Target_140c716e0* target = source->GetTarget();
    if (target)
    {
        ++target->depth;
        FUN_140c700e0(target, argument);
        --target->depth;
    }
}
}   // namespace f4m_140c716e0

// @f4 0x140c71720
namespace f4m_140c71720 {
// The object returned by the virtual lookup: a pointer-bearing record with a
// one-byte use count at offset 0x18.  src: disassembly / vtable layout
struct GuardRecord {
    void* entries;
    void* end;
    void* storage;
    uint8_t useCount;   // +0x18
};

void FUN_140c70190(GuardRecord* record, void* arg);

// An interface whose 8th virtual method (slot at vtable +0x38) performs the
// lookup.  src: vtable slot from the indirect call
struct LookupInterface {
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual GuardRecord* findRecord(void* arg) = 0;  // +0x38
};

void FUN_140c71720(LookupInterface* self, void* arg)
{
    GuardRecord* record = self->findRecord(arg);
    if (record) {
        ++record->useCount;
        FUN_140c70190(record, arg);
        --record->useCount;
    }
}
}   // namespace f4m_140c71720

// @f4 0x140c71760
namespace f4m_140c71760 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70220(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71760(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70220(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71760

// @f4 0x140c717a0
namespace f4m_140c717a0 {
// The object a query returns: a byte-nesting counter at +0x18.
// src: reasoned name (call site; byte at +0x18)
struct ScriptTarget {
    uint8_t pad00[0x18];  // 0x00
    uint8_t nesting;      // 0x18
};

// The querying object's vtable; the query entry is at +0x38.
// src: reasoned name (call site)
struct ScriptQueryVtbl {
    uint8_t pad00[0x38];                                              // 0x00
    ScriptTarget* (__fastcall* query)(void* self, void* argument);     // 0x38
};

struct ScriptQuery {
    ScriptQueryVtbl* vtbl;  // 0x00
};

extern "C" void FUN_140c70320(ScriptTarget* target, void* argument);

// Runs the query and, when it returns a target, brackets the follow-up call
// with the target's nesting counter.  src: reasoned name (call site; see
// FUN_140c70320)
void ScriptQuery_Invoke(ScriptQuery* self, void* argument)
{
    ScriptTarget* target = self->vtbl->query(self, argument);
    if (target) {
        ++target->nesting;
        FUN_140c70320(target, argument);
        --target->nesting;
    }
}
}   // namespace f4m_140c717a0

// @f4 0x140c717e0
namespace f4m_140c717e0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c703b0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c717e0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c703b0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c717e0

// @f4 0x140c71820
namespace f4m_140c71820 {
// One entry in a notification list. The class interface is only known up to the
// slot that this unit calls.
class Entry {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual void Apply(float value, bool visible);
};

// The list that owns the entries, together with its reentrancy counter.
struct EntryList {
    Entry** data;
    uint32_t capacity;
    uint32_t unused0C;
    uint32_t size;
    uint32_t unused14;
    uint8_t updating;

    Entry** begin() { return size == 0 ? 0 : data; }
    Entry** end() { return size == 0 ? 0 : data + size; }
};

// The object that hands out the list through a virtual accessor.
class EntryProvider {
public:
    virtual void Entry00();
    virtual void Entry01();
    virtual void Entry02();
    virtual void Entry03();
    virtual void Entry04();
    virtual void Entry05();
    virtual void Entry06();
    virtual EntryList* List();
};

// Applies a zero value, visible, to every entry of the provider's list while marking the list as updating.
void FUN_140c71820(EntryProvider* provider)
{
    EntryList* list = provider->List();
    if (!list)
        return;

    ++list->updating;

    Entry** it = list->begin();
    Entry** last = list->end();
    for (; it != last; ++it)
    {
        Entry* entry = *it;
        if (entry)
            entry->Apply(0.0f, true);
    }

    --list->updating;
}
}   // namespace f4m_140c71820

// @f4 0x140c71890
namespace f4m_140c71890 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70550(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71890(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70550(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71890

// @f4 0x140c718d0
namespace f4m_140c718d0 {
struct ResolvedTarget140c718d0;

struct TargetSource140c718d0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ResolvedTarget140c718d0* GetTarget();
};

void FUN_140c70640(ResolvedTarget140c718d0* target, void* arg);

// Forwards the argument to the source's target, if it has one.
void FUN_140c718d0(TargetSource140c718d0* source, void* arg)
{
    ResolvedTarget140c718d0* target = source->GetTarget();
    if (target)
        FUN_140c70640(target, arg);
}
}   // namespace f4m_140c718d0

// @f4 0x140c71900
namespace f4m_140c71900 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70720(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71900(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70720(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71900

// @f4 0x140c71940
namespace f4m_140c71940 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70810(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71940(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70810(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71940

// @f4 0x140c71980
namespace f4m_140c71980 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c708b0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71980(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c708b0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71980

// @f4 0x140c719c0
namespace f4m_140c719c0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70980(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c719c0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70980(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c719c0

// @f4 0x140c71a00
namespace f4m_140c71a00 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70a40(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71a00(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70a40(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71a00

// @f4 0x140c71a40
namespace f4m_140c71a40 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70ae0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71a40(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70ae0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71a40

// @f4 0x140c71a80
namespace f4m_140c71a80 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70b70(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71a80(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70b70(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71a80

// @f4 0x140c71ac0
namespace f4m_140c71ac0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70c60(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71ac0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70c60(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71ac0

// @f4 0x140c71b00
namespace f4m_140c71b00 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70d30(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71b00(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70d30(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71b00

// @f4 0x140c71b40
namespace f4m_140c71b40 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70e10(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71b40(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70e10(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71b40

// @f4 0x140c71b80
namespace f4m_140c71b80 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70eb0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71b80(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70eb0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71b80

// @f4 0x140c71bc0
namespace f4m_140c71bc0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c70fb0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71bc0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c70fb0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71bc0

// @f4 0x140c71c00
namespace f4m_140c71c00 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c71090(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71c00(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c71090(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71c00

// @f4 0x140c71c40
namespace f4m_140c71c40 {
struct IsSpellTargetFunctor;

// BSTArray<...>::ForEach<IsSpellTargetFunctor>: walks the effect array.
void FUN_140c71170(__int64 aiArray, __int64 aiFunc);

// The effect array: heap block, then the element count.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectsArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Active effect array plus the iteration guard.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectList
{
    ActiveEffectsArray activeEffects;
    unsigned __int8 ucIterating;
};

// Magic target interface: only GetActiveEffectList (slot 7) is used here.  src: PDB 1.10.155
class MagicTarget
{
public:
    virtual ~MagicTarget() = 0;
    virtual bool AddTarget(void* apData) = 0;
    virtual void* GetTargetStatsObject() = 0;
    virtual bool MagicTargetIsActor() = 0;
    virtual bool IsInvulnerable() const = 0;
    virtual void InvalidateCommandedActorEffect(void* apEffect) = 0;
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
};

// MagicTarget::ForEachActiveEffect<IsSpellTargetFunctor>  src: PDB 1.10.155
void FUN_140c71c40(MagicTarget* apTarget, IsSpellTargetFunctor& arFunc)
{
    ActiveEffectList* pEffectList = apTarget->GetActiveEffectList();
    if (pEffectList != nullptr)
    {
        ++pEffectList->ucIterating;
        FUN_140c71170(reinterpret_cast<__int64>(pEffectList), reinterpret_cast<__int64>(&arFunc));
        --pEffectList->ucIterating;
    }
}
}   // namespace f4m_140c71c40

// @f4 0x140c71c80
namespace f4m_140c71c80 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c71230(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71c80(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c71230(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71c80

// @f4 0x140c71cc0
namespace f4m_140c71cc0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c71300(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71cc0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c71300(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71cc0

// @f4 0x140c71d00
namespace f4m_140c71d00 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c713c0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c71d00(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c713c0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c71d00

// @f4 0x140c71d40
namespace f4m_140c71d40 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* FUN_14008a430(Owner* owner);
void* FUN_140098fd0(Owner* owner);
void FUN_140c706b0(void* target, Output* output);
void FUN_140c6e170(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void FUN_140c71d40(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = FUN_14008a430(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                FUN_140c706b0(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = FUN_140098fd0(owner);
        }
        FUN_140c6e170(output, value);
    }
}
}   // namespace f4m_140c71d40

// @f4 0x140c71df0
namespace f4m_140c71df0 {
extern "C" bool FUN_140568cd0(void* self, uint32_t type);
extern "C" void FUN_140c71300(void* self, void* arg);

struct Cls_140c71df0 {
    uint8_t unk00[0x10];
    void** items;
    uint32_t count;
};

struct Arg_140c71df0 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_140c71df0(Cls_140c71df0* self, Arg_140c71df0* arg)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->items[i];
            if (item != nullptr && FUN_140568cd0(item, 0x12)) {
                void* p = arg->unk00;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58) != nullptr) {
                    arg->unk08 = item;
                    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58);
                    void** vtbl = *reinterpret_cast<void***>(q);
                    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[7])(q);
                    if (r != nullptr) {
                        ++*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x18);
                        FUN_140c71300(r, arg);
                        --*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x18);
                    }
                }
            }
            ++i;
        } while (i < self->count);
    }

    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[7])(self);
    if (r != nullptr && FUN_140568cd0(r, 0x12)) {
        void* p = arg->unk00;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58) != nullptr) {
            arg->unk08 = r;
            void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x58);
            void** vtbl2 = *reinterpret_cast<void***>(q);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[7])(q);
            if (r2 != nullptr) {
                ++*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r2) + 0x18);
                FUN_140c71300(r2, arg);
                --*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r2) + 0x18);
            }
        }
    }
}
}   // namespace f4m_140c71df0

// @f4 0x140c71ee0
namespace f4m_140c71ee0 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_140c73040(PointerArray* array, uint32_t index, uint32_t count);

bool FUN_140c71ee0(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        FUN_140c73040(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_140c71ee0

// @f4 0x140c71f50
namespace f4m_140c71f50 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_140c73040(PointerArray* array, uint32_t index, uint32_t count);

bool FUN_140c71f50(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        FUN_140c73040(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_140c71f50

// @f4 0x140c71fc0
namespace f4m_140c71fc0 {
class SortedArray;
class SortedObject;

extern int32_t FUN_140c6f8b0(const SortedArray* entries, SortedObject* const& entry);
extern void FUN_140c72e20(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t FUN_140c71fc0(SortedArray* entries, SortedObject* const& entry)
{
    const int32_t index = FUN_140c6f8b0(entries, entry);
    if (index != -1)
        FUN_140c72e20(entries, index, entry);
    return index;
}
}   // namespace f4m_140c71fc0
