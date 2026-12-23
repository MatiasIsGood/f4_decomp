// src/f4staging/f4blk_140160000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "TESForm.h"
#include <stddef.h>
#include <typeinfo>
#include "BSTArray.h"

// @f4 0x140169080
namespace f4m_140169080 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142c5a418[];
void FUN_141b41ca0(void* apThis);
void FUN_140169100(Object* apThis);

Object* FUN_140169080(Object* apThis)
{
	apThis->pVtable = DAT_142c5a418;
	FUN_141b41ca0(&apThis->k8);
	FUN_140169100(apThis);
	return apThis;
}
}   // namespace f4m_140169080

// @f4 0x1401690c0
namespace f4m_1401690c0 {
extern "C" {
    void FUN_141b41e60(void* param1);
}

extern "C" {
    const void* DAT_142c5a418[];
    const void* DAT_142c4bf38[];
}

void FUN_1401690c0(void* param1) {
    *(const void**)param1 = DAT_142c5a418;
    FUN_141b41e60((uint8_t*)param1 + 0x8);
    *(const void**)param1 = DAT_142c4bf38;
}
}   // namespace f4m_1401690c0

// @f4 0x140169100
namespace f4m_140169100 {
// AlchemyItem, virtual function slot 2 (src: RTTI).
struct BSFixedString {
    void FUN_141b41d40(const char* text);   // BSFixedString::BSFixedString(char const*)
    void* data;
};

// Stand-in for the subobject at offset 8 of the item.
struct ItemSubobject {
    void FUN_141b41ed0(const BSFixedString& text);
};

struct AlchemyItem {
    void* vtable;                 // 0x00
    ItemSubobject sub;            // 0x08

    void FUN_140169100();
};

extern int DAT_1458d4178;                        // one-time initialization flag
extern BSFixedString DAT_1458d4170;              // lazily constructed static string
extern char DAT_142c4bb83[];                     // string used to build the static
extern char DAT_142b57d10[];                     // argument passed to FUN_142936bcc
extern __declspec(thread) int DAT_146a8c9c0;     // thread-local slot (SECREL 0x9c0)
extern int _tls_index;
void FUN_142936bcc(void* arg);

struct TlsSave { int value; };

void AlchemyItem::FUN_140169100() {
    TlsSave saved;
    saved.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;
    int flags = DAT_1458d4178;
    if (!(flags & 1)) {
        DAT_1458d4178 = flags | 1;
        DAT_1458d4170.FUN_141b41d40(DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    sub.FUN_141b41ed0(DAT_1458d4170);
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140169100

// @f4 0x140169190
namespace f4m_140169190 {
// Does nothing (an empty override or callback).
void FUN_140169190()
{
}
}   // namespace f4m_140169190

// @f4 0x1401691a0
namespace f4m_1401691a0 {
struct FixedString
{
    const char* text;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESTexture : public BaseFormComponent
{
public:
    FixedString path;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
FixedString* FUN_141b41ed0(FixedString* destination, const FixedString& source);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t next)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = next;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_1401691a0(TESTexture* destination, const BaseFormComponent* source)
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    if (const TESTexture* texture = dynamic_cast<const TESTexture*>(source))
        FUN_141b41ed0(&destination->path, texture->path);
    scope.Leave();
}
}   // namespace f4m_1401691a0

// @f4 0x140169230
namespace f4m_140169230 {
extern "C" __declspec(dllimport) int _stricmp(const char*,const char*);
extern char DAT_1436ced48,DAT_1436cdee8;
void* FUN_142936c62(void*,int,const void*,const void*,int);
struct String {unsigned FUN_141b42170();const char* FUN_141b41fe0();};
struct Component {void* vtable;String name;bool FUN_140169230(Component*);};
bool Component::FUN_140169230(Component* other){
 Component* compared=(Component*)FUN_142936c62(other,0,&DAT_1436cdee8,&DAT_1436ced48,0);
 if(!compared)return true;
 if(name.FUN_141b42170()||compared->name.FUN_141b42170()){
  unsigned length=name.FUN_141b42170();
  if(length!=compared->name.FUN_141b42170())return true;
  if(_stricmp(name.FUN_141b41fe0(),compared->name.FUN_141b41fe0()))return true;
 }
 return false;
}
}   // namespace f4m_140169230

// @f4 0x140169300
namespace f4m_140169300 {
unsigned __int64 FUN_141b41fe0(unsigned __int64);
void FUN_140169330(unsigned __int64, unsigned __int64);

void FUN_140169300(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_141b41fe0(auiArg0 + 8);
	FUN_140169330(auiArg1, r0);
}
}   // namespace f4m_140169300

// @f4 0x140169330
namespace f4m_140169330 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct StringHolder_140169330 {
    char* data;
};

extern const char DAT_142c4bb83;

void FUN_140044040(StringHolder_140169330* holder, const char* text, int flags);

const char* FUN_140169330(StringHolder_140169330* holder, const char* path)
{
    if (!path)
        return 0;

    char buffer[0x104];
    strcpy_s(buffer, 0x104, path);

    char* dot = strrchr(buffer, '.');
    if (!dot)
        return 0;

    *dot = 0;

    char formatted[0x104];
    FormatTextBuffer(formatted, 0x104, "%s_n.dds", buffer);

    FUN_140044040(holder, formatted, 0);

    char* result = holder->data;
    const char* fallback = &DAT_142c4bb83;
    return result ? result : fallback;
}
}   // namespace f4m_140169330

// @f4 0x1401693d0
namespace f4m_1401693d0 {
// src: replaces the final extension with the texture suffix "_n.dds".
void BuildNormalMapPath(const char* sourcePath, char* texturePath)
{
    const size_t pathCapacity = 260;
    strcpy_s(texturePath, pathCapacity, sourcePath);
    char* extension = strrchr(texturePath, '.');
    if (extension)
        strcpy_s(extension, pathCapacity - (extension - texturePath), "_n.dds");
}
}   // namespace f4m_1401693d0

// @f4 0x140169430
namespace f4m_140169430 {
struct BSString_140169430 {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

extern "C" int FUN_14006e490(BSString_140169430* out, const char* format, ...);
extern "C" char DAT_142c4bb83[];

// addr: 0x140169430
// src: public PC_PDB_2019 0x140169430
const char* FUN_140169430(BSString_140169430& aOutFilename, const char* apTextureName)
{
    if (!apTextureName)
        return 0;

    char porigFilename[0x104];
    strcpy_s(porigFilename, 0x104, apTextureName);

    char* dot = strrchr(porigFilename, '.');
    if (!dot)
        return 0;

    *dot = 0;

    size_t length = strlen(porigFilename);
    if (length >= 2) {
        char* end = porigFilename + length;
        if (end[-2] == '_' && isalpha((unsigned char)end[-1]))
            end[-2] = 0;
    }

    FUN_14006e490(&aOutFilename, "%s.dds", porigFilename);
    return aOutFilename.pString ? aOutFilename.pString : DAT_142c4bb83;
}
}   // namespace f4m_140169430

// @f4 0x140169500
namespace f4m_140169500 {
// src: replaces the final extension with the texture suffix "_sk.dds".
void BuildSkTexturePath(const char* sourcePath, char* texturePath)
{
    const size_t pathCapacity = 260;
    strcpy_s(texturePath, pathCapacity, sourcePath);
    char* extension = strrchr(texturePath, '.');
    if (extension)
        strcpy_s(extension, pathCapacity - (extension - texturePath), "_sk.dds");
}
}   // namespace f4m_140169500

// @f4 0x140169570
namespace f4m_140169570 {
void FUN_141b0ecc0(void*, size_t, size_t) throw();
void FUN_141b0ed40(void*) throw();

struct AutoScrapBuffer
{
    char* ptr;
    AutoScrapBuffer(size_t size, size_t align) { FUN_141b0ecc0(this, size, align); }
    ~AutoScrapBuffer() { FUN_141b0ed40(this); }
};

struct TESFile
{
    uint8_t pad0[0x2b8];
    uint32_t m2b8;
};

struct TESTexture
{
    uint8_t pad0[0x8];
    void* TextureName;
};

extern __declspec(thread) int DAT_146a8c9c0;
void FUN_1400b6840(void*, char*) throw();
bool FUN_140131a50(void*, char*) throw();
void* FUN_141b41e70(void*, const char*) throw();

struct ContextGuard
{
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

void FUN_140169570(TESTexture* apTexture, TESFile* apFile)
{
    if (apFile != 0)
    {
        if (apTexture != 0)
        {
            uint32_t size = apFile->m2b8;
            if (size != 0)
            {
                AutoScrapBuffer buff(size, 8);
                char* ptr = buff.ptr;
                FUN_140131a50(apFile, ptr);
                FUN_1400b6840(apTexture, ptr);
                return;
            }
            ContextGuard guard(0x62);
            FUN_141b41e70(&apTexture->TextureName, 0);
        }
    }
}
}   // namespace f4m_140169570

// @f4 0x140169630
namespace f4m_140169630 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_141b42170(uint64_t);

extern unsigned char DAT_1436ced48[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_140169630(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_142936c62(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ced48), 0);
    if (!(callResult1 == 0)) {
        return FUN_141b42170(callResult1 + 0x8);
    }
    return callResult1;
}
}   // namespace f4m_140169630

// @f4 0x140169670
namespace f4m_140169670 {
// Pooled engine string.
struct BSFixedString {
    const char* FUN_141b41fe0() const;

    void* data;
};

// Form component holding a texture path.  src: RTTI (class name)
class TESTexture {
public:
    virtual ~TESTexture();

    BSFixedString textureName;
};

const char* FUN_14014d860(TESForm* form, void* owner);

// Returns the form's texture path when it has a texture component, otherwise its model path or an empty string.
const char* FUN_140169670(TESForm* form, void* owner)
{
    TESTexture* texture = dynamic_cast<TESTexture*>(form);
    if (!texture) {
        const char* path = FUN_14014d860(form, owner);
        return path ? path : "";
    }
    return texture->textureName.FUN_141b41fe0();
}
}   // namespace f4m_140169670

// @f4 0x1401696f0
namespace f4m_1401696f0 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_141b41fe0(uint64_t);
uint64_t FUN_14014d930(uint64_t, uint64_t);

extern unsigned char DAT_1436ced70[];
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_142c4bb83[];

uint64_t FUN_1401696f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142936c62(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ced70), 0);
    if (!(callResult1 != 0)) {
        const uint64_t callResult2 = FUN_14014d930(arg1, arg2);
        return (callResult2 != 0) ? callResult2 : reinterpret_cast<uintptr_t>(DAT_142c4bb83);
    }
    return FUN_141b41fe0(callResult1 + 0x10);
}
}   // namespace f4m_1401696f0

// @f4 0x140169770
namespace f4m_140169770 {
class TESTexture;

// src: CommonLibF4 TESTexture::GetDefaultPath and the TESTexture vtable.
const char* GetTextureDefaultPath(const TESTexture*)
{
    return "Textures\\";
}
}   // namespace f4m_140169770

// @f4 0x140169780
namespace f4m_140169780 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140169780(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140169780

// @f4 0x140169790
namespace f4m_140169790 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140169790(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140169790

// @f4 0x140169810
namespace f4m_140169810 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140169810(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140169810

// @f4 0x1401698a0
namespace f4m_1401698a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401698a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401698a0

// @f4 0x1401698f0
namespace f4m_1401698f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401698f0(ManagedObject* const& object)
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
}   // namespace f4m_1401698f0

// @f4 0x140169970
namespace f4m_140169970 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140169970(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140169970

// @f4 0x140169990
namespace f4m_140169990 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140169990(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140169990

// @f4 0x1401699c0
namespace f4m_1401699c0 {
extern const void* const DAT_142c5a418[];
void FUN_141b41e60(void* subobject);
extern const void* const DAT_142c4bf38[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI TESTexture; REASONED destroys the object and conditionally releases its storage.
void* DeleteTESTexture(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c5a418;
    FUN_141b41e60(static_cast<unsigned char*>(object) + 8);
    *static_cast<const void* const**>(object) = DAT_142c4bf38;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401699c0

// @f4 0x140169a30
namespace f4m_140169a30 {
extern void* DAT_142c5a4a8[];

void** FUN_140169a30(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_142c5a4a8;
	return apThis;
}
}   // namespace f4m_140169a30

// @f4 0x140169a50
namespace f4m_140169a50 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140169a50(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140169a50

// @f4 0x140169a70
namespace f4m_140169a70 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt8To0(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace f4m_140169a70

// @f4 0x140169a80
namespace f4m_140169a80 {
// Does nothing (an empty override or callback).
void FUN_140169a80()
{
}
}   // namespace f4m_140169a80

// @f4 0x140169a90
namespace f4m_140169a90 {
// Copies the value of another value component and marks the owning form's value as changed.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: CommonLibF4 TESForms.h (CHANGE_TYPE)
enum CHANGE_TYPE
{
    kBaseObjectValue = 1u << 1
};

class TESFile;
template <class Key, class Value> class BSTHashMap;

// src: RTTI (TESForm); slots 07-0D after CommonLibF4 TESForms.h
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
};

// src: RTTI (TESValueForm), value after CommonLibF4 FormComponents.h
class TESValueForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    int32_t value;   // 08
};

void TESValueForm::CopyComponent(BaseFormComponent* copy)
{
    TESValueForm* other = dynamic_cast<TESValueForm*>(copy);
    if (other)
    {
        value = other->value;
        TESForm* form = dynamic_cast<TESForm*>(this);
        if (form)
            form->AddChange(kBaseObjectValue);
    }
}
}   // namespace f4m_140169a90

// @f4 0x140169b10
namespace f4m_140169b10 {
class Actor;

// src: PC_PDB_2019 (TBO_InstanceData: the per-instance data of an object, a weapon's or armor's)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual int GetValue() const;   // slot 14 (+0x70): name assumed (-1 = none)
};

// src: PC_PDB_2019 (TESValueForm: the gold value component)
class TESValueForm : public BaseFormComponent
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData);

    int iValue;   // 0x8
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem : public TESForm
{
public:
    float GetCost(Actor* apCaster) const;
};

// src: PC_PDB_2019 (TESObjectARMO: its data's value at 0x298)
class TESObjectARMO : public TESForm
{
public:
    char cData[0x298 - sizeof(TESForm)];
    int iValue;   // 0x298: data.value
};

// src: PC_PDB_2019 (TESObjectWEAP: its data's value at 0x2a4)
class TESObjectWEAP : public TESForm
{
public:
    char cData[0x2a4 - sizeof(TESForm)];
    int iValue;   // 0x2a4: weaponData.value
};

// src: PC_PDB_2019 (BGSConstructibleObject: its required items at 0x50)
class BGSConstructibleObject : public TESForm
{
public:
    // A required item: the component form and how many.
    struct RequiredItem
    {
        TESForm* pForm;
        unsigned int uiCount;
    };

    // The required items (BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>).
    struct RequiredItemArray
    {
        class const_iterator
        {
        public:
            explicit const_iterator(const RequiredItem* apCurrent) : pCurrent(apCurrent) {}
            bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
            const_iterator& operator++() { ++pCurrent; return *this; }
            const RequiredItem* operator->() const { return pCurrent; }

            const RequiredItem* pCurrent;
        };

        const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
        const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

        RequiredItem* pData;       // 0x0
        unsigned int uiCapacity;   // 0x8
        unsigned int uiPad;
        unsigned int uiSize;       // 0x10
    };

    char cData[0x50 - sizeof(TESForm)];
    RequiredItemArray* pRequiredItems;   // 0x50
};

enum
{
    FORM_TYPE_ARMO = 0x1d,
    FORM_TYPE_WEAP = 0x2b,
    FORM_TYPE_COBJ = 0x8f
};

// The gold value of a form: its instance data's value if it has one, else by the form's type (an armor's or weapon's
// value, a constructible object's components' summed value, a magic item's cost, a value component's value); -1 if none.
// src: PC_PDB_2019 0x140169b10
int TESValueForm::GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData)
{
    int iValue = apData ? apData->GetValue() : -1;
    if (iValue == -1 && apForm)
    {
        switch (apForm->cFormType)
        {
        case FORM_TYPE_ARMO:
            iValue = static_cast<const TESObjectARMO*>(apForm)->iValue;
            break;
        case FORM_TYPE_WEAP:
            iValue = static_cast<const TESObjectWEAP*>(apForm)->iValue;
            break;
        case FORM_TYPE_COBJ:
            {
                const BGSConstructibleObject::RequiredItemArray* pItems = static_cast<const BGSConstructibleObject*>(apForm)->pRequiredItems;
                iValue = 0;
                if (pItems)
                {
                    BGSConstructibleObject::RequiredItemArray::const_iterator it = pItems->begin();
                    const BGSConstructibleObject::RequiredItemArray::const_iterator itEnd = pItems->end();
                    for (; it != itEnd; ++it)
                    {
                        const unsigned int uiCount = it->uiCount;
                        iValue += GetFormValue(it->pForm, 0) * uiCount;
                    }
                }
            }
            break;
        default:
            if (apForm->IsMagicItem())
                iValue = static_cast<int>(static_cast<const MagicItem*>(apForm)->GetCost(0));
            else
            {
                const TESValueForm* pValueForm = dynamic_cast<const TESValueForm*>(apForm);
                if (pValueForm)
                    iValue = pValueForm->iValue;
            }
            break;
        }
    }
    return iValue;
}
}   // namespace f4m_140169b10

// @f4 0x140169c70
namespace f4m_140169c70 {
// Stand-in for the form base: the value dword sits right behind the table pointer, and the
// virtual used at the end is the fourteenth slot.
class TESForm
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068(int32_t arg);

    uint32_t unk08;
};

class TESValueForm : public TESForm
{
public:
    virtual void UnkOwn();
};

void* FUN_142936c62(void* object, int32_t vfDelta, const void* sourceType, const void* targetType, int32_t isReference);

// Records the value and, when the object really is a form, asks it to refresh in mode 2.
void FUN_140169c70(TESValueForm* self, int32_t value)
{
    self->unk08 = value;
    TESForm* form = (TESForm*)FUN_142936c62(self, 0, &typeid(TESValueForm), &typeid(TESForm), 0);
    if (form)
        form->Unk068(2);
}
}   // namespace f4m_140169c70

// @f4 0x140169cc0
namespace f4m_140169cc0 {
uint64_t FUN_140d0a110(uint64_t, uint32_t);

void FUN_140169cc0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1b);
    if (!((static_cast<uint8_t>((value61 >> 1)) & 1) == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
        const uint32_t value311 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
        if (!((value311 + 4) <= value371)) {
            FUN_140d0a110(arg2, (value311 + 4));
        }
        const uint32_t value521 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value521) + value551) = value231;
        *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value311 + 4);
    }
}
}   // namespace f4m_140169cc0

// @f4 0x140169d20
namespace f4m_140169d20 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);

void FUN_140169d20(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    if ((static_cast<uint8_t>((value1 >> 1)) & 1) == 0) {
        return;
    }
    FUN_140d06e20(arg2, arg1 + 0x8, 4, 4);
    return;
}
}   // namespace f4m_140169d20

// @f4 0x140169d50
namespace f4m_140169d50 {
void* FUN_140169d50(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140169d50

// @f4 0x140169d60
namespace f4m_140169d60 {
extern "C" uint32_t FUN_140169b10(void* self, uint32_t arg);

extern "C" uint32_t FUN_140169d60(uint32_t** self, void* arg, uint32_t count)
{
    uint32_t* counter = *self;
    uint32_t value = FUN_140169b10(arg, 0);
    counter[0] += value * count;
    return 1;
}
}   // namespace f4m_140169d60

// @f4 0x140169db0
namespace f4m_140169db0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140169db0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140169db0

// @f4 0x140169e30
namespace f4m_140169e30 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140169e30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140169e30

// @f4 0x140169ec0
namespace f4m_140169ec0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140169ec0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140169ec0

// @f4 0x140169ee0
namespace f4m_140169ee0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140169ee0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140169ee0

// @f4 0x140169f10
namespace f4m_140169f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140169f10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140169f10

// @f4 0x140169f60
namespace f4m_140169f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140169f60(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140169f60

// @f4 0x140169fc0
namespace f4m_140169fc0 {
// addr: 0x140169fc0
// src: reasoned

struct Entry_140169fc0 {
    void* object;
    int32_t count;
    int32_t pad;
};

struct Entries_140169fc0 : BSTArrayHeapAllocator, BSTArrayBase {
    Entry_140169fc0* Begin() {
        Entry_140169fc0* p = 0;
        if (size)
            p = static_cast<Entry_140169fc0*>(data);
        return p;
    }
    Entry_140169fc0* End() {
        Entry_140169fc0* p = 0;
        if (size)
            p = static_cast<Entry_140169fc0*>(data) + size;
        return p;
    }
};

struct Sum_140169fc0 {
    int32_t* total;
    void FUN_140169fc0(Entries_140169fc0* entries);
};

int32_t FUN_140169b10(void* object, uint32_t flags);

void Sum_140169fc0::FUN_140169fc0(Entries_140169fc0* entries)
{
    if (!entries)
        return;
    Entry_140169fc0* it = entries->Begin();
    Entry_140169fc0* end = entries->End();
    for (; it != end; ++it) {
        int32_t count = it->count;
        auto t1 = it->object;
        int32_t* sum = total;
        uint32_t value = FUN_140169b10(t1, 0);
        *sum += value * count;
    }
}
}   // namespace f4m_140169fc0
