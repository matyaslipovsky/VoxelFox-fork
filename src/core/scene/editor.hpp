#pragma once

#include "Environment.hpp"
#include "core/project_settings.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "core/readable_files/project_file_handler.hpp"

class LuaScript;

class Editor : public Environment {
private:
    std::vector<std::unique_ptr<LuaScript> > m_editorScripts;
    std::filesystem::path m_activeProjectPath;

    Util::File m_projectFile;

    bool m_showProjectSettings = false;
    bool m_showProjectHub = true;
    std::string m_projectHubFolder;
    std::string m_projectHubName = "New Game Project";
    std::string m_projectHubError;

    void createProject(const std::filesystem::path& parentFolder, const std::string& projectName);
    void renderProjectHub();

public:
    Editor(
        SceneManager &sceneManager,
        Window &window,
        InputSystem &inputSystem,
        Camera &camera
    );

    void update(float dt) override;

    ProjectFileHandler &getProjectFileHandler() noexcept;

    void loadProject(const std::string &filePath);

    void saveProjectAs(const std::string &filePath);

protected:
    void renderEditorUI() override;

    // Methods for rendering specific windows
    void renderProjectSettingsWindow();

    void saveProject() const;
};
