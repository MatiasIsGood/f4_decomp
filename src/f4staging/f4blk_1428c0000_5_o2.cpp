// src/f4staging/f4blk_1428c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <math.h>

// @f4 0x1428c5000
namespace f4m_1428c5000 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void FUN_1428c5000(File* file);
};

void FUN_141c56420(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_1428c5000(File* file)
{
    FUN_141c56420(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c5000

// @f4 0x1428c5050
namespace f4m_1428c5050 {
struct BSLightingShaderPropertyUShortController;
struct NiStream;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_141c56430(BSLightingShaderPropertyUShortController* controller, NiStream* stream) throw();

void FUN_1428c5050(BSLightingShaderPropertyUShortController* controller, NiStream* stream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = kShaderControllerContext;
    FUN_141c56430(controller, stream);
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_1428c5050

// @f4 0x1428c50a0
namespace f4m_1428c50a0 {
void FUN_141c56440();

void FUN_1428c50a0(void)
{
    FUN_141c56440();
    return;
}
}   // namespace f4m_1428c50a0

// @f4 0x1428c50b0
namespace f4m_1428c50b0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void FUN_1428c50b0(File* file);
};

void FUN_141c56450(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_1428c50b0(File* file)
{
    FUN_141c56450(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c50b0

// @f4 0x1428c5100
namespace f4m_1428c5100 {
void FUN_141c56460();

void FUN_1428c5100(void)
{
    FUN_141c56460();
    return;
}
}   // namespace f4m_1428c5100

// @f4 0x1428c5110
namespace f4m_1428c5110 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141c565e0 {
    void** vtable;
    char unknown008[0x48];
};

void FUN_141c565e0(ObjectBase141c565e0* base) throw();

// src: RTTI BSLightingShaderPropertyUShortController
extern void* DAT_14309cbf8[];

// src: RTTI BSLightingShaderPropertyUShortController
struct BSLightingShaderPropertyUShortController : ObjectBase141c565e0 {
    BSLightingShaderPropertyUShortController()
    {
        FUN_141c565e0(this);
        vtable = DAT_14309cbf8;
        value = 0;
    }

    uint32_t value;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a BSLightingShaderPropertyUShortController with the thread context set to 0x3b.
BSLightingShaderPropertyUShortController* FUN_1428c5110()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(BSLightingShaderPropertyUShortController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyUShortController();
    return nullptr;
}
}   // namespace f4m_1428c5110

// @f4 0x1428c51d0
namespace f4m_1428c51d0 {
// The constructor of BSLightingShaderPropertyUShortController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c565e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c51d0 {
public:
    Base_1428c51d0() { FUN_141c565e0(); }
    virtual ~Base_1428c51d0();

    void FUN_141c565e0();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class BSLightingShaderPropertyUShortController : public Base_1428c51d0 {
public:
    BSLightingShaderPropertyUShortController();
    virtual ~BSLightingShaderPropertyUShortController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyUShortController::BSLightingShaderPropertyUShortController() : value(0)
{
}
}   // namespace f4m_1428c51d0

// @f4 0x1428c5200
namespace f4m_1428c5200 {
class BSLightingShaderPropertyUShortController;

void FUN_1428c5200(BSLightingShaderPropertyUShortController*)
{
}
}   // namespace f4m_1428c5200

// @f4 0x1428c5210
namespace f4m_1428c5210 {
extern uint32_t DAT_146733270;
extern uint32_t DAT_146733274;

void FUN_1428c5210()
{
    DAT_146733270 >>= 1;
    DAT_146733274 = 0x7fffffff;
}
}   // namespace f4m_1428c5210

// @f4 0x1428c5230
namespace f4m_1428c5230 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo DAT_146721908;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool FUN_1428c5230(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::FUN_1428c5230(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&DAT_146721908) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_1428c5230

// @f4 0x1428c5280
namespace f4m_1428c5280 {
struct Inner { uint8_t unknown0[0x58]; uint16_t* f58; };
struct Obj { uint8_t unknown0[0x38]; Inner* f38; uint8_t unknown40[0x10]; uint32_t f50; };
extern uint32_t DAT_146733270[];
// Looks up the indexed word and writes it to out as a float.
void FUN_1428c5280(Obj* a, float* out)
{
    uint32_t idx = DAT_146733270[a->f50];
    uint16_t v = a->f38->f58[idx];
    *out = (float)v;
}
}   // namespace f4m_1428c5280

// @f4 0x1428c52b0
namespace f4m_1428c52b0 {
void FUN_1428c5110();

void FUN_1428c52b0(void)
{
    FUN_1428c5110();
    return;
}
}   // namespace f4m_1428c52b0

// @f4 0x1428c52c0
namespace f4m_1428c52c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428c52c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428c52c0

// @f4 0x1428c52d0
namespace f4m_1428c52d0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428c52d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428c52d0

// @f4 0x1428c5360
namespace f4m_1428c5360 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428c5360(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c5360

// @f4 0x1428c5380
namespace f4m_1428c5380 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428c5380(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428c5380

// @f4 0x1428c53b0
namespace f4m_1428c53b0 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void FUN_141ba6950(void* param);

void FUN_1428c53b0(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	FUN_141ba6950(container);
}
}   // namespace f4m_1428c53b0

// @f4 0x1428c53e0
namespace f4m_1428c53e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141ba6950(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428c53e0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_141ba6950(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428c53e0

// @f4 0x1428c5450
namespace f4m_1428c5450 {
extern void* DAT_1438cb110[];
struct Object_1428c5450 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb110.
void* FUN_1428c5450(Object_1428c5450* object)
{
    return DAT_1438cb110[object->kind];
}
}   // namespace f4m_1428c5450

// @f4 0x1428c5460
namespace f4m_1428c5460 {
class NiRTTI;
class BSLightingShaderPropertyUShortController;
extern const NiRTTI DAT_146733278;

// src: RTTI identifies the receiver of FUN_1428c5460. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyUShortController_GetRTTI(const BSLightingShaderPropertyUShortController*)
{
    return &DAT_146733278;
}
}   // namespace f4m_1428c5460

// @f4 0x1428c5470
namespace f4m_1428c5470 {
extern uint32_t DAT_146733270[];
struct Inner_1428c5470 {
    char pad00[0x58];
    uint16_t* base;  // 58
};
struct Object_1428c5470 {
    char pad00[0x38];
    Inner_1428c5470* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's 16-bit element the table at 0x146733270 gives for the kind.
uint16_t* FUN_1428c5470(Object_1428c5470* object)
{
    uint32_t index = DAT_146733270[object->kind];
    return &object->inner->base[index];
}
}   // namespace f4m_1428c5470

// @f4 0x1428c5490
namespace f4m_1428c5490 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int unk50;
};

int FUN_1428c5490(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1428c5490

// @f4 0x1428c54a0
namespace f4m_1428c54a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int unk50;
};

void FUN_1428c54a0(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c54a0

// @f4 0x1428c54b0
namespace f4m_1428c54b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void FUN_141b0f2e0(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309ce18[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyColorController;
extern void FUN_141c56350(BSLightingShaderPropertyColorController* controller) throw();
extern void FUN_141c56140(BSLightingShaderPropertyColorController* source, BSLightingShaderPropertyColorController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyColorController {
public: // members
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
    }
    BSLightingShaderPropertyColorController()
    {
        FUN_141c56350(this);
        controlledVariable = 0;
        vtable = DAT_14309ce18;
    }
    BSLightingShaderPropertyColorController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyColorController, NiObject clone)
BSLightingShaderPropertyColorController* BSLightingShaderPropertyColorController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyColorController* clone = new BSLightingShaderPropertyColorController;
    FUN_141c56140(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c54b0

// @f4 0x1428c5590
namespace f4m_1428c5590 {
struct Obj_1428c5590
{
    char pad[0x50];
    uint32_t value;
};

void FUN_141c56140(Obj_1428c5590* from, Obj_1428c5590* to);

void FUN_1428c5590(Obj_1428c5590* from, Obj_1428c5590* to)
{
    FUN_141c56140(from, to);
    to->value = from->value;
}
}   // namespace f4m_1428c5590

// @f4 0x1428c55c0
namespace f4m_1428c55c0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void FUN_1428c55c0(File* file);
};

void FUN_141c56150(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_1428c55c0(File* file)
{
    FUN_141c56150(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c55c0

// @f4 0x1428c5610
namespace f4m_1428c5610 {
void FUN_141c56160();

void FUN_1428c5610(void)
{
    FUN_141c56160();
    return;
}
}   // namespace f4m_1428c5610

// @f4 0x1428c5620
namespace f4m_1428c5620 {
void FUN_141c56170();

void FUN_1428c5620(void)
{
    FUN_141c56170();
    return;
}
}   // namespace f4m_1428c5620

// @f4 0x1428c5630
namespace f4m_1428c5630 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void FUN_1428c5630(File* file);
};

void FUN_141c56180(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_1428c5630(File* file)
{
    FUN_141c56180(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c5630

// @f4 0x1428c5680
namespace f4m_1428c5680 {
// src: PC_PDB_2019 0x1428c5680
class NiObject;

class BSLightingShaderPropertyColorController;

extern bool FUN_141c56190(BSLightingShaderPropertyColorController* controller, NiObject* pkObject);

class BSLightingShaderPropertyColorController
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: PC_PDB_2019 0x1428c5680
bool BSLightingShaderPropertyColorController::IsEqual(NiObject* pkObject)
{
    return FUN_141c56190(this, pkObject);
}
}   // namespace f4m_1428c5680

// @f4 0x1428c5690
namespace f4m_1428c5690 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141c56350 {
    void** vtable;
    char unknown008[0x48];
};

void FUN_141c56350(ObjectBase141c56350* base) throw();

// src: RTTI BSLightingShaderPropertyColorController
extern void* DAT_14309ce18[];

// src: RTTI BSLightingShaderPropertyColorController
struct BSLightingShaderPropertyColorController : ObjectBase141c56350 {
    BSLightingShaderPropertyColorController()
    {
        FUN_141c56350(this);
        vtable = DAT_14309ce18;
        value = 0;
    }

    uint32_t value;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a BSLightingShaderPropertyColorController with the thread context set to 0x3b.
BSLightingShaderPropertyColorController* FUN_1428c5690()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(BSLightingShaderPropertyColorController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyColorController();
    return nullptr;
}
}   // namespace f4m_1428c5690

// @f4 0x1428c5750
namespace f4m_1428c5750 {
// The constructor of BSLightingShaderPropertyColorController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c56350, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c5750 {
public:
    Base_1428c5750() { FUN_141c56350(); }
    virtual ~Base_1428c5750();

    void FUN_141c56350();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class BSLightingShaderPropertyColorController : public Base_1428c5750 {
public:
    BSLightingShaderPropertyColorController();
    virtual ~BSLightingShaderPropertyColorController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyColorController::BSLightingShaderPropertyColorController() : value(0)
{
}
}   // namespace f4m_1428c5750

// @f4 0x1428c5780
namespace f4m_1428c5780 {
// src: RTTI (BSLightingShaderPropertyColorController, virtual slot 42 = Update).
// Samples the color interpolator and writes the color either to the property's
// emit color or into the lighting shader material at the variable's offset.

struct NiColor
{
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
};

struct NiInterpolator;
struct BSLightingShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[42];
    bool (*Update)(NiInterpolator* self, float time, BSLightingShaderProperty* target, NiColor* value); // +0x150
    void* slots43[14];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSLightingShaderMaterial
{
    uint8_t bytes[1];
};

struct BSLightingShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSLightingShaderMaterial* material;   // +0x58
    uint8_t pad60[0x58];
    NiColor* emitColor;                   // +0xb8
};

struct NiUpdateData
{
    float time;
};

struct BSLightingShaderPropertyColorController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSLightingShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float DAT_142e1cc08;
extern uint32_t DAT_146733288[];
bool FUN_141c25c70(BSLightingShaderPropertyColorController* self, float time);

void BSLightingShaderPropertyColorController::Update(NiUpdateData& data)
{
    if ((bool)((flags >> 5) & 1))
    {
        scaledTime = DAT_142e1cc08;
    }
    else if (FUN_141c25c70(this, data.time))
    {
        if (!interp || !interp->vtbl->AlwaysUpdate(interp))
            return;
    }
    if (!interp)
        return;
    NiColor color;
    if (interp->vtbl->Update(interp, scaledTime, target, &color))
    {
        uint32_t var = variable;
        if (var == 1)
        {
            *target->emitColor = color;
        }
        else
        {
            uint32_t offset = DAT_146733288[var];
            *(NiColor*)&target->material->bytes[offset] = color;
        }
    }
}
}   // namespace f4m_1428c5780

// @f4 0x1428c5880
namespace f4m_1428c5880 {
extern int DAT_146733288;
extern unsigned int DAT_14673328c;

void FUN_1428c5880()
{
    DAT_146733288 = 0x38;
    DAT_14673328c = 0xffffffff;
}
}   // namespace f4m_1428c5880

// @f4 0x1428c58a0
namespace f4m_1428c58a0 {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo DAT_146721908;
struct Object
{
    virtual void slot0();
    virtual void slot1();
    virtual TypeInfo* GetType();
};
struct Controller
{
    bool FUN_1428c58a0(Object* target) const;
};
bool Controller::FUN_1428c58a0(Object* target) const
{
    if (target)
    {
        const TypeInfo* type = target->GetType();
        if (type)
        {
            do
            {
                if (type == &DAT_146721908)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace f4m_1428c58a0

// @f4 0x1428c58f0
namespace f4m_1428c58f0 {
struct ShaderColor_1428c58f0 {
    float red;
    float green;
    float blue;
};

extern const uint32_t DAT_146733288[];

struct LightingShaderProperty_1428c58f0 {
    char unknown[0x58];
    const unsigned char* material;
};

struct BSLightingShaderPropertyColorController {
    char unknown0[0x38];
    const LightingShaderProperty_1428c58f0* property;
    char unknown1[0x10];
    uint32_t colorIndex;

    void FUN_1428c58f0(ShaderColor_1428c58f0& color) const;
};

void BSLightingShaderPropertyColorController::FUN_1428c58f0(ShaderColor_1428c58f0& color) const
{
    const uint32_t offset = DAT_146733288[colorIndex];
    const ShaderColor_1428c58f0& source = *reinterpret_cast<const ShaderColor_1428c58f0*>(property->material + offset);
    color.red = source.red;
    color.green = source.green;
    color.blue = source.blue;
}
}   // namespace f4m_1428c58f0

// @f4 0x1428c5920
namespace f4m_1428c5920 {
void FUN_1428c5690();

void FUN_1428c5920(void)
{
    FUN_1428c5690();
    return;
}
}   // namespace f4m_1428c5920

// @f4 0x1428c5930
namespace f4m_1428c5930 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428c5930(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428c5930

// @f4 0x1428c5940
namespace f4m_1428c5940 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428c5940(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428c5940

// @f4 0x1428c59d0
namespace f4m_1428c59d0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428c59d0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c59d0

// @f4 0x1428c59f0
namespace f4m_1428c59f0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428c59f0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428c59f0

// @f4 0x1428c5a20
namespace f4m_1428c5a20 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void FUN_141ba6950(void* param);

void FUN_1428c5a20(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	FUN_141ba6950(container);
}
}   // namespace f4m_1428c5a20

// @f4 0x1428c5a50
namespace f4m_1428c5a50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141ba6950(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428c5a50(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_141ba6950(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428c5a50

// @f4 0x1428c5ac0
namespace f4m_1428c5ac0 {
extern void* DAT_1438cb1a0[];
struct Object_1428c5ac0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb1a0.
void* FUN_1428c5ac0(Object_1428c5ac0* object)
{
    return DAT_1438cb1a0[object->kind];
}
}   // namespace f4m_1428c5ac0

// @f4 0x1428c5ad0
namespace f4m_1428c5ad0 {
class NiRTTI;
class BSLightingShaderPropertyColorController;
extern const NiRTTI DAT_146733290;

// src: RTTI identifies the receiver of FUN_1428c5ad0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyColorController_GetRTTI(const BSLightingShaderPropertyColorController*)
{
    return &DAT_146733290;
}
}   // namespace f4m_1428c5ad0

// @f4 0x1428c5ae0
namespace f4m_1428c5ae0 {
extern uint32_t DAT_146733288[];
struct Inner_1428c5ae0 {
    char pad00[0x58];
    char* base;  // 58
};
struct Object_1428c5ae0 {
    char pad00[0x38];
    Inner_1428c5ae0* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's base (+0x58) plus the offset the table at 0x146733288 gives for the kind.
char* FUN_1428c5ae0(Object_1428c5ae0* object)
{
    return object->inner->base + DAT_146733288[object->kind];
}
}   // namespace f4m_1428c5ae0

// @f4 0x1428c5b00
namespace f4m_1428c5b00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int unk50;
};

int FUN_1428c5b00(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1428c5b00

// @f4 0x1428c5b10
namespace f4m_1428c5b10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int unk50;
};

void FUN_1428c5b10(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c5b10

// @f4 0x1428c5b20
namespace f4m_1428c5b20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void FUN_141b0f2e0(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309d048[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSEffectShaderPropertyFloatController;
extern void FUN_141c565e0(BSEffectShaderPropertyFloatController* controller) throw();
extern void FUN_141c56410(BSEffectShaderPropertyFloatController* source, BSEffectShaderPropertyFloatController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSEffectShaderPropertyFloatController {
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
    }
    BSEffectShaderPropertyFloatController()
    {
        FUN_141c565e0(this);
        controlledVariable = 0;
        vtable = DAT_14309d048;
    }
    BSEffectShaderPropertyFloatController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSEffectShaderPropertyFloatController, NiObject clone)
BSEffectShaderPropertyFloatController* BSEffectShaderPropertyFloatController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSEffectShaderPropertyFloatController* clone = new BSEffectShaderPropertyFloatController;
    FUN_141c56410(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c5b20

// @f4 0x1428c5c00
namespace f4m_1428c5c00 {
extern "C" {
    void FUN_141c56410(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint32_t unk_field_50;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42; 
};

void FUN_1428c5c00(TargetObject* self, TargetObject* target) {
    FUN_141c56410(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace f4m_1428c5c00

// @f4 0x1428c5c30
namespace f4m_1428c5c30 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void FUN_1428c5c30(File* file);
};

void FUN_141c56420(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_1428c5c30(File* file)
{
    FUN_141c56420(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c5c30

// @f4 0x1428c5c80
namespace f4m_1428c5c80 {
struct BSEffectShaderPropertyFloatController;
struct NiStream;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_141c56430(BSEffectShaderPropertyFloatController* controller, NiStream* stream) throw();

void FUN_1428c5c80(BSEffectShaderPropertyFloatController* controller, NiStream* stream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = kShaderControllerContext;
    FUN_141c56430(controller, stream);
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_1428c5c80

// @f4 0x1428c5cd0
namespace f4m_1428c5cd0 {
void FUN_141c56440();

void FUN_1428c5cd0(void)
{
    FUN_141c56440();
    return;
}
}   // namespace f4m_1428c5cd0

// @f4 0x1428c5ce0
namespace f4m_1428c5ce0 {
class BinaryStream_1428c5ce0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;                // 0x08
};

struct Stream_1428c5ce0
{
    char pad000[0x3a0];
    BinaryStream_1428c5ce0* binary; // 0x3a0
};

class Controller_FUN_141c56450
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void FUN_1428c5ce0(Stream_1428c5ce0* stream);

    void FUN_141c56450(Stream_1428c5ce0* stream);

    char pad08[0x50 - 0x8];
    float value;                    // 0x50
};

void Controller_FUN_141c56450::FUN_1428c5ce0(Stream_1428c5ce0* stream)
{
    FUN_141c56450(stream);
    BinaryStream_1428c5ce0* out = stream->binary;
    out->position += out->Write(&value, 4);
}
}   // namespace f4m_1428c5ce0

// @f4 0x1428c5d30
namespace f4m_1428c5d30 {
class NiObject;
class BSEffectShaderPropertyFloatController;

extern bool FUN_141c56460(BSEffectShaderPropertyFloatController* self, NiObject* pkObject);

class BSEffectShaderPropertyFloatController {
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: PC_PDB_2019 0x1428c5d30
bool BSEffectShaderPropertyFloatController::IsEqual(NiObject* pkObject) {
    return FUN_141c56460(this, pkObject);
}
}   // namespace f4m_1428c5d30

// @f4 0x1428c5e00
namespace f4m_1428c5e00 {
// The constructor of BSEffectShaderPropertyFloatController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c565e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c5e00 {
public:
    Base_1428c5e00() { FUN_141c565e0(); }
    virtual ~Base_1428c5e00();

    void FUN_141c565e0();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class BSEffectShaderPropertyFloatController : public Base_1428c5e00 {
public:
    BSEffectShaderPropertyFloatController();
    virtual ~BSEffectShaderPropertyFloatController();

    uint32_t value;  // 50
};

BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController() : value(0)
{
}
}   // namespace f4m_1428c5e00

// @f4 0x1428c5e30
namespace f4m_1428c5e30 {
// src: RTTI (BSEffectShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the effect shader
// material's float slot picked by the controlled variable.

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderPropertyVtbl
{
    void* slots0[50];
    void (*SetAlpha)(BSEffectShaderProperty* self, float value); // +0x190
};

struct BSEffectShaderMaterial
{
    float values[1];    // float fields, indexed by dword
};

struct BSEffectShaderProperty
{
    BSEffectShaderPropertyVtbl* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyFloatController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSEffectShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float DAT_142e1cc08;
extern uint32_t DAT_146721cc4;
extern uint32_t DAT_146721cc8;
extern uint32_t DAT_1467332a0[];
bool FUN_141c25c70(BSEffectShaderPropertyFloatController* self, float time);

void BSEffectShaderPropertyFloatController::Update(NiUpdateData& data)
{
    if ((bool)((flags >> 5) & 1))
    {
        scaledTime = DAT_142e1cc08;
    }
    else if (FUN_141c25c70(this, data.time))
    {
        if (!interp || !interp->vtbl->AlwaysUpdate(interp))
            return;
    }
    float value;
    if (interp && interp->vtbl->Update(interp, scaledTime, target, &value))
    {
        uint32_t var = variable;
        if (var == 5)
        {
            target->vtbl->SetAlpha(target, value);
        }
        else
        {
            float v = value;
            size_t slot;
            if (var >= 6)
            {
                slot = (size_t)DAT_1467332a0[var] + (size_t)((DAT_146721cc8 ^ DAT_146721cc4) * 2);
            }
            else
            {
                if (var == 1 || var == 2)
                    v = cosf(v * 0.017453292f);
                slot = DAT_1467332a0[var];
            }
            target->material->values[slot] = v;
        }
    }
}
}   // namespace f4m_1428c5e30

// @f4 0x1428c5f40
namespace f4m_1428c5f40 {
extern uint32_t DAT_1467332a0;
extern uint32_t DAT_1467332a4;
extern uint32_t DAT_1467332a8;
extern uint32_t DAT_1467332ac;
extern uint32_t DAT_1467332b0;
extern uint32_t DAT_1467332b4;
extern uint32_t DAT_1467332b8;
extern uint32_t DAT_1467332bc;
extern uint32_t DAT_1467332c0;
extern uint32_t DAT_1467332c4;

void FUN_1428c5f40()
{
    DAT_1467332a0 = 33;
    DAT_1467332a4 = 14;
    DAT_1467332a8 = 15;
    DAT_1467332ac = 16;
    DAT_1467332b0 = 17;
    DAT_1467332b4 = 0x3fffffff;
    DAT_1467332b8 = 3;
    DAT_1467332bc = 7;
    DAT_1467332c0 = 4;
    DAT_1467332c4 = 8;
}
}   // namespace f4m_1428c5f40

// @f4 0x1428c5fb0
namespace f4m_1428c5fb0 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo DAT_1467218f8;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool FUN_1428c5fb0(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::FUN_1428c5fb0(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&DAT_1467218f8) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_1428c5fb0
