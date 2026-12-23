// src/f4staging/f4blk_1407f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1407f1a30
namespace f4m_1407f1a30 {
// The constructor of ConcreteObjectFormFactory<BGSStoryManagerEventNode, 118, 93, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 118 (0x76); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSStoryManagerEventNode;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1407f1a30 {
public:
    IFormFactory_1407f1a30(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1407f1a30();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1407f1a30* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1407f1a30 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1407f1a30(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<BGSStoryManagerEventNode, 118, 93, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1407f1a30

// @f4 0x1407f1a70
namespace f4m_1407f1a70 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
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

// A list of conditions.  src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    TESCondition();
    ~TESCondition();
    void* head;
};
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct NodeArray {
    NodeArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A node of the story manager's tree.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSStoryManagerTreeForm : public TESForm {
public:
    BGSStoryManagerTreeForm() : lastVisitorID(0) {}
    virtual ~BGSStoryManagerTreeForm();
    uint32_t lastVisitorID;   // +20
};
// A branch, quest or event node.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerNodeBase() { InitializeData(); }
    virtual ~BGSStoryManagerNodeBase();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    BGSStoryManagerNodeBase* parent;       // +28
    BGSStoryManagerNodeBase* prevSibling;  // +30
    uint32_t maxQuests;                    // +38
    uint32_t flags;                        // +3C
    TESCondition conditions;               // +40
};
// A branch node: a list of child nodes.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
public:
    virtual ~BGSStoryManagerBranchNode();
    NodeArray children;   // +48
};
class BGSRegisteredStoryEvent;
// An event node: the root of the nodes one kind of story event runs.  src: PC_PDB_2019 (class name and layout)
class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryManagerEventNode();
    virtual ~BGSStoryManagerEventNode();

    const BGSRegisteredStoryEvent* pEvent;   // +60
};

// Builds an empty event node.
// src: PC_PDB_2019 0x1407f1a70
BGSStoryManagerEventNode::BGSStoryManagerEventNode()
{
    formType = 0x76;
    InitializeData();
    pEvent = 0;
}
}   // namespace f4m_1407f1a70

// @f4 0x1407f1b20
namespace f4m_1407f1b20 {
// The destructor of ConcreteFormFactory<BGSStoryManagerEventNode, 118>: clears the factory slot of form type 118 (0x76), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_1407f1b20 {
public:
    virtual ~FormFactoryBase_1407f1b20() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSStoryManagerEventNode;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_1407f1b20 {
public:
    void FUN_1407f1b20();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_1407f1b20()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSStoryManagerEventNode, 118>::FUN_1407f1b20();
}   // namespace f4m_1407f1b20

// @f4 0x1407f1e10
namespace f4m_1407f1e10 {
class TESFile {
public:
    bool NextChunk();
    char header[0x2b8];
    unsigned chunkSize;
};

struct ChunkedForm {
    void** vtable;
    char baseData[0x20];
    uint64_t pnam;
    uint64_t snam;
    unsigned xnam;
    unsigned dnam;
    void* conditions;

    void LoadBounds(TESFile* file)
    {
        typedef void (*Fn)(ChunkedForm*, TESFile*);
        reinterpret_cast<Fn>(vtable[43])(this, file);
    }

    void SetEditorID(const char* id)
    {
        typedef void (*Fn)(ChunkedForm*, const char*);
        reinterpret_cast<Fn>(vtable[59])(this, id);
    }

    void LoadPattern(TESFile* file)
    {
        typedef void (*Fn)(ChunkedForm*, TESFile*);
        reinterpret_cast<Fn>(vtable[45])(this, file);
    }

    void* FindTemplate()
    {
        typedef void* (*Fn)(ChunkedForm*);
        return reinterpret_cast<Fn>(vtable[68])(this);
    }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern "C" void FUN_140154520(ChunkedForm*, TESFile*);
extern "C" int FUN_1401316e0(TESFile*);
extern "C" void FUN_1401317f0(TESFile*, void*, unsigned);
extern "C" void FUN_140154230(ChunkedForm*, TESFile*);
extern "C" void FUN_1401544d0(ChunkedForm*, TESFile*);
extern "C" void FUN_14072ab20(void*, TESFile*);
extern "C" void FUN_140051400(void*, TESFile*);
extern "C" void FUN_141b0ecc0(char**, unsigned, unsigned);
extern "C" void FUN_141b0ed40(char**);

struct EditorIDBuffer {
    char* data;

    explicit EditorIDBuffer(unsigned count) throw()
    {
        FUN_141b0ecc0(&data, count, 8);
    }

    ~EditorIDBuffer() throw()
    {
        FUN_141b0ed40(&data);
    }
};

struct ScopedMemoryCategory {
    unsigned previous;

    explicit ScopedMemoryCategory(unsigned value) throw() : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = value;
    }

    ~ScopedMemoryCategory() throw()
    {
        DAT_146a8c9c0 = previous;
    }
};

// src: The subrecord tags and TESFile operations identify the form chunk loader.
bool LoadFormChunks(ChunkedForm* form, TESFile* file)
{
    FUN_140154520(form, file);
    int tag = FUN_1401316e0(file);
    if (tag != 0) {
        do {
            switch (tag) {
            case 'DNBO':
                form->LoadBounds(file);
                break;
            case 'DIDE': {
                ScopedMemoryCategory scope(0x62);
                EditorIDBuffer buffer(file->chunkSize);
                const char* const value = buffer.data;
                FUN_1401317f0(file, buffer.data, file->chunkSize);
                form->SetEditorID(value);
                break;
            }
            case 'DAMV':
                FUN_140154230(form, file);
                break;
            case 'CTIC':
                FUN_14072ab20(&form->conditions, file);
                break;
            case 'MAND':
                FUN_1401317f0(file, &form->dnam, sizeof(form->dnam));
                break;
            case 'MANP': {
                unsigned id = 0;
                FUN_1401317f0(file, &id, sizeof(id));
                form->pnam = id;
                break;
            }
            case 'MANS': {
                unsigned id = 0;
                FUN_1401317f0(file, &id, sizeof(id));
                form->snam = id;
                break;
            }
            case 'MANX':
                FUN_1401317f0(file, &form->xnam, sizeof(form->xnam));
                break;
            case 'LMBO':
            case 'ETBO':
            case 'TLBO': {
                void* objectTemplate = form->FindTemplate();
                if (objectTemplate != nullptr)
                    FUN_140051400(objectTemplate, file);
                break;
            }
            case 'PCTS':
                FUN_1401544d0(form, file);
                break;
            case 'NRTP':
                form->LoadPattern(file);
                break;
            case 'MANH':
            case 'MANE':
            case 'MANM':
            case 'MANQ':
                return true;
            }
        } while (file->NextChunk() && (tag = FUN_1401316e0(file)) != 0);
        return true;
    }
    return true;
}
}   // namespace f4m_1407f1e10
