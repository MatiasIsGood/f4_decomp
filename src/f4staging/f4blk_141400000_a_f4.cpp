// src/f4staging/f4blk_141400000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x14140a4f0
namespace f4m_14140a4f0 {
// latentMem_ObjectReference_OpenWorkshopSettlementMenuEx: the latentMem recipe (0x14138a4e0, 0x141389f30) with the
// hand-written noneVar static (DAT_145a69250 / guard DAT_145a69260 / atexit stub DAT_142bd23c0).


struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

class DynamicMemoryManagementPol
{
};

// as verified 0x140b65510, with the buffer read once in the destructor
template <class T, int N, class P>
class BSStringT : public P
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT()
    {
        T* pBuffer = pString;
        if (pBuffer)
            MemoryManager::Instance().Deallocate(pBuffer, false);
    }
    bool Set(const T* apString, unsigned __int64 auiLength);   // 0x140044040
    unsigned short GetLength() const { return sLen; }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern const char DAT_142c4bb83[];   // ""

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    BSString(const char* apString = DAT_142c4bb83) : BSStringT<char, -1, DynamicMemoryManagementPol>(apString) {}
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BGSKeyword;
class BGSLocation;
class BGSListForm;

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
    virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07();
    virtual const char* GetFullName() const;   // slot 8 (+0x40)
};

class TESDescription
{
public:
    void Get(BSString* apOut, TESForm* apOwner);
};

// Only the bases this function uses are placed.
class BGSMessage
{
public:
    unsigned char pad00[0x20];
    TESFullName kFullName;           // 20
    unsigned char pad28[0x8];
    TESDescription kDescription;     // 30
};

namespace BSScript
{
    namespace ErrorLogger
    {
        // Only the value this function uses is named; the name is a guess.
        enum Severity
        {
            kError = 2
        };
    }

    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;   // the whole word; the complex types keep a pointer here
        };
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;   // the value union; only the integer view is used here

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
    };
}

namespace nsWS_Caravan
{
    bool ShowMenu(const BSPointerHandle<TESObjectREFR>& ahRef, const BGSKeyword* apResultKeyword,
                  const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc,
                  const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation,
                  bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements,
                  bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID);
}

extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x14140a4f0
        bool latentMem_ObjectReference_OpenWorkshopSettlementMenuEx(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
            TESObjectREFR* apSelf, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3, BGSListForm* arg4, BGSListForm* arg5,
            bool arg6, bool arg7, bool arg8, bool arg9, bool arg10)
        {
            BSString strConfirmMessage;
            if (arg2)
            {
                strConfirmMessage.Set(arg2->kFullName.GetFullName(), 0);
                if (strConfirmMessage.GetLength() == 0)
                    arg2->kDescription.Get(&strConfirmMessage, 0);
            }
            if (!nsWS_Caravan::ShowMenu(apSelf->GetHandle(), arg1, strConfirmMessage, arg3, arg4, arg5, arg6, arg7, arg8, arg9,
                                        arg10, apVM, auiStackID))
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            return true;
        }
    }
}
}   // namespace f4m_14140a4f0
