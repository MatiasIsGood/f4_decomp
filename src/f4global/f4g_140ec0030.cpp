#include "f4_common.h"

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

private:
    const char* data;
};

bool operator==(const BSFixedString&, const char*);
extern "C" const char DAT_142c4bb83[];

template <unsigned int N> class BSStaticStringT {
public:
    BSStaticStringT() : data(nullptr), length(0) {}
    const char* c_str() const { return data ? data : DAT_142c4bb83; }

private:
    char buffer[N];
    const char* data;
    unsigned int length;
};

namespace FilePathUtilities {
bool SplitPath(const char*, BSStaticStringT<260>&, BSStaticStringT<260>&);
bool SplitExt(const char*, BSStaticStringT<260>&, BSStaticStringT<260>&);
}

class PlayerCharacter;
class BShkbAnimationGraph {
    friend class PlayerCharacter;
    const BSFixedString& GetProjectNameImpl() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

typedef BSTSmartPointer<BShkbAnimationGraph> GraphPtr;

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formAndReferenceData[0x40];
};

class IAnimationGraphManagerHolder {
protected:
    virtual bool InitializeAnimationGraphVariables(const GraphPtr&) const;
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
protected:
    bool InitializeAnimationGraphVariables(const GraphPtr&) const override;
};

class PlayerCharacter : public Actor {
protected:
    bool InitializeAnimationGraphVariables(const GraphPtr& graph) const override;
};

namespace BGSAnimationSystemUtils {
const char* GetProjectForActor(const Actor&);
}

namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char*, BSFixedString&);
}

extern "C" {
extern const BSFixedString DAT_1458d5040;
extern const BSFixedString DAT_1458d5048;
extern const BSFixedString DAT_1458d5050;
extern const BSFixedString DAT_1458d5068;
bool FUN_141626a00(BShkbAnimationGraph*, const BSFixedString&, bool);
bool FUN_141626a20(BShkbAnimationGraph*, const BSFixedString&, int);
}

// src: PC_PDB_2019 0x140ec0030
bool PlayerCharacter::InitializeAnimationGraphVariables(const GraphPtr& graph) const
{
    Actor::InitializeAnimationGraphVariables(graph);
    if (graph.get()) {
        FUN_141626a00(graph.get(), DAT_1458d5040, true);
        FUN_141626a00(graph.get(), DAT_1458d5048, false);
        FUN_141626a20(graph.get(), DAT_1458d5050, 1);

        BSStaticStringT<260> projectName;
        BSStaticStringT<260> unusedPathPart;
        BSFixedString firstPersonProject;
        if (AnimationSystemUtils::GetPotentialFirstPersonProject(BGSAnimationSystemUtils::GetProjectForActor(*this),
                                                               firstPersonProject) &&
            FilePathUtilities::SplitPath(firstPersonProject.QString(), unusedPathPart, projectName) &&
            FilePathUtilities::SplitExt(projectName.c_str(), projectName, unusedPathPart) &&
            graph->GetProjectNameImpl() == projectName.c_str()) {
            FUN_141626a00(graph.get(), DAT_1458d5068, true);
        }
        return true;
    }
    return false;
}
