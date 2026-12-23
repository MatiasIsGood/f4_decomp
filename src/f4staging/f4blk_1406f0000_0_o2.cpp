// src/f4staging/f4blk_1406f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1406f00a0
namespace f4m_1406f00a0 {
struct ValueKey;
struct ValueEntry {
    uint64_t unk00;
    uint64_t unk08;
    float value;
};
struct ValueTable;
ValueEntry* FUN_1406c09b0(ValueTable* table, uint32_t kind, ValueKey* key);

struct ActorData;
struct CheckedActor;
const float* FUN_140093b50(ActorData* data);
bool FUN_14047c9a0(CheckedActor* actor);
struct ActorRace;
bool FUN_140315150(ActorRace* race);

inline ActorData* GetData(CheckedActor* actor) {
    return *reinterpret_cast<ActorData**>(reinterpret_cast<char*>(actor) + 0x100);
}
inline ActorRace* GetRace(CheckedActor* actor) {
    return *reinterpret_cast<ActorRace**>(reinterpret_cast<char*>(actor) + 0xE0);
}

extern float DAT_14371c470;

struct ValueSource {
    uint64_t unk00;
    ValueTable* tableStart;
};
inline ValueTable* Table(ValueSource* source) {
    return reinterpret_cast<ValueTable*>(reinterpret_cast<char*>(source) + 8);
}

// The actor's value: its own (clamped to 0), else the table entry for key, else a default for eligible actors.
float FUN_1406f00a0(ValueSource* source, ValueKey* key, CheckedActor* actor) {
    float result = 0.0f;
    if (actor) {
        const float* own = FUN_140093b50(GetData(actor));
        if (own) {
            if (*own >= result) {
                result = *own;
            }
        } else {
            ValueEntry* entry = FUN_1406c09b0(Table(source), 6, key);
            if (entry) {
                result = entry->value;
            } else if (FUN_14047c9a0(actor) && GetRace(actor) && !FUN_140315150(GetRace(actor))) {
                result = DAT_14371c470;
            }
        }
    }
    return result;
}
}   // namespace f4m_1406f00a0

// @f4 0x1406f0260
namespace f4m_1406f0260 {
struct Object;
struct Type1_70;
class Type2_68;
class Type3_60;
struct Type4_58;
class Type5_50;
class Type6_48;

struct Member28_Object
{
	char data[0x20];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28_Object k28;
	Type6_48* p48;
	Type5_50* p50;
	Type4_58* p58;
	Type3_60* p60;
	Type2_68* p68;
	Type1_70* p70;
};

struct Type1_70
{
	volatile long u0;
};

class Type2_68
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type3_60
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type4_58
{
	volatile long u0;
};

class Type5_50
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type6_48
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cf7a48[];
extern void* DAT_142c49808[];
void FUN_1406f0370();
void FUN_14000da30(Type1_70*, unsigned int);
void FUN_14249c4f0(Type4_58*);
void FUN_141b0f450(void*, void*);
void FUN_1406b1df0(void*);

void FUN_1406f0260(Object* apThis)
{
	apThis->pVtable = DAT_142cf7a48;
	FUN_1406f0370();
	Type1_70* v0 = apThis->p70;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	FUN_14000da30(v0, 1);
	}
	}
	Type2_68* v1 = apThis->p68;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type3_60* v2 = apThis->p60;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	Type4_58* v3 = apThis->p58;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u0))
	{
	FUN_14249c4f0(v3);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v3, false);
	}
	}
	Type5_50* v4 = apThis->p50;
	if (v4)
	{
	if (!_InterlockedDecrement(&v4->u8))
	{
	v4->V0(1);
	}
	}
	Type6_48* v5 = apThis->p48;
	if (v5)
	{
	if (!_InterlockedDecrement(&v5->u8))
	{
	v5->V0(1);
	}
	}
	FUN_1406b1df0(&apThis->k28);
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406f0260

// @f4 0x1406f0370
namespace f4m_1406f0370 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
typedef void (*StoredCallback5)(uint64_t, uint64_t);
uint64_t FUN_1406bf130();
uint64_t FUN_1406beae0(uint64_t, uint64_t);

void FUN_1406f0370(int64_t argument1)



{

  uint64_t *value1;

  int64_t *value2;

  uint64_t value3;

  uint64_t value4;

  int64_t *value5;

  

  value1 = *(uint64_t **)(argument1 + 0x10);

  if (value1 != (uint64_t *)0x0) {

    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(1));

  }

  value2 = *(int64_t **)(argument1 + 0x18);

  *(uint64_t *)(argument1 + 0x10) = 0;

  if (value2 != (int64_t *)0x0) {

    value3 = (*reinterpret_cast<const StoredCallback2*>((*value2 + 0x28)))((uint64_t)(value2));

    value4 = FUN_1406bf130();

    value5 = (int64_t *)FUN_1406beae0((uint64_t)(value4),(uint64_t)(value3));

    if (value5 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback3*>((*value5 + 0x10)))((uint64_t)(value5), (uint64_t)(value2));

    }

  }

  value2 = *(int64_t **)(argument1 + 0x20);

  *(uint64_t *)(argument1 + 0x18) = 0;

  if (value2 != (int64_t *)0x0) {

    value3 = (*reinterpret_cast<const StoredCallback4*>((*value2 + 0x28)))((uint64_t)(value2));

    value4 = FUN_1406bf130();

    value5 = (int64_t *)FUN_1406beae0((uint64_t)(value4),(uint64_t)(value3));

    if (value5 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback5*>((*value5 + 0x10)))((uint64_t)(value5), (uint64_t)(value2));

    }

  }

  *(uint64_t *)(argument1 + 0x20) = 0;

  return;

}
}   // namespace f4m_1406f0370

// @f4 0x1406f0450
namespace f4m_1406f0450 {
uint64_t FUN_140d71a40(uint64_t);
typedef uint64_t (*MemberCallback1406f0450_28)(uint64_t);
uint64_t FUN_140dac770(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1406f0450_63 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_1406f0450(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult191 = FUN_140d71a40(value101);
    if (!(static_cast<uint8_t>(callResult191) == 0)) {
        const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arg1 + 0x7a);
        if (!(value281 == 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value101);
            const uint64_t callResult401 = (*reinterpret_cast<const MemberCallback1406f0450_28*>(value341 + 0x460))(value101);
            if (!(callResult401 == 0)) {
                *reinterpret_cast<uint8_t*>(arg1 + 0x7a) = 0;
                FUN_140dac770(value101, 2);
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
                if (!(value681 == 0)) {
                    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = 0;
                    const uint32_t atomicValue851 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value681)->value));
                    if (!(atomicValue851 != 0)) {
                        const uint64_t value911 = *reinterpret_cast<const uint64_t*>(value681);
                        reinterpret_cast<DispatchInterface1406f0450_63*>(value681)->Invoke(1);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1406f0450

// @f4 0x1406f04d0
namespace f4m_1406f04d0 {
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void FUN_140d09eb0(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        FUN_140d0a110(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      FUN_140d09eb0(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct SavedPath {
  virtual ~SavedPath();
  long references;
  static void release(SavedPath *p) {
    if (p && !_InterlockedDecrement(&p->references))
      delete p;
  }
};
struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[12];
    void (*writePath)(PathingStreamSaveGame *, SavedPath **);
    void (*writeLocation)(PathingStreamSaveGame *, const void *);
  } *methods;
  BGSSaveFormBuffer *buffer;
};
extern void FUN_140f3fe10(PathingStreamSaveGame *, BGSSaveFormBuffer *);
extern void FUN_140f3fe30(PathingStreamSaveGame *);

struct ProcedurePart {
  struct Methods {
    void *baseMethods[5];
    void (*saveValue)(ProcedurePart *, BGSSaveFormBuffer *);
    void (*saveState)(ProcedurePart *, BGSSaveFormBuffer *, void *);
  } *methods;
};

struct ProcedureState {
  void *methods;
  float elapsed;
  ProcedurePart *value, *target, *destination;
  char procedureData[32];
  SavedPath *path, *previousPath;
  void *location;
  SavedPath *nextPath, *finalPath;
  unsigned __int64 pathState;
  bool flags[3];
};

void FUN_1406f04d0(const ProcedureState *state, BGSSaveFormBuffer *out, void *context) {
  bool hasTarget = state->target != 0;
  bool hasDestination = state->destination != 0;
  out->SaveData(&state->elapsed, sizeof(state->elapsed));
  state->value->methods->saveValue(state->value, out);
  out->SaveData(&hasTarget, sizeof(hasTarget));
  if (state->target)
    state->target->methods->saveState(state->target, out, context);
  out->SaveData(&hasDestination, sizeof(hasDestination));
  if (hasDestination)
    state->destination->methods->saveState(state->destination, out, context);
  PathingStreamSaveGame archive;
  FUN_140f3fe10(&archive, out);
  SavedPath *path = state->path;
  if (path)
    _InterlockedIncrement(&path->references);
  archive.methods->writePath(&archive, &path);
  out->SaveData(&state->flags[0], sizeof(bool));
  out->SaveData(&state->flags[1], sizeof(bool));
  out->SaveData(&state->flags[2], sizeof(bool));
  {
    SavedPath *next = state->previousPath;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->references);
    path = next;
    SavedPath::release(old);
    archive.methods->writePath(&archive, &path);
  }
  archive.methods->writeLocation(&archive, &state->location);
  {
    SavedPath *next = state->nextPath;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->references);
    path = next;
    SavedPath::release(old);
    archive.methods->writePath(&archive, &path);
  }
  {
    SavedPath *next = state->finalPath;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->references);
    path = next;
    SavedPath::release(old);
    archive.methods->writePath(&archive, &path);
  }
  SavedPath::release(path);
  FUN_140f3fe30(&archive);
}
}   // namespace f4m_1406f04d0

// @f4 0x1406f0e00
namespace f4m_1406f0e00 {
struct Handle_1406f0e00 { uint32_t value; };

struct LocalBuffer_1406f0e00 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Handler_1406f0e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(LocalBuffer_1406f0e00* buffer);
    struct Handle_1406f0e00* FUN_140f57870(struct Handle_1406f0e00* out);
};

struct RefCounter_1406f0e00 {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct Result_1406f0e00 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounter_1406f0e00 counter;
};

struct NiPointer_1406f0e00 {
    Result_1406f0e00* ptr;
    NiPointer_1406f0e00() : ptr(0) {}
};

struct Link_1406f0e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* unk28();
};

struct Match_1406f0e00 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(Link_1406f0e00* link);
};

struct Task_1406f0e00 {
    uint64_t unk00;
    uint64_t unk08;
    Handler_1406f0e00* handler;
    uint64_t unk18;
    Link_1406f0e00* link;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* controller;
};

void FUN_140e22b90(LocalBuffer_1406f0e00* buffer, void* arg, bool flag);


void FUN_14000ac90(const Handle_1406f0e00& handle, NiPointer_1406f0e00& out);
bool FUN_14047c9a0(Result_1406f0e00* result);
void FUN_140729620(void* controller, int value);
void FUN_1407296f0(void* controller, const Handle_1406f0e00& value);
void FUN_1406fff20(Link_1406f0e00* link, uint64_t* field);
void* FUN_1406bf130();
void* FUN_1406beae0(void* manager, void* key);

void FUN_1406f0e00(Task_1406f0e00* task, void* arg)
{
    LocalBuffer_1406f0e00 buffer;
    FUN_140e22b90(&buffer, arg, false);
    task->handler->unk38(&buffer);

    if (task->link != 0)
    {

        Handle_1406f0e00 first;
        const Handle_1406f0e00* handle = task->handler->FUN_140f57870(&first);
        NiPointer_1406f0e00 found;
        FUN_14000ac90(*handle, found);
        NiPointer_1406f0e00 held = found;

        if (held.ptr != 0 && FUN_14047c9a0(held.ptr))
        {
            void* controller = task->controller;
            FUN_140729620(controller, 0);
            Handle_1406f0e00 second;
            FUN_1407296f0(controller, *task->handler->FUN_140f57870(&second));
            FUN_1406fff20(task->link, &task->unk28);
        }
        else
        {
            Link_1406f0e00* link = task->link;
            if (link != 0)
            {
                void* key = link->unk28();
                void* manager = FUN_1406bf130();
                void* match = FUN_1406beae0(manager, key);
                if (match != 0)
                    ((Match_1406f0e00*)match)->unk10(link);
            }
            task->link = 0;
        }

        if (held.ptr != 0)
        {
            RefCounter_1406f0e00* counter = &held.ptr->counter;
            if ((_InterlockedDecrement(&counter->refCount) & 0x3ff) == 0)
                counter->unk08();
        }
    }
}
}   // namespace f4m_1406f0e00

// @f4 0x1406f0fe0
namespace f4m_1406f0fe0 {
extern "C" const float DAT_142c5bf78;

struct Actor;
struct AIProcess;

// src: PDB 1.10.155
struct ActorPackage {
    BSSpinLock packageLock;
    void* pPackage;
    void* pData;
    uint32_t hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned __int16 iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags;
    unsigned char ucPreferredSpeed;
};

// src: PDB 1.10.155
struct PathingRequest {
    char pad0[0x90];
    float fNormalizedSpeedAtGoal;
};

extern "C" ActorPackage* FUN_140e72d30(AIProcess* arProcess);
extern "C" int FUN_140e3bae0(AIProcess* arProcess, Actor* arActor, float afCurrentDistanceSqrC, float afRadiusSquared, float afScaledRadius, bool aUnused1, bool aUnused2);
extern "C" void FUN_140e3bc40(AIProcess* arProcess, Actor* arActor, int aMoveMode, bool aFlag);
extern "C" float FUN_140d872f0(Actor* arActor, bool aUnused1, bool aUnused2);

// src: PDB 1.10.155 `anonymous namespace'::SetDesiredMoveModeAndPathingSpeed
void FUN_1406f0fe0(Actor* arActor, AIProcess* arProcess, PathingRequest* apRequest, float afCurrentDistanceSqrC, float afPatrolPointRadiusC)
{
    int moveMode = 65;

    ActorPackage* package = FUN_140e72d30(arProcess);
    bool modified = package != nullptr ? (unsigned char)((package->iModifiedPackageFlag >> 13) & 1) != 0 : false;
    bool farFromGoal = false;
    if (modified)
    {
        farFromGoal = afCurrentDistanceSqrC > DAT_142c5bf78;
        if (farFromGoal)
        {
            float radiusSquared = afPatrolPointRadiusC * afPatrolPointRadiusC;
            float scaledRadius = radiusSquared * 4.0f;
            moveMode = FUN_140e3bae0(arProcess, arActor, afCurrentDistanceSqrC, radiusSquared, scaledRadius, false, false);
        }
    }

    FUN_140e3bc40(arProcess, arActor, moveMode, farFromGoal);

    if (apRequest != nullptr)
        apRequest->fNormalizedSpeedAtGoal = FUN_140d872f0(arActor, false, false);
}
}   // namespace f4m_1406f0fe0
