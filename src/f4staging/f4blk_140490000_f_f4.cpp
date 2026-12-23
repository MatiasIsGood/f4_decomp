// src/f4staging/f4blk_140490000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"

// @f4 0x14049f030
namespace f4m_14049f030 {
// The destructor of ConcreteFormFactory<BGSAcousticSpace, 19>: clears the factory slot of form type 19 (0x13), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_14049f030 {
public:
    virtual ~FormFactoryBase_14049f030() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class BGSAcousticSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_14049f030 {
public:
    void FUN_14049f030();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_14049f030()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSAcousticSpace, 19>::FUN_14049f030();
}   // namespace f4m_14049f030

// @f4 0x14049f370
namespace f4m_14049f370 {
class BGSCameraPath;
class BGSCameraPathManager;
class NiFormArray;
class TESForm;
extern void FUN_14049f4f0(BGSCameraPath *self);
extern unsigned int FUN_1401e21a0(NiFormArray const *self, class TESForm * apForm);
extern void FUN_1404a08f0(BGSCameraPath *self, unsigned int aiIndex);
extern class NiFormArray * FUN_1404a21e0(BGSCameraPathManager *self);
extern class TESForm * FUN_1401e21e0(NiFormArray const *self, unsigned int aiIndex);
extern class TESForm * FUN_1404a1b70(void *self, unsigned int uiIndex);
extern void FUN_1401e2210(void *self);
class TESForm {
public:
    virtual ~TESForm();
    char formFields[24];
};
class NiFormArray {
public:
    virtual ~NiFormArray();
    char storage[12];
    unsigned size;
};
class TESCondition {
public:
    void* head;
    ~TESCondition();
};
class BGSCameraShot;
class TESDataHandler {
public:
    char formState[0x100d];
    bool isLoading;
};
extern TESDataHandler* DAT_1458cf080;
extern BGSCameraPathManager* DAT_1459d9850;
extern void FUN_1404a11d0(BSSimpleList<BGSCameraShot*>* self);
class BGSCameraPath : public TESForm {
public:
    virtual ~BGSCameraPath();
    TESCondition Conditions;
    BSSimpleList<BGSCameraShot*> ShotList;
    unsigned data;
    NiFormArray* pChildPaths;
    BGSCameraPath* pParentPath;
    BGSCameraPath* pPrevPath;
};

// src: PC_PDB_2019 0x14049f370
BGSCameraPath::~BGSCameraPath()
{
    FUN_14049f4f0(this);
    if (!DAT_1458cf080->isLoading) {
        BGSCameraPath* parent = pParentPath;
        if (parent) {
            if (parent->pChildPaths)
                FUN_1404a08f0(parent, FUN_1401e21a0(parent->pChildPaths, this));
        } else {
            NiFormArray* roots = FUN_1404a21e0(DAT_1459d9850);
            if (roots) {
                unsigned index = FUN_1401e21a0(roots, this);
                if (index != unsigned(-1)) {
                    BGSCameraPath* next = static_cast<BGSCameraPath*>(FUN_1401e21e0(roots, index + 1));
                    if (next)
                        next->pPrevPath = pPrevPath;
                    FUN_1404a1b70(roots, index);
                    FUN_1401e2210(roots);
                }
            }
        }
    }
    if (pChildPaths) {
        unsigned count = pChildPaths->size;
        if (count) {
            for (unsigned i = 0; i < count; ++i) {
                BGSCameraPath* child = pChildPaths ?
                    dynamic_cast<BGSCameraPath*>(FUN_1401e21e0(pChildPaths, i)) : 0;
                if (child) {
                    child->pParentPath = 0;
                    delete child;
                }
            }
        }
        delete pChildPaths;
    }
    FUN_1404a11d0(&ShotList);
}
}   // namespace f4m_14049f370

// @f4 0x14049fd10
namespace f4m_14049fd10 {
// src: PC_PDB_2019 0x14049fd10, FNV_DECOMP BGSCameraPath::InitParents (bgscamerapath.cpp:251)

class BGSCameraPath;
class BGSCameraShot;
class TESConditionItem;
class TESFile;
class TESObjectREFR;

template<class T0> class NiTMallocInterface {};

template<class T0, class T1> class NiTLargeArray {
public:
    virtual ~NiTLargeArray();
    T0* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<class T0> class NiTLargePrimitiveArray : public NiTLargeArray<T0, NiTMallocInterface<T0> > {};

class NiFormArray : public NiTLargePrimitiveArray<TESForm*> {
public:
    unsigned int GetIndexForForm(TESForm* apForm) const;
    void InsertFormAt(unsigned int aiIndex, TESForm* apForm);
    TESForm* GetFormAt(unsigned int aiIndex) const;
};

template<class T0, class T1> class NiTArray {
public:
    virtual ~NiTArray();
    T0* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template<class T0> class NiTPrimitiveArray : public NiTArray<T0, NiTMallocInterface<T0> > {};

struct PATH_DATA {
    unsigned char cFlags;
};

class TESCondition {
public:
    TESConditionItem* pHead;
};

class BGSCameraPath : public TESForm {
public:
    virtual ~BGSCameraPath();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual void InitItemImpl();

    bool InitParents(bool abForcePrevOnNext);
    NiFormArray* CreateChildArray();
    void FixNextPaths(NiFormArray* apArray);

    TESCondition Conditions;
    BSSimpleList<BGSCameraShot*> ShotList;
    PATH_DATA data;
    NiFormArray* pChildPaths;
    BGSCameraPath* pParentPath;
    BGSCameraPath* pPrevPath;
};

class BGSCameraPathManager {
public:
    NiFormArray* GetRootPathArray();

    NiFormArray PathArray;
    NiTPrimitiveArray<BGSCameraPath*> LoadedPathArray;
    TESObjectREFR* pEvaluatingActionRef;
};

// src: PC_PDB_2019 0x14049fd10 (BGSCameraPathManager singleton pointer)
extern BGSCameraPathManager* DAT_1459d9850;
// src: PC_PDB_2019 (TLS allocation tag)
extern __declspec(thread) int DAT_146a8c9c0;

// src: PC_PDB_2019 0x140153690 TESForm::GetFile
TESFile* FUN_140153690(const TESForm* self, int aiIndex);
// src: PC_PDB_2019 0x1401549f0 TESForm::AddCompileIndex
void FUN_1401549f0(unsigned int& auiFormID, TESFile* apFile);
// src: PC_PDB_2019 0x140152c90 TESForm::GetFormByNumericID
TESForm* FUN_140152c90(unsigned int auiFormID);

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

bool BGSCameraPath::InitParents(bool abForcePrevOnNext)
{
    AllocationTagScope scope(7);
    bool bretval = true;
    unsigned int iindex = 0;

    BGSCameraPath* pparent = 0;
    unsigned int itempint = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pParentPath));
    if (itempint) {
        FUN_1401549f0(itempint, FUN_140153690(this, -1));
        pparent = dynamic_cast<BGSCameraPath*>(FUN_140152c90(itempint));
        if (!pparent) {
            char tempstring[512];
            GetFormDetailedString(tempstring, sizeof(tempstring));
            bretval = false;
        }
        pParentPath = pparent;
    }

    BGSCameraPath* pprev = 0;
    itempint = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pPrevPath));
    if (itempint) {
        FUN_1401549f0(itempint, FUN_140153690(this, -1));
        pprev = dynamic_cast<BGSCameraPath*>(FUN_140152c90(itempint));
        if (!pprev) {
            char tempstring[512];
            GetFormDetailedString(tempstring, sizeof(tempstring));
            bretval = false;
        }
        pPrevPath = pprev;
    }

    NiFormArray* parray;
    if (pparent)
        parray = pparent->CreateChildArray();
    else
        parray = DAT_1459d9850->GetRootPathArray();

    if (parray) {
        if (pprev) {
            unsigned int iprevindex = parray->GetIndexForForm(pprev);
            if (iprevindex != 0xffffffff)
                ++iprevindex;
            iindex = iprevindex;
        }
        if (iindex == 0xffffffff || static_cast<bool>((iFormFlags >> 5) & 1))
            iindex = parray->m_uiSize + 1;
        parray->InsertFormAt(iindex, this);
        FixNextPaths(parray);
        if (abForcePrevOnNext) {
            BGSCameraPath* pnext = static_cast<BGSCameraPath*>(parray->GetFormAt(iindex + 1));
            if (pnext)
                pnext->pPrevPath = this;
        }
    } else {
        char tempstring[512];
        GetFormDetailedString(tempstring, sizeof(tempstring));
        bretval = false;
    }
    return bretval;
}
}   // namespace f4m_14049fd10

// @f4 0x14049ff20
namespace f4m_14049ff20 {
class TESForm {
public:
    virtual ~TESForm();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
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
    virtual void GetDebugName(char *text, unsigned size);
    char formState[0x18];
};
class NiFormArray {
public:
    virtual ~NiFormArray();
    TESForm **data;
    unsigned capacity, size, count;
    TESForm * GetAt(unsigned i) const { return data[i]; }
    void ClearAt(unsigned index) {
        if (index >= size)
            size = index + 1;
        else if (data[index])
            --count;
        data[index] = 0;
    }
};
class BGSCameraPath : public TESForm {
public:
    char pathState[0x20];
    NiFormArray *pChildPaths;
    BGSCameraPath *pParentPath;
    BGSCameraPath *pPrevPath;
    void FixNextPaths(NiFormArray *apArray);
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 7; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
extern void FUN_1401e2210(void *self);
extern void FUN_1401e1fd0(NiFormArray *self, unsigned aiIndex, TESForm *apForm);

// src: PC_PDB_2019 0x14049ff20
void BGSCameraPath::FixNextPaths(NiFormArray *apArray) {
    MemoryContext context;
    if (!apArray)
        return;

    unsigned invalidCount = 0;
    unsigned currentIndex = ~0u;
    const unsigned size = apArray->size;
    unsigned nextIndex = ~0u;
    BGSCameraPath *nextPath = 0;
    for (unsigned i = 0; i < size; ++i) {
        BGSCameraPath *path = dynamic_cast<BGSCameraPath *>(apArray->GetAt(i));
        if (path) {
          if (path == this)
            currentIndex = i;
        else if (path->pPrevPath == this) {
            if (!nextPath) {
                nextPath = path;
                nextIndex = i;
            } else {
                char tempstring[512];
                GetDebugName(tempstring, sizeof(tempstring));
            }
        }
        } else {
            ++invalidCount;
        }
    }
    if (currentIndex != ~0u && nextIndex != ~0u && nextIndex != currentIndex + 1) {
        apArray->ClearAt(nextIndex);
        FUN_1401e2210(apArray);
        if (nextIndex < currentIndex)
            ++invalidCount;
        currentIndex -= invalidCount;
        FUN_1401e1fd0(apArray, currentIndex + 1, nextPath);
        FUN_1401e2210(apArray);
        nextPath->FixNextPaths(apArray);
    }
}
}   // namespace f4m_14049ff20
