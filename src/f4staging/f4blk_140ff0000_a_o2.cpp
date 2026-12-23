// src/f4staging/f4blk_140ff0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"

// @f4 0x140ffa070
namespace f4m_140ffa070 {
void FUN_140ffad90(__int64, __int64);

void FUN_140ffa070(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    FUN_140ffad90((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace f4m_140ffa070

// @f4 0x140ffa080
namespace f4m_140ffa080 {
struct SearchState;

struct SearchBounds
{
    const float* centerX;
    const float* centerY;
    const float* centerZ;
    const float* radius;
};

bool FUN_140ffaee0(SearchState* search, const SearchBounds& bounds);

bool FUN_140ffa080(SearchState* search, float centerX, float centerY, float centerZ, float radius)
{
    const SearchBounds bounds = { &centerX, &centerY, &centerZ, &radius };
    return FUN_140ffaee0(search, bounds);
}
}   // namespace f4m_140ffa080

// @f4 0x140ffa0d0
namespace f4m_140ffa0d0 {
struct String_140ffa0d0 {
    void* data;                          
};

struct ClipData_140ffa0d0 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
};

struct ScrapAllocator_140ffa0d0 {
    uint32_t capacity;                   
    uint32_t unk04;                      
    ClipData_140ffa0d0* data;            
    uint32_t unk10;                      
    uint32_t unk14;                      
};

struct Anim_140ffa0d0 {
    void** vtable;                       
    uint64_t unk08;                      
    uint64_t unk10;                      
    void* reference;                     
    uint64_t unk20;                      
    String_140ffa0d0 name1;
    String_140ffa0d0 name2;
    uint32_t flags;                      
    uint32_t unk3c;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
    uint32_t unk50;                      
    uint32_t unk54;                      
    uint32_t unk58;                      
    uint32_t unk5c;                      
    ScrapAllocator_140ffa0d0 allocator;  
    BSTArrayBase arrayBase;
    uint32_t unk7c;
    uint32_t unk80;                      
};

struct Object2_140ffa0d0 {
    uint8_t unk00[0x20];                 
    void* objects[1];                    
};

extern void* DAT_142c4a270[];
extern void* DAT_142c4a2a8[];
extern int32_t DAT_1437b45b0[];

void FUN_14016a990(Anim_140ffa0d0* self, uint32_t priority, void* actor, void* action, void* target, uint32_t data);
void FUN_141b41ca0(String_140ffa0d0* self);
void FUN_141b41e60(String_140ffa0d0* self);
void* FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase* self);
void FUN_141b114b0(ScrapAllocator_140ffa0d0* self);
void FUN_1407ff8b0(ClipData_140ffa0d0* self);
Object2_140ffa0d0* FUN_14006b2a0();
void FUN_14016a880(Anim_140ffa0d0* self);

typedef bool (*ExecuteFn_140ffa0d0)(Anim_140ffa0d0* self);

// src: PC_PDB_2019 0x140ffa0d0
bool FUN_140ffa0d0(void* apActor, int aeAnim, uint32_t aActionData)
{
    Anim_140ffa0d0 anim;
    FUN_14016a990(&anim, 2, apActor, 0, 0, aActionData);
    FUN_141b41ca0(&anim.name1);
    FUN_141b41ca0(&anim.name2);

    __m128 zeroVector_140ffa0d0 = _mm_setzero_ps();
    anim.flags = 0;
    _mm_store_si128((__m128i*)&anim.unk40, _mm_castps_si128(zeroVector_140ffa0d0));
    _mm_store_si128((__m128i*)&anim.allocator, _mm_castps_si128(zeroVector_140ffa0d0));
    anim.unk50 = 0;
    anim.unk58 = 0;
    anim.allocator.unk10 = 0;
    anim.vtable = DAT_142c4a2a8;
    FUN_141b10d00(&anim.arrayBase);

    int32_t index = DAT_1437b45b0[aeAnim];
    anim.unk80 = 0;
    Object2_140ffa0d0* manager = FUN_14006b2a0();
    anim.reference = manager->objects[index];

    bool executed = ((ExecuteFn_140ffa0d0)anim.vtable[5])(&anim);

    ClipData_140ffa0d0* clip = anim.allocator.data;
    if (clip != 0) {
        uint32_t count = anim.arrayBase.size;
        if (count != 0) {
            size_t remaining = count;
            do {
                FUN_1407ff8b0(clip);
                ++clip;
            } while (--remaining != 0);
        }
        FUN_141b114b0(&anim.allocator);
        anim.arrayBase.size = 0;
    }

    FUN_141b10fc0(&anim.arrayBase);
    anim.vtable = DAT_142c4a270;
    FUN_141b41e60(&anim.name2);
    FUN_141b41e60(&anim.name1);
    FUN_14016a880(&anim);
    return executed;
}
}   // namespace f4m_140ffa0d0

// @f4 0x140ffa210
namespace f4m_140ffa210 {
// src: PC_PDB_2019 0x140ffa210
// CombatAnimation::Execute (Game/AI/Combat/CombatAnimation.cpp): builds a combat animation for the actor and runs its
// action once.

class TESObjectREFR;
class Actor;
class BGSAction;
class TESForm;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;    // 00
};

// src: PC_PDB_2019 (ActionInput)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_TRY_NOW = 2
    };

    // src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

public:
    TESObjectREFR* pSource;         // 08
    TESObjectREFR* pTarget;         // 10
    BGSAction* pAction;             // 18
    ACTIONPRIORITY ePriority;       // 20
    Data kData;                     // 24
};

// Reasoned: the animation events and sequence an action resolved to, as a second base without a vtable.
class ActionOutput
{
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimData(0), uiSequenceIndex(0) {}

    BSFixedString strAnimEvent;         // 00
    BSFixedString strTargetAnimEvent;   // 08
    unsigned int uiResult;              // 10
    void* pSequence;                    // 18
    void* pAnimData;                    // 20
    unsigned int uiSequenceIndex;       // 28
};

// src: RTTI (BGSActionData)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        ActionInput(aePriority, apSource, apAction, apTarget, aData)
    {
    }
    virtual ~BGSActionData() {}
};

// src: PC_PDB_2019 (TESActionData)
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) :
        BGSActionData(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0)
    {
    }
    virtual ~TESActionData() {}
    virtual bool DoIt();

    unsigned int uiFlags;   // 58
};

// src: PC_PDB_2019 (BGSDefaultObjectManager, reduced)
class BGSDefaultObjectManager
{
public:
    void* unk00[4];                 // 00
    TESForm* pDefaultObjectA[1];    // 20 (one per default object)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::UtilsClipData, 32 bytes)
    struct UtilsClipData
    {
        ~UtilsClipData();

        void* pClip;        // 00
        void* pBinding;     // 08
        void* pAnimation;   // 10
        float fDuration;    // 18
    };
}

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiBufferSize(0) {}
    void Deallocate();

    void* pScrapHeap;           // 00
    void* pBuffer;              // 08
    unsigned int uiBufferSize;  // 10
};

void FUN_141b10d00(BSTArrayBase* apArray);   // BSTArrayBase::BSTArrayBase
void FUN_141b10fc0(BSTArrayBase* apArray);   // BSTArrayBase::~BSTArrayBase

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { FUN_141b10d00(this); }
    ~BSScrapArray()
    {
        T* pData = static_cast<T*>(pBuffer);
        if (pData)
        {
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i, ++pData)
                pData->~T();
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

extern const int DAT_1437b45b0[16];   // default object per CombatAnimation::ANIM

// src: PC_PDB_2019 (CombatAnimation)
class CombatAnimation
{
public:
    enum ANIM
    {
    };

    enum STATE
    {
        STATE_NONE = 0
    };

    __forceinline CombatAnimation(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) :
        ActionData(ActionInput::ACTIONPRIORITY_TRY_NOW, (TESObjectREFR*)apActor, 0, apTarget, aActionData),
        eState(STATE_NONE)
    {
        const int iDefaultObject = DAT_1437b45b0[aeAnim];
        ActionData.pAction = (BGSAction*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultObjectA[iDefaultObject];
    }

    bool Start() { return ActionData.DoIt(); }

    static bool Execute(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) throw();

    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
    STATE eState;                                                   // 80
};

bool CombatAnimation::Execute(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aActionData) throw()
{
    CombatAnimation anim(apActor, apTarget, aeAnim, aActionData);
    return anim.Start();
}
}   // namespace f4m_140ffa210

// @f4 0x140ffa940
namespace f4m_140ffa940 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

class NiPoint3A {
public:
    NiPoint3A(const NiPoint3& point)
    {
        vector.m128_f32[0] = point.x;
        vector.m128_f32[1] = point.y;
        vector.m128_f32[2] = point.z;
    }

    NiPoint3 operator+(const NiPoint3& offset) const
    {
        const NiPoint3A delta(offset);
        __m128 sum = _mm_add_ps(vector, delta.vector);
        NiPoint3 point;
        _mm_store_ss(&point.x, sum);
        const __m128 y = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(1, 1, 1, 1));
        _mm_store_ss(&point.y, y);
        sum = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 2, 2, 2));
        _mm_store_ss(&point.z, sum);
        return point;
    }

private:
    __m128 vector;
};

class Actor {
public:
    unsigned char referenceData[0xd0];
    NiPoint3A position;
};

class CombatAnimation;

struct AnimationLimits {
    const float& minDistance;
    const float& maxDistance;
    const float& directionAngle;
    const float& maxAngleDelta;
};

extern "C" bool FUN_140ffaee0(CombatAnimation*, const AnimationLimits&);

class CombatAnimation {
public:
    float GetDistance();

protected:
    bool SelectAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta)
    {
        const AnimationLimits limits = {minDistance, maxDistance, directionAngle, maxAngleDelta};
        return FUN_140ffaee0(this, limits);
    }

    unsigned char actionData[8];
    Actor* actor;
    unsigned char animationData[0x78];
};

class CombatMovementAnimation : public CombatAnimation {
public:
    bool FindAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta);

private:
    NiPoint3 direction;
    NiPoint3 destination;
};

extern "C" const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x140ffa940
bool CombatMovementAnimation::FindAnimation(float minDistance, float maxDistance, float directionAngle, float maxAngleDelta)
{
    const bool found = SelectAnimation(minDistance, maxDistance, directionAngle, maxAngleDelta);
    destination = found ? actor->position + direction * GetDistance()
                        : NiPoint3(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
    return found;
}
}   // namespace f4m_140ffa940

// @f4 0x140ffaa50
namespace f4m_140ffaa50 {
struct Object;

struct Object
{
	char pad00[0xa0];
	float fa0;
};

void FUN_140ff9960(Object*, float);

void FUN_140ffaa50(Object* apThis)
{
	FUN_140ff9960(apThis, apThis->fa0);
}
}   // namespace f4m_140ffaa50

// @f4 0x140ffaa70
namespace f4m_140ffaa70 {
extern void FUN_140ffa6b0(void* value);

void FUN_140ffaa70(void*, void* value)
{
    FUN_140ffa6b0(value);
}
}   // namespace f4m_140ffaa70

// @f4 0x140ffaa80
namespace f4m_140ffaa80 {
void FUN_140ffa6b0();

void FUN_140ffaa80(void)
{
    FUN_140ffa6b0();
    return;
}
}   // namespace f4m_140ffaa80

// @f4 0x140ffaa90
namespace f4m_140ffaa90 {
// FUN_140ffaa90: returns the address of FUN_140ffaa80.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void FUN_140ffaa80();
void* FUN_140ffaa90(void* self) { return (void*)&FUN_140ffaa80; }
}   // namespace f4m_140ffaa90

// @f4 0x140ffaaa0
namespace f4m_140ffaaa0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};



Object* FUN_140ffaaa0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u18 = auiArg4;
	apThis->u10 = auiArg3;
	return apThis;
}
}   // namespace f4m_140ffaaa0

// @f4 0x140ffaac0
namespace f4m_140ffaac0 {
extern "C" void FUN_140ffa780(void* self, float a, float b, float c, float d);

extern "C" void FUN_140ffaac0(void* self, void* out)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float* f0 = *reinterpret_cast<float**>(p + 0x00);
    float* f1 = *reinterpret_cast<float**>(p + 0x08);
    float* f2 = *reinterpret_cast<float**>(p + 0x10);
    float* f3 = *reinterpret_cast<float**>(p + 0x18);
    float v3 = f3[0];
    float v2 = f2[0];
    float v1 = f1[0];
    float v0 = f0[0];
    FUN_140ffa780(out, v0, v1, v2, v3);
}
}   // namespace f4m_140ffaac0

// @f4 0x140ffab10
namespace f4m_140ffab10 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ffab10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ffab10

// @f4 0x140ffab90
namespace f4m_140ffab90 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ffab90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ffab90

// @f4 0x140ffac20
namespace f4m_140ffac20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ffac20(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ffac20

// @f4 0x140ffac40
namespace f4m_140ffac40 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140ffac40(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140ffac40

// @f4 0x140ffac90
namespace f4m_140ffac90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ffac90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ffac90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ffac90* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140ffac90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ffac90(void* context, Entry140ffac90** item)
{
    EntryManager140ffac90* manager = DAT_1438ccfd0;
    Entry140ffac90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ffac90

// @f4 0x140fface0
namespace f4m_140fface0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fface0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140fface0

// @f4 0x140ffad40
namespace f4m_140ffad40 {
void FUN_1407ff850(void* entry, void* context);

struct Entry
{
    uint8_t unk00[0x20];
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

void FUN_140ffad40(Owner* owner, uint32_t index, uint32_t count, void* context)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
            FUN_1407ff850(entry, context);
        ++entry;
    }
}
}   // namespace f4m_140ffad40

// @f4 0x140ffaee0
namespace f4m_140ffaee0 {
void FUN_141b10d00(BSTArrayBase* self) throw();
void FUN_141b10fc0(BSTArrayBase* self) throw();

namespace BSRandom { unsigned int UnsignedInt(unsigned int auiMax) throw(); }

class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther) throw();
    BSStringPool::Entry* pData;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData() throw();
        uint8_t unk00[0x20];
    };
}

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() throw()
    {
        alloc.heap = 0;
        alloc.data = 0;
        alloc.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            alloc.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    void clear() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            base.size = 0;
        }
    }

    T& operator[](uint32_t i) const { return ((T*)alloc.data)[i]; }

    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};

class TESIdleForm
{
public:
    uint8_t unk00[0x50];
    BSFixedString name;
};

class BGSActionData
{
public:
    uint8_t unk00[0x28];
    BSFixedString idleName;
    uint8_t unk30[0x60 - 0x30];
};

class TESIdleManager
{
public:
    bool CollectIdles(BGSActionData& arActionData, BSScrapArray<const TESIdleForm*>& arIdles) throw();
};

extern TESIdleManager* DAT_1458d0aa0;

class CombatAnimation
{
public:
    struct Finder
    {
        float* a;
        float* b;
        float* c;
        float* d;
    };

    bool FUN_140ffaee0(const Finder& arFunctor) throw();

protected:
    bool CheckAnimation(float a, float b, float c, float d) throw();

    BGSActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    uint32_t eState;
};

// FUN_140ffaee0 is CombatAnimation::FindAnimation over a lambda type, whose name cannot be spelled.
bool CombatAnimation::FUN_140ffaee0(const Finder& arFunctor) throw()
{
    bool bFound = false;
    BSScrapArray<const TESIdleForm*> idleArray;
    if (DAT_1458d0aa0->CollectIdles(ActionData, idleArray))
    {
        if (idleArray.base.size > 1)
        {
            for (uint32_t i = idleArray.base.size - 1; i > 0; --i)
            {
                uint32_t j = BSRandom::UnsignedInt(i + 1);
                const TESIdleForm*& rA = idleArray[i];
                const TESIdleForm*& rB = idleArray[j];
                const TESIdleForm* tmp = rA;
                rA = rB;
                rB = tmp;
            }
        }
        for (uint32_t i = 0; i < idleArray.base.size && !bFound; i++)
        {
            ActionData.idleName = idleArray[i]->name;
            ClipData.clear();
            eState = 0;
            bFound = CheckAnimation(*arFunctor.a, *arFunctor.b, *arFunctor.c, *arFunctor.d);
        }
    }
    return bFound;
}
}   // namespace f4m_140ffaee0
