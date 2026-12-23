// src/f4staging/f4blk_1406d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <float.h>

// @f4 0x1406db000
namespace f4m_1406db000 {
class BGSProcedureFollowTo; // src: RTTI
class IProcedure;           // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>     ProcedureFollowToCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03138;
extern "C" uint64_t      DAT_145a053d0;
extern "C" uint32_t      DAT_145a053d8;
extern "C" void          DAT_142bba2f0();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureFollowToFactory() // src: RTTI
{
    DAT_145a03138.Assign( "FollowTo" );

    if ( ( DAT_145a053d8 & 1 ) == 0 )
    {
        DAT_145a053d8 |= 1;
        void* self = new ( &DAT_145a053d0 )
            AutoRegisterFactory<ProcedureFollowToCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03138.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03138, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a053d0 ) AutoRegisterCreator<BGSProcedureFollowTo, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bba2f0 );
    }
}
}   // namespace f4m_1406db000

// @f4 0x1406db130
namespace f4m_1406db130 {
uint64_t FUN_140837520(uint64_t);
uint64_t FUN_140837540(uint64_t, uint32_t, float, uint32_t, uint8_t);

extern unsigned char DAT_142cf4cf8[];
extern uint32_t DAT_14373dd50;
extern float DAT_14373dd68;

uint64_t FUN_1406db130(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cf4cf8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    FUN_140837520((arg1 + 0x48));
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x5c) = 0x43000000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 0x43800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x64) = 0x7f7fffff;
    *reinterpret_cast<uint16_t*>(arg1 + 0x6c) = static_cast<uint16_t>(0);
    const uint32_t value17 = DAT_14373dd50;
    const float value18 = DAT_14373dd68;
    FUN_140837540(arg1 + 0x48, value17, value18, 0x96, 1);
    return arg1;
}
}   // namespace f4m_1406db130

// @f4 0x1406db1e0
namespace f4m_1406db1e0 {
struct Object;
struct Type1_40;
class Type2_38;
struct Type3_30;
class Type4_28;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Type4_28* p28;
	Type3_30* p30;
	Type2_38* p38;
	Type1_40* p40;
};

struct Type1_40
{
	volatile long u0;
};

class Type2_38
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type3_30
{
	volatile long u0;
};

class Type4_28
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cf4cf8[];
extern void* DAT_142c49808[];
void FUN_1406db3e0();
void FUN_14249c4f0(Type1_40*);
void FUN_141b0f450(void*, void*);
void FUN_14000da30(Type3_30*, unsigned int);

void FUN_1406db1e0(Object* apThis)
{
	apThis->pVtable = DAT_142cf4cf8;
	FUN_1406db3e0();
	Type1_40* v0 = apThis->p40;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	FUN_14249c4f0(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v0, false);
	}
	}
	Type2_38* v1 = apThis->p38;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	Type3_30* v2 = apThis->p30;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u0))
	{
	FUN_14000da30(v2, 1);
	}
	}
	Type4_28* v3 = apThis->p28;
	if (v3)
	{
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0(1);
	}
	}
	apThis->pVtable = DAT_142c49808;
}
}   // namespace f4m_1406db1e0

// @f4 0x1406db2b0
namespace f4m_1406db2b0 {
struct Object_6db2b0;
struct Object2_6db2b0;
struct Object3_6db2b0;
struct Object4_6db2b0;
struct Object5_6db2b0;
struct Object6_6db2b0;
struct Object7_6db2b0;

struct Object_6db2b0
{
    Object5_6db2b0* m0;
};

struct Object2_6db2b0
{
    Object3_6db2b0* m0;
};

struct Object3_6db2b0
{
    virtual void* vf0(int);
    int m8;
};

struct Object4_6db2b0
{
    uint8_t pad0[0x6b];
    unsigned char m6b;
};

struct Object5_6db2b0
{
    uint8_t pad0[0xb8];
    void* mb8;
    uint8_t padc0[0x240];
    void* m300;
};

struct Object6_6db2b0
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7_6db2b0
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj48_6db2b0
{
    Object6_6db2b0* m0;
};

extern "C" int DAT_1438cce04;
extern "C" void FUN_1403b55f0(void*, int);
extern "C" Object2_6db2b0* FUN_140dadbf0(void*);
extern "C" void* FUN_140e0f2c0(void*, void*);
extern "C" void FUN_140e2a2f0(void*, void*);
extern "C" void FUN_140f285a0(void*, int);

void FUN_1406db2b0(Object4_6db2b0* apArg1, Object_6db2b0* apArg2)
{
    StackObj48_6db2b0 tmp;
    int tmp2;
    Object5_6db2b0* value = apArg2->m0;
    tmp.m0 = 0;
    FUN_140e0f2c0(value, &tmp);
    Object2_6db2b0* result2 = (Object2_6db2b0*)FUN_140dadbf0(value);
    Object3_6db2b0* value6 = result2->m0;
    if (result2->m0 != 0)
    {
        void* value4 = result2->m0;
        _InterlockedIncrement((long*)&result2->m0->m8);
        if (value4 != 0)
        {
            FUN_140f285a0(value4, 0);
        }
        value6 = (Object3_6db2b0*)value4;
    }
    if (tmp.m0 != 0)
    {
        Object2_6db2b0* result4 = (Object2_6db2b0*)FUN_140dadbf0(tmp.m0);
        void* value11 = result4->m0;
        if (result4->m0 != 0)
        {
            Object3_6db2b0* value8 = result4->m0;
            _InterlockedIncrement((long*)&result4->m0->m8);
            if (value8 != 0)
            {
                FUN_140f285a0(value8, 0);
                if (_InterlockedDecrement((long*)&value8->m8) == 0)
                {
                    value8->vf0(-1 + 2);
                }
            }
            value11 = value8;
        }
    }
    if (apArg1->m6b != 0 && value->mb8 != 0)
    {
        FUN_1403b55f0(value->mb8, 0);
    }
    if (value->m300 != 0)
    {
        void* value13 = value->m300;
        tmp2 = DAT_1438cce04;
        FUN_140e2a2f0(value13, &tmp2);
    }
    if (value6 != 0)
    {
        if (_InterlockedDecrement((long*)&value6->m8) == 0)
        {
            value6->vf0(1);
        }
    }
    int value19 = -1;
    if (tmp.m0 != 0)
    {
        Object7_6db2b0* sub = (Object7_6db2b0*)&tmp.m0->m20;
        value19 = _InterlockedExchangeAdd((long*)&sub->m8, -1) - 1;
        if ((value19 & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_1406db2b0

// @f4 0x1406db3e0
namespace f4m_1406db3e0 {
// An object the follow procedure holds: virtual slot 23 (vtable offset 0xB8) gives the key its handler is filed under.
class FollowExecObjectVirtuals23 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void* GetHandlerKey();  // 23
};

// A handler for such objects: virtual slot 2 releases one.
class FollowExecHandler {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(FollowExecObjectVirtuals23* object);  // 2
};

// The follow procedure's running state.
struct FollowExecState {
    void* vtable;                           // 00
    uint32_t targetHandle;                  // 08
    FollowExecObjectVirtuals23* object10;   // 10
    FollowExecObjectVirtuals23* object18;   // 18
    FollowExecObjectVirtuals23* object20;   // 20
    char unk28[0x20];                       // 28
    char timer[0x08];                       // 48
};

extern uint32_t DAT_1438cce04;  // the invalid reference handle
extern uint32_t DAT_14373dd50;  // the follow timer's interval setting value
extern float DAT_14373dd68;     // the follow timer's duration setting value

void* FUN_140005480();                                          // the handler registry
FollowExecHandler* FUN_140004370(void* registry, void* key);    // the handler for a key, or NULL
void FUN_140837540(void* timer, uint32_t interval, float duration, uint32_t unk1, bool unk2);  // restarts a timer

// Hands an object back to its handler.
inline void FollowExecRelease(FollowExecObjectVirtuals23* object)
{
    if (object) {
        FollowExecHandler* handler = FUN_140004370(FUN_140005480(), object->GetHandlerKey());
        if (handler) {
            handler->Release(object);
        }
    }
}

// src: RTTI .?AVBGSProcedureFollowExecState@@, virtual function slot 2; the real name is not known yet.
// Clears the state: hands its three objects back to their handlers, forgets them and the target, and restarts its
// timer from the follow settings.
void FUN_1406db3e0(FollowExecState* state)
{
    FollowExecRelease(state->object10);
    FollowExecRelease(state->object18);
    FollowExecRelease(state->object20);
    state->object10 = NULL;
    state->object18 = NULL;
    state->object20 = NULL;
    state->targetHandle = DAT_1438cce04;
    FUN_140837540(state->timer, DAT_14373dd50, DAT_14373dd68, 0x96, true);
}
}   // namespace f4m_1406db3e0

// @f4 0x1406db4f0
namespace f4m_1406db4f0 {
struct Arg1;
struct Type1_0;
struct Type2_0;
struct Object;
struct Local10;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned int DAT_145aa4390;
extern unsigned __int64 DAT_1458d0ac0;
void FUN_140e2a2f0(unsigned __int64, void*);
unsigned int FUN_140db8920(Type2_0*);
void FUN_1406de620(Object*, Arg1*, unsigned int);
void FUN_1406dbfd0(Object*, Arg1*, unsigned int);
float FUN_140d1dae0(unsigned __int64);
void FUN_140e291d0(unsigned __int64, float, unsigned char);

void FUN_1406db4f0(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	Local10 kLocal10;
	Type2_0* v0 = (Type2_0*)apArg1->p0->p0;
	unsigned __int64 v1 = apArg1->p0->p0->u300;
	if (v1)
	{
	kLocal10.u0 = apThis->u8;
	FUN_140e2a2f0(v1, &kLocal10);
	unsigned int r1 = FUN_140db8920(v0);
	if ((unsigned int)r1)
	{
	if ((unsigned int)r1 != 1)
	{
	if (((unsigned int)r1 + 0xfffffffe) <= 1)
	{
	FUN_1406de620(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	}
	return;
	}
	FUN_1406dbfd0(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	if (apThis->u8 == DAT_145aa4390)
	{
	float r4 = FUN_140d1dae0(DAT_1458d0ac0);
	FUN_140e291d0(v1, r4 - 1.0f, 1);
	}
	}
	else
	{
	FUN_1406dbfd0(apThis, apArg1, (unsigned char)((unsigned char)auiArg2));
	}
	}
}
}   // namespace f4m_1406db4f0

// @f4 0x1406db5d0
namespace f4m_1406db5d0 {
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

struct TESForm {
  char formData[0x20];
};
extern void FUN_140d09aa0(BGSSaveGameBuffer *, TESForm *, bool);
extern void FUN_140d09b30(BGSSaveGameBuffer *, const char *, bool);
struct TypeName;
extern const char *FUN_141b41fe0(const TypeName *);
struct ProcedureItem {
  struct Methods {
    void (*baseMethods[23])();
    const TypeName *(*type)(ProcedureItem *);
    void (*save)(ProcedureItem *, BGSSaveFormBuffer *);
  } *methods;
};
struct ProcedureState {
  struct Methods {
    void (*baseMethods[6])();
    void (*save)(ProcedureState *, BGSSaveFormBuffer *, void *);
  } *methods;
};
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
extern bool FUN_14000ab60(const ReferenceHandle &, ObjectReference *&);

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

struct BGSProcedureFollowExecState {
  void *methods;
  ReferenceHandle followHandle;
  ProcedureItem *target, *location, *destination;
  SavedPath *path;
  void *followData;
  SavedPath *previousPath;
  char savedLocation[0x14];
  float delay, distance, speed, timer;
  char followState[4];
  bool flags[6];
  void SaveGame(BGSSaveFormBuffer *out, void *context) const;
};
// src: RTTI BGSProcedureFollowExecState, save virtual
void BGSProcedureFollowExecState::SaveGame(BGSSaveFormBuffer *out,
                                           void *) const {
  bool hasTarget = target != 0, hasLocation = location != 0,
       hasDestination = destination != 0;
  {
    ReferenceHandle handle = followHandle;
    ObjectReference *ref = 0;
    FUN_14000ab60(handle, ref);
    ResolvedReference resolved(ref);
    FUN_140d09aa0(out, resolved.value, false);
    resolved.release();
  }
  out->SaveData(&hasTarget, sizeof(hasTarget));
  if (hasTarget) {
    FUN_140d09b30(out, FUN_141b41fe0(target->methods->type(target)), false);
    target->methods->save(target, out);
  }
  out->SaveData(&hasLocation, sizeof(hasLocation));
  if (hasLocation) {
    FUN_140d09b30(out, FUN_141b41fe0(location->methods->type(location)), false);
    location->methods->save(location, out);
  }
  out->SaveData(&hasDestination, sizeof(hasDestination));
  if (hasDestination) {
    FUN_140d09b30(out, FUN_141b41fe0(destination->methods->type(destination)),
                  false);
    destination->methods->save(destination, out);
  }
  out->SaveData(&distance, sizeof(distance));
  out->SaveData(&speed, sizeof(speed));
  out->SaveData(&timer, sizeof(timer));
  PathingStreamSaveGame archive;
  FUN_140f3fe10(&archive, out);
  SavedPath *first = path;
  if (first)
    _InterlockedIncrement(&first->references);
  archive.methods->writePath(&archive, &first);
  out->SaveData(&flags[0], sizeof(flags[0]));
  out->SaveData(&flags[1], sizeof(flags[1]));
  out->SaveData(&flags[2], sizeof(flags[2]));
  out->SaveData(&flags[3], sizeof(flags[3]));
  out->SaveData(&flags[4], sizeof(flags[4]));
  SavedPath *previous = previousPath;
  if (previous)
    _InterlockedIncrement(&previous->references);
  archive.methods->writePath(&archive, &previous);
  SavedPath::release(previous);
  archive.methods->writeLocation(&archive, &savedLocation);
  out->SaveData(&delay, sizeof(delay));
  out->SaveData(&flags[5], sizeof(flags[5]));
  SavedPath::release(first);
  FUN_140f3fe30(&archive);
}
}   // namespace f4m_1406db5d0

// @f4 0x1406db9b0
namespace f4m_1406db9b0 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};

// src: RTTI (BSPathingSolution)
class BSPathingSolution
{
public:
    virtual ~BSPathingSolution();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSActorPathingMessageQueue)
class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue* FUN_14000d3a0();                 // constructor
    void* FUN_14000da30(uint32_t flags);                          // scalar deleting destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { FUN_14000da30(1); }

    volatile long m_refCount;   // 00
    uint8_t pad04[0x38 - 0x04];
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    __forceinline BSTSmartPointer& operator=(T* pointer)
    {
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                old->Destroy();
        }
        return *this;
    }

    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U>& other)
    {
        return *this = static_cast<T*>(other.m_pointer);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (BSPathManager)
class BSPathManager
{
public:
    static BSPathManager* QInstance();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool async);
};

extern bool DAT_14373dc60;      // allows the target-not-following path

// src: PC_PDB_2019 (CompanionWarpUtil)
struct CompanionWarpUtil
{
    uint8_t pad00[0x0c];
};

// src: PC_PDB_2019 (BGSProcedureFollowExecState)
class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*);

    // src: reasoned name (sets TargetNotFollowingPath and starts the path build)
    __forceinline void SetTargetNotFollowingPath(bool value)
    {
        bool& current = TargetNotFollowingPath;
        if (current != value && current) {
            ClearTargetNotFollowingPathData();
            fDelayUntilMove = FLT_MAX;
        }
        current = value;
        if (value && spTargetNotFollowingPathRequest.m_pointer && !spTargetNotFollowingPathNextPath.m_pointer) {
            void* memory = GetMemoryManager().Allocate(sizeof(BSActorPathingMessageQueue), 0, false);
            BSActorPathingMessageQueue* queue = 0;
            if (memory)
                queue = static_cast<BSActorPathingMessageQueue*>(memory)->FUN_14000d3a0();
            spTargetNotFollowingPathBuildingQueue = queue;
            BSTSmartPointer<BSPathingRequest> request(spTargetNotFollowingPathRequest);
            BSPathManager::QInstance()->BuildPath(request, spTargetNotFollowingPathBuildingQueue, true);
            request.Release();
        }
    }

protected:
    void ClearTargetNotFollowingPathData();

public:
    BSPointerHandle<TESObjectREFR> hTarget;                                             // 08
    const IAIWorldLocation* pEndWhenFollowerAtLocation;                                 // 10
    const IAIWorldLocation* pEndWhenLeaderAtLocation;                                   // 18
    const IAIWorldLocation* pEndWhenLeaderLeavesLocation;                               // 20
    BSTSmartPointer<PathingRequest> spRequest;                                          // 28
    BSTSmartPointer<BSActorPathingMessageQueue> spTargetNotFollowingPathBuildingQueue;  // 30
    BSTSmartPointer<PathingRequest> spTargetNotFollowingPathRequest;                    // 38
    BSTSmartPointer<BSPathingSolution> spTargetNotFollowingPathNextPath;                // 40
    CompanionWarpUtil WarpUtil;                                                         // 48
    float SpliceParameter;                                                              // 54
    float fPursueTimer;                                                                 // 58
    float fFollowRadiusMin;                                                             // 5c
    float fFollowRadiusMax;                                                             // 60
    float fDelayUntilMove;                                                              // 64
    bool bNeedLOS;                                                                      // 68
    bool bAccompany;                                                                    // 69
    bool bOnlyNeedLOS;                                                                  // 6a
    bool bWarnToLeave;                                                                  // 6b
    bool bProtectLeader;                                                                // 6c
    bool TargetNotFollowingPath;                                                        // 6d
};

// src: reasoned name (exchanges two values)
template <class T>
inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// src: PC_PDB_2019 0x1406db9b0
void BGSProcedureFollowExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasEndWhenFollowerAtLocation = false;
    bool bhasEndWhenLeaderAtLocation = false;
    bool bhasEndWhenLeaderLeavesLocation = false;
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenFollowerAtLocation, sizeof(bhasEndWhenFollowerAtLocation), sizeof(bhasEndWhenFollowerAtLocation));
    if (bhasEndWhenFollowerAtLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenFollowerAtLocation = location;
        string.FUN_141b41e60();
    }
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenLeaderAtLocation, sizeof(bhasEndWhenLeaderAtLocation), sizeof(bhasEndWhenLeaderAtLocation));
    if (bhasEndWhenLeaderAtLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenLeaderAtLocation = location;
        string.FUN_141b41e60();
    }
    apLoadGameBuffer->LoadDataEndian(&bhasEndWhenLeaderLeavesLocation, sizeof(bhasEndWhenLeaderLeavesLocation), sizeof(bhasEndWhenLeaderLeavesLocation));
    if (bhasEndWhenLeaderLeavesLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pEndWhenLeaderLeavesLocation = location;
        string.FUN_141b41e60();
    }
    apLoadGameBuffer->LoadDataEndian(&fPursueTimer, sizeof(fPursueTimer), sizeof(fPursueTimer));
    apLoadGameBuffer->LoadDataEndian(&fFollowRadiusMin, sizeof(fFollowRadiusMin), sizeof(fFollowRadiusMin));
    apLoadGameBuffer->LoadDataEndian(&fFollowRadiusMax, sizeof(fFollowRadiusMax), sizeof(fFollowRadiusMax));
    PathingStreamLoadGame stream;
    stream.FUN_140f3fa20(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spRequest = sprequest;
    apLoadGameBuffer->LoadDataEndian(&bNeedLOS, sizeof(bNeedLOS), sizeof(bNeedLOS));
    apLoadGameBuffer->LoadDataEndian(&bAccompany, sizeof(bAccompany), sizeof(bAccompany));
    apLoadGameBuffer->LoadDataEndian(&bOnlyNeedLOS, sizeof(bOnlyNeedLOS), sizeof(bOnlyNeedLOS));
    apLoadGameBuffer->LoadDataEndian(&bWarnToLeave, sizeof(bWarnToLeave), sizeof(bWarnToLeave));
    apLoadGameBuffer->LoadDataEndian(&bProtectLeader, sizeof(bProtectLeader), sizeof(bProtectLeader));
    stream.Stream().ReadRequest(sprequest);
    spTargetNotFollowingPathRequest = sprequest;
    stream.Stream().ReadSolution(spTargetNotFollowingPathNextPath);
    apLoadGameBuffer->LoadDataEndian(&SpliceParameter, sizeof(SpliceParameter), sizeof(SpliceParameter));
    apLoadGameBuffer->LoadDataEndian(&TargetNotFollowingPath, sizeof(TargetNotFollowingPath), sizeof(TargetNotFollowingPath));
    SetTargetNotFollowingPath(TargetNotFollowingPath && DAT_14373dc60);
    if (fFollowRadiusMin > fFollowRadiusMax)
        Swap(fFollowRadiusMin, fFollowRadiusMax);
    sprequest.Release();
    stream.FUN_140f3fa40();
}
}   // namespace f4m_1406db9b0

// @f4 0x1406dbf10
namespace f4m_1406dbf10 {
class ActorProcess;
class Actor
{
public:
    unsigned char actorState[0x300];
    ActorProcess* currentProcess;
};
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
private:
    unsigned char loadState[0x20];
};
class BGSLoadFormData
{
public:
    Actor* GetActor();
    unsigned char formState[0x20];
    uint16_t flags;
    bool SkipActorInitialization() const { return ((flags >> 5) & 1) != 0; }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};
class IAIWorldLocation
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void InitLoadGame(BGSLoadFormBuffer*) const;
};
class CompanionWarpUtil
{
public:
    void Initialize(unsigned int, float, unsigned int, bool);
    unsigned char state[12];
};
class TESObjectREFR;
template<unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle
{
public:
    unsigned int value;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

extern void FUN_140e2a2f0(ActorProcess*, const ReferenceHandle&);
extern unsigned int DAT_14373dd50;
extern float DAT_14373dd68;

class IProcedureTreeExecState
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void InitLoadGame(BGSLoadFormBuffer*);
};
template<class Item, class Base> class BGSTypedItem : public Base {};

class BGSProcedureFollowExecState : public BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    ReferenceHandle hTarget;
    const IAIWorldLocation* pEndWhenFollowerAtLocation;
    const IAIWorldLocation* pEndWhenLeaderAtLocation;
    const IAIWorldLocation* pEndWhenLeaderLeavesLocation;
    void* spRequest;
    void* spTargetNotFollowingPathBuildingQueue;
    void* spTargetNotFollowingPathRequest;
    void* spTargetNotFollowingPathNextPath;
    CompanionWarpUtil WarpUtil;
};

// src: PC_PDB_2019 0x1406dbf10
void BGSProcedureFollowExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!apLoadGameBuffer->SkipActorInitialization())
    {
        Actor* actor = apLoadGameBuffer->GetActor();
        if (actor && actor->currentProcess)
        {
            ReferenceHandle target = hTarget;
            FUN_140e2a2f0(actor->currentProcess, target);
        }
    }
    WarpUtil.Initialize(DAT_14373dd50, DAT_14373dd68, 150, true);
    if (pEndWhenFollowerAtLocation)
        pEndWhenFollowerAtLocation->InitLoadGame(apLoadGameBuffer);
    if (pEndWhenLeaderAtLocation)
        pEndWhenLeaderAtLocation->InitLoadGame(apLoadGameBuffer);
    if (pEndWhenLeaderLeavesLocation)
        pEndWhenLeaderLeavesLocation->InitLoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1406dbf10
