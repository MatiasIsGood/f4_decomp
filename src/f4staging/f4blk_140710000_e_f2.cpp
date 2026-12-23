// src/f4staging/f4blk_140710000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14071e0c0
namespace f4m_14071e0c0 {
// src: STRING, package object category names
enum PackageObjectType : unsigned {
    None = 0,
    Activators = 1,
    Armor = 2,
    Books = 3,
    Containers = 4,
    Doors = 5,
    Ingredients = 6,
    Lights = 7,
    Miscellaneous = 8,
    Flora = 9,
    Furniture = 10,
    AnyWeapon = 11,
    Ammo = 12,
    Keys = 13,
    Alchemy = 14,
    Food = 15,
    Clothing = 16,
    Wearable = 17,
    NoWeapon = 18,
    MeleeWeapons = 19,
    RangedWeapons = 20,
    AnySpell = 21,
    TargetSpells = 22,
    TouchSpells = 23,
    SelfSpells = 24,
    Actors = 25,
    Beds = 26,
    Chairs = 27,
    Shouts = 28,
    HeadtrackMarkers = 29
};

// src: modding community
enum class FormType : unsigned char {
    Activator = 27,
    Armor = 29,
    Book = 30,
    Container = 31,
    Door = 32,
    Ingredient = 33,
    Light = 34,
    MiscItem = 35,
    Static = 36,
    Tree = 40,
    Flora = 41,
    Furniture = 42,
    Weapon = 43,
    Ammo = 44,
    NPC = 45,
    Key = 47,
    Alchemy = 48,
    Terminal = 55,
    Shout = 123,
    ConstructibleObject = 143
};

struct TESForm;
struct FormMethods {
    void *baseOperations[31];
    bool (*IsHeadtrackMarker)(const TESForm *);
    void *formOperations[75];
    int (*GetDelivery)(const TESForm *);
    void *itemOperations[5];
    bool (*IsFood)(const TESForm *);
};
struct TESForm {
    FormMethods *methods;
    void *sourceFiles;
    unsigned flags;
    unsigned formID;
    unsigned short gameFlags;
    FormType formType;
};
struct TESObjectTREE : TESForm {
    char objectData[0xc8 - sizeof(TESForm)];
    TESForm *produceItem;
};
struct TESObjectARMO : TESForm {
    char armorData[0x2a4 - sizeof(TESForm)];
    unsigned short rating;
};
struct TESObjectWEAP : TESForm {
    char weaponData[0x2cf - sizeof(TESForm)];
    enum Kind : signed char {
        None = -1,
        HandToHand,
        OneHandSword,
        OneHandDagger,
        OneHandAxe,
        OneHandMace,
        TwoHandSword,
        TwoHandAxe,
        Bow,
        Staff,
        Gun
    };
    Kind weaponType;
};
extern bool FUN_140154ee0(const TESForm *);
extern bool FUN_140315110(const TESForm *);
extern bool FUN_1403150f0(const TESForm *);

bool FUN_14071e0c0(const TESForm *form, PackageObjectType category) {
    bool matches = false;
    if (form && category != None) {
        bool matchesActivator = false;
        switch (form->formType) {
        case FormType::Activator:
            if (category == Activators ||
                (category == HeadtrackMarkers && form->methods->IsHeadtrackMarker(form)))
                matchesActivator = true;
            break;
        case FormType::Static:
            if (category == HeadtrackMarkers && form->methods->IsHeadtrackMarker(form))
                matches = true;
            break;
        case FormType::Book:
            if (category == Books)
                matches = true;
            break;
        case FormType::Container:
            if (category == Containers)
                matches = true;
            break;
        case FormType::Door:
            if (category == Doors)
                matches = true;
            break;
        case FormType::Light:
            if (category == Lights)
                matches = true;
            break;
        case FormType::MiscItem:
        case FormType::ConstructibleObject:
            if (category == Miscellaneous)
                matches = true;
            break;
        case FormType::Tree:
            if (static_cast<const TESObjectTREE *>(form)->produceItem && category == Flora)
                matches = true;
            break;
        case FormType::Flora:
            if (category == Flora)
                matches = true;
            break;
        case FormType::Furniture:
        case FormType::Terminal:
            if (category == Furniture || (category == Beds && FUN_140315110(form)) ||
                (category == Chairs && FUN_1403150f0(form)))
                matches = true;
            break;
        case FormType::NPC:
            if (category == Actors)
                matches = true;
            break;
        case FormType::Key:
            if (category == Keys)
                matches = true;
            break;
        case FormType::Alchemy:
            if (category == Alchemy || (category == Food && form->methods->IsFood(form)))
                matches = true;
            break;
        case FormType::Ingredient:
            if (category == Ingredients || (category == Food && form->methods->IsFood(form)))
                matches = true;
            break;
        case FormType::Armor:
            switch (category) {
            case Armor:
                matches =
                    static_cast<float>(static_cast<const TESObjectARMO *>(form)->rating) > 0.0f;
                break;
            case Clothing:
                matches =
                    static_cast<float>(static_cast<const TESObjectARMO *>(form)->rating) == 0.0f;
                break;
            case Wearable:
                matches = true;
                break;
            }
            break;
        case FormType::Weapon:
            if (category == AnyWeapon || category == Wearable)
                matches = true;
            else if (category == MeleeWeapons || category == RangedWeapons) {
                const TESObjectWEAP *weapon = static_cast<const TESObjectWEAP *>(form);
                int type = weapon->weaponType;
                if (type >= TESObjectWEAP::None && type <= TESObjectWEAP::TwoHandAxe &&
                    category == MeleeWeapons)
                    matches = true;
                else {
                    switch (weapon->weaponType) {
                    case TESObjectWEAP::Bow:
                    case TESObjectWEAP::Staff:
                    case TESObjectWEAP::Gun:
                        if (category == RangedWeapons)
                            matches = true;
                        break;
                    }
                }
            }
            break;
        case FormType::Ammo:
            if (category == Ammo || category == Wearable)
                matches = true;
            break;
        case FormType::Shout:
            matches = category == Shouts;
            break;
        default:
            if (FUN_140154ee0(form)) {
                if (category == AnySpell)
                    matches = true;
                else if (category >= TargetSpells && category <= SelfSpells) {
                    switch (category) {
                    case TargetSpells:
                        if (form->methods->GetDelivery(form) == 2)
                            matches = true;
                        break;
                    case TouchSpells:
                        if (form->methods->GetDelivery(form) == 1)
                            matches = true;
                        break;
                    case SelfSpells:
                        if (form->methods->GetDelivery(form) == 0)
                            matches = true;
                        break;
                    }
                }
            }
            break;
        }
        if (matchesActivator)
            matches = true;
    }
    return matches;
}
}   // namespace f4m_14071e0c0

// @f4 0x14071ec30
namespace f4m_14071ec30 {
// src: PC_PDB_2019 0x14071ec30
bool TestHour(float startHour, int durationMinutes, float currentHour)
{
    const float endHour = startHour + durationMinutes * (1.0f / 60.0f);
    if (currentHour == startHour)
        return true;
    if (endHour >= 24.0f) {
        if (currentHour > startHour || currentHour < endHour - 24.0f) {
            if (currentHour < endHour)
                return true;
        }
    } else if (currentHour > startHour && currentHour < endHour) {
        return true;
    }
    return false;
}
}   // namespace f4m_14071ec30
