#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>

// @f4-second-body 0x140021bd0
inline void operator delete[](void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

template<class T, int N> class DynamicMemoryManagementPol {};

// BSStringT<char,-1,DynamicMemoryManagementPol> fields from the PDB.
template<class T, int N, template<class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    bool Set(const T* apString, uint64_t auiLen);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
    enum BNetResult : int {};

    class BSBethesdaPlatform
    {
    public:
        BNetResult Logout();
        uint64_t LoginAsync(const char* astrUsername, const char* astrPassword,
                            std::function<void(BNetResult, uint64_t)> aCallback);
    };
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
extern BSString DAT_145adc198;
extern BSString DAT_145adc1a8;
extern unsigned int DAT_145adbf9c;

namespace LoginFunctions
{
    void LoginCallback(BSPlatform::BNetResult aResult, uint64_t auiValue);
    void ShowSpinnerText(const char* apText);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult);

    // src: PC_PDB_2019 0x1412a3e90
    bool AttemptLogin(const char* astrUsername, const char* astrPassword)
    {
        if (!astrUsername || !*astrUsername || !astrPassword || !*astrPassword)
            return false;

        DAT_145a679f0->Logout();
        const uint64_t uiRequest = DAT_145a679f0->LoginAsync(
            astrUsername, astrPassword, LoginCallback);

        {
            BSString strUsername;
            strUsername.Set(astrUsername, 0);
            char* const pOld = DAT_145adc198.pString;
            if (pOld) // Q14: Branch-local copies preserve the username field order.
            {
                DAT_145adc198.pString = strUsername.pString;
                DAT_145adc198.sLen = strUsername.sLen;
                DAT_145adc198.sMaxLen = strUsername.sMaxLen;

                std::unique_ptr<char[]> pPrevious(pOld); // Q14: Keep the array cleanup inline.
            }
            else
            {
                DAT_145adc198.pString = strUsername.pString; // Q14: Keep the buffer store first.
                DAT_145adc198.sLen = strUsername.sLen; // Q14: Keep the length store second.
                DAT_145adc198.sMaxLen = strUsername.sMaxLen; // Q14: Keep the capacity store last.
            }
        }

        {
            BSString strPassword;
            strPassword.Set(astrPassword, 0);
            char* const pOld = DAT_145adc1a8.pString;
            DAT_145adc1a8.pString = strPassword.pString;
            DAT_145adc1a8.sLen = strPassword.sLen;
            DAT_145adc1a8.sMaxLen = strPassword.sMaxLen;
            if (pOld)
            {
                std::unique_ptr<char[]> pPrevious(pOld); // Q14: Keep the array cleanup inline.
            }
        }

        if (uiRequest != static_cast<uint64_t>(-1))
        {
            ShowSpinnerText("$Logging you in...");
            return true;
        }

        if (DAT_145adbf9c == 0)
            ReturnToLoginAfterFailure(static_cast<BSPlatform::BNetResult>(0x142));

        return false;
    }
}
