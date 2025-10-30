#ifndef MESH_HPP
#define MESH_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <vector>
#include <iostream>
#include <memory>
#include <string>
#include <exception>

#include "bounds.hpp"
#include "graphics_buffer.hpp"
#include "color.hpp"
#include "enumeration.hpp"
#include "object.hpp"

// class Mesh : public Object {
// private:

//     struct Vertex {
//         glm::vec3 position;
//         glm::vec3 normal;
//         glm::vec4 tangent;
//         glm::vec2 uv0;
//         glm::vec2 uv1;
//     };

//     struct Submesh {
//         GLuint index_offset;
//         GLuint index_count;
//     };

//     std::vector<Vertex> vertices;
//     std::vector<GLuint> indices;
//     std::vector<Submesh> submeshes;

//     GLuint vao = 0;
//     GLuint vbo = 0;
//     GLuint ebo = 0;

//     bool is_uploaded = false;

// public:
//     Mesh(std::string name, ctor_key key);
//     void set_vertices(const std::vector<Vertex> &vertices);
//     void set_indices(const std::vector<GLuint> &indices);
//     bool add_submesh(GLuint index_offset, GLuint index_count);
//     BoundingBox get_bounding_box();
//     void upload_to_GPU();
//     bool bind() const;
//     bool draw_submesh(size_t submesh_index) const;
//     size_t get_submesh_count() const { return submeshes.size(); }
//     ~Mesh();

//     bool load(const std::string &path);
// };

namespace Rendering {
enum class IndexFormat {
    UInt16,
    UInt32,
};

enum class VertexAttribute {
    Position,
    Normal, 
    Tangent,
    Color,
    TexCoord0,
    TexCoord1,
    TexCoord2,
    TexCoord3,
    TexCoord4,
    TexCoord5,
    TexCoord6,
    TexCoord7,
    BlendWeight,
    BlendIndices
};

enum class VertexAttributeFormat {
    Float32,
    Float16,
    UNorm8,
    SNorm8,
    UNorm16,
    SNorm16,
    UInt8,
    SInt8,
    Uint16,
    SInt16,
    UInt32,
    SInt32,
};

enum class MeshUpdateFlags {
    Default, 
    DontValidateIndices,
    DontResetBoneBounds, 
    DontNotifyMeshUsers,
    DontRecalculateBounds,
    DontValidateLodRanges,
};

enum class BlendShapeBufferLayout {
    PerShape,
    PerVertex,
};

struct VertexAttributeDescriptor {
public:
    VertexAttributeDescriptor(Rendering::VertexAttribute attribute, int dimension, Rendering::VertexAttributeFormat format, int stream = 0) 
        : attribute(attribute), dimension(dimension), format(format), stream(stream) {}

    Rendering::VertexAttribute attribute;
    int dimension;
    Rendering::VertexAttributeFormat format;
    int stream;
};
}

enum class MeshTopology {
    Triangles,
    Quads,
    Lines,
    LineStrip,
    Points,
};

/**
 * This struct represents the parameters the Game Engine uses to calculate which Mesh LOD level to select.
 * It contains the lod_bias, and lod_slope properties, which scale logarithmically using screen space pixel area.
 */
struct LodSelectionCurve {
public: 
    bool is_valid() const { return m_lod_slope > 0.0001f; }

public:
    float lod_bias() const { return m_lod_bias; }
    void set_lod_bias(float lod_bias) { m_lod_bias = lod_bias; }
    float lod_slope() const { return m_lod_slope; }
    void set_lod_slope(float lod_slope) { m_lod_slope = lod_slope; }

private:
    float m_lod_bias;
    float m_lod_slope;
};

struct MeshLodRange {
public:
    MeshLodRange(uint32_t index_start, uint32_t index_count) : m_index_start(index_start), m_index_count(index_count) {}
    uint32_t index_start() const noexcept { return m_index_start; }
    void index_start(uint32_t index_start) noexcept { m_index_start = index_start; }
    uint32_t index_count() const noexcept { return m_index_start; }
    void index_count(uint32_t index_count) noexcept { m_index_count = index_count; }

private:
    uint32_t m_index_start;
    uint32_t m_index_count;
};


struct CombineInstance {
    // lightmap_scale_offset;
    // mesh
    // realtime_lightmap_scale_offset
    // submesh_index
    // transform
};


struct BlendShapeBufferRange {
    int end_index;
    int start_index;
};

struct BoneWeight {
    int bone_index0;
    int bone_index1;
    int bone_index2;
    int bone_index3;
    int weight0;
    int weight1;
    int weight2;
    int weight3;
};


struct BoneWeight1 {
    int bone_index;
    float weight;
};

enum class SkinWeights {
    None,
    OneBone,
    TwoBones,
    FourBones,
    Unlimited
};

namespace Rendering {
struct SubMeshDescriptor {
public:
    SubMeshDescriptor(int index_start, int index_count, MeshTopology topology)
        : m_index_start(index_start),
          m_index_count(index_count),
          m_topology(topology),
          m_base_vertex(0),
          m_first_vertex(0),
          m_vertex_count(0),
          m_bounds{}
    {}

    int base_vertex() const noexcept { return m_base_vertex; }
    void base_vertex(int base_vertex) noexcept { m_base_vertex = base_vertex; }

    Bounds bounds() const noexcept { return m_bounds; }
    void bounds(Bounds bounds) noexcept { m_bounds = bounds; }

    int first_vertex() const noexcept { return m_first_vertex; }
    void first_vertex(int first_vertex) noexcept { m_first_vertex = first_vertex; }

    int index_count() const noexcept { return m_index_count; }
    void index_count(int index_count) noexcept { m_index_count = index_count; }

    int index_start() const noexcept { return m_index_start; }
    void index_start(int index_start) noexcept { m_index_start = index_start; }

    MeshTopology topology() const noexcept { return m_topology; }
    void topology(MeshTopology topology) noexcept { m_topology = topology; }

    int vertex_count() const noexcept { return m_vertex_count; }
    void vertex_count(int vertex_count) noexcept { m_vertex_count = vertex_count; }

private:
    int m_index_start;
    int m_index_count;
    MeshTopology m_topology;

    int m_base_vertex;
    int m_first_vertex;
    int m_vertex_count;

    Bounds m_bounds;
};
}

/**
 * A struct containing Mesh data for Job System access.
 * 
 * Use a MeshData struct to access, process and create Meshes in the Job System. There are two
 * types of MeshData struct: read-only MeshData structs that allow read-only access to mesh data
 * from the Job System, and writable MeshData structs that allow you to create Meshes from the 
 * Job System
 */
struct MeshData {
public:
    void get_colors(std::vector<Color>& out_colors);
    // void get_colors(std::vector<Color32>& out_colors);
    template <typename T> std::vector<T> get_index_data();
    void get_indices(std::vector<uint16_t>& out_indices, int submesh, bool apply_base_vertex = true);
    void get_indices(std::vector<uint32_t>& out_indices, int submesh, bool apply_base_vertex = true);
    void get_indices(std::vector<uint16_t>& out_indices, int submesh, int meshlod, bool apply_base_vertex = true);
    void get_indices(std::vector<uint32_t>& out_indices, int submesh, int meshlod, bool apply_base_vertex = true);
    MeshLodRange get_lod(int submesh, int level);
    void get_normals(std::vector<glm::vec3>& out_normals);
    Rendering::SubMeshDescriptor get_submesh(int index);
    void get_tangents(std::vector<glm::vec4>& out_tangents);
    void get_uvs(int channel, std::vector<glm::vec2> out_uvs);
    void get_uvs(int channel, std::vector<glm::vec3> out_uvs);
    void get_uvs(int channel, std::vector<glm::vec4> out_uvs);
    int get_vertex_attribute_dimension(Rendering::VertexAttribute attr);
    Rendering::VertexAttributeFormat get_vertex_attribute_format(Rendering::VertexAttribute attr);
    int get_vertex_attribute_offset(Rendering::VertexAttribute attr);
    int get_vertex_attribute_stream(Rendering::VertexAttribute attr);
    int get_vertex_buffer_stride(int stream);
    template <typename T> std::vector<T> get_vertex_data(int stream = 0);
    void get_vertices(std::vector<glm::vec3>& out_vertices); 
    bool has_vertex_attribute(Rendering::VertexAttribute attr);
    void set_index_buffer_params(int index_count, Rendering::IndexFormat format);
    void set_lod(int submesh, int level, MeshLodRange level_range, Rendering::MeshUpdateFlags flags);
    void set_submesh(int index, Rendering::SubMeshDescriptor desc, Rendering::MeshUpdateFlags flags);
    void set_vertex_buffer_params(int vertex_count, const std::vector<Rendering::VertexAttributeDescriptor>& attributes);
    
public:
    Rendering::IndexFormat index_format();
    int lod_count();
    void set_lod_count(int lod_count);
    LodSelectionCurve lod_selection_curve();
    void set_lod_selection_curve(LodSelectionCurve lod_selection_curve);
    int submesh_count();
    void set_submesh_count(int submesh_count);
    int vertex_buffer_count();
    int vertex_count();

};

struct MeshDataArray {
public:
    MeshDataArray(const obj_ptr<Mesh>& mesh, bool a = false, bool b = false);
    MeshDataArray(const std::vector<obj_ptr<Mesh>>& meshes, bool a = false, bool b = false);
    MeshDataArray(int mesh_count);

    void dispose();

public:
    int length();
    void set_length();

private:
    Rendering::IndexFormat m_index_format;


};

class Mesh : public Object {
    SerializeClass(Mesh, Object);

public:
    using VertexAttribute = Rendering::VertexAttribute;

    Mesh(ctor_key key) : Object("New Mesh", key) {

    }
    Mesh(const std::string& name, ctor_key key) : Object(std::move(name), key) {
        
    }

private: 
    void create_mesh() {

    }

public: 
    static MeshDataArray acquire_read_only_mesh_data(const obj_ptr<Mesh>& mesh) {
        return MeshDataArray(mesh);
    }

    static MeshDataArray acquire_read_only_mesh_data(const std::vector<obj_ptr<Mesh>>& meshes) {
        return MeshDataArray(meshes);
    }

    static MeshDataArray allocate_writable_mesh_data(int mesh_count) {
        return MeshDataArray(mesh_count);
    }

    static MeshDataArray allocate_writable_mesh_data(const obj_ptr<Mesh>& mesh) {
        return MeshDataArray(mesh, true, true);
    }

    static MeshDataArray allocate_writable_mesh_data(const std::vector<obj_ptr<Mesh>>& meshes) {
        return MeshDataArray(meshes, true, true);
    }

    static void apply_and_dispose_writable_mesh_data(MeshDataArray data, obj_ptr<Mesh> mesh, Rendering::MeshUpdateFlags flags) {
        if (data.length() != 1)
            throw std::logic_error("MeshDataArray length must be 1 to apply to one mesh, was " + std::to_string(data.length()));

        data._apply_to_mesh_and_dispose(mesh, flags);
    }

    static void apply_and_dispose_writable_mesh_data(MeshDataArray data, const std::vector<obj_ptr<Mesh>>& meshes, Rendering::MeshUpdateFlags flags) {
        if (data.length() != meshes.size())
            throw std::logic_error("MeshDataArray length " + std::to_string(data.length()) + " must match destination meshes list length " + std::to_string(meshes.size()));
        
        data._apply_to_mesh_and_dispose(meshes, flags);
    }


public: 
    // === VERTICES ===
    void get_vertices(std::vector<glm::vec3>& vertices) {
        _get_list_for_channel(vertices, vertex_count(), VertexAttribute::Position, _default_dimension_for_channel(VertexAttribute::Position));
    }

    void set_vertices(const std::vector<glm::vec3>& in_vertices) {
        set_vertices(in_vertices, 0, in_vertices.size());
    }

    void set_vertices(const std::vector<glm::vec3> in_vertices, int start, int length) {
        set_vertices(in_vertices, start, length, Rendering::MeshUpdateFlags::Default);
    }

    void set_vertices(const std::vector<glm::vec3>& in_vertices, int start, int length, Rendering::MeshUpdateFlags flags) {
        _set_list_for_channel(VertexAttribute::Position, in_vertices, start, length, flags);
    }

    // === NORMALS ===
    void get_normals(std::vector<glm::vec3>& normals) {
        _get_list_for_channel(normals, vertex_count(), VertexAttribute::Normal, _default_dimension_for_channel(VertexAttribute::Normal));
    }

    void set_normals(const std::vector<glm::vec3>& in_normals) {
        set_normals(in_normals, 0, in_normals.size());
    }

    void set_normals(const std::vector<glm::vec3>& in_normals, int start, int length) {
        set_normals(in_normals, 0, in_normals.size(), Rendering::MeshUpdateFlags::Default);
    }

    void set_normals(const std::vector<glm::vec3>& in_normals, int start, int length, Rendering::MeshUpdateFlags flags) {
        _set_list_for_channel(VertexAttribute::Normal, in_normals, start, length, flags);
    }

    // === TANGENTS ===
    void get_tangents(std::vector<glm::vec3>& tangents) {
        _get_list_for_channel(tangents, vertex_count(), VertexAttribute::Tangent, _default_dimension_for_channel(VertexAttribute::Tangent));
    }

    void set_tangents(const std::vector<glm::vec3>& in_tangents) {
        set_tangents(in_tangents, 0, in_tangents.size());
    }

    void set_tangents(const std::vector<glm::vec3>& in_tangents, int start, int length) {
        set_tangents(in_tangents, 0, in_tangents.size(), Rendering::MeshUpdateFlags::Default);
    }

    void set_tangents(const std::vector<glm::vec3>& in_tangents, int start, int length, Rendering::MeshUpdateFlags flags) {
        _set_list_for_channel(VertexAttribute::Tangent, in_tangents, start, length, flags);
    }

    // === COLORS ===
    void get_color(std::vector<Color>& colors) {
        _get_list_for_channel(colors, vertex_count(), VertexAttribute::Color, _default_dimension_for_channel(VertexAttribute::Color));
    }

    void set_colors(const std::vector<glm::vec3>& in_colors) {
        set_colors(in_colors, 0, in_colors.size());
    }

    void set_colors(const std::vector<glm::vec3>& in_colors, int start, int length) {
        set_colors(in_colors, 0, in_colors.size(), Rendering::MeshUpdateFlags::Default);
    }

    void set_colors(const std::vector<glm::vec3>& in_colors, int start, int length, Rendering::MeshUpdateFlags flags) {
        _set_list_for_channel(VertexAttribute::Color, in_colors, start, length, flags);
    }

    // === UVS ===
    void set_uvs(int channel, const std::vector<glm::vec2>& uvs) {
        set_uvs(channel, uvs, 0, uvs.size());
    }

    void set_uvs(int channel, const std::vector<glm::vec3>& uvs) {
        set_uvs(channel, uvs, 0, uvs.size());
    }

    void set_uvs(int channel, const std::vector<glm::vec4>& uvs) {
        set_uvs(channel, uvs, 0, uvs.size());
    }

    void set_uvs(int channel, const std::vector<glm::vec2>& uvs, int start, int length) {
        set_uvs(channel, uvs, 0, uvs.size());
    }

    void set_uvs(int channel, const std::vector<glm::vec2>& uvs, int start, int length, Rendering::MeshUpdateFlags flags) {
        _set_uvs_impl(channel, 2, uvs, start, length, flags);
    }

    void set_uvs(int channel, const std::vector<glm::vec3>& uvs, int start, int length) {
        set_uvs(channel, uvs, 0, uvs.size());
    }

    void set_uvs(int channel, const std::vector<glm::vec3>& uvs, int start, int length, Rendering::MeshUpdateFlags flags) {
        _set_uvs_impl(channel, 3, uvs, start, length, flags);
    }

    void set_uvs(int channel, const std::vector<glm::vec4>& uvs, int start, int length) {
        set_uvs(channel, uvs, 0, uvs.size());
    }

    void set_uvs(int channel, const std::vector<glm::vec4>& uvs, int start, int length, Rendering::MeshUpdateFlags flags) {
        _set_uvs_impl(channel, 4, uvs, start, length, flags);
    }

    void get_uvs(int channel, std::vector<glm::vec2> uvs) {
        _get_uvs_impl(channel, uvs, 2);
    }

    void get_uvs(int channel, std::vector<glm::vec3> uvs) {
        _get_uvs_impl(channel, uvs, 3);
    }

    void get_uvs(int channel, std::vector<glm::vec4> uvs) {
        _get_uvs_impl(channel, uvs, 4);
    }

    int vertex_attribute_count() {
        return m_vertex_attributes.size();
    }

    int get_vertex_attributes(std::vector<Rendering::VertexAttributeDescriptor>& attributes) {
        attributes = m_vertex_attributes;
        return m_vertex_attributes.size();
    }

    void set_vertex_buffer_params(int vertex_count, const std::vector<Rendering::VertexAttributeDescriptor>& attributes) {
        // _set_vertex_buffer_params_from_array(vertex_count, attributes);
    }

    template <typename T> void set_vertex_buffer_data(const std::vector<T>& data, int data_start, int mesh_buffer_start, int count, int stream = 0, Rendering::MeshUpdateFlags flags = Rendering::MeshUpdateFlags::Default) {
        if (!m_can_access) 
            throw std::invalid_argument("Not allowed to access vertex data on mesh " + m_name + "(is_readable is false; Read/Write must be enabled in import settings)");

        if (data_start < 0 || mesh_buffer_start < 0 || count < 0 || data_start + count > data.length)
            throw std::out_of_range("Bad start/count arguments (data_start:" + data_start + "} mesh_buffer_start:{" + mesh_buffer_start + "} count:{" + count + "})");

        _internal_set_vertex_buffer_data_from_array(stream, data, data_start, mesh_buffer_start, count, sizeof(T), flags);
    }

    GraphicsBuffer get_vertex_buffer(int index) {
        if (index < 0 || index >= m_vertex_pairs.size())
            throw std::out_of_range("Index out of range. index: " + std::to_string(index));

        return m_vertex_pairs[index].gpu_buffer();
    }

    GraphicsBuffer get_index_buffer() {
        return m_index_pair.gpu_buffer();
    }

    GraphicsBuffer get_bone_weight_buffer(SkinWeights layout) {
        if (layout == SkinWeights::None) {
            std::cerr << "[Mesh::get_bone_weight_buffer] Only possible to access bone weights buffer for value: OneBone, TwoBones, FourBones and Unlimited." << "\n";
        }

        return m_bone_weight_pair.gpu_buffer();
    }

    GraphicsBuffer get_blend_shape_buffer(BlendShapeBufferLayout layout) {
        // if (supports compute shaders)
        // The layout is important somehow
        return m_blend_shape_pair.gpu_buffer();
    }

    BlendShapeBufferRange get_blend_shape_buffer_range(int blend_shape_index) {
        if (blend_shape_index >= m_blend_shape_count || blend_shape_index < 0) {
            std::cerr << "Incorrect index used to get blend shape buffer range" << "\n";
            return BlendShapeBufferRange();
        }

        BlendShape blend_shape = get_blend_shape_offset_internal(blend_shape_index);
        BlendShapeBufferRange blend_shape_range = BlendShapeBufferRange();
        blend_shape_range.start_index = blend_shape.first_vertex;
        blend_shape_range.end_index = blend_shape.first_vertex + blend_shape.vertex_count - 1;
        return blend_shape_range;
    }

    /** =======================================================================
     *                       Triangles / Indices
     *  ======================================================================= */

    std::vector<int> get_triangles(int submesh) {
        return get_triangles(submesh, true);
    }

    std::vector<int> get_triangles(int submesh, bool apply_base_vertex = true) {
        return get_triangles(submesh, 0, apply_base_vertex);
    }

    std::vector<int> get_triangles(int submesh, int mesh_lod, bool apply_base_vertex) {
        if (!_check_can_access_submesh_triangles(submesh))
            return {};
        
        if (mesh_lod >= lod_count()) 
            throw std::out_of_range("The Mesh LOD index (" + std::to_string(mesh_lod) + ") must be less than the lod_count value (" + std::to_string(lod_count()) + ").");

        return get_triangles_impl(submesh, apply_base_vertex, mesh_lod);
    }

    void get_triangles(std::vector<int>& triangles, int submesh) {
        get_triangles(triangles, submesh, 0, true);
    }

    void get_triangles(std::vector<int>& triangles, int submesh, bool apply_base_vertex = true) {
        get_triangles(triangles, submesh, 0, apply_base_vertex);
    }

    void get_triangles(std::vector<int>& triangles, int submesh, int mesh_lod, bool apply_base_vertex = true) {
        if (submesh < 0 || submesh >= submesh_count()) 
            throw std::out_of_range("Specified sub mesh is out of range. Must be greater or equal to 0 and less than submesh_count.");

        if (mesh_lod >= lod_count()) 
            throw std::out_of_range("The Mesh LOD index (" + std::to_string(mesh_lod) + ") must be less than the lod_count value (" + std::to_string(lod_count()) + ".");

        get_triangles_non_alloc_impl(triangles, submesh, apply_base_vertex, mesh_lod);
    }

    void get_triangles(std::vector<uint16_t>& triangles, int submesh, bool apply_base_vertex) {
        get_triangles(triangles, submesh, 0, apply_base_vertex);
    }

    void get_triangles(std::vector<uint16_t>& triangles, int submesh, int mesh_lod, bool apply_base_vertex) {
        if (submesh < 0 || submesh >= submesh_count()) 
            throw std::out_of_range("Specified sub mesh is out of range. Must be greater or equal to 0 and less than submesh_count.");

        if (mesh_lod >= lod_count()) 
            throw std::out_of_range("The Mesh LOD index (" + std::to_string(mesh_lod) + ") must be less than the lod_count value (" + std::to_string(lod_count()) + ".");

        get_triangles_non_alloc_impl_16(triangles, submesh, apply_base_vertex, mesh_lod);
    }

    std::vector<int> get_indices(int submesh, bool apply_base_vertex = true) {
        if (submesh < 0 || submesh >= submesh_count())
            throw std::out_of_range("Specified sub mesh is out of range. Must be greater or equal to 0 and less than submesh_count.");
            
        get_indices_non_alloc_impl(indices)
    }
    std::vector<int> get_indices(int submesh, int mesh_lod, bool apply_base_vertex);




    void add_blend_shape_frame(const std::string& shape_name, float frame_weight, const std::vector<glm::vec3>& delta_vertices, const std::vector<glm::vec3>& delta_normals, const std::vector<glm::vec3>& delta_tangents);
    void clear(bool keep_vertex_layout = true);
    void clear_blend_shapes();
    void combine_meshes(const std::vector<CombineInstance>& combine, bool merge_submeshes = true, bool use_matrices = true, bool has_lightmap_data = false);
    std::vector<BoneWeight1> get_all_bond_weights();
    uint32_t get_base_vertex(int submesh);
    std::vector<glm::mat4> get_bindposes();
    GraphicsBuffer get_blend_shape_buffer(Rendering::BlendShapeBufferLayout layout);
    GraphicsBuffer get_blend_shape_buffer();
    BlendShapeBufferRange get_blend_shape_buffer_range(int blend_shape_index);
    int get_blend_shape_frame_count(int shape_index);
    void get_blend_shape_frame_vertices(int shape_index, int frame_index, const std::vector<glm::vec3>& delta_vertices, const std::vector<glm::vec3>& delta_normals, const std::vector<glm::vec3>& delta_tangents);
    float get_blend_shape_frame_weight(int shape_index, int frame_index);
    int get_blend_shape_index(const std::string& blend_shape_name);
    std::string get_blend_shape_name(int shape_index);
    std::vector<uint8_t> get_bones_per_vertex();
    GraphicsBuffer get_bone_weight_buffer(SkinWeights layout);
    void get_bone_weights(std::vector<BoneWeight>& bone_weights);
    GraphicsBuffer get_index_buffer();
    uint32_t get_index_count(int submesh);
    uint32_t get_index_start(int submesh);
    MeshLodRange get_LOD(int submesh_index, int level_index);
    std::vector<MeshLodRange> get_LODs(int submesh);
    GLuint get_native_index_buffer_ptr();
    GLuint get_native_vertex_buffer_ptr(int index);
    Rendering::SubMeshDescriptor get_submesh(int index);
    void get_tangents(std::vector<glm::vec4> tangents);
    MeshTopology get_topology(int submesh);
    float get_uv_distribution_metric(int uv_set_index);
    int get_vertex_attribute_dimension(Rendering::VertexAttribute attr);
    Rendering::VertexAttributeFormat get_vertex_attribute_format(Rendering::VertexAttribute attr);
    int get_vertex_attribute_offset(Rendering::VertexAttribute attr);

    std::vector<Rendering::VertexAttributeDescriptor> get_vertex_attributes() { return m_vertex_attributes; }

    int get_vertex_attribute_stream(Rendering::VertexAttribute attr);
    GraphicsBuffer get_vertex_buffer(int index);
    int get_vertex_buffer_stride(int stream);

    bool has_vertex_attribute(Rendering::VertexAttribute attr) {

    }

    void mark_dynamic();
    void mark_modified();
    void optimize();
    void optimize_index_buffers();
    void optimize_reorder_vertex_buffer();
    void recalculate_bounds(Rendering::MeshUpdateFlags flags = Rendering::MeshUpdateFlags::Default);
    void recalculate_normals(Rendering::MeshUpdateFlags flags = Rendering::MeshUpdateFlags::Default);
    void recalculate_tangents(Rendering::MeshUpdateFlags flags = Rendering::MeshUpdateFlags::Default);
    void recalculate_uv_distribution_metric(int uv_set_index, float uv_area_threshold);
    void recalculate_uv_distribution_metrics(float uv_area_threshold);
    void set_bindposes(const std::vector<glm::mat4>& poses);
    void set_bone_weight(const std::vector<uint8_t>& bones_per_vertex, const std::vector<BoneWeight1> weights);
    // void set_colors(const std::vector<Color32> in_colors);
    template <typename T> void set_index_buffer(const std::vector<T>& data, int data_start, int mesh_buffer_start, int count, Rendering::MeshUpdateFlags flags);
    void set_index_buffer_params(int index_count, Rendering::IndexFormat format);
    void set_indices(const std::vector<int>& indices, MeshTopology topology, int submesh, int mesh_lod, bool calculate_bounds, int base_vertex);
    void set_indices(const std::vector<int>& indices, MeshTopology topology, int submesh, bool calculate_bounds, int base_vertex);
    void set_indices(const std::vector<uint16_t>& indices, MeshTopology topology, int submesh, int mesh_lod, bool calculate_bounds, int base_vertex);
    void set_indices(const std::vector<uint16_t>& indices, MeshTopology topology, int submesh, bool calculate_bounds, int base_vertex);
    void set_LOD(int submesh, int level, MeshLodRange level_range, Rendering::MeshUpdateFlags flags);
    void set_LODs(const std::vector<MeshLodRange>& levels, int start, int count, int submesh, Rendering::MeshUpdateFlags flags);
    void set_LODs(const std::vector<MeshLodRange>& levels, int submesh, Rendering::MeshUpdateFlags flags);
    void set_submesh(int index, Rendering::SubMeshDescriptor desc, Rendering::MeshUpdateFlags flags);
    void set_submeshes(const std::vector<Rendering::SubMeshDescriptor>& desc, int start, int count, Rendering::MeshUpdateFlags flags);
    void set_submeshes(const std::vector<Rendering::SubMeshDescriptor>& desc, Rendering::MeshUpdateFlags flags);
    void set_triangles(const std::vector<int>& triangles, int submesh, bool calculate_bounds, int base_vertex);
    void set_triangles(const std::vector<int>& triangles, int submesh, int mesh_lod, bool calculate_bounds, int base_vertex);
    void upload_mesh_data(bool mark_no_longer_readable);

public:
    std::vector<glm::vec3> vertices() { return _get_alloc_array_from_channel<glm::vec3>(Rendering::VertexAttribute::Position);}
    void vertices(std::vector<glm::vec3> value) { _set_array_for_channel(Rendering::VertexAttribute::Position, value); }

    std::vector<glm::vec3> normals()  { return _get_alloc_array_from_channel<glm::vec3>(Rendering::VertexAttribute::Normal); }
    void normals(std::vector<glm::vec3> value)  { _set_array_for_channel(Rendering::VertexAttribute::Normal, value); }

    std::vector<glm::vec4> tangents()  { return _get_alloc_array_from_channel<glm::vec4>(Rendering::VertexAttribute::Tangent); }
    void tangents(std::vector<glm::vec4> value)  { _set_array_for_channel(Rendering::VertexAttribute::Position, value); }

    std::vector<glm::vec2> uv() { return _get_alloc_array_from_channel<glm::vec2>(Rendering::VertexAttribute::TexCoord0); }
    void uv(std::vector<glm::vec2>& value)  { _set_array_for_channel(Rendering::VertexAttribute::TexCoord0, value); }

    std::vector<glm::vec2> uv2() { return _get_alloc_array_from_channel<glm::vec2>(Rendering::VertexAttribute::TexCoord1); }
    void uv2(std::vector<glm::vec2>& value)  { _set_array_for_channel(Rendering::VertexAttribute::TexCoord1, value); }

    std::vector<glm::vec2> uv3() { return _get_alloc_array_from_channel<glm::vec2>(Rendering::VertexAttribute::TexCoord2); }
    void uv3(std::vector<glm::vec2>& value)  { _set_array_for_channel(Rendering::VertexAttribute::TexCoord2, value); }

    std::vector<glm::vec2> uv4() { return _get_alloc_array_from_channel<glm::vec2>(Rendering::VertexAttribute::TexCoord3); }
    void uv4(std::vector<glm::vec2>& value)  { _set_array_for_channel(Rendering::VertexAttribute::TexCoord3, value); }

    std::vector<glm::vec2> uv5() { return _get_alloc_array_from_channel<glm::vec2>(Rendering::VertexAttribute::TexCoord4); }
    void uv5(std::vector<glm::vec2>& value)  { _set_array_for_channel(Rendering::VertexAttribute::TexCoord4, value); }

    std::vector<glm::vec2> uv6() { return _get_alloc_array_from_channel<glm::vec2>(Rendering::VertexAttribute::TexCoord5); }
    void uv6(std::vector<glm::vec2>& value)  { _set_array_for_channel(Rendering::VertexAttribute::TexCoord5, value); }

    std::vector<glm::vec2> uv7() { return _get_alloc_array_from_channel<glm::vec2>(Rendering::VertexAttribute::TexCoord6); }
    void uv7(std::vector<glm::vec2>& value)  { _set_array_for_channel(Rendering::VertexAttribute::TexCoord6, value); }

    std::vector<glm::vec2> uv8() { return _get_alloc_array_from_channel<glm::vec2>(Rendering::VertexAttribute::TexCoord7); }
    void uv8(std::vector<glm::vec2>& value)  { _set_array_for_channel(Rendering::VertexAttribute::TexCoord7, value); }

    std::vector<Color> colors() { return _get_alloc_array_from_channel<Color>(Rendering::VertexAttribute::Color); }
    void colors(std::vector<Color> value) { _set_array_for_channel(Rendering::VertexAttribute::Color, value); }

    // std::vector<Color32> colors32();
    // void colors32(std::vector<Color32> colors32);

    int lod_count() { return _get_lod_count(); }
    void lod_count(int value) {
        if (value < 1)
            throw std::invalid_argument("The number of Mesh LODs must be greater than zero.");

        if (value > 1) {
            for (int i = 0; i < submesh_count(); i++) {
                if (get_submesh(i).topology() != MeshTopology::Triangles)
                    throw std::logic_error("Mesh LOD seelction only works for the triangle topology. The LOD count value cannot be higher than 1 if the topology is not set to triangle for all submeshes.");
            }
        }

        _set_lod_count(value);
    }

    LodSelectionCurve lod_selection_curve() { return _get_lod_selection_curve(); }
    void lod_selection_curve(LodSelectionCurve value) { return _set_lod_selection_curve(); }

    int vertex_attribute_count() { return m_vertex_attributes.size(); }

    std::vector<int> triangles() {
        if (m_can_access) return get_triangles_impl(-1, true, 0);
        else                     _print_error_cant_access_indices();
        return                   {};
    }
    void triangles(const std::vector<int>& value) {
        if (m_can_access) set_triangles_impl(-1, Rendering::IndexFormat::UInt32, value, value.size(), 0, value.size(), true, 0, 0);
        else              _print_error_cant_access_indices();
    }

//---------------------------------------

    int bindpose_count();
    void bindpose_count(int bindpose_count);    

    std::vector<glm::mat4> bindposes();
    void set_bindposes(std::vector<glm::mat4> bindposes);

    int blend_shape_count();
    void blend_shape_count(int blend_shape_count);

    std::vector<BoneWeight> bone_weights();
    void bone_weights(std::vector<BoneWeight> bone_weights);

    Bounds bounds();
    void bounds(Bounds bounds);

    GraphicsBuffer::Target index_buffer_target();
    void index_buffer_target(GraphicsBuffer::Target index_buffer_target);

    Rendering::IndexFormat index_format();
    void index_format(Rendering::IndexFormat index_format);

    bool is_readable();
    void is_readable(bool is_readable);

    SkinWeights skin_weight_buffer_layout();
    void skin_weight_buffer_layout(SkinWeights skin_weight_buffer_layout);

    int submesh_count();
    void submesh_count(int submesh_count);

    

    int vertex_buffer_count();

    GraphicsBuffer::Target vertex_buffer_target();
    void vertex_buffer_target(GraphicsBuffer::Target vertex_buffer_target);

    int vertex_count() { return m_vertex_count; }
    void vertex_count(int value) { m_vertex_count = value; }


private:
    /** =======================================================================
     *                       Private Members
     *  ======================================================================= */

    std::vector<Rendering::VertexAttributeDescriptor> m_vertex_attributes;
    std::vector<BufferPair> m_vertex_pairs;
    BufferPair m_index_pair;
    BufferPair m_bone_weight_pair;
    BufferPair m_blend_shape_pair;
    int m_blend_shape_count;
    int m_vertex_count;
    bool m_can_access;

private:
    /** =======================================================================
     *                       Private Methods
     *  ======================================================================= */

    void print_error_cant_access_channel(VertexAttribute channel) const {
        std::cerr << "Error: Cannot access vertex channel: "
                  << static_cast<int>(channel) << std::endl;
    }

    // Get Rendering::VertexAttribute::TexCoord from index.
    static Rendering::VertexAttribute _get_uv_channel(int uv_index) {
        if (uv_index < 0 || uv_index > 7)
            throw std::invalid_argument("get_uv_channel called for bad uv_index");

        return static_cast<Rendering::VertexAttribute>(static_cast<int>(Rendering::VertexAttribute::TexCoord0) + uv_index);
    }

    // Returns the default dimension for a channel.
    int _default_dimension_for_channel(Rendering::VertexAttribute channel) {
        if (channel == VertexAttribute::Position || channel == VertexAttribute::Normal)
            return 3;
        else if (channel >= VertexAttribute::TexCoord0 || channel <= VertexAttribute::TexCoord7)
            return 2;
        else if (channel == VertexAttribute::Tangent || channel == VertexAttribute::Color)
            return 4;

        throw std::invalid_argument("default_dimension_for_channel called for bad channel");
    }

    template <typename T>
    std::vector<T> _get_alloc_array_from_channel(Rendering::VertexAttribute channel, Rendering::VertexAttributeFormat format, int dim) {
        if (m_can_access) {
            if (has_vertex_attribute(channel))
                return _get_alloc_array_from_channel_impl<T>(channel, format, dim);
        } 
        else {
            print_error_cant_access_channel(channel);
        }
        return {};
    }

    template <typename T>
    std::vector<T> _get_alloc_array_from_channel(Rendering::VertexAttribute channel) {
        return _get_alloc_array_from_channel(channel, Rendering::VertexAttributeFormat::Float32, _default_dimension_for_channel(channel))
    }

    template <typename T>
    void _set_sized_array_for_channel(
        Rendering::VertexAttribute channel, 
        Rendering::VertexAttributeFormat format, 
        int dim, 
        const std::vector<T>& values, 
        int values_array_length, 
        int values_start, 
        int values_count, 
        Rendering::MeshUpdateFlags flags
    ) {
        if (!m_can_access)
            print_error_cant_access_channel(channel);
            return;

        if (values_start < 0)
            throw std::out_of_range("Mesh data array start index can't be negative");

        if (values_count < 0)
            throw std::out_of_range("Mesh data array length can't be negative.");

        if (values_start >= values_array_length && values_count != 0)
            throw std::out_of_range("Mesh data array start is outside of array size.");

        if (values_start + values_count > values_array_length)
            throw std::out_of_range("Mesh data array start+count is outside of array size.");

        if (values.empty())
            values_start = 0;

        _set_array_for_channel_impl(channel, format, dim, values, values_array_length, values_start, values_count, flags);
    }

    template <typename T>
    void _set_sized_native_array_for_channel(
        VertexAttribute channel, 
        Rendering::VertexAttributeFormat format,
        int dim,
        GLuint values,
        int values_array_length,
        int values_start,
        int values_count, 
        Rendering::MeshUpdateFlags flags) 
    {
        if (!m_can_access) {
            print_error_cant_access_channel(channel);
            return;
        }

        if (values_start < 0)
            throw std::out_of_range("Mesh data array start index can't be negative");

        if (values_count < 0)
            throw std::out_of_range("Mesh data array length can't be negative.");

        if (values_start >= values_array_length && values_count != 0)
            throw std::out_of_range("Mesh data array start is outside of array size.");

        if (values_start + values_count > values_array_length)
            throw std::out_of_range("Mesh data array start+count is outside of array size.");

        _set_native_array_for_channel_impl(channel, format, dim, values, values_array_length, values_start, values_count, flags);
    }

    template <typename T>
    void _set_array_for_channel(
        VertexAttribute channel,
        Rendering::VertexAttributeFormat format, 
        int dim, 
        const std::vector<T>& values, 
        Rendering::MeshUpdateFlags flags = Rendering::MeshUpdateFlags::Default) 
    {
        int length = values.size();
        _set_sized_array_for_channel(channel, format, dim, values, length, 0, length, flags);
    }

    template <typename T>
    void _set_array_for_channel(
        Rendering::VertexAttribute channel, 
        const std::vector<T>& values, 
        Rendering::MeshUpdateFlags flags = Rendering::MeshUpdateFlags::Default) 
    {
        int length = values.size();
        _set_sized_array_for_channel(channel, Rendering::VertexAttributeFormat::Float32, _default_dimension_for_channel(channel), values, length, 0, length, flags);
    }

    template <typename T>
    void _set_list_for_channel(
        VertexAttribute channel, 
        Rendering::VertexAttributeFormat format,
        int dim,
        const std::vector<T>& values, 
        int start, 
        int length, 
        Rendering::MeshUpdateFlags flags) 
    {
        _set_sized_array_for_channel(channel, format, dim, values, values.size(), start, length, flags);
    }

    template <typename T>
    void _set_list_for_channel(
        VertexAttribute channel, 
        const std::vector<T>& values, 
        int start, 
        int length, 
        Rendering::MeshUpdateFlags flags) 
    {
        _set_sized_array_for_channel(channel, Rendering::VertexAttributeFormat::Float32, _default_dimension_for_channel(channel), values, values.size(), start, length, flags);
    }

    template <typename T>
    void _get_list_for_channel(std::vector<T>& buffer, int capacity, Rendering::VertexAttribute channel, int dim) {
        _get_list_for_channel(buffer, capacity, channel, int dim, Rendering::VertexAttributeFormat::Float32);
    }

    template <typename T>
    void _get_list_for_channel(std::vector<T>& buffer, int capacity, Rendering::VertexAttribute channel, int dim, Rendering::VertexAttributeFormat channel_type) {
        buffer.clear();

        if (!m_can_access) {
            print_error_cant_access_channel(channel);
            return;
        }

        if (!has_vertex_attribute(channel))
            return;

        buffer.reserve(capacity);
        _get_array_from_channel_impl(channel, channel_type, dim, buffer);
    }

    bool is_lod_selection_active() { return lod_count() > 1; }

    template <typename T> 
    void _set_uvs_impl(int uv_index, int dim, const std::vector<T> uvs, int start, int length, Rendering::MeshUpdateFlags flags) {
        if (uv_index < 0 || uv_index > 7) {
            std::cerr << "The uv index is invalid. Must be in the range 0 to 7." << "\n";
            return;
        }

        _set_list_for_channel(_get_uv_channel(uv_index), Rendering::VertexAttributeFormt::Float32, dim, uvs, start, length, flags);
    }

    template <typename T>
    void _get_uvs_impl(int uv_index, std::vector<T> uvs, int dim) {
        if (uv_index < 0 || uv_index > 7) 
            throw std::out_of_range("The uv index is invalid. Must be in the range 0 to 7.");

        _get_list_for_channel(uvs, vertex_count(), _get_uv_channel(uv_index), dim);
    }

    void _print_error_cant_access_indices() {
        std::cerr << "Not allowed to access triangle/indices on mesh '" << this->name() << "' (isReadable is false; Read/Write must be enabled in import settings)" << "\n";
    }

    bool _check_can_access_submesh(int submesh, bool error_about_triangles) {
        if (!m_can_access) {
            _print_error_cant_access_indices();
            return false;
        }
        if (submesh < 0 || submesh >= submesh_count()) {
            std::cerr << "Failed getting " << (error_about_triangles ? "triangles" : "indices") << ". Submesh index is out of bounds.";
        }

        return true;
    }

    bool _check_can_access_submesh_triangles(int submesh) { return _check_can_access_submesh(submesh, true); }
    bool _check_can_access_submesh_indices(int submesh)   { return _check_can_access_submesh(submesh, false); }
 
};

#endif // MESH_HPP