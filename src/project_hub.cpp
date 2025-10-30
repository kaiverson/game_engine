#include "project_hub.hpp"

/**
 * @brief Constructor
 */
ProjectHub::ProjectHub() {
    bool load_projects("projects.json");
}

/**
 * @brief Desructor
 */
ProjectHub::~ProjectHub() {}

/**
 * @brief Prints all project info.
 */
void ProjectHub::print_projects() {}

/**
 * @brief loads project info from projects.json
 */
bool ProjectHub::load_projects(std::string file_path = "projects.json") {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        std::cerr << "Failed to open projects.json file: " << file_path << std::endl;
        return;
    }

    json data;
    file >> data;

    _projects.clear();

    for (const auto& project : data["projects"]) {
        ProjectInfo info;
        info.name = project["name"];
        info.path = project["path"];
        info.created_at = project["created_at"];
        info.last_opened_at = project["last_opened_at"];
        _projects.push_back(info);
    }
}
