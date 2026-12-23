// src/f4staging/f4blk_1404a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1404aa020
namespace f4m_1404aa020 {
struct Member20
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20 k20;
	unsigned __int64 u28;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142c8ee28[];
void FUN_141b41ca0(void* apThis);

Object* FUN_1404aa020(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable = DAT_142c8ee28;
	FUN_141b41ca0(&apThis->k20);
	apThis->u28 = 0;
	apThis->u1a = 0x72;
	return apThis;
}
}   // namespace f4m_1404aa020

// @f4 0x1404aa060
namespace f4m_1404aa060 {
// The BGSFootstep vtable.  src: data in the executable
extern "C" char DAT_142c8ee28[];

// The base-form constructor.  src: traced callee
extern "C" void FUN_140151e30(void* self);

// The base-form destructor.  src: traced callee
extern "C" void FUN_140152030(void* self);

// The BSFixedString default constructor.  src: traced callee
extern "C" void FUN_141b41ca0(void* str);

// A fixed string (8-byte pointer).  src: reasoned name
struct BSFixedString {
    void* m_pData;
    ~BSFixedString();
};

// Builds and destroys a temporary BGSFootstep.  src: reasoned name
void FUN_1404aa060()
{
    uint8_t buf[0x30];

    FUN_140151e30(buf);
    *(void**)buf = (void*)DAT_142c8ee28;
    FUN_141b41ca0(buf + 0x20);
    *(uint64_t*)(buf + 0x28) = 0;
    buf[0x1a] = 0x72;

    ((BSFixedString*)(buf + 0x20))->~BSFixedString();
    FUN_140152030(buf);
}
}   // namespace f4m_1404aa060

// @f4 0x1404aa330
namespace f4m_1404aa330 {
// Finishes initializing a footstep form the first time: unless form flag bit 3 is already set, turns the form ID
// stored in the impact set slot into the impact data set it names, then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    TESFile* GetFile(int index);                                    // name from the shared symbol map
    static void AddCompileIndex(unsigned int& formID, TESFile* file);   // name from the shared symbol map
    static TESForm* FUN_140152c90(uint32_t formID);
    void FUN_140153d70(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

// src: RTTI (BGSImpactDataSet)
class BGSImpactDataSet : public TESForm
{
};

// src: RTTI (BGSFootstep); fields after CommonLibF4 TESForms.h.
class BGSFootstep : public TESForm
{
public:
    void FUN_1404aa330();

    BSFixedString tagString;
    BGSImpactDataSet* impactSet;
};

void BGSFootstep::FUN_1404aa330()
{
    if (!TestFlag(3))
    {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(impactSet));
        if (formID)
        {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            impactSet = dynamic_cast<BGSImpactDataSet*>(TESForm::FUN_140152c90(formID));
        }
        FUN_140153d70(true);
    }
}
}   // namespace f4m_1404aa330

// @f4 0x1404aa3a0
namespace f4m_1404aa3a0 {
class BGSFootstep;
extern void FUN_140151bd0(uint8_t type, void *factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void *factory);

template <class Form, uint32_t Type> class ConcreteFormFactory {
public:
  ConcreteFormFactory(const char *name);
  virtual ~ConcreteFormFactory();
  const char *name;
};

// src: RTTI for ConcreteFormFactory<BGSFootstep, 114>; registers the named form
// factory.
template <>
ConcreteFormFactory<BGSFootstep, 114>::ConcreteFormFactory(const char *name)
    : name(name) {
  FUN_140151bd0(114, this);
}
}   // namespace f4m_1404aa3a0

// @f4 0x1404aa410
namespace f4m_1404aa410 {
class TESForm;
class BGSFootstep;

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
ConcreteFormFactory<BGSFootstep, 114>::~ConcreteFormFactory()
{
    FUN_140151c30(114);
    FUN_140151af0(this);
}
}   // namespace f4m_1404aa410

// @f4 0x1404aa470
namespace f4m_1404aa470 {
struct Object {
    uint8_t pad0[0x20];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);
void FUN_140152030(Object* obj);

void FUN_1404aa470(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x20));
    FUN_140152030(obj);
}
}   // namespace f4m_1404aa470

// @f4 0x1404aa490
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404aa490 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSFootstep;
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

ConcreteFormFactory<BGSFootstep, 114>* FUN_1404aa490(ConcreteFormFactory<BGSFootstep, 114>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSFootstep, 114>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404aa490
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404aa500
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404aa500 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSFootstep;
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

ConcreteFormFactory<BGSFootstep, 114>* FUN_1404aa500(ConcreteFormFactory<BGSFootstep, 114>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSFootstep, 114>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404aa500
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404aa570
namespace f4m_1404aa570 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_140152030(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1404aa570(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 0x20);
    FUN_140152030(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404aa570

// @f4 0x1404aa5e0
namespace f4m_1404aa5e0 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142c8ee28[]; // ??_7BGSFootstep@@6B@

class BGSFootstep;
void FUN_140151e30(BGSFootstep* form) throw(); // TESForm constructor

// src: Bethesda's BSFixedString
struct BSFixedString
{
    void FUN_141b41ca0() throw(); // default constructor
    void* data;
};

// src: RTTI
class BGSFootstep
{
public:
    BGSFootstep() throw()
    {
        FUN_140151e30(this);
        vtable = DAT_142c8ee28;
        tag.FUN_141b41ca0();
        impactSet = NULL;
        formType = 0x72;
    }

    void**        vtable;      // 0x00
    uint8_t       unk08[0x12];
    uint8_t       formType;    // 0x1A
    uint8_t       unk1B[5];
    BSFixedString tag;         // 0x20
    void*         impactSet;   // 0x28
};

// The form factory's create function: allocates and constructs a BGSFootstep.
BGSFootstep* FUN_1404aa5e0()
{
    void* memory = MemoryManager::GetSingleton().Allocate(sizeof(BGSFootstep), 0, false);
    return new (memory) BGSFootstep();
}
}   // namespace f4m_1404aa5e0

// @f4 0x1404aa660
namespace f4m_1404aa660 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSFootstep factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSFootstepFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x72);
}
}   // namespace f4m_1404aa660

// @f4 0x1404aa670
namespace f4m_1404aa670 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404aa670(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404aa670

// @f4 0x1404aa680
namespace f4m_1404aa680 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSFootstep factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSFootstepFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404aa680

// @f4 0x1404aa690
namespace f4m_1404aa690 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404aa690(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404aa690

// @f4 0x1404aa6a0
namespace f4m_1404aa6a0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSFootstep factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSFootstepFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x49);
}
}   // namespace f4m_1404aa6a0

// @f4 0x1404aa6b0
namespace f4m_1404aa6b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1404aa6b0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1404aa6b0

// @f4 0x1404aa6c0
namespace f4m_1404aa6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_141b41ed0(void*);

void FUN_1404aa6c0(Object* apArg1)
{
    FUN_141b41ed0(&apArg1->m20);
}
}   // namespace f4m_1404aa6c0

// @f4 0x1404aa6d0
namespace f4m_1404aa6d0 {
uint64_t FUN_140151e30();
uint64_t FUN_141b10fd0(uint64_t);
uint64_t FUN_141b10d00(uint64_t);

extern unsigned char DAT_142c8f178[];

uint64_t FUN_1404aa6d0(uint64_t arg1)
{
    FUN_140151e30();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8f178);
    uint64_t loopValue1 = arg1 + 0x20;
    uint32_t loopValue2 = 4;
    do {
        FUN_141b10fd0(loopValue1);
        FUN_141b10d00(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x73;
    return arg1;
}
}   // namespace f4m_1404aa6d0

// @f4 0x1404aa740
namespace f4m_1404aa740 {
// addr: 0x1404aa740
// src: public symbol (BGSFootstepSet::FindFootstep)

struct BSFixedString_1404aa740 {
    const void* pData;

    bool operator==(const BSFixedString_1404aa740& rhs) const { return pData == rhs.pData; }
};

class BGSFootstep_1404aa740 {
public:
    uint8_t base[0x20];
    BSFixedString_1404aa740 TagString;
    void* pImpactSet;
};

template <class T>
struct BSTArray_1404aa740 : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? nullptr : (T*)data; }
    T* end() const { return empty() ? nullptr : (T*)data + size; }
};

class BGSFootstepSet_1404aa740 {
public:
    virtual ~BGSFootstepSet_1404aa740();
    BGSFootstep_1404aa740* FUN_1404aa740(uint32_t auiMode, const BSFixedString_1404aa740& arTag) const;

    uint8_t base[0x18];
    BSTArray_1404aa740<BGSFootstep_1404aa740*> EntriesA[5];
};

BGSFootstep_1404aa740* BGSFootstepSet_1404aa740::FUN_1404aa740(uint32_t auiMode, const BSFixedString_1404aa740& arTag) const
{
    BGSFootstep_1404aa740* result = nullptr;
    if (auiMode < 5) {
        const BSTArray_1404aa740<BGSFootstep_1404aa740*>& entries = EntriesA[auiMode];
        for (BGSFootstep_1404aa740* const& footstep : entries) {
            if (footstep && footstep->TagString == arTag) {
                result = footstep;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1404aa740

// @f4 0x1404aa7a0
namespace f4m_1404aa7a0 {
struct Object2_1404ab2f0;

extern const void* const DAT_142c8f178[];

struct Object_1404aa7a0;
void FUN_140151e30(void*);
void FUN_140152030(void* object);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(void* base);
void FUN_141b11250(Object2_1404ab2f0*);

struct Object2_1404aa7a0 {
    BSTArrayHeapAllocator allocator;     
    BSTArrayBase base;                   
};

struct Object_1404aa7a0 {
    const void* const* vtable;           
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint16_t unk18;                      
    uint8_t kind;                        
    Object2_1404aa7a0 arrays[5];           
};

void FUN_1404aa7a0()
{
    Object_1404aa7a0 object;
    FUN_140151e30((void*)&object);
    int count = 4;
    Object2_1404aa7a0* item = object.arrays;
    object.vtable = DAT_142c8f178;
    for (int i = count; i >= 0; --i)
    {
        FUN_141b10fd0(&item->allocator);
        FUN_141b10d00(&item->base);
        ++item;
    }
    object.kind = 0x73;
    Object2_1404aa7a0* tail = object.arrays + 5;
    for (int i = count; i >= 0; --i)
    {
        --tail;
        if (tail->allocator.data)
        {
            tail->allocator.Deallocate();
            tail->base.size = 0;
        }
        FUN_141b10fc0(&tail->base);
        FUN_141b11250((Object2_1404ab2f0*)&tail->allocator);
    }
    FUN_140152030(&object);
}
}   // namespace f4m_1404aa7a0

// @f4 0x1404aad90
namespace f4m_1404aad90 {
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436eee30[];
__int64 FUN_140152c90(int);
__int64 FUN_140153690(__int64, int);
void FUN_1401549f0(__int64, __int64);
int FUN_141b10d80(__int64, __int64, int, int);
__int64 FUN_142936c62(__int64, int, __int64, __int64, int);

int FUN_1404aad90(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    int v_lh0;
    unsigned int v1006;
    __int64 v1011;
    __int64 v1020;
    __int64 v1021;
    unsigned int v1035;
    __int64 v1040;
    __int64 v1049;
    __int64 v1050;
    unsigned int v1051;
    __int64 v1052;
    
    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    unsigned int v1069;
    __int64 v1070;
    unsigned int v1071;
    unsigned int v1076;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    unsigned int v1088;
    __int64 t19;
    v1003 = (__int64)((__int64)(a0));
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1005 = (__int64)((__int64)(a1));
    v_lh0 = (int)((unsigned int)(a1));
    __int64 v1057;
    if ((unsigned int)(a1) != (unsigned int)0) {
        if (v1004 != (__int64)0) {
            v1006 = (unsigned int)((int)(-1));
            v1011 = (__int64)FUN_140153690((__int64)(v1004), (int)((int)(v1006)));
            v1020 = (__int64)((__int64)&v_lh0);
            v1021 = (__int64)(v1011);
            FUN_1401549f0((__int64)(v1020), (__int64)(v1021));
            v1035 = (unsigned int)(v_lh0);
            v1040 = (__int64)FUN_140152c90((int)((int)(v1035)));
            v1049 = (__int64)((__int64)DAT_1436eee30);
            v1050 = (__int64)((__int64)DAT_1436cb140);
            v1051 = (unsigned int)((unsigned int)0);
            v1052 = (__int64)(v1040);
            v1057 = (__int64)FUN_142936c62((__int64)(v1052), (int)((int)(v1051)), (__int64)(v1050), (__int64)(v1049), (int)((int)0));
            v1005 = (__int64)(v1057);
            if (v1057 == (__int64)0) goto L1404aae49;
        }
    }
    v1066 = (__int64)(*(__int64*)((char*)(v1003)));
    v1067 = (__int64)((__int64)DAT_142c4a948);
    v1068 = (__int64)((__int64)&lframe);
    v1069 = (unsigned int)(*(int*)((char*)(v1066) + 8));
    v1070 = (__int64)(v1066 + (__int64)16);
    v1071 = (unsigned int)((int)8);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1067);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1066);
    v1076 = (int)FUN_141b10d80((__int64)(v1070), (__int64)(v1068), (int)((int)(v1069)), (int)((int)(v1071)));
    if (v1076 != (unsigned int)(-1)) {
        v1085 = (unsigned int)(v1076);
        v1086 = (__int64)(*(__int64*)((char*)(v1066)));
        t19 = (__int64)(v1085 << (int)3);
        v1087 = (__int64)(v1086 + t19);
        v1088 = (unsigned int)((int)1);
        if (v1087 == (__int64)0) {
          ;
      return (int)((int)(v1088));
        }
        *(__int64*)((char*)(v1087)) = (__int64)(v1005);
        return (int)((int)(v1088));
    }
    L1404aae49:;
    v1088 = (unsigned int)((int)1);
    ;
    return (int)((int)(v1088));
}
}   // namespace f4m_1404aad90

// @f4 0x1404aaee0
namespace f4m_1404aaee0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404aaee0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;

// A game form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t aFormID);
};

// A footstep form.  src: PC_PDB_2019 BGSFootstep
class BGSFootstep : public TESForm {
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

class Unknown1404aaee0Array;

// The captures of the lambda: the array the resolved footsteps go to and the form whose file the ids come from.
struct Unknown1404aaee0Lambda {
    Unknown1404aaee0Array* pTarget;
    TESForm* pOwner;
};

// A BSTArray of footsteps on the heap allocator.  src: PC_PDB_2019 BSTArray<BGSFootstep*,BSTArrayHeapAllocator>
class Unknown1404aaee0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSFootstep** begin()
    {
        BGSFootstep** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSFootstep**>(data);
        }
        return first;
    }
    BGSFootstep** end()
    {
        BGSFootstep** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSFootstep**>(data) + size;
        }
        return last;
    }

    void Add(BGSFootstep* const& item)
    {
        Unknown1404aaee0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSFootstep*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            BGSFootstep** slot = static_cast<BGSFootstep**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    // ForEach with the loader's lambda: turns each stored form id into its footstep and adds it to the target.
    BSContainer::ForEachResult FUN_1404aaee0(const Unknown1404aaee0Lambda& functor);
};

// src: PC_PDB_2019 0x1404aaee0
BSContainer::ForEachResult Unknown1404aaee0Array::FUN_1404aaee0(const Unknown1404aaee0Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSFootstep** it = begin(), **last = end(); it != last && result == BSContainer::kContinue; ++it) {
        BGSFootstep* pFootstep = *it;
        TESForm* pOwner = functor.pOwner;
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pFootstep));
        if (formID && pOwner) {
            TESForm::AddCompileIndex(formID, pOwner->GetFile(-1));
            pFootstep = dynamic_cast<BGSFootstep*>(TESForm::GetFormByNumericID(formID));
            if (!pFootstep) {
                continue;
            }
        }
        functor.pTarget->Add(pFootstep);
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace f4m_1404aaee0
