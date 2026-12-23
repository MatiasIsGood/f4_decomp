// src/f4staging/f4blk_1402a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1402a2210
namespace f4m_1402a2210 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_142c6a6e8[];

Object* FUN_1402a2210(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c6a6e8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1402a2210

// @f4 0x1402a2290
namespace f4m_1402a2290 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_df3f751e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambdadf3f751eFuncImpl
{
    virtual Lambdadf3f751eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdadf3f751eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdadf3f751eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdadf3f751eFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1402a2290

// @f4 0x1402a22f0
namespace f4m_1402a22f0 {
struct Arg2;
struct Result0;
struct Object;
struct Type3_10;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	Type3_10* p10;
	unsigned __int64 u18;
};

struct Type3_10
{
	unsigned int u0;
};

Result0* FUN_141ba1c10(unsigned __int64, unsigned int);
void FUN_14029c9c0(unsigned __int64, Result0*, unsigned int);
void FUN_14029ec60(unsigned __int64, unsigned int, unsigned __int64);

void FUN_1402a22f0(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned int v0 = apArg2->u0;
	Result0* r0 = FUN_141ba1c10(auiArg1, v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u100)
	{
	FUN_14029c9c0(apThis->u8, v1, apThis->p10->u0);
	}
	}
	FUN_14029ec60(auiArg1, v0, apThis->u18);
}
}   // namespace f4m_1402a22f0

// @f4 0x1402a2380
namespace f4m_1402a2380 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402a2380(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402a2380

// @f4 0x1402a2390
namespace f4m_1402a2390 {
class NiPointer {
public:
    bool FUN_1402a2390();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1402a2390()
{
    return pointer == this;
}
}   // namespace f4m_1402a2390

// @f4 0x1402a23a0
namespace f4m_1402a23a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* DAT_142c6a6e8[];

Object* FUN_1402a23a0(Object* apThis, void* apWhere)
{
	if (!apWhere)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		apWhere = DAT_1438cc980.Allocate(0x28, 0, false);
		if (!apWhere)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(apWhere);
	pObject->pVtable = DAT_142c6a6e8;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace f4m_1402a23a0

// @f4 0x1402a2430
namespace f4m_1402a2430 {
// src: reasoned name

extern unsigned char DAT_1436dfa00[];

void* FUN_1402a2430()
{
    return DAT_1436dfa00;
}
}   // namespace f4m_1402a2430

// @f4 0x1402a2440
namespace f4m_1402a2440 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1402a2440(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1402a2440

// @f4 0x1402a2470
namespace f4m_1402a2470 {
// FUN_1402a2470: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1402a2470 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1402a2470(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1402a2470 {
    Item_1402a2470* FUN_1402a2470(size_t a_count);
};

Item_1402a2470* Allocator_1402a2470::FUN_1402a2470(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1402a2470) < a_count ||
               (block = HeapAllocate_1402a2470(a_count * sizeof(Item_1402a2470))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1402a2470*>(block);
}
}   // namespace f4m_1402a2470

// @f4 0x1402a24e0
namespace f4m_1402a24e0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1402a24e0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1402a24e0(Owner_1402a24e0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1402a24e0

// @f4 0x1402a2500
namespace f4m_1402a2500 {
struct S_1402a2500 { char pad0[8]; void* p; char pad10[8]; uint32_t flag; };
void** FUN_1402a2500(S_1402a2500* self, void** out)
{
    if (!self->flag) { *out = 0; return out; }
    *out = self->p;
    return out;
}
}   // namespace f4m_1402a2500

// @f4 0x1402a2520
namespace f4m_1402a2520 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402a2520(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402a2520

// @f4 0x1402a2560
namespace f4m_1402a2560 {
struct Iterator1402a2560 {
    Iterator1402a2560(void** item) : item(item) {}

    void** item;
};

struct PointerArray1402a2560 {
    void** items;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Iterator1402a2560 FUN_1402a2560();
};

// The position past the last item, or an empty iterator for an empty array.
Iterator1402a2560 PointerArray1402a2560::FUN_1402a2560()
{
    if (size == 0)
        return Iterator1402a2560(nullptr);
    return Iterator1402a2560(items + size);
}
}   // namespace f4m_1402a2560

// @f4 0x1402a2590
namespace f4m_1402a2590 {
struct S_1402a2590 { char pad0[8]; char* base; char pad10[8]; uint32_t count; };
char** FUN_1402a2590(S_1402a2590* self, char** out)
{
    uint32_t n = self->count;
    if (!n) { *out = 0; return out; }
    uint64_t k = (uint64_t)n * 48;
    *out = self->base + k;
    return out;
}
}   // namespace f4m_1402a2590

// @f4 0x1402a25c0
namespace f4m_1402a25c0 {
extern "C" void* DAT_142c6a778;
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_140152130(void* self);
extern "C" void FUN_140153d70(void* self, bool flag);

struct BGSAttractionRule_1402a25c0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* unk20;
    uint32_t unk28;
    uint16_t unk2c;
    uint8_t unk2e[0x2];
    uint8_t unk30[0x10];
};

extern "C" BGSAttractionRule_1402a25c0* FUN_1402a25c0(BGSAttractionRule_1402a25c0* self)
{
    FUN_140151e30(self);
    self->vtable = &DAT_142c6a778;
    self->unk20 = nullptr;
    self->unk28 = 0;
    self->unk2c = 0;
    FUN_141b41ca0(self->unk30);
    self->unk1a = 0x97;
    FUN_140152130(self);
    FUN_140153d70(self, true);
    return self;
}
}   // namespace f4m_1402a25c0

// @f4 0x1402a2620
namespace f4m_1402a2620 {
uint64_t FUN_140152220();
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_140152030(uint64_t);

extern unsigned char DAT_142c6a778[];

uint64_t FUN_1402a2620(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6a778);
    FUN_140152220();
    FUN_141b41e60(arg1 + 0x30);
    return FUN_140152030(arg1);
}
}   // namespace f4m_1402a2620

// @f4 0x1402a2660
namespace f4m_1402a2660 {
void FUN_140152130();

void FUN_1402a2660(void)
{
    FUN_140152130();
    return;
}
}   // namespace f4m_1402a2660

// @f4 0x1402a2670
namespace f4m_1402a2670 {
void FUN_140152220();

void FUN_1402a2670(void)
{
    FUN_140152220();
    return;
}
}   // namespace f4m_1402a2670

// @f4 0x1402a2680
namespace f4m_1402a2680 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_AORD = 0x44524F41,
    CHUNK_AOR2 = 0x32524F41,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

struct OldAttractionRuleData
{
    float m_radius;
    float m_minDelay;
    float m_maxDelay;
};

struct AttractionRuleData
{
    float m_radius;         // 20
    float m_minDelay;       // 24
    float m_maxDelay;       // 28
    bool m_requiresLineOfSight; // 2c
};

class BGSAttractionRule : public TESForm
{
public:
    bool Load(TESFile* file);

    AttractionRuleData m_data;  // 20
};

// src: RTTI (BGSAttractionRule vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAttractionRule::Load(TESFile* file)
{
    FormTypeScope scope(0x62);
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope editorScope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            editorScope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_AORD: {
            OldAttractionRuleData old;
            old.m_radius = 0.0f;
            old.m_minDelay = 0.0f;
            old.m_maxDelay = 0.0f;
            file->FUN_1401317f0(&old, sizeof(old));
            m_data.m_radius = old.m_radius;
            m_data.m_maxDelay = old.m_maxDelay;
            m_data.m_requiresLineOfSight = false;
            m_data.m_minDelay = old.m_minDelay;
            break;
        }
        case CHUNK_AOR2:
            file->FUN_1401317f0(&m_data, sizeof(m_data));
            break;
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    FUN_140153d70(true);
    scope.Restore();
    return true;
}
}   // namespace f4m_1402a2680

// @f4 0x1402a28c0
namespace f4m_1402a28c0 {
extern const unsigned char DAT_142c6a9d8[];
extern "C" void FUN_140151bd0(unsigned char formType, void* factory);

// ConcreteFormFactory<BGSAttractionRule,151>  // src: PDB 1.10.155
struct ConcreteFormFactory
{
    const unsigned char* vftable; // 0x00  // src: PDB 1.10.155
    const char* pName;            // 0x08  // src: PDB 1.10.155
};

// ConcreteFormFactory<BGSAttractionRule,151>::ConcreteFormFactory  // src: PDB 1.10.155
ConcreteFormFactory* FUN_1402a28c0(ConcreteFormFactory* self, const char* apName)
{
    self->pName = apName;
    self->vftable = DAT_142c6a9d8;
    FUN_140151bd0(0x97, self);
    return self;
}
}   // namespace f4m_1402a28c0

// @f4 0x1402a2950
namespace f4m_1402a2950 {
class TESForm;
class BGSAttractionRule;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory()
{
    FUN_140151c30(151);
    FUN_140151af0(this);
}
}   // namespace f4m_1402a2950

// @f4 0x1402a29b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402a29b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAttractionRule;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSAttractionRule, 151>* FUN_1402a29b0(ConcreteFormFactory<BGSAttractionRule, 151>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402a29b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402a2a20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402a2a20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSAttractionRule;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSAttractionRule, 151>* FUN_1402a2a20(ConcreteFormFactory<BGSAttractionRule, 151>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAttractionRule, 151>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402a2a20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402a2a90
namespace f4m_1402a2a90 {
struct MemoryManager;
struct BGSAttractionRule;
struct InternedString;

extern const void* DAT_142c6a778[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140152220(BGSAttractionRule* rule);
void FUN_141b41e60(InternedString* text);
void FUN_140152030(BGSAttractionRule* rule);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct BGSAttractionRule
{
    static const size_t NameOffset = 0x30;

    const void* const* vtable;

    InternedString* GetNameStorage()
    {
        char* storage = reinterpret_cast<char*>(this);
        return reinterpret_cast<InternedString*>(storage + NameOffset);
    }

    BGSAttractionRule* FUN_1402a2a90(uint32_t destructionFlags);
};

BGSAttractionRule* BGSAttractionRule::FUN_1402a2a90(uint32_t destructionFlags)
{
    vtable = DAT_142c6a778;
    FUN_140152220(this);
    FUN_141b41e60(GetNameStorage());
    FUN_140152030(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402a2a90

// @f4 0x1402a2b00
namespace f4m_1402a2b00 {
struct Result1;

struct Member30_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned int u28;
	unsigned short u2c;
	char pad2e[0x2];
	Member30_Result1 k30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c6a778[];
void FUN_141b0f450(void*, void*);
void FUN_140151e30(Result1*);
void FUN_141b41ca0(void*);
void FUN_140152130(Result1*);
void FUN_140153d70(Result1*, unsigned char);

Result1* FUN_1402a2b00()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	FUN_140151e30(r1);
	r1->pVtable = DAT_142c6a778;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u2c = 0;
	FUN_141b41ca0(&r1->k30);
	r1->u1a = 0x97;
	FUN_140152130(r1);
	FUN_140153d70(r1, 1);
	return r1;
	}
	return r1;
}
}   // namespace f4m_1402a2b00

// @f4 0x1402a2b90
namespace f4m_1402a2b90 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void* FUN_141b41fe0(void*);

void FUN_1402a2b90(Object* apArg1)
{
    FUN_141b41fe0(&apArg1->m30);
}
}   // namespace f4m_1402a2b90

// @f4 0x1402a2ba0
namespace f4m_1402a2ba0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAttractionRuleFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x97);
}
}   // namespace f4m_1402a2ba0

// @f4 0x1402a2bb0
namespace f4m_1402a2bb0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402a2bb0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402a2bb0

// @f4 0x1402a2bc0
namespace f4m_1402a2bc0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAttractionRuleFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1402a2bc0

// @f4 0x1402a2bd0
namespace f4m_1402a2bd0 {
struct Object_1402a2bd0
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_1402a2bd0(const Object_1402a2bd0* object)
{
    return object->value;
}
}   // namespace f4m_1402a2bd0

// @f4 0x1402a2be0
namespace f4m_1402a2be0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAttractionRule factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAttractionRuleFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x78);
}
}   // namespace f4m_1402a2be0

// @f4 0x1402a2c30
namespace f4m_1402a2c30 {
struct S_1402a2c30 { uint32_t f0,f1,f2,f3,f4,f5,f6,f7,f8; };
void FUN_1402a2c30(S_1402a2c30* self, S_1402a2c30* src)
{
    self->f0 = src->f0; self->f1 = src->f1; self->f2 = src->f2;
    self->f3 = src->f3; self->f4 = src->f4; self->f5 = src->f5;
    self->f6 = src->f6; self->f7 = src->f7; self->f8 = src->f8;
}
}   // namespace f4m_1402a2c30

// @f4 0x1402a2ce0
namespace f4m_1402a2ce0 {
// Stand-ins (Q5 flagged until include/ has the types).
struct Row_1402a2ce0 {
    float x;
    float y;
    float z;

    void operator+=(const Row_1402a2ce0& o) {
        x += o.x;
        y += o.y;
        z += o.z;
    }
};

struct Mat3x3_1402a2ce0 {
    Row_1402a2ce0 r0;
    Row_1402a2ce0 r1;
    Row_1402a2ce0 r2;

    void FUN_1402a2ce0(Mat3x3_1402a2ce0* o);
};

void Mat3x3_1402a2ce0::FUN_1402a2ce0(Mat3x3_1402a2ce0* o)
{
    r0 += o->r0;
    r1 += o->r1;
    r2 += o->r2;
}
}   // namespace f4m_1402a2ce0

// @f4 0x1402a2d70
namespace f4m_1402a2d70 {
// src: PC_PDB_2019 0x1402a2d70

struct NiPoint3
{
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08

    NiPoint3& operator*=(float afScalar);
};

struct BGSCharacterMorph
{
    struct Transform
    {
        NiPoint3 kPosition; // +0x00
        NiPoint3 kRotation; // +0x0C
        NiPoint3 kScale;    // +0x18

        void operator*=(float afScalar);
    };
};

NiPoint3& NiPoint3::operator*=(float afScalar)
{
    x *= afScalar;
    y *= afScalar;
    z *= afScalar;
    return *this;
}

void BGSCharacterMorph::Transform::operator*=(float afScalar)
{
    kPosition *= afScalar;
    kRotation *= afScalar;
    kScale *= afScalar;
}
}   // namespace f4m_1402a2d70

// @f4 0x1402a2df0
namespace f4m_1402a2df0 {
struct MorphPoint {
  float x, y, z;
};

struct FaceMorphValues {
  MorphPoint position, rotation;
  float scale;
  float extra[2];
};

struct MorphWriter {
  unsigned char *begin;
  unsigned length;
  unsigned char *cursor;

  void write(float value) {
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      *cursor = bytes[i];
      ++cursor;
    }
  }
};

void FUN_1402a2df0(const FaceMorphValues &morph, MorphWriter &writer) {
  writer.write(morph.position.x);
  writer.write(morph.position.y);
  writer.write(morph.position.z);
  writer.write(morph.rotation.x);
  writer.write(morph.rotation.y);
  writer.write(morph.rotation.z);
  writer.write(morph.scale);
  writer.write(morph.extra[0]);
  writer.write(morph.extra[1]);
}
}   // namespace f4m_1402a2df0
