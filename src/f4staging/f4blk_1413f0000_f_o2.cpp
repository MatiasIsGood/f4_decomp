// src/f4staging/f4blk_1413f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1413ff200
namespace f4m_1413ff200 {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int FUN_140466520(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = FUN_140466520(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct MoveVector { float x,y,z; };
struct MoveToFunctor {
    char baseState[0x28];
    unsigned target;
    MoveVector position, rotation;
    unsigned char matchRotation, useTargetCoordinates;
};
extern bool FUN_1413fede0(const MoveToFunctor*, BinaryOutput*);
extern bool FUN_14135b960(BinaryOutput*, const unsigned&);

bool FUN_1413ff200(const MoveToFunctor* move, BinaryOutput* stream) {
    if (!FUN_1413fede0(move, stream) || !FUN_14135b960(stream,move->target)) return false;
    {
        float value = move->position.x;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->position.y;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->position.z;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->rotation.x;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->rotation.y;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->rotation.z;
        if (stream->put(value)) goto failed;
    }
    {
        unsigned char value = move->matchRotation != 0;
        if (stream->put(value)) goto failed;
    }
    {
        unsigned char value = move->useTargetCoordinates != 0;
        if (stream->put(value)) goto failed;
    }
    return true;
failed:
    return false;
}
}   // namespace f4m_1413ff200

// @f4 0x1413ff570
namespace f4m_1413ff570 {
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const;
  virtual size_t GetPosition() const;
  virtual unsigned Seek(size_t, unsigned) const;
  virtual unsigned Read(size_t, void *) const;
  template <class T> bool read(T &value) const {
    T local;
    if (Read(sizeof(T), &local))
      return false;
    value = local;
    return true;
  }
};
struct FloatRead {
  float value;
  unsigned error;
  bool read(const BSStorage &storage, float &destination) {
    error = storage.Read(sizeof(value), &value);
    if (error)
      return false;
    destination = value;
    return true;
  }
};
struct ScriptPolicy {
  virtual ~ScriptPolicy();
  volatile long references;
};
struct PolicyPtr {
  ScriptPolicy *policy;
  void assign(ScriptPolicy *next) {
    ScriptPolicy *old = policy;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->references);
      policy = next;
      if (old) {
        unsigned count = _InterlockedDecrement(&old->references);
        if (!count)
          delete old;
      }
    }
  }
};
struct ScriptRuntime {
  char state[0xb0];
  ScriptPolicy *policy;
};
extern ScriptRuntime *DAT_1458d3308;
extern bool FUN_1413594c0(const BSStorage &, unsigned &);
extern bool FUN_14135ba10(const BSStorage &, unsigned &, bool &);
extern bool FUN_1413fee80(void *, const BSStorage &);
namespace GameScript {
namespace {
class MoveToFunctor {
  char baseState[8];
  PolicyPtr policy;
  unsigned container;
  unsigned short uniqueID;
  bool resolved;

  char baseTail[8];
  unsigned handle;
  struct Point {
    float x, y, z;
  } position, rotation;
  bool matchRotation, useTargetCoordinates;

protected:
  virtual bool LoadImpl(const BSStorage &, unsigned, bool &);
};
unsigned const legacyVersion = 7;
// src: PC_PDB_2019 0x1413ff570
bool MoveToFunctor::LoadImpl(const BSStorage &aStorage,
                             unsigned aScriptSaveVersion, bool &arDataValid) {
  bool success;
  if (aScriptSaveVersion >= legacyVersion)
    success = FUN_1413fee80(this, aStorage);
  else {
    unsigned refOrContainer = 0;
    success = FUN_1413594c0(aStorage, refOrContainer);
    uniqueID = 0;
    container = refOrContainer;
    policy.assign(DAT_1458d3308->policy);
    resolved = false;
  }
  if (success && FUN_14135ba10(aStorage, handle, arDataValid)) {
    {
      FloatRead input;
      if (!input.read(aStorage, position.x))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, position.y))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, position.z))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, rotation.x))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, rotation.y))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, rotation.z))
        goto failed;
    }
    success = true;
  } else {
  failed:
    success = false;
  }
  unsigned char flag = 0;
  success = success && aStorage.read(flag);
  matchRotation = flag != 0;
  success = success && aStorage.read(flag);
  useTargetCoordinates = flag != 0;
  return success;
}
} // namespace
} // namespace GameScript
}   // namespace f4m_1413ff570

// @f4 0x1413ff7a0
namespace f4m_1413ff7a0 {
union Word_1413ff7a0
{
    uint64_t all;              
    uint32_t low;              
};

struct Result_1413ff7a0
{
    Word_1413ff7a0 unk00;      
    uint64_t unk08;            
};

extern Word_1413ff7a0 DAT_145a69250;
extern uint64_t DAT_145a69258;
extern uint32_t DAT_145a69260;
extern uint8_t DAT_142bd23c0;

void FUN_1403ee090(void* tag, int first, int second);
void FUN_142936bcc(void* ptr);
void FUN_1426f0fb0(Result_1413ff7a0* result, const Word_1413ff7a0* state);

Result_1413ff7a0* FUN_1413ff7a0(void* unused, Result_1413ff7a0* result, void* tag)
{
    FUN_1403ee090(tag, 0, 0);

    uint32_t flags = DAT_145a69260;
    if ((flags & 1) == 0)
    {
        DAT_145a69250.all = 0;
        DAT_145a69250.low = 0;
        DAT_145a69258 = 0;
        DAT_145a69260 = flags | 1;
        FUN_142936bcc(&DAT_142bd23c0);
    }

    result->unk00.all = 0;
    (&result->unk00.low)[0] = 0;
    result->unk08 = 0;
    FUN_1426f0fb0(result, &DAT_145a69250);
    return result;
}
}   // namespace f4m_1413ff7a0

// @f4 0x1413ff820
namespace f4m_1413ff820 {
void FUN_1413fede0();

void FUN_1413ff820(void)
{
    FUN_1413fede0();
    return;
}
}   // namespace f4m_1413ff820

// @f4 0x1413ff830
namespace f4m_1413ff830 {
// Script latent functor: restores the reference to move from a save.


// src: RTTI
class BSStorage;

struct Object_1413ff830
{
    virtual void unk00();
    virtual void unk08();  // +0x08
    long refCount;     // +0x08
};

struct ObjectRef_1413ff830
{
    char pad00[0x14];
    unsigned int formID;           // +0x14
    char pad18[0x08];
    Object_1413ff830 handleRef;  // +0x20
};

struct ObjectRefPtr_1413ff830
{
    ObjectRef_1413ff830* p;

    ObjectRefPtr_1413ff830() : p(0) {}
};

struct VMObject_1413ff830
{
    virtual ~VMObject_1413ff830();
    long refCount;  // +0x08
};

struct VMPtr_1413ff830
{
    VMObject_1413ff830* p;

    VMPtr_1413ff830& operator=(const VMPtr_1413ff830& rhs)
    {
        VMObject_1413ff830* other = rhs.p;
        VMObject_1413ff830* old = p;
        if (other != old) {
            if (other)
                _InterlockedIncrement(&other->refCount);
            p = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

struct Object2_1413ff830
{
    char pad00[0xb0];
    VMPtr_1413ff830 impl;  // +0xb0
};

struct Global_1413fee80;
struct Source_1413fde20;
struct Target_1413fee80;
struct Reader_1413fee80;

extern Global_1413fee80* DAT_1458d3308;

bool FUN_14135ba10(Source_1413fde20*,uint32_t*,void*);
bool FUN_14000ab60(unsigned int& arHandle, ObjectRefPtr_1413ff830& arPtr);
bool FUN_1413fee80(Target_1413fee80*,Reader_1413fee80*);

class MoveToOwnEditorLocFunctor_1413ff830
{
public:
    void* vtable;             // +0x00
    void* pad08;               // +0x08
    VMPtr_1413ff830 vm;        // +0x10
    unsigned int stackID;      // +0x18
    unsigned short status;     // +0x1c
    bool done;                 // +0x1e

    bool FUN_1413ff830(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
};

// src: PC_PDB_2019 0x1413ff830
bool MoveToOwnEditorLocFunctor_1413ff830::FUN_1413ff830(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid)
{
    if (aScriptSaveVersion < 11) {
        unsigned int objToMove = 0;
        bool result = FUN_14135ba10((Source_1413fde20*)&aStorage, &objToMove, &arDataValid);
        ObjectRefPtr_1413ff830 spobj;
        FUN_14000ab60(objToMove, spobj);
        if (spobj.p) {
            stackID = spobj.p->formID;
            status = 0;
            vm = ((Object2_1413ff830*)DAT_1458d3308)->impl;
            done = false;
            Object_1413ff830* ref = &spobj.p->handleRef;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
                ref->unk08();
        }
        return result;
    }
    return FUN_1413fee80((Target_1413fee80*)this, (Reader_1413fee80*)&aStorage);
}
}   // namespace f4m_1413ff830

// @f4 0x1413ffbe0
namespace f4m_1413ffbe0 {
// src: PC_PDB_2019 0x1413ffbe0
// GameScript::`anonymous namespace'::DamageObjectFunctor::SaveImpl, virtual function slot 5.
// Saves the damage functor: the object reference handle and then the damage amount.

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
        kError   = 1
    };

    class StreamBuffer
    {
    public:
        uint32_t uiBufferSize;   // +0x00
        uint32_t uiBufferUsed;   // +0x04
        void*    pBufferStart;   // +0x08
        void*    pCurrent;       // +0x10
    };
}

class BSStorage
{
public:
    virtual BSStorageDefs::ErrorCode GetSize(uint64_t& uiSize) const = 0;
    virtual BSStorageDefs::ErrorCode Open(const char* pcPath, bool bWrite) = 0;
    virtual BSStorageDefs::ErrorCode Close() = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t iOffset, int eMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(void* pData, uint64_t uiSize) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t uiSize, const uint8_t* pData) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(const T& data)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;

            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            *static_cast<T*>(pBuffer->pCurrent) = data;
            pBuffer->pCurrent = static_cast<char*>(pBuffer->pCurrent) + sizeof(T);
            return BSStorageDefs::kSuccess;
        }

        return Write(sizeof(T), reinterpret_cast<const uint8_t*>(&data));
    }

    uint64_t unk08;                                       // +0x08
    BSStorageDefs::StreamBuffer* upStreamBuffer;          // +0x10
    bool UseStreamBuffer;                                 // +0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t uiSize);
};

bool FUN_14135b960(BSStorage& arStorage, const void* pcHandle);

namespace GameScript
{
namespace
{
    class DamageObjectFunctor
    {
    public:
        virtual bool SaveImpl(BSStorage& arStorage) const;

        uint64_t unk00;       // +0x00
        uint32_t objRef;      // +0x10
        float    fDamage;     // +0x14
    };

    bool DamageObjectFunctor::SaveImpl(BSStorage& arStorage) const
    {
        if (FUN_14135b960(arStorage, &objRef))
        {
            float fStoredDamage = fDamage;

            if (arStorage.Write(fStoredDamage) == BSStorageDefs::kSuccess)
                return true;
        }

        return false;
    }
}
}
}   // namespace f4m_1413ffbe0

// @f4 0x1413ffc90
namespace f4m_1413ffc90 {
class SaveGameBuffer {
public:
    virtual ~SaveGameBuffer();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int Read(uint32_t size, void* data);
};

class IVirtualMachine {
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

template <class T>
struct BSTSmartPointer {
    T* object;

    void operator=(const BSTSmartPointer& other)
    {
        T* old = object;
        T* incoming = other.object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->Destroy(1);
            }
        }
    }
};

struct GameVM {
    BSTSmartPointer<IVirtualMachine>& GetVM() { return *reinterpret_cast<BSTSmartPointer<IVirtualMachine>*>(reinterpret_cast<uint8_t*>(this) + 0xb0); }
};

extern GameVM* DAT_1458d3308;

struct ObjectHandleData;

bool FUN_14135ba10(SaveGameBuffer* buffer, ObjectHandleData* target, void* context);

struct DamageObjectFunctor {
    const void* const* vtable;
    uint64_t unk08;
    uint32_t target;
    float damage;
    BSTSmartPointer<IVirtualMachine> vm;

    ObjectHandleData* GetTarget() { return reinterpret_cast<ObjectHandleData*>(&target); }

    bool FUN_1413ffc90(SaveGameBuffer* buffer, void* unused, void* context);
};

// Loads the functor's target and damage from the save, then takes the current script VM.
bool DamageObjectFunctor::FUN_1413ffc90(SaveGameBuffer* buffer, void*, void* context)
{
    bool loaded;
    float value;
    if (FUN_14135ba10(buffer, GetTarget(), context) && buffer->Read(4, &value) == 0) {
        damage = value;
        loaded = true;
    } else {
        loaded = false;
    }
    vm = DAT_1458d3308->GetVM();
    return loaded;
}
}   // namespace f4m_1413ffc90
