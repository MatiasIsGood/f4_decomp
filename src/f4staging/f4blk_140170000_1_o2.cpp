// src/f4staging/f4blk_140170000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>

// @f4 0x1401710c0
namespace f4m_1401710c0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSSoundHandle
{
public:
    bool Release(bool abImmediate);
    unsigned int uiSoundID;
    bool bAssumeSuccess;
    unsigned int eState;
};

// The game's RefAnimSounds is in an anonymous namespace, which cannot be named in a matching symbol.
namespace AnimAudio
{
    // src: reasoned names (a sound handle after a 4-byte id)
    struct AnimSound
    {
        unsigned int uiEventID;
        BSSoundHandle kHandle;
    };

    class RefAnimSounds
    {
    public:
        // RefAnimSounds::StopAllSounds
        void FUN_1401710c0();

        BSTHashMap<unsigned int, AnimSound*, BSTDefaultScatterTable> kSounds;
    };

    // src: PC_PDB_2019 0x1401710c0
    void RefAnimSounds::FUN_1401710c0()
    {
        for (BSTHashMap<unsigned int, AnimSound*, BSTDefaultScatterTable>::const_iterator it = kSounds.begin(), itEnd = kSounds.end(); it != itEnd; ++it)
            it->kValue->kHandle.Release(true);
    }
}
}   // namespace f4m_1401710c0

// @f4 0x140171220
namespace f4m_140171220 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140171220(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140171220

// @f4 0x140171270
namespace f4m_140171270 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140171270(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140171270

// @f4 0x1401712e0
namespace f4m_1401712e0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1401712e0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401712e0

// @f4 0x140171340
namespace f4m_140171340 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140171340(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140171340

// @f4 0x140171380
namespace f4m_140171380 {
struct SceneObject;

struct FixedString
{
    const char* text;
};

struct RefAttachTechniqueInput
{
    const void* methods;
    SceneObject* source;
    SceneObject* target;
    uint32_t state;
    void* attachment;
    void* attachmentNode;
    void* attachmentState;
    uint32_t attachmentFlags;
    FixedString attachPoint;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(FixedString* target, const char* text);
void FUN_141b41ed0(FixedString* target, const FixedString* source);
void FUN_141cc0a90(RefAttachTechniqueInput* input);
void FUN_142b57d10();
int FUN_142936bcc(void (*cleanup)());

void FUN_140171380(RefAttachTechniqueInput* input)
{
    input->attachment = 0;
    input->attachmentNode = 0;
    input->attachmentState = 0;
    input->attachmentFlags = 0;

    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }

    FUN_141b41ed0(&input->attachPoint, &DAT_1458d4170);
    FUN_141cc0a90(input);
}
}   // namespace f4m_140171380

// @f4 0x1401713f0
namespace f4m_1401713f0 {
// The thread-local dword at TLS offset 0x9C0; the slot the guard swaps.
// src: reasoned name (DAT_146a8c9c0 is the .tls template slot)
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// Saves the thread marker and replaces it for the object's lifetime.
// src: reasoned name (the engine's scoped thread value)
struct ScopedThreadValue {
    uint32_t saved;  // 0x00

    explicit ScopedThreadValue(uint32_t value)
    {
        uint32_t* address = &DAT_146a8c9c0;
        saved = *address;
        *address = value;
    }

    ~ScopedThreadValue()
    {
        DAT_146a8c9c0 = saved;
    }
};

// The four class-family registrations, bound by address.
// src: traced callees (each installs a vtable and a factory)
extern "C" void FUN_140171f30();
extern "C" void FUN_140172010();
extern "C" void FUN_140172100();
extern "C" void FUN_1401751c0();

// Runs the four registrations under thread marker 0x5C.
// src: reasoned name (bootstrap of the particle/geometry/node/technique classes)
void FUN_1401713f0()
{
    ScopedThreadValue guard(0x5c);

    FUN_140171f30();
    FUN_140172010();
    FUN_140172100();
    FUN_1401751c0();
}
}   // namespace f4m_1401713f0

// @f4 0x140171450
namespace f4m_140171450 {
// src: reasoned name

void FUN_140176230();
void* FUN_141cc0c10();

void* FUN_140171450()
{
    FUN_140176230();
    return FUN_141cc0c10();
}
}   // namespace f4m_140171450

// @f4 0x140171550
namespace f4m_140171550 {
extern "C" bool FUN_140171780(void* input, void* functor);
extern "C" void FUN_1428108a0(void* scene, void* node, bool b1, bool b2);
extern "C" bool FUN_1427d25f0(void* node, bool force);

extern "C" char DAT_142c5a9b0;
extern "C" void* DAT_146721b70;

struct Node
{
    void* vptr;
    char gap08[0x20];
    void* f28;
    char gap30[0xd4];
    unsigned __int64 flags108;
};

struct Holder
{
    char gap00[8];
    Node* f08;
    Node* f10;
};

struct IObj
{
    void** vptr;
};

inline void Call1e8(IObj* obj, void* arg)
{
    typedef void (__cdecl* Fn)(IObj*, void*);
    ((Fn)obj->vptr[0x1e8 / 8])(obj, arg);
}

inline void* Call30(IObj* obj)
{
    typedef void* (__cdecl* Fn)(IObj*);
    return ((Fn)obj->vptr[0x30 / 8])(obj);
}

inline bool Beam(Node* node)
{
    unsigned char low = (unsigned char)(node->flags108 >> 0xe);
    return (low & 1) != 0;
}

bool FUN_140171550(Holder* holder)
{
    struct Functor { void* vptr; } functor;
    functor.vptr = &DAT_142c5a9b0;
    FUN_140171780(holder, &functor);

    if (holder->f08 && holder->f10 && holder->f10->f28)
        Call1e8((IObj*)holder->f08, holder->f10);

    void* fade = (holder->f10 && Beam(holder->f10)) ? Call30((IObj*)holder->f10) : 0;

    void* scene = DAT_146721b70;
    if (scene && fade)
        FUN_1428108a0(scene, fade, true, true);

    if (holder->f08 && Beam(holder->f08))
    {
        void* node = Call30((IObj*)holder->f08);
        if (node)
            FUN_1427d25f0(node, false);
    }
    return true;
}
}   // namespace f4m_140171550

// @f4 0x140171610
namespace f4m_140171610 {
extern unsigned __int64 DAT_146721b70;

struct BSXFlags;
struct NiNode;
struct ShadowSceneNode;

extern "C" BSXFlags* FUN_141cadef0(void* apObject);
extern "C" bool FUN_140408660(void* apObject);
extern "C" void FUN_140173200(void* apObject, void* apVisitor);
extern "C" void FUN_1403f5fa0(NiNode* apNode);
extern "C" void FUN_1403f62f0(NiNode* apNode, bool aMaster);

// NiAVObject vtable: IsNode_2 is the fifth virtual (src: reasoned).
struct NiAVObject {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual NiNode* IsNode_2() { return nullptr; }
};

struct BSXFlags {
    char pad0[0x18];
    int m_iValue;
};

struct AttachLightsVisitor {
    ShadowSceneNode** ppssn;
};

// BGSAttachTechniques::AddLightsAndAddonNodes  // src: PDB 1.10.155
void BGSAttachTechniques_AddLightsAndAddonNodes(NiAVObject* apAttaching)
{
    if (apAttaching == nullptr)
        return;

    bool bAddNodes = true;
    bool bAttachLights = true;
    BSXFlags* pFlags = FUN_141cadef0(apAttaching);
    if (pFlags != nullptr)
    {
        unsigned int value = (unsigned int)pFlags->m_iValue;
        bAttachLights = ((unsigned char)(value >> 0xb) & 1) != 0;
        bAddNodes = ((unsigned char)(value >> 4) & 1) != 0;
    }
    if (bAttachLights)
    {
        if (FUN_140408660(apAttaching))
        {
            ShadowSceneNode* pssn = (ShadowSceneNode*)DAT_146721b70;
            if (pssn != nullptr)
            {
                AttachLightsVisitor visitor;
                visitor.ppssn = &pssn;
                FUN_140173200(apAttaching, &visitor);
            }
        }
    }
    if (bAddNodes)
    {
        NiNode* pNode = apAttaching->IsNode_2();
        if (pNode != nullptr)
        {
            FUN_1403f5fa0(pNode);
            FUN_1403f62f0(pNode, false);
        }
    }
}
}   // namespace f4m_140171610

// @f4 0x1401716c0
namespace f4m_1401716c0 {
// src: PC_PDB_2019 0x1401716c0
namespace BGSAttachTechniquesUtil
{
void ConvertSpecialCharacters(const char* apInput, char* apOutput)
{
    size_t len = strlen(apInput);
    unsigned int outIdx = 0;
    for (unsigned int i = 0; i < len; ++i)
    {
        switch (apInput[i])
        {
        case ' ':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'S';
            apOutput[outIdx++] = 'P';
            apOutput[outIdx++] = 'C';
            apOutput[outIdx++] = '%';
            break;
        case '[':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'L';
            apOutput[outIdx++] = 'B';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = '%';
            break;
        case ']':
            apOutput[outIdx++] = '%';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = 'B';
            apOutput[outIdx++] = 'R';
            apOutput[outIdx++] = '%';
            break;
        default:
            apOutput[outIdx++] = apInput[i];
            break;
        }
    }
    apOutput[outIdx] = '\0';
}
}
}   // namespace f4m_1401716c0

// @f4 0x140171d20
namespace f4m_140171d20 {
// src: RTTI
class BGSParticleArrayAttach {
public:
    class ClearEmitterPolicy {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Finish();
    };
};

struct ParticleAttachmentContext {
    char base[0x10];
    void* emitterArray;
};

extern void FUN_1401733a0(void*, BGSParticleArrayAttach::ClearEmitterPolicy**);

bool FUN_140171d20(BGSParticleArrayAttach*, ParticleAttachmentContext* context)
{
    BGSParticleArrayAttach::ClearEmitterPolicy policy;
    BGSParticleArrayAttach::ClearEmitterPolicy* active = &policy;
    FUN_1401733a0(context->emitterArray, &active);
    active->Finish();
    return true;
}
}   // namespace f4m_140171d20

// @f4 0x140171f30
namespace f4m_140171f30 {
extern "C" void FUN_142936bcc(void* self);
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_141cc0b30(void* a, void* b);

extern "C" uint32_t DAT_1458d44f8;
extern "C" void* DAT_1458d44f0;
extern "C" uint8_t DAT_1458d4500;
extern "C" uint8_t DAT_142b58870;
extern "C" uint8_t DAT_142b58820;
extern "C" uint8_t DAT_142c5aa28;

extern "C" void FUN_140171f30()
{
    uint32_t flags = DAT_1458d44f8;
    if ((flags & 1) == 0) {
        DAT_1458d44f8 = flags | 1;
        DAT_1458d44f0 = &DAT_142c5aa28;
        FUN_142936bcc(&DAT_142b58870);
        flags = DAT_1458d44f8;
    }
    if ((flags & 2) == 0) {
        DAT_1458d44f8 = flags | 2;
        FUN_141b41d40(&DAT_1458d4500, "PArrayOnHand");
        FUN_142936bcc(&DAT_142b58820);
    }
    FUN_141cc0b30(&DAT_1458d4500, &DAT_1458d44f0);
}
}   // namespace f4m_140171f30

// @f4 0x140171fb0
namespace f4m_140171fb0 {
namespace BGSHavokGeometryAttach
{
    struct AttachPolicy
    {
        virtual void unknown000();
    };
}

extern "C" void (*DAT_142c5aac0)(BGSHavokGeometryAttach::AttachPolicy* object);

void FUN_140171fb0(void* context)
{
    BGSHavokGeometryAttach::AttachPolicy policy;
    DAT_142c5aac0(&policy);
}
}   // namespace f4m_140171fb0

// @f4 0x140171fe0
namespace f4m_140171fe0 {
extern const void* const DAT_142c5aad0[];
struct DetachPolicy_140171fe0 { const void* const* vtable; };
extern void (*DAT_142c5aad8)(DetachPolicy_140171fe0* p);
void RunDetachPolicy_140171fe0(void* self) { DetachPolicy_140171fe0 p; p.vtable = DAT_142c5aad0; DAT_142c5aad8(&p); }
}   // namespace f4m_140171fe0
