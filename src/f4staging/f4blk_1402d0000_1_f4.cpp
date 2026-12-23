// src/f4staging/f4blk_1402d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1402d1610
namespace f4m_1402d1610 {
namespace BSStreamer {
class ScrapAllocator {
public:
    explicit ScrapAllocator(unsigned int length) : size(length) { Allocate(); }
    ~ScrapAllocator() { Free(); }
    unsigned char* GetBuffer() const { return buffer; }
    unsigned int GetSize() const { return size; }

protected:
    void Allocate();
    void Free();

private:
    unsigned char* buffer;
    unsigned int size;
};

template <class Allocator> class BaseT : public Allocator {
public:
    explicit BaseT(unsigned int length) : Allocator(length), cursor(this->GetBuffer()) {}
    void SetVersion(unsigned short streamVersion) { version = streamVersion; }

    const BaseT& operator>>(unsigned int& value) const {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        bytes[0] = *cursor++;
        bytes[1] = *cursor++;
        bytes[2] = *cursor++;
        bytes[3] = *cursor++;
        return *this;
    }

private:
    mutable unsigned char* cursor;
    unsigned short version;
};
}

struct OLD_Data {
    unsigned int firstValue;
    uint64_t secondValue;
};

class TESFile {
    char fileState[0x2b0];
    unsigned short formVersion;
    char chunkHeader[6];
    unsigned int chunkSize;

public:
    bool GetChunkData(void* data, unsigned int size);
    template <class T> bool GetChunkDataStructStream(T& output);
};

// src: PC_PDB_2019 0x1402d1610
template <> bool TESFile::GetChunkDataStructStream<OLD_Data>(OLD_Data& output) {
    BSStreamer::BaseT<BSStreamer::ScrapAllocator> stream(chunkSize);
    stream.SetVersion(formVersion);
    const bool read = GetChunkData(stream.GetBuffer(), stream.GetSize());
    if (read) {
        unsigned int first = 0;
        unsigned int second = 0;
        stream >> first >> second;
        output.firstValue = first;
        output.secondValue = second;
    }
    return read;
}
}   // namespace f4m_1402d1610

// @f4 0x1402d17e0
namespace f4m_1402d17e0 {
// The constructor of ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 12 (0xc); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSDamageType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1402d17e0 {
public:
    IFormFactory_1402d17e0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1402d17e0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1402d17e0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1402d17e0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1402d17e0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1402d17e0

// @f4 0x1402d1870
namespace f4m_1402d1870 {
// The destructor of ConcreteFormFactory<BGSDamageType, 12>: clears the factory slot of form type 12 (0xc), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1402d1870 {
public:
    virtual ~FormFactoryBase_1402d1870() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSDamageType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1402d1870 {
public:
    void FUN_1402d1870();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1402d1870()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSDamageType, 12>::FUN_1402d1870();
}   // namespace f4m_1402d1870

// @f4 0x1402d1b70
namespace f4m_1402d1b70 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    // The forms by editor ID.  src: PC_PDB_2019 (class name)
    class AllFormsByEditorID;
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};
// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& other);
    const char* data;
};
// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    uint32_t threadID;
    volatile int lockValue;
};
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    PointerArray() { FUN_141b10fd0(static_cast<BSTArrayHeapAllocator*>(this)); FUN_141b10d00(static_cast<BSTArrayBase*>(this)); }
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

class TESForm::AllFormsByEditorID {
public:
    // src: PC_PDB_2019 (bound name)
    bool SetAt(const char* editorID, TESForm* form);
};
// The editor ID map and its lock.  src: reasoned
extern TESForm::AllFormsByEditorID* DAT_1458d36d0;
extern BSReadWriteLock DAT_1458d4138;

// A named slot for a default form (a sound, a keyword, a race...).  src: PC_PDB_2019 (class name and layout)
class BGSDefaultObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDefaultObject(const char* apEditorID, uint8_t aeType, const char* apDescription);
    virtual ~BGSDefaultObject();

    TESForm* pForm;                // +20
    uint8_t eType;                 // +28
    BSFixedString cFormEditorID;   // +30
};
// Every default object.  src: reasoned
extern PointerArray<BGSDefaultObject*>* DAT_1458e2e78;

// Builds a default object with its name, adds it to the list of default objects and to the editor ID map.
// src: PC_PDB_2019 0x1402d1b70
BGSDefaultObject::BGSDefaultObject(const char* apEditorID, uint8_t aeType, const char* apDescription)
    : pForm(0), eType(aeType)
{
    MemoryContextScope scope(0x62);
    cFormEditorID = BSFixedString(apEditorID);
    formType = 0x6f;
    if (!DAT_1458e2e78)
        DAT_1458e2e78 = new PointerArray<BGSDefaultObject*>;
    DAT_1458e2e78->Add(this);
    DAT_1458d4138.LockForWrite();
    DAT_1458d36d0->SetAt(apEditorID, this);
    DAT_1458d4138.UnlockWrite();
}
}   // namespace f4m_1402d1b70

// @f4 0x1402d1cf0
namespace f4m_1402d1cf0 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};
class TESForm {
public:
    virtual ~TESForm();
    void* SourceFiles;
    unsigned int iFormFlags,iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BGSDefaultObject;
struct DefaultObjectList : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Remove(BGSDefaultObject* object) {
        const unsigned int& count=size;
        unsigned int found=~0u;
        for (unsigned int i=0; i<count && found==~0u; ++i) {
            if (static_cast<BGSDefaultObject**>(data)[i]==object) found=i;
        }
        if(found!=~0u) {
            if(count==1) {
                if(data) size=0;
            } else {
                MoveItems(data,found,found+1,count-found-1,sizeof(void*));
                --size;
            }
        }
    }
};
extern DefaultObjectList* DAT_1458e2e78;
class BGSDefaultObject : public TESForm {
public:
    virtual ~BGSDefaultObject();
    TESForm* pForm;
    unsigned char eType;
    BSFixedString cFormEditorID;
};
// src: PC_PDB_2019 0x1402d1cf0
BGSDefaultObject::~BGSDefaultObject() {
    if(DAT_1458e2e78) DAT_1458e2e78->Remove(this);
}


}   // namespace f4m_1402d1cf0

// @f4 0x1402d1db0
namespace f4m_1402d1db0 {
// src: PC_PDB_2019 0x1402d1db0
class TESFile{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;unsigned m_actualChunkSize;};
unsigned int FUN_1401312a0(TESFile*);int FUN_1401316e0(TESFile*);bool FUN_140131730(TESFile*);bool FUN_1401317f0(TESFile*,void*,unsigned);
class TESForm{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void slot32();virtual void slot33();virtual void slot34();virtual void slot35();virtual void slot36();virtual void slot37();virtual void slot38();virtual void slot39();virtual void slot40();virtual void slot41();virtual void slot42();virtual void ReadBounds(TESFile*);virtual void slot44();virtual void ReadPattern(TESFile*);virtual void slot46();virtual void slot47();virtual void slot48();virtual void slot49();virtual void slot50();virtual void slot51();virtual void slot52();virtual void slot53();virtual void slot54();virtual void slot55();virtual void slot56();virtual void slot57();virtual void slot58();virtual void SetEditorID(const char*);virtual void slot60();virtual void slot61();virtual void slot62();virtual void slot63();virtual void slot64();virtual void slot65();virtual void slot66();virtual void slot67();virtual void*GetObjectTemplate();void*f8;void*f10;void*f18;};
void FUN_140154520(TESForm*,TESFile*);void FUN_140153d70(TESForm*,bool);void FUN_140154230(TESForm*,TESFile*);void FUN_1401544d0(TESForm*,TESFile*);void FUN_140051400(void*,TESFile*);
extern __declspec(thread) int DAT_146a8c9c0;class AllocationContext{public:int previous;AllocationContext():previous(DAT_146a8c9c0){DAT_146a8c9c0=98;}~AllocationContext(){DAT_146a8c9c0=previous;}};
class MemoryManager{public:class AutoScrapBuffer{public:void*data;AutoScrapBuffer(size_t,size_t);~AutoScrapBuffer();};};
class BSFixedString{public:const char*data;BSFixedString(const char*);~BSFixedString();BSFixedString&operator=(const BSFixedString&);};
bool FUN_140131a50(TESFile*,char*);
class BGSDefaultObject:public TESForm{public:TESForm*pForm;unsigned char eType;BSFixedString cFormEditorID;virtual bool Load(TESFile*);};
bool BGSDefaultObject::Load(TESFile*apFile){if(apFile){FUN_140154520(this,apFile);int chunk=FUN_1401316e0(apFile);while(chunk){switch(chunk){
case 0x44494445:{AllocationContext context;MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize,8);char*name=(char*)buffer.data;FUN_1401317f0(apFile,name,apFile->m_actualChunkSize);SetEditorID(name);break;}
case 0x44414d56:FUN_140154230(this,apFile);break;
case 0x444e424f:ReadBounds(apFile);break;
case 0x41544144:{unsigned uitempID=0;FUN_1401317f0(apFile,&uitempID,4);pForm=(TESForm*)(size_t)uitempID;break;}
case 0x4e525450:ReadPattern(apFile);break;
case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void*objectTemplate=GetObjectTemplate();if(objectTemplate)FUN_140051400(objectTemplate,apFile);break;}
case 0x50435453:FUN_1401544d0(this,apFile);break;

}if(!FUN_140131730(apFile))break;chunk=FUN_1401316e0(apFile);}}return true;}
}   // namespace f4m_1402d1db0
