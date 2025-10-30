#ifndef PROJECT_HUB_HPP_
#define PROJECT_HUB_HPP_

#include <vector>
#include <string>
#include <chrono>
#include <iostream>
#include <fstream>
#include <iomanip>

#include <nlohmann/json.hpp>
#include <imgui.h>


using json = nlohmann::json;

class ProjectHub {
public:
    /**
     * @brief Constructor
     */
    ProjectHub();

    /**
     * @brief Desructor
     */
    ~ProjectHub();

    /**
     * @brief Prints all project info.
     */
    void print_projects();

private:

    /**
     * @brief loads project info from projects.json
     * 
     * @param file_path the location of the file that contains projects info
     * defaults to "projects.json".
     * 
     * @returns bool indicating projects loaded successfully.
     */
    bool load_projects(std::string file_path = "projects.json");

    struct ProjectInfo {
        std::string name;           // Project name.
        std::string path;           // File system path to the project.
        std::string created_at;     // Timestamp for when the project was created.
        std::string last_opened_at; // Timestamp for when the project was last opened.
    };

    std::vector<ProjectInfo> _projects;

};

#endif /* PROJECT_HUB_HPP_ */