// src/f4staging/f4blk_1416e0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1416ec6d0
namespace f4m_1416ec6d0 {
class BSFixedString {
public:
  BSFixedString(const BSFixedString &other);
  const char *data;
};

struct NamedStateEntry {
  explicit NamedStateEntry(const BSFixedString &value)
      : name(value), state(0), enabled(false), pending(false) {}
  BSFixedString name;
  uint32_t state;
  bool enabled;
  bool pending;
};
extern void *FUN_140e6dba0(void *owner);

// src: reasoned append of a named state entry, returning its new index.
uint32_t AppendNamedStateEntry(void *owner, const BSFixedString &name) {
  void *storage = FUN_140e6dba0(owner);
  if (storage)
    new (storage) NamedStateEntry(name);
  return *reinterpret_cast<const uint32_t *>(
             static_cast<const uint8_t *>(owner) + 0x38) -
         1;
}
}   // namespace f4m_1416ec6d0

// @f4 0x1416eced0
namespace f4m_1416eced0 {
namespace MemoryManager
{
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t uiSize, size_t uiAlignment);
        ~AutoScrapBuffer();

        char* pData;

    private:
        AutoScrapBuffer(const AutoScrapBuffer&);
        AutoScrapBuffer& operator=(const AutoScrapBuffer&);
    };
}

namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    BSFixedString& operator=(const char* pcString);
    BSStringPool::Entry* pData;
};

class NiBinaryStream
{
public:
    virtual void Unused00() = 0;
    virtual void Unused01() = 0;
    virtual void Unused02() = 0;
    virtual void Unused03() = 0;
    virtual void Unused04() = 0;
    virtual unsigned __int64 ReadBuffer(void* pvBuffer, size_t uiBytes) = 0;

    inline unsigned __int64 Read(void* pvBuffer, unsigned int uiBytes)
    {
        unsigned __int64 uiBytesRead = ReadBuffer(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 0x1416eced0
void FUN_1416eced0(NiBinaryStream& arStream, BSFixedString& arString)
{
    unsigned char ucsize = 0;
    arStream.Read(&ucsize, 1);
    if (!ucsize)
    {
        arString = "";
        return;
    }

    MemoryManager::AutoScrapBuffer stringBuffer(ucsize, 8);
    char* pchBuffer = stringBuffer.pData;
    arStream.Read(pchBuffer, ucsize);
    arString = pchBuffer;
}
}   // namespace f4m_1416eced0
