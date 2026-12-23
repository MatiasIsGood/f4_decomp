// src/f4staging/f4blk_140b70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b78010
namespace f4m_140b78010 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

namespace ModManager {
// A request to the mod service that runs in the background.  src: RTTI
class AsyncModRequest {
public:
    virtual ~AsyncModRequest() {}

    uint8_t pad08[0x18];  // src: reasoned (the value starts at +0x20)
};

// A request that keeps a Scaleform value for its answer.  src: RTTI
class SavedGFxValueRequest : public AsyncModRequest {
public:
    virtual ~SavedGFxValueRequest();

    Scaleform::GFx::Value value;  // src: reasoned (+0x20)
};

// src: modding community (Buffout 4 PDB)
SavedGFxValueRequest::~SavedGFxValueRequest()
{
}
}
}   // namespace f4m_140b78010

// @f4 0x140b78490
namespace f4m_140b78490 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The engine heap and its initialisation state.
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

// MemoryManager::UpdateInitState.  src: f4decomp_symbols.json
void FUN_141b0f450(MemoryManager* apManager, int32_t* apState);

// The engine heap, initialised on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The heap policy of a BSStringT.  src: PC_PDB_2019 DynamicMemoryManagementPol
class DynamicMemoryManagementPol {
public:
    static void Deallocate(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

// A string on the heap.  src: PC_PDB_2019 BSStringT (layout), f4decomp_symbols.json (Set)
template <class T, int N, class Pol>
class BSStringT {
public:
    BSStringT(const T* apString) : pString(nullptr), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT()
    {
        if (pString) {
            Pol::Deallocate(pString);
            pString = nullptr;
        }
    }

    bool Set(const T* apString, size_t auiLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140b78490Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            T* item = static_cast<T*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    void Add(const char* apString)
    {
        Unknown140b78490Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(pBuffer) + index) T(apString);
        }
    }
};

namespace Scaleform {
namespace GFx {

// A value shared with the interface.  src: PC_PDB_2019 Scaleform::GFx::Value (layout)
class Value {
public:
    // The interface of a managed value.  src: f4decomp_symbols.json (ObjectAddRef)
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* apValue, void* apObject);
    };

    enum ValueType {
    };

    union ValueUnion {
        void* pData;
    };

    Value(const Value& arSource) : pObjectInterface(nullptr), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
    {
        if (arSource.IsManagedValue()) {
            AcquireManagedValue(arSource);
        }
    }

    bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
    void AcquireManagedValue(const Value& arSource)
    {
        pObjectInterface = arSource.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// An intrusive reference count.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

// Receives the button a message box was closed with.  src: PC_PDB_2019 IMessageBoxCallback
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char acButtonPressed) = 0;

    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { DynamicMemoryManagementPol::Deallocate(apMemory); }
};

// The kinds of message box.  src: f4decomp_symbols.json (Create_VariableButtons)
enum WARNING_TYPES {
    WARNING_TYPE_REPORT_MOD = 0x14
};

// Shows message boxes.  src: f4decomp_symbols.json (Create_VariableButtons)
class MessageMenuManager {
public:
    void Create_VariableButtons(const char* apTitle, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeType, const BSScrapArray<BSString>& arButtons, bool abShowWarning, bool abAllowEscape);
};

// The message menu manager singleton.
extern MessageMenuManager* DAT_1458d0ae8;

// The names of the categories a mod can be reported under; the first is offered last.
extern const char* DAT_14377fbe0[8];

// The empty string.
extern const char DAT_142c4bb83[];

class ModManager {
public:
    // Reports a mod under the chosen category.  src: RTTI, PC_PDB_2019 (layout)
    struct ReportMod_CategoryCallback : public IMessageBoxCallback {
        ReportMod_CategoryCallback(const Scaleform::GFx::Value& arReportMod) : reportMod(arReportMod) {}
        virtual ~ReportMod_CategoryCallback();
        virtual void operator()(char acButtonPressed);

        Scaleform::GFx::Value reportMod;
    };

    // Asks whether to report a mod.  src: RTTI, PC_PDB_2019 (layout)
    struct ReportMod_ConfirmCallback : public IMessageBoxCallback {
        virtual ~ReportMod_ConfirmCallback();
        virtual void operator()(char acButtonPressed);

        Scaleform::GFx::Value reportMod;
    };
};

// On confirmation, asks for the category to report the mod under.  src: PC_PDB_2019 0x140b78490
void ModManager::ReportMod_ConfirmCallback::operator()(char acButtonPressed)
{
    if (acButtonPressed == 1) {
        BSScrapArray<BSString> categoryA;
        for (uint32_t i = 1; i < 8; ++i) {
            categoryA.Add(DAT_14377fbe0[i]);
        }
        categoryA.Add(DAT_14377fbe0[0]);
        categoryA.Add("$Cancel");
        DAT_1458d0ae8->Create_VariableButtons(DAT_142c4bb83, "$ReportMod_ChooseCategory", new ReportMod_CategoryCallback(reportMod), WARNING_TYPE_REPORT_MOD, categoryA, true, false);
    }
}
}   // namespace f4m_140b78490
