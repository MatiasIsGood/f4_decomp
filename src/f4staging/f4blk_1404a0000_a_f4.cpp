// src/f4staging/f4blk_1404a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1404aa0c0
namespace f4m_1404aa0c0 {
// src: PC_PDB_2019 0x1404aa0c0
class TESFile{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;unsigned m_actualChunkSize;};
unsigned int FUN_1401312a0(TESFile*);int FUN_1401316e0(TESFile*);bool FUN_140131730(TESFile*);bool FUN_1401317f0(TESFile*,void*,unsigned);
class TESForm{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void slot32();virtual void slot33();virtual void slot34();virtual void slot35();virtual void slot36();virtual void slot37();virtual void slot38();virtual void slot39();virtual void slot40();virtual void slot41();virtual void slot42();virtual void ReadBounds(TESFile*);virtual void slot44();virtual void ReadPattern(TESFile*);virtual void slot46();virtual void slot47();virtual void slot48();virtual void slot49();virtual void slot50();virtual void slot51();virtual void slot52();virtual void slot53();virtual void slot54();virtual void slot55();virtual void slot56();virtual void slot57();virtual void slot58();virtual void SetEditorID(const char*);virtual void slot60();virtual void slot61();virtual void slot62();virtual void slot63();virtual void slot64();virtual void slot65();virtual void slot66();virtual void slot67();virtual void*GetObjectTemplate();void*f8;void*f10;void*f18;};
void FUN_140154520(TESForm*,TESFile*);void FUN_140153d70(TESForm*,bool);void FUN_140154230(TESForm*,TESFile*);void FUN_1401544d0(TESForm*,TESFile*);void FUN_140051400(void*,TESFile*);
extern __declspec(thread) int DAT_146a8c9c0;class AllocationContext{public:int previous;AllocationContext():previous(DAT_146a8c9c0){DAT_146a8c9c0=98;}~AllocationContext(){DAT_146a8c9c0=previous;}};
class MemoryManager{public:class AutoScrapBuffer{public:void*data;AutoScrapBuffer(size_t,size_t);~AutoScrapBuffer();};};
class BSFixedString{public:const char*data;BSFixedString(const char*);~BSFixedString();BSFixedString&operator=(const BSFixedString&);};
bool FUN_140131a50(TESFile*,char*);
class BGSFootstep:public TESForm{public:BSFixedString TagString;void*pImpactSet;virtual bool Load(TESFile*);};
bool BGSFootstep::Load(TESFile*apFile){unsigned uitempInt=0;if(FUN_1401312a0(apFile)==0x72){FUN_140154520(this,apFile);int chunk=FUN_1401316e0(apFile);while(chunk){switch(chunk){
case 0x44494445:{AllocationContext context;MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize,8);char*name=(char*)buffer.data;FUN_1401317f0(apFile,name,apFile->m_actualChunkSize);SetEditorID(name);break;}
case 0x44414d56:FUN_140154230(this,apFile);break;
case 0x444e424f:ReadBounds(apFile);break;
case 0x41544144:if(FUN_1401317f0(apFile,&uitempInt,4))pImpactSet=(void*)(size_t)uitempInt;break;
case 0x4e525450:ReadPattern(apFile);break;
case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void*objectTemplate=GetObjectTemplate();if(objectTemplate)FUN_140051400(objectTemplate,apFile);break;}
case 0x50435453:FUN_1401544d0(this,apFile);break;
case 0x4d414e41:{MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize,8);char*buf=(char*)buffer.data;if(FUN_140131a50(apFile,buf))TagString=BSFixedString(buf);break;}
}if(!FUN_140131730(apFile))break;chunk=FUN_1401316e0(apFile);}}return true;}
}   // namespace f4m_1404aa0c0

// @f4 0x1404aa3d0
namespace f4m_1404aa3d0 {
// The constructor of ConcreteObjectFormFactory<BGSFootstep, 114, 73, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 114 (0x72); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSFootstep;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1404aa3d0 {
public:
    IFormFactory_1404aa3d0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1404aa3d0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1404aa3d0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1404aa3d0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1404aa3d0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSFootstep, 114, 73, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1404aa3d0

// @f4 0x1404aa440
namespace f4m_1404aa440 {
// The destructor of ConcreteFormFactory<BGSFootstep, 114>: clears the factory slot of form type 114 (0x72), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1404aa440 {
public:
    virtual ~FormFactoryBase_1404aa440() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSFootstep;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1404aa440 {
public:
    void FUN_1404aa440();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1404aa440()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSFootstep, 114>::FUN_1404aa440();
}   // namespace f4m_1404aa440

// @f4 0x1404aa850
namespace f4m_1404aa850 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1404aa850ContextScope {
    explicit Unknown1404aa850ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1404aa850ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_OBND = 0x444e424f,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414d56,
    CHUNK_OBTE = 0x4554424f,
    CHUNK_OBTL = 0x544c424f,
    CHUNK_OBML = 0x4c4d424f,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4e525450,
    CHUNK_DATA = 0x41544144,
    CHUNK_XCNT = 0x544e4358
};

// A form type.  src: PC_PDB_2019 (ENUM_FORM_ID); the footstep set value is read from the code.
enum ENUM_FORM_ID {
    Unknown1404aa850FootstepSetFormType = 0x73
};

// A record header of a plugin file.  src: PC_PDB_2019 (FORM, 24 bytes)
struct Unknown1404aa850Form {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint32_t formVersion;
};

// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown1404aa850FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile methods)
class TESFile {
public:
    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown1404aa850FileMap ThreadSafeFileMap;
    void* spPageCache;
    void* m_pLockedFile;
    void* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    void* m_pCurrCell;
    uint32_t m_currRefOffset;
    Unknown1404aa850Form m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

namespace BGSMod {
namespace Template {
// src: f4decomp_symbols.json (BGSMod::Template::Items::Load)
class Items {
public:
    void Load(TESFile* apFile);
};
}
}

// A form read from a plugin.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (methods)
class TESForm {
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
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158(TESFile* apFile);
    virtual void Unk160();
    virtual void Unk168(TESFile* apFile);
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8(const char* apEditorID);
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual BGSMod::Template::Items* Unk220();

    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);
    void LoadVMData(TESFile* apFile) const;
    void LoadSoundTagComponent(TESFile* apFile);

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1404aa850Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, const Unknown1404aa850Functor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

class BGSFootstep;

// A BSTArray<BGSFootstep*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown1404aa850FootstepArray {
    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void SetAllocSize(uint32_t newSize)
    {
        Unknown1404aa850Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, newSize, sizeof(BGSFootstep*));
        functor.vtable = DAT_142c496c8;
    }

    void Add(BGSFootstep* const& item)
    {
        Unknown1404aa850Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSFootstep*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            BGSFootstep** slot = static_cast<BGSFootstep**>(allocator.data) + index;
            if (slot) {
                new (slot) BGSFootstep*(item);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A set of footstep forms, one list per step type.  src: PC_PDB_2019 BGSFootstepSet
class BGSFootstepSet : public TESForm {
public:
    bool Load(TESFile* apFile);

    Unknown1404aa850FootstepArray EntriesA[5];
};

// Reads the footstep set: the common form chunks, the step counts and the footstep form IDs.
// src: PC_PDB_2019 0x1404aa850
bool BGSFootstepSet::Load(TESFile* apFile)
{
    uint32_t uistepCountsA[5] = {0};
    if (apFile && apFile->GetTESForm() == Unknown1404aa850FootstepSetFormType) {
        LoadForm(apFile);
        for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
            switch (eChunk) {
            case CHUNK_EDID: {
                Unknown1404aa850ContextScope scope(0x62);
                MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
                char* pEditorID = static_cast<char*>(buffer.pPtr);
                apFile->GetChunkData(pEditorID, apFile->m_actualChunkSize);
                Unk1d8(pEditorID);
                break;
            }
            case CHUNK_VMAD:
                LoadVMData(apFile);
                break;
            case CHUNK_OBND:
                Unk158(apFile);
                break;
            case CHUNK_OBTE:
            case CHUNK_OBTL:
            case CHUNK_OBML: {
                BGSMod::Template::Items* pItems = Unk220();
                if (pItems) {
                    pItems->Load(apFile);
                }
                break;
            }
            case CHUNK_STCP:
                LoadSoundTagComponent(apFile);
                break;
            case CHUNK_PTRN:
                Unk168(apFile);
                break;
            case CHUNK_XCNT:
                if (apFile->m_actualChunkSize == sizeof(uistepCountsA)) {
                    apFile->GetChunkData(uistepCountsA, sizeof(uistepCountsA));
                }
                break;
            case CHUNK_DATA: {
                uint32_t uiSize = apFile->m_actualChunkSize;
                if (uiSize) {
                    uint32_t uiCount = uiSize / sizeof(uint32_t);
                    MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
                    uint32_t* buf = static_cast<uint32_t*>(buffer.pPtr);
                    apFile->GetChunkData(buf, uiCount * sizeof(uint32_t));
                    for (uint32_t i = 0; i < 5; ++i) {
                        EntriesA[i].Clear();
                        EntriesA[i].SetAllocSize(uistepCountsA[i]);
                        for (uint32_t j = 0; j < uistepCountsA[i]; ++j) {
                            BGSFootstep* pStep = reinterpret_cast<BGSFootstep*>(static_cast<uintptr_t>(buf[--uiCount]));
                            if (pStep) {
                                EntriesA[i].Add(pStep);
                            }
                        }
                    }
                }
                break;
            }
            }
            if (!apFile->NextChunk()) {
                break;
            }
        }
    }
    return true;
}
}   // namespace f4m_1404aa850
