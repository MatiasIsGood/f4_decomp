// src/f4staging/f4blk_141a50000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a5db40
namespace f4m_141a5db40 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

namespace hkbScriptAssetLoader
{

struct ScriptEntry
{
    ScriptEntry(const hkStringPtr& filePath, int contentBufferSize);

    bool m_precompiled;
    hkArray<char, hkContainerHeapAllocator> m_content;
    hkStringPtr m_filePath;
};

// src: PC_PDB_2019 0x141a5db40
ScriptEntry::ScriptEntry(const hkStringPtr& filePath, int contentBufferSize)
{
    m_precompiled = false;
    m_filePath = filePath;
    m_content._setSize(DAT_14382a4d0, contentBufferSize);
}

}
}   // namespace f4m_141a5db40

// @f4 0x141a5dbe0
namespace f4m_141a5dbe0 {
class Dummy;
struct hkStringMapOperations {};

extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
extern int FUN_1416ddfb0(int id, const char* description, const char* file, int line) throw();
extern void FUN_1417c93d0(void* self, Dummy* it, hkUlong val) throw();
extern void* FUN_141a82270(void* self, const char* fname) throw();
extern void FUN_141a82330(void* self) throw();
extern bool FUN_141a823a0(void* self, void* out) throw();
extern void FUN_1416de070(void* self, void* buf, int size) throw();
extern void FUN_1416de130(void* self) throw();
extern void* FUN_14174d030(void* self, const char* s) throw();

struct ScriptTempAllocator
{
    hkMemoryAllocator& get(const void*) const { return DAT_14382a4c8; }
};

template <class Ops, class A>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const throw();
    Dummy* findKey(hkUlong key) const throw();
    hkBool isValid(Dummy* it) const throw();
    hkUlong getKey(Dummy* it) const throw();
    void insert(hkUlong key, hkUlong val) throw();

    hkUlong m_mapState[3];
};

class ErrOut
{
public:
    __forceinline ErrOut(void* stream) throw() : m_stream(stream) {}
    __forceinline ErrOut operator<<(const char* s) throw() { return ErrOut(FUN_14174d030(m_stream, s)); }
    void* m_stream;
};

class ErrBuf
{
public:
    __forceinline ErrBuf(void* buf, int size) throw() { FUN_1416de070(this, buf, size); }
    __forceinline ~ErrBuf() throw() { FUN_1416de130(this); }
    __forceinline ErrOut operator<<(const char* s) throw() { return ErrOut(FUN_14174d030(this, s)); }
    char m_data[0x20];
};

class hkbScriptAssetLoader;

class hkbScriptAssetLoader;

class hkbScriptAssetLoader : public hkReferencedObject
{
public:
    struct ScriptEntry
    {
        ScriptEntry(const hkStringPtr& filePath, int contentBufferSize) throw();
        __forceinline void* operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(ScriptEntry)); }
        __forceinline void operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ScriptEntry)); }

        bool m_precompiled;
        hkArray<char> m_content;
        hkStringPtr m_filePath;
    };

    virtual ~hkbScriptAssetLoader();
    virtual void loadScript(const char* fullPath, bool forceLoad = false);
    virtual void clearEntries();

    bool m_precompileScripts;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_scriptEntries;
};


// src: PC_PDB_2019 0x141a5dbe0
void hkbScriptAssetLoader::loadScript(const char* fullPath, bool forceLoad)
{
    ScriptEntry* entry = reinterpret_cast<ScriptEntry*>(m_scriptEntries.getWithDefault(reinterpret_cast<hkUlong>(fullPath), 0));
    if (entry && !forceLoad)
    {
        return;
    }

    hkArray<char, ScriptTempAllocator> buffer;
    bool failed;
    {
        char loadUtil[0x20];
        failed = !FUN_141a823a0(FUN_141a82270(loadUtil, fullPath), &buffer);
        FUN_141a82330(loadUtil);
    }
    if (failed)
    {
        char assertBuf[512];
        ErrBuf ostr(assertBuf, sizeof(assertBuf));
        ostr << "Could not load script file: " << fullPath << " Skipped.";
        FUN_1416ddfb0(0x49084017, assertBuf, "Utils\\hkbScriptAssetLoader.cpp", 46);
    }
    else
    {
        if (!entry)
        {
            entry = new ScriptEntry(fullPath, 0);
            Dummy* it = m_scriptEntries.findKey(reinterpret_cast<hkUlong>(fullPath));
            hkBool valid = m_scriptEntries.isValid(it);
            if (!valid)
            {
                m_scriptEntries.insert(reinterpret_cast<hkUlong>(hkString::strDup(fullPath, hkContainerHeapAllocator::s_alloc)), reinterpret_cast<hkUlong>(entry));
            }
            else
            {
                m_scriptEntries.getKey(it);
                FUN_1417c93d0(&m_scriptEntries, it, reinterpret_cast<hkUlong>(entry));
            }
        }
        else
        {
            entry->m_content.clearAndDeallocate();
        }
        entry->m_content._append(hkContainerHeapAllocator::s_alloc, buffer.begin(), buffer.getSize());
    }
}
}   // namespace f4m_141a5dbe0
