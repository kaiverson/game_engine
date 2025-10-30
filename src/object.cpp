#include "object.hpp"
// #include "game_object.hpp"

Object::Object(const std::string& name, HideFlags hide_flags, ctor_key key) 
    : m_name(std::move(name)), 
      m_object_hide_flags(hide_flags), 
      m_instance_id(key.instance_id) 
{}

Object::Object(const std::string& name, ctor_key key) 
    : m_name(std::move(name)), 
      m_object_hide_flags(HideFlags::None), 
      m_instance_id(key.instance_id) 
{}

Object::~Object() {
    // auto& vec = s_instance_registry[typeid(*this)];
    // vec.erase(
    //     std::remove_if(
    //         vec.begin(), 
    //         vec.end(),
    //         [this](const std::shared_ptr<Object>& o) { return o.get() == this; }
    //     ), 
    //     vec.end()
    // );
}


// static obj_ptr<GameObject> instantiate(const obj_ptr<GameObject>& original, const TransformComponent& parent) {
//     auto clone = obj_registry::instance().instantiate_obj<GameObject>(original);
//     // TODO: Make clone GameObject actually good and THEN talk to me.
//     return clone;
// }

void obj_deleter::operator()(Object* p) const {
    delete p;
}

void Object::reset(bool keep_persistent) {
    // if (!keep_persistent) {
    //     s_instance_registry.clear();
    //     return;
    // }

    // for (auto& [type, vec] : s_instance_registry) {
    //     vec.erase(std::remove_if(vec.begin(), vec.end(),
    //         [](const std::shared_ptr<Object>& o) {
    //             return !((static_cast<int>(o->hide_flags) & static_cast<int>(HideFlags::DontUnloadUnusedAsset)));
    //         }), vec.end()
    //     );
    // }
}


// const bool Object::__reflected__ = [](){
//     Object::__register_reflect_type__();
//     return true;
// }();
// void Object::__register_reflect_type__()
// {
//     auto& reg = get_type_registry();
//     auto& info = reg[std::type_index(typeid(Object))];
//     info.name = "Object";
// }
