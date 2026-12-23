#include <string.h>

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* pnode) : pNode(pnode) {
        ++pNode->RefCount;
    }
    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
    ASString& operator=(const ASString& src) {
        ++src.pNode->RefCount;
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
        pNode = src.pNode;
        return *this;
    }
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long strFlags);
    ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

struct MovieImpl_142258ce0 {
    char pad00[0x3120];
    int DeviceOrientation; // +0x3120
};

struct MovieRoot_142258ce0 {
    char pad00[0x10];
    MovieImpl_142258ce0* pMovieImpl; // +0x10
};

struct StringMgrHolder_142258ce0 {
    char pad00[0x208];
    ASStringManager* pStringManager; // +0x208
};

struct VM_142258ce0 {
    char pad00[0x10];
    StringMgrHolder_142258ce0* pHolder; // +0x10
    char pad18[0x2B8];
    MovieRoot_142258ce0* pMovieRoot;    // +0x2D0
};

struct Traits_142258ce0 {
    char pad00[0x80];
    VM_142258ce0* pVM; // +0x80
};

struct Stage_142258ce0 {
    char pad00[0x28];
    Traits_142258ce0* pTraits; // +0x28

    void deviceOrientationGet_142258ce0(ASString& result);
};

void Stage_142258ce0::deviceOrientationGet_142258ce0(ASString& result) {
    VM_142258ce0* vm = pTraits->pVM;
    const char* s;
    switch (vm->pMovieRoot->pMovieImpl->DeviceOrientation) {
    case 0:
        s = "default";
        break;
    case 1:
        s = "rotatedLeft";
        break;
    case 2:
        s = "rotatedRight";
        break;
    case 3:
        s = "upsideDown";
        break;
    default:
        s = "unknown";
        break;
    }
    result = vm->pHolder->pStringManager->CreateConstString(s);
}

}
}
