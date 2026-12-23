// src/f4staging/f4blk_141c10000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c14240
namespace f4m_141c14240 {
// src: PC_PDB_2019 0x141c14240 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// NiRefObject::ms_uiObjects (src: PDB 1.10.155), the count of live reference-counted objects; a static member the
// shared map does not name
extern unsigned int DAT_145c08e70;

// src: PDB 1.10.155 (members, the constructor, the virtual destructor, DeleteThis); the constructor and destructor keep
// the count of live objects
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&DAT_145c08e70)); }
    virtual ~NiRefObject() { _InterlockedDecrement(reinterpret_cast<long*>(&DAT_145c08e70)); }
    virtual void DeleteThis();

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the constructors, assignment and the destructor); a private stand-in until include/ has it
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

private:
    void* pData;
};

// src: PDB 1.10.155 (base, members, the constructor, the virtual destructor, IsKeyMatch and their parameters)
class NiTextKeyMatch : public NiRefObject
{
public:
    NiTextKeyMatch(const BSFixedString& kMatchKey) { m_kMatchKey = kMatchKey; }
    virtual ~NiTextKeyMatch() {}
    virtual bool IsKeyMatch(const BSFixedString& kTextKey);

private:
    BSFixedString m_kLastKeyMatched;
    BSFixedString m_kMatchKey;
};

// src: PDB 1.10.155 (both GetTimeAt overloads and their parameters)
class NiControllerSequence
{
public:
    float GetTimeAt(const BSFixedString& kTextKey, float fCurrentTime);
    float GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime);
};

// The time of the text key kTextKey in this sequence, as seen from fCurrentTime.
float NiControllerSequence::GetTimeAt(const BSFixedString& kTextKey, float fCurrentTime)
{
    NiTextKeyMatch kMatchObject(kTextKey);
    return GetTimeAt(&kMatchObject, fCurrentTime);
}
}   // namespace f4m_141c14240
