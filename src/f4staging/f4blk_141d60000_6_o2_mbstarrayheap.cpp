// src/f4staging/f4blk_141d60000_6_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141d66720
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141d66720 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiObjectGroup;
class NiSearchPath;
class NiObject;

// src: PC_PDB_2019 NiBinaryStream
class NiBinaryStream
{
  public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t aiNumBytes);
    virtual uint64_t GetPosition();
    virtual void GetBufferInfo(void* arInfo);
    virtual uint64_t DoRead(void* apvBuffer, uint64_t auiBytes);

    // reads raw bytes and advances the stream position
    uint64_t Read(void* apvBuffer, uint64_t auiBytes)
    {
        uint64_t uiRead = DoRead(apvBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiRead;
        return uiRead;
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 BSStreamHeader
struct BSStreamHeader
{
    unsigned int uiVersion;
    char pAuthor[64];
    char pProcessScript[64];
    char pExportScript[64];
    char pMaxFilePath[260];
};

// src: PC_PDB_2019 BSTSmallArray<NiObjectGroup *,4>
struct NiObjectGroupSmallArray
{
    uint32_t uiCapacity;
    NiObjectGroup* pLocal[4];
    uint32_t uiSize;
};

// src: PC_PDB_2019 NiTLargeArray
template <class T> struct NiTLargeArray
{
    virtual ~NiTLargeArray();
    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

// src: PC_PDB_2019 NiStream
class NiStream
{
  public:
    virtual ~NiStream();

    void LoadCStringAsFixedString(BSFixedString& arString);
    void ReadLinkID();

    BSStreamHeader m_BSStreamHeader;
    NiObjectGroupSmallArray m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiObject*> m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiObject*> m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// reads one value of a plain type from the stream
template <class T> inline void NiStreamLoadBinary(NiStream& arStream, T& arValue)
{
    arStream.m_pkIstr->Read(&arValue, sizeof(T));
}

// src: PC_PDB_2019 NiQuaternion
class NiQuaternion
{
  public:
    void LoadBinary(NiStream& arStream);

    float w;
    float x;
    float y;
    float z;
};

void FUN_141b8f960(NiPoint3* apPoint, NiStream* apStream);

// src: PC_PDB_2019 NiPoint3::LoadBinary
inline void LoadPoint(NiPoint3& arPoint, NiStream& arStream)
{
    FUN_141b8f960(&arPoint, &arStream);
}

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    bool SetSize(unsigned int auiSize);

    class iterator
    {
      public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

      private:
        T* pItem;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + this->size); }
};

// src: PC_PDB_2019 NiRefObject
class NiRefObject
{
  public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
};

// src: PC_PDB_2019 NiExtraData
class NiExtraData : public NiRefObject
{
  public:
    void LoadBinary(NiStream& arStream);

    BSFixedString m_kName;
};

namespace BSConnectPoint
{
// src: PC_PDB_2019 BSConnectPoint::Children
class Children : public NiExtraData
{
  public:
    void LoadBinary(NiStream& arStream);

    BSTArray<BSFixedString, BSTArrayHeapAllocator> ChildA;
    bool bSkinned;
};
}

// src: PC_PDB_2019 BSConnectPoint::Children::LoadBinary
void BSConnectPoint::Children::LoadBinary(NiStream& arStream)
{
    NiExtraData::LoadBinary(arStream);

    if (arStream.m_BSStreamHeader.uiVersion >= 0x68)
    {
        bool bskinned;
        NiStreamLoadBinary(arStream, bskinned);
        bSkinned = bskinned;
    }

    unsigned int uipoints = 0;
    NiStreamLoadBinary(arStream, uipoints);
    ChildA.SetSize(uipoints);

    for (BSFixedString& name : ChildA)
    {
        if (arStream.m_BSStreamHeader.uiVersion < 0x73)
        {
            if (arStream.m_BSStreamHeader.uiVersion > 0x69)
                arStream.ReadLinkID();
            arStream.LoadCStringAsFixedString(name);
            NiQuaternion rot;
            rot.LoadBinary(arStream);
            NiPoint3 pos;
            LoadPoint(pos, arStream);
            // older files store a scale after the position; it is read over the unused position
            NiStreamLoadBinary(arStream, pos.x);
        }
        else
        {
            arStream.LoadCStringAsFixedString(name);
        }
    }
}
}   // namespace f4m_141d66720
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
