// src/f4staging/f4blk_141400000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <new>
#include <stdlib.h>

// @f4 0x14140f1a0
namespace f4m_14140f1a0 {
uint8_t FUN_140162870(char*, uint8_t);
void FUN_141359110(char*, const char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14140f1a0(char* arg0, uint32_t arg1, char* arg2, uint8_t arg3)
{
    uint8_t result1 = FUN_140162870(arg2, arg3);
    if (result1 == 0) {
        FUN_141359110(arg2, "is not a Produce form", arg0, arg1, 0x2);
    }
}
}   // namespace f4m_14140f1a0

// @f4 0x14140f200
namespace f4m_14140f200 {
extern "C" void* FUN_14047fee0(void* self);
extern "C" void* FUN_14047fd20(void* self);
extern "C" void FUN_1400b7e10(void* self, int value);
extern "C" void FUN_1403edba0(void* self);

extern "C" void FUN_14140f200(void* self, void* a2, void* a3, uint32_t a4)
{
    void* rbx = a3;
    uint8_t sil = static_cast<uint8_t>(a4);
    uint8_t dil = 0;
    void* rax = FUN_14047fee0(rbx);
    if (rax == nullptr) {
        dil = 1;
        rax = FUN_14047fd20(rbx);
        if (rax == nullptr) {
            return;
        }
    }
    *reinterpret_cast<uint8_t*>(rax) = sil;
    if (dil != 0) {
        FUN_1400b7e10(rax, 0);
    }
    FUN_1403edba0(rbx);
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[0x29])(rbx, 1);
}
}   // namespace f4m_14140f200

// @f4 0x14140f280
namespace f4m_14140f280 {
struct VirtualMachine;
struct ObjectReference;
struct BGSLocation;
struct TESForm;

extern char DAT_142da93d8;
extern char DAT_142da9410;
extern char DAT_142da9460;

bool FUN_140153cc0(ObjectReference* object);
void* FUN_140480c40(ObjectReference* object);
void FUN_140380450(BGSLocation* location, ObjectReference* object, TESForm* refType);
void FUN_141394c20(VirtualMachine* virtualMachine, const char* message, unsigned int stackId, int severity);
void FUN_141359110(ObjectReference* object, const char* message, VirtualMachine* virtualMachine, unsigned int stackId, int severity);

// Papyrus native: sets the location reference type of an object reference, or reports why it cannot.
void FUN_14140f280(VirtualMachine* virtualMachine, unsigned int stackId, ObjectReference* object, BGSLocation* location, TESForm* refType)
{
    if (FUN_140153cc0(object)) {
        if (FUN_140480c40(object) == 0) {
            if (location != 0) {
                FUN_140380450(location, object, refType);
            } else {
                FUN_141394c20(virtualMachine, &DAT_142da93d8, stackId, 2);
            }
        } else {
            FUN_141359110(object, &DAT_142da9410, virtualMachine, stackId, 2);
        }
    } else {
        FUN_141359110(object, &DAT_142da9460, virtualMachine, stackId, 2);
    }
}
}   // namespace f4m_14140f280

// @f4 0x14140f330
namespace f4m_14140f330 {
struct StreamBuffer {
    uint8_t unk00[0x10];
    uint8_t* cursor;
};

class SaveStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int32_t Write(uint32_t size, const void* data);

    uint64_t unk08;
    StreamBuffer* buffer;
    bool buffered;
};

int32_t FUN_140466520(SaveStream* stream, uint32_t size);
bool FUN_14135b960(SaveStream* stream, void* data);

inline bool WriteByte(SaveStream* stream, const uint8_t* value) {
    if (stream->buffered && stream->buffer) {
        if (FUN_140466520(stream, 1)) {
            return false;
        }
        StreamBuffer* buffer = stream->buffer;
        *buffer->cursor = *value;
        ++buffer->cursor;
        return true;
    }
    return stream->Write(1, value) == 0;
}

struct SavedFlags {
    bool FUN_14140f330(SaveStream* stream);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t header;
    uint8_t mode;
    uint8_t unk15[0xb];
    bool enabled;
};

// Saves the header, mode byte and enabled flag.
bool SavedFlags::FUN_14140f330(SaveStream* stream) {
    if (FUN_14135b960(stream, &header)) {
        uint8_t value = mode;
        if (WriteByte(stream, &value)) {
            value = enabled != 0;
            if (WriteByte(stream, &value)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_14140f330

// @f4 0x14140f430
namespace f4m_14140f430 {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
	{
		T* newPtr = a_rhs.ptr;
		T* old = ptr;
		if (newPtr != old) {
			if (newPtr)
				newPtr->IncRef();
			ptr = newPtr;
			if (old)
				old->DecRef();
		}
		return *this;
	}

	T* ptr;
};

class IStorage
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);  // 20

	template <class T>
	bool ReadValue(T& a_value)
	{
		T value;
		if (Read(sizeof(T), &value) != 0)
			return false;
		a_value = value;
		return true;
	}
};

struct GlobalData
{
	uint8_t                         unk00[0xB0];
	BSTSmartPointer<RefCountedBase> unkB0;  // B0
};

extern GlobalData* DAT_1458d3308;

bool FUN_14135ba10(IStorage* a_storage, void* a_target, void* a_context);

class SavedFlags
{
public:
	bool FUN_14140f430(IStorage* a_storage, void* a_unused, void* a_context);

	uint8_t                         unk00[0x10];
	uint32_t                        unk10;  // 10
	uint32_t                        unk14;  // 14
	BSTSmartPointer<RefCountedBase> unk18;  // 18
	bool                            unk20;  // 20
};

bool SavedFlags::FUN_14140f430(IStorage* a_storage, void*, void* a_context)
{
	uint8_t value = 0;
	bool ok = FUN_14135ba10(a_storage, &unk10, a_context) && a_storage->ReadValue(value);
	unk14 = value;
	ok = ok && a_storage->ReadValue(value);
	unk20 = value != 0;
	unk18 = DAT_1458d3308->unkB0;
	return ok;
}
}   // namespace f4m_14140f430

// @f4 0x14140f510
namespace f4m_14140f510 {
struct RefHandle {
  unsigned value;
  RefHandle() {}
  RefHandle(const RefHandle &rhs) : value(rhs.value) {}
};
struct MotionReference : TESObjectREFR {
  RefHandle FUN_140411410() throw();
};
class NiAVObject : public NiRefObject {
public:
  void Release() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) == 0)
      DeleteThis();
  }
};
struct ReferenceScene {
  struct Methods {
    void *preceding[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
  } *methods;
};
namespace BSScript {
struct Variable {
  union {
    uint64_t bits;
    unsigned kind;
  } type;
  uint64_t data;
  Variable() {
    type.bits = 0;
    type.kind = 0;
    data = 0;
  }
};
struct CachedError {
  const void *methods;
  const char *message;
  BSFixedString cached;
};
struct IVirtualMachine {
  struct Methods {
    void *beforeReturn[49];
    void (*Return)(IVirtualMachine *, unsigned, const Variable &);
    void *beforeLog[10];
    void (*Log)(IVirtualMachine *, const CachedError &, unsigned, int);
  } *methods;
  long refCount;
};
} // namespace BSScript
extern void FUN_14270a120(BSScript::CachedError *);
extern void FUN_14270a140(BSScript::CachedError *);
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
extern char DAT_142d8dce0;
extern BSScript::Variable DAT_145a69250;
extern unsigned DAT_145a69260;
extern void DAT_142bd23c0();
extern const char DAT_142da95a8[], DAT_142da9528[];
extern void FUN_141359110(const TESForm *, const char *,
                          BSScript::IVirtualMachine *, unsigned, int);
class GameVM;
extern GameVM *DAT_1458d3308;
namespace GameScript {

struct __declspec(novtable) DelayFunctor {
  virtual ~DelayFunctor() throw();
  long refCount;
  unsigned stackID;
  DelayFunctor(unsigned stack) : refCount(0), stackID(stack) {}
};
namespace {
struct SetMotionTypeFunctor : DelayFunctor {
  virtual ~SetMotionTypeFunctor() throw();
  RefHandle ownerHandle;
  unsigned motionType;
  BSScript::IVirtualMachine *vm;
  bool allowActivate;
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  SetMotionTypeFunctor(BSScript::IVirtualMachine *, unsigned, const RefHandle &,
                       unsigned, bool) throw();
};

__forceinline SetMotionTypeFunctor::SetMotionTypeFunctor(
    BSScript::IVirtualMachine *machine, unsigned stack, const RefHandle &owner,
    unsigned motion, bool activate) throw()
    : DelayFunctor(stack), ownerHandle(owner), motionType(motion), vm(machine) {
  if (machine)
    _InterlockedIncrement(&machine->refCount);
  allowActivate = activate;
}
} // namespace
struct DelayFunctorPointer {
  SetMotionTypeFunctor *ptr;
  DelayFunctorPointer(SetMotionTypeFunctor *object) : ptr(object) {
    if (object)
      _InterlockedIncrement(&object->refCount);
  }
  ~DelayFunctorPointer() {
    SetMotionTypeFunctor *released = ptr;
    if (released && !_InterlockedDecrement(&released->refCount))
      delete released;
  }
};
extern bool FUN_141373170(GameVM *, const DelayFunctorPointer &) throw();

extern void FUN_1413de110(BSScript::IVirtualMachine *, const char *, unsigned,
                          unsigned);

bool SetMotionType(BSScript::IVirtualMachine *apVM, unsigned auiStackID,
                   TESObjectREFR *apSelf, unsigned motionType,
                   bool allowActivate) {
  bool returnNone = false;
  bool result = true;
  switch (motionType) {
  case 1:
  case 2: {
    NiAVObject *root =
        reinterpret_cast<ReferenceScene *>(apSelf)->methods->Get3D(apSelf);
    if (root) {
      root->IncRefCount();
      SetMotionTypeFunctor *functor = new SetMotionTypeFunctor(
          apVM, auiStackID,
          static_cast<MotionReference *>(apSelf)->FUN_140411410(), motionType,
          allowActivate);
      result = FUN_141373170(DAT_1458d3308, functor);
      if (!result) {
        returnNone = true;
        FUN_1413de110(apVM, DAT_142da95a8, auiStackID, 2);
      }
      root->Release();
    } else {
      FUN_141359110(apSelf, DAT_142da9528, apVM, auiStackID, 2);
      returnNone = true;
    }
    break;
  }
  default: {
    BSScript::CachedError error;
    FUN_14270a120(&error);
    error.methods = &DAT_142d8dce0;
    error.message = "Attempting to set an invalid motion type";
    FUN_141b41ca0(&error.cached);
    apVM->methods->Log(apVM, error, auiStackID, 2);
    FUN_141b41e60(&error.cached);
    FUN_14270a140(&error);
    returnNone = true;
    break;
  }
  }
  if (returnNone) {
    if (!(DAT_145a69260 & 1)) {
      DAT_145a69260 |= 1;
      new (&DAT_145a69250) BSScript::Variable;
      atexit(DAT_142bd23c0);
    }
    apVM->methods->Return(apVM, auiStackID, DAT_145a69250);
  }
  return result;
}
} // namespace GameScript
}   // namespace f4m_14140f510

// @f4 0x14140f760
namespace f4m_14140f760 {
namespace BSScript
{
    class IVirtualMachine;
}

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly,
                     bool abFromScript, bool abLooping);
    void SetLastFinishedSequence(const char* apSequence);

    char cUnknown000[0x100];
    ExtraDataList* pExtraList;      // 100 (BSTSmartPointer<ExtraDataList>)
};

// src: PC_PDB_2019 (BGSOpenCloseForm, reduced)
class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

bool RemoveSavedAnimationExtraData(ExtraDataList* apExtraList);

namespace GameScript
{
namespace
{

// src: PC_PDB_2019 0x14140f760
// ObjectReference.SetOpen(abOpen): activates the reference when it is not already open (or closed), records the
// finished animation sequence and drops any saved animation state.
void mem_ObjectReference_SetOpen(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, bool arg1)
{
    BGSOpenCloseForm::OPEN_STATE eState = BGSOpenCloseForm::GetOpenState(apSelf);
    if (arg1)
    {
        if (eState == BGSOpenCloseForm::OPEN_STATE_CLOSED || eState == BGSOpenCloseForm::OPEN_STATE_CLOSING)
            apSelf->ActivateRef(0, 0, 1, false, false, false);
        apSelf->SetLastFinishedSequence("Open");
    }
    else
    {
        if (eState == BGSOpenCloseForm::OPEN_STATE_OPEN || eState == BGSOpenCloseForm::OPEN_STATE_OPENING)
            apSelf->ActivateRef(0, 0, 1, false, false, false);
        apSelf->SetLastFinishedSequence("Close");
    }
    RemoveSavedAnimationExtraData(apSelf->pExtraList);
}

}
}
}   // namespace f4m_14140f760

// @f4 0x14140f810
namespace f4m_14140f810 {
struct Script_14140f810;
struct Target_14140f810;
struct Reference_14140f810;

extern const char DAT_142da9640[];

bool FUN_140153cc0(Target_14140f810* target);
void FUN_140380320(Reference_14140f810* reference, Target_14140f810* target);
void FUN_1413945f0(Script_14140f810* script, const char* message, uint32_t stackId, uint32_t severity);
void FUN_141359110(Target_14140f810* target, const char* message, Script_14140f810* script, uint32_t stackId, uint32_t severity);

void FUN_14140f810(Script_14140f810* script, uint32_t stackId, Target_14140f810* target, Reference_14140f810* reference)
{
    if (FUN_140153cc0(target))
    {
        if (reference)
            FUN_140380320(reference, target);
        else
            FUN_1413945f0(script, "Cannot set None persist loc on a ref", stackId, 2);
    }
    else
    {
        FUN_141359110(target, DAT_142da9640, script, stackId, 2);
    }
}
}   // namespace f4m_14140f810

// @f4 0x14140f9f0
namespace f4m_14140f9f0 {
// src: reasoned (a form with a change-flag setter in slot 13)
class Form_14140f9f0
{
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
    virtual void AddChange(uint32_t flags); // slot 13
};

void FUN_1400983b0(void* target, uint32_t flag, bool set);

// src: reasoned
struct Setter_14140f9f0
{
    void FUN_14140f9f0(void* target);

    bool             value; // 0x00
    uint8_t          unk01[7];
    Form_14140f9f0** form;  // 0x08
};

// Sets flag 0x20 on the target and marks the form changed.
void Setter_14140f9f0::FUN_14140f9f0(void* target)
{
    FUN_1400983b0(target, 0x20, value);
    if (*form)
        (*form)->AddChange(0x80000000);
}
}   // namespace f4m_14140f9f0

// @f4 0x14140fc70
namespace f4m_14140fc70 {
uint8_t FUN_14047d740(char*, uint8_t);
void FUN_140143720(char*, uint8_t, uint32_t);
void FUN_141359110(char*, const char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14140fc70(char* arg0, uint32_t arg1, char* arg2, uint8_t arg3)
{
    uint8_t result1 = FUN_14047d740(arg2, arg3);
    if (result1 == 0) {
        FUN_141359110(arg2, "is not a radio receiver", arg0, arg1, 0x2);
    } else {
        FUN_140143720(arg2, arg3, 0);
    }
}
}   // namespace f4m_14140fc70

// @f4 0x14140fcf0
namespace f4m_14140fcf0 {
uint8_t FUN_14047d9f0(char*, float);
void FUN_141359110(char*, const char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14140fcf0(char* arg0, uint32_t arg1, char* arg2, float arg3)
{
    uint8_t result1 = FUN_14047d9f0(arg2, arg3);
    if (result1 == 0) {
        FUN_141359110(arg2, "is not a radio receiver", arg0, arg1, 0x2);
    }
}
}   // namespace f4m_14140fcf0

// @f4 0x14140fd50
namespace f4m_14140fd50 {
struct VirtualMachine;
struct ObjectReference;

bool FUN_14047dcd0(ObjectReference* reference, float frequency);
void FUN_141359110(ObjectReference* reference, const char* message, VirtualMachine* vm, uint32_t stackID, int severity);

// Papyrus native: tunes the reference's radio receiver, reporting an error when it has none.
void FUN_14140fd50(VirtualMachine* vm, uint32_t stackID, ObjectReference* reference, float frequency)
{
    if (!FUN_14047dcd0(reference, frequency))
        FUN_141359110(reference, "is not a radio receiver", vm, stackID, 2);
}
}   // namespace f4m_14140fd50
