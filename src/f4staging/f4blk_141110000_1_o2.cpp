// src/f4staging/f4blk_141110000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141111000
namespace f4m_141111000 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141111000(bool enable);
};

void NiCamera::FUN_141111000(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141111000

// @f4 0x141111030
namespace f4m_141111030 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_14110db80(void* mem);
}

struct _141111030_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_141111030_Ref* other);
    long refCount;
};

struct _141111030_Ptr {
    _141111030_Ref* ptr;
    _141111030_Ref* Assign(_141111030_Ref* rhs) {
        _141111030_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x218, attaches it, and updates the pointer.
// src: reasoned name
_141111030_Ref* AttachNewChild_141111030(_141111030_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x218, 0, false);
    _141111030_Ref* obj = mem ? (_141111030_Ref*)FUN_14110db80(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_141111030

// @f4 0x141111100
namespace f4m_141111100 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141111030(void*);

void FUN_141111100(Object* apArg1)
{
    FUN_141111030(&apArg1->md0);
}
}   // namespace f4m_141111100

// @f4 0x141111110
namespace f4m_141111110 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141111030(void*);

void FUN_141111110(Object* apArg1)
{
    FUN_141111030(&apArg1->m98);
}
}   // namespace f4m_141111110

// @f4 0x141111120
namespace f4m_141111120 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141111030(void*);

void FUN_141111120(Object* apArg1)
{
    FUN_141111030(&apArg1->m78);
}
}   // namespace f4m_141111120

// @f4 0x141111130
namespace f4m_141111130 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141111030(void*);

void FUN_141111130(Object* apArg1)
{
    FUN_141111030(&apArg1->m40);
}
}   // namespace f4m_141111130

// @f4 0x141111140
namespace f4m_141111140 {
struct SoundManager;
struct SoundSource;

struct SoundPosition
{
    float x;
    float y;
    float z;

    void CopyFrom(const SoundPosition& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct SoundRequestData
{
    SoundSource* source;
    uint16_t route;
    uint32_t positionFlags;
    SoundPosition position;
    uint32_t playbackContext;
    uint32_t playbackFlags;
    uint16_t channel;
    uint8_t priority;
    uint8_t revision;

    void CopyFrom(const SoundRequestData& settings)
    {
        source = settings.source;
        route = settings.route;
        position.CopyFrom(settings.position);
        playbackFlags = settings.playbackFlags;
        channel = settings.channel;
        priority = settings.priority;
        revision = settings.revision;
    }
};

struct SoundRequest
{
    uint32_t id;
    SoundRequestData data;
    SoundManager* manager;
};

void FUN_141111140(SoundRequest* request, SoundManager* manager, const uint32_t& id,
                   const SoundRequestData& data)
{
    if (request)
    {
        request->id = id;
        request->data.CopyFrom(data);
        request->manager = manager;
    }
}
}   // namespace f4m_141111140

// @f4 0x1411111a0
namespace f4m_1411111a0 {
// Reference-counted object: the count at +8, deletion through the second virtual.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};


// The part of the record that FUN_1411edc80 copies.
struct RecordBase
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28
	void* m_unk30;  // 30
	void* m_unk38;  // 38
	void* m_unk40;  // 40
	void* m_unk48;  // 48
	void* m_unk50;  // 50
	void* m_unk58;  // 58
	void* m_unk60;  // 60
	void* m_unk68;  // 68
	void* m_unk70;  // 70
	void* m_unk78;  // 78
	void* m_unk80;  // 80
	void* m_unk88;  // 88
	void* m_unk90;  // 90
	void* m_unk98;  // 98
	void* m_unkA0;  // A0
	void* m_unkA8;  // A8
	void* m_unkB0;  // B0
	void* m_unkB8;  // B8
	void* m_unkC0;  // C0
	void* m_unkC8;  // C8
	void* m_unkD0;  // D0
	void* m_unkD8;  // D8
	void* m_unkE0;  // E0
	void* m_unkE8;  // E8
	void* m_unkF0;  // F0
	void* m_unkF8;  // F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160

	void FUN_1411edc80(RecordBase* a_destination) const;
};

// Copies this record into another: the base part, then the fields this level adds (the object pointer as a
// counted assignment, written out: old pointer first).
struct CopiedRecord : RecordBase
{
	void*                  m_value168;  // 168
	void*                  m_unk170;  // 170
	void*                  m_unk178;  // 178
	void*                  m_unk180;  // 180
	void*                  m_unk188;  // 188
	NiPointer<NiRefObject> m_object;    // 190
	void*                  m_value198;  // 198
	void*                  m_value1A0;  // 1A0
	void*                  m_unk1A8;  // 1A8
	void*                  m_unk1B0;  // 1B0
	void*                  m_unk1B8;  // 1B8
	void*                  m_unk1C0;  // 1C0
	void*                  m_unk1C8;  // 1C8
	void*                  m_unk1D0;  // 1D0
	void*                  m_unk1D8;  // 1D8
	void*                  m_unk1E0;  // 1E0
	void*                  m_unk1E8;  // 1E8
	void*                  m_unk1F0;  // 1F0
	void*                  m_unk1F8;  // 1F8
	void*                  m_value200;  // 200
	void*                  m_value208;  // 208
	void*                  m_value210;  // 210

	void FUN_1411111a0(CopiedRecord* a_destination) const;
};

void CopiedRecord::FUN_1411111a0(CopiedRecord* a_destination) const
{
	RecordBase::FUN_1411edc80(a_destination);
	a_destination->m_value168 = m_value168;
	NiPointer<NiRefObject>& target = a_destination->m_object;
	NiRefObject* old = target.m_object;
	NiRefObject* object = m_object.m_object;
	if (old != object) {
		if (object) {
			object->IncRefCount();
		}
		target.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	a_destination->m_value198 = m_value198;
	a_destination->m_value1A0 = m_value1A0;
	a_destination->m_value200 = m_value200;
	a_destination->m_value208 = m_value208;
	a_destination->m_value210 = m_value210;
}
}   // namespace f4m_1411111a0

// @f4 0x141111250
namespace f4m_141111250 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14110d690(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1a8, 0, false);
    if (memory) {
        return FUN_14110d690(memory);
    }
    return 0;
}
}   // namespace f4m_141111250

// @f4 0x1411112a0
namespace f4m_1411112a0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14110d7d0(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x170, 0, false);
    if (memory) {
        return FUN_14110d7d0(memory);
    }
    return 0;
}
}   // namespace f4m_1411112a0

// @f4 0x1411112f0
namespace f4m_1411112f0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14110d910(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x150, 0, false);
    if (memory) {
        return FUN_14110d910(memory);
    }
    return 0;
}
}   // namespace f4m_1411112f0

// @f4 0x141111340
namespace f4m_141111340 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14110da50(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x118, 0, false);
    if (memory) {
        return FUN_14110da50(memory);
    }
    return 0;
}
}   // namespace f4m_141111340

// @f4 0x141111390
namespace f4m_141111390 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindAttackLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_14110db80(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x218, 0, false);
    if (memory) {
        return FUN_14110db80(memory);
    }
    return 0;
}
}   // namespace f4m_141111390

// @f4 0x1411113e0
namespace f4m_1411113e0 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindAttackLocation;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* FUN_14110af90(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411113e0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return FUN_14110af90(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1411113e0

// @f4 0x141111400
namespace f4m_141111400 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>
extern char DAT_142d6b748;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_141111400
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_141111400
{
    void* vtbl;
    Owner_FUN_141111400* owner;
};

struct Search_FUN_141111400
{
    void* vtbl;
};

void FUN_14110d190(void* memory, PathBuilder_FUN_141111400* builder, Owner_FUN_141111400** owner);
Search_FUN_141111400* FUN_14110d2c0(void* memory, PathBuilder_FUN_141111400* builder, Owner_FUN_141111400** owner);

Search_FUN_141111400* FUN_141111400(PathBuilder_FUN_141111400* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x280, 0, false);
            if (memory)
                return FUN_14110d2c0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_141111400* search = (Search_FUN_141111400*)FUN_141b0efd0(&DAT_1438cc980, 0x288, 0, false);
            if (search)
            {
                FUN_14110d190(search, self, &self->owner);
                search->vtbl = &DAT_142d6b748;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_141111400

// @f4 0x141111c20
namespace f4m_141111c20 {
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyStandard>::CreateRequest  // src: PDB 1.10.155

struct CombatPathingRequestGeneric
{
    void** __vftable;           // +0x00
    volatile long m_uiRefCount; // +0x08
};

// Goal data for the find-attack-location policy; only its address is used here. // src: PDB 1.10.155
struct CombatPathingGoalPolicyFindAttackLocation
{
    char pad_0x98[0x98];
};

struct CombatPathingSearchPolicyStandard
{
    char pad_0x20[0x20];
};

struct CombatPathRequestGenericFindAttackLocation
{
    CombatPathingRequestGeneric* pPtr;                          // +0x00 spRequest.pPtr
    CombatPathingGoalPolicyFindAttackLocation GoalData;         // +0x08
    CombatPathingSearchPolicyStandard SearchData;               // +0xa0
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void FUN_141b0f450(void* cbuffer, unsigned int* uiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* FUN_141b0efd0(void* cbuffer, unsigned int size, void* alignment, bool zero); // MemoryManager::Allocate // src: PDB 1.10.155
CombatPathingRequestGeneric* FUN_14110db10(CombatPathingRequestGeneric* mem, CombatPathingGoalPolicyFindAttackLocation* goal, CombatPathingSearchPolicyStandard* search); // CombatPathingRequestGeneric ctor // src: PDB 1.10.155
}

// BSTSmartPointer assign: attach the new pointer, release the old one. // src: CommonLibF4
static void AssignSlot(CombatPathingRequestGeneric** slot, CombatPathingRequestGeneric* copy)
{
    CombatPathingRequestGeneric* oldPtr = *slot;
    if (copy != oldPtr) {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        *slot = copy;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->m_uiRefCount) == 0)
                ((void(__fastcall*)(CombatPathingRequestGeneric*, int))oldPtr->__vftable[0])(oldPtr, 1);
        }
    }
}

CombatPathingRequestGeneric* FUN_141111c20(CombatPathRequestGenericFindAttackLocation* self)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    CombatPathingRequestGeneric* copy = (CombatPathingRequestGeneric*)FUN_141b0efd0(DAT_1438cc980, 0x218u, nullptr, false);
    if (copy != nullptr)
        copy = FUN_14110db10(copy, &self->GoalData, &self->SearchData);

    AssignSlot(&self->pPtr, copy);
    return self->pPtr;
}
}   // namespace f4m_141111c20

// @f4 0x141111cb0
namespace f4m_141111cb0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141111c20(void*);

void FUN_141111cb0(Object* apArg1)
{
    FUN_141111c20(&apArg1->md0);
}
}   // namespace f4m_141111cb0

// @f4 0x141111cc0
namespace f4m_141111cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141111c20(void*);

void FUN_141111cc0(Object* apArg1)
{
    FUN_141111c20(&apArg1->m98);
}
}   // namespace f4m_141111cc0

// @f4 0x141111cd0
namespace f4m_141111cd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141111c20(void*);

void FUN_141111cd0(Object* apArg1)
{
    FUN_141111c20(&apArg1->m78);
}
}   // namespace f4m_141111cd0

// @f4 0x141111ce0
namespace f4m_141111ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141111c20(void*);

void FUN_141111ce0(Object* apArg1)
{
    FUN_141111c20(&apArg1->m40);
}
}   // namespace f4m_141111ce0

// @f4 0x141111cf0
namespace f4m_141111cf0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141111cf0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141111cf0

// @f4 0x141111d40
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141111d40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141111d40(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141111d40
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111d60
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141111d60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141111d60(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141111d60
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111d80
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141111d80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141111d80(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141111d80
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111da0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141111da0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141111da0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141111da0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141111dc0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_141111dc0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_141111dc0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_141111dc0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x141111de0
namespace f4m_141111de0 {
struct Self141111de0 {
    void* f0;
    void* f1;
    void* f2;
    void* f3;
    void* f4;
    void* f5;
    void* value;
};

void FUN_141111de0(Self141111de0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_141111de0

// @f4 0x141111df0
namespace f4m_141111df0 {
// Does nothing (an empty override or callback).
void FUN_141111df0()
{
}
}   // namespace f4m_141111df0

// @f4 0x141111e00
namespace f4m_141111e00 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x4];
	unsigned int u4;
	char pad08[0x18];
	unsigned __int64 u20;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Arg1* FUN_141111e00(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	unsigned __int64 v1 = ((unsigned __int64)apThis->u4 * 0x38) + v0;
	apArg1->u0 = v1;
	apArg1->u8 = v1;
	return apArg1;
	}
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apArg1;
}
}   // namespace f4m_141111e00

// @f4 0x141111f10
namespace f4m_141111f10 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14110a480(void* dst, void* src, void* end);

struct Cls_141111f10 {
    void* data;
    uint32_t unk08;
    uint32_t size;
};

struct Cls_141111f10_b {
    uint8_t unk00[0x28];
    void* ptr28;
    uint8_t unk30[0x10];
};

extern "C" void FUN_141111f10(Cls_141111f10_b* self, Cls_141111f10* arr)
{
    uint32_t oldSize = arr->size;
    uint32_t newSize = oldSize + 4;
    FUN_14086c050(arr, newSize);
    uint32_t idx = arr->size;
    arr->size = newSize;
    uint8_t* dst = static_cast<uint8_t*>(arr->data) + idx;
    if (dst != nullptr) {
        FUN_14110a480(dst, self->ptr28, reinterpret_cast<uint8_t*>(self) + 0x30);
    }
}
}   // namespace f4m_141111f10

// @f4 0x141111f60
namespace f4m_141111f60 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141108f80(void* self);

struct FUN_141101fe0_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void FUN_141111f60(FUN_141101fe0_Struct* self, FUN_141101fe0_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x10;
    FUN_14086c050(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset;
    FUN_141108f80(target);
}
}   // namespace f4m_141111f60

// @f4 0x141111fc0
namespace f4m_141111fc0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_141108670(void* self);

struct Container_141111fc0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint8_t unk18[0x108];
    uint32_t unk120;
};

extern "C" void FUN_141111fc0(Container_141111fc0* self, Container_141111fc0* other)
{
    uint32_t newSize = other->unk0c + 0x18;
    FUN_14086c050(other, newSize);
    uint32_t oldSize = other->unk0c;
    other->unk0c = newSize;
    uint8_t* p = reinterpret_cast<uint8_t*>(other->unk00) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p) = 0;
        *reinterpret_cast<uint64_t*>(p + 8) = 0;
    }
    uint8_t* q = reinterpret_cast<uint8_t*>(other->unk00) + other->unk120;
    FUN_141108670(q);
}
}   // namespace f4m_141111fc0
