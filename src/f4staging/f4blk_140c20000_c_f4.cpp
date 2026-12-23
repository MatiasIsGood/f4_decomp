// src/f4staging/f4blk_140c20000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>

// @f4 0x140c2c2e0
namespace f4m_140c2c2e0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern const char DAT_142c4bb83[];

class DynamicMemoryManagementPol
{};

template <class Char, int Capacity, class Policy>
class BSStringT
{
public:
    BSStringT(const BSStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
    {
        Set(other.pString ? other.pString : DAT_142c4bb83, 0);
    }

    ~BSStringT()
    {
        Char* text = pString;
        if (text) {
            MemoryManager::GetSingleton()->Deallocate(text, false);
            pString = nullptr;
        }
    }

    bool Set(const Char* text, size_t length);

private:
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class PipboyValue
{
public:
    PipboyValue(unsigned __int64 parent);
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class ValueType>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(ValueType aValue, PipboyValue* apParent);
    virtual ~PipboyPrimitiveValue();

private:
    ValueType Value;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x140c2c2e0
template <>
PipboyPrimitiveValue<BSString>::PipboyPrimitiveValue(BSString aValue, PipboyValue* apParent)
    : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aValue)
{}
}   // namespace f4m_140c2c2e0

// @f4 0x140c2c3e0
namespace f4m_140c2c3e0 {
template <class T>
class PipboyThrottleSettings;

template <>
class PipboyThrottleSettings<unsigned char> {
public:
    float DelayMs;
    std::function<bool __cdecl(unsigned char, unsigned char)> Predicate;

    // src: PC_PDB_2019 0x140c2c3e0
    PipboyThrottleSettings();
};

PipboyThrottleSettings<unsigned char>::PipboyThrottleSettings()
    : Predicate()
{
    DelayMs = -1.0f;
    Predicate = nullptr;
}
}   // namespace f4m_140c2c3e0

// @f4 0x140c2c480
namespace f4m_140c2c480 {
template <class T>
struct PipboyThrottleSettings {
    PipboyThrottleSettings();

    float updateInterval;
    std::function<bool(T, T)> shouldUpdate;
};

// src: PC_PDB_2019 0x140c2c480
template <>
PipboyThrottleSettings<bool>::PipboyThrottleSettings() {
    updateInterval = -1.0f;
    shouldUpdate = nullptr;
}
}   // namespace f4m_140c2c480
