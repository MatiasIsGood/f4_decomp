// src/f4staging/f4blk_1413a0000_f_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <intrin.h>

// @f4 0x1413af080
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1413af080 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESForm;
class TESObjectREFR;
class DynamicMemoryManagementPol;
namespace BSStringPool { class Entry; }

// Private stand-in (the shared header's class is incomplete): layout and
// members from the recorded class layout.
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;
    unsigned int QLength() const;
    BSStringPool::Entry* pData;
};

template <class T, int N, class P>
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) {}
    BSStringT(const char* text) : data(0), length(0), capacity(0) { Set(text, 0); }
    bool Set(const char* text, size_t length);
    int SPrintF(const char* format, ...);
    char* data;
    uint16_t length;
    uint16_t capacity;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
    void Add(const char* text)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<A> functor(this);
            index = AddUninitialized(functor, A::capacity, sizeof(T));
        }
        if (index != 0xffffffff) {
            T* element = reinterpret_cast<T*>(A::data) + index;
            if (element)
                new (element) T(text);
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BGSLocalizedString {
public:
    const char* QString() const;
    uint8_t unknown000[8];
};

class TESConditionItem;
class TESCondition {
public:
    bool IsTrue(TESObjectREFR* first, TESObjectREFR* second) const;
    TESConditionItem* pHead;
};

struct MESSAGEBOX_BUTTON {
    BGSLocalizedString text;
    TESCondition conditions;
};

class TESForm {
public:
    uint8_t unknown000[0x20];
};

class BGSMessage : public TESForm {
public:
    unsigned int GetConvertedDescription(BSFixedString& description) const;
    static bool IsValidMessageText(const char* text);
    uint8_t unknown020[0x38];
    BSSimpleList<MESSAGEBOX_BUTTON*> ButtonList;
    uint8_t unknown068[0x10];
    unsigned int Flags;
    unsigned int DisplayTime;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() { uiRefCount = 0; }
    long uiRefCount;
};

class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char button) = 0;
};

namespace BSScript {
class IComplexType;
class TypeInfo {
public:
    enum RawType { Integer = 3 };
    TypeInfo(RawType rawType) { uData.pComplexTypeInfo = 0; uData.eRawType = rawType; }
    RawType GetRawType() const;
    union {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};
class Variable {
public:
    Variable(const TypeInfo& type) : VarType(type), uiValue(0) {}
    void FromInt(int value)
    {
        if (VarType.GetRawType() == TypeInfo::Integer)
            uiValue = static_cast<unsigned int>(value);
    }
    void Cleanup();
    TypeInfo VarType;
    uint64_t uiValue;
};
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void ReturnFromLatent(unsigned int stackID, const Variable& result);
};
namespace ErrorLogger { enum Severity { unknownSeverity = 2 }; }
}

enum WARNING_TYPES { unknownWarning = 0x1a };

class MessageMenuManager {
public:
    void Create_VariableButtons(const char* title, const char* text, IMessageBoxCallback* callback, WARNING_TYPES warning, const BSScrapArray<BSString>& buttons, bool first, bool second);
};

namespace SendHUDMessage { void ShowHUDMessage(const char* text, const char* title, bool first, bool second); }

// Empty string literal; the message for the error log; the default button caption; the reference for a button condition; the menu manager instance.
extern const char DAT_142c4bb83[];
extern const char DAT_142d9a260[];
extern const char DAT_142c50118[];
extern const char* DAT_14372e318;
extern TESObjectREFR* DAT_145aa4388;
extern MessageMenuManager* DAT_1458d0ae8;

namespace GameScript {
void LogFormError(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, unsigned int stackID, BSScript::ErrorLogger::Severity severity);

namespace {

template <class T> class BSTSmartPointer {
public:
    BSTSmartPointer(T* a) : pPtr(a) { if (a) _InterlockedIncrement(&a->uiRefCount); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && _InterlockedDecrement(&p->uiRefCount) == 0) delete p; }
    T* pPtr;
};
class ScriptMessageBoxCallback : public IMessageBoxCallback {
public:
    ScriptMessageBoxCallback(BSScript::IVirtualMachine* apVM, unsigned int auiStackID) : uiStackID(auiStackID), spVM(apVM) {}
    void operator()(char button) {}
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};


// src: PC_PDB_2019 0x1413af080
bool latentMem_Message_Show(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSMessage* apSelf, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
{
    BSFixedString smessage;
    apSelf->GetConvertedDescription(smessage);
    if (BGSMessage::IsValidMessageText(smessage.QString())) {
        BSString messtext;
        messtext.SPrintF(smessage.QString(), (double)arg1, (double)arg2, (double)arg3, (double)arg4, (double)arg5, (double)arg6, (double)arg7, (double)arg8, (double)arg9);
        char* text = messtext.data;   // Q14: the formatted text, kept for the bytes (the PDB lists no such local)
        smessage = text ? text : DAT_142c4bb83;
        if (text)
            MemoryManager::Instance().Deallocate(text, false);
    } else {
        LogFormError(apSelf, DAT_142d9a260, apVM, auiStackID, static_cast<BSScript::ErrorLogger::Severity>(2));
    }

    if (apSelf->Flags & 1) {
        BSScrapArray<BSString> kbuttonText;
        bool needDefault = true;   // Q14: whether the default button is still needed, kept for the bytes (the PDB lists no such local)
        for (BSSimpleList<MESSAGEBOX_BUTTON*>* node = &apSelf->ButtonList; node; node = node->m_pkNext) {
            if (!node->m_item)
                break;
            if (node->m_item->conditions.IsTrue(DAT_145aa4388, 0)) {
                kbuttonText.Add(node->m_item->text.QString());
                needDefault = false;
            } else {
                kbuttonText.Add(DAT_142c50118);
            }
        }
        if (needDefault)
            kbuttonText.Add(DAT_14372e318);
        void* memory = MemoryManager::Instance().Allocate(0x20, 0, false);
        IMessageBoxCallback* callback = memory ? new (memory) ScriptMessageBoxCallback(apVM, auiStackID) : 0;
        MessageMenuManager* manager = DAT_1458d0ae8;   // Q14: the menu manager, kept for the bytes (the PDB lists no such local)
        manager->Create_VariableButtons(DAT_142c4bb83, smessage.QString(), callback, static_cast<WARNING_TYPES>(0x1a), kbuttonText, true, false);
    } else {
        if (smessage.QLength())
            SendHUDMessage::ShowHUDMessage(smessage.QString(), 0, true, true);
        BSScript::Variable result(BSScript::TypeInfo::Integer);
        result.FromInt(-1);
        apVM->ReturnFromLatent(auiStackID, result);
        result.Cleanup();
    }
    return true;
}

}
}
}   // namespace f4m_1413af080
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
