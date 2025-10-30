#ifndef GAME_OBJECT_UTILITY_HPP
#define GAME_OBJECT_UTILITY_HPP

#include <cinttypes>
#include <vector>

#include "object.hpp"

class GameObject;
class Transform;

enum class StaticEditorFlags;

inline StaticEditorFlags operator|(StaticEditorFlags a, StaticEditorFlags b);
inline StaticEditorFlags& operator|=(StaticEditorFlags& a, StaticEditorFlags b);
inline bool has_flag(StaticEditorFlags flags, StaticEditorFlags test);


namespace GameObjectUtility {

    /**
     * Returns true if the passed in StaticEditorFlags are set on the GameObject specified.
     */
    static bool are_static_editor_flags_set(GameObject go, StaticEditorFlags flags);

    static obj_ptr<GameObject> duplicate_game_object(obj_ptr<GameObject> game_object);

    static std::vector<obj_ptr<GameObject>> duplicate_game_objects(std::vector<obj_ptr<GameObject>> game_objects);

    static void ensure_unique_name_for_sibling(GameObject self);

    static int get_mono_behaviors_with_missing_script_count(GameObject go);

    static StaticEditorFlags get_static_editor_flags(GameObject go);

    static std::string get_unique_name_for_sibling(Transform parent, std::string name);

    static uint64_t modify_mask_if_game_object_is_hidden_for_prefab_mode_in_context(uint64_t scene_culling_mask, GameObject game_object);

    static int remove_mono_behaviors_with_missing_script(GameObject go);

    static void set_parent_and_align(obj_ptr<GameObject> child, obj_ptr<GameObject> parent);

    static void set_static_editor_flags(obj_ptr<GameObject> go, StaticEditorFlags flags);
}









enum class StaticEditorFlags {
    Nothing = 0,
    ContributeGI = 1 << 0,
    OccluderStatic = 1 << 1,
    OccludeeStatic = 1 << 2,
    BatchingStatic = 1 << 3,
    ReflectionProbeStatic = 1 << 4,

    Everything = ContributeGI | OccluderStatic | OccludeeStatic | 
                 BatchingStatic | ReflectionProbeStatic
};

inline StaticEditorFlags operator|(StaticEditorFlags a, StaticEditorFlags b) {
    return static_cast<StaticEditorFlags>(
        static_cast<unsigned int>(a) | static_cast<unsigned int>(b)
    );
}

inline StaticEditorFlags& operator|=(StaticEditorFlags& a, StaticEditorFlags b) {
    a = a | b;
    return a;
}

inline bool has_flag(StaticEditorFlags flags, StaticEditorFlags test) {
    return (static_cast<unsigned int>(flags) & static_cast<unsigned int>(test)) != 0;
}

#endif /* GAME_OBJECT_UTILITY_HPP */