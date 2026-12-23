// src/f4staging/f4blk_1408a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1408ad0f0
namespace f4m_1408ad0f0 {
struct CombatState {
    uint8_t unk00[0x21];
    bool active;
    uint8_t unk22;
    bool fleeing;
};
struct ActorProcess {
    uint8_t unk00[0x48];
    CombatState* combat;
};
struct Actor {
    uint32_t GetLifeState() const { return (flags134 >> 11) & 7; }

    uint8_t unk00[0x134];
    uint32_t flags134;
    uint8_t unk138[0x1f0];
    ActorProcess* process;
};
struct CombatSettings {
    bool AllowsAny() const { return (flags >> 10) & 1; }
    bool AllowsTarget() const { return (flags >> 11) & 1; }

    uint8_t unk00[0xac];
    uint32_t flags;
};

struct CombatFilter {
    bool FUN_1408ad0f0(Actor* actor);

    uint8_t unk00[0x50];
    CombatSettings* settings;
};

// True when the actor qualifies as a combat target.
bool CombatFilter::FUN_1408ad0f0(Actor* actor) {
    if (actor && actor->process) {
        CombatState* combat = actor->process->combat;
        if (combat->active && !combat->fleeing) {
            uint32_t state = actor->GetLifeState();
            if (state - 2 <= 3 || settings->AllowsAny()) {
                if (settings->AllowsTarget()) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1408ad0f0

// @f4 0x1408ad580
namespace f4m_1408ad580 {
struct ValueRecord
{
    uint8_t unk00[0x40];
    uint32_t value;  // 0x40
};

void FUN_1411dc520(ValueRecord* record, void* source);

// Fills the record from source, then stores value at 0x40.
void FUN_1408ad580(ValueRecord* record, void* source, uint32_t value)
{
    FUN_1411dc520(record, source);
    record->value = value;
}
}   // namespace f4m_1408ad580

// @f4 0x1408ad5d0
namespace f4m_1408ad5d0 {
// src: PDB 1.10.155
struct BGSSaveLoadBuffer
{
  char* pBuffer;             // 0x00
};

struct BGSSaveGameBuffer_vtbl;

// Save buffer holding the write cursor used by this serializer.
// src: PDB 1.10.155
struct BGSSaveGameBuffer
{
  BGSSaveGameBuffer_vtbl* __vftable;  // 0x00
  BGSSaveLoadBuffer Buffer;           // 0x08
  unsigned int iBufferSize;           // 0x10
  unsigned int iBufferPosition;       // 0x14

  // Appends one value at the current position, growing the buffer if needed.
  template <typename T>
  void Put(T value)
  {
    unsigned int uiNewPosition = iBufferPosition + sizeof(T);
    if (uiNewPosition > iBufferSize)
      FUN_140d0a110(this, uiNewPosition);
    *(T*)&Buffer.pBuffer[iBufferPosition] = value;
    iBufferPosition = uiNewPosition;
  }
};

void FUN_140d0a110(BGSSaveGameBuffer* apBuffer, unsigned int auiNewPosition);  // BGSSaveGameBuffer::ExpandBuffer

// src: PDB 1.10.155
struct CombatCoveredPathParameters
{
  float fAdvanceDistance;
  float fStopDistance;
  float fActorHeading;
  unsigned int uiCoverKey;

  // Serializes the covered-path parameters into the save buffer.
  void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);  // src: PDB 1.10.155
};

void CombatCoveredPathParameters::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
  apSaveGameBuffer->Put(fAdvanceDistance);
  apSaveGameBuffer->Put(fStopDistance);
  apSaveGameBuffer->Put(fActorHeading);
  apSaveGameBuffer->Put(uiCoverKey);
}
}   // namespace f4m_1408ad5d0

// @f4 0x1408ad6a0
namespace f4m_1408ad6a0 {
// FUN_1408ad6a0: writes the four 32-bit components of a value to a byte stream,
// advancing the stream's write position after each component.
void FUN_140d06e20(void* dest, const void* src, uint32_t size, uint32_t count);

void FUN_1408ad6a0(const uint32_t* src, void* dest)
{
    FUN_140d06e20(dest, &src[0], 4, 4);
    FUN_140d06e20(dest, &src[1], 4, 4);
    FUN_140d06e20(dest, &src[2], 4, 4);
    return FUN_140d06e20(dest, &src[3], 4, 4);
}
}   // namespace f4m_1408ad6a0

// @f4 0x1408ad7b0
namespace f4m_1408ad7b0 {
struct BGSSaveGameBuffer;
class CombatCoveredPathParameters;
class CombatPathRequestCovered;
class CombatCoveredPathParameters {
public:
    void SaveGame(BGSSaveGameBuffer *);
};
class CombatPathRequestCovered {
public:
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
};

uint8_t FUN_140f3fe10(uint8_t *, uint8_t *);
void FUN_140f3fe30(uint8_t *);
void FUN_14108bbf0(uint8_t *, uint8_t *);

inline void decref_13(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

// src: PC_PDB_2019 0x1408ad7b0
void CombatPathRequestCovered::SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    int *v1;
    uint64_t *home_8;
    int64_t s28 [2];
    int64_t s18 [2];

    FUN_140f3fe10((uint8_t *)s28,a1);
    home_8 = *(uint64_t **)self;
    if (home_8 != (uint64_t *)0x0) {
        _InterlockedIncrement((long *)&*(int *)(home_8 + 1));
    }
    (*(void (**)(int64_t *, uint64_t * *))(s28[0] + 0x60))(s28,&home_8);
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_13(v1, home_8);
    }
    FUN_140f3fe30((uint8_t *)s28);
    FUN_14108bbf0(a1,*(uint8_t **)(self + 8));
    ((CombatCoveredPathParameters *)((uint8_t *)(self + 0x18)))->SaveGame((BGSSaveGameBuffer *)(a1));
    FUN_140f3fe10((uint8_t *)s18,a1);
    (*(void (**)(int64_t *, uint8_t *))(s18[0] + 0x68))(s18,self + 0x10);
    FUN_140f3fe30((uint8_t *)s18);
    return;
}
}   // namespace f4m_1408ad7b0

// @f4 0x1408ad870
namespace f4m_1408ad870 {
uint64_t FUN_1408bc4e0(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_14108b190(uint64_t);
uint64_t FUN_1408ad6a0(uint64_t, uint64_t);
uint64_t FUN_140f3fa20(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback1408ad870_6b)(uint64_t, uint64_t);
uint64_t FUN_140f3fa40(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1408ad870_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1408ad870(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    FUN_1408bc4e0(arg1, arg2, arg3, arg4);
    const uint64_t callResult241 = FUN_14108b190(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue561 != 0)) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<DispatchInterface1408ad870_41*>(value291)->Invoke();
            }
        }
    }
    FUN_1408ad6a0(arg1 + 0x18, arg2);
    FUN_140f3fa20(reinterpret_cast<uintptr_t>(&outputValue1), arg2);
    const uint64_t value931 = outputValue1;
    (*reinterpret_cast<const MemberCallback1408ad870_6b*>(value931 + 0x70))(reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x10);
    const uint64_t callResult1151 = FUN_140f3fa40(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1151;
}
}   // namespace f4m_1408ad870

// @f4 0x1408ad900
namespace f4m_1408ad900 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	volatile unsigned __int64 u170;
	volatile unsigned __int64 u178;
	volatile unsigned __int64 u180;
	volatile unsigned int u188;
};
extern void* DAT_142d0ea48[];
void FUN_1411ed6e0(Object* apThis);

Object* FUN_1408ad900(Object* apThis)
{
	FUN_1411ed6e0(apThis);
	apThis->pVtable = DAT_142d0ea48;
	apThis->u168 = 0;
	apThis->u170 = 0;
	apThis->u178 = 0;
	apThis->u180 = 0;
	apThis->u188 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1408ad900

// @f4 0x1408ada60
namespace f4m_1408ada60 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct TargetHolder {
    uint64_t unk00;
    NiRefObject* target;
};

struct PackageData;
TargetHolder* FUN_1408b1b20(PackageData* data);

struct PackageOwner {
    bool IsLocked() const { return ((flags >> 1) & 1) != 0; }

    bool FUN_1408ada60(PackageData* data);
    bool FUN_1411eda30(PackageData* data);

    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t flagByte;
    };
    uint8_t unk148[0x20];
    NiRefObject* target;
};

// Starts the package and hands it this owner's target unless locked and pinned.
bool PackageOwner::FUN_1408ada60(PackageData* data) {
    bool started = FUN_1411eda30(data);
    if (started) {
        if (!IsLocked() || !(flagByte & 1)) {
            TargetHolder* holder = FUN_1408b1b20(data);
            NiRefObject* old = holder->target;
            NiRefObject* other = target;
            if (old != other) {
                if (other) {
                    _InterlockedIncrement(&other->refCount);
                }
                holder->target = other;
                if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
                    old->DeleteThis();
                }
            }
        }
    }
    return started;
}
}   // namespace f4m_1408ada60

// @f4 0x1408adaf0
namespace f4m_1408adaf0 {
void FUN_1411edad0();

void FUN_1408adaf0(void)
{
    FUN_1411edad0();
    return;
}
}   // namespace f4m_1408adaf0

// @f4 0x1408adb00
namespace f4m_1408adb00 {
void FUN_1411edae0();

void FUN_1408adb00(void)
{
    FUN_1411edae0();
    return;
}
}   // namespace f4m_1408adb00

// @f4 0x1408adb10
namespace f4m_1408adb10 {
uint64_t FUN_14000d7d0(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1408adb10_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_1408adb10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x168);
    if (!(value181 == arg2)) {
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x168) = arg2;
        if (!(value181 == 0)) {
            const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
            if (!(atomicValue571 != 0)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value181);
                reinterpret_cast<DispatchInterface1408adb10_42*>(value181)->Invoke();
            }
        }
    }
    FUN_14000d7d0(arg1 + 0x170, arg3);
    const uint32_t value841 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x178) = value841;
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x17c) = value971;
    const uint32_t value1061 = *reinterpret_cast<const uint32_t*>(arg4 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x180) = value1061;
    const uint32_t value1151 = *reinterpret_cast<const uint32_t*>(arg4 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = value1151;
    return value1151;
}
}   // namespace f4m_1408adb10

// @f4 0x1408adba0
namespace f4m_1408adba0 {
class RefCounted {
public:
    virtual void Slot0();
    virtual void Release();
    long m_count;
};
struct RefPtr { RefCounted* m_p; };
struct CombatPathingRequest {
    uint8_t m_pad000[0x168];
    RefPtr m_ref;
    uint64_t m_sub;
    uint32_t m_f178; uint32_t m_f17c; uint32_t m_f180; uint32_t m_f184; uint32_t m_f188;
};
extern "C" void FUN_1411edc80(void* source, void* dest);
extern "C" void FUN_14000d7d0(void* dest, void* source);

void CopyCombatPathingRequest(CombatPathingRequest* self, CombatPathingRequest* dest)
{
    FUN_1411edc80(self, dest);

    RefCounted* previous = dest->m_ref.m_p;
    RefCounted* source = self->m_ref.m_p;
    if (previous != source) {
        if (source != NULL)
            _InterlockedIncrement(&source->m_count);
        dest->m_ref.m_p = source;
        if (previous != NULL) {
            long left = _InterlockedDecrement(&previous->m_count);
            if (left == 0)
                previous->Release();
        }
    }

    FUN_14000d7d0(&dest->m_sub, &self->m_sub);

    dest->m_f178 = self->m_f178;
    dest->m_f17c = self->m_f17c;
    dest->m_f180 = self->m_f180;
    dest->m_f184 = self->m_f184;
    dest->m_f188 = self->m_f188;
}
}   // namespace f4m_1408adba0

// @f4 0x1408adc50
namespace f4m_1408adc50 {
// Stand-in types: only the fields touched by this virtual function are modelled.
struct CoveredPathArray {
    uint8_t* data;      // +0x00
    uint32_t capacity;  // +0x08  (byte capacity)
    uint32_t size;      // +0x0C  (byte length)
};

struct CoveredRequest {
    void* vtable;            // +0x00
    CoveredPathArray path;   // +0x08
};

struct DispatchGuard {
    void** vtable;           // +0x00
    uint64_t extra;          // +0x08
};

struct CoveredPathingRequest {
    char pad00[0x168];
    void* lockOwner;         // +0x168
    char field170[8];        // +0x170
    char field178[8];        // +0x178
    char field180[8];        // +0x180
    uint32_t field188;       // +0x188
};

extern "C" {
    void FUN_1411ee360(CoveredPathingRequest* self, CoveredRequest* req);
    void FUN_14108bbf0(CoveredRequest* req, void* lock);
    void FUN_140d0a110(CoveredRequest* req, uint32_t newSize);
    void FUN_1408ad5d0(char* field, CoveredRequest* req);
    void FUN_140f3fe10(DispatchGuard* guard, CoveredRequest* req);
    void FUN_140f3fe30(DispatchGuard* guard);
}

typedef void (*DispatchFn)(DispatchGuard*, void*);

void FUN_1408adc50(CoveredPathingRequest* self, CoveredRequest* req)
{
    FUN_1411ee360(self, req);
    FUN_14108bbf0(req, self->lockOwner);

    uint32_t newSize = req->path.size + 4;
    uint32_t value = self->field188;
    if (newSize > req->path.capacity)
        FUN_140d0a110(req, newSize);

    *(uint32_t*)(req->path.data + req->path.size) = value;
    req->path.size = newSize;
    FUN_1408ad5d0(self->field178, req);

    DispatchGuard guard;
    FUN_140f3fe10(&guard, req);
    ((DispatchFn)guard.vtable[13])(&guard, self->field170);
    FUN_14108bbf0(req, 0);
    FUN_140f3fe30(&guard);
}
}   // namespace f4m_1408adc50

// @f4 0x1408addd0
namespace f4m_1408addd0 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce44;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce40;  // the cached type id

// src: STRING "CombatPathingRequestCovered" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time (the parameter is the unused owner).
uint32_t FUN_1408addd0(void* owner)
{
    uint32_t id;
    if (!(DAT_145a5ce44 & 1)) {
        DAT_145a5ce44 |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = id;
    }
    return DAT_145a5ce40;
}
}   // namespace f4m_1408addd0

// @f4 0x1408ade30
namespace f4m_1408ade30 {
extern char DAT_142d0eb08;

struct VtableObject {
    void* vtable;
};

void FUN_1411e35d0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408ade30(VtableObject* object)
{
    FUN_1411e35d0(object);
    object->vtable = &DAT_142d0eb08;
    return object;
}
}   // namespace f4m_1408ade30
