// src/f4staging/f4blk_142560000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <atomic>
#include <float.h>

// @f4 0x142569040
namespace f4m_142569040 {
struct DispatchObject142569040 { const void* dispatch; };
extern const char DAT_1430367b8[];
void FUN_142567830(DispatchObject142569040* self);

void FUN_142569040(DispatchObject142569040* self)
{
    self->dispatch = DAT_1430367b8;
    FUN_142567830(self);
}
}   // namespace f4m_142569040

// @f4 0x142569060
namespace f4m_142569060 {
struct QueryState
{
    void* owner;
    void* filter;
    __m128 direction;
    float distance;
    const void* context;

    void FUN_142569060(const __m128& direction, float distance, const void* context);
};

void QueryState::FUN_142569060(const __m128& queryDirection, float queryDistance,
                              const void* queryContext)
{
    _mm_store_ps(direction.m128_f32, _mm_load_ps(queryDirection.m128_f32));
    distance = queryDistance;
    context = queryContext;
}
}   // namespace f4m_142569060

// @f4 0x142569080
namespace f4m_142569080 {
// Stores a 16-byte vector into the object's member at offset 0x10.
void FUN_142569080(void* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(static_cast<char*>(object) + 0x10) = *value;
}
}   // namespace f4m_142569080

// @f4 0x142569210
namespace f4m_142569210 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, slot 4 a 32-bit value)
class KeepDirectionSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
};

// src: reasoned layout from this function: the ID map (slot 1 gives an object's saved ID)
class KeepDirectionIDMap {
public:
    virtual void v00();
    virtual uint32_t GetID(const void* object);
};

// src: RTTI (.?AVPathFollowerStateKeepLastDirection@@); fields from this function
struct PathFollowerStateKeepLastDirectionView {
    uint8_t unk00[0x10];
    float x;          // 10
    float y;          // 14
    float z;          // 18
    uint8_t unk1C[4];
    float unk20;      // 20
    uint8_t unk24[4];
    void* target;     // 28
};

// src: RTTI (slot 2 of PathFollowerStateKeepLastDirection's vtable); the function's name is not known. Saves the
// direction, the float at +0x20 and the saved ID of the object at +0x28.
void FUN_142569210(PathFollowerStateKeepLastDirectionView* state, KeepDirectionSaveStream* stream, KeepDirectionIDMap* ids)
{
    stream->WriteFloat(state->x);
    stream->WriteFloat(state->y);
    stream->WriteFloat(state->z);
    stream->WriteFloat(state->unk20);
    uint32_t id = ids->GetID(state->target);
    stream->WriteUInt32(id);
}
}   // namespace f4m_142569210

// @f4 0x142569290
namespace f4m_142569290 {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
};

// Checks whether a path follower reached the end of its path.  src: RTTI (ICheckEndReachedFunctor)
struct ICheckEndReachedFunctor;

// Turns end-reached functors into ids for save games and back.  src: RTTI (ICheckEndReachedFunctorMapper)
struct ICheckEndReachedFunctorMapper {
    virtual ~ICheckEndReachedFunctorMapper();
    virtual uint32_t Unknown08(const ICheckEndReachedFunctor* apFunctor) const;
    virtual const ICheckEndReachedFunctor* Unknown10(uint32_t auiID) const;
};

// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3A> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3A& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A state of a path follower.  src: PC_PDB_2019 IPathFollowerState
class IPathFollowerState {
public:
    virtual ~IPathFollowerState();
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);
};

// Keeps moving in the last direction.  src: PC_PDB_2019 PathFollowerStateKeepLastDirection
class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);

    NiPoint3A LastDirectionEuler;
    float fLastSpeed;
    const ICheckEndReachedFunctor* pCheckEndReachedFunctor;
};

// Reads the last direction and speed, then the end-reached functor by its id.  src: PC_PDB_2019 0x142569290
void PathFollowerStateKeepLastDirection::LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper)
{
    BSPathingStream::Trait<NiPoint3A>::Read(arStream, LastDirectionEuler);
    arStream.ReadFloat(fLastSpeed);
    uint32_t uiFunctorID = 0xffffffff;
    arStream.ReadUInt32(uiFunctorID);
    pCheckEndReachedFunctor = arFunctorMapper.Unknown10(uiFunctorID);
}
}   // namespace f4m_142569290

// @f4 0x142569320
namespace f4m_142569320 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_142567830(void* object);

// src: RTTI (PathFollowerStateKeepLastDirection, vtable slot 0 is its scalar deleting destructor)
class PathFollowerStateKeepLastDirection
{
public:
	virtual ~PathFollowerStateKeepLastDirection() { FUN_142567830(this); }

	void* FUN_142569320(unsigned int flags);
};

void* PathFollowerStateKeepLastDirection::FUN_142569320(unsigned int flags)
{
	this->PathFollowerStateKeepLastDirection::~PathFollowerStateKeepLastDirection();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142569320

// @f4 0x1425693a0
namespace f4m_1425693a0 {
extern "C" void FUN_142567810(void* self);
extern "C" void* DAT_143036960;

struct PathFollowerStateShortcut_1425693a0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern "C" PathFollowerStateShortcut_1425693a0* FUN_1425693a0(PathFollowerStateShortcut_1425693a0* self)
{
    FUN_142567810(self);
    self->vtable = &DAT_143036960;
    self->unk08 = 0xFFFFFFFFFFFFFFFFULL;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk10 = 0;
    self->unk18 = 0xFFFFFFFFFF7FFFFFULL;
    self->unk20 = 0xFFFFFFFFU;
    self->unk24 = 0;
    return self;
}
}   // namespace f4m_1425693a0

// @f4 0x142569840
namespace f4m_142569840 {
class SaveDataStream
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void WriteBool(bool value);
};

struct SavedStateRecord {
    uint8_t unknown00[0x1c];
    uint32_t valueA;
    uint32_t valueB;
    bool flag;

    void Save(SaveDataStream* stream) const;
};

// src: reasoned name (writes two 32-bit fields and a flag to the save stream)
void SavedStateRecord::Save(SaveDataStream* stream) const
{
    stream->WriteUInt32(valueA);
    stream->WriteUInt32(valueB);
    stream->WriteBool(flag);
}
}   // namespace f4m_142569840

// @f4 0x142569890
namespace f4m_142569890 {
struct Target_142569890 {
    uint8_t unk00[0x1c];
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void FUN_142569890(Target_142569890* self, void* reader)
{
    void** vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[4])(reader, &self->unk1c);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[4])(reader, &self->unk20);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtable[10])(reader, &self->unk24);
}
}   // namespace f4m_142569890

// @f4 0x1425698e0
namespace f4m_1425698e0 {
struct Point3 {
  float x, y, z;
};
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
  __m128 load() const { return _mm_load_ps(&x); }
};
struct Waypoint {
  Point3 position;
  char pathData[60];
};
struct Path {
  char header[0x90];
  Waypoint *points;
  void *allocator;
  unsigned count;
};
struct AgentParameters {
  char actor[0xba];
  unsigned short movementFlags;
  char options[4];
  bool canShortcut() const { return ((movementFlags >> 7) & 1) != 0; }
  float radius;
  char abilities[0x18];
  unsigned char shortcutFlags;
};
struct MovementActor;
struct MovementActorMethods {
  void *baseMethods[23];
  unsigned (*identifier)(MovementActor *);
};
struct MovementActor {
  MovementActorMethods *methods;
  unsigned identifier() { return methods->identifier(this); }
};
struct FollowState {
  AlignedPoint position;
  char heading[16];
  AgentParameters *parameters;
  Path *path;
  MovementActor *actor;
  char progress[0x10];
  float waypoint;
};
extern unsigned __int64 DAT_145b5b6d8;
struct ShortcutTest {
  char query[0x18];
  float nextCheck;
  unsigned start, target;
  bool valid;
  int FUN_142569df0();
  void FUN_142569b40(const AlignedPoint &, const Point3 &, float, unsigned);
  bool FUN_1425698e0(FollowState &state);
};

bool ShortcutTest::FUN_1425698e0(FollowState &state) {
  if (state.parameters && state.parameters->canShortcut() &&
      (state.parameters->shortcutFlags & 8) && state.path &&
      state.path->count > 2) {
    unsigned index = static_cast<unsigned>(state.waypoint);
    unsigned current = 0;
    if (index != 0)
      current = index;
    unsigned last = state.path->count - 1;
    if (current + 1 > last) {
      valid = false;
      start = target = ~0u;
      nextCheck = FLT_MAX;
    } else {
      float now = static_cast<float>(DAT_145b5b6d8) * 0.001f;
      if (current != start) {
        nextCheck = now;
        start = current;
        target = last;
        valid = false;
      }
      if (target >= current + 1 && target <= last) {
        switch (FUN_142569df0()) {
        case 0:
          goto finished;
        case 2:
          --target;
          nextCheck = now + 0.5f;
          valid = false;
          break;
        case 1:
          valid = true;
          nextCheck = now + 1.0f;
          // A successful query schedules the next test before checking its
          // deadline.
        case -1:
          if (now >= nextCheck) {
            Waypoint *point = &state.path->points[target];
            if (point) {
              Point3 to = {point->position.x, point->position.y,
                           point->position.z + 128};
              AlignedPoint lift = {0, 0, 128};
              __m128 raised = _mm_add_ps(state.position.load(), lift.load());
              AlignedPoint from = {raised.m128_f32[0], raised.m128_f32[1],
                                   raised.m128_f32[2]};
              float x = to.x - from.x, y = to.y - from.y, z = to.z - from.z;
              if (!(x * x + y * y + z * z > 4096.0f * 4096.0f)) {
                float radius = 32.0f;
                unsigned actor = state.actor->identifier();
                if (state.parameters)
                  radius = state.parameters->radius;
                FUN_142569b40(from, to, radius, actor);
              } else {
                --target;
                nextCheck = now + 0.5f;
                valid = false;
              }
            }
          }
        }
      }
    }
  }
finished:
  return valid;
}
}   // namespace f4m_1425698e0

// @f4 0x142569df0
namespace f4m_142569df0 {
class bhkCollisionQueryRequest;

// Names a collision query whose results are picked up later; all bits set when there is none.
struct bhkCollisionQueryResultHandle {
    uint64_t m_uiHandle;
};

// The results of a collision query.
struct bhkCollisionQueryResult {
    bhkCollisionQueryResult() : m_pHits(0), m_uiHitCount(0), m_uiFilter(7) {}

    bool HasHit() const;

    void* m_pHits;
    uint32_t m_uiHitCount;
    uint32_t m_uiFilter;
};

namespace bhkCollisionQuery {
enum ResultsState {
    kResultsPending,
    kResultsReady,
    kResultsWaiting,
    kResultsInvalid
};

ResultsState GetResults(const bhkCollisionQueryResultHandle& aHandle, bhkCollisionQueryResult& aResult, bhkCollisionQueryRequest* apRequest);
}

// The path-following state that tries a straight shortcut and checks it with a collision trace.
class PathFollowerStateShortcut {
public:
    virtual ~PathFollowerStateShortcut();

private:
    enum TraceResult {
        kTraceWaiting = -1,
        kTraceNone,
        kTraceClear,
        kTraceBlocked
    };

    TraceResult CheckTraceResults();

    bhkCollisionQueryResultHandle m_hTrace;
};

// src: PC_PDB_2019 0x142569df0
PathFollowerStateShortcut::TraceResult PathFollowerStateShortcut::CheckTraceResults()
{
    TraceResult eResult = kTraceWaiting;
    if (m_hTrace.m_uiHandle != 0xFFFFFFFFFFFFFFFF) {
        bhkCollisionQueryResult result;
        switch (bhkCollisionQuery::GetResults(m_hTrace, result, 0)) {
        case bhkCollisionQuery::kResultsReady:
            eResult = result.HasHit() ? kTraceBlocked : kTraceClear;
            m_hTrace.m_uiHandle = 0xFFFFFFFFFFFFFFFF;
            break;
        case bhkCollisionQuery::kResultsWaiting:
            eResult = kTraceNone;
            break;
        case bhkCollisionQuery::kResultsInvalid:
            m_hTrace.m_uiHandle = 0xFFFFFFFFFFFFFFFF;
            eResult = kTraceNone;
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_142569df0

// @f4 0x142569ed0
namespace f4m_142569ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425693f0(void*, int);

void* FUN_142569ed0(void* apArg1, int apArg2)
{
    FUN_1425693f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_142569ed0

// @f4 0x142569f40
namespace f4m_142569f40 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& src) throw() : x(src.x), y(src.y), z(src.z) {}
    float x, y, z;
};
extern const NiPoint3 DAT_1438487e0;


class IPathFollowerState
{
public:
    IPathFollowerState() throw();
    virtual ~IPathFollowerState();
};

struct BSPathingFaceTarget
{
    BSPathingFaceTarget() throw()
        : eType(0)
        , Direction(DAT_1438487e0)
    {
        fAngle = 0.0f;
        fMin = FLT_MAX;
        fMax = FLT_MAX;
    }

    uint32_t eType;     // 0x00
    NiPoint3 Direction; // 0x04
    float fAngle;       // 0x10
    float fMin;         // 0x14
    float fMax;         // 0x18
};

// src: RTTI
class PathFollowerStateTurnToAngle : public IPathFollowerState
{
public:
    PathFollowerStateTurnToAngle() throw();
    virtual ~PathFollowerStateTurnToAngle();

    BSPathingFaceTarget FaceTarget;     // 0x08
};

// src: PC_PDB_2019 0x142569f40
PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle() throw()
{
}
}   // namespace f4m_142569f40

// @f4 0x142569fb0
namespace f4m_142569fb0 {
struct DispatchObject142569fb0 { const void* dispatch; };
extern const char DAT_1430369a8[];
void FUN_142567830(DispatchObject142569fb0* self);

void FUN_142569fb0(DispatchObject142569fb0* self)
{
    self->dispatch = DAT_1430369a8;
    FUN_142567830(self);
}
}   // namespace f4m_142569fb0

// @f4 0x142569fd0
namespace f4m_142569fd0 {
// Copies the seven 32-bit values of the source record into the target from offset 0x8 on.
void FUN_142569fd0(char* target, const uint32_t* source)
{
    uint32_t* fields = reinterpret_cast<uint32_t*>(target + 8);
    fields[0] = source[0];
    fields[4] = source[4];
    fields[1] = source[1];
    fields[2] = source[2];
    fields[3] = source[3];
    fields[5] = source[5];
    fields[6] = source[6];
}
}   // namespace f4m_142569fd0
