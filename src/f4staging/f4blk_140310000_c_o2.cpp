// src/f4staging/f4blk_140310000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x14031c050
namespace f4m_14031c050 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14031c050(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031c050

// @f4 0x14031c0e0
namespace f4m_14031c0e0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14031c0e0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14031c0e0

// @f4 0x14031c100
namespace f4m_14031c100 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14031c100(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14031c100

// @f4 0x14031c150
namespace f4m_14031c150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031c150(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14031c150

// @f4 0x14031c1a0
namespace f4m_14031c1a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031c1a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14031c1a0

// @f4 0x14031c240
namespace f4m_14031c240 {
class TESForm;
class TESLevCharacter;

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
ConcreteFormFactory<TESLevCharacter, 46>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(46, this);
}
}   // namespace f4m_14031c240

// @f4 0x14031c2b0
namespace f4m_14031c2b0 {
class TESForm;
class TESLevCharacter;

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
ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory()
{
    FUN_140151c30(46);
    FUN_140151af0(this);
}
}   // namespace f4m_14031c2b0

// @f4 0x14031c320
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031c320 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLevCharacter;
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

ConcreteFormFactory<TESLevCharacter, 46>* FUN_14031c320(ConcreteFormFactory<TESLevCharacter, 46>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031c320
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031c390
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031c390 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESLevCharacter;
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

ConcreteFormFactory<TESLevCharacter, 46>* FUN_14031c390(ConcreteFormFactory<TESLevCharacter, 46>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevCharacter, 46>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031c390
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031c400
namespace f4m_14031c400 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x28];
    unsigned char m98; // +0x98
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c780a8[];
extern unsigned char DAT_142c783e8[];
extern unsigned char DAT_142c78458[];
extern unsigned char DAT_1438cc980[];
void* FUN_140052c90(Object2*, int);
void* FUN_14015b640(void*);
void* FUN_140326ca0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14031c400(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c780a8;
    apArg1->m68 = DAT_142c783e8;
    Object2* sub = (Object2*)&apArg1->m98;
    sub->m0 = DAT_142c78458;
    FUN_140052c90(sub, apArg2);
    FUN_14015b640(&apArg1->m68);
    FUN_140326ca0(apArg1);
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
}   // namespace f4m_14031c400

// @f4 0x14031c590
namespace f4m_14031c590 {
class MemoryManager;
class TESLevCharacter;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESLevCharacter* FUN_14031b8a0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESLevCharacter, static_cast<ENUM_FORM_ID>(46)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESLevCharacter* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESLevCharacter* ConcreteFormFactory<TESLevCharacter, static_cast<ENUM_FORM_ID>(46)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xd8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14031b8a0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14031c590

// @f4 0x14031c5e0
namespace f4m_14031c5e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevCharacter factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevCharacterFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2e);
}
}   // namespace f4m_14031c5e0

// @f4 0x14031c5f0
namespace f4m_14031c5f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031c5f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031c5f0

// @f4 0x14031c600
namespace f4m_14031c600 {
// src: RTTI, virtual slot 6 of the ConcreteObjectFormFactory<VTESLevCharacter> vtable; a no-op stub that always returns zero.
int FUN_14031c600()
{
    return 0;
}
}   // namespace f4m_14031c600

// @f4 0x14031c610
namespace f4m_14031c610 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14031c610(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031c610

// @f4 0x14031c620
namespace f4m_14031c620 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevCharacter factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevCharacterFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xe);
}
}   // namespace f4m_14031c620

// @f4 0x14031c630
namespace f4m_14031c630 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14031c630(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14031c630

// @f4 0x14031c650
namespace f4m_14031c650 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14031c650(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14031c650

// @f4 0x14031c6b0
namespace f4m_14031c6b0 {
// FUN_14031c6b0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14031c6b0;

class Checker_14031c6b0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14031c6b0* a_item);  // 20
};

struct Callback_14031c6b0 {
    bool*              result;   // 00
    Checker_14031c6b0* checker;  // 08

    uint32_t FUN_14031c6b0(void* a_key, Item_14031c6b0* a_item);
};

uint32_t Callback_14031c6b0::FUN_14031c6b0(void* a_key, Item_14031c6b0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14031c6b0

// @f4 0x14031c720
namespace f4m_14031c720 {
extern "C" void FUN_140324310(void* self);
extern "C" void FUN_14015b610(void* self);
extern "C" void FUN_140152130(void* self);
extern "C" void* DAT_142c78588;
extern "C" void* DAT_142c788c8;

struct TESLevItem_14031c720 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
    void* vtable68;
};

extern "C" TESLevItem_14031c720* FUN_14031c720(TESLevItem_14031c720* self)
{
    FUN_140324310(self);
    FUN_14015b610(&self->vtable68);
    self->vtable = &DAT_142c78588;
    self->unk1a = 0x38;
    self->vtable68 = &DAT_142c788c8;
    FUN_140152130(self);
    return self;
}
}   // namespace f4m_14031c720

// @f4 0x14031c770
namespace f4m_14031c770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
};

extern unsigned char DAT_142c78588[];
extern unsigned char DAT_142c788c8[];
extern unsigned char DAT_1436e38c8[];
extern void* DAT_1436e38e8;
void FUN_14015b640(void*);
void FUN_14031cf30(void*, void*, int, void*, void*);
void FUN_140324400(void*);
void FUN_141b10830(void*, Object*, int);

void FUN_14031c770(Object* apArg1)
{
    {
        void* tmp;
        int tmp2;
        char tmp3;
        tmp = apArg1;
        apArg1->m0 = DAT_142c78588;
        apArg1->m68 = DAT_142c788c8;
        FUN_141b10830(&tmp2, apArg1, 0);
        FUN_14031cf30(DAT_1436e38c8, DAT_1436e38e8, tmp2, &tmp, &tmp3);
    }
    FUN_14015b640(&apArg1->m68);
    FUN_140324400(apArg1);
}
}   // namespace f4m_14031c770

// @f4 0x14031c7f0
namespace f4m_14031c7f0 {
// mov eax, dword ptr [rip -> DAT_1436e38a0]. // src: reasoned name

extern "C" { extern int DAT_1436e38a0; }

int FUN_14031c7f0(void)
{
    return DAT_1436e38a0;
}
}   // namespace f4m_14031c7f0

// @f4 0x14031c800
namespace f4m_14031c800 {
struct NamedForm;
struct FullNameComponent;
struct FixedString
{
    const char* text;
};

struct NameEntry
{
    const NamedForm* form;
    FixedString name;
    NameEntry* next;
};

extern NameEntry* DAT_1436e38e8;
extern NameEntry* DAT_1436e38d8;
extern uint32_t DAT_1436e38cc;

void FUN_1401b2cf0(FixedString* name);
const char* FUN_1401b2e10(const FixedString* name);
void FUN_141b10830(uint32_t* hash, const NamedForm* form, uint32_t seed);
void FUN_141b427e0(FixedString* name);
void FUN_141b42850(FixedString* destination, const FixedString* source);

inline uint32_t HashForm(const NamedForm* form)
{
    uint32_t hash;
    FUN_141b10830(&hash, form, 0);
    return hash;
}

inline const NameEntry* FindFormName(const NamedForm* form, uint32_t hash)
{
    const NameEntry* found = 0;
    NameEntry* entries = DAT_1436e38e8;
    if (entries)
    {
        NameEntry* entry = entries + ((DAT_1436e38cc - 1) & hash);
        if (entry && entry->next)
        {
            const NameEntry* chainEnd = DAT_1436e38d8;
            do
            {
                if (entry->form == form)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}

const char* FUN_14031c800(const FullNameComponent* fullName)
{
    FixedString name;
    FUN_1401b2cf0(&name);
    const size_t fullNameBaseOffset = 0x68;
    const NamedForm* form = reinterpret_cast<const NamedForm*>(
        reinterpret_cast<const char*>(fullName) - fullNameBaseOffset);
    const NameEntry* entry = FindFormName(form, HashForm(form));
    if (entry)
        FUN_141b42850(&name, &entry->name);
    const char* result = FUN_1401b2e10(&name);
    FUN_141b427e0(&name);
    return result;
}
}   // namespace f4m_14031c800

// @f4 0x14031c8b0
namespace f4m_14031c8b0 {
extern bool FUN_14014f1f0(uint32_t flags);
// src: RTTI for TESLevItem, reasoned acceptance of common changes and the
// item-specific flag.
bool AcceptLeveledItemChange(void *item, uint32_t flags) {
  (void)item;
  return FUN_14014f1f0(flags) || flags == 8;
}
}   // namespace f4m_14031c8b0

// @f4 0x14031c8e0
namespace f4m_14031c8e0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};


class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion, formVersionFlags;
  unsigned currentChunk;
  unsigned uiChunkSize;
};
class TESForm;
extern void FUN_140153d70(TESForm *self, bool abInit) throw();
extern unsigned char FUN_1401312a0(TESFile *self) throw();
extern void FUN_140154520(TESForm *self, class TESFile *apFile) throw();
extern int FUN_1401316e0(TESFile *self) throw();
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void FUN_140154230(TESForm const *self, class TESFile *apFile) throw();
extern void FUN_140051400(void *self, class TESFile *apFile) throw();
extern void FUN_1401544d0(TESForm *self, class TESFile *apFile) throw();
extern bool FUN_140131730(TESFile *self) throw();

class TESForm {
public:
  virtual ~TESForm() throw();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void ClearData() throw();
  virtual bool Load(TESFile *) throw();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void LoadBoundObjectData(TESFile *) throw();
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *) throw();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual bool SetFormEditorID(const char *) throw();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void *GetObjectTemplate() throw();
  char formData[0x18];
};

class TESGlobal;
class ContainerItemExtra {
public:
  TESForm *ownerForm;
  void *ownerData;
  float healthMult;
  ContainerItemExtra() throw();
};
struct LEVELED_OBJECT {
  TESForm *form;
  ContainerItemExtra *itemExtra;
};
class TESBoundObject : public TESForm {
  char boundObjectData[0x48];
};
class TESLeveledList {
public:
  void FUN_14031c4a0(unsigned char auiCount) throw();
  void FUN_14015b790(unsigned char acChance) throw();
  void FUN_14015b8b0(class TESGlobal *apGlobal) throw();
  struct LEVELED_OBJECT *FUN_14015bb10(unsigned short asLevel, unsigned short asCount,
                                       unsigned char acChanceNone, class TESForm *apForm,
                                       class ContainerItemExtra *apExtra) throw();
  virtual ~TESLeveledList() throw();
  TESGlobal *chanceGlobal;
  void *keywordChances;
  LEVELED_OBJECT *leveledLists, **scriptAddedLists;
  unsigned char scriptListCount, baseListCount, chanceNone, llFlags, maxUseAllCount;
};
class TESLevItem : public TESBoundObject, public TESLeveledList {
public:
  virtual bool Load(TESFile *apFile) throw();
};
struct FileLeveledObject {
  unsigned short level;
  unsigned formID;
  unsigned short count;
  unsigned char chanceNone;
};
extern LEVELED_OBJECT *DAT_1458e36e0;
extern void FUN_1401556a0(void *arpPairs, class TESFile *apFile) throw();
extern bool FUN_14007e950(ContainerItemExtra *self, class TESFile *apFile) throw();

class BSFixedStringCS {
public:
  const char *pText;
  ~BSFixedStringCS() throw();
};
class BGSLocalizedString : public BSFixedStringCS {
public:
  BGSLocalizedString() throw();
  void LoadChunk(TESFile &) throw();
  bool QEmpty() const throw();
};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned HashFormPointer(const void *p) {
  unsigned value;
  FUN_141b10830(value, reinterpret_cast<unsigned __int64>(p), 0);
  return value;
}
struct NoOpPreviousValueFunctor {};
struct NameTable {
  char header[32];
  void *entries;
  bool FUN_14031d180(void *, unsigned, TESLevItem *const &, const BGSLocalizedString &,
                     NoOpPreviousValueFunctor &) throw();
  void FUN_14031dd20() throw();
  __forceinline void Insert(TESLevItem *const &key, const BGSLocalizedString &value,
                            NoOpPreviousValueFunctor &previous) {
    const unsigned hash = HashFormPointer(key);
    while (!FUN_14031d180(entries, hash, key, value, previous))
      FUN_14031dd20();
  }
  __forceinline void SetAt(TESLevItem *const &key, const BGSLocalizedString &value, NoOpPreviousValueFunctor &previous) {
    Insert(key, value, previous);
  }
};
extern NameTable DAT_1436e38c8;

// src: PC_PDB_2019 0x14031c8e0
bool TESLevItem::Load(TESFile *apFile) throw() {
  if (FUN_1401312a0(apFile) != 0x38)
    return false;
  FUN_140154520(this, apFile);
  union {
    unsigned char uccount;
    unsigned char cdata;
    unsigned itempint;
    NoOpPreviousValueFunctor previous;
  } temp;
  do {
    switch (FUN_1401316e0(apFile)) {
    case 'DIDE': {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      FUN_1401317f0(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DAMV':
      FUN_140154230(this, apFile);
      break;
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'PCTS':
      FUN_1401544d0(this, apFile);
      break;
    case 'ETBO':
    case 'LMBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        FUN_140051400(items, apFile);
      break;
    case 'MANO': {
      BGSLocalizedString name;
      name.LoadChunk(*apFile);
      if (!name.QEmpty())
        DAT_1436e38c8.SetAt(this, name, temp.previous);
      break;
    }
    case 'CKLL':
      FUN_1401556a0(&keywordChances, apFile);
      break;
    case 'FLVL':
      FUN_1401317f0(apFile, &llFlags, 1);
      break;
    case 'MLVL':
      FUN_1401317f0(apFile, &maxUseAllCount, 1);
      break;
    case 'DLVL': {
      temp.cdata = 0;
      FUN_1401317f0(apFile, &temp.cdata, sizeof(temp.cdata));
      FUN_14015b790(temp.cdata);
      break;
    }
    case 'GLVL': {
      temp.itempint = 0;
      FUN_1401317f0(apFile, &temp.itempint, sizeof(temp.itempint));
      chanceGlobal = reinterpret_cast<TESGlobal *>(static_cast<uintptr_t>(temp.itempint));
      break;
    }
    case 'GSVL': {
      temp.itempint = 0;
      FUN_1401317f0(apFile, &temp.itempint, sizeof(temp.itempint));
      FUN_14015b8b0(reinterpret_cast<TESGlobal *>(static_cast<uintptr_t>(temp.itempint)));
      break;
    }
    case 'FOLL':
    case 'ADTC':
    case 'DEOC':
    case 'OLVL':
    case 'TCLL':
      switch (FUN_1401316e0(apFile)) {
      case 'TCLL': {
        temp.uccount = 0;
        FUN_1401317f0(apFile, &temp.uccount, sizeof(temp.uccount));
        FUN_14031c4a0(temp.uccount);
        break;
      }
      case 'OLVL': {
        FileLeveledObject fileLevObj = {};
        FUN_1401317f0(apFile, &fileLevObj, sizeof(fileLevObj));
        if (apFile->formVersion < 69)
          fileLevObj.chanceNone = 0;
        DAT_1458e36e0 = FUN_14015bb10(
            fileLevObj.level, fileLevObj.count, fileLevObj.chanceNone,
            reinterpret_cast<TESForm *>(static_cast<uintptr_t>(fileLevObj.formID)), 0);
        break;
      }
      case 'DEOC':
        if (DAT_1458e36e0) {
          MemoryContext context(0x62);
          void *memory = MemoryManager::Instance().Allocate(sizeof(ContainerItemExtra), 0, false);
          ContainerItemExtra *extra = memory ? new (memory) ContainerItemExtra : 0;
          FUN_14007e950(extra, apFile);
          DAT_1458e36e0->itemExtra = extra;
        }
        break;
      }
      break;
    }
  } while (FUN_140131730(apFile));
  FUN_140153d70(this, false);
  return true;
}
}   // namespace f4m_14031c8e0

// @f4 0x14031cdf0
namespace f4m_14031cdf0 {
class TESLevItem {
public:
    virtual void ClearData();
};

class LeveledItemTable;
class LeveledItemEntry;
extern LeveledItemTable DAT_1436e38c8;
extern LeveledItemEntry* DAT_1436e38e8;
void FUN_141b10830(uint32_t* hash, uintptr_t key, uint32_t seed);
bool FUN_14031cf30(LeveledItemTable* table, LeveledItemEntry* entries,
                   uint32_t hash, TESLevItem* const& key, void* scratch);

// src: TESLevItem RTTI slot 8 and TESForm::ClearData in CommonLibF4.
void TESLevItem::ClearData()
{
    TESLevItem* key = this;
    uint32_t hash;
    uint8_t scratch;
    FUN_141b10830(&hash, reinterpret_cast<uintptr_t>(this), 0);
    FUN_14031cf30(&DAT_1436e38c8, DAT_1436e38e8, hash, key, &scratch);
}
}   // namespace f4m_14031cdf0

// @f4 0x14031ce40
namespace f4m_14031ce40 {
void FUN_140152a00(void*, void*);
void FUN_14015d490(void*, void*);

void FUN_14031ce40(void* apArg1, void* apArg2)
{
    FUN_140152a00(apArg1, apArg2);
    FUN_14015d490((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031ce40

// @f4 0x14031ce80
namespace f4m_14031ce80 {
void FUN_140152a90(void*, void*);
void FUN_14015d5a0(void*, void*);

void FUN_14031ce80(void* apArg1, void* apArg2)
{
    FUN_140152a90(apArg1, apArg2);
    FUN_14015d5a0((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031ce80

// @f4 0x14031cec0
namespace f4m_14031cec0 {
void FUN_140152bb0(void*, void*);
void FUN_14015d6b0(void*, void*);

void FUN_14031cec0(void* apArg1, void* apArg2)
{
    FUN_140152bb0(apArg1, apArg2);
    FUN_14015d6b0((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031cec0

// @f4 0x14031cef0
namespace f4m_14031cef0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14031cef0: hash a 64-bit value with the supplied seed.
uint32_t FUN_14031cef0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14031cef0

// @f4 0x14031cf10
namespace f4m_14031cf10 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14031cf10(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14031cf10

// @f4 0x14031cf30
namespace f4m_14031cf30 {
// Entry value with an out-of-line destructor.  src: reasoned (layout from use)
struct ScatterTableValue14031cf30 { void* data; };
extern void FUN_141b427e0(ScatterTableValue14031cf30* value);

struct ScatterTableEntry14031cf30
{
    uint64_t key;
    ScatterTableValue14031cf30 value;
    ScatterTableEntry14031cf30* next;
};

struct ScatterTable14031cf30
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14031cf30* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14031cf30(ScatterTable14031cf30* table, ScatterTableEntry14031cf30* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14031cf30* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14031cf30* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14031cf30* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_141b427e0(&entry->value);
                    } else {
                        entry->next = 0;
                        FUN_141b427e0(&entry->value);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14031cf30
