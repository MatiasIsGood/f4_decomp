#include "BSTArray.h"
#include <new>
#include <string>

extern void FUN_1409ff0a0(std::string *self, std::string &&right);

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_140261de0(std::string *, size_t, size_t);
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];

inline void operator delete(void *block) throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

namespace std {
template <> inline void string::_Copy(size_t capacity, size_t oldLength) {
  FUN_140261de0(this, capacity, oldLength);
}
}


class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char *);
    ~BSFixedString();
    BSFixedString &operator=(const BSFixedString &);
    BSFixedString &operator=(BSFixedString &&);
    const char *data;
};
struct KeyFunctor {
    const void *const *vtable;
    BSTArrayHeapAllocator *allocator;
};
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned Add(const T &);
};
enum INPUT_DEVICE { kKeyboard };
namespace UserEvents { enum INPUT_CONTEXT_ID { kGameplay }; }

class ControlMap {
public:
    struct LinkedMapping {
        BSFixedString linkedMappingName;
        UserEvents::INPUT_CONTEXT_ID linkedMappingContext;
        INPUT_DEVICE device;
        UserEvents::INPUT_CONTEXT_ID linkFromContext;
        BSFixedString linkFromName;
    };
    char singleton;
    void *pControlMapA[33];
    BSTArray<LinkedMapping> LinkedMappingsA;
protected:
    void AddToLinkedMappings(BSTArray<int> &, const BSFixedString &, UserEvents::INPUT_CONTEXT_ID, INPUT_DEVICE, const char *);
};

// src: PC_PDB_2019 0x141b29370
void ControlMap::AddToLinkedMappings(BSTArray<int> &arInputKeyArray, const BSFixedString &arLinkedMappingName,
                                     UserEvents::INPUT_CONTEXT_ID aeLinkedMappingContext, INPUT_DEVICE aeDevice,
                                     const char *astrLinkFrom) {
    std::string parseString(astrLinkFrom);
    while (!parseString.empty()) {
        std::string contextEntry;
        std::string linkFromName;
        size_t pos = parseString.find(',');
        LinkedMapping newLink;
        contextEntry = parseString.substr(1);
        if (pos != std::string::npos) {
            linkFromName = parseString.substr(1, pos - 1);
            parseString = parseString.substr(pos + 1);
        } else {
            {
                std::string name = parseString.substr(1);
                linkFromName._Tidy(true);
                FUN_1409ff0a0(&linkFromName, std::move(name));
            }
            parseString.clear();
        }
        newLink.linkedMappingName = arLinkedMappingName;
        newLink.linkedMappingContext = aeLinkedMappingContext;
        newLink.device = aeDevice;
        newLink.linkFromContext = UserEvents::kGameplay;
        newLink.linkFromName = BSFixedString(linkFromName.c_str());
        LinkedMappingsA.Add(newLink);
        KeyFunctor functor = {DAT_142c4a948, &arInputKeyArray};
        unsigned index = arInputKeyArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                                          arInputKeyArray.capacity, sizeof(int));
        functor.vtable = DAT_142c496c8;
        new (static_cast<int *>(arInputKeyArray.data) + index) int(0x7fffffff);
    }
}
