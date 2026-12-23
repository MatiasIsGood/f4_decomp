// src/f4staging/f4blk_141090000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14109d1f0
namespace f4m_14109d1f0 {
// src: reasoned name

void* FUN_14109cf80(void*, void*);

void* FUN_14109d1f0(char* rcx)
{
    return FUN_14109cf80(rcx + 272, rcx);
}
}   // namespace f4m_14109d1f0

// @f4 0x14109d200
namespace f4m_14109d200 {
// src: reasoned name

void* FUN_14109cf80(void*, void*);

void* FUN_14109d200(char* rcx)
{
    return FUN_14109cf80(rcx + 216, rcx);
}
}   // namespace f4m_14109d200

// @f4 0x14109d210
namespace f4m_14109d210 {
// src: reasoned name

void* FUN_14109cf80(void*, void*);

void* FUN_14109d210(char* rcx)
{
    return FUN_14109cf80(rcx + 184, rcx);
}
}   // namespace f4m_14109d210

// @f4 0x14109d220
namespace f4m_14109d220 {
void FUN_14109cf80(void* apA, void* apB);

void FUN_14109d220(char* apThis)
{
	FUN_14109cf80(apThis + 0x80, apThis);
}
}   // namespace f4m_14109d220

// @f4 0x14109d2e0
namespace f4m_14109d2e0 {
struct Range2D
{
    float min;   
    float max;   
};

extern "C" float FUN_1406c7d90(float a, float b);

extern const float DAT_142c49180;
extern const uint32_t DAT_142c48f30[4];

bool FUN_14109d2e0(const Range2D* first, const Range2D* second)
{
    float center = FUN_1406c7d90(first->min, second->min);
    float halfWidth = (center < 0.0f ? -center : center) * 2.0f;
    float edge = first->max - halfWidth;
    return edge > second->max;
}
}   // namespace f4m_14109d2e0

// @f4 0x14109d330
namespace f4m_14109d330 {
// The float interpolation helper.  src: traced callee
extern "C" float FUN_1406c7d90(float f0, float a, float b);

// The 0.5f scale.  src: literal
extern "C" float DAT_142c4b1a0;

// The interpolation object.  src: reasoned name
struct InterpolationObject {
    float m_fField0;   // +0x00
    float m_fField4;   // +0x04
};

// The magnitude of a float.  src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// Compares the interpolated value against a scaled tolerance.  src: reasoned name
bool FUN_14109d330(InterpolationObject* self, float a, float b)
{
    float v = FUN_1406c7d90(self->m_fField0, a, b);
    float t = b * self->m_fField4 * DAT_142c4b1a0;
    return t > Abs(v);
}
}   // namespace f4m_14109d330

// @f4 0x14109d380
namespace f4m_14109d380 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14109d380(bool enable);
};

void NiCamera::FUN_14109d380(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14109d380

// @f4 0x14109d3b0
namespace f4m_14109d3b0 {
struct CombatTargetLocationData;  // CombatTargetLocationData

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetLocationDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14109d3b0

// @f4 0x14109d3e0
namespace f4m_14109d3e0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14109d3e0(bool enable);
};

void NiCamera::FUN_14109d3e0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14109d3e0

// @f4 0x14109d410
namespace f4m_14109d410 {
struct CombatTargetArc;  // CombatTargetArc

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetArcArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14109d410

// @f4 0x14109d440
namespace f4m_14109d440 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14109d440(bool enable);
};

void NiCamera::FUN_14109d440(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14109d440

// @f4 0x14109d570
namespace f4m_14109d570 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void FUN_14109d470(void*);

void FUN_14109d570(Object* apArg1)
{
    FUN_14109d470(&apArg1->m110);
}
}   // namespace f4m_14109d570

// @f4 0x14109d580
namespace f4m_14109d580 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_14109d470(void*);

void FUN_14109d580(Object* apArg1)
{
    FUN_14109d470(&apArg1->md8);
}
}   // namespace f4m_14109d580

// @f4 0x14109d590
namespace f4m_14109d590 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void FUN_14109d470(void*);

void FUN_14109d590(Object* apArg1)
{
    FUN_14109d470(&apArg1->mb8);
}
}   // namespace f4m_14109d590

// @f4 0x14109d5a0
namespace f4m_14109d5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14109d470(void*);

void FUN_14109d5a0(Object* apArg1)
{
    FUN_14109d470(&apArg1->m80);
}
}   // namespace f4m_14109d5a0

// @f4 0x14109d5b0
namespace f4m_14109d5b0 {
// Does nothing (an empty override or callback).
void FUN_14109d5b0()
{
}
}   // namespace f4m_14109d5b0

// @f4 0x14109d5c0
namespace f4m_14109d5c0 {
// Does nothing (an empty override or callback).
void FUN_14109d5c0()
{
}
}   // namespace f4m_14109d5c0

// @f4 0x14109d5d0
namespace f4m_14109d5d0 {
// Does nothing (an empty override or callback).
void FUN_14109d5d0()
{
}
}   // namespace f4m_14109d5d0

// @f4 0x14109d5e0
namespace f4m_14109d5e0 {
void FUN_14109d5e0(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        int value = *(int*)apArg3;
        *(int*)apArg1 = value;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_14109d5e0

// @f4 0x14109d600
namespace f4m_14109d600 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x168];
    void* m168;
    void* m170;
    unsigned short m178;
    uint8_t pad17a[0x6];
    int m180;
    int m184;
    int m188;
    uint8_t pad18c[0x4];
    Object3* m190;
    void* m198;
    void* m1a0;
    void* m1a8;
};

struct Object2
{
    uint8_t pad0[0x168];
    void* m168;
    void* m170;
    unsigned short m178;
    uint8_t pad17a[0x6];
    int m180;
    int m184;
    int m188;
    uint8_t pad18c[0x4];
    Object4* m190;
    void* m198;
    void* m1a0;
    void* m1a8;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* FUN_1411edc80(void*, void*);

void FUN_14109d600(Object* apArg1, Object2* apArg2)
{
    FUN_1411edc80(apArg1, apArg2);
    apArg2->m168 = apArg1->m168;
    apArg2->m170 = apArg1->m170;
    apArg2->m178 = apArg1->m178;
    apArg2->m180 = apArg1->m180;
    apArg2->m184 = apArg1->m184;
    (&apArg2->m188)[0] = apArg1->m188;
    if ((void*)apArg2->m190 != (void*)apArg1->m190)
    {
        void* value4 = apArg1->m190;
        Object4* value5 = apArg2->m190;
        if (apArg1->m190 != 0)
        {
            void* value2 = apArg1->m190;
            void* value3 = apArg2->m190;
            _InterlockedIncrement((long*)&apArg1->m190->m8);
            value4 = value2;
            value5 = (Object4*)value3;
        }
        apArg2->m190 = (Object4*)value4;
        if (value5 != 0)
        {
            long count = _InterlockedDecrement((long*)&value5->m8);
            if (count == 0)
            {
                value5->vf1();
            }
        }
    }
    apArg2->m198 = apArg1->m198;
    apArg2->m1a0 = apArg1->m1a0;
    apArg2->m1a8 = apArg1->m1a8;
}
}   // namespace f4m_14109d600

// @f4 0x14109d6d0
namespace f4m_14109d6d0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141099c60(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x160, 0, false);
    if (memory) {
        return FUN_141099c60(memory);
    }
    return 0;
}
}   // namespace f4m_14109d6d0

// @f4 0x14109d720
namespace f4m_14109d720 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141099d30(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x128, 0, false);
    if (memory) {
        return FUN_141099d30(memory);
    }
    return 0;
}
}   // namespace f4m_14109d720

// @f4 0x14109d770
namespace f4m_14109d770 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141099e00(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x108, 0, false);
    if (memory) {
        return FUN_141099e00(memory);
    }
    return 0;
}
}   // namespace f4m_14109d770

// @f4 0x14109d7c0
namespace f4m_14109d7c0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141099ed0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xd0, 0, false);
    if (memory) {
        return FUN_141099ed0(memory);
    }
    return 0;
}
}   // namespace f4m_14109d7c0

// @f4 0x14109d8a0
namespace f4m_14109d8a0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatTargetLocation : public CombatObjectBase {
public:
    virtual ~CombatTargetLocation();
private:
    struct Location {
        unsigned targetHandle;
        unsigned char locationData[0x24];
        Location() : targetHandle(0) {}
    } location;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14109d8a0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::Create() const;
}   // namespace f4m_14109d8a0

// @f4 0x14109d910
namespace f4m_14109d910 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14109a2f0(void* memory);  // CombatTargetLocationSearch's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatTargetLocationSearch on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, false);
    if (memory) {
        return FUN_14109a2f0(memory);
    }
    return 0;
}
}   // namespace f4m_14109d910

// @f4 0x14109d960
namespace f4m_14109d960 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The location a combat target search found.  src: RTTI (vtable name); layout src: reasoned
class CombatTargetLocationSearchResult : public CombatObjectBase {
public:
    CombatTargetLocationSearchResult()
    {
    }
    ~CombatTargetLocationSearchResult();

    NiPointer<void> location;
    NiPointer<void> data;
};

// Allocates and constructs a new CombatTargetLocationSearchResult.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x20, 0, false);  // sizeof(CombatTargetLocationSearchResult)
    return memory ? new (memory) CombatTargetLocationSearchResult : 0;
}
}   // namespace f4m_14109d960

// @f4 0x14109d9e0
namespace f4m_14109d9e0 {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* FUN_14109d9e0(void* arg1);
};

void* FUN_141097a40(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::FUN_14109d9e0(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return FUN_141097a40(this, arg1);
    return FUN_141097a40(this, arg1);
}
}   // namespace f4m_14109d9e0

// @f4 0x14109d9f0
namespace f4m_14109d9f0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>
extern char DAT_142d64d98;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14109d9f0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14109d9f0
{
    void* vtbl;
    Owner_FUN_14109d9f0* owner;
};

struct Search_FUN_14109d9f0
{
    void* vtbl;
};

void FUN_141099a60(void* memory, PathBuilder_FUN_14109d9f0* builder, Owner_FUN_14109d9f0** owner);
Search_FUN_14109d9f0* FUN_141099b20(void* memory, PathBuilder_FUN_14109d9f0* builder, Owner_FUN_14109d9f0** owner);

Search_FUN_14109d9f0* FUN_14109d9f0(PathBuilder_FUN_14109d9f0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x218, 0, false);
            if (memory)
                return FUN_141099b20(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14109d9f0* search = (Search_FUN_14109d9f0*)FUN_141b0efd0(&DAT_1438cc980, 0x220, 0, false);
            if (search)
            {
                FUN_141099a60(search, self, &self->owner);
                search->vtbl = &DAT_142d64d98;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14109d9f0
