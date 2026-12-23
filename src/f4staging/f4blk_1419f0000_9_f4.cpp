// src/f4staging/f4blk_1419f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f99b0
namespace f4m_1419f99b0 {
// src: PC_PDB_2019 0x1419f99b0 (hkbLuaBase::hklua_hkbPrint, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding for print(): converts every argument with the global tostring, joins them with tabs and reports the
// line through the Havok error/report stream.

namespace hkbInternal
{
    struct lua_State;

    int lua_gettop(lua_State* L);
    void lua_getglobal(lua_State* L, const char* name);
    void lua_rawget(lua_State* L, int index);
    const char* lua_tostring(lua_State* L, int index);
    void lua_pop(lua_State* L, int n);
}

// hkbInternal::lua_call (src: PC_PDB_2019), not bound in the shared symbol map.
void FUN_141a03200(hkbInternal::lua_State* L, int numArgs, int numResults);

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

// hkContainerTempAllocator::s_alloc.  src: Havok (vtable ??_7Allocator@hkContainerTempAllocator@@6B@)
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;

inline hkMemoryAllocator& hkContainerTempAllocator::get()
{
    return DAT_14382a4c8;
}

// src: Havok (hkStringBuf, an hkInplaceArray<char, 128, hkContainerTempAllocator>)
class hkStringBuf
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkStringBuf()
    {
        m_data = m_storage;
        m_capacityAndFlags = 128 | DONT_DEALLOCATE_FLAG;
        m_size = 1;
        m_storage[0] = 0;
    }

    ~hkStringBuf()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkContainerTempAllocator::get().bufFree(m_data, m_capacityAndFlags & CAPACITY_MASK);
        }
    }

    const char* cString() const { return m_data; }

    hkStringBuf& operator+=(const char* other);

    char* m_data;               // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
    char m_storage[128];        // 10
};

// src: Havok (hkOstream)
class hkOstream
{
public:
    virtual ~hkOstream();

    hkOstream& operator<<(const char* str);

    int m_memSizeAndRefCount;   // 08 hkReferencedObject
    void* m_writer;             // 10 hkRefPtr<hkStreamWriter>
};

// src: Havok (hkErrStream)
class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

// src: Havok (hkError)
class hkError
{
public:
    static int messageReport(int id, const char* description, const char* file, int line);
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbPrint(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
};

int hkbLuaBase::hklua_hkbPrint(hkbInternal::lua_State* L)
{
    int numArgs = hkbInternal::lua_gettop(L);
    hkbInternal::lua_getglobal(L, "tostring");

    hkStringBuf buf;
    for (int i = 1; i <= numArgs; i++)
    {
        hkbInternal::lua_rawget(L, -1);
        hkbInternal::lua_rawget(L, i);
        FUN_141a03200(L, 1, 1);
        const char* s = hkbInternal::lua_tostring(L, -1);
        hklua_error(L, s != 0, "\"tostring\" must return a string to \"print\"");
        if (i > 1)
        {
            buf += "\t";
        }
        buf += s;
        hkbInternal::lua_pop(L, 1);
    }

    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << buf.cString();
        hkError::messageReport(-1, reportBuf, "Generator\\Script\\Lua\\hkbLuaBase.cpp", 2309);
    }
    return 0;
}
}   // namespace f4m_1419f99b0

// @f4 0x1419f9f30
namespace f4m_1419f9f30 {
namespace hkbInternal
{
struct lua_State;
const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
int lua_gettop(lua_State* L);
}

class hkbCharacter;
template <typename V, typename Allocator> class hkStringMap;

class hkbProjectAssetManager
{
public:
    void loadAnimations(hkbCharacter& character, const hkArrayBase<const char*>* animationNames,
                        const hkStringMap<int, hkContainerHeapAllocator>* animationIndices,
                        const hkArrayBase<hkbCharacter*>* characters);
};

class hkbCharacter
{
public:
    char m_reserved[0xc8];
    hkbProjectAssetManager* m_assetManager;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static bool isGenerating(const LuaOptions* options);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static int hklua_hkbLoadAnimationAssets(hkbInternal::lua_State* L);
};

extern const char DAT_142df3d88[];

// src: PC_PDB_2019 0x1419f9f30
int hkbLuaBase::hklua_hkbLoadAnimationAssets(hkbInternal::lua_State* L)
{
    hklua_error(L, !isGenerating(getOptions(L)), DAT_142df3d88);

    int numArgs = hkbInternal::lua_gettop(L);
    hkLocalArray<const char*> assetsToLoad(numArgs == 0 ? 1 : numArgs);
    for (int i = 0; i < numArgs; i++)
    {
        assetsToLoad.pushBack(hkbInternal::luaL_checklstring(L, i + 1, 0));
    }

    const hkbCharacter* character = accessCharacter(L, getOptions(L));
    hkbProjectAssetManager* manager = character->m_assetManager;
    if (manager)
    {
        if (assetsToLoad.getSize() > 0)
            manager->loadAnimations(const_cast<hkbCharacter&>(*character), &assetsToLoad, 0, 0);
        else if (numArgs == 0)
            manager->loadAnimations(const_cast<hkbCharacter&>(*character), 0, 0, 0);
    }
    return 0;
}
}   // namespace f4m_1419f9f30
