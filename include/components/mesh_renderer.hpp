#ifndef MESH_RENDERER_HPP
#define MESH_RENDERER_HPP

#include "mesh.hpp"
#include "renderer.hpp"

#include <cinttypes>

class MeshRenderer : public Renderer {
    SerializeClass(MeshRenderer, Renderer);
    // TODO: add a macro that requires another component on the game object to exist to have this exist.

public:
    // Properties
    obj_ptr<Mesh> additional_vertex_streams();
    void set_additional_vertex_streams(obj_ptr<Mesh> additional_vertex_streams);
    obj_ptr<Mesh> enlighten_vertex_stream();
    void set_enlighten_vertex_stream(obj_ptr<Mesh> enlighten_vertex_stream);
    uint16_t global_illumination_mesh_LOD();
    void set_global_illumination_mesh_LOD(uint16_t global_illumination_mesh_LOD);
    // ReceiveGI receive_GI();
    // void set_receive_GI(ReceiveGI receive_GI);
    float scale_in_lightmap();
    void set_scale_in_lightmap(float scale_in_lightmap);
    bool stitch_lightmap_seams();
    void set_stitch_lightmap_seams(bool stitch_lightmap_seams);
    int sub_mesh_start_index();

private:
    // serialized fields

private:
    // non-serialized fields

};

#endif /* MESH_RENDERER_HPP */