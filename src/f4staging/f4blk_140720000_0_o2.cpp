// src/f4staging/f4blk_140720000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140720130
namespace f4m_140720130 {
struct Object;
class Type1_20;
struct Type2_28;

struct Member8_Object
{
	char data[0x18];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	Type1_20* p20;
	Type2_28* p28;
	unsigned __int64 u30;
};

class Type1_20
{

public:
	virtual void V0(unsigned int);
};

struct Type2_28
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cfc1d8[];
extern void* DAT_142cfc048[];
void FUN_1407223b0(Type2_28*);
void FUN_141b0f450(void*, void*);
void FUN_1406a6b90(void*);

void FUN_140720130(Object* apThis)
{
	apThis->pVtable = DAT_142cfc1d8;
	if (!apThis->u30)
	{
	Type1_20* v0 = apThis->p20;
	if (v0)
	{
	v0->V0(1);
	}
	}
	Type2_28* v1 = apThis->p28;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u0))
	{
	FUN_1407223b0(v1);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
	FUN_1406a6b90(&apThis->k8);
	apThis->pVtable = DAT_142cfc048;
}
}   // namespace f4m_140720130

// @f4 0x1407203c0
namespace f4m_1407203c0 {
class TESFile;
class TESCustomPackageData;
class IProcedureTreeVisitor;

// src: PC_PDB_2019 (layout); virtual functions: modding community
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019
class TESForm : public BaseFormComponent {
public:
    // src: modding community (form flag 3 = initialized)
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    void InitItem();
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019
struct PACKAGE_DATA {
    uint32_t iPackFlags;
    uint8_t cPackType;
};

// src: PC_PDB_2019
class TESPackage : public TESForm {
public:
    TESCustomPackageData* GetCustomPackageData() const;

    PACKAGE_DATA PackData;
};

// src: PC_PDB_2019
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
    virtual void vf01();
    virtual void InitItem(TESForm* apOwner);
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void Visit(IProcedureTreeVisitor& arVisitor) const;
};

// src: RTTI
class IProcedureTreeVisitor {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
};

namespace CustomUtils {
    // Finds a ForceGreet procedure in a tree.  src: RTTI
    class HasForceGreetVisitor : public IProcedureTreeVisitor {
    public:
        HasForceGreetVisitor() : bHasForceGreet(false) {}
        virtual void vf00();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();

        bool bHasForceGreet;
    };
}

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    void InitItems(TESForm* apOwner);

    void* pData[3];
};

class BGSPackageDataNameMap;
struct BSTSmartPointerIntrusiveRefCount;

// src: modding community
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer);

    T* pPointer;
};

// src: PC_PDB_2019
class TESPackageData {
public:
    virtual ~TESPackageData();
    virtual void InitItem(TESForm* apOwner);
};

// src: PC_PDB_2019
class TESCustomPackageData : public TESPackageData {
public:
    virtual void InitItem(TESForm* apOwner);

    const IProcedureTreeItem* GetProcedureTree() const
    {
        const IProcedureTreeItem* pTree = pProcedureTree;
        if (pTemplateParent) pTree = pTemplateParent->GetCustomPackageData()->GetProcedureTree();
        return pTree;
    }

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap> spNameMap;
    TESPackage* pTemplateParent;
    uint16_t iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PC_PDB_2019 0x1407203c0
void TESCustomPackageData::InitItem(TESForm* apOwner)
{
    Data.InitItems(apOwner);
    TESPackage* pParent = pTemplateParent;
    if (pParent) {
        pTemplateParent = 0;
        uint32_t uid = (uint32_t)(uintptr_t)pParent;
        TESForm::AddCompileIndex(uid, apOwner->GetFile(-1));
        TESForm* pForm = TESForm::GetFormByNumericID(uid);
        if (pForm && pForm->cFormType == 0x52 && ((TESPackage*)pForm)->PackData.cPackType == 0x13) {
            TESCustomPackageData* pParentData = ((TESPackage*)pForm)->GetCustomPackageData();
            if (pParentData) {
                pTemplateParent = (TESPackage*)pForm;
                if (!pForm->IsInitialized()) pForm->InitItem();
                if (iVersion < pParentData->iVersion) pProcedureTree = 0;
                else pProcedureTree = pParentData->pProcedureTree;
                spNameMap = pParentData->spNameMap;
            }
        }
    }
    if (pProcedureTree && !pTemplateParent) pProcedureTree->InitItem(apOwner);

    CustomUtils::HasForceGreetVisitor hasForceGreet;
    const IProcedureTreeItem* pTree = GetProcedureTree();
    if (pTree) {
        pTree->Visit(hasForceGreet);
        if (hasForceGreet.bHasForceGreet) bAlwaysRecheckConditions = true;
    }
    GetProcedureTree();
}
}   // namespace f4m_1407203c0

// @f4 0x140720520
namespace f4m_140720520 {
struct LinkedNode_140720520
{
    char reserved00[0x20];
    void* value;
    char reserved28[8];
    void* link;
};

LinkedNode_140720520* FUN_14071a080(void* link);
void* FUN_140720520(LinkedNode_140720520* node);

// src: reasoned name (follows the link at +0x30 through its resolver to the last node, returns that node's value at +0x20)
void* LinkedNode_GetFinalValue_140720520(LinkedNode_140720520* node)
{
    void* value = node->value;
    if (node->link)
        return FUN_140720520(FUN_14071a080(node->link));
    return value;
}
}   // namespace f4m_140720520

// @f4 0x140720550
namespace f4m_140720550 {
extern "C" uint8_t FUN_1406a74d0(void* self);
extern "C" const char* FUN_1406a7fc0(void* self, uint8_t index);
extern "C" const char DAT_142cee020[];

extern "C" const char* FUN_140720550(void* self)
{
    uint8_t index = FUN_1406a74d0(reinterpret_cast<uint8_t*>(self) + 8);
    if (index != 0xFF) {
        void* table = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
        if (table != nullptr) {
            return FUN_1406a7fc0(table, index);
        }
    }
    return DAT_142cee020;
}
}   // namespace f4m_140720550

// @f4 0x140720590
namespace f4m_140720590 {
// Looks up a value in the sub-object.  src: reasoned name
extern "C" unsigned char FUN_1406a74d0(void* aSub, void* a2, void* a3);

// Applies the looked-up value.  src: reasoned name
extern "C" void FUN_1406a80c0(void* aTarget, unsigned char aValue, void* a3);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x08];
    char m_sub08[0x20];  // 0x08
    void* m_p28;         // 0x28
};

// Looks up and applies the value.
// src: reasoned name
void FUN_140720590(Self* self, void* a2, void* a3)
{
    unsigned char value = FUN_1406a74d0((char*)self + 8, a2, a3);
    if (value != 0xff)
    {
        void* target = self->m_p28;
        if (target != NULL)
            FUN_1406a80c0(target, value, a3);
    }
}
}   // namespace f4m_140720590

// @f4 0x1407205e0
namespace f4m_1407205e0 {
extern "C" void* FUN_14071a080(void* self);

struct Obj_1407205e0 {
    uint8_t unk00[0x30];
    void* unk30;
    uint16_t unk38;
};

extern "C" bool FUN_1407205e0(Obj_1407205e0* self, uint32_t value)
{
    uint32_t count = self->unk38;
    void* p = self->unk30;
    if (p != nullptr) {
        void* r = FUN_14071a080(p);
        if (r != nullptr) {
            count = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(r) + 0x38);
        }
    }
    return value >= count;
}
}   // namespace f4m_1407205e0

// @f4 0x140720620
namespace f4m_140720620 {
// src: RTTI .?AVTESCustomPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESCustomPackageData {
public:
    virtual void FUN_140720620();  // vtable slot 4
    virtual void FUN_140720630();  // vtable slot 5
};

// Does nothing in this class.
void TESCustomPackageData::FUN_140720620()
{
}
}   // namespace f4m_140720620

// @f4 0x140720630
namespace f4m_140720630 {
// src: RTTI .?AVTESCustomPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESCustomPackageData {
public:
    virtual void FUN_140720620();  // vtable slot 4
    virtual void FUN_140720630();  // vtable slot 5
};

// Does nothing in this class.
void TESCustomPackageData::FUN_140720630()
{
}
}   // namespace f4m_140720630

// @f4 0x140720640
namespace f4m_140720640 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* FUN_141b41d40(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void FUN_141b41e60();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class TESFile;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t pad00[0x18];
};

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void vb01();
    virtual void vb02();
    virtual void vb03();
    virtual void vb04();
    virtual void vb05();
    virtual void vb06();
    virtual void vb07();
    virtual void vb08();
    virtual void vb09();
    virtual void vb0a();
    virtual void vb0b();
    virtual void vb0c();
    virtual void vb0d();
    virtual void vb0e();
    virtual void vb0f();
    virtual void vb10();
    virtual void vb11();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString DAT_1458cd130;     // a procedure leaf

class TESPackage;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildKeepAnEyeOnProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    void* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140720640
void TESCustomPackageData::BuildKeepAnEyeOnProcedureTree()
{
    BSFixedString strPursue;
    IProcedure* pPursue = CreateProcedure(*strPursue.FUN_141b41d40("Pursue"));
    strPursue.FUN_141b41e60();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(DAT_1458cd130));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pPursue);
    pProcedureTree = pItem;
    pPursue->SetFlag0(true);
    BGSProcedureBase* pPursueBase = static_cast<BGSProcedureBase*>(pPursue);
    pPursueBase->Parameters.SetIndexMode(Data);
    pPursueBase->Parameters.SetParamByUID(0, 0);
    pPursueBase->Parameters.SetParamByUID(1, 1);
    pPursueBase->Parameters.SetParamByUID(2, 2);
    pPursueBase->Parameters.SetParamByUID(3, 3);
}
}   // namespace f4m_140720640

// @f4 0x1407209f0
namespace f4m_1407209f0 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* FUN_141b41d40(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void FUN_141b41e60();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class TESFile;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t pad00[0x18];
};

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void vb01();
    virtual void vb02();
    virtual void vb03();
    virtual void vb04();
    virtual void vb05();
    virtual void vb06();
    virtual void vb07();
    virtual void vb08();
    virtual void vb09();
    virtual void vb0a();
    virtual void vb0b();
    virtual void vb0c();
    virtual void vb0d();
    virtual void vb0e();
    virtual void vb0f();
    virtual void vb10();
    virtual void vb11();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString DAT_1458cd130;     // a procedure leaf

class TESPackage;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildWarnToLeaveProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    void* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x1407209f0
void TESCustomPackageData::BuildWarnToLeaveProcedureTree()
{
    BSFixedString strPursue;
    IProcedure* pPursue = CreateProcedure(*strPursue.FUN_141b41d40("Pursue"));
    strPursue.FUN_141b41e60();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(DAT_1458cd130));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pPursue);
    pProcedureTree = pItem;
    pPursue->SetFlag0(true);
    BGSProcedureBase* pPursueBase = static_cast<BGSProcedureBase*>(pPursue);
    pPursueBase->Parameters.SetIndexMode(Data);
    pPursueBase->Parameters.SetParamByUID(0, 0);
    pPursueBase->Parameters.SetParamByUID(1, 1);
    pPursueBase->Parameters.SetParamByUID(3, 2);
}
}   // namespace f4m_1407209f0

// @f4 0x140720b50
namespace f4m_140720b50 {
class TESFile;
class BGSSaveFormBuffer;

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;   // name is a guess
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);

    // Fixed strings are pooled, so the key is the string pointer itself.
    inline void GenerateCRC(unsigned int& arCRC, const BSFixedString& arKey, unsigned int auiStart)
    {
        GenerateCRC(arCRC, (unsigned __int64)arKey.pData, auiStart);
    }
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {};

class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void UnknownVirtual08();   // unused here
    virtual void Load(TESFile* apFile);
    virtual void CopyFrom(IPackageData* apOther);
    virtual bool Compare(const IPackageData* apOther) const;
    virtual void UnknownVirtual28();   // unused here
    virtual void UnknownVirtual30();   // unused here
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void UnknownVirtual40();   // unused here
    virtual void UnknownVirtual48();   // unused here
    virtual void UnknownVirtual50();   // unused here
    virtual const BSFixedString& GetTypeName() const;
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {};

enum PACK_TARG_TYPE
{
    PTT_REFERENCE = 0   // name is a guess
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

class BGSPackageDataRef : public IAITarget
{
public:
    uint64_t uiUnknown10;      // meaning unknown
    PackageTarget* pTarget;    // name is a guess
};

class BGSPackageDataBool : public IPackageData
{
public:
    uint64_t uiFlags;          // bit 1 holds the value; name is a guess
};

class BGSPackageDataList
{
public:
    void DeleteData();
    unsigned char Add(IPackageData* apData, unsigned char aucIndex);
};

template <class T> struct IBSTCreator
{
    typedef T Product;

    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Fixed-capacity hash map of creators keyed by type name.
template <class K, class V, unsigned int N>
class BSTStaticHashMapBase
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    const Entry* Find(const K& akKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, akKey, 0);
        const Entry* found = 0;
        if (pTable) {
            const Entry* entry = &pTable[(uiSize - 1) & crc];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == akKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const Entry* entry = Find(akKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    Entry entries[N];       // fixed-capacity table storage
    Entry* pTable;
};

template <class K, class C, int N, template <class> class S>
class BSTFactoryManager : public S<BSTFactoryManager<K, C, N, S> >
{
public:
    const C* GetFactory(const K& akKey);

    // Builds a new object with the creator registered under akKey (name is a guess).
    typename C::Product* Create(const K& akKey)
    {
        typename C::Product* pObject = 0;
        const C* creator;
        if (creators.GetAt(akKey, creator) && creator)
            pObject = creator->Create();
        return pObject;
    }

    uint64_t uiUnknown00;   // meaning unknown
    BSTStaticHashMapBase<K, const C*, N> creators;
};

class TESPackageData
{
public:
    uint64_t uiUnknown00;   // meaning unknown
};

class TESCustomPackageData : public TESPackageData
{
public:
    void InitWarnToLeavePackageData(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc);

    BGSPackageDataList Data;
};

extern const BSFixedString DAT_145a03020;   // type name of BGSPackageDataRef (kPackageDataRef2TypeName)
extern const BSFixedString DAT_145a02fb8;   // type name of BGSPackageDataBool

// src: PC_PDB_2019 0x140720b50
void TESCustomPackageData::InitWarnToLeavePackageData(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc)
{
    typedef IBSTCreator<IPackageData> Creator;
    typedef BSTFactoryManager<BSFixedString, Creator, 256, BSTSingletonImplicit> Factory;

    BGSPackageDataRef* pursueTarget = static_cast<BGSPackageDataRef*>(Factory::QInstance().Create(DAT_145a03020));
    PackageTarget* target = pursueTarget->pTarget;
    target->SetTargType(PTT_REFERENCE);
    target->SetTargReference(apActorToPursue->GetHandle());

    const BSFixedString& locationType = apWhileWithinLoc->GetTypeName();
    IPackageData* location = 0;
    const Creator* locCreator = Factory::QInstance().GetFactory(locationType);
    if (locCreator)
        location = locCreator->Create();
    location->CopyFrom(const_cast<IPackageDataAIWorldLocationHandle*>(apWhileWithinLoc));

    BGSPackageDataBool* exitFlag = static_cast<BGSPackageDataBool*>(Factory::QInstance().Create(DAT_145a02fb8));
    exitFlag->uiFlags |= 2;

    Data.DeleteData();
    Data.Add(pursueTarget, 0);
    Data.Add(location, 1);
    Data.Add(exitFlag, 2);
}
}   // namespace f4m_140720b50

// @f4 0x140720d40
namespace f4m_140720d40 {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* FUN_141b41d40(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void FUN_141b41e60();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class TESFile;

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t pad00[0x18];
};

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void vb01();
    virtual void vb02();
    virtual void vb03();
    virtual void vb04();
    virtual void vb05();
    virtual void vb06();
    virtual void vb07();
    virtual void vb08();
    virtual void vb09();
    virtual void vb0a();
    virtual void vb0b();
    virtual void vb0c();
    virtual void vb0d();
    virtual void vb0e();
    virtual void vb0f();
    virtual void vb10();
    virtual void vb11();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString DAT_1458cd130;     // a procedure leaf
extern const BSFixedString DAT_1458cd138;     // a branch

class TESPackage;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildWaitForDialogueProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    void* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140720d40
void TESCustomPackageData::BuildWaitForDialogueProcedureTree()
{
    BSFixedString strWait;
    IProcedure* pWait = CreateProcedure(*strWait.FUN_141b41d40("Wait"));
    strWait.FUN_141b41e60();
    BSFixedString strTravel;
    IProcedure* pTravel = CreateProcedure(*strTravel.FUN_141b41d40("Travel"));
    strTravel.FUN_141b41e60();
    BGSProcedureTreeProcedure* pWaitItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(DAT_1458cd130));
    BGSProcedureTreeProcedure* pTravelItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(DAT_1458cd130));
    BGSProcedureTreeBranch* pRoot = static_cast<BGSProcedureTreeBranch*>(CreateProcedureTreeItem(DAT_1458cd138));
    pTemplateParent = 0;
    iVersion = 0;
    pTravelItem->SetProcedure(pTravel);
    pWaitItem->SetProcedure(pWait);
    pProcedureTree = pRoot;
    pTravel->SetFlag0(true);
    pRoot->AddChild(pWaitItem);
    pRoot->AddChild(pTravelItem);
    BGSProcedureBase* pWaitBase = static_cast<BGSProcedureBase*>(pWait);
    pWaitBase->Parameters.SetIndexMode(Data);
    pWaitBase->Parameters.SetParamByUID(0, 0);
    pWaitBase->Parameters.SetParamByUID(1, 1);
    BGSProcedureBase* pTravelBase = static_cast<BGSProcedureBase*>(pTravel);
    pTravelBase->Parameters.SetIndexMode(Data);
    pTravelBase->Parameters.SetParamByUID(0, 2);
}
}   // namespace f4m_140720d40
