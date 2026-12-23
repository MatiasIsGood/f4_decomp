// src/f4staging/f4blk_1400b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1400b7040
namespace f4m_1400b7040 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400b7040(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400b7040

// @f4 0x1400b7090
namespace f4m_1400b7090 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400b7090(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400b7090

// @f4 0x1400b7100
namespace f4m_1400b7100 {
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

int FUN_1400b7100(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1400b7100

// @f4 0x1400b7160
namespace f4m_1400b7160 {
struct S { uint8_t* flag; void* obj; };
int FUN_1400b7160(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[4])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}
}   // namespace f4m_1400b7160

// @f4 0x1400b71a0
namespace f4m_1400b71a0 {
// The class vtable.  src: RTTI (??_7ExtraAnimGraphManager@@6B@)
extern "C" void* DAT_142c53110[];

// The reference-counted object held by the argument.  src: reasoned name
struct RefCounted {
    uint8_t m_pad00[8];
    volatile long m_lCount;   // +0x08
};

// The argument record.  src: reasoned name
struct Arg {
    RefCounted* m_pRef;   // +0x00
};

// The extra animation graph manager.  src: RTTI (ExtraAnimGraphManager)
struct ExtraAnimGraphManager {
    void* m_pVTable;          // +0x00
    uint64_t m_uField08;      // +0x08
    uint16_t m_uField10;      // +0x10
    uint8_t m_ucField12;      // +0x12
    uint8_t m_pad13[5];
    RefCounted* m_pField18;   // +0x18
    uint32_t m_uField20;      // +0x20
    uint8_t m_ucField24;      // +0x24
    uint8_t m_pad25[3];
};

// Initialises the manager.  src: RTTI (ExtraAnimGraphManager)
ExtraAnimGraphManager* FUN_1400b71a0(ExtraAnimGraphManager* self, Arg* arg)
{
    void** pVTable = &self->m_pVTable;
    self->m_ucField12 = 0x10;
    *pVTable = DAT_142c53110;
    self->m_uField08 = 0;
    self->m_uField10 = 0;
    self->m_pField18 = arg->m_pRef;
    if (arg->m_pRef)
        _InterlockedIncrement(&arg->m_pRef->m_lCount);
    self->m_uField20 = 0;
    self->m_ucField24 = 0;
    return self;
}
}   // namespace f4m_1400b71a0

// @f4 0x1400b7250
namespace f4m_1400b7250 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1400b7250_34 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

bool FUN_1400b7250(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == value101)) {
        if (!(value61 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value61)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2) = value61;
        if (!(value101 == 0)) {
            const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value101)->value));
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value101);
                reinterpret_cast<DispatchInterface1400b7250_34*>(value101)->Invoke(1);
            }
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg2);
    return value561 != static_cast<uint64_t>(0);
}
}   // namespace f4m_1400b7250

// @f4 0x1400b72a0
namespace f4m_1400b72a0 {
struct RefCounted_1400b72a0
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct Holder_1400b72a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_1400b72a0* object;   
};

void FUN_1400b72a0(Holder_1400b72a0* holder, RefCounted_1400b72a0** source)
{
    RefCounted_1400b72a0* incoming = *source;
    RefCounted_1400b72a0* previous = holder->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_1400b72a0

// @f4 0x1400b76a0
namespace f4m_1400b76a0 {
extern "C" {

}

// src: reasoned name
void SetEntryFlagByType(void* owner, uint32_t type, uint8_t flag)
{
    uint8_t* object = static_cast<uint8_t*>(owner);
    for (uint32_t index = 0; index < *reinterpret_cast<uint32_t*>(object + 0x30); ++index) {
        uint8_t* entry = (*reinterpret_cast<uint8_t***>(object + 0x20))[index];
        if (entry && entry[0x24] == type) {
            entry[0x27] = flag;
        }
    }
}
}   // namespace f4m_1400b76a0

// @f4 0x1400b76f0
namespace f4m_1400b76f0 {
// src: PC_PDB_2019 type names and layouts
namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
enum CAUSE_OF_DEATH : int;
}

class BGSObjectInstance;
class TESForm;

// src: modding community
class BSFixedString {
    const char* data; // src: modding community
};

// src: modding community
class BSExtraData {
public:
    virtual ~BSExtraData();

private:
    BSExtraData* next; // src: modding community
    unsigned short flags; // src: PC_PDB_2019 SetFlags
};

// src: PC_PDB_2019 array type and allocator
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned name for the index of the first matching element
    template <class Predicate>
    unsigned int FindIndex(const Predicate& matches) const
    {
        const unsigned int notFound = static_cast<unsigned int>(-1);
        unsigned int foundIndex = notFound;
        for (unsigned int index = 0; index < this->size && foundIndex == notFound; index++) {
            if (matches((*this)[index])) {
                foundIndex = index;
            }
        }
        return foundIndex;
    }

    const T& operator[](size_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 layout
class DismemberedLimb {
public:
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectArray;
    BSFixedString DismemberRoot;
    float fOffset;
    unsigned char cLimb;
    bool bLimbExploded;
    bool bObjectArrayIdentical;
    bool bLimbRemoved;
    bool bDisintegrationEffect;
};

// src: PC_PDB_2019 layout
class ExtraDismemberedLimbs : public BSExtraData {
public:
    DismemberedLimb* GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;

private:
    unsigned short sLimbs;
    unsigned short AppliedTo3D;
    bool bEaten;
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> DismemberedLimbs;
    TESForm* pDeathObject;
    BGSBodyPartDefs::CAUSE_OF_DEATH eCauseofDeath;
    BGSBodyPartDefs::LIMB_ENUM eLastHitLimb;
};

namespace {
// src: reasoned name for the limb index predicate
struct MatchesLimb {
    BGSBodyPartDefs::LIMB_ENUM limbType;

    bool operator()(const DismemberedLimb* limb) const
    {
        return limb && limb->cLimb == limbType;
    }
};
}

// src: PC_PDB_2019 0x1400b76f0
DismemberedLimb* ExtraDismemberedLimbs::GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const
{
    const MatchesLimb matches = {aeLimb};
    const unsigned int foundIndex = DismemberedLimbs.FindIndex(matches);
    return foundIndex < DismemberedLimbs.size ? DismemberedLimbs[foundIndex] : nullptr;
}
}   // namespace f4m_1400b76f0

// @f4 0x1400b7760
namespace f4m_1400b7760 {
struct Item {
    uint8_t pad0[0x24];
    uint8_t flag24;
    uint8_t flag25;
};

struct List {
    uint8_t pad0[0x20];
    Item** data;
    uint8_t pad28[0x8];
    uint32_t count;

    bool Check();
};

bool List::Check()
{
    Item** it = 0;
    if (count != 0)
        it = data;
    Item** end = 0;
    if (count != 0)
        end = data + count;
    for (; it != end; ++it) {
        if ((*it)->flag24 == 0 && (*it)->flag25 != 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1400b7760

// @f4 0x1400b77a0
namespace f4m_1400b77a0 {
// Compares the payloads of two entries.  src: traced callee
extern "C" bool FUN_1400cc0d0(void* left, void* right);

// One entry's payload: a key at +0x18 and four tag bytes at +0x24.
// src: reasoned name
struct EntryPayload {
    char pad00[0x18];
    uint64_t key18;    // +0x18
    char pad20[4];
    uint8_t tag24;     // +0x24
    uint8_t tag25;     // +0x25
    uint8_t tag26;     // +0x26
    uint8_t tag27;     // +0x27
};

// The object compared: a form word, its entry pointers and the entry count.
// src: reasoned name
struct EntryList {
    char pad00[0x18];
    uint16_t form18;         // +0x18
    char pad1a[6];
    EntryPayload** items20;  // +0x20
    char pad28[8];
    uint32_t count30;        // +0x30
};

// Reports whether two entry lists hold the same entries in the same order.
// src: reasoned name
bool FUN_1400b77a0(EntryList* left, EntryList* right)
{
    if (right->form18 != left->form18)
        return false;

    uint32_t count = left->count30;
    if (right->count30 != count)
        return false;

    uint32_t i = 0;
    if (count != 0) {
        EntryPayload** pb = right->items20;
        EntryPayload** pa = left->items20;
        for (; i < count; ++i) {
            EntryPayload* a = pa[i];
            EntryPayload* b = pb[i];

            if (a->tag24 != b->tag24)
                return false;
            if (a->tag25 != b->tag25)
                return false;
            if (a->tag26 != b->tag26)
                return false;
            if (a->tag27 != b->tag27)
                return false;
            if (a->key18 != b->key18)
                return false;
            if (!FUN_1400cc0d0(a, b))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1400b77a0

// @f4 0x1400b7860
namespace f4m_1400b7860 {
struct FixedString;

struct BoneArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct BoneArrayCount
{
    uint32_t count;
};

struct ExtraCulledBone
{
    const void* vtable;
    void* next;
    uint16_t flags;
    uint8_t type;
    BoneArrayStorage storage;
    BoneArrayCount length;

    ExtraCulledBone* FUN_1400b7860(const FixedString& nodeName, const FixedString& boneName);
};

extern const void* const DAT_142c52048[];
BoneArrayStorage* FUN_141b10fd0(BoneArrayStorage* storage);
BoneArrayCount* FUN_141b10d00(BoneArrayCount* count);
uint32_t FUN_1400cb300(BoneArrayStorage* storage, const FixedString& nodeName, const FixedString& boneName);

ExtraCulledBone* ExtraCulledBone::FUN_1400b7860(const FixedString& nodeName, const FixedString& boneName)
{
    type = 0xc1;
    next = 0;
    flags = 0;
    vtable = DAT_142c52048;
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&length);
    FUN_1400cb300(&storage, nodeName, boneName);
    return this;
}
}   // namespace f4m_1400b7860

// @f4 0x1400b78e0
namespace f4m_1400b78e0 {
extern "C" char DAT_142c52048[];
extern "C" char DAT_142c4bdf0[];
extern "C" void FUN_1400aac60(void* p);
struct S { void* vtbl; };
void FUN_1400b78e0(S* self) {
    self->vtbl = DAT_142c52048;
    FUN_1400aac60((char*)self + 0x18);
    self->vtbl = DAT_142c4bdf0;
}
}   // namespace f4m_1400b78e0

// @f4 0x1400b7920
namespace f4m_1400b7920 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    const char* m_pData;   // +0x00

    bool operator==(const BSFixedString& aRhs) const { return m_pData == aRhs.m_pData; }
};

// src: PC_PDB_2019 (BSTTuple<A,B>)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return ((T*)data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return ((const T*)data)[auiIndex]; }

    // Forwarding references: Add(arCulledBoneC, arParentBoneC) deduces
    // T1 = T2 = BSFixedString const&, which is what the game's decorated name
    // (??$Add@AEBVBSFixedString@@AEBV1@@…) records.
    template <class A, class B>
    unsigned int Add(A&& aA, B&& aB);
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData {
public:
    virtual void Unk00();
    uint8_t m_pad008[0x10];   // to +0x18
};

// src: PC_PDB_2019 0x1400b7920 (ExtraCulledBone)
class ExtraCulledBone : public BSExtraData {
public:
    void AddCulledBone(const BSFixedString& arCulledBoneC, const BSFixedString& arParentBoneC);

    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> CulledBoneA;   // +0x18
};

// Adds the (bone, parent) pair unless the bone is already listed.
//
// Two source details are load-bearing:
//  - the comparison's left operand is the *reference* (`arCulledBoneC ==
//    rBones[i].first`), which is what makes the game's `cmp [r11],rdx`;
//  - the found case is an early `return`, leaving the Add as the last
//    statement — so it becomes the tail `jmp` and arParentBoneC stays in r8
//    (no rdi save).
void ExtraCulledBone::AddCulledBone(const BSFixedString& arCulledBoneC, const BSFixedString& arParentBoneC)
{
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>& rBones = CulledBoneA;

    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < rBones.GetSize() && index == (unsigned int)-1; ++i)
    {
        if (arCulledBoneC == rBones[i].first)
            index = i;
    }

    if (index != (unsigned int)-1)
        return;

    rBones.Add(arCulledBoneC, arParentBoneC);
}
}   // namespace f4m_1400b7920

// @f4 0x1400b7980
namespace f4m_1400b7980 {
// src: PC_PDB_2019 0x1400b7980

class BSFixedString_0b7980
{
public:
	const char* pData;
};

template <class T1, class T2>
class BSTTuple
{
public:
	T1 first;
	T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	void Remove(unsigned int auiIndex, unsigned int auiCount);

	unsigned int GetSize() const
	{
		return size;
	}

	T* GetData()
	{
		return (T*)data;
	}

	T& operator[](unsigned int auiIndex)
	{
		return ((T*)data)[auiIndex];
	}
};

class ExtraCulledBone
{
public:
	void RemoveCulledBone(const BSFixedString_0b7980& arCulledBoneC);

	unsigned char m_uiUnk00[0x18];
	BSTArray<BSTTuple<BSFixedString_0b7980, BSFixedString_0b7980>, BSTArrayHeapAllocator> m_kCulledBones;
};

void FUN_1400db700(BSTArray<BSTTuple<BSFixedString_0b7980, BSFixedString_0b7980>, BSTArrayHeapAllocator>* array, unsigned int index, unsigned int count);

void ExtraCulledBone::RemoveCulledBone(const BSFixedString_0b7980& arCulledBoneC)
{
	BSTArray<BSTTuple<BSFixedString_0b7980, BSFixedString_0b7980>, BSTArrayHeapAllocator>& bones = m_kCulledBones;
	unsigned int uiIndex = (unsigned int)-1;
	unsigned int uiCount = bones.GetSize();
	for (unsigned int i = 0; i < uiCount; i++)
	{
		if (uiIndex != (unsigned int)-1)
			break;
		if (arCulledBoneC.pData == bones[i].first.pData)
			uiIndex = i;
	}

	if (uiIndex != (unsigned int)-1)
		FUN_1400db700(&bones, uiIndex, 1);
}
}   // namespace f4m_1400b7980

// @f4 0x1400b79e0
namespace f4m_1400b79e0 {
extern "C" void FUN_1400cc730(void* self, void* arg, bool flag);
void FUN_1400b79e0(void* self, void* arg) {
    void* local = arg;
    FUN_1400cc730((char*)self + 0x18, &local, true);
}
}   // namespace f4m_1400b79e0

// @f4 0x1400b7a10
namespace f4m_1400b7a10 {
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x1400b7a10 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141b41fe0(uint8_t*);
void FUN_140d09b30(uint8_t*, uint8_t*, uint32_t);
void FUN_140d09c70(uint8_t*, uint32_t);

void FUN_1400b7a10(uint8_t* self, uint8_t* a1)
{
    uint32_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t t0;
    uint8_t* r1;
    v0 = ((((uint64_t)(self + 0x18) != (uint64_t)0)) ? (*(uint32_t*)(self + 0x28)) : (0));
    v1 = ((((uint64_t)(self + 0x18) != (uint64_t)0)) ? ((self + 0x18)) : (0));
    FUN_140d09c70(a1, v0);
    if ((v0 != 0)) {
        v2 = 0;
        v3 = (uint64_t)v0;
        do {
            t0 = *(uint64_t*)(v1);
            r1 = FUN_141b41fe0((uint8_t*)(t0 + v2));
            FUN_140d09b30(a1, r1, 0);
            v2 = (v2 + (uint64_t)0x10);
            v3 = (v3 - (uint64_t)1);
        } while ((v3 != (uint64_t)0));
        v4 = v2;
        v5 = v3;
    } else {
        v4 = 0;
        v5 = 0;
    }
}
}   // namespace f4m_1400b7a10

// @f4 0x1400b7a90
namespace f4m_1400b7a90 {
extern "C" {
uint32_t FUN_140d06dc0(void* reader);
void FUN_1400dd430(BSTArrayHeapAllocator* allocator, uint32_t count);
void FUN_140d06d40(void* reader, void* entry);
}

// src: reasoned name
void ReadArrayEntries(void* owner, void* reader)
{
    const uint32_t count = FUN_140d06dc0(reader);
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<uint8_t*>(owner) + 0x18);
    FUN_1400dd430(allocator, count);

    if (count != 0) {
        uint64_t remaining = count;
        size_t offset = 0;
        do {
            FUN_140d06d40(reader, static_cast<uint8_t*>(allocator->data) + offset);
            offset += 0x10;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_1400b7a90

// @f4 0x1400b7b10
namespace f4m_1400b7b10 {
struct InterlockedWord4At0 {
    volatile long value;
};

extern unsigned char DAT_142c53150[];

uint64_t FUN_1400b7b10(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = 0x11;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c53150);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value7 == 0) {
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value7)->value);
    return arg1;
}
}   // namespace f4m_1400b7b10

// @f4 0x1400b7b50
namespace f4m_1400b7b50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class Shared_FUN_1401bdc10
{
public:
	~Shared_FUN_1401bdc10() throw();

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	volatile long refCount;
	char data[28];
};

class BSExtraData
{
public:
	virtual ~BSExtraData() throw() {}
	char pad08[0x18 - 8];
};

struct Handle_1400b7b50
{
	Handle_1400b7b50() throw() : p(0) {}
	~Handle_1400b7b50() throw()
	{
		Shared_FUN_1401bdc10* s = p;
		if (s && _InterlockedDecrement(&s->refCount) == 0)
			delete s;
	}
	void Reset() throw()
	{
		Shared_FUN_1401bdc10* s = p;
		if (s)
		{
			p = 0;
			if (_InterlockedDecrement(&s->refCount) == 0)
				delete s;
		}
	}
	Shared_FUN_1401bdc10* p;
};

// src: RTTI (class name)
class ExtraBiped : public BSExtraData
{
public:
	virtual ~ExtraBiped() throw();

	Handle_1400b7b50 shared;   // 0x18
};

ExtraBiped::~ExtraBiped() throw()
{
	shared.Reset();
}
}   // namespace f4m_1400b7b50

// @f4 0x1400b7c20
namespace f4m_1400b7c20 {
// vftable of ExtraLight.  src: RTTI
extern const void* const DAT_142c53170[];

// NiRefObject: vftable, then the reference count.
struct RefObject1400b7c20 {
    const void* const* vftable;   // 00
    volatile long refCount;       // 08
};

// NiPointer<T>: a counted reference.
struct NiPointer1400b7c20 {
    RefObject1400b7c20* object;
    void Construct(const NiPointer1400b7c20& other) { object = other.object; RefObject1400b7c20* p = other.object; if (p) _InterlockedIncrement(&p->refCount); object = p; }
};

// ExtraLight's light data: the light, its owner, and the flags.
struct LightData1400b7c20 {
    NiPointer1400b7c20 light;   // 00
    NiPointer1400b7c20 owner;   // 08
    uint32_t flags;             // 10
};

// src: RTTI - ExtraLight (BSExtraData type 0x29).
struct ExtraLight1400b7c20 {
    const void* const* vftable;   // 00
    void* next;                   // 08
    uint16_t pad10;               // 10
    uint8_t type;                 // 12
    LightData1400b7c20 data;      // 18

    ExtraLight1400b7c20* FUN_1400b7c20(const LightData1400b7c20& lightData);
};

// src: RTTI - ExtraLight constructor from the light data.
ExtraLight1400b7c20* ExtraLight1400b7c20::FUN_1400b7c20(const LightData1400b7c20& lightData)
{
    type = 0x29;
    next = NULL;
    pad10 = 0;
    vftable = DAT_142c53170;
    data.light.Construct(lightData.light);
    data.owner.Construct(lightData.owner);
    data.flags = lightData.flags;
    return this;
}
}   // namespace f4m_1400b7c20

// @f4 0x1400b7c80
namespace f4m_1400b7c80 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7ExtraLight@@6B@ at DAT_142c53170 and ??_7BSExtraData@@6B@ at DAT_142c4bdf0, the vtables of
// ExtraLight and of its base BSExtraData).
extern const void* DAT_142c53170;
extern const void* DAT_142c4bdf0;

// ExtraLight's layout: BSExtraData (vtable, next, type) then two reference-counted pointers at +0x18 and +0x20.
struct ExtraLightLayout
{
	const void*            m_vtable;  // 00
	void*                  m_next;    // 08
	void*                  m_type;    // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20

	void FUN_1400b7c80();
};

// ExtraLight's destructor, written out because the target must carry the FUN_ name: releases the pointers at +0x20
// and +0x18, then leaves the object as a BSExtraData.
void ExtraLightLayout::FUN_1400b7c80()
{
	m_vtable = &DAT_142c53170;
	m_second.Release();
	m_first.Release();
	m_vtable = &DAT_142c4bdf0;
}
}   // namespace f4m_1400b7c80

// @f4 0x1400b7ce0
namespace f4m_1400b7ce0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext
{
    uint32_t value;
};

struct ItemArray
{
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;

    void FUN_1400cca70(void* const& item, bool flag);
};

struct ItemOwner
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    ItemArray items;

    void FUN_1400b7ce0(void* item);
};

// Runs the array update for one item under memory context 0x5e.
void ItemOwner::FUN_1400b7ce0(void* item)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x5e;
    void* value = item;
    items.FUN_1400cca70(value, false);
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_1400b7ce0

// @f4 0x1400b7d40
namespace f4m_1400b7d40 {
struct Reference;
struct PlayerCharacter;
struct Key;

extern uint8_t DAT_1436d2c60;
extern float DAT_1436d2ab0;
extern PlayerCharacter* DAT_145aa4388;

uint16_t FUN_14047f570(Reference* reference, bool useMinimumLevel);
uint16_t FUN_140d79e90(PlayerCharacter* player);
int32_t FUN_1400b7eb0(int32_t difficulty);

struct LockData
{
    uint8_t baseDifficulty;
    Key* key;
    uint8_t flags;
};

int32_t FUN_1400b7d40(const LockData& lock, Reference* reference)
{
    int32_t difficulty = lock.baseDifficulty;
    if (static_cast<uint8_t>(difficulty) != DAT_1436d2c60 && (lock.flags & 4))
    {
        const uint16_t level = reference ? FUN_14047f570(reference, false) : FUN_140d79e90(DAT_145aa4388);
        difficulty += static_cast<int32_t>(DAT_1436d2ab0) * level;
        if (difficulty > 99)
            difficulty = 99;
    }
    return FUN_1400b7eb0(difficulty);
}
}   // namespace f4m_1400b7d40

// @f4 0x1400b7db0
namespace f4m_1400b7db0 {
extern "C" {
extern uint8_t DAT_1436d2c60;
extern float DAT_1436d2ab0;
extern void* DAT_145aa4388;

uint16_t FUN_14047f570(void* context, uint32_t index);
uint16_t FUN_140d79e90(void* manager);
}

// src: reasoned name
int GetAdjustedLevel(const uint8_t* data, void* context)
{
    int level = data[0];
    if (static_cast<uint8_t>(level) != DAT_1436d2c60 && (data[0x10] & 4)) {
        uint16_t referenceLevel;
        if (context)
            referenceLevel = FUN_14047f570(context, 0);
        else
            referenceLevel = FUN_140d79e90(DAT_145aa4388);

        level += static_cast<int>(DAT_1436d2ab0) * referenceLevel;
        if (level > 99)
            level = 99;
    }
    return level;
}
}   // namespace f4m_1400b7db0

// @f4 0x1400b7e10
namespace f4m_1400b7e10 {
struct S_1400b7e10 {
    unsigned char unk00[0x10];
    unsigned char flags;  // 0x10
    unsigned int unk14;   // 0x14
};

void FUN_1400b7e10(S_1400b7e10* self, bool set)
{
    if (set) {
        self->flags |= 1;
    } else {
        self->flags &= 0xfe;
        self->unk14 = 0;
    }
}
}   // namespace f4m_1400b7e10

// @f4 0x1400b7e90
namespace f4m_1400b7e90 {
bool FUN_1400b7e90(unsigned int x)
{
    if (((x - 5u) & ~3u) == 0) {
        if (x != 6u)
            return true;
    }
    return false;
}
}   // namespace f4m_1400b7e90

// @f4 0x1400b7eb0
namespace f4m_1400b7eb0 {
extern int DAT_1436d2ba0; // iLockLevelMaxEasy
extern int DAT_1436d2bb8; // iLockLevelMaxAverage
extern int DAT_1436d2bd0; // iLockLevelMaxHard
extern int DAT_1436d2be8; // iLockLevelMaxVeryHard
extern int DAT_1436d2c00; // iLockLevelMaxBarred
extern int DAT_1436d2c18; // iLockLevelMaxChained
extern int DAT_1436d2c30; // iLockLevelMaxTerminal
extern int DAT_1436d2c48; // iLockLevelMaxInaccessible

// src: the iLockLevelMax settings define inclusive limits for the lock categories.
int ClassifyLockLevel(int level)
{
    if (level <= DAT_1436d2ba0)
        return 0;
    if (level <= DAT_1436d2bb8)
        return 1;
    if (level <= DAT_1436d2bd0)
        return 2;
    if (level <= DAT_1436d2be8)
        return 3;
    if (level <= DAT_1436d2c00)
        return 7;
    if (level <= DAT_1436d2c18)
        return 8;
    if (level <= DAT_1436d2c30)
        return 6;
    return level <= DAT_1436d2c48 ? 5 : 4;
}
}   // namespace f4m_1400b7eb0

// @f4 0x1400b7f30
namespace f4m_1400b7f30 {
extern uint8_t DAT_1436d2ba0;
extern uint8_t DAT_1436d2bb8;
extern uint8_t DAT_1436d2bd0;
extern uint8_t DAT_1436d2be8;
extern uint8_t DAT_1436d2c00;
extern uint8_t DAT_1436d2c18;
extern uint8_t DAT_1436d2c30;
extern uint8_t DAT_1436d2c48;
extern uint8_t DAT_1436d2c60;

uint8_t FUN_1400b7f30(int value)
{
    uint8_t result = 0;
    switch (value)
    {
    case 0: result = DAT_1436d2ba0; break;
    case 1: result = DAT_1436d2bb8; break;
    case 2: result = DAT_1436d2bd0; break;
    case 3: result = DAT_1436d2be8; break;
    case 4: result = DAT_1436d2c60; break;
    case 5: result = DAT_1436d2c48; break;
    case 7: result = DAT_1436d2c00; break;
    case 8: result = DAT_1436d2c18; break;
    case 6: result = DAT_1436d2c30; break;
    }
    return result;
}
}   // namespace f4m_1400b7f30

// @f4 0x1400b7fe0
namespace f4m_1400b7fe0 {
class ExtraLock  // src: RTTI ??_7ExtraLock@@6B@
{
public:
    uint64_t unk08;
    uint16_t unk10;
    uint8_t type;
    uint64_t unk18;

    virtual ~ExtraLock() {}
    ExtraLock() {}
};

ExtraLock* FUN_1400b7fe0(ExtraLock* self, uint64_t a)
{
    self->type = 0x2a;
    self->unk18 = a;
    self->unk08 = 0;
    self->unk10 = 0;
    self->ExtraLock::ExtraLock();
    return self;
}
}   // namespace f4m_1400b7fe0
