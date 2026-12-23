// src/f4staging/f4blk_1412e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412ee440
namespace f4m_1412ee440 {
extern const char DAT_142c4bb83[];  // ""

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol<T, N>: the characters live inside the string)
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[N];  // 000
};

// src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }

    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }

    T* pString;        // 400
    uint16_t sLen;     // 408
    uint16_t sMaxLen;  // 40A
};

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    void* pData;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object)
    class Object
    {
    public:
        void CastToString(char* apBuffer, uint32_t auiBufferSize, bool abQuoteStrings) const;
    };

    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy, vtable slot 15)
    class IObjectHandlePolicy
    {
    public:
        virtual void Slot00();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual void Slot05();
        virtual void Slot06();
        virtual void Slot07();
        virtual void Slot08();
        virtual void Slot09();
        virtual void Slot10();
        virtual void Slot11();
        virtual void Slot12();
        virtual void Slot13();
        virtual void Slot14();
        virtual void ConvertHandleToString(uint64_t aHandle, BSFixedString& arString) = 0;
    };
}

// The VM, only the handle policy accessor (vtable slot 52) is used here.
class ScriptVM
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual BSScript::IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};

// The lambda of the combat event handler that describes one registration (its captures).
// src: PC_PDB_2019 (<lambda_27609e082d300435ef7b7dfc7fa46b5e>, BGSGameScriptCombatEventHandler.cpp)
struct CombatEventRegistrationDescriber
{
    void FUN_1412ee440(BSFixedString& arMessage) const;

    const char* pPrefix;                 // 00
    const char* pEventName;              // 08
    uint64_t eventSourceHandle;          // 10
    BSScript::Object* const* ppObject;   // 18 (captured by reference)
    ScriptVM* pVM;                       // 20
};

// src: PC_PDB_2019 0x1412ee440
void CombatEventRegistrationDescriber::FUN_1412ee440(BSFixedString& arMessage) const
{
    char buffer[1024];
    (*ppObject)->CastToString(buffer, 1024, false);
    BSFixedString eventSourceName;
    pVM->GetObjectHandlePolicy()->ConvertHandleToString(eventSourceHandle, eventSourceName);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> sMessage;
    sMessage.SPrintF("%s%s is registered for %s events from %s", pPrefix, buffer, pEventName, eventSourceName.QString());
    arMessage = sMessage.c_str();
}
}   // namespace f4m_1412ee440
