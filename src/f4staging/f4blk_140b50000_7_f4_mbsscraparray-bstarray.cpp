// src/f4staging/f4blk_140b50000_7_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <string.h>

// @f4 0x140b57310
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b57310 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, kit flag-only Q5: destructor and QString)
class BSFixedString
{
public:
    ~BSFixedString();
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator)
template <class TIterElem>
class BSTArrayConstIterator
{
    template <class TArrItem, class TArrAlloc>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const TIterElem& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const TIterElem* apItem) : pCurrent(apItem) {}

    const TIterElem* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator)
template <class TIterElem>
class BSTArrayIterator : public BSTArrayConstIterator<TIterElem>
{
    template <class TArrItem, class TArrAlloc>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    TIterElem& operator*() const { return *const_cast<TIterElem*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(TIterElem* apItem) : BSTArrayConstIterator<TIterElem>(apItem) {}
};

// src: PDB 1.10.155 (class template BSTArray: kit BSTArray_inst.h omits Clear/destructor/iterator bodies)
template <class TArrElem, class TArrAlloc>
class BSTArray : protected TArrAlloc, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<TArrElem> begin()
    {
        return BSTArrayIterator<TArrElem>(size == 0 ? 0 : static_cast<TArrElem*>(this->QBuffer()));
    }
    BSTArrayIterator<TArrElem> end()
    {
        return BSTArrayIterator<TArrElem>(size == 0 ? 0 : static_cast<TArrElem*>(this->QBuffer()) + size);
    }

    void Clear(bool abFreeMemory)
    {
        TArrElem* pElement = static_cast<TArrElem*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~TArrElem();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template BSScrapArray: base BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace Scaleform
{
// src: PDB 1.10.155 (class template NewOverrideBase)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
class MovieImpl;

// src: PDB 1.10.155 (class Value: the enumerations, the nested class ObjectInterface, the member union ValueUnion, the
// members, the constructor, the destructor, GetType, IsDisplayObject, GetMember and ReleaseManagedValue); the library forces
// GetType, IsDisplayObject, GetMember and IsManagedValue inline
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease, GetMember and pMovieRoot)
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface() {}
        // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* apValue, void* apData);
        // src: PC_PDB_2019 0x1420a8060
        bool GetMember(void* apData, const char* apName, Value* apMember, bool abDisplayObject) const;

    protected:
        MovieImpl* pMovieRoot;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool GetMember(const char* apName, Value* apMember) const
    {
        return pObjectInterface->GetMember(mValue.pData, apName, apMember, IsDisplayObject());
    }

protected:
    // src: PDB 1.10.155 (the member union of the script value)
    union ValueUnion
    {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}
// src: PDB 1.10.155 (class BSSystemFile: the enumerations AccessMode and OpenMode with the enumerators used)
class BSSystemFile
{
public:
    enum AccessMode
    {
        AM_RDONLY = 0
    };

    enum OpenMode
    {
        OM_NONE = 0
    };
};

// src: PDB 1.10.155 (class BSSystemFileStorage: constructor, destructor, IsGood, layout)
class BSSystemFileStorage
{
public:
    // src: PC_PDB_2019 0x141b62a60
    BSSystemFileStorage(const char* apPath, BSSystemFile::AccessMode aeAccessMode, BSSystemFile::OpenMode aeOpenMode);
    // src: PC_PDB_2019 0x141b62ae0
    virtual ~BSSystemFileStorage();

    // src: PC_PDB_2019 0x141b62b10
    bool IsGood() const;

private:
    unsigned char gap0008[0x30];
};

namespace CreationClubPluginUtility
{
    // src: PC_PDB_2019 0x140b4b130
    void GetPluginFilesFromManifest(const BSSystemFileStorage& arFile, BSScrapArray<BSFixedString>& arFilesOut);
}

namespace CreationClub
{
    // src: PC_PDB_2019 0x140b51d80
    void AddCreationDataToPluginArray(const char* apPluginName, Scaleform::GFx::Value& arDataObj);
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// Mod library Scaleform::GFx::Value object with no shared-map name (src: PDB 1.10.155)
extern Scaleform::GFx::Value DAT_145a67660;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_b1f9f1be5bfa667e5816c3fc5490d7a8
{
public:
    BSContainer::ForEachResult operator()(const char* apFilePath) const;

    char (&strcontentId)[260];
};

// src: PDB 1.10.155 0x140b57310 (the lambda's call operator)
BSContainer::ForEachResult lambda_b1f9f1be5bfa667e5816c3fc5490d7a8::operator()(const char* apFilePath) const
{
    Scaleform::GFx::Value modDataObj;
    const char* pFileName = strrchr(apFilePath, '/') + 1;
    const char* pDash = strrchr(pFileName, '-');
    const char* pExt = strrchr(apFilePath, '.');
    if (pDash && pExt && _stricmp(pExt, ".manifest") == 0)
    {
        strncpy_s(strcontentId, static_cast<size_t>((pDash - pFileName) + 1), pFileName, static_cast<size_t>(pDash - pFileName));
        if (DAT_145a67660.GetMember(strcontentId, &modDataObj))
        {
            BSSystemFileStorage manifestFile(apFilePath, BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE);
            if (manifestFile.IsGood())
            {
                BSScrapArray<BSFixedString> pluginFiles;
                CreationClubPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
                for (BSTArrayIterator<BSFixedString> iter = pluginFiles.begin(), iterEnd = pluginFiles.end(); iter != iterEnd; ++iter)
                {
                    CreationClub::AddCreationDataToPluginArray((*iter).QString(), modDataObj);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140b57310
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
