#ifndef BEHAVIOR_HPP
#define BEHAVIOR_HPP

#include "components/component.hpp"
#include "game_object.hpp"

class Behavior : public Component {
public: 

public: 
    inline bool enabled() const noexcept { return m_enabled; }
    inline void set_enabled(bool enabled) noexcept { m_enabled = enabled; }
    inline bool is_active_and_enabled() const noexcept { return m_enabled && game_object() && game_object()->is_active(); }
    

private:
    bool m_enabled = true;


};

#endif /* BEHAVIOR_HPP */