// src/f4staging/f4blk_1411e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1411ee260
namespace f4m_1411ee260 {
struct FUN_1411ee260_Part
{
    void FUN_1408c4bb0();
};

struct FUN_1411ee260_Data
{
    uint8_t            unk00[0x10];
    FUN_1411ee260_Part part; // 0x10
};

// Reasoned: forwards to the part inside the optional data at 0x158.
struct FUN_1411ee260_Owner
{
    void FUN_1411ee260();

    uint8_t             unk000[0x158];
    FUN_1411ee260_Data* data; // 0x158
};

void FUN_1411ee260_Owner::FUN_1411ee260()
{
    if (data)
        data->part.FUN_1408c4bb0();
}
}   // namespace f4m_1411ee260

// @f4 0x1411ee280
namespace f4m_1411ee280 {
class Arg1;
class Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual unsigned int V16();
	unsigned __int64 u8;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16(unsigned __int64);
};

unsigned int FUN_140f3fe90();
void FUN_1424c2480(Object*, Arg1*);

void FUN_1411ee280(Object* apThis, Arg1* apArg1)
{
	unsigned int r0 = apArg1->V16();
	unsigned int v0 = (unsigned int)r0;
	unsigned int r1 = FUN_140f3fe90();
	if (v0 == (unsigned int)r1)
	{
	apThis->V16(apArg1->u8);
	return;
	}
	FUN_1424c2480(apThis, apArg1);
}
}   // namespace f4m_1411ee280

// @f4 0x1411ee2f0
namespace f4m_1411ee2f0 {
class Arg1;
class Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual unsigned int V17();
	unsigned __int64 u8;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17(unsigned __int64);
};

unsigned int FUN_140f3faa0();
void FUN_1424c25b0(Object*, Arg1*);

void FUN_1411ee2f0(Object* apThis, Arg1* apArg1)
{
	unsigned int r0 = apArg1->V17();
	unsigned int v0 = (unsigned int)r0;
	unsigned int r1 = FUN_140f3faa0();
	if (v0 == (unsigned int)r1)
	{
	apThis->V17(apArg1->u8);
	return;
	}
	FUN_1424c25b0(apThis, apArg1);
}
}   // namespace f4m_1411ee2f0

// @f4 0x1411ee360
namespace f4m_1411ee360 {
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

struct TESForm {
  char formData[0x20];
};
extern void FUN_140d09aa0(BGSSaveGameBuffer *, TESForm *, unsigned);
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long referenceCount;
  void release() {
    if (!(_InterlockedDecrement(&referenceCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  HandleRef handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
struct ReferenceHandle {
  unsigned value;
};
extern bool FUN_140023740(const ReferenceHandle &, ObjectReference *&);

struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[13];
    void (*writePath)(PathingStreamSaveGame *, const void *);
  } *methods;
  BGSSaveGameBuffer *buffer;
};
extern void FUN_140f3fe10(PathingStreamSaveGame *, BGSSaveGameBuffer *);
extern void FUN_140f3fe30(PathingStreamSaveGame *);
struct CombatObject;
extern void FUN_14108bbf0(BGSSaveGameBuffer *, CombatObject *);
extern void FUN_1408ab100(const void *flags, BGSSaveGameBuffer *);
struct BSPathingStreamWrite;
extern void FUN_1424c2480(const void *, PathingStreamSaveGame &);

class BSPathingRequest {
public:
  virtual void Write(BSPathingStreamWrite &) const;
  char requestState[0x138];
};
class CombatPathingRequest : public BSPathingRequest {
public:
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  ReferenceHandle hActor;
  unsigned Flags;
  float fTargetHeight;
  float fSearchRadius;
  float fSearchDistance;
  CombatObject *spSearchArea;
  void *spUpdatingPath;
};
// src: PC_PDB_2019 0x1411ee360
void CombatPathingRequest::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  PathingStreamSaveGame stream;
  FUN_140f3fe10(&stream, apSaveGameBuffer);
  FUN_1424c2480(this, stream);
  {
    ReferenceHandle handle = hActor;
    ObjectReference *ref = 0;
    FUN_140023740(handle, ref);
    ResolvedReference resolved(ref);
    FUN_140d09aa0(apSaveGameBuffer, resolved.value, 0);
    resolved.release();
  }
  FUN_1408ab100(&Flags, apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&fTargetHeight, sizeof(fTargetHeight));
  apSaveGameBuffer->SaveData(&fSearchRadius, sizeof(fSearchRadius));
  apSaveGameBuffer->SaveData(&fSearchDistance, sizeof(fSearchDistance));
  FUN_14108bbf0(apSaveGameBuffer, spSearchArea);
  stream.methods->writePath(&stream, &spUpdatingPath);
  FUN_14108bbf0(apSaveGameBuffer, 0);
  FUN_140f3fe30(&stream);
}
}   // namespace f4m_1411ee360

// @f4 0x1411ee4d0
namespace f4m_1411ee4d0 {
class BGSLoadGameBuffer;
class BSPathingRequest;
class BSPathingStreamRead;
class CombatPathingRequest;
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void *, unsigned int, unsigned int);
};
class BSPathingRequest {
public:
    virtual void Read(BSPathingStreamRead &);
};
class CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
};

bool FUN_14001de60(uint8_t *, uint8_t *);
void FUN_1408ab020(uint8_t *, uint8_t *);

uint8_t FUN_140f3fa20(uint8_t *, uint8_t *);
void FUN_140f3fa40(uint8_t *);
uint8_t * FUN_14108b190(uint8_t *);

inline uint32_t decref_20(uint8_t * v1, uint8_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v1 + 8))(v1);
    }
    return count;
}

// src: PC_PDB_2019 0x1411ee4d0
void CombatPathingRequest::LoadGame(BGSLoadGameBuffer * apLoadGameBuffer)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLoadGameBuffer;
    uint8_t *v1;
    uint8_t *v2;
    int64_t s18 [2];

    FUN_140f3fa20((uint8_t *)s18,a1);
    ((BSPathingRequest *)((uint8_t *)self))->BSPathingRequest::Read(*(BSPathingStreamRead *)((uint8_t *)s18));
    FUN_14001de60 (a1,(uint8_t *)(self + 0x140));
    FUN_1408ab020((uint8_t *)(self + 0x144),a1);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x148), 4, 4);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x14c), 4, 4);
    ((BGSLoadGameBuffer *)(a1))->LoadDataEndian((void *)(self + 0x150), 4, 4);
    v2 = FUN_14108b190(a1);
    v1 = *(uint8_t **)(self + 0x158);
    if (v1 != v2) {
        if (v2 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 8));
        }
        *(uint8_t **)(self + 0x158) = v2;
        if (v1 != (uint8_t *)0x0) {
            v2 = v1 + 8;
            decref_20(v1, v2);
        }
    }
    (*(void (**)(int64_t *, uint8_t *))(s18[0] + 0x70))(s18,self + 0x160);
    FUN_14108b190(a1);
    FUN_140f3fa40((uint8_t *)s18);
    return;
}
}   // namespace f4m_1411ee4d0

// @f4 0x1411ee5d0
namespace f4m_1411ee5d0 {
extern const char DAT_142d7a3c8[];  // "CombatPathingRequestStandard"
extern unsigned DAT_145ada648;
extern unsigned DAT_145ada64c;

extern "C" void FUN_141b10470(unsigned int* crc, const char* text, int caseMode, int flags);

// src: PDB 1.10.155 - CombatPathingRequestStandard::GetType
unsigned int CombatPathingRequestStandard_GetType(void* self)
{
    unsigned int guard = DAT_145ada64c;
    if ((guard & 1) == 0) {
        unsigned int aiCRC = 0;
        DAT_145ada64c = guard | 1;
        FUN_141b10470(&aiCRC, DAT_142d7a3c8, 0, 0);
        DAT_145ada648 = aiCRC;
        return aiCRC;
    }
    return DAT_145ada648;
}
}   // namespace f4m_1411ee5d0

// @f4 0x1411ee630
namespace f4m_1411ee630 {
// src: PC_PDB_2019 0x1411ee630 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_14000d7d0(uint8_t*, uint8_t*);
uint8_t* FUN_1408b7150(uint8_t*);
void FUN_1424c22b0(uint8_t*, uint8_t*);

void FUN_1411ee630(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    uint64_t t5;
    int32_t r6;
    FUN_1424c22b0(self, a1);
    *(uint32_t*)(a1 + 0x140) = *(uint32_t*)(self + 0x140);
    *(uint32_t*)(a1 + 0x144) = *(uint32_t*)(self + 0x144);
    *(uint32_t*)(a1 + 0x14c) = *(uint32_t*)(self + 0x14c);
    FUN_14000d7d0((a1 + 0x160), (self + 0x160));
    t0 = *(uint64_t*)(self + 0x158);
    if ((t0 != (uint64_t)0)) {
        r1 = FUN_1408b7150((uint8_t*)t0);
        v0 = r1;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(a1 + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(a1 + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    t4 = *(uint64_t*)(self + 0x168);
    t5 = *(uint64_t*)(a1 + 0x168);
    if ((t4 != t5)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t*)(a1 + 0x168) = v2;
        if ((t5 != (uint64_t)0)) {
            r6 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t5 + 0x8));
            if ((r6 == 0)) {
                ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5)))(t5, 1);
            }
        }
    }
}
}   // namespace f4m_1411ee630

// @f4 0x1411ee720
namespace f4m_1411ee720 {
extern unsigned int DAT_145ada654;
extern unsigned int DAT_145ada650;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatPathingRequestAdapter type object's CRC getter (it does not use the object).
struct CombatPathingRequestAdapter_1411ee720 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatPathingRequestAdapter", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int CombatPathingRequestAdapter_1411ee720::GetTypeCRC() const
{
    if (!(DAT_145ada654 & 1))
    {
        DAT_145ada654 |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingRequestAdapter", 0, 0);
        DAT_145ada650 = crc;
    }
    return DAT_145ada650;
}
}   // namespace f4m_1411ee720

// @f4 0x1411ee780
namespace f4m_1411ee780 {
class BGSSaveGameBuffer;

class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void WriteObject(void* object);
};

// Stack image of a PathingStreamSaveGame: built and torn down by its out-of-line constructor and destructor.
struct PathingStreamSaveGameData {
    const void* const* vtable;
    BGSSaveGameBuffer* buffer;
};

PathingStreamSaveGameData* FUN_140f3fe10(PathingStreamSaveGameData* stream, BGSSaveGameBuffer* buffer);
void FUN_140f3fe30(PathingStreamSaveGameData* stream);

class CombatPathingRequestAdapter {
public:
    void* GetRequestData() { return reinterpret_cast<uint8_t*>(this) + 0x168; }
    void FUN_1411ee360(BGSSaveGameBuffer* buffer);
    void FUN_1411ee780(BGSSaveGameBuffer* buffer);
};

// Saves the base request, then the adapted request data through a pathing stream.
void CombatPathingRequestAdapter::FUN_1411ee780(BGSSaveGameBuffer* buffer) {
    FUN_1411ee360(buffer);
    PathingStreamSaveGameData stream;
    FUN_140f3fe10(&stream, buffer);
    reinterpret_cast<BSPathingStreamWrite*>(&stream)->WriteObject(GetRequestData());
    FUN_140f3fe30(&stream);
}
}   // namespace f4m_1411ee780

// @f4 0x1411ee7e0
namespace f4m_1411ee7e0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void FUN_1411ee4d0();
void FUN_140f3fa20(uint64_t, uint64_t);
void FUN_140f3fa40(uint64_t);

void FUN_1411ee7e0(int64_t argument1,uint64_t argument2)

{
  int64_t alStack_18 [2];
  
  FUN_1411ee4d0();
  FUN_140f3fa20((uint64_t)(alStack_18),(uint64_t)(argument2));
  (*reinterpret_cast<const StoredCallback1*>((alStack_18[0] + 0x68)))((uint64_t)(alStack_18), (uint64_t)(argument1 + 0x168));
  FUN_140f3fa40((uint64_t)(alStack_18));
  return;
}
}   // namespace f4m_1411ee7e0

// @f4 0x1411ee840
namespace f4m_1411ee840 {
// CombatPathingRequestMultiGoal virtual function slot 8: unless flag bit 1 is set, marks the path state of the given
// context; always reports success.  src: RTTI (owner class)

struct PathState
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	bool marked;     // 10
};

PathState* FUN_141016240(void* a_context);

class CombatPathingRequestMultiGoal  // src: RTTI
{
public:
	bool IsFlag1Set() const { return ((flags >> 1) & 1) != 0; }

	bool FUN_1411ee840(void* a_context);

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint32_t unk140;   // 140
	uint32_t flags;    // 144
};

bool CombatPathingRequestMultiGoal::FUN_1411ee840(void* a_context)
{
	if (!IsFlag1Set())
		FUN_141016240(a_context)->marked = true;
	return true;
}
}   // namespace f4m_1411ee840

// @f4 0x1411eec70
namespace f4m_1411eec70 {
void FUN_1411f1250();

void FUN_1411eec70(void)
{
    FUN_1411f1250();
    return;
}
}   // namespace f4m_1411eec70

// @f4 0x1411eec80
namespace f4m_1411eec80 {
uint8_t * FUN_1411f0730(uint8_t *, uint8_t *);
uint8_t * FUN_1411f0820(uint8_t *, uint8_t *);
inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint8_t * FUN_1411eec80(uint8_t *self, uint8_t *a1)
{
    uint8_t *v1;

    if (((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) && ((!bit_1(*(uint32_t *)(self + 0x144)) || (((uint8_t)self[0x144] & 1) != 0)))) {
        v1 = FUN_1411f0730 (self,a1);
        return v1;
    }
    v1 = FUN_1411f0820 (self,a1);
    return v1;
}
}   // namespace f4m_1411eec80

// @f4 0x1411eecc0
namespace f4m_1411eecc0 {
// src: PC_PDB_2019 0x1411eecc0 (declaration types; members are read and written at byte offsets)

bool FUN_1411f05b0(uint8_t*, uint8_t*);
uint8_t* FUN_14000d7d0(uint8_t*, uint8_t*);
uint8_t* FUN_1408b7150(uint8_t*);
void FUN_1424c22b0(uint8_t*, uint8_t*);

void FUN_1411eecc0(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    FUN_1424c22b0(self, a1);
    *(uint32_t*)(a1 + 0x140) = *(uint32_t*)(self + 0x140);
    *(uint32_t*)(a1 + 0x144) = *(uint32_t*)(self + 0x144);
    *(uint32_t*)(a1 + 0x14c) = *(uint32_t*)(self + 0x14c);
    FUN_14000d7d0((a1 + 0x160), (self + 0x160));
    t0 = *(uint64_t*)(self + 0x158);
    if ((t0 != (uint64_t)0)) {
        r1 = FUN_1408b7150((uint8_t*)t0);
        v0 = r1;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(a1 + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(a1 + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
    FUN_1411f05b0((self + 0x168), (a1 + 0x168));
}
}   // namespace f4m_1411eecc0

// @f4 0x1411eed80
namespace f4m_1411eed80 {
extern unsigned int DAT_145ada65c;
extern unsigned int DAT_145ada658;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatPathingRequestMultiGoal type object's CRC getter (it does not use the object).
struct CombatPathingRequestMultiGoal_1411eed80 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatPathingRequestMultiGoal", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int CombatPathingRequestMultiGoal_1411eed80::GetTypeCRC() const
{
    if (!(DAT_145ada65c & 1))
    {
        DAT_145ada65c |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingRequestMultiGoal", 0, 0);
        DAT_145ada658 = crc;
    }
    return DAT_145ada658;
}
}   // namespace f4m_1411eed80

// @f4 0x1411eede0
namespace f4m_1411eede0 {
__int64 FUN_140d09c70(__int64, int);
void FUN_140d0a110(__int64, int);
void FUN_140f3fe10(__int64, __int64);
void FUN_140f3fe30(__int64);
void FUN_1411ee360();
void FUN_14248b260(__int64, __int64);

void FUN_1411eede0(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    unsigned int value;
    __int64 count;
    __int64 value2;
    __int64 value3;
    __int64 ptr2;
    unsigned int value4;
    float f;
    unsigned int value5;
    unsigned int value6;
    float f2;
    __int64 ptr3;
    __int64 value7;
    FUN_1411ee360();
    FUN_140f3fe10((__int64)&locals, obj2);
    __int64 ptr = obj + 360;
    __int64 index = 0;
    if (ptr != 0) {
        value = *(int*)((char*)obj + 0x178);
    } else {
        value = (unsigned int)index;
    }
    FUN_140d09c70(obj2, value);
    if (value != 0) {
        count = value;
        do {
            value2 = *(__int64*)ptr;
            value3 = (__int64)&locals;
            ptr2 = value2 + index;
            FUN_14248b260(ptr2, value3);
            value4 = *(int*)((char*)obj2 + 0x14);
            f = *(float*)((char*)ptr2 + 0x30);
            value5 = value4 + 4;
            if (value5 > (unsigned int)*(int*)((char*)obj2 + 0x10)) {
                FUN_140d0a110(obj2, value5);
            }
            *(float*)((char*)(__int64)(unsigned int)*(int*)((char*)obj2 + 0x14) + *(__int64*)((char*)obj2 + 8)) = f;
            *(int*)((char*)obj2 + 0x14) = value5;
            value6 = value5 + 4;
            f2 = *(float*)((char*)ptr2 + 0x38);
            if (value6 > (unsigned int)*(int*)((char*)obj2 + 0x10)) {
                FUN_140d0a110(obj2, value6);
            }
            ptr3 = (unsigned int)*(int*)((char*)obj2 + 0x14);
            value7 = *(__int64*)((char*)obj2 + 8);
            index += 64;
            *(float*)((char*)ptr3 + value7) = f2;
            *(int*)((char*)obj2 + 0x14) = value6;
            --count;
        } while (count != 0);
    }
    unsigned int value8 = *(int*)((char*)obj2 + 0x14);
    unsigned int value9 = *(int*)((char*)obj + 0x198);
    unsigned int value10 = value8 + 4;
    if (value10 > (unsigned int)*(int*)((char*)obj2 + 0x10)) {
        FUN_140d0a110(obj2, value10);
    }
    *(int*)((char*)(__int64)(unsigned int)*(int*)((char*)obj2 + 0x14) + *(__int64*)((char*)obj2 + 8)) = value9;
    __int64 value11 = (__int64)&locals;
    *(int*)((char*)obj2 + 0x14) = value10;
    FUN_140f3fe30(value11);
}
}   // namespace f4m_1411eede0
