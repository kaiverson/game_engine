#ifndef MESH_FILTER_HPP
#define MESH_FILTER_HPP

#include "components/component.hpp"
#include "mesh.hpp"

class MeshFilter : public Component {
    SerializeClass(MeshFilter, Component);

public:
    // getters/setters
    obj_ptr<Mesh> mesh() const; // Look closely at the doc to see what the behavior of this property is.
    void set_mesh(obj_ptr<Mesh> mesh);
    obj_ptr<Mesh> shared_mesh();
    void set_shared_mesh(obj_ptr<Mesh> shared_mesh);

private:
    // serialized fields

private:
    // non-serialized fields

};

#endif /* MESH_FILTER_HPP */