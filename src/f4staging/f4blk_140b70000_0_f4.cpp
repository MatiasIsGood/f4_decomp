// src/f4staging/f4blk_140b70000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140b70130
namespace f4m_140b70130 {
namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420a8060
                bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
            };

            enum {
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value() : objectInterface(0), type(0) {}
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool GetMember(const char* name, Value* member) const
            {
                return objectInterface->GetMember(value.data, name, member, IsDisplayObject());
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    void* data;
};

// src: PC_PDB_2019
class ScrapHeap;

// src: PC_PDB_2019
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    ScrapHeap* heap;    // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }

    T* ptr;
};

// src: PC_PDB_2019
template <class T>
class BSScrapArray {
public:
    BSScrapArray()
    {
        FUN_141b10d00(&base);
    }
    ~BSScrapArray()
    {
        T* items = static_cast<T*>(allocator.data);
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(base.size == 0 ? 0 : static_cast<T*>(allocator.data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size); }

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: PC_PDB_2019
class BSSystemFile {
public:
    // src: PC_PDB_2019
    enum AccessMode {
        kAccessRead = 0
    };
    // src: PC_PDB_2019
    enum OpenMode {
        kOpenDefault = 0
    };

    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// src: PC_PDB_2019
class BSSystemFileStorage {
public:
    // src: PC_PDB_2019 0x141b62a60
    BSSystemFileStorage(const char* path, BSSystemFile::AccessMode accessMode, BSSystemFile::OpenMode openMode);
    // src: PC_PDB_2019 0x141b62ae0
    virtual ~BSSystemFileStorage();
    // src: PC_PDB_2019 0x141b62b10
    bool IsGood() const;

    uint32_t unk08;     // 08
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    BSSystemFile file;  // 20
    uint64_t unk30;     // 30
};

namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 0x140b64670
    void GetPluginFilesFromManifest(const BSSystemFileStorage& storage, BSScrapArray<BSFixedString>& plugins);
}

namespace ModManager {
    // src: PC_PDB_2019 0x140b687d0
    void AddModDataToPluginArray(const char* pluginName, Scaleform::GFx::Value& pluginArray);
}

extern Scaleform::GFx::Value DAT_145a67ac0;
extern Scaleform::GFx::Value DAT_145a67ae0;

// The name buffer a manifest scan fills with the mod name of each file it visits.
struct ManifestScan {
    char* modName;  // 00
};

// For a "<dir>/<mod>-<suffix>.manifest" file, finds the mod's plugin array in the menu data and adds the
// manifest's plugin files to it.
uint32_t FUN_140b70130(ManifestScan* scan, const char* path)
{
    Scaleform::GFx::Value pluginArray;
    const char* fileName = strrchr(path, '/') + 1;
    const char* dash = strrchr(path, '-');
    const char* extension = strrchr(path, '.');
    memset(scan->modName, 0, 260);
    if (dash && extension && !_stricmp(extension, ".manifest")) {
        size_t length = dash - fileName;
        strncpy_s(scan->modName, length + 1, fileName, length);
        if (DAT_145a67ac0.GetMember(scan->modName, &pluginArray) ||
            DAT_145a67ae0.GetMember(scan->modName, &pluginArray)) {
            BSSystemFileStorage storage(path, BSSystemFile::kAccessRead, BSSystemFile::kOpenDefault);
            if (storage.IsGood()) {
                BSScrapArray<BSFixedString> plugins;
                ModManagerPluginUtility::GetPluginFilesFromManifest(storage, plugins);
                for (BSFixedString& plugin : plugins) {
                    ModManager::AddModDataToPluginArray(plugin.QString(), pluginArray);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b70130
